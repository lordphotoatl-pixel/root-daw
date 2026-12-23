#pragma once

#include <juce_core/juce_core.h>
#include <array>
#include <cmath>

namespace root
{

inline constexpr const char* kScaleNames = "Major|Minor|Pentatonic|Blues|All notes";
inline constexpr std::array<std::uint16_t, 5> kScales { 0b101010110101, 0b010110101101, 0b010010101001, 0b010011101001, 0b111111111111 };   // bit 0 = the key itself

inline bool inScale (int note, int key, int scale)    { return (kScales[(size_t) scale] >> (((note - key) % 12 + 12) % 12)) & 1; }

inline int nearestInScale (float note, int key, int scale)
{
    int best = juce::roundToInt (note);
    float distance = 100.0f;
    for (int candidate = (int) note - 6; candidate <= (int) note + 7; ++candidate)
        if (inScale (candidate, key, scale) && std::abs ((float) candidate - note) < distance)
        {
            distance = std::abs ((float) candidate - note);
            best = candidate;
        }
    return best;
}

/** Counts notes of the scale up or down from one. */
inline int stepInScale (int note, int steps, int key, int scale)
{
    const int direction = steps < 0 ? -1 : 1;
    for (int left = std::abs (steps); left > 0;)
        if (note += direction; inScale (note, key, scale))
            --left;
    return note;
}

} // namespace root
