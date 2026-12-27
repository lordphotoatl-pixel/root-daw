#include "Engine.h"
#include <cmath>

namespace root
{

static constexpr float kStartRamp = 1.0f / 32.0f;    // under 1 ms: hides a click, keeps the attack
static constexpr float kStopRamp  = 1.0f / 256.0f;
static constexpr int   kJumpOut   = 384;             // samples it takes to fade out before a jump
static constexpr int   kJumpIn    = 128;             // and in again: soft, but a beat right there still hits
static constexpr std::array<float, MixRenderer::kMaxBlock> kSilence {};

Engine::Engine()
{
    prepare (48000.0, 0);
    current = new RenderState();
}

Engine::~Engine()
{
    running = false;
    collectGarbage();
    delete pending.exchange (nullptr);
    delete current;
}

//==============================================================================
void Engine::setState (std::unique_ptr<RenderState> state)
{
    // If the audio thread hasn't picked up the previous state yet, it never will: free it here.
    delete pending.exchange (state.release(), std::memory_order_acq_rel);

    if (! running)
        adoptPendingState();

    collectGarbage();
}

void Engine::adoptPendingState() noexcept
{
    if (retiredFifo.getFreeSpace() < 1)
        return;   // try again next block
    if (playing && std::any_of (current->tracks.begin(), current->tracks.end(), [] (const RenderTrack& t) { return ! t.before.empty() && t.blended < RenderTrack::kBlend; }))
        return;   // still going over to the last change. One at a time

    if (auto* next = pending.exchange (nullptr, std::memory_order_acq_rel))
    {
        if (playing)
            for (size_t i = 0; i < next->tracks.size(); ++i)
            {
                auto& track = next->tracks[i];
                const auto same = [&] (const RenderTrack& t) { return t.channel == track.channel; };
                auto was = i < current->tracks.size() && same (current->tracks[i]) ? current->tracks.begin() + (std::ptrdiff_t) i : std::find_if (current->tracks.begin(), current->tracks.end(), same);
                if (was != current->tracks.end() && was->clips != track.clips)
                {
                    if (was->clips.empty())
                        track.before.swap (track.nothing);    // coming from silence is a change as well
                    else
                        track.before.swap (was->clips);
                }
            }
        const auto scope = retiredFifo.write (1);
        retired[(size_t) (scope.blockSize1 > 0 ? scope.startIndex1 : scope.startIndex2)] = current;
        current = next;
    }
}

void Engine::collectGarbage()
{
    if (! running)
        adoptPendingState();

    const auto scope = retiredFifo.read (retiredFifo.getNumReady());
    scope.forEach ([this] (int index) { delete std::exchange (retired[(size_t) index], nullptr); });
}

void Engine::stop()
{
    playing = false;
    countInRequest = 0;
}

juce::int64 Engine::getPlayhead() const
{
    const auto requested = seekRequest.load();
    return requested >= 0 ? requested : playhead.load();
}

//==============================================================================
void Engine::playKey (int pitch, float velocity) noexcept
{
    const juce::SpinLock::ScopedLockType lock (keyLock);
    const auto scope = keyFifo.write (1);
    if (scope.blockSize1 + scope.blockSize2 == 0)
        keysLost = true;   // nothing is listening. Let go of everything when it does.
    scope.forEach ([&] (int index) { keyEvents[(size_t) index] = { 0, pitch, velocity }; });
}

void Engine::handleIncomingMidiMessage (juce::MidiInput*, const juce::MidiMessage& message)
{
    const auto pitch = message.getNoteNumber();
    if (message.isNoteOn())
    {
        keysHeld.set ((size_t) pitch);
        keysSustained.reset ((size_t) pitch);
        playKey (pitch, juce::jmax (0.01f, message.getFloatVelocity()));
    }
    else if (message.isNoteOff())
    {
        keysHeld.reset ((size_t) pitch);
        if (pedal)
            keysSustained.set ((size_t) pitch);
        else
            playKey (pitch, 0.0f);
    }
    else if (message.isSustainPedalOn())
        pedal = true;
    else if (message.isSustainPedalOff())
    {
        pedal = false;
        for (size_t i = 0; i < 128; ++i)
            if (keysSustained[i] && ! keysHeld[i])
                playKey ((int) i, 0.0f);
        keysSustained.reset();
    }
    else if (message.isAllNotesOff() || message.isAllSoundOff())
        playKey (-1, 0.0f);
}

//==============================================================================
void Engine::prepare (double newRate, int latencySamples, int outputLatencySamples)
{
    outputLatency = juce::jmax (0, outputLatencySamples);
    sampleRate = newRate;
    latency = juce::jmax (0, latencySamples);
    clickDecay = std::exp (-1.0f / (0.012f * (float) newRate));
    clickLevel = 0.0f;
    mixer.prepare (newRate);
    loudness.prepare (newRate);
    masterRms.prepare (newRate);
}

void Engine::audioDeviceAboutToStart (juce::AudioIODevice* device)
{
    openBridge();
    const double oldRate = sampleRate;
    const double newRate = device->getCurrentSampleRate();
    prepare (newRate, device->getInputLatencyInSamples() + device->getOutputLatencyInSamples(), device->getOutputLatencyInSamples());

    if (std::abs (oldRate - newRate) > 0.01)
    {
        // Keep the same musical position. Clips are silent until the session reloads them at the new rate.
        const double scale = newRate / oldRate;
        const auto rescale = [scale] (juce::int64 value) { return (juce::int64) std::llround ((double) value * scale); };
        position = rescale (getPlayhead());
        playhead = position;
        seekRequest = -1;
        loopStart = rescale (loopStart);
        loopEnd = rescale (loopEnd);
        delete pending.exchange (new RenderState());
        adoptPendingState();
        if (onSampleRateChanged)
            juce::MessageManager::callAsync ([callback = onSampleRateChanged] { callback(); });
    }
    running = true;
}

void Engine::audioDeviceStopped()
{
    running = false;
}

void Engine::audioDeviceIOCallbackWithContext (const float* const* inputs, int numInputs, float* const* outputs, int numOutputs,
                                               int numSamples, const juce::AudioIODeviceCallbackContext&)
{
    process (inputs, numInputs, outputs, numOutputs, numSamples);
}

//==============================================================================
void Engine::makeClicks (juce::int64 from, int numSamples) noexcept
{
    const double beat = samplesPerBeat (sampleRate, bpm, beatUnit);
    auto index = (juce::int64) std::ceil (((double) from - 0.5) / beat);
    auto next  = (juce::int64) std::llround ((double) index * beat);

    for (int n = 0; n < numSamples; ++n)
    {
        if (from + n == next)
        {
            const bool accent = index % juce::jmax (1, beatsPerBar.load()) == 0;
            clickPhase = 0.0;
            clickStep  = juce::MathConstants<double>::twoPi * (accent ? 1760.0 : 1175.0) / sampleRate;
            clickLevel = accent ? 0.45f : 0.3f;
            next = (juce::int64) std::llround ((double) ++index * beat);
        }
        if (clickLevel > 1.0e-4f)
        {
            clicks[(size_t) n] = (float) std::sin (clickPhase) * clickLevel;
            clickPhase += clickStep;
            clickLevel *= clickDecay;
            clicksUntil = kClickLine;
        }
    }
}

void Engine::addClicks (int late, int numSamples) noexcept
{
    if (clicksUntil <= 0)
        return;
    clicksUntil -= numSamples;
    late = juce::jlimit (0, kClickLine - 1, late);
    const float gain = masterGain;
    for (int n = 0; n < numSamples; ++n)
    {
        clickLine[(size_t) clickAt] = clicks[(size_t) n];
        const double value = clickLine[(size_t) ((clickAt - late) & (kClickLine - 1))] * gain;
        clickAt = (clickAt + 1) & (kClickLine - 1);
        mixL[(size_t) n] += value;
        mixR[(size_t) n] += value;
    }
}

//==============================================================================
void Engine::startPing (int outSlot, int inSlot)
{
    pingResult = kPinging;
    pingWanted = outSlot * 1000 + inSlot;
}

/** Listens to the room for a tenth of a second, sends one click, and finds the loudest moment of the half second after it. */
void Engine::ping (int numSamples) noexcept
{
    if (const int wanted = pingWanted.exchange (-1); wanted >= 0)
    {
        pingOut = wanted / 1000;
        pingIn = wanted % 1000;
        pingAt = -(int) (sampleRate * 0.1);
        pingNoise = pingPeak = 0.0f;
        pingBest = -1;
        pingListening = true;
    }
    if (! pingListening)
        return;
    const float* in = outside.in (pingIn);
    for (int n = 0; n < numSamples; ++n, ++pingAt)
    {
        const float heard = in != nullptr ? std::abs (in[n]) : 0.0f;
        if (pingAt == 0)
            outside.out (pingOut)[n] += 0.7f;
        if (pingAt < 0)
            pingNoise = juce::jmax (pingNoise, heard);
        else if (heard > pingPeak)
        {
            pingPeak = heard;
            pingBest = pingAt;
        }
    }
    if (pingAt > (int) (sampleRate * 0.5))
    {
        pingListening = false;
        pingResult = pingPeak > juce::jmax (0.003f, pingNoise * 4.0f) ? pingBest : -1;
    }
}

void Engine::playPreview (AudioDataPtr next)
{
    AudioDataPtr old;                                 // let go of out here, after the lock
    const juce::SpinLock::ScopedLockType lock (previewLock);
    old = std::exchange (previewNext, std::move (next));
    previewWaiting = true;
    previewing = previewNext != nullptr;
}

void Engine::addPreview (int numSamples) noexcept
{
    const juce::SpinLock::ScopedTryLockType lock (previewLock);
    if (! lock.isLocked())
        return;                                       // it's being changed this very moment: a gap no longer than one block
    const float step = (float) (100.0 / sampleRate);
    for (int n = 0; n < numSamples; ++n)
    {
        if (previewWaiting && previewGain <= 0.0f)
        {
            std::swap (previewNow, previewNext);
            previewWaiting = false;
            previewAt = 0;
        }
        const auto* data = previewNow.get();
        const int length = data != nullptr ? data->buffer.getNumSamples() : 0;
        if (length == 0 || previewAt >= length)
        {
            previewGain = 0.0f;
            if (! previewWaiting)
            {
                previewing = false;
                return;
            }
            continue;
        }
        const bool leaving = previewWaiting || length - previewAt < (int) (1.0f / step);
        previewGain = juce::jlimit (0.0f, 1.0f, previewGain + (leaving ? -step : step));
        mixL[(size_t) n] += previewGain * data->buffer.getSample (0, previewAt);
        mixR[(size_t) n] += previewGain * data->buffer.getSample (data->buffer.getNumChannels() - 1, previewAt);
        ++previewAt;
    }
}

/** Trades the mix for the reference, or back, in a fortieth of a second. */
void Engine::swapInReference (int numSamples, bool rolling) noexcept
{
    const auto* data = current->reference.get();
    const bool wanted = hearReference && data != nullptr && data->buffer.getNumSamples() > 0 && std::abs (data->sampleRate - sampleRate) < 0.01;
    if (! wanted && referenceShare <= 0.0f)
        return;
    if (data == nullptr || data->buffer.getNumSamples() == 0)
    {
        referenceShare = 0.0f;
        return;
    }
    const auto length = (juce::int64) data->buffer.getNumSamples();
    const float *left = data->buffer.getReadPointer (0), *right = data->buffer.getReadPointer (data->buffer.getNumChannels() - 1);
    const float step = (float) (40.0 / sampleRate), gain = referenceGain;
    auto from = referencePosition.load();
    const auto started = from;
    from = juce::jlimit ((juce::int64) 0, length - 1, from);
    for (int n = 0; n < numSamples; ++n)
    {
        referenceShare = juce::jlimit (0.0f, 1.0f, referenceShare + (wanted ? step : -step));
        const float l = rolling ? left[from] * gain : 0.0f, r = rolling ? right[from] * gain : 0.0f;
        if (rolling && ++from >= length)
            from = 0;
        mixL[(size_t) n] += referenceShare * (l - mixL[(size_t) n]);
        mixR[(size_t) n] += referenceShare * (r - mixR[(size_t) n]);
    }
    auto expected = started;
    referencePosition.compare_exchange_strong (expected, from);    // unless someone has just moved it
}

//==============================================================================
void Engine::openBridge()
{
    if (bridgeOwner != nullptr)
        return;
    bridgeIn.assign ((size_t) (kLongestBridged * Outside::kBridgeChannels), 0.0f);
    bridgeOut.assign (bridgeIn.size(), 0.0f);
    bridgeOwner = Bridge::open();
    bridge = bridgeOwner.get();
}

void Engine::readBridge (Bridge& b, int numSamples) noexcept
{
    for (int lane = 0; lane < Bridge::kLanes; ++lane)
    {
        float* left = bridgeIn.data() + 2 * lane * kLongestBridged;
        const bool alive = bridgeReaders[(size_t) lane].read (b.getRing (Bridge::toRoot, lane), left, left + kLongestBridged, numSamples, sampleRate);
        slotsIn[(size_t) (Outside::kInterface + 2 * lane)]     = alive ? left : nullptr;
        slotsIn[(size_t) (Outside::kInterface + 2 * lane + 1)] = alive ? left + kLongestBridged : nullptr;
    }
    std::fill (bridgeOut.begin(), bridgeOut.end(), 0.0f);
}

void Engine::writeBridge (Bridge& b, int numSamples) noexcept
{
    for (int lane = 0; lane < Bridge::kLanes; ++lane)
        if (auto& hold = bridgeHold[(size_t) lane]; hold > 0)
        {
            const float* left = bridgeOut.data() + 2 * lane * kLongestBridged;
            b.write (Bridge::fromRoot, lane, left, left + kLongestBridged, numSamples, sampleRate);
            hold -= numSamples;
        }
}

//==============================================================================
void Engine::record (RecordPass& pass, int numSamples) noexcept
{
    if (pass.startSample.load() < 0)
        pass.startSample = position;

    for (auto& take : pass.takes)
    {
        if (take.fromMix)
            continue;   // once there is a mix
        const auto channel = [&] (int slot) -> const float*
        {
            const auto* in = slot >= 0 ? outside.in (slot) : nullptr;
            return in != nullptr ? in : kSilence.data();
        };
        const int slot = Outside::slotOf (take.input);
        const float* data[] = { channel (slot), channel (slot + 1), nullptr };
        if (take.writer != nullptr && ! take.writer->write (data, numSamples))
            pass.lostAudio = true;
    }
    pass.samplesWritten += numSamples;
}

void Engine::recordMix (RecordPass& pass, int numSamples) noexcept
{
    std::array<float, MixRenderer::kMaxBlock> left, right;
    for (auto& take : pass.takes)
        if (take.fromMix && take.writer != nullptr)
        {
            for (int n = 0; n < numSamples; ++n)
            {
                left[(size_t) n]  = (float) mixL[(size_t) n];
                right[(size_t) n] = (float) mixR[(size_t) n];
            }
            const float* data[] = { left.data(), right.data(), nullptr };
            if (! take.writer->write (data, numSamples))
                pass.lostAudio = true;
        }
}

void Engine::process (const float* const* inputs, int numInputs, float* const* outputs, int numOutputs, int numSamples) noexcept
{
    const juce::ScopedNoDenormals noDenormals;
    adoptPendingState();

    // After Stop, let the short fade-out finish before jumping, so the jump can't click. In the middle of playing, see below.
    const bool nowPlaying = playing;
    if (nowPlaying ? ! wasPlaying : ramp <= 0.0f)
    {
        if (const auto target = seekRequest.exchange (-1); target >= 0)
        {
            position = target;
            ramp = 0.0f;
            needsRunIn = nowPlaying;
        }
    }
    if (const auto countIn = countInRequest.exchange (-1); countIn >= 0)
    {
        countInLeft = countIn;
        countInPosition = 0;
    }

    auto* pass = current->recording.get();
    const bool recording = pass != nullptr && pass->active.load();
    if (nowPlaying && ! wasPlaying)
    {
        ramp = 0.0f;
        loudness.reset();
        needsRunIn = true;
    }
    if (nowPlaying)
        fadeOffset = 0;
    else
    {
        clickLevel = 0.0f;
        needsRunIn = false;
        runInLeft = 0;
        if (wasPlaying)
        {
            std::fill (clickLine.begin(), clickLine.end(), 0.0f);
            clicksUntil = 0;
        }
    }
    wasPlaying = nowPlaying;

    NoteBuffer keys;
    if (keysLost.exchange (false))
        keys.add ({ 0, -1, 0.0f });
    {
        const auto scope = keyFifo.read (juce::jmin (keyFifo.getNumReady(), 64));
        scope.forEach ([&] (int index) { keys.add (keyEvents[(size_t) index]); });
    }

    for (int slot = 0; slot < Outside::kInterface; ++slot)
        slotsIn[(size_t) slot] = inputs != nullptr && slot < numInputs ? inputs[slot] : nullptr;
    auto* bridging = numSamples <= kLongestBridged ? bridge.load() : nullptr;
    if (bridging != nullptr)
        readBridge (*bridging, numSamples);
    outside.inputs = slotsIn.data();
    outside.numInputs = Outside::kSlots;

    const int masterLate = current->master.latency();
    int needed = needsRunIn ? MixRenderer::hardwareLead (current->tracks, current->master) : 0;
    float peakL = 0.0f, peakR = 0.0f, beforeL = 0.0f, beforeR = 0.0f;

    for (int done = 0; done < numSamples;)
    {
        int count = juce::jmin (numSamples - done, MixRenderer::kMaxBlock);
        const bool counting = nowPlaying && countInLeft > 0;

        // A jump while playing: down to silence, over to the new place, and up again.
        bool leaving = nowPlaying && seekRequest >= 0 && ! playheadHeld;
        if (leaving && (jumpGain <= 0.0f || recording))
        {
            if (const auto target = seekRequest.exchange (-1); target >= 0)
            {
                position = target;
                ramp = 0.0f;
                needsRunIn = true;
                needed = MixRenderer::hardwareLead (current->tracks, current->master);
            }
            leaving = false;
        }
        if (leaving)
            count = juce::jmin (count, juce::jmax (1, (int) std::ceil (jumpGain * (float) kJumpOut)));

        // Hardware needs a moment before it gives anything back. That moment comes out of the end of the count-in,
        // or else playback starts that much later. Meanwhile only what goes out to the hardware is let through.
        if (nowPlaying && needsRunIn)
        {
            if (! counting || countInLeft <= needed)
            {
                runInLeft = counting ? (int) countInLeft : needed;
                needsRunIn = false;
            }
            else
                count = (int) juce::jmin ((juce::int64) count, countInLeft - needed);
        }
        const bool runningIn = nowPlaying && runInLeft > 0;
        const bool rolling   = nowPlaying && ! counting && ! runningIn;
        if (counting)
            count = (int) juce::jmin ((juce::int64) count, countInLeft);
        if (runningIn)
            count = juce::jmin (count, runInLeft);

        // Takes go round the loop that was set when recording began, so changing it can't tear them apart.
        const auto wrapAt = recording ? pass->loopTo : loopEnd.load(), wrapTo = recording ? pass->loopFrom : loopStart.load();
        const bool looping = rolling && (recording || loopOn) && wrapAt > wrapTo && position < wrapAt;
        if (looping)
            count = (int) juce::jmin ((juce::int64) count, wrapAt - position);

        std::fill_n (mixL.data(), count, 0.0);
        std::fill_n (mixR.data(), count, 0.0);
        std::fill_n (clicks.data(), count, 0.0f);
        outside.inputOffset = done;
        outside.begin();
        ping (count);

        const bool  fadingOut = ! nowPlaying && ramp > 0.0f;
        const float step = rolling ? kStartRamp : runningIn ? 0.0f : -kStopRamp;
        const auto heardAt = position + fadeOffset - runInLeft;
        auto context = MixRenderer::contextAt (heardAt, sampleRate, bpm, rolling || runningIn, beatsPerBar, beatUnit);
        context.outside = &outside;
        mixer.render (current->tracks, context, heardAt, count, rolling || fadingOut || runningIn, ramp, step,
                      slotsIn.data(), Outside::kSlots, done, keys, mixL.data(), mixR.data(), { &current->master, &outside, runningIn });
        if (runningIn)
        {
            std::fill_n (mixL.data(), count, 0.0);
            std::fill_n (mixR.data(), count, 0.0);
            runInLeft -= count;
        }
        if (leaving || jumpGain < 1.0f)
            for (int n = 0; n < count; ++n)
            {
                jumpGain = juce::jlimit (0.0f, 1.0f, jumpGain + (leaving ? -1.0f / (float) kJumpOut : 1.0f / (float) kJumpIn));
                const double gain = jumpGain * jumpGain * (3.0f - 2.0f * jumpGain);
                mixL[(size_t) n] *= gain;
                mixR[(size_t) n] *= gain;
            }
        mixer.processMaster (current->master, context, heardAt, count, mixL.data(), mixR.data());

        if (counting)
        {
            makeClicks (countInPosition, count);
            countInPosition += count;
            countInLeft -= count;
        }
        else if (rolling)
        {
            if (recording)
            {
                record (*pass, count);
                for (auto& take : pass->noteTakes)
                    for (int i = 0; i < keys.count; ++i)
                        if (const int at = take->count; at < (int) take->events.size())   // what they heard as they played left Root a little earlier
                        {
                            take->events[(size_t) at] = { pass->startSample + pass->samplesWritten - count - outputLatency - pass->heardLate, keys.events[(size_t) i].pitch, keys.events[(size_t) i].velocity };
                            take->count = at + 1;
                        }
            }
            if (metronome)
                makeClicks (position, count);
            position += count;
            if (looping && position >= wrapAt)
                position = wrapTo;
        }
        keys.count = 0;   // only the first part of the block plays them
        if (fadingOut)
            fadeOffset += count;
        if (rolling || fadingOut)
            ramp = juce::jlimit (0.0f, 1.0f, ramp + step * (float) count);

        for (int n = 0; n < count; ++n)
        {
            beforeL = juce::jmax (beforeL, (float) std::abs (mixL[(size_t) n]));
            beforeR = juce::jmax (beforeR, (float) std::abs (mixR[(size_t) n]));
        }
        mixer.applyMasterGain (current->master, masterGain, heardAt, count, mixL.data(), mixR.data());
        masterRms.process (mixL.data(), mixR.data(), count);
        if (rolling)
            loudness.process (mixL.data(), mixR.data(), count);
        if (rolling && recording)
            recordMix (*pass, count);
        addClicks (masterLate, count);
        for (int n = 0; n < count; ++n)
        {
            peakL = juce::jmax (peakL, (float) std::abs (mixL[(size_t) n]));
            peakR = juce::jmax (peakR, (float) std::abs (mixR[(size_t) n]));
            seenL[(size_t) n] = (float) mixL[(size_t) n];
            seenR[(size_t) n] = (float) mixR[(size_t) n];
        }

        if (bridging != nullptr)
            for (int ch = 0; ch < Outside::kBridgeChannels; ++ch)
                if (const int slot = Outside::kInterface + ch; outside.isUsed (slot))
                {
                    std::copy_n (outside.out (slot), count, bridgeOut.data() + ch * kLongestBridged + done);
                    bridgeHold[(size_t) ch / 2] = (int) sampleRate;
                }

        mixScope.write (seenL.data(), seenR.data(), count);
        swapInReference (count, rolling);
        addPreview (count);

        // Out of the computer: the mix on its pair, and whatever goes straight out on its own.
        if (numOutputs == 1)
        {
            if (outputs[0] != nullptr)
                for (int n = 0; n < count; ++n)
                    outputs[0][done + n] = juce::jlimit (-1.0f, 1.0f, (float) (0.5 * (mixL[(size_t) n] + mixR[(size_t) n])) + (outside.isUsed (0) ? outside.out (0)[n] : 0.0f));
        }
        else
        {
            const int main = juce::isPositiveAndBelow (mainOutput.load() + 1, numOutputs) ? juce::jmax (0, mainOutput.load()) : 0;
            for (int ch = 0; ch < numOutputs; ++ch)
            {
                if (outputs[ch] == nullptr)
                    continue;
                const double* mix = ch == main ? mixL.data() : ch == main + 1 ? mixR.data() : nullptr;
                const float* direct = ch < Outside::kInterface && outside.isUsed (ch) ? outside.out (ch) : nullptr;
                for (int n = 0; n < count; ++n)
                    outputs[ch][done + n] = juce::jlimit (-1.0f, 1.0f, (mix != nullptr ? (float) mix[n] : 0.0f) + (direct != nullptr ? direct[n] : 0.0f));
            }
        }
        done += count;
    }

    if (bridging != nullptr)
        writeBridge (*bridging, numSamples);

    raiseMeter (masterPeakL, peakL);
    raiseMeter (masterPeakR, peakR);
    raiseMeter (masterBeforeL, beforeL);
    raiseMeter (masterBeforeR, beforeR);
    countingIn = nowPlaying && countInLeft > 0;
    playhead = position;
}

} // namespace root
