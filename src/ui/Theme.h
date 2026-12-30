#pragma once

#include "Glass.h"
#include <juce_audio_utils/juce_audio_utils.h>

namespace root
{

namespace Colours
{
    // Everything lies on glass, so these let what's under them through. Text on something bright is ink.
    const juce::Colour ground  { 0x52000000 }, panel { 0x00000000 }, raised { 0x17ffffff }, line { 0x24ffffff };
    const juce::Colour text    { 0xfff7faf9 }, muted { 0xb8ffffff }, faint  { 0x7affffff }, ink  { 0xf0060a09 };
    const juce::Colour record  { 0xffff4d5e }, play  { 0xff4be38f }, solo { 0xffffcf4a }, mute { 0xffff9a3d }, listen { 0xff7db6ff };
    const juce::Colour kiln    { 0xffff8b3d }, echo  { 0xff45e6d8 }, stomp { 0xfff2f4f7 };
}

enum class Weight { regular, medium, semibold };
juce::Font font (float height, Weight weight = Weight::regular);

/** Draws digits in equal-width cells, so a running counter doesn't wobble. */
void drawCounter (juce::Graphics&, const juce::String& text, juce::Rectangle<float> area, float height, juce::Colour);

#if JUCE_MAC
 #define ROOT_STAGE " beta for Mac"
 #define ROOT_PLUGIN_KINDS "VST3 and Audio Unit"
#else
 #define ROOT_STAGE
 #define ROOT_PLUGIN_KINDS "VST3"
#endif

/** Shortcuts in the words of this computer: what's Ctrl on Windows is Cmd on a Mac. */
juce::String keys (const juce::String& text);

/** Asks Windows or macOS to round the window's corners. */
void roundCorners (juce::Component& window);
/** Root draws the top of its small windows itself too, and gives them their lights. Programs that restyle Windows' own title bars can't get in between then. */
void drawOwnTitleBar (juce::DocumentWindow& window);
/** For findControlAtPoint in such a window: its lights take plain clicks, and the system only moves and resizes it. */
juce::Component::WindowControlKind withoutSystemButtons (juce::Component::WindowControlKind);

/** The dark sheet that dialogs are made of, with the open program's light on it. */
void paintSheet (juce::Graphics&, const juce::Component&);

enum class Icon { toStart, stop, play, record, loop, metronome, save, exportMix, browser, mixer, settings, undo, redo, home, automation, menu, plus, power, close, back, forward, keys, help };

class IconButton : public juce::Button
{
public:
    IconButton (Icon icon, const juce::String& tooltip, juce::Colour onColour = Colours::text);
    /** Round and made of glass, like the big transport buttons. A colour lights it from inside, brighter while it's on. */
    void makeRound (juce::Colour lit = juce::Colours::transparentBlack)    { round = true; light = lit; }
    void paintButton (juce::Graphics&, bool over, bool down) override;

private:
    Icon icon;
    juce::Colour onColour, light;
    bool round = false;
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
    /** Moves it by that much, as one step to undo. */
    void nudge (double by);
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

/** Level meter from -60 to 0 dB, with peak hold and a clip light that stays on until clicked. A colour of its own replaces green. */
class Meter : public juce::Component
{
public:
    explicit Meter (bool stereo) : isStereo (stereo) {}
    /** Peaks, and the average level if there is one to show: it fills the tube, with the peak paler above it. */
    void update (float left, float right, float averageLeft = 0.0f, float averageRight = 0.0f);
    void setColour (juce::Colour c)    { colour = c; }
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override    { clipped = false; repaint(); }

private:
    bool isStereo, clipped = false;
    juce::Colour colour;
    std::array<float, 2> shown { -80.0f, -80.0f }, held { -80.0f, -80.0f }, average { -80.0f, -80.0f };
    std::array<int, 2> holdFrames {};
};

class Theme : public juce::LookAndFeel_V4
{
public:
    Theme();
    juce::Typeface::Ptr getTypefaceForFont (const juce::Font&) override;
    juce::Font getTextButtonFont (juce::TextButton&, int) override       { return font (14.0f, Weight::medium); }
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
    int getSliderThumbRadius (juce::Slider&) override                    { return 9; }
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
    void drawAlertBox (juce::Graphics&, juce::AlertWindow&, const juce::Rectangle<int>& textArea, juce::TextLayout&) override;
    void drawFileBrowserRow (juce::Graphics&, int width, int height, const juce::File&, const juce::String& name, juce::Image* icon, const juce::String& size,
                             const juce::String& time, bool isFolder, bool isSelected, int index, juce::DirectoryContentsDisplayComponent&) override;
    void drawPopupMenuItem (juce::Graphics&, const juce::Rectangle<int>& area, bool isSeparator, bool isActive, bool isHighlighted, bool isTicked, bool hasSubMenu,
                            const juce::String& text, const juce::String& shortcut, const juce::Drawable* icon, const juce::Colour* colour) override;
    void drawPopupMenuBackgroundWithOptions (juce::Graphics&, int width, int height, const juce::PopupMenu::Options&) override;
    void drawScrollbar (juce::Graphics&, juce::ScrollBar&, int x, int y, int width, int height, bool vertical, int start, int size, bool over, bool down) override;
    void fillTextEditorBackground (juce::Graphics&, int width, int height, juce::TextEditor&) override;
    void drawTextEditorOutline (juce::Graphics&, int width, int height, juce::TextEditor&) override;
    void drawToggleButton (juce::Graphics&, juce::ToggleButton&, bool over, bool down) override;
    void drawTooltip (juce::Graphics&, const juce::String&, int, int) override;
    void drawDocumentWindowTitleBar (juce::DocumentWindow&, juce::Graphics&, int width, int height, int titleX, int titleWidth, const juce::Image*, bool) override;
    juce::Button* createDocumentWindowButton (int type) override;
    void positionDocumentWindowButtons (juce::DocumentWindow&, int x, int y, int width, int height, juce::Button* minimise, juce::Button* maximise, juce::Button* close, bool) override;
};

/** Keeps the space bar working as Play: controls inside don't take the keyboard when clicked. */
void keepKeyboardFree (juce::Component& parent);

juce::String formatDb (float db);

} // namespace root
