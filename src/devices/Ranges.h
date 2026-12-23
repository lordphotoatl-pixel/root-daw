#pragma once

#include "Device.h"

namespace root
{

/** A knob in real units. DeviceProcessors see 0 to 1, so the audio thread turns it back with get(). */
struct ParamRange
{
    const char *id, *label;
    float low, high, skew, initial;
    const char* unit;   // "", "x", "%", "s", "Hz", "dB", "st", "on", or a list of choices split by |

    float get (float t) const    { return low + (high - low) * std::pow (t, 1.0f / skew); }
    int choice (float t) const   { return juce::roundToInt (get (t)); }
};

/** A knob that picks from a list, such as "Off|On". */
constexpr ParamRange choiceRange (const char* id, const char* label, int count, int initial, const char* names)
{
    return { id, label, 0.0f, (float) (count - 1), 1.0f, (float) initial, names };
}

inline constexpr const char* kKeyNames = "C|C#|D|D#|E|F|F#|G|G#|A|A#|B";

template <size_t Count>
void addParams (DeviceInfo& info, const std::array<ParamRange, Count>& ranges)
{
    static_assert (Count <= DeviceNode::kMaxValues);
    for (const auto& r : ranges)
    {
        const juce::String unit (r.unit);
        const bool list = unit.containsChar ('|');
        DeviceParam param;
        param.id = r.id;
        param.label = r.label;
        param.initial = std::pow ((r.initial - r.low) / (r.high - r.low), r.skew);
        param.choices = list ? juce::roundToInt (r.high) + 1 : 0;
        param.text = [r, unit, names = juce::StringArray::fromTokens (unit, "|", {})] (float t)
        {
            const float v = r.get (t);
            if (names.size() > 1)  return names[juce::roundToInt (v)];
            if (unit == "%")       return juce::String (juce::roundToInt (v * 100.0f)) + "%";
            if (unit == "s")       return v < 1.0f ? juce::String (v * 1000.0f, v < 0.01f && v > 0.0f ? 1 : 0) + " ms" : juce::String (v, 2) + " s";
            if (unit == "Hz")      return v >= 1000.0f ? juce::String (v / 1000.0f, 2) + " kHz" : juce::String (v, v < 20.0f ? 1 : 0) + " Hz";
            if (unit == "dB")      return juce::String (v, 1) + " dB";
            if (unit == "st")      return (v > 0.0f ? "+" : "") + juce::String (v, 1) + " st";
            return juce::String (v, 2) + unit;
        };
        info.params.push_back (std::move (param));
    }
}

} // namespace root
