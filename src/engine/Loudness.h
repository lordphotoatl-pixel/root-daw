#pragma once

#include <array>
#include <atomic>
#include <juce_core/juce_core.h>

namespace root
{

/** Finds the highest point between samples, which a converter or an MP3 may reach even where no sample does. */
class TruePeak
{
public:
    static constexpr int kPhases = 4, kTaps = 12;    // the oversampling filter of ITU-R BS.1770-4, annex 2

    void reset() noexcept    { history.fill (0.0f); at = 0; }
    /** The highest level around this sample. */
    float process (float sample) noexcept;

private:
    std::array<float, 2 * kTaps> history {};         // written twice, so any stretch of it can be read in one go
    int at = 0;
};

/** Loudness as streaming services measure it: ITU-R BS.1770-4 and EBU R 128.
    One thread calls process() and reset(). The readings can be taken from any thread. */
class Loudness
{
public:
    static constexpr float kSilence = -70.0f;

    void prepare (double sampleRate);
    void reset() noexcept;
    template <typename Sample>
    void process (const Sample* left, const Sample* right, int numSamples) noexcept
    {
        for (int n = 0; n < numSamples; ++n)
            add ((float) left[n], (float) right[n]);
    }

    float getMomentary() const     { return momentary; }     // the last 0.4 seconds, in LUFS
    float getShortTerm() const     { return shortTerm; }     // the last 3 seconds
    float getIntegrated() const    { return integrated; }    // all of it, leaving out the quiet parts
    float getTruePeak() const      { return truePeak; }      // highest so far, in dBTP

private:
    struct Biquad
    {
        double b0 = 1.0, b1 = 0.0, b2 = 0.0, a1 = 0.0, a2 = 0.0;
        std::array<double, 2> z1 {}, z2 {};
        double process (double x, size_t channel) noexcept
        {
            const double y = b0 * x + z1[channel];
            z1[channel] = b1 * x - a1 * y + z2[channel];
            z2[channel] = b2 * x - a2 * y;
            return y;
        }
    };
    void add (float left, float right) noexcept;
    void finishStep() noexcept;

    Biquad shelf, highpass;
    std::array<TruePeak, 2> peaks;
    int stepLength = 4800, inStep = 0;
    double stepEnergy = 0.0;
    std::array<double, 30> steps {};                 // energy of each tenth of a second
    int numSteps = 0;

    static constexpr int kBins = 800;                // a tenth of a decibel each, from -70 up
    std::array<int, kBins> counts {};
    std::array<double, kBins> energies {};
    float highest = 0.0f;
    std::atomic<float> momentary { kSilence }, shortTerm { kSilence }, integrated { kSilence }, truePeak { kSilence };
};

} // namespace root
