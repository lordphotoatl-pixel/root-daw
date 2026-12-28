#pragma once

#include "Display.h"
#include "devices/Scope.h"
#include <juce_dsp/juce_dsp.h>

namespace root
{

/** Splits a sound into its low and high parts, for drawing. */
class Analyser
{
public:
    static constexpr int kSize = 2048, kPoints = 96;
    /** How loud each part is, from 20 Hz to 20 kHz, 0 to 1 over 72 dB. Falls back slowly. */
    using Curve = std::array<float, kPoints>;
    void update (const float* samples, double rate, Curve& curve);
    static float frequencyAt (float place)    { return 20.0f * std::pow (1000.0f, place); }
    static float placeOf (float frequency)    { return std::log (frequency / 20.0f) / std::log (1000.0f); }

private:
    juce::dsp::FFT fft { 11 };
    juce::dsp::WindowingFunction<float> window { (size_t) kSize, juce::dsp::WindowingFunction<float>::hann };
    std::array<float, kSize * 2> work {};
};

/** Draws a curve with light under it. */
void paintCurve (juce::Graphics&, const Analyser::Curve&, juce::Rectangle<float>, juce::Colour, bool filled);
void paintFrequencies (juce::Graphics&, juce::Rectangle<float>, bool withNumbers);

/** The whole mix, low to high. */
class SpectrumView : public juce::Component, private juce::Timer
{
public:
    explicit SpectrumView (Context context);
    void paint (juce::Graphics&) override;

private:
    void timerCallback() override;
    Context c;
    Analyser analyser;
    Analyser::Curve curve {}, held {};
    unsigned seen = 0;
    int still = 0;
};

/** Drops of clear liquid that swell and run together with the sound of the chosen channel. */
class Liquid : public juce::Component, private juce::Timer
{
public:
    explicit Liquid (Context context);
    void paint (juce::Graphics&) override;

private:
    void timerCallback() override;
    Context c;
    std::array<float, 48> past {};
    int at = 0, still = 0;
    float level = 0.0f;
    double time = 0.0;
};

/** A live picture of what a machine does to the sound, chosen by what kind of machine it is. */
std::unique_ptr<DeviceDisplay> makeLiveDisplay (const DeviceInfo&, const ModuleStyle&, std::function<DeviceNodePtr()> source);

} // namespace root
