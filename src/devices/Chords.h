#pragma once

#include "Ranges.h"
#include "Scales.h"
#include <algorithm>
#include <span>

namespace root
{

/** A chord as steps above its root, such as 0, 4 and 7. */
struct Chord
{
    int root = 0;                                 // 0 is C
    std::array<int, 4> steps { 0, 4, 7, -1 };     // -1: fewer notes than that
    juce::String name;
};

enum class ChordStyle { triads, sevenths, power };

/** The seven chords that belong to a key. Scales with fewer notes borrow the major or minor scale they come from. */
inline std::vector<Chord> chordsOfKey (int key, int scale, ChordStyle style)
{
    static constexpr std::array<int, 7> kMajor { 0, 2, 4, 5, 7, 9, 11 }, kMinor { 0, 2, 3, 5, 7, 8, 10 };
    const auto& notes = scale >= 1 && scale <= 3 ? kMinor : kMajor;
    const auto names = juce::StringArray::fromTokens (kKeyNames, "|", {});
    std::vector<Chord> chords;
    for (int degree = 0; degree < 7; ++degree)
    {
        const auto above = [&] (int steps) { return notes[(size_t) ((degree + steps) % 7)] + ((degree + steps) >= 7 ? 12 : 0) - notes[(size_t) degree]; };
        Chord chord;
        chord.root = (key + notes[(size_t) degree]) % 12;
        const int third = above (2), fifth = above (4), seventh = above (6);
        const auto letter = names[chord.root];
        if (style == ChordStyle::power)
        {
            chord.steps = { 0, 7, -1, -1 };   // always a true fifth, also on the seventh degree
            chord.name = letter + "5";
        }
        else
        {
            chord.steps = { 0, third, fifth, style == ChordStyle::sevenths ? seventh : -1 };
            const bool minor = third == 3, flat = fifth == 6;
            if (style == ChordStyle::triads)
                chord.name = letter + (flat ? "dim" : minor ? "m" : "");
            else
                chord.name = letter + (flat ? "m7b5" : minor ? "m7" : seventh == 11 ? "maj7" : "7");
        }
        chords.push_back (chord);
    }
    return chords;
}

/** Works out where the fingers go. tuning: the open strings from the lowest up. Each fret is -1 for a string that's left out. */
inline std::vector<int> shapeFor (const Chord& chord, std::span<const int> tuning, int mostStrings = 6)
{
    const int count = (int) tuning.size();
    const auto degreeOf = [&] (int pitch)
    {
        const int above = ((pitch - chord.root) % 12 + 12) % 12;
        for (int i = 0; i < 4; ++i)
            if (chord.steps[(size_t) i] == above)
                return i;
        return -1;
    };
    int wanted = 0;
    for (const int step : chord.steps)
        wanted += step >= 0 ? 1 : 0;

    std::vector<int> best ((size_t) count, -1), now ((size_t) count, -1);
    double least = 1.0e9;
    for (int position = 0; position <= 9; ++position)
        for (int bass = 0; bass < count - 1; ++bass)
        {
            const int last = std::min (count, bass + mostStrings);
            const auto judge = [&]
            {
                double cost = position * 0.4 + bass * (mostStrings < 6 ? 1.0 : 0.3);
                int seen = 0, thirds = 0, pressed = 0, lowest = 99, atLowest = 0;
                for (int s = bass; s < last; ++s)
                {
                    const int fret = now[(size_t) s], degree = degreeOf (tuning[(size_t) s] + fret);
                    seen |= 1 << degree;
                    thirds += degree == 1 && wanted > 2 ? 1 : 0;
                    if (s == bass + 1 && degree == 1 && wanted > 2)
                        cost += 1.0;   // muddy
                    if (s > bass && tuning[(size_t) s] + fret <= tuning[(size_t) s - 1] + now[(size_t) s - 1])
                        cost += 1.0;   // the same note twice, or out of order
                    cost += fret * 0.02;
                    if (fret > 0)
                    {
                        ++pressed;
                        atLowest = fret < lowest ? 1 : fret == lowest ? atLowest + 1 : atLowest;
                        lowest = std::min (lowest, fret);
                    }
                }
                const bool open = std::find (now.begin() + bass, now.begin() + last, 0) != now.begin() + last;
                const int fingers = open ? pressed : pressed - atLowest + 1;   // one finger can lie flat across a fret
                cost += fingers * 0.35;
                if (fingers > 4)
                    cost += 5.0;
                for (int d = 0; d < wanted; ++d)
                    cost += (seen >> d) & 1 ? 0.0 : 10.0;
                cost += 0.3 * std::max (0, thirds - 1);
                if (cost < least)
                {
                    least = cost;
                    best = now;
                }
            };
            const auto choose = [&] (auto&& self, int string) -> void
            {
                if (string == last)
                    return judge();
                for (int fret = position; fret <= position + 3; ++fret)
                {
                    const int degree = degreeOf (tuning[(size_t) string] + fret);
                    if (degree < 0 || (string == bass && degree != 0))
                        continue;
                    now[(size_t) string] = fret;
                    self (self, string + 1);
                }
                now[(size_t) string] = -1;
            };
            std::fill (now.begin(), now.end(), -1);
            choose (choose, bass);
        }
    return best;
}

inline constexpr std::array<int, 6> kGuitarStrings { 40, 45, 50, 55, 59, 64 };
inline constexpr std::array<int, 4> kBassStrings { 28, 33, 38, 43 };

} // namespace root
