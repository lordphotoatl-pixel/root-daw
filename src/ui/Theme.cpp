#include "Theme.h"
#include <BinaryData.h>
#include <cmath>

#if JUCE_WINDOWS
 #define WIN32_LEAN_AND_MEAN
 #define NOMINMAX
 #include <windows.h>
 #include <dwmapi.h>
 #pragma comment (lib, "dwmapi.lib")
#endif

namespace root
{

static juce::Typeface::Ptr loadedTypeface (Weight weight)
{
    static const juce::Typeface::Ptr faces[] = {
        juce::Typeface::createSystemTypefaceFor (BinaryData::BarlowRegular_ttf,  BinaryData::BarlowRegular_ttfSize),
        juce::Typeface::createSystemTypefaceFor (BinaryData::BarlowMedium_ttf,   BinaryData::BarlowMedium_ttfSize),
        juce::Typeface::createSystemTypefaceFor (BinaryData::BarlowSemiBold_ttf, BinaryData::BarlowSemiBold_ttfSize)
    };
    return faces[(int) weight];
}

juce::Font font (float height, Weight weight)
{
    return juce::Font (juce::FontOptions (loadedTypeface (weight)).withHeight (height));
}

void darkenTitleBar ([[maybe_unused]] juce::Component& window)
{
   #if JUCE_WINDOWS
    const BOOL dark = TRUE;
    if (auto* handle = window.getWindowHandle())
        DwmSetWindowAttribute ((HWND) handle, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */, &dark, sizeof (dark));   // older Windows ignores it
   #endif
}

void drawCounter (juce::Graphics& g, const juce::String& text, juce::Rectangle<float> area, float height, juce::Colour colour)
{
    g.setFont (font (height, Weight::medium));
    g.setColour (colour);
    const float digit = height * 0.52f;
    for (const auto c : text)
    {
        const float width = juce::CharacterFunctions::isDigit (c) ? digit : digit * 0.55f;
        g.drawText (juce::String::charToString (c), area.removeFromLeft (width).expanded (3.0f, 0.0f), juce::Justification::centred, false);
    }
}

juce::String formatDb (float db)
{
    if (db <= -60.0f)
        return "-inf";
    return (db > 0.0f ? "+" : "") + juce::String (db, 1);
}

void keepKeyboardFree (juce::Component& parent)
{
    for (auto* child : parent.getChildren())
    {
        if (dynamic_cast<juce::TextEditor*> (child) != nullptr)
            continue;
        if (dynamic_cast<juce::Button*> (child) != nullptr || dynamic_cast<juce::ComboBox*> (child) != nullptr
             || dynamic_cast<juce::Slider*> (child) != nullptr)
        {
            child->setWantsKeyboardFocus (false);
            child->setMouseClickGrabsKeyboardFocus (false);
        }
        keepKeyboardFree (*child);
    }
}

//==============================================================================
IconButton::IconButton (Icon i, const juce::String& tooltip, juce::Colour colour)
    : Button (tooltip), icon (i), onColour (colour)
{
    setTooltip (tooltip);
    setTitle (tooltip);
}

void IconButton::paintButton (juce::Graphics& g, bool over, bool down)
{
    const bool on = getToggleState();
    const auto bounds = getLocalBounds().toFloat().reduced (1.0f);
    if (on || over)
    {
        g.setColour (on ? onColour.withAlpha (0.18f) : Colours::raised);
        g.fillRoundedRectangle (bounds, 5.0f);
    }

    const auto colour = (on ? onColour : over ? Colours::text : Colours::muted).withAlpha (isEnabled() ? 1.0f : 0.35f);
    g.setColour (down ? colour.darker (0.3f) : colour);

    // Icons are drawn on a 20 x 20 grid.
    juce::Path fill, line;
    switch (icon)
    {
        case Icon::toStart:
            fill.addRectangle (3.5f, 4.0f, 2.2f, 12.0f);
            fill.addTriangle (16.5f, 4.0f, 16.5f, 16.0f, 7.0f, 10.0f);
            break;
        case Icon::stop:    fill.addRectangle (4.5f, 4.5f, 11.0f, 11.0f); break;
        case Icon::play:    fill.addTriangle (5.0f, 3.5f, 5.0f, 16.5f, 16.5f, 10.0f); break;
        case Icon::record:  fill.addEllipse (3.8f, 3.8f, 12.4f, 12.4f); break;
        case Icon::loop:
            line.startNewSubPath (3.5f, 10.5f); line.lineTo (3.5f, 8.5f); line.quadraticTo (3.5f, 5.5f, 6.5f, 5.5f); line.lineTo (15.0f, 5.5f);
            line.startNewSubPath (16.5f, 9.5f); line.lineTo (16.5f, 11.5f); line.quadraticTo (16.5f, 14.5f, 13.5f, 14.5f); line.lineTo (5.0f, 14.5f);
            fill.addTriangle (13.5f, 2.5f, 13.5f, 8.5f, 17.5f, 5.5f);
            fill.addTriangle (6.5f, 11.5f, 6.5f, 17.5f, 2.5f, 14.5f);
            break;
        case Icon::metronome:
            line.startNewSubPath (7.5f, 3.0f); line.lineTo (12.5f, 3.0f); line.lineTo (16.0f, 17.0f); line.lineTo (4.0f, 17.0f); line.closeSubPath();
            line.startNewSubPath (10.0f, 14.0f); line.lineTo (15.0f, 5.5f);
            break;
        case Icon::save:
            line.addRoundedRectangle (3.5f, 3.5f, 13.0f, 13.0f, 1.5f);
            line.startNewSubPath (6.5f, 3.5f); line.lineTo (6.5f, 7.5f); line.lineTo (13.0f, 7.5f); line.lineTo (13.0f, 3.5f);
            line.addRectangle (6.5f, 11.0f, 7.0f, 5.5f);
            break;
        case Icon::exportMix:
            line.startNewSubPath (10.0f, 12.0f); line.lineTo (10.0f, 3.0f);
            line.startNewSubPath (6.5f, 6.2f); line.lineTo (10.0f, 2.8f); line.lineTo (13.5f, 6.2f);
            line.startNewSubPath (3.5f, 11.0f); line.lineTo (3.5f, 16.5f); line.lineTo (16.5f, 16.5f); line.lineTo (16.5f, 11.0f);
            break;
        case Icon::browser:
            line.addRoundedRectangle (2.5f, 4.0f, 15.0f, 12.0f, 1.5f);
            fill.addRectangle (3.2f, 4.7f, 4.6f, 10.6f);
            break;
        case Icon::mixer:
            for (const auto& [x, y] : { std::pair (5.0f, 12.0f), std::pair (10.0f, 6.0f), std::pair (15.0f, 9.5f) })
            {
                line.startNewSubPath (x, 3.0f); line.lineTo (x, 17.0f);
                fill.addRoundedRectangle (x - 2.3f, y - 1.6f, 4.6f, 3.2f, 0.8f);
            }
            break;
        case Icon::settings:
            for (const auto& [y, x] : { std::pair (5.0f, 13.0f), std::pair (10.0f, 7.0f), std::pair (15.0f, 12.0f) })
            {
                line.startNewSubPath (3.0f, y); line.lineTo (17.0f, y);
                fill.addEllipse (x - 2.1f, y - 2.1f, 4.2f, 4.2f);
            }
            break;
        case Icon::undo:
        case Icon::redo:
            line.startNewSubPath (4.0f, 7.5f); line.lineTo (12.0f, 7.5f); line.quadraticTo (16.5f, 7.5f, 16.5f, 11.5f);
            line.quadraticTo (16.5f, 15.5f, 12.0f, 15.5f); line.lineTo (7.0f, 15.5f);
            line.startNewSubPath (7.5f, 4.0f); line.lineTo (3.8f, 7.5f); line.lineTo (7.5f, 11.0f);
            if (icon == Icon::redo)
                line.applyTransform (juce::AffineTransform (-1.0f, 0.0f, 20.0f, 0.0f, 1.0f, 0.0f));
            break;
        case Icon::automation:
            line.startNewSubPath (3.0f, 15.0f); line.lineTo (7.0f, 6.0f); line.lineTo (12.0f, 12.0f); line.lineTo (17.0f, 4.5f);
            for (const auto& [x, y] : { std::pair (7.0f, 6.0f), std::pair (12.0f, 12.0f) })
                fill.addEllipse (x - 2.1f, y - 2.1f, 4.2f, 4.2f);
            break;
        case Icon::menu:
            line.startNewSubPath (5.0f, 8.0f); line.lineTo (10.0f, 13.0f); line.lineTo (15.0f, 8.0f);
            break;
        case Icon::home:
            line.startNewSubPath (3.0f, 10.0f); line.lineTo (10.0f, 3.5f); line.lineTo (17.0f, 10.0f);
            line.startNewSubPath (5.0f, 8.8f); line.lineTo (5.0f, 16.5f); line.lineTo (15.0f, 16.5f); line.lineTo (15.0f, 8.8f);
            break;
    }

    const float size = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.62f;
    const auto place = juce::AffineTransform::scale (size / 20.0f)
                           .translated (bounds.getCentreX() - size * 0.5f, bounds.getCentreY() - size * 0.5f);
    g.fillPath (fill, place);
    g.strokePath (line, juce::PathStrokeType (1.7f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded), place);
}

LetterButton::LetterButton (const juce::String& letter, const juce::String& tooltip, juce::Colour colour)
    : Button (letter), onColour (colour)
{
    setButtonText (letter);
    setTooltip (tooltip);
    setTitle (tooltip);
    setClickingTogglesState (true);
}

void LetterButton::paintButton (juce::Graphics& g, bool over, bool)
{
    const auto bounds = getLocalBounds().toFloat().reduced (0.5f);
    const bool on = getToggleState();
    g.setColour (on ? onColour : over ? Colours::line : Colours::raised);
    g.fillRoundedRectangle (bounds, 3.5f);
    g.setColour (on ? onColour : Colours::line);
    g.drawRoundedRectangle (bounds, 3.5f, 1.0f);
    g.setColour (on ? Colours::ground : hint ? onColour : Colours::muted);
    g.setFont (font (13.0f, Weight::semibold));
    g.drawText (getButtonText(), getLocalBounds(), juce::Justification::centred, false);
}

void LetterButton::setHint (bool shouldHint)
{
    if (std::exchange (hint, shouldHint) != shouldHint)
        repaint();
}

//==============================================================================
NumberBox::NumberBox (double lowest, double highest, int places) : low (lowest), high (highest), decimals (places)
{
    setEditable (false, true, false);
    setJustificationType (juce::Justification::centred);
    setMouseCursor (juce::MouseCursor::UpDownResizeCursor);
}

void NumberBox::setNumber (double value)
{
    number = value;
    if (! isBeingEdited())
        setText (juce::String (value, decimals), juce::dontSendNotification);
}

void NumberBox::mouseDown (const juce::MouseEvent&)
{
    atMouseDown = number;
    dragging = false;
}

void NumberBox::mouseDrag (const juce::MouseEvent& e)
{
    if (! dragging && std::abs (e.getDistanceFromDragStartY()) < 3)
        return;
    if (! std::exchange (dragging, true) && onDragStart)
        onDragStart();
    const double step = e.mods.isShiftDown() ? 0.05 : 0.5;
    const double value = juce::jlimit (low, high, atMouseDown - e.getDistanceFromDragStartY() * step);
    if (onNumber)
        onNumber (value);
}

void NumberBox::textWasEdited()
{
    const double typed = getText().getDoubleValue();
    if (typed >= low && typed <= high)
    {
        if (onDragStart) onDragStart();
        if (onNumber)    onNumber (typed);
    }
    else
        setNumber (number);
}

//==============================================================================
void Meter::update (float left, float right)
{
    const std::array<float, 2> input { left, right };
    bool dirty = false;
    for (size_t i = 0; i < 2; ++i)
    {
        const float db = juce::Decibels::gainToDecibels (input[i], -80.0f);
        const float next = juce::jmax (db, shown[i] - 1.4f, -80.0f);
        dirty = dirty || std::abs (next - shown[i]) > 0.05f;
        shown[i] = next;

        if (db >= held[i])                   { held[i] = db; holdFrames[i] = 40; }
        else if (--holdFrames[i] <= 0)       { held[i] = juce::jmax (-80.0f, held[i] - 1.0f); }
        if (input[i] > 1.0f && ! clipped)    { clipped = true; dirty = true; }
        dirty = dirty || held[i] > -60.0f;
    }
    if (dirty)
        repaint();
}

void Meter::paint (juce::Graphics& g)
{
    auto area = getLocalBounds().toFloat();
    g.setColour (clipped ? Colours::record : Colours::raised);
    g.fillRect (area.removeFromTop (4.0f));
    area.removeFromTop (2.0f);

    const auto yFor = [&] (float db) { return area.getBottom() - area.getHeight() * juce::jlimit (0.0f, 1.0f, (db + 60.0f) / 60.0f); };
    const int bars = isStereo ? 2 : 1;
    const float width = (area.getWidth() - (float) (bars - 1)) / (float) bars;

    for (int i = 0; i < bars; ++i)
    {
        const float x = area.getX() + (float) i * (width + 1.0f);
        const float level = isStereo ? shown[(size_t) i] : juce::jmax (shown[0], shown[1]);
        const float hold  = isStereo ? held[(size_t) i]  : juce::jmax (held[0], held[1]);

        g.setColour (Colours::ground);
        g.fillRect (x, area.getY(), width, area.getHeight());

        const std::tuple<float, float, juce::Colour> zones[] = {
            { -60.0f, -12.0f, Colours::play }, { -12.0f, -3.0f, Colours::solo }, { -3.0f, 0.0f, Colours::record } };
        for (const auto& [from, to, colour] : zones)
        {
            if (level <= from)
                break;
            const float top = yFor (juce::jmin (level, to));
            g.setColour (colour);
            g.fillRect (x, top, width, yFor (from) - top);
        }
        if (hold > -60.0f)
        {
            g.setColour (Colours::text.withAlpha (0.8f));
            g.fillRect (x, yFor (hold), width, 1.0f);
        }
    }
}

//==============================================================================
Theme::Theme()
{
    setColourScheme ({ Colours::ground, Colours::panel, Colours::panel, Colours::line, Colours::text,
                       Colours::line, Colours::ground, Colours::text, Colours::text });

    setColour (juce::ResizableWindow::backgroundColourId, Colours::ground);
    setColour (juce::TextButton::buttonColourId, Colours::raised);
    setColour (juce::TextButton::textColourOffId, Colours::text);
    setColour (juce::TextButton::textColourOnId, Colours::ground);
    setColour (juce::ComboBox::backgroundColourId, Colours::raised);
    setColour (juce::ComboBox::outlineColourId, Colours::line);
    setColour (juce::ComboBox::textColourId, Colours::text);
    setColour (juce::ComboBox::arrowColourId, Colours::muted);
    setColour (juce::PopupMenu::backgroundColourId, Colours::raised);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, Colours::line);
    setColour (juce::PopupMenu::highlightedTextColourId, Colours::text);
    setColour (juce::TextEditor::backgroundColourId, Colours::ground);
    setColour (juce::TextEditor::outlineColourId, Colours::line);
    setColour (juce::TextEditor::focusedOutlineColourId, Colours::muted);
    setColour (juce::TextEditor::highlightColourId, Colours::listen.withAlpha (0.35f));
    setColour (juce::TextEditor::highlightedTextColourId, Colours::text);
    setColour (juce::CaretComponent::caretColourId, Colours::text);
    setColour (juce::Label::textColourId, Colours::text);
    setColour (juce::Label::backgroundWhenEditingColourId, Colours::ground);
    setColour (juce::Label::outlineWhenEditingColourId, Colours::muted);
    setColour (juce::ScrollBar::thumbColourId, juce::Colour (0xff3a414b));
    setColour (juce::ListBox::backgroundColourId, Colours::ground);
    setColour (juce::DirectoryContentsDisplayComponent::highlightColourId, Colours::line);
    setColour (juce::DirectoryContentsDisplayComponent::textColourId, Colours::text);
    setColour (juce::DirectoryContentsDisplayComponent::highlightedTextColourId, Colours::text);
    setColour (juce::TreeView::selectedItemBackgroundColourId, Colours::line);
    setColour (juce::TreeView::linesColourId, juce::Colours::transparentBlack);
    setColour (juce::ProgressBar::foregroundColourId, Colours::play);
    setColour (juce::ProgressBar::backgroundColourId, Colours::ground);
    setColour (juce::AlertWindow::backgroundColourId, Colours::panel);
    setColour (juce::AlertWindow::outlineColourId, Colours::line);
    setColour (juce::ToggleButton::tickColourId, Colours::play);
}

juce::Typeface::Ptr Theme::getTypefaceForFont (const juce::Font& f)
{
    if (f.getTypefaceName() == juce::Font::getDefaultSansSerifFontName())
        return loadedTypeface (f.isBold() ? Weight::semibold : Weight::regular);
    return LookAndFeel_V4::getTypefaceForFont (f);
}

void Theme::drawButtonBackground (juce::Graphics& g, juce::Button& button, const juce::Colour& colour, bool over, bool down)
{
    const auto bounds = button.getLocalBounds().toFloat().reduced (0.5f);
    g.setColour (down ? colour.darker (0.2f) : over ? colour.brighter (0.12f) : colour);
    g.fillRoundedRectangle (bounds, 5.0f);
    g.setColour (button.hasKeyboardFocus (true) ? Colours::muted : Colours::line);
    g.drawRoundedRectangle (bounds, 5.0f, 1.0f);
}

void Theme::drawComboBox (juce::Graphics& g, int width, int height, bool, int, int, int, int, juce::ComboBox& box)
{
    const auto bounds = juce::Rectangle<int> (width, height).toFloat().reduced (0.5f);
    g.setColour (box.findColour (juce::ComboBox::backgroundColourId));
    g.fillRoundedRectangle (bounds, 4.0f);
    g.setColour (Colours::line);
    g.drawRoundedRectangle (bounds, 4.0f, 1.0f);

    juce::Path arrow;
    const float x = (float) width - 12.0f, y = (float) height * 0.5f - 1.5f;
    arrow.startNewSubPath (x - 3.5f, y);
    arrow.lineTo (x, y + 3.5f);
    arrow.lineTo (x + 3.5f, y);
    g.setColour (Colours::muted);
    g.strokePath (arrow, juce::PathStrokeType (1.4f));
}

void Theme::positionComboBoxText (juce::ComboBox& box, juce::Label& label)
{
    label.setBounds (4, 0, box.getWidth() - 22, box.getHeight());
    label.setFont (getComboBoxFont (box));
}

void Theme::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height, float position,
                              float startAngle, float endAngle, juce::Slider& slider)
{
    const auto area = juce::Rectangle<int> (x, y, width, height).toFloat();
    const float radius = juce::jmin (area.getWidth(), area.getHeight()) * 0.5f - 3.0f;
    const auto centre = area.getCentre();
    const float angle = startAngle + position * (endAngle - startAngle);
    const float middle = (startAngle + endAngle) * 0.5f;

    juce::Path track, value;
    track.addCentredArc (centre.x, centre.y, radius, radius, 0.0f, startAngle, endAngle, true);
    g.setColour (Colours::line);
    g.strokePath (track, juce::PathStrokeType (2.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    value.addCentredArc (centre.x, centre.y, radius, radius, 0.0f, middle, angle, true);
    g.setColour (slider.findColour (juce::Slider::rotarySliderFillColourId));
    g.strokePath (value, juce::PathStrokeType (2.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    const float body = radius - 4.0f;
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff3a4048), centre.x, centre.y - body,
                                             juce::Colour (0xff20242a), centre.x, centre.y + body, false));
    g.fillEllipse (centre.x - body, centre.y - body, body * 2.0f, body * 2.0f);

    juce::Path pointer;
    pointer.addRoundedRectangle (-1.0f, -body + 1.5f, 2.0f, body * 0.6f, 1.0f);
    g.setColour (Colours::text);
    g.fillPath (pointer, juce::AffineTransform::rotation (angle).translated (centre));
}

void Theme::drawLinearSlider (juce::Graphics& g, int x, int y, int width, int height, float position, float low, float high,
                              juce::Slider::SliderStyle style, juce::Slider& slider)
{
    if (style == juce::Slider::LinearHorizontal)
    {
        // Filled from where it does nothing, so it's plain which way it has been moved.
        const float middle = (float) y + (float) height * 0.5f, alpha = slider.isEnabled() ? 1.0f : 0.4f;
        const float rest = slider.isDoubleClickReturnEnabled() ? (float) slider.getPositionOfValue (slider.getDoubleClickReturnValue()) : (float) x;
        g.setColour (juce::Colour (0xff343b44).withMultipliedAlpha (alpha));
        g.fillRoundedRectangle ((float) x, middle - 1.5f, (float) width, 3.0f, 1.5f);
        g.fillRect (rest - 0.5f, middle - 5.0f, 1.0f, 10.0f);
        g.setColour (slider.findColour (juce::Slider::trackColourId).withMultipliedAlpha (alpha));
        g.fillRect (juce::Rectangle<float>::leftTopRightBottom (juce::jmin (rest, position), middle - 1.5f, juce::jmax (rest, position), middle + 1.5f));
        g.setColour (juce::Colour (0xffc9ced6).withMultipliedAlpha (alpha));
        g.fillRoundedRectangle (juce::Rectangle<float> (8.0f, 16.0f).withCentre ({ position, middle }), 2.0f);
        return;
    }
    if (style != juce::Slider::LinearVertical)
        return LookAndFeel_V4::drawLinearSlider (g, x, y, width, height, position, low, high, style, slider);

    const float centre = (float) x + (float) width * 0.5f;
    g.setColour (Colours::ground);
    g.fillRoundedRectangle (centre - 2.0f, (float) y - 6.0f, 4.0f, (float) height + 12.0f, 2.0f);

    // A mark at 0 dB, where the fader leaves the level alone.
    const float unity = slider.getPositionOfValue (0.0);
    g.setColour (Colours::faint);
    g.fillRect (centre - 11.0f, unity, 22.0f, 1.0f);

    const auto cap = juce::Rectangle<float> (22.0f, 24.0f).withCentre ({ centre, position });
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xffc9ced6), 0.0f, cap.getY(), juce::Colour (0xff868e99), 0.0f, cap.getBottom(), false));
    g.fillRoundedRectangle (cap, 3.0f);
    g.setColour (Colours::ground);
    g.fillRect (cap.getX() + 2.0f, position - 0.75f, cap.getWidth() - 4.0f, 1.5f);
}

void Theme::drawTabButton (juce::TabBarButton& button, juce::Graphics& g, bool over, bool)
{
    const bool front = button.isFrontTab();
    if (front)
    {
        g.setColour (Colours::text);
        g.fillRect (8, button.getHeight() - 2, button.getWidth() - 16, 2);
    }
    g.setColour (front ? Colours::text : over ? Colours::text.withAlpha (0.8f) : Colours::muted);
    g.setFont (font (15.0f, Weight::semibold));
    g.drawText (button.getButtonText(), button.getLocalBounds(), juce::Justification::centred, false);
}

void Theme::drawTooltip (juce::Graphics& g, const juce::String& text, int width, int height)
{
    g.fillAll (Colours::raised);
    g.setColour (Colours::line);
    g.drawRect (0, 0, width, height);
    g.setColour (Colours::text);
    g.setFont (font (14.0f));
    g.drawFittedText (text, 6, 0, width - 12, height, juce::Justification::centredLeft, 3);
}

} // namespace root
