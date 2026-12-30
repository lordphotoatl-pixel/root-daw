#include "Theme.h"
#include <BinaryData.h>
#include <cmath>

#if JUCE_WINDOWS
 #define WIN32_LEAN_AND_MEAN
 #define NOMINMAX
 #include <windows.h>
 #include <dwmapi.h>
 #pragma comment (lib, "dwmapi.lib")
#elif JUCE_MAC
 #include "MacWindow.h"
#endif

namespace root
{

static juce::Typeface::Ptr loadedTypeface (Weight weight)
{
    static const juce::Typeface::Ptr faces[] = {
        juce::Typeface::createSystemTypefaceFor (BinaryData::InterRegular_ttf,  BinaryData::InterRegular_ttfSize),
        juce::Typeface::createSystemTypefaceFor (BinaryData::InterMedium_ttf,   BinaryData::InterMedium_ttfSize),
        juce::Typeface::createSystemTypefaceFor (BinaryData::InterSemiBold_ttf, BinaryData::InterSemiBold_ttfSize)
    };
    return faces[(int) weight];
}

juce::Font font (float height, Weight weight)
{
    return juce::Font (juce::FontOptions (loadedTypeface (weight)).withHeight (height * 0.94f));   // Inter is a wide face
}

void roundCorners ([[maybe_unused]] juce::Component& window)
{
   #if JUCE_WINDOWS
    const int round = 2;    // DWMWCP_ROUND: Windows 11 rounds the corners, and older ones ignore it
    if (auto* handle = window.getWindowHandle())
        DwmSetWindowAttribute ((HWND) handle, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &round, sizeof (round));
   #elif JUCE_MAC
    mac::roundCorners (window, 10.0f);
   #endif
}

juce::String keys (const juce::String& text)
{
   #if JUCE_MAC
    // These two are Ctrl on a Mac as well, because Cmd+Tab and Cmd+M belong to the system.
    if (text == "Ctrl+Tab" || text == "Ctrl+M")
        return text;
    if (text == "F11")
        return "Ctrl+Cmd+F";
    return text.replace ("Ctrl+Y", "Cmd+Shift+Z").replace ("Ctrl+", "Cmd+").replace ("with Ctrl ", "with Cmd ").replace ("Alt while", "Option while").replace ("Alt+", "Option+");
   #else
    return text;
   #endif
}

void drawOwnTitleBar (juce::DocumentWindow& window)
{
    window.setUsingNativeTitleBar (false);
    window.setTitleBarHeight (40);
    window.setTitleBarTextCentred (true);
}

juce::Component::WindowControlKind withoutSystemButtons (juce::Component::WindowControlKind kind)
{
    using Kind = juce::Component::WindowControlKind;
    return kind == Kind::close || kind == Kind::minimise || kind == Kind::maximise ? Kind::client : kind;
}

void drawCounter (juce::Graphics& g, const juce::String& text, juce::Rectangle<float> area, float height, juce::Colour colour)
{
    g.setFont (font (height, Weight::medium));
    g.setColour (colour);
    const float digit = height * 0.545f;
    for (const auto c : text)
    {
        const float width = juce::CharacterFunctions::isDigit (c) ? digit : digit * 0.5f;
        g.drawText (juce::String::charToString (c), area.removeFromLeft (width).expanded (4.0f, 0.0f), juce::Justification::centred, false);
    }
}

void paintSheet (juce::Graphics& g, const juce::Component& component)
{
    struct Sheets : juce::DeletedAtShutdown
    {
        explicit Sheets (Sheets*& p) : self (p)    {}
        ~Sheets() override                         { self = nullptr; }
        Sheets*& self;
        glass::Backdrop backdrop;
    };
    static Sheets* sheets = nullptr;
    if (sheets == nullptr)
        sheets = new Sheets (sheets);
    const auto area = component.getLocalBounds();
    sheets->backdrop.paint (g, area, { { glass::Slab::window, area.toFloat().expanded (30.0f), 10.0f } });
    g.setColour (lookOf (currentApp()).darkest.withAlpha (0.45f));
    g.fillRect (area);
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
    if (round)
    {
        const float size = juce::jmin (bounds.getWidth(), bounds.getHeight()) - 4.0f;
        const auto ball = bounds.withSizeKeepingCentre (size, size);
        if (! light.isTransparent())
        {
            g.setGradientFill (juce::ColourGradient (light.withAlpha (on ? 0.95f : over ? 0.75f : 0.55f), ball.getCentreX(), ball.getBottom() - size * 0.25f, light.withMultipliedBrightness (0.35f).withAlpha (on ? 0.85f : 0.55f), ball.getCentreX(), ball.getY(), true));
            g.fillEllipse (ball.reduced (0.5f));
            if (on)
            {
                g.setGradientFill (juce::ColourGradient (light.withAlpha (0.45f), ball.getCentre(), light.withAlpha (0.0f), ball.getCentre().translated (size * 0.72f, 0.0f), true));
                g.fillEllipse (bounds);
            }
        }
        else if (on)
        {
            g.setColour (onColour.withAlpha (0.35f));
            g.fillEllipse (ball.reduced (0.5f));
        }
        glass::draw (g, ball, size * 0.5f, glass::Piece::button, juce::Colours::white, down ? 0.02f : over ? 0.17f : 0.10f);
    }
    else if (on || over)
    {
        g.setColour (on ? onColour.withAlpha (0.20f) : Colours::raised);
        g.fillRoundedRectangle (bounds, bounds.getHeight() * 0.32f);
    }

    const auto colour = (round ? (on && light.isTransparent() ? onColour.interpolatedWith (juce::Colours::white, 0.4f) : Colours::text) : on ? onColour : over ? Colours::text : Colours::muted).withMultipliedAlpha (isEnabled() ? 1.0f : 0.35f);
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
        case Icon::keys:
            line.addRoundedRectangle (2.5f, 4.0f, 15.0f, 12.0f, 1.5f);
            for (const float x : { 7.5f, 12.5f })
            {
                line.startNewSubPath (x, 11.0f); line.lineTo (x, 16.0f);
                fill.addRectangle (x - 1.4f, 4.5f, 2.8f, 6.5f);
            }
            break;
        case Icon::help:
            line.addEllipse (2.8f, 2.8f, 14.4f, 14.4f);
            line.startNewSubPath (7.7f, 8.0f); line.quadraticTo (7.9f, 5.8f, 10.1f, 5.8f); line.quadraticTo (12.3f, 5.8f, 12.3f, 7.8f); line.quadraticTo (12.3f, 9.2f, 10.7f, 10.0f); line.quadraticTo (10.0f, 10.4f, 10.0f, 11.5f);
            fill.addEllipse (9.0f, 13.1f, 2.0f, 2.0f);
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
        case Icon::plus:
            line.startNewSubPath (10.0f, 4.0f); line.lineTo (10.0f, 16.0f);
            line.startNewSubPath (4.0f, 10.0f); line.lineTo (16.0f, 10.0f);
            break;
        case Icon::power:
            line.addCentredArc (10.0f, 10.5f, 6.0f, 6.0f, 0.0f, 0.7f, juce::MathConstants<float>::twoPi - 0.7f, true);
            line.startNewSubPath (10.0f, 3.0f); line.lineTo (10.0f, 9.5f);
            break;
        case Icon::close:
            line.startNewSubPath (5.5f, 5.5f); line.lineTo (14.5f, 14.5f);
            line.startNewSubPath (14.5f, 5.5f); line.lineTo (5.5f, 14.5f);
            break;
        case Icon::back:
            line.startNewSubPath (12.5f, 4.5f); line.lineTo (7.0f, 10.0f); line.lineTo (12.5f, 15.5f);
            break;
        case Icon::forward:
            line.startNewSubPath (7.5f, 4.5f); line.lineTo (13.0f, 10.0f); line.lineTo (7.5f, 15.5f);
            break;
    }

    const float size = juce::jmin (bounds.getWidth(), bounds.getHeight()) * (round ? 0.44f : 0.62f);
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

void LetterButton::paintButton (juce::Graphics& g, bool over, bool down)
{
    const auto bounds = getLocalBounds().toFloat().reduced (1.0f, 1.0f);
    const bool on = getToggleState();
    const float radius = juce::jmin (bounds.getHeight() * 0.5f, 11.0f);
    if (on)
    {
        g.setColour (onColour.withAlpha (0.88f));
        g.fillRoundedRectangle (bounds, radius);
    }
    glass::draw (g, bounds, radius, glass::Piece::button, juce::Colours::white, on ? 0.02f : down ? 0.03f : over ? 0.2f : 0.09f);
    g.setColour ((on ? Colours::ink : hint ? onColour : Colours::text.withAlpha (0.85f)).withMultipliedAlpha (isEnabled() ? 1.0f : 0.4f));
    g.setFont (font (12.5f, Weight::semibold));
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

void NumberBox::nudge (double by)
{
    if (onDragStart)
        onDragStart();
    if (onNumber)
        onNumber (juce::jlimit (low, high, number + by));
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
    // More than it goes to is as far as it goes.
    const double typed = juce::jlimit (low, high, getText().replaceCharacter (',', '.').getDoubleValue());
    if (getText().containsAnyOf ("0123456789"))
    {
        if (onDragStart) onDragStart();
        if (onNumber)    onNumber (typed);
    }
    else
        setNumber (number);
}

//==============================================================================
void Meter::update (float left, float right, float averageLeft, float averageRight)
{
    average = { juce::Decibels::gainToDecibels (averageLeft, -80.0f), juce::Decibels::gainToDecibels (averageRight, -80.0f) };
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
    const int bars = isStereo ? 2 : 1;
    const float gap = isStereo ? juce::jmin (4.0f, area.getWidth() * 0.18f) : 0.0f, width = (area.getWidth() - gap) / (float) bars;
    const auto place = [] (float db) { return juce::jlimit (0.0f, 1.0f, (db + 60.0f) / 60.0f); };
    for (int i = 0; i < bars; ++i)
    {
        const float level = isStereo ? shown[(size_t) i] : juce::jmax (shown[0], shown[1]);
        const float hold  = isStereo ? held[(size_t) i]  : juce::jmax (held[0], held[1]);
        const auto own = colour.isTransparent() ? accent() : colour;
        const auto tube = area.withX (area.getX() + (float) i * (width + gap)).withWidth (width);
        const float mean = isStereo ? average[(size_t) i] : juce::jmax (average[0], average[1]);
        const auto lit = clipped ? Colours::record : level > -3.0f ? own.interpolatedWith (Colours::record, 0.6f) : own;
        glass::drawTube (g, tube, place (level), place (hold), mean > -80.0f ? lit.withMultipliedAlpha (0.45f) : lit);
        if (mean > -60.0f)
        {
            const auto inside = tube.reduced (juce::jmin (1.5f, width * 0.18f));
            const auto body = inside.withTop (inside.getBottom() - inside.getHeight() * place (juce::jmin (mean, level)));
            g.setColour (lit);
            g.fillRoundedRectangle (body, juce::jmin (body.getWidth(), body.getHeight()) * 0.5f);
        }
    }
}

//==============================================================================
Theme::Theme()
{
    setColourScheme ({ juce::Colour (0xff070b0a), juce::Colour (0xff0d1211), juce::Colour (0xff0d1211), Colours::line, Colours::text,
                       Colours::line, Colours::ink, Colours::text, Colours::text });

    setColour (juce::ResizableWindow::backgroundColourId, juce::Colour (0xff070b0a));
    setColour (juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
    setColour (juce::TextButton::buttonOnColourId, juce::Colours::white.withAlpha (0.34f));
    setColour (juce::TextButton::textColourOffId, Colours::text);
    setColour (juce::TextButton::textColourOnId, Colours::text);
    setColour (juce::ComboBox::backgroundColourId, Colours::raised);
    setColour (juce::ComboBox::outlineColourId, Colours::line);
    setColour (juce::ComboBox::textColourId, Colours::text);
    setColour (juce::ComboBox::arrowColourId, Colours::muted);
    setColour (juce::PopupMenu::backgroundColourId, juce::Colour (0xf50d1413));
    setColour (juce::PopupMenu::highlightedBackgroundColourId, juce::Colours::white.withAlpha (0.16f));
    setColour (juce::PopupMenu::highlightedTextColourId, Colours::text);
    setColour (juce::TextEditor::backgroundColourId, Colours::ground);
    setColour (juce::TextEditor::outlineColourId, Colours::line);
    setColour (juce::TextEditor::focusedOutlineColourId, Colours::muted);
    setColour (juce::TextEditor::highlightColourId, Colours::listen.withAlpha (0.35f));
    setColour (juce::TextEditor::highlightedTextColourId, Colours::text);
    setColour (juce::CaretComponent::caretColourId, Colours::text);
    setColour (juce::Label::textColourId, Colours::text);
    setColour (juce::Label::backgroundWhenEditingColourId, juce::Colours::black.withAlpha (0.6f));
    setColour (juce::Label::outlineWhenEditingColourId, Colours::muted);
    setColour (juce::ScrollBar::thumbColourId, juce::Colours::white.withAlpha (0.28f));
    setColour (juce::ListBox::backgroundColourId, Colours::ground);
    setColour (juce::DirectoryContentsDisplayComponent::highlightColourId, Colours::line);
    setColour (juce::DirectoryContentsDisplayComponent::textColourId, Colours::text);
    setColour (juce::DirectoryContentsDisplayComponent::highlightedTextColourId, Colours::text);
    setColour (juce::TreeView::selectedItemBackgroundColourId, Colours::line);
    setColour (juce::TreeView::linesColourId, juce::Colours::transparentBlack);
    setColour (juce::ProgressBar::foregroundColourId, Colours::play);
    setColour (juce::ProgressBar::backgroundColourId, Colours::ground);
    setColour (juce::AlertWindow::backgroundColourId, juce::Colour (0xff0d1413));
    setColour (juce::AlertWindow::outlineColourId, Colours::line);
    setColour (juce::ToggleButton::tickColourId, Colours::play);
}

juce::Typeface::Ptr Theme::getTypefaceForFont (const juce::Font& f)
{
    if (f.getTypefaceName() == juce::Font::getDefaultSansSerifFontName())
        return loadedTypeface (f.isBold() ? Weight::semibold : Weight::regular);
    return LookAndFeel_V4::getTypefaceForFont (f);
}

void Theme::drawButtonBackground (juce::Graphics& g, juce::Button& button, const juce::Colour& given, bool over, bool down)
{
    const auto bounds = button.getLocalBounds().toFloat().reduced (1.0f, 1.0f);
    const float radius = juce::jmin (bounds.getHeight() * 0.5f, 18.0f), alpha = button.isEnabled() ? 1.0f : 0.45f;
    const auto colour = given.withMultipliedAlpha (alpha);
    if (! colour.isTransparent())
    {
        // Coloured buttons are lit from inside, brightest at the bottom.
        g.setGradientFill (juce::ColourGradient (colour.withMultipliedBrightness (over ? 0.80f : 0.62f), 0.0f, bounds.getY(), colour.withMultipliedBrightness (over ? 1.15f : 1.0f), 0.0f, bounds.getBottom(), false));
        g.fillRoundedRectangle (bounds, radius);
    }
    glass::draw (g, bounds, radius, glass::Piece::button, juce::Colours::white, (down ? 0.02f : over ? 0.17f : 0.08f) * alpha);
    if (button.hasKeyboardFocus (true))
    {
        g.setColour (juce::Colours::white.withAlpha (0.95f));
        g.drawRoundedRectangle (bounds.reduced (1.5f), radius - 1.5f, 1.8f);
    }
}

void Theme::drawComboBox (juce::Graphics& g, int width, int height, bool, int, int, int, int, juce::ComboBox& box)
{
    const auto bounds = juce::Rectangle<int> (width, height).toFloat().reduced (1.0f);
    const float alpha = box.isEnabled() ? 1.0f : 0.45f;
    glass::draw (g, bounds, juce::jmin (bounds.getHeight() * 0.5f, 13.0f), glass::Piece::pill, juce::Colours::white, (box.isMouseOver (true) ? 0.17f : 0.08f) * alpha);
    if (box.hasKeyboardFocus (false))
    {
        g.setColour (juce::Colours::white.withAlpha (0.95f));
        g.drawRoundedRectangle (bounds.reduced (1.0f), juce::jmin (bounds.getHeight() * 0.5f, 13.0f) - 1.0f, 1.8f);
    }

    juce::Path arrow;
    const float x = (float) width - 13.0f, y = (float) height * 0.5f - 1.5f;
    arrow.startNewSubPath (x - 3.5f, y);
    arrow.lineTo (x, y + 3.5f);
    arrow.lineTo (x + 3.5f, y);
    g.setColour (Colours::muted.withMultipliedAlpha (alpha));
    g.strokePath (arrow, juce::PathStrokeType (1.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

void Theme::positionComboBoxText (juce::ComboBox& box, juce::Label& label)
{
    label.setBounds (6, 0, box.getWidth() - 26, box.getHeight());
    label.setFont (getComboBoxFont (box));
}

void Theme::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height, float position,
                              float startAngle, float endAngle, juce::Slider& slider)
{
    const bool bothWays = slider.getMinimum() < 0.0 && slider.getMaximum() > 0.0;
    glass::drawKnob (g, juce::Rectangle<int> (x, y, width, height).toFloat(), position, bothWays ? 0.5f : 0.0f, slider.findColour (juce::Slider::rotarySliderFillColourId),
                     startAngle, endAngle, slider.isEnabled(), slider.isMouseOverOrDragging());
}

void Theme::drawLinearSlider (juce::Graphics& g, int x, int y, int width, int height, float position, float low, float high,
                              juce::Slider::SliderStyle style, juce::Slider& slider)
{
    const float alpha = slider.isEnabled() ? 1.0f : 0.4f;
    const bool over = slider.isMouseOverOrDragging();
    if (style == juce::Slider::LinearHorizontal)
    {
        // Filled from where it does nothing, so it's plain which way it has been moved.
        const float middle = (float) y + (float) height * 0.5f;
        const float rest = slider.isDoubleClickReturnEnabled() ? (float) slider.getPositionOfValue (slider.getDoubleClickReturnValue()) : slider.getProperties().contains ("unused") ? position : (float) x;
        const auto tube = juce::Rectangle<float> ((float) x - 5.0f, middle - 3.5f, (float) width + 10.0f, 7.0f);
        glass::draw (g, tube, 3.5f, glass::Piece::tube);
        const auto colour = slider.findColour (juce::Slider::trackColourId).withMultipliedAlpha (alpha);
        const auto lit = juce::Rectangle<float>::leftTopRightBottom (juce::jmin (rest, position), middle - 1.8f, juce::jmax (rest, position), middle + 1.8f);
        if (lit.getWidth() > 1.0f)
        {
            g.setColour (colour.withMultipliedAlpha (0.25f));
            g.fillRoundedRectangle (lit.expanded (2.0f), 3.8f);
            g.setColour (colour.brighter (0.2f));
            g.fillRoundedRectangle (lit, 1.8f);
        }
        const float size = juce::jmin (18.0f, (float) height - 2.0f);
        const auto ball = juce::Rectangle<float> (size, size).withCentre ({ position, middle });
        g.setColour (colour.withAlpha (0.35f * alpha));
        g.fillEllipse (ball.reduced (1.0f));
        glass::draw (g, ball, size * 0.5f, glass::Piece::cap, juce::Colours::white, (over ? 0.62f : 0.46f) * alpha);
        return;
    }
    if (style != juce::Slider::LinearVertical)
        return LookAndFeel_V4::drawLinearSlider (g, x, y, width, height, position, low, high, style, slider);

    const float centre = (float) x + (float) width * 0.5f;
    glass::draw (g, { centre - 3.5f, (float) y - 8.0f, 7.0f, (float) height + 16.0f }, 3.5f, glass::Piece::tube);

    // Marks beside the tube, the long one at 0 dB, where the fader leaves the level alone.
    for (const double db : { 6.0, 0.0, -6.0, -12.0, -24.0, -40.0 })
    {
        const float at = slider.getPositionOfValue (db);
        const bool unity = std::abs (db) < 0.01;
        g.setColour (juce::Colours::white.withAlpha (unity ? 0.6f : 0.22f));
        g.fillRect (centre - (unity ? 13.0f : 10.0f), at - 0.5f, unity ? 7.0f : 4.0f, 1.0f);
        g.fillRect (centre + 6.0f, at - 0.5f, unity ? 7.0f : 4.0f, 1.0f);
    }
    const auto cap = juce::Rectangle<float> (juce::jmin (32.0f, (float) width), 19.0f).withCentre ({ centre, position });
    glass::draw (g, cap, 9.5f, glass::Piece::cap, juce::Colours::white, over ? 0.66f : 0.5f);
    g.setColour (juce::Colours::black.withAlpha (0.45f));
    g.fillRoundedRectangle (cap.withSizeKeepingCentre (cap.getWidth() * 0.45f, 1.6f), 0.8f);
}

void Theme::drawTabButton (juce::TabBarButton& button, juce::Graphics& g, bool over, bool)
{
    const bool front = button.isFrontTab();
    if (front)
        glass::draw (g, button.getLocalBounds().toFloat().reduced (3.0f, 4.0f), 13.0f, glass::Piece::on, juce::Colours::white, 0.2f);
    g.setColour (front ? Colours::text : over ? Colours::text.withAlpha (0.8f) : Colours::muted);
    g.setFont (font (14.5f, Weight::semibold));
    g.drawText (button.getButtonText(), button.getLocalBounds(), juce::Justification::centred, false);
}

void Theme::drawTooltip (juce::Graphics& g, const juce::String& text, int width, int height)
{
    g.fillAll (lookOf (currentApp()).dark.interpolatedWith (juce::Colours::black, 0.3f));
    g.setColour (juce::Colours::white.withAlpha (0.3f));
    g.drawRect (0, 0, width, height);
    g.setColour (Colours::text);
    g.setFont (font (13.5f));
    g.drawFittedText (text, 8, 0, width - 16, height, juce::Justification::centredLeft, 3);
}

void Theme::drawAlertBox (juce::Graphics& g, juce::AlertWindow& window, const juce::Rectangle<int>&, juce::TextLayout& text)
{
    paintSheet (g, window);
    g.setColour (juce::Colours::white.withAlpha (0.3f));
    g.drawRect (window.getLocalBounds(), 1);
    text.draw (g, window.getLocalBounds().reduced (28, 26).withTrimmedBottom (window.getNumButtons() > 0 ? 50 : 0).toFloat());
}

void Theme::drawFileBrowserRow (juce::Graphics& g, int width, int height, const juce::File&, const juce::String& name, juce::Image*, const juce::String&, const juce::String&,
                                bool isFolder, bool isSelected, int, juce::DirectoryContentsDisplayComponent&)
{
    if (isSelected)
        glass::draw (g, { 0.0f, 0.5f, (float) width - 2.0f, (float) height - 1.0f }, 8.0f, glass::Piece::card, juce::Colours::white, 0.2f);
    const float middle = (float) height * 0.5f;
    juce::Path icon;
    if (isFolder)
    {
        icon.addRoundedRectangle (6.0f, middle - 3.5f, 12.0f, 8.0f, 1.5f);
        icon.addRoundedRectangle (6.0f, middle - 5.5f, 6.0f, 5.0f, 1.0f);
    }
    else
        for (const auto& [x, tall] : { std::pair (6.0f, 3.0f), std::pair (9.0f, 8.0f), std::pair (12.0f, 5.0f), std::pair (15.0f, 10.0f) })
            icon.addRoundedRectangle (x, middle - tall * 0.5f, 1.6f, tall, 0.8f);
    g.setColour (accent().withAlpha (isFolder ? 0.6f : 0.9f));
    g.fillPath (icon);
    g.setColour (Colours::text);
    g.setFont (font (14.0f));
    g.drawText (name, 24, 0, width - 28, height, juce::Justification::centredLeft, true);
}

/** What comes after four spaces is a key or a hint, and goes to the right. */
void Theme::drawPopupMenuItem (juce::Graphics& g, const juce::Rectangle<int>& area, bool isSeparator, bool isActive, bool isHighlighted, bool isTicked, bool hasSubMenu,
                               const juce::String& text, const juce::String& shortcut, const juce::Drawable* icon, const juce::Colour* colour)
{
    const auto hint = shortcut.isNotEmpty() ? shortcut : text.fromFirstOccurrenceOf ("    ", false, false).trim();
    LookAndFeel_V4::drawPopupMenuItem (g, area, isSeparator, isActive, isHighlighted, isTicked, hasSubMenu, text.upToFirstOccurrenceOf ("    ", false, false), {}, icon, colour);
    if (hint.isEmpty() || isSeparator)
        return;
    g.setFont (font (13.0f));
    g.setColour (Colours::muted.withMultipliedAlpha (isActive ? 1.0f : 0.5f));
    g.drawText (hint, area.withTrimmedRight (12), juce::Justification::centredRight, true);
}

void Theme::drawPopupMenuBackgroundWithOptions (juce::Graphics& g, int width, int height, const juce::PopupMenu::Options&)
{
    const auto& look = lookOf (currentApp());
    g.setGradientFill (juce::ColourGradient (look.dark.interpolatedWith (look.tile, 0.30f), 0.0f, 0.0f, look.dark, 0.0f, (float) height * 0.6f, false));
    g.fillAll();
    g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.5f), 0.0f, 0.0f, juce::Colours::white.withAlpha (0.12f), 0.0f, (float) height, false));
    g.drawRect (0, 0, width, height);
}

void Theme::drawScrollbar (juce::Graphics& g, juce::ScrollBar& bar, int x, int y, int width, int height, bool vertical, int start, int size, bool over, bool down)
{
    if (size <= 0)
        return;
    const auto track = juce::Rectangle<int> (x, y, width, height).toFloat();
    const auto thumb = (vertical ? track.withY ((float) start).withHeight ((float) size) : track.withX ((float) start).withWidth ((float) size)).reduced (2.0f);
    g.setColour (bar.findColour (juce::ScrollBar::thumbColourId).withMultipliedAlpha (over || down ? 1.7f : 1.0f));
    g.fillRoundedRectangle (thumb, juce::jmin (thumb.getWidth(), thumb.getHeight()) * 0.5f);
}

void Theme::fillTextEditorBackground (juce::Graphics& g, int width, int height, juce::TextEditor&)
{
    glass::draw (g, juce::Rectangle<int> (width, height).toFloat(), juce::jmin (12.0f, (float) height * 0.5f), glass::Piece::well);
}

void Theme::drawTextEditorOutline (juce::Graphics& g, int width, int height, juce::TextEditor& editor)
{
    if (editor.hasKeyboardFocus (true) && ! editor.isReadOnly())
    {
        g.setColour (accent().withAlpha (0.8f));
        g.drawRoundedRectangle (juce::Rectangle<int> (width, height).toFloat().reduced (0.7f), juce::jmin (12.0f, (float) height * 0.5f), 1.4f);
    }
}

void Theme::drawToggleButton (juce::Graphics& g, juce::ToggleButton& button, bool over, bool)
{
    const auto box = juce::Rectangle<float> (30.0f, 17.0f).withCentre ({ 18.0f, (float) button.getHeight() * 0.5f });
    const bool on = button.getToggleState();
    const float alpha = button.isEnabled() ? 1.0f : 0.4f;
    g.setColour ((on ? accent() : juce::Colours::black.withAlpha (0.3f)).withMultipliedAlpha ((on ? 0.8f : 1.0f) * alpha));
    g.fillRoundedRectangle (box, 8.5f);
    glass::draw (g, box, 8.5f, glass::Piece::tube, juce::Colours::white, 0.0f);
    glass::draw (g, juce::Rectangle<float> (14.0f, 14.0f).withCentre ({ on ? box.getRight() - 8.5f : box.getX() + 8.5f, box.getCentreY() }), 7.0f, glass::Piece::cap, juce::Colours::white, (over ? 0.9f : 0.75f) * alpha);
    if (button.hasKeyboardFocus (false))
    {
        g.setColour (juce::Colours::white.withAlpha (0.95f));
        g.drawRoundedRectangle (box.expanded (2.5f), 11.0f, 1.6f);
    }
    g.setColour (Colours::text.withMultipliedAlpha (alpha));
    g.setFont (font (14.0f));
    g.drawText (button.getButtonText(), button.getLocalBounds().withTrimmedLeft (40), juce::Justification::centredLeft, true);
}

//==============================================================================
void Theme::drawDocumentWindowTitleBar (juce::DocumentWindow& window, juce::Graphics& g, int width, int height, int, int, const juce::Image*, bool)
{
    const auto look = lookOf (currentApp());
    g.setGradientFill (juce::ColourGradient (look.darkest.brighter (0.14f), 0.0f, 0.0f, look.darkest, 0.0f, (float) height, false));
    g.fillRect (0, 0, width, height);
    g.setColour (window.isActiveWindow() ? Colours::text : Colours::muted);
    g.setFont (font (16.5f, Weight::semibold));
    g.drawText (window.getName(), juce::Rectangle<int> (width, height).reduced (66, 0), juce::Justification::centred, true);
}

/** A light with its sign always on it, so it's plain what it does. */
class WindowLight : public juce::Button
{
public:
    explicit WindowLight (int t) : Button (t == juce::DocumentWindow::closeButton ? "Close" : t == juce::DocumentWindow::minimiseButton ? "Put away" : "Fill the screen"), type (t)    { setPaintingIsUnclipped (true); }    // its glow reaches further than it does
    void paintButton (juce::Graphics& g, bool over, bool down) override
    {
        const auto centre = getLocalBounds().toFloat().getCentre();
        const bool close = type == juce::DocumentWindow::closeButton;
        const auto colour = juce::Colour (close ? 0xffff5a52 : type == juce::DocumentWindow::minimiseButton ? 0xffffbd3a : 0xff36cf55);
        glass::drawLight (g, centre, over ? 19.0f : 17.0f, colour, down ? 0.6f : 0.9f);
        g.setColour (juce::Colours::black.withAlpha (0.75f));
        const float r = 3.4f;
        if (close)
        {
            g.drawLine (centre.x - r, centre.y - r, centre.x + r, centre.y + r, 1.7f);
            g.drawLine (centre.x + r, centre.y - r, centre.x - r, centre.y + r, 1.7f);
            return;
        }
        g.drawLine (centre.x - r - 0.5f, centre.y, centre.x + r + 0.5f, centre.y, 1.7f);
        if (type == juce::DocumentWindow::maximiseButton)
            g.drawLine (centre.x, centre.y - r - 0.5f, centre.x, centre.y + r + 0.5f, 1.7f);
    }

private:
    const int type;
};

juce::Button* Theme::createDocumentWindowButton (int type)    { return new WindowLight (type); }

void Theme::positionDocumentWindowButtons (juce::DocumentWindow&, int x, int y, int, int height, juce::Button* minimise, juce::Button* maximise, juce::Button* close, bool)
{
    int at = x + 4;
    for (auto* button : { close, minimise, maximise })
        if (button != nullptr)
        {
            button->setBounds (at, y, 30, height);    // more to aim at than what's drawn
            at += 30;
        }
}

} // namespace root
