#include "MixRenderer.h"
#include <algorithm>
#include <cmath>

namespace root
{

void MixRenderer::prepare (double sampleRate)
{
    smoothing = 1.0f - std::exp (-1.0f / (0.005f * (float) sampleRate));   // 5 ms, so faders never click
}

void MixRenderer::addClip (const RenderClip& clip, juce::int64 position, int numSamples, float* left, float* right) noexcept
{
    const auto from = std::max (position, clip.start);
    const auto to   = std::min (position + numSamples, clip.start + clip.length);
    if (from >= to || clip.data == nullptr)
        return;

    const auto& buffer = clip.data->buffer;
    const float* inL = buffer.getReadPointer (0);
    const float* inR = buffer.getReadPointer (buffer.getNumChannels() > 1 ? 1 : 0);
    const juce::int64 available = buffer.getNumSamples();

    for (auto t = from; t < to; ++t)
    {
        const auto inClip = t - clip.start;
        const auto source = clip.offset + inClip;
        if (source < 0 || source >= available)
            continue;

        float gain = clip.gain;
        if (inClip < clip.fadeIn)
            gain *= std::sin (juce::MathConstants<float>::halfPi * (float) inClip / (float) clip.fadeIn);
        const auto remaining = clip.length - inClip;
        if (remaining <= clip.fadeOut)
            gain *= std::sin (juce::MathConstants<float>::halfPi * (float) (remaining - 1) / (float) clip.fadeOut);

        left [t - position] += inL[source] * gain;
        right[t - position] += inR[source] * gain;
    }
}

void MixRenderer::collectNotes (const RenderTrack& track, const PlayContext& context, juce::int64 position, int numSamples,
                                const NoteBuffer& keys, NoteBuffer& result) noexcept
{
    auto& channel = *track.channel;

    // The keyboard. Moving to another track lets go of whatever is still down on this one.
    if (channel.keys.load (std::memory_order_relaxed))
    {
        for (int i = 0; i < keys.count; ++i)
        {
            const auto& event = keys.events[(size_t) i];
            result.add (event);
            if (event.pitch < 0)
                channel.keysDown.reset();
            else
                channel.keysDown[(size_t) event.pitch] = event.velocity > 0.0f;
        }
    }
    else if (channel.keysDown.any())
    {
        for (int pitch = 0; pitch < 128; ++pitch)
            if (channel.keysDown[(size_t) pitch])
                result.add ({ 0, pitch, 0.0f });
        channel.keysDown.reset();
    }

    // The clips. After a stop, a jump or a loop, end what was sounding.
    const bool jumped = position != channel.expected;
    const auto blockEnd = position + numSamples;
    for (int pitch = 0; pitch < 128; ++pitch)
    {
        auto& until = channel.soundingUntil[(size_t) pitch];
        if (until < 0 || (context.playing && ! jumped && until >= blockEnd))
            continue;
        result.add ({ context.playing && ! jumped ? (int) std::max ((juce::int64) 0, until - position) : 0, pitch, 0.0f });
        until = -1;
    }
    channel.expected = context.playing ? blockEnd : -1;
    if (! context.playing)
        return;

    const auto play = [&] (const RenderNote& note, int offset)
    {
        auto& until = channel.soundingUntil[(size_t) note.pitch];
        if (until >= 0)
            result.add ({ offset, note.pitch, 0.0f });
        result.add ({ offset, note.pitch, note.velocity });
        until = note.end;
        if (until < blockEnd)
            result.add ({ (int) (std::exchange (until, -1) - position), note.pitch, 0.0f });
    };
    const auto first = std::lower_bound (track.notes.begin(), track.notes.end(), position, [] (const RenderNote& n, juce::int64 t) { return n.start < t; });
    if (jumped)   // pick up long notes that began before this point
        for (auto note = track.notes.begin(); note != first; ++note)
            if (note->end - position > (juce::int64) (context.rate * 0.1))
                play (*note, 0);
    for (auto note = first; note != track.notes.end() && note->start < blockEnd; ++note)
        play (*note, (int) (note->start - position));
}

void MixRenderer::applyRamp (float ramp, float step, int numSamples) noexcept
{
    for (int n = 0; n < numSamples; ++n)
    {
        left[(size_t) n]  *= ramp;
        right[(size_t) n] *= ramp;
        ramp = juce::jlimit (0.0f, 1.0f, ramp + step);
    }
}

void MixRenderer::runDevices (const std::vector<DeviceNodePtr>& devices, const std::vector<std::shared_ptr<RouteState>>& keys, const std::vector<RenderLane>& knobs, PlayContext context,
                              juce::int64 position, int numSamples, NoteBuffer& notes) noexcept
{
    for (size_t i = 0; i < devices.size(); ++i)
    {
        auto& device = *devices[i];
        for (const auto& lane : knobs)
            if (lane.device == (int) i)
                device.automate (lane.knob, lane.at (position + numSamples / 2));
        const auto* key = i < keys.size() ? keys[i].get() : nullptr;
        context.keyL = key != nullptr ? key->keyL.data() : nullptr;
        context.keyR = key != nullptr ? key->keyR.data() : nullptr;
        context.beat = (double) position / context.rate * context.bpm / 60.0;
        device.process (left.data(), right.data(), numSamples, context, notes);
        position -= device.latency();   // the sound is that much later from here on
    }
}

void MixRenderer::processMaster (const RenderMaster& master, PlayContext context, juce::int64 position, int numSamples,
                                 double* mixL, double* mixR) noexcept
{
    if (master.devices.empty())
        return;
    for (int n = 0; n < numSamples; ++n)
    {
        left[(size_t) n]  = (float) mixL[n];
        right[(size_t) n] = (float) mixR[n];
    }
    NoteBuffer none;
    runDevices (master.devices, master.keys, master.knobs, context, position, numSamples, none);
    std::copy_n (left.data(),  numSamples, mixL);
    std::copy_n (right.data(), numSamples, mixR);
}

void MixRenderer::applyMasterGain (const RenderMaster& master, float byHand, juce::int64 position, int numSamples, double* mixL, double* mixR) noexcept
{
    for (int done = 0; done < numSamples;)
    {
        const int count = master.volume.points.empty() ? numSamples : std::min (64, numSamples - done);
        const float target = master.gainAt (position + done + count / 2, byHand);
        if (masterCurrent < 0.0f)
            masterCurrent = target;
        for (int n = done; n < done + count; ++n)
        {
            masterCurrent += smoothing * (target - masterCurrent);
            mixL[n] *= masterCurrent;
            mixR[n] *= masterCurrent;
        }
        done += count;
    }
}

//==============================================================================
/** Takes what's in left and right through the fader and pan, and on to wherever the track plays. */
void MixRenderer::send (const std::vector<RenderTrack>& tracks, const RenderTrack& track, int numSamples, juce::int64 heardAt,
                        bool anySolo, double* mixL, double* mixR, const RenderSurroundings& around) noexcept
{
    auto& channel = *track.channel;
    const bool muted = channel.mute.load (std::memory_order_relaxed);
    float peakL = 0.0f, peakR = 0.0f, beforeL = 0.0f, beforeR = 0.0f;
    for (int n = 0; n < numSamples; ++n)
    {
        beforeL = std::max (beforeL, std::abs (left[(size_t) n]));
        beforeR = std::max (beforeR, std::abs (right[(size_t) n]));
    }
    raiseMeter (channel.beforeL, beforeL);
    raiseMeter (channel.beforeR, beforeR);

    for (const auto& route : track.routes)
    {
        auto& state = *route.state;
        const auto* target = route.target >= 0 ? tracks[(size_t) route.target].channel.get() : nullptr;
        // With something on solo, a way out is open only if it leads to or from a track on solo.
        const bool open = ! muted && (! anySolo || channel.soloBefore || (target != nullptr && target->soloAfter));
        const bool beforeFader = state.beforeFader.load (std::memory_order_relaxed);

        // Moves are followed in short steps, with 5 ms smoothing in between.
        for (int done = 0; done < numSamples;)
        {
            const bool moving = ! (track.volume.points.empty() && track.pan.points.empty() && route.gain.points.empty());
            const int count = moving ? std::min (64, numSamples - done) : numSamples;
            const auto now = heardAt + done + count / 2;
            float gain = open ? 1.0f : 0.0f, pan = 0.0f;
            gain *= route.gain.points.empty() ? state.gain.load (std::memory_order_relaxed) : Control::gainOf (route.gain.at (now));
            if (! beforeFader)
            {
                gain *= channel.vcaGain.load (std::memory_order_relaxed);
                gain *= track.volume.points.empty() ? channel.gain.load (std::memory_order_relaxed) : Control::gainOf (track.volume.at (now));
                pan = track.pan.points.empty() ? channel.pan.load (std::memory_order_relaxed) : track.pan.at (now);
            }
            // Constant-power pan, unity at centre.
            const float angle = (juce::jlimit (-1.0f, 1.0f, pan) + 1.0f) * juce::MathConstants<float>::pi * 0.25f;
            const float targetL = gain * std::cos (angle) * juce::MathConstants<float>::sqrt2;
            const float targetR = gain * std::sin (angle) * juce::MathConstants<float>::sqrt2;
            if (state.currentL < 0.0f)   // first block: start at the right level
            {
                state.currentL = targetL;
                state.currentR = targetR;
            }
            for (int n = done; n < done + count; ++n)
            {
                state.currentL += smoothing * (targetL - state.currentL);
                state.currentR += smoothing * (targetR - state.currentR);
                afterL[(size_t) n] = left[(size_t) n]  * state.currentL;
                afterR[(size_t) n] = right[(size_t) n] * state.currentR;
            }
            done += count;
        }

        if (&route == track.routes.data())
        {
            channel.rms.process (afterL.data(), afterR.data(), numSamples);
            for (int n = 0; n < numSamples; ++n)
            {
                peakL = std::max (peakL, std::abs (afterL[(size_t) n]));
                peakR = std::max (peakR, std::abs (afterR[(size_t) n]));
            }
        }

        if (! state.lateL.empty())
        {
            const size_t mask = state.lateL.size() - 1;
            const auto wait = (size_t) juce::jlimit (0, (int) mask, channel.outLead - wantedBy (tracks, route, around.master));
            for (int n = 0; n < numSamples; ++n)
            {
                state.lateL[state.at] = afterL[(size_t) n];
                state.lateR[state.at] = afterR[(size_t) n];
                afterL[(size_t) n] = state.lateL[(state.at - wait) & mask];
                afterR[(size_t) n] = state.lateR[(state.at - wait) & mask];
                state.at = (state.at + 1) & mask;
            }
        }

        if (route.insert >= 0)
        {
            std::copy_n (afterL.data(), numSamples, state.keyL.data());
            std::copy_n (afterR.data(), numSamples, state.keyR.data());
        }
        else if (route.target <= RenderRoute::kOutside)
        {
            const int slot = RenderRoute::kOutside - route.target;
            if (around.outside != nullptr && ! around.runningIn && slot + 1 < Outside::kSlots)
            {
                juce::FloatVectorOperations::add (around.outside->out (slot), afterL.data(), numSamples);
                juce::FloatVectorOperations::add (around.outside->out (slot + 1), afterR.data(), numSamples);
            }
        }
        else if (route.target < 0)
            for (int n = 0; n < numSamples; ++n)
            {
                mixL[n] += afterL[(size_t) n];
                mixR[n] += afterR[(size_t) n];
            }
        else if (auto* bus = tracks[(size_t) route.target].channel->bus.get())
            for (int n = 0; n < numSamples; ++n)
            {
                bus->left[(size_t) n]  += afterL[(size_t) n];
                bus->right[(size_t) n] += afterR[(size_t) n];
            }
    }
    raiseMeter (channel.peakL, peakL);
    raiseMeter (channel.peakR, peakR);
}

void MixRenderer::renderTrack (const std::vector<RenderTrack>& tracks, const RenderTrack& track, const PlayContext& context, juce::int64 position, int numSamples,
                               bool playClips, float rampStart, float rampStep, const Input& input, const NoteBuffer& keys, bool anySolo,
                               double* mixL, double* mixR, const RenderSurroundings& around) noexcept
{
    auto& channel = *track.channel;
    const auto from = position + channel.lead;

    if (channel.bus != nullptr)
    {
        for (int n = 0; n < numSamples; ++n)
        {
            left[(size_t) n]  = (float) channel.bus->left[(size_t) n];
            right[(size_t) n] = (float) channel.bus->right[(size_t) n];
        }
    }
    else
    {
        std::fill_n (left.data(),  numSamples, 0.0f);
        std::fill_n (right.data(), numSamples, 0.0f);
    }
    if (playClips && channel.bus == nullptr)
    {
        for (const auto& clip : track.clips)
            addClip (clip, from, numSamples, left.data(), right.data());
        if (! track.before.empty() && track.blended < RenderTrack::kBlend)
        {
            // Something was moved or cut a moment ago. The old sound goes over into the new one, so it can't click.
            std::fill_n (afterL.data(), numSamples, 0.0f);
            std::fill_n (afterR.data(), numSamples, 0.0f);
            for (const auto& clip : track.before)
                addClip (clip, from, numSamples, afterL.data(), afterR.data());
            for (int n = 0; n < numSamples; ++n)
            {
                const float along = juce::jmin (1.0f, (float) ++track.blended / (float) RenderTrack::kBlend);
                const float now = along * along * (3.0f - 2.0f * along);
                left[(size_t) n]  = afterL[(size_t) n] + (left[(size_t) n]  - afterL[(size_t) n]) * now;
                right[(size_t) n] = afterR[(size_t) n] + (right[(size_t) n] - afterR[(size_t) n]) * now;
            }
        }
        if (rampStep < 0.0f || rampStart < 1.0f)
            applyRamp (rampStart, rampStep, numSamples);
    }

    // Live input: always metered while armed, only heard when monitoring is on.
    const int  first  = Outside::slotOf (channel.input.load (std::memory_order_relaxed));
    const bool armed  = channel.armed.load (std::memory_order_relaxed);
    const bool listen = channel.monitor.load (std::memory_order_relaxed);
    if ((armed || listen) && input.data != nullptr && juce::isPositiveAndBelow (first, input.count) && input.data[first] != nullptr)
    {
        const float* inL = input.data[first] + input.offset;
        const bool stereo = channel.stereoInput.load (std::memory_order_relaxed)
                              && first + 1 < input.count && input.data[first + 1] != nullptr;
        const float* inR = stereo ? input.data[first + 1] + input.offset : inL;

        float peak = 0.0f;
        for (int n = 0; n < numSamples; ++n)
        {
            peak = std::max ({ peak, std::abs (inL[n]), std::abs (inR[n]) });
            if (listen)
            {
                left[(size_t) n]  += inL[n];
                right[(size_t) n] += inR[n];
            }
        }
        raiseMeter (channel.peakIn, peak);
    }

    NoteBuffer notes;
    if (track.usesNotes)
        collectNotes (track, context, from, numSamples, keys, notes);
    auto playing = context;
    playing.trackHasNotes = ! track.notes.empty();
    runDevices (track.devices, track.keys, track.knobs, playing, from, numSamples, notes);
    send (tracks, track, numSamples, position + channel.outLead, anySolo, mixL, mixR, around);
}

/** Some machines need to hear a little ahead. When playback starts or jumps, this feeds them what comes just before
    the first sample that will be heard, and throws away what comes out meanwhile. Nothing before `position` is played. */
void MixRenderer::preRoll (const std::vector<RenderTrack>& tracks, const PlayContext& context, juce::int64 position, int longest, bool anySolo, const RenderSurroundings& around) noexcept
{
    auto inside = context;   // nothing goes out of the computer that isn't in time
    inside.outside = nullptr;
    const RenderSurroundings quiet { around.master };
    droppedL.fill (0.0);
    droppedR.fill (0.0);
    for (int toGo = longest; toGo > 0;)
    {
        int count = std::min (toGo, kMaxBlock);
        for (const auto& track : tracks)   // a track joins in exactly when what it takes in has reached the start
            if (track.channel->starting && track.channel->lead < toGo)
                count = std::min (count, toGo - track.channel->lead);
        for (const auto& track : tracks)
        {
            auto& channel = *track.channel;
            if (channel.starting && channel.lead >= toGo)
            {
                renderTrack (tracks, track, inside, position - toGo, count, true, channel.startRamp, 1.0f / 200.0f, {}, {}, anySolo, droppedL.data(), droppedR.data(), quiet);
                channel.startRamp = juce::jmin (1.0f, channel.startRamp + (float) count / 200.0f);
            }
            if (channel.bus != nullptr)
            {
                channel.bus->left.fill (0.0);
                channel.bus->right.fill (0.0);
            }
            for (const auto& key : track.keys)
                if (key != nullptr)
                {
                    key->keyL.fill (0.0f);
                    key->keyR.fill (0.0f);
                }
        }
        toGo -= count;
    }
}

//==============================================================================
/** How early a way out wants its sound, compared with when it's heard at the Mix Bus. */
int MixRenderer::wantedBy (const std::vector<RenderTrack>& tracks, const RenderRoute& route, const RenderMaster* master) noexcept
{
    if (route.target >= 0)
    {
        const auto& target = tracks[(size_t) route.target];
        return target.channel->lead - (route.insert > 0 ? latencyOf (target.devices, route.insert) : 0);
    }
    if (master == nullptr || (route.target == RenderRoute::kMaster && route.insert < 0))
        return 0;
    // Past the Mix Bus: what goes straight out has to wait for the inserts everything else goes through.
    return -(route.insert >= 0 ? latencyOf (master->devices, route.insert) : master->latency());
}

void MixRenderer::updateTiming (const std::vector<RenderTrack>& tracks, const RenderMaster* master) noexcept
{
    compensate (tracks.size(),
                [&] (size_t i, auto&& visit) { for (const auto& route : tracks[i].routes) visit (wantedBy (tracks, route, master)); },
                [&] (size_t i) { return latencyOf (tracks[i].devices); },
                [&] (size_t i, Timing timing) { tracks[i].channel->lead = timing.lead; tracks[i].channel->outLead = timing.outLead; });
}

int MixRenderer::hardwareLead (const std::vector<RenderTrack>& tracks, const RenderMaster& master) noexcept
{
    updateTiming (tracks, &master);
    int longest = 0;
    for (const auto& track : tracks)
        for (const auto& device : track.devices)
            if (device->goesOutside && device->isOn())
                longest = std::max (longest, track.channel->lead);
    return longest;
}

void MixRenderer::render (const std::vector<RenderTrack>& tracks, const PlayContext& context, juce::int64 position, int numSamples,
                          bool playClips, float rampStart, float rampStep,
                          const float* const* inputs, int numInputs, int inputOffset, const NoteBuffer& keys,
                          double* mixL, double* mixR, const RenderSurroundings& around) noexcept
{
    jassert (numSamples <= kMaxBlock);

    bool anySolo = false;
    for (const auto& track : tracks)
    {
        auto& channel = *track.channel;
        channel.soloBefore = channel.solo.load (std::memory_order_relaxed);
        anySolo = anySolo || channel.soloBefore;
        channel.soloBefore = channel.soloBefore || channel.soloSafe.load (std::memory_order_relaxed);
        if (channel.bus != nullptr)
        {
            channel.bus->left.fill (0.0);
            channel.bus->right.fill (0.0);
        }
    }
    if (anySolo)
        for (const auto& track : tracks)
            for (const auto& route : track.routes)
                if (route.target >= 0 && route.insert < 0 && track.channel->soloBefore)
                    tracks[(size_t) route.target].channel->soloBefore = true;

    // From the end backwards: how early each track has to run, so that everything is heard together.
    int longest = 0;
    updateTiming (tracks, around.master);
    for (size_t i = tracks.size(); i-- > 0;)
    {
        const auto& track = tracks[i];
        auto& channel = *track.channel;
        channel.soloAfter = channel.solo.load (std::memory_order_relaxed);
        for (const auto& route : track.routes)
            if (route.target >= 0)
                channel.soloAfter = channel.soloAfter || tracks[(size_t) route.target].channel->soloAfter;

        const auto from = position + channel.lead;
        channel.starting = context.playing && playClips && channel.lead > 0 && from != channel.expectedAudio;
        channel.expectedAudio = context.playing ? from + numSamples : -1;
        if (channel.starting)
        {
            channel.startRamp = 0.0f;
            longest = std::max (longest, channel.lead);
            for (const auto& route : track.routes)
            {
                std::fill (route.state->lateL.begin(), route.state->lateL.end(), 0.0f);
                std::fill (route.state->lateR.begin(), route.state->lateR.end(), 0.0f);
            }
        }
    }
    if (longest > 0)
        preRoll (tracks, context, position, longest, anySolo, around);

    for (const auto& track : tracks)
    {
        // A track that runs early has faded in already.
        const bool early = track.channel->lead > 0;
        const float ramp = early && rampStep >= 0.0f ? 1.0f : rampStart;
        renderTrack (tracks, track, context, position, numSamples, playClips, ramp, rampStep, { inputs, numInputs, inputOffset }, keys, anySolo, mixL, mixR, around);
    }
}

} // namespace root
