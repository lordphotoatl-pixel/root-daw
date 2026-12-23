#include "Engine.h"
#include <cmath>

namespace root
{

static constexpr float kStartRamp = 1.0f / 32.0f;    // under 1 ms: hides a click, keeps the attack
static constexpr float kStopRamp  = 1.0f / 256.0f;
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

    if (auto* next = pending.exchange (nullptr, std::memory_order_acq_rel))
    {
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
}

void Engine::audioDeviceAboutToStart (juce::AudioIODevice* device)
{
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
void Engine::addClicks (juce::int64 from, int numSamples) noexcept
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
            const double value = std::sin (clickPhase) * clickLevel;
            clickPhase += clickStep;
            clickLevel *= clickDecay;
            mixL[(size_t) n] += value;
            mixR[(size_t) n] += value;
        }
    }
}

void Engine::record (RecordPass& pass, const float* const* inputs, int numInputs, int offset, int numSamples) noexcept
{
    if (pass.startSample.load() < 0)
        pass.startSample = position;

    for (auto& take : pass.takes)
    {
        const auto channel = [&] (int index) -> const float*
        {
            return inputs != nullptr && juce::isPositiveAndBelow (index, numInputs) && inputs[index] != nullptr
                     ? inputs[index] + offset : kSilence.data();
        };
        const float* data[] = { channel (take.input), channel (take.input + 1), nullptr };
        if (take.writer != nullptr && ! take.writer->write (data, numSamples))
            pass.lostAudio = true;
    }
    pass.samplesWritten += numSamples;
}

void Engine::process (const float* const* inputs, int numInputs, float* const* outputs, int numOutputs, int numSamples) noexcept
{
    const juce::ScopedNoDenormals noDenormals;
    adoptPendingState();

    // After Stop, let the short fade-out finish before jumping, so the jump can't click.
    const bool nowPlaying = playing;
    if (nowPlaying || ramp <= 0.0f)
    {
        if (const auto target = seekRequest.exchange (-1); target >= 0)
        {
            position = target;
            ramp = 0.0f;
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
    }
    if (nowPlaying)
        fadeOffset = 0;
    else
        clickLevel = 0.0f;
    wasPlaying = nowPlaying;

    NoteBuffer keys;
    if (keysLost.exchange (false))
        keys.add ({ 0, -1, 0.0f });
    {
        const auto scope = keyFifo.read (juce::jmin (keyFifo.getNumReady(), 64));
        scope.forEach ([&] (int index) { keys.add (keyEvents[(size_t) index]); });
    }

    float peakL = 0.0f, peakR = 0.0f;

    for (int done = 0; done < numSamples;)
    {
        int count = juce::jmin (numSamples - done, MixRenderer::kMaxBlock);
        const bool counting = nowPlaying && countInLeft > 0;
        const bool rolling  = nowPlaying && ! counting;
        if (counting)
            count = (int) juce::jmin ((juce::int64) count, countInLeft);

        // Takes go round the loop that was set when recording began, so changing it can't tear them apart.
        const auto wrapAt = recording ? pass->loopTo : loopEnd.load(), wrapTo = recording ? pass->loopFrom : loopStart.load();
        const bool looping = rolling && (recording || loopOn) && wrapAt > wrapTo && position < wrapAt;
        if (looping)
            count = (int) juce::jmin ((juce::int64) count, wrapAt - position);

        std::fill_n (mixL.data(), count, 0.0);
        std::fill_n (mixR.data(), count, 0.0);

        const bool  fadingOut = ! nowPlaying && ramp > 0.0f;
        const float step = rolling ? kStartRamp : -kStopRamp;
        const auto heardAt = position + fadeOffset;
        const auto context = MixRenderer::contextAt (heardAt, sampleRate, bpm, rolling, beatsPerBar, beatUnit);
        mixer.render (current->tracks, context, heardAt, count, rolling || fadingOut, ramp, step,
                      inputs, numInputs, done, keys, mixL.data(), mixR.data());
        mixer.processMaster (current->master, context, heardAt, count, mixL.data(), mixR.data());

        if (counting)
        {
            addClicks (countInPosition, count);
            countInPosition += count;
            countInLeft -= count;
        }
        else if (rolling)
        {
            if (recording)
            {
                record (*pass, inputs, numInputs, done, count);
                for (auto& take : pass->noteTakes)
                    for (int i = 0; i < keys.count; ++i)
                        if (const int at = take->count; at < (int) take->events.size())   // what they heard as they played left Root a little earlier
                        {
                            take->events[(size_t) at] = { pass->startSample + pass->samplesWritten - count - outputLatency, keys.events[(size_t) i].pitch, keys.events[(size_t) i].velocity };
                            take->count = at + 1;
                        }
            }
            if (metronome)
                addClicks (position, count);
            position += count;
            if (looping && position >= wrapAt)
                position = wrapTo;
        }
        keys.count = 0;   // only the first part of the block plays them
        if (fadingOut)
            fadeOffset += count;
        if (rolling || fadingOut)
            ramp = juce::jlimit (0.0f, 1.0f, ramp + step * (float) count);

        mixer.applyMasterGain (current->master, masterGain, heardAt, count, mixL.data(), mixR.data());
        if (rolling)
            loudness.process (mixL.data(), mixR.data(), count);
        for (int n = 0; n < count; ++n)
        {
            const auto l = (float) mixL[(size_t) n];
            const auto r = (float) mixR[(size_t) n];
            seenL[(size_t) n] = l;
            seenR[(size_t) n] = r;
            peakL = juce::jmax (peakL, std::abs (l));
            peakR = juce::jmax (peakR, std::abs (r));

            if (numOutputs == 1 && outputs[0] != nullptr)
                outputs[0][done + n] = juce::jlimit (-1.0f, 1.0f, 0.5f * (l + r));
            if (numOutputs > 1)
            {
                if (outputs[0] != nullptr) outputs[0][done + n] = juce::jlimit (-1.0f, 1.0f, l);
                if (outputs[1] != nullptr) outputs[1][done + n] = juce::jlimit (-1.0f, 1.0f, r);
            }
        }
        scope.write (seenL.data(), seenR.data(), count);
        done += count;
    }

    for (int ch = 2; ch < numOutputs; ++ch)
        if (outputs[ch] != nullptr)
            std::fill_n (outputs[ch], numSamples, 0.0f);

    raiseMeter (masterPeakL, peakL);
    raiseMeter (masterPeakR, peakR);
    countingIn = nowPlaying && countInLeft > 0;
    playhead = position;
}

} // namespace root
