#pragma once

#include "Session.h"
#include <juce_dsp/juce_dsp.h>

namespace root
{

/** What a whole song sounds like, in numbers: to hold one against another. */
struct SoundProfile
{
    static constexpr int kBands = 60;                // a sixth of an octave each, from 20 Hz
    float loudness = Loudness::kSilence, truePeakDb = Loudness::kSilence;
    std::array<float, kBands> bands {};              // how strong each part of the range is, in dB, as if the song were at 0 LUFS
    static double frequencyOf (int band)             { return 20.0 * std::exp2 ((band + 0.5) / 6.0); }
    bool isSilent() const                            { return loudness <= Loudness::kSilence + 0.1f; }
};

/** Listens to a song from beginning to end and sums it up. */
class Profiler
{
public:
    explicit Profiler (double sampleRate);
    void process (const float* left, const float* right, int count);
    SoundProfile finish();

private:
    static constexpr int kOrder = 13, kSize = 1 << kOrder;
    void look();
    const double rate;
    Loudness meter;
    juce::dsp::FFT fft { kOrder };
    std::vector<float> window, collected, work;
    std::array<double, SoundProfile::kBands> energy {};
    int filled = 0, looks = 0;
};

/** Plays the mix through once without making a sound, to find out how loud it is and how its tone is spread. Runs beside the song. */
class MixCheck : private juce::Thread, private juce::AsyncUpdater
{
public:
    MixCheck();
    ~MixCheck() override;
    /** Message thread. done isn't called if it's stopped or started again before the end. */
    void start (RenderMix mix, double sampleRate, double seconds, std::function<void (const SoundProfile&)> done);
    void stop();
    bool isRunning() const        { return isThreadRunning() || isUpdatePending(); }
    double getProgress() const    { return progress; }

private:
    void run() override;
    void handleAsyncUpdate() override;
    RenderMix mix;
    double rate = 48000.0, length = 0.0;
    std::function<void (const SoundProfile&)> onDone;
    SoundProfile result;
    std::atomic<double> progress { 0.0 };
};

} // namespace root
