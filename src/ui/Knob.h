#pragma once

#include "Controls.h"

namespace root
{

/** A knob with its name and value written underneath. */
class Knob : public MenuSlider
{
public:
    Knob (const DeviceParam& p, juce::Colour accent) : param (p)
    {
        setSliderStyle (RotaryHorizontalVerticalDrag);
        setTextBoxStyle (NoTextBox, true, 0, 0);
        setRange (0.0, 1.0, param.choices > 1 ? 1.0 / (param.choices - 1) : 0.0);
        setDoubleClickReturnValue (true, param.initial);
        setMouseDragSensitivity (180);
        setColour (rotarySliderFillColourId, accent);
        setColour (textBoxTextColourId, juce::Colours::white);
        setTitle (param.label);
        setTooltip ("Drag up or down. Hold Shift for fine steps, double-click to reset.");
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        setMouseDragSensitivity (e.mods.isShiftDown() ? 1400 : 180);
        MenuSlider::mouseDown (e);
    }

    /** Automated knobs wear a dot, because they'll move by themselves. */
    void setAutomated (bool now)
    {
        if (std::exchange (automated, now) != now)
            repaint();
    }

    juce::String getTextFromValue (double value) override    { return param.text ((float) value); }

    void paint (juce::Graphics& g) override
    {
        const float size = juce::jmin ((float) getWidth() - 6.0f, (float) getHeight() - 31.0f, 92.0f);
        const auto round = juce::Rectangle<float> (size, size).withPosition (((float) getWidth() - size) * 0.5f, 1.0f);
        const bool bothWays = param.choices == 0 && std::abs (param.initial - 0.5f) < 0.001f;
        glass::drawKnob (g, round, (float) getValue(), bothWays ? 0.5f : 0.0f, findColour (rotarySliderFillColourId),
                         juce::MathConstants<float>::pi * 1.25f, juce::MathConstants<float>::pi * 2.75f, isEnabled(), isMouseOverOrDragging());
        if (automated)
            glass::drawLight (g, round.getTopRight().translated (-4.0f, 5.0f), 7.0f, Colours::listen, 1.0f);

        auto text = getLocalBounds().withTrimmedTop ((int) size + 2);
        g.setFont (font (13.0f, Weight::medium));
        g.setColour (Colours::text);
        g.drawText (param.text ((float) getValue()), text.removeFromTop (14), juce::Justification::centred, false);
        g.setFont (font (12.5f));
        g.setColour (Colours::muted);
        g.drawText (param.label, text.removeFromTop (14), juce::Justification::centred, true);
    }

private:
    const DeviceParam& param;
    bool automated = false;
};

} // namespace root
