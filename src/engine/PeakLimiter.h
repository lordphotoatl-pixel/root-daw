#pragma once

#include "Loudness.h"
#include <cmath>
#include <vector>

namespace root
{

/** Holds peaks under a ceiling by turning down just before they arrive. Allocates only when it's made. */
class PeakLimiter
{
public:
    explicit PeakLimiter (double sampleRate, float ceilingToKeep = 1.0f, double releaseSeconds = 0.08)
        : rate (sampleRate), spread ((int) (rate * 0.004)), delay (spread + 8), waiting ((size_t) delay), lowest ((size_t) delay + 2), averaged ((size_t) spread)
    {
        set (ceilingToKeep, releaseSeconds);
        reset();
    }

    void set (float ceilingToKeep, double releaseSeconds)
    {
        ceiling = ceilingToKeep;
        release = (float) (1.0 - std::exp (-1.0 / (releaseSeconds * rate)));
    }
    void reset() noexcept
    {
        for (auto& peak : peaks)
            peak.reset();
        std::fill (waiting.begin(), waiting.end(), std::pair (0.0f, 0.0f));
        std::fill (averaged.begin(), averaged.end(), 1.0f);
        first = count = 0;
        sum = spread;
        gain = applied = 1.0f;
        now = 0;
    }

    int getDelay() const noexcept      { return delay; }
    /** How far it's turned down at this moment, as a gain. */
    float getGain() const noexcept     { return applied; }

    /** Takes one sample in, and gives back the one from getDelay() samples ago. */
    void process (float& left, float& right) noexcept
    {
        const float peak = juce::jmax (peaks[0].process (left), peaks[1].process (right));
        const float needed = peak > ceiling ? ceiling / peak : 1.0f;
        while (count > 0 && at (count - 1).second >= needed)
            --count;
        at (count++) = { now, needed };
        if (at (0).first <= now - delay)
        {
            first = (first + 1) % lowest.size();
            --count;
        }
        gain = juce::jmin (at (0).second, gain + release * (1.0f - gain));

        auto& oldest = averaged[(size_t) (now % spread)];
        sum += gain - oldest;
        oldest = gain;
        applied = (float) (sum / spread);

        auto& slot = waiting[(size_t) (now % delay)];
        std::swap (slot.first, left);
        std::swap (slot.second, right);
        left *= applied;
        right *= applied;
        ++now;
    }

private:
    /** The lowest gains still to come, the lowest first. */
    std::pair<juce::int64, float>& at (size_t index) noexcept    { return lowest[(first + index) % lowest.size()]; }

    const double rate;
    const int spread, delay;
    float ceiling = 1.0f, release = 0.0f;
    std::array<TruePeak, 2> peaks;
    std::vector<std::pair<float, float>> waiting;
    std::vector<std::pair<juce::int64, float>> lowest;
    std::vector<float> averaged;
    size_t first = 0, count = 0;
    double sum = 0.0;
    float gain = 1.0f, applied = 1.0f;
    juce::int64 now = 0;
};

} // namespace root
