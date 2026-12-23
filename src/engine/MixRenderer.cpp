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

void MixRenderer::runDevices (const RenderTrack& track, PlayContext context, juce::int64 position, int numSamples, const NoteBuffer& keys) noexcept
{
    NoteBuffer notes;
    if (track.usesNotes)
        collectNotes (track, context, position, numSamples, keys, notes);
    context.trackHasNotes = ! track.notes.empty();
    for (const auto& device : track.devices)
    {
        context.beat = (double) position / context.rate * context.bpm / 60.0;
        device->process (left.data(), right.data(), numSamples, context, notes);
        position -= device->latency();   // the sound is that much later from here on
    }
}

void MixRenderer::processMaster (const std::vector<DeviceNodePtr>& devices, const PlayContext& context, int numSamples,
                                 double* mixL, double* mixR) noexcept
{
    if (devices.empty())
        return;
    for (int n = 0; n < numSamples; ++n)
    {
        left[(size_t) n]  = (float) mixL[n];
        right[(size_t) n] = (float) mixR[n];
    }
    NoteBuffer none;
    for (const auto& device : devices)
        device->process (left.data(), right.data(), numSamples, context, none);
    std::copy_n (left.data(),  numSamples, mixL);
    std::copy_n (right.data(), numSamples, mixR);
}

void MixRenderer::render (const std::vector<RenderTrack>& tracks, const PlayContext& context, juce::int64 position, int numSamples,
                          bool playClips, float rampStart, float rampStep,
                          const float* const* inputs, int numInputs, int inputOffset, const NoteBuffer& keys,
                          double* mixL, double* mixR) noexcept
{
    jassert (numSamples <= kMaxBlock);

    bool anySolo = false;
    for (const auto& track : tracks)
        anySolo = anySolo || track.channel->solo.load (std::memory_order_relaxed);

    for (const auto& track : tracks)
    {
        auto& channel = *track.channel;

        // Some machines need to hear a little ahead. Their track runs that much early, so it still comes out in time.
        int early = 0;
        for (const auto& device : track.devices)
            early += device->latency();
        const auto from = position + early;
        const bool starting = context.playing && playClips && early > 0 && from != channel.expectedAudio;
        if (starting)
        {
            // Fill the machines with what comes just before, and throw away what they put out meanwhile.
            float ramp = 0.0f;
            for (int done = 0; done < early;)
            {
                const int count = std::min (early - done, kMaxBlock);
                std::fill_n (left.data(),  count, 0.0f);
                std::fill_n (right.data(), count, 0.0f);
                for (const auto& clip : track.clips)
                    addClip (clip, position + done, count, left.data(), right.data());
                applyRamp (ramp, 1.0f / 200.0f, count);
                ramp = juce::jmin (1.0f, ramp + (float) count / 200.0f);
                runDevices (track, context, position + done, count, {});
                done += count;
            }
        }
        channel.expectedAudio = context.playing ? from + numSamples : -1;

        std::fill_n (left.data(),  numSamples, 0.0f);
        std::fill_n (right.data(), numSamples, 0.0f);
        if (playClips)
        {
            for (const auto& clip : track.clips)
                addClip (clip, from, numSamples, left.data(), right.data());
            if (rampStep < 0.0f || (rampStart < 1.0f && early == 0))
                applyRamp (rampStart, rampStep, numSamples);
        }

        // Live input: always metered while armed, only heard when monitoring is on.
        const int  first  = channel.input.load (std::memory_order_relaxed);
        const bool armed  = channel.armed.load (std::memory_order_relaxed);
        const bool listen = channel.monitor.load (std::memory_order_relaxed);
        if ((armed || listen) && inputs != nullptr && juce::isPositiveAndBelow (first, numInputs) && inputs[first] != nullptr)
        {
            const float* inL = inputs[first] + inputOffset;
            const bool stereo = channel.stereoInput.load (std::memory_order_relaxed)
                                  && first + 1 < numInputs && inputs[first + 1] != nullptr;
            const float* inR = stereo ? inputs[first + 1] + inputOffset : inL;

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

        runDevices (track, context, from, numSamples, keys);

        // Constant-power pan, unity at centre.
        const bool  silent = channel.mute.load (std::memory_order_relaxed)
                               || (anySolo && ! channel.solo.load (std::memory_order_relaxed));
        const float gain   = silent ? 0.0f : channel.gain.load (std::memory_order_relaxed);
        const float angle  = (juce::jlimit (-1.0f, 1.0f, channel.pan.load (std::memory_order_relaxed)) + 1.0f)
                               * juce::MathConstants<float>::pi * 0.25f;
        const float targetL = gain * std::cos (angle) * juce::MathConstants<float>::sqrt2;
        const float targetR = gain * std::sin (angle) * juce::MathConstants<float>::sqrt2;

        if (channel.currentL < 0.0f)   // first block: start at the right level
        {
            channel.currentL = targetL;
            channel.currentR = targetR;
        }

        float peakL = 0.0f, peakR = 0.0f;
        for (int n = 0; n < numSamples; ++n)
        {
            channel.currentL += smoothing * (targetL - channel.currentL);
            channel.currentR += smoothing * (targetR - channel.currentR);
            const float l = left[(size_t) n]  * channel.currentL;
            const float r = right[(size_t) n] * channel.currentR;
            peakL = std::max (peakL, std::abs (l));
            peakR = std::max (peakR, std::abs (r));
            mixL[n] += l;
            mixR[n] += r;
        }
        raiseMeter (channel.peakL, peakL);
        raiseMeter (channel.peakR, peakR);
    }
}

} // namespace root
