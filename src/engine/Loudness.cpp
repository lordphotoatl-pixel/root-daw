#include "Loudness.h"
#include <cmath>
#include <juce_audio_basics/juce_audio_basics.h>

namespace root
{

static constexpr float kPeakFilter[TruePeak::kPhases][TruePeak::kTaps] = {
    { 0.0017089843750f, 0.0109863281250f, -0.0196533203125f, 0.0332031250000f, -0.0594482421875f, 0.1373291015625f,
      0.9721679687500f, -0.1022949218750f, 0.0476074218750f, -0.0266113281250f, 0.0148925781250f, -0.0083007812500f },
    { -0.0291748046875f, 0.0292968750000f, -0.0517578125000f, 0.0891113281250f, -0.1665039062500f, 0.4650878906250f,
      0.7797851562500f, -0.2003173828125f, 0.1015625000000f, -0.0582275390625f, 0.0330810546875f, -0.0189208984375f },
    { -0.0189208984375f, 0.0330810546875f, -0.0582275390625f, 0.1015625000000f, -0.2003173828125f, 0.7797851562500f,
      0.4650878906250f, -0.1665039062500f, 0.0891113281250f, -0.0517578125000f, 0.0292968750000f, -0.0291748046875f },
    { -0.0083007812500f, 0.0148925781250f, -0.0266113281250f, 0.0476074218750f, -0.1022949218750f, 0.9721679687500f,
      0.1373291015625f, -0.0594482421875f, 0.0332031250000f, -0.0196533203125f, 0.0109863281250f, 0.0017089843750f } };

float TruePeak::process (float sample) noexcept
{
    history[(size_t) at] = history[(size_t) (at + kTaps)] = sample;
    at = (at + 1) % kTaps;
    const float* oldest = history.data() + at;
    float highest = std::abs (sample);
    for (const auto& phase : kPeakFilter)
    {
        float sum = 0.0f;
        for (int i = 0; i < kTaps; ++i)
            sum += phase[i] * oldest[kTaps - 1 - i];
        highest = std::max (highest, std::abs (sum));
    }
    return highest;
}

//==============================================================================
void Loudness::prepare (double rate)
{
    // The standard gives these two filters at 48 kHz. This works them out for any rate.
    {
        const double k = std::tan (juce::MathConstants<double>::pi * 1681.974450955533 / rate), q = 0.7071752369554196;
        const double high = std::pow (10.0, 3.999843853973347 / 20.0), band = std::pow (high, 0.4996667741545416);
        const double a0 = 1.0 + k / q + k * k;
        shelf = { (high + band * k / q + k * k) / a0, 2.0 * (k * k - high) / a0, (high - band * k / q + k * k) / a0,
                  2.0 * (k * k - 1.0) / a0, (1.0 - k / q + k * k) / a0 };
    }
    {
        const double k = std::tan (juce::MathConstants<double>::pi * 38.13547087602444 / rate), q = 0.5003270373238773;
        const double a0 = 1.0 + k / q + k * k;
        highpass = { 1.0, -2.0, 1.0, 2.0 * (k * k - 1.0) / a0, (1.0 - k / q + k * k) / a0 };
    }
    stepLength = (int) std::lround (rate * 0.1);
    reset();
}

void Loudness::reset() noexcept
{
    for (auto* filter : { &shelf, &highpass })
        filter->z1 = filter->z2 = {};
    for (auto& peak : peaks)
        peak.reset();
    inStep = numSteps = 0;
    stepEnergy = 0.0;
    steps.fill (0.0);
    counts.fill (0);
    energies.fill (0.0);
    highest = 0.0f;
    momentary = shortTerm = integrated = truePeak = kSilence;
}

static float toLufs (double energy) noexcept
{
    return energy > 0.0 ? juce::jmax (Loudness::kSilence, (float) (-0.691 + 10.0 * std::log10 (energy))) : Loudness::kSilence;
}

void Loudness::add (float left, float right) noexcept
{
    if (! (std::abs (left) < 1.0e4f && std::abs (right) < 1.0e4f))
        left = right = 0.0f;   // not a sound, and it would stay in the filters for good
    highest = std::max ({ highest, peaks[0].process (left), peaks[1].process (right) });
    const double l = highpass.process (shelf.process (left, 0), 0), r = highpass.process (shelf.process (right, 1), 1);
    stepEnergy += l * l + r * r;
    if (++inStep == stepLength)
        finishStep();
}

void Loudness::finishStep() noexcept
{
    steps[(size_t) (numSteps % (int) steps.size())] = stepEnergy / stepLength;
    ++numSteps;
    inStep = 0;
    stepEnergy = 0.0;

    const auto average = [this] (int length)
    {
        double sum = 0.0;
        for (int i = 1; i <= std::min (length, numSteps); ++i)
            sum += steps[(size_t) ((numSteps - i) % (int) steps.size())];
        return sum / length;
    };
    const double now = average (4);
    momentary = toLufs (now);
    shortTerm = toLufs (average (30));
    truePeak = juce::Decibels::gainToDecibels (highest, kSilence);

    if (const float level = toLufs (now); numSteps >= 4 && level > kSilence)
    {
        const auto bin = (size_t) juce::jlimit (0, kBins - 1, (int) ((level - kSilence) * 10.0f));
        ++counts[bin];
        energies[bin] += now;
        double sum = 0.0;
        juce::int64 count = 0;
        for (size_t i = 0; i < kBins; ++i)
        {
            sum += energies[i];
            count += counts[i];
        }
        // Once more, without anything more than 10 LU below that.
        const auto gate = (size_t) juce::jlimit (0, kBins - 1, (int) ((toLufs (sum / (double) count) - 10.0f - kSilence) * 10.0f));
        sum = 0.0;
        count = 0;
        for (size_t i = gate; i < kBins; ++i)
        {
            sum += energies[i];
            count += counts[i];
        }
        integrated = count > 0 ? toLufs (sum / (double) count) : kSilence;
    }
}

} // namespace root
