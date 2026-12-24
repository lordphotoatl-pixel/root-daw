#include "MixCheck.h"

namespace root
{

Profiler::Profiler (double sampleRate) : rate (sampleRate), window ((size_t) kSize), collected ((size_t) kSize * 2), work ((size_t) kSize * 2)
{
    meter.prepare (rate);
    juce::dsp::WindowingFunction<float>::fillWindowingTables (window.data(), (size_t) kSize, juce::dsp::WindowingFunction<float>::hann, false);
}

void Profiler::process (const float* left, const float* right, int count)
{
    meter.process (left, right, count);
    for (int n = 0; n < count; ++n)
    {
        collected[(size_t) filled] = left[n];
        collected[(size_t) (kSize + filled)] = right[n];
        if (++filled == kSize)
            look();
    }
}

void Profiler::look()
{
    filled = 0;
    ++looks;
    for (const size_t from : { (size_t) 0, (size_t) kSize })
    {
        for (size_t n = 0; n < (size_t) kSize; ++n)
            work[n] = collected[from + n] * window[n];
        std::fill (work.begin() + kSize, work.end(), 0.0f);
        fft.performFrequencyOnlyForwardTransform (work.data(), true);
        const double width = rate / kSize;
        for (size_t band = 0; band < energy.size(); ++band)
        {
            const double centre = SoundProfile::frequencyOf ((int) band), low = centre * std::exp2 (-1.0 / 12.0) / width, high = centre * std::exp2 (1.0 / 12.0) / width;
            if (high > kSize / 2)
                break;
            // Low down a band is narrower than one step of the transform, so it takes its share of what's there.
            double sum = 0.0;
            for (int bin = (int) std::floor (low + 0.5); bin <= (int) std::floor (high + 0.5); ++bin)
            {
                const double share = juce::jmin (high, bin + 0.5) - juce::jmax (low, bin - 0.5);
                sum += share * work[(size_t) bin] * (double) work[(size_t) bin];
            }
            energy[band] += sum;
        }
    }
}

SoundProfile Profiler::finish()
{
    if (filled > kSize / 8 || looks == 0)
    {
        for (int n = filled; n < kSize; ++n)
            collected[(size_t) n] = collected[(size_t) (kSize + n)] = 0.0f;
        look();
    }
    SoundProfile p;
    p.loudness = meter.getIntegrated();
    p.truePeakDb = meter.getTruePeak();
    // So that a full-scale sine reads 0 dB, and then at 0 LUFS.
    const double scale = 1.0 / (looks * 2.0 * kSize * (double) kSize / 16.0 * 1.5);
    for (size_t band = 0; band < energy.size(); ++band)
        p.bands[band] = (float) (10.0 * std::log10 (energy[band] * scale + 1.0e-12)) - (p.isSilent() ? 0.0f : p.loudness);
    return p;
}

//==============================================================================
MixCheck::MixCheck() : Thread ("Root mix check") {}
MixCheck::~MixCheck()    { stop(); }

void MixCheck::stop()
{
    stopThread (10000);
    cancelPendingUpdate();
    mix = {};
    onDone = nullptr;
}

void MixCheck::start (RenderMix newMix, double sampleRate, double seconds, std::function<void (const SoundProfile&)> done)
{
    stop();
    mix = std::move (newMix);
    rate = sampleRate;
    length = seconds;
    onDone = std::move (done);
    progress = 0.0;
    startThread();
}

void MixCheck::run()
{
    const juce::ScopedNoDenormals noDenormals;
    MixRenderer mixer;
    mixer.prepare (rate);
    Profiler profiler (rate);
    std::array<double, MixRenderer::kMaxBlock> mixL {}, mixR {};
    std::array<float, MixRenderer::kMaxBlock> left {}, right {};
    const auto end = (juce::int64) (length * rate);
    for (juce::int64 at = 0; at < end;)
    {
        if (threadShouldExit())
            return;
        const int count = (int) juce::jmin ((juce::int64) MixRenderer::kMaxBlock, end - at);
        mixL.fill (0.0);
        mixR.fill (0.0);
        const auto context = MixRenderer::contextAt (at, rate, mix.bpm, true, mix.beatsPerBar, mix.beatUnit);
        mixer.render (mix.tracks, context, at, count, true, 1.0f, 0.0f, nullptr, 0, 0, NoteBuffer(), mixL.data(), mixR.data(), { &mix.master });
        mixer.processMaster (mix.master, context, at, count, mixL.data(), mixR.data());
        mixer.applyMasterGain (mix.master, mix.masterGain, at, count, mixL.data(), mixR.data());
        for (int n = 0; n < count; ++n)
        {
            left[(size_t) n] = (float) mixL[(size_t) n];
            right[(size_t) n] = (float) mixR[(size_t) n];
        }
        profiler.process (left.data(), right.data(), count);
        at += count;
        progress = (double) at / (double) end;
    }
    result = profiler.finish();
    triggerAsyncUpdate();
}

void MixCheck::handleAsyncUpdate()
{
    stopThread (10000);
    mix = {};                        // plugins must go on this thread
    const auto done = std::exchange (onDone, nullptr);
    if (done != nullptr)
        done (result);
}

} // namespace root
