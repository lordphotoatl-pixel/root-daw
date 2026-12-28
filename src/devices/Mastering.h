#pragma once

#include "Device.h"

namespace root
{

/** Finishes a song on the Mix Bus: tone, evenness, warmth, width and loudness in one machine. It has a screen of its own in Root. */
void addMastering (std::vector<DeviceInfo>&);

constexpr const char* kMastering = "root.master";

namespace mastering
{
    enum Setting
    {
        eqOn, lowCut, lowFrequency, lowGain, bodyFrequency, bodyGain, bodyWidth, presenceFrequency, presenceGain, presenceWidth, airFrequency, airGain,
        evenOn, splitLow, splitHigh, evenLow, evenMid, evenHigh, ratio, attack, release, evenGain,
        colourOn, warmth, widthLow, widthMid, widthHigh,
        limitOn, level, ceiling, limitRelease, kCount
    };
    /** What the display numbers are: how far each band is turned down, how far the limiter is, both in dB, and how alike left and right are. */
    enum Shown { downLow, downMid, downHigh, downLimit, alike };

    /** A knob in its own units, and back. */
    float get (int knob, float value);
    float put (int knob, float inUnits);

    /** How much the tone controls turn a frequency up or down, in dB. */
    float getToneAt (const std::vector<float>& values, double frequency, double rate);

    /** A starting point for a kind of music. */
    struct Style
    {
        const char *name, *blurb;
        float loudness;                           // in LUFS, where songs like that usually end up
        std::vector<std::pair<Setting, float>> settings;    // in the knobs' own units. The rest are as they start
    };
    const std::vector<Style>& getStyles();
    std::vector<float> getValues (const Style&);
}

} // namespace root
