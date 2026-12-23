#pragma once

#include <juce_audio_utils/juce_audio_utils.h>

namespace root
{

namespace Colours
{
    // Root itself is neutral charcoal. Colour is kept for tracks, states, and the three modules.
    const juce::Colour ground  { 0xff0c0e11 }, panel { 0xff14171b }, raised { 0xff1d2126 }, line { 0xff2b3037 };
    const juce::Colour text    { 0xffe8ebef }, muted { 0xff9aa3af }, faint  { 0xff626b77 };
    const juce::Colour record  { 0xffe5484d }, play  { 0xff4cc38a }, solo { 0xffe2b93b }, mute { 0xffee8a35 }, listen { 0xff6fa8ff };
    const juce::Colour kiln    { 0xffff8f33 }, echo  { 0xff56c7ea }, stomp { 0xff8fa862 };
}

enum class Weight { regular, medium, semibold };
juce::Font font (float height, Weight weight = Weight::regular);

/** Draws digits in equal-width cells, so a running counter doesn't wobble. */
void drawCounter (juce::Graphics&, const juce::String& text, juce::Rectangle<float> area, float height, juce::Colour);

/** Makes the title bar Windows draws dark, whatever colours Windows itself is set to. */
void darkenTitleBar (juce::Component& window);

enum class Icon { toStart, stop, play, record, loop, metronome, save, exportMix, browser, mixer, settings, undo, redo, home, automation, menu };

class IconButton : public juce::Button
{
public:
    IconButton (Icon icon, const juce::String& tooltip, juce::Colour onColour = Colours::text);
    void paintButton (juce::Graphics&, bool over, bool down) override;

private:
    Icon icon;
    juce::Colour onColour;
};

/** A small lettered switch: R, M, S. */
class LetterButton : public juce::Button
{
public:
    LetterButton (const juce::String& letter, const juce::String& tooltip, juce::Colour onColour);
    void paintButton (juce::Graphics&, bool over, bool down) override;
    /** Colours the letter while the button is off, to say there's something behind it. */
    void setHint (bool);

private:
    juce::Colour onColour;
    bool hint = false;
};

/** A number you drag up and down, or double-click to type. */
class NumberBox : public juce::Label
{
public:
    NumberBox (double low, double high, int decimals);
    void setNumber (double value);
    std::function<void()> onDragStart;
    std::function<void (double)> onNumber;

    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;

private:
    void textWasEdited() override;
    double low, high, number = 0.0, atMouseDown = 0.0;
    int decimals;
    bool dragging = false;
};

/** Level meter from -60 to 0 dB, with peak hold and a clip light that stays on until clicked. */
class Meter : public juce::Component
{
public:
    explicit Meter (bool stereo) : isStereo (stereo) {}
    void update (float left, float right);
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override    { clipped = false; repaint(); }

private:
    bool isStereo, clipped = false;
    std::array<float, 2> shown { -80.0f, -80.0f }, held { -80.0f, -80.0f };
    std::array<int, 2> holdFrames {};
};

class Theme : public juce::LookAndFeel_V4
{
public:
    Theme();
    juce::Typeface::Ptr getTypefaceForFont (const juce::Font&) override;
    juce::Font getTextButtonFont (juce::TextButton&, int) override       { return font (15.0f, Weight::medium); }
    juce::Font getComboBoxFont (juce::ComboBox&) override                { return font (14.0f); }
    juce::Font getPopupMenuFont() override                               { return font (15.0f); }
    juce::Font getAlertWindowTitleFont() override                        { return font (20.0f, Weight::semibold); }
    juce::Font getAlertWindowMessageFont() override                      { return font (15.5f); }
    juce::Font getAlertWindowFont() override                             { return font (15.0f); }

    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool over, bool down) override;
    void drawComboBox (juce::Graphics&, int, int, bool, int, int, int, int, juce::ComboBox&) override;
    void positionComboBoxText (juce::ComboBox&, juce::Label&) override;
    void drawRotarySlider (juce::Graphics&, int, int, int, int, float, float, float, juce::Slider&) override;
    void drawLinearSlider (juce::Graphics&, int, int, int, int, float, float, float, juce::Slider::SliderStyle, juce::Slider&) override;
    int getSliderThumbRadius (juce::Slider&) override                    { return 12; }
    void drawTabButton (juce::TabBarButton&, juce::Graphics&, bool over, bool down) override;
    int getTabButtonBestWidth (juce::TabBarButton& button, int) override
    {
        return juce::roundToInt (juce::GlyphArrangement::getStringWidth (font (15.0f, Weight::semibold), button.getButtonText())) + 32;
    }
    void drawTabAreaBehindFrontButton (juce::TabbedButtonBar&, juce::Graphics& g, int w, int h) override
    {
        g.setColour (Colours::line);
        g.fillRect (0, h - 1, w, 1);
    }
    void drawTooltip (juce::Graphics&, const juce::String&, int, int) override;
};

/** Keeps the space bar working as Play: controls inside don't take the keyboard when clicked. */
void keepKeyboardFree (juce::Component& parent);

juce::String formatDb (float db);

} // namespace root
