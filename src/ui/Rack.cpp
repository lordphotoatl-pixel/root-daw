#include "Rack.h"
#include "Display.h"

namespace root
{

static constexpr int kCatalogueWidth = 268, kHeading = 30, kGap = 6;

const ModuleStyle& styleOf (const juce::String& module)
{
    static const ModuleStyle kiln  { Colours::kiln,  juce::Colour (0xff2a2622), juce::Colour (0xff4a4038), juce::Colour (0xffeee4d8) };
    static const ModuleStyle echo  { Colours::echo,  juce::Colour (0xff182530), juce::Colour (0xff2c4657), juce::Colour (0xffdceef6) };
    static const ModuleStyle stomp { Colours::stomp, juce::Colour (0xff2c3324), juce::Colour (0xff4c573c), juce::Colour (0xffe9ecd9) };
    return module == "echo" ? echo : module == "stomp" ? stomp : kiln;
}

/** A brushed-metal grain, made once and tiled over every plate. */
static const juce::Image& brushedMetal()
{
    static const auto image = []
    {
        juce::Image result (juce::Image::ARGB, 256, 128, true);
        juce::Random random (11);
        for (int y = 0; y < result.getHeight(); ++y)
        {
            float shade = random.nextFloat() - 0.5f;
            for (int x = 0; x < result.getWidth(); ++x)
            {
                if (random.nextInt (90) == 0)
                    shade = random.nextFloat() - 0.5f;
                result.setPixelAt (x, y, (shade > 0.0f ? juce::Colours::white : juce::Colours::black).withAlpha (std::abs (shade) * 0.075f));
            }
        }
        return result;
    }();
    return image;
}

//==============================================================================
/** A knob with its name and value written underneath. */
class Knob : public juce::Slider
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
        setTitle (param.label);
        setTooltip ("Drag up or down. Hold Shift for fine steps, double-click to reset.");
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        setMouseDragSensitivity (e.mods.isShiftDown() ? 1400 : 180);
        Slider::mouseDown (e);
    }

    juce::String getTextFromValue (double value) override    { return param.text ((float) value); }

    void paint (juce::Graphics& g) override
    {
        const auto accent = findColour (rotarySliderFillColourId);
        const float size = 42.0f;
        const auto centre = juce::Point<float> ((float) getWidth() * 0.5f, size * 0.5f + 1.0f);
        const float start = juce::MathConstants<float>::pi * 1.25f, end = juce::MathConstants<float>::pi * 2.75f;
        const float angle = start + (float) getValue() * (end - start), radius = size * 0.5f - 2.0f;

        juce::Path ring, value;
        const juce::PathStrokeType stroke (2.5f, juce::PathStrokeType::curved, juce::PathStrokeType::butt);
        ring.addCentredArc (centre.x, centre.y, radius, radius, 0.0f, start, end, true);
        g.setColour (juce::Colours::black.withAlpha (0.55f));
        g.strokePath (ring, stroke);
        value.addCentredArc (centre.x, centre.y, radius, radius, 0.0f, start, angle, true);
        g.setColour (accent);
        g.strokePath (value, stroke);

        const float body = radius - 4.0f;
        g.setColour (juce::Colours::black.withAlpha (0.4f));
        g.fillEllipse (centre.x - body, centre.y - body + 2.0f, body * 2.0f, body * 2.0f);
        g.setGradientFill (juce::ColourGradient (juce::Colour (0xff474747), centre.x, centre.y - body, juce::Colour (0xff171717), centre.x, centre.y + body, false));
        g.fillEllipse (centre.x - body, centre.y - body, body * 2.0f, body * 2.0f);
        g.setColour (juce::Colour (0xff242424));
        g.fillEllipse (centre.x - body + 3.0f, centre.y - body + 3.0f, body * 2.0f - 6.0f, body * 2.0f - 6.0f);
        juce::Path pointer;
        pointer.addRectangle (-1.25f, -body + 1.0f, 2.5f, body * 0.62f);
        g.setColour (juce::Colours::white.withAlpha (0.92f));
        g.fillPath (pointer, juce::AffineTransform::rotation (angle).translated (centre));

        auto text = getLocalBounds().withTrimmedTop ((int) size + 1);
        g.setFont (font (13.0f, Weight::medium));
        g.setColour (juce::Colours::white.withAlpha (0.92f));
        g.drawText (param.text ((float) getValue()), text.removeFromTop (14), juce::Justification::centred, false);
        g.setFont (font (12.5f));
        g.setColour (juce::Colours::white.withAlpha (0.6f));
        g.drawText (param.label, text.removeFromTop (14), juce::Justification::centred, true);
    }

private:
    const DeviceParam& param;
};

/** Sixteen steps. Click one to turn it on, or to move it to the next effect. */
class StepRow : public juce::Component,
                public juce::SettableTooltipClient
{
public:
    StepRow (juce::Colour colour, const juce::StringArray& stepNames) : accent (colour), names (stepNames)
    {
        setTooltip (names.size() > 1 ? "Click a step to change it: " + names.joinIntoString (", ") + ". Right-click clears it."
                          : "Click or drag across steps to turn them on or off");
    }
    std::function<void (int step, int value, bool newGesture)> onStep;

    void refresh (const std::vector<int>& steps, int nowPlaying)
    {
        if (values != steps || playing != nowPlaying)
        {
            values = steps;
            playing = nowPlaying;
            repaint();
        }
    }
    void mouseDown (const juce::MouseEvent& e) override
    {
        const int step = stepAt (e.x), now = values[(size_t) step];
        brush = e.mods.isPopupMenu() ? 0 : (now + 1) % (names.size() + 1);
        onStep (step, brush, true);
    }
    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (const int step = stepAt (e.x); values[(size_t) step] != brush)
            onStep (step, brush, false);
    }
    void paint (juce::Graphics& g) override
    {
        for (int i = 0; i < (int) values.size(); ++i)
        {
            const auto cell = cellAt (i);
            const int value = values[(size_t) i];
            g.setColour (value > 0 ? accent.withMultipliedBrightness (i == playing ? 1.0f : 0.85f)
                                   : juce::Colours::black.withAlpha (i % 8 < 4 ? 0.45f : 0.3f));
            g.fillRect (cell);
            if (i == playing)
            {
                g.setColour (juce::Colours::white.withAlpha (0.85f));
                g.drawRect (cell, 1.0f);
            }
            if (value > 0 && names.size() > 1)
            {
                g.setColour (juce::Colours::black.withAlpha (0.85f));
                g.setFont (font (13.0f, Weight::semibold));
                g.drawText (names[value - 1].substring (0, 1), cell, juce::Justification::centred, false);
            }
        }
    }

private:
    int stepAt (int x) const    { return juce::jlimit (0, 15, x * 16 / juce::jmax (1, getWidth())); }
    juce::Rectangle<float> cellAt (int i) const
    {
        const float width = (float) getWidth() / 16.0f;
        return { (float) i * width + 0.5f, 0.0f, width - 1.5f, (float) getHeight() };
    }
    juce::Colour accent;
    const juce::StringArray names;
    int playing = -1, brush = 0;
    std::vector<int> values = std::vector<int> (16, 0);
};

/** Does its thing only while it's held. */
class PadButton : public juce::TextButton
{
public:
    using TextButton::TextButton;
    std::function<void (bool)> onHold;
    void buttonStateChanged() override
    {
        if (std::exchange (held, isDown()) != held)
            onHold (held);
    }

private:
    bool held = false;
};

//==============================================================================
/** The front plate of one device. */
class DevicePanel : public juce::Component
{
public:
    DevicePanel (Context context, const DeviceState& state, const DeviceInfo& deviceInfo)
        : deviceId (state.id), info (deviceInfo), c (context), style (styleOf (deviceInfo.module)), stepRow (style.accent, deviceInfo.stepNames)
    {
        for (size_t i = 0; i < info.params.size(); ++i)
        {
            auto knob = std::make_unique<Knob> (info.params[i], style.accent);
            knob->onDragStart = [this] { dragging = true; c.session.beginGesture(); };
            knob->onDragEnd = [this] { dragging = false; };
            knob->onValueChange = [this, i, slider = knob.get()]
            {
                if (! dragging)
                    c.session.beginGesture();
                change ([i, value = (float) slider->getValue()] (DeviceState& d) { d.values[i] = value; });
            };
            addAndMakeVisible (*knob);
            knobs.push_back (std::move (knob));
        }

        power.setClickingTogglesState (true);
        power.setTooltip ("Turn this device on or off");
        power.onClick = [this]
        {
            c.session.beginGesture();
            change ([on = power.getToggleState()] (DeviceState& d) { d.bypass = ! on; });
        };
        power.paint = [this] (juce::Graphics& g, bool over)
        {
            const bool on = power.getToggleState();
            const auto light = power.getLocalBounds().toFloat().withSizeKeepingCentre (9.0f, 9.0f);
            g.setColour (juce::Colours::black.withAlpha (0.6f));
            g.fillEllipse (light.expanded (2.5f));
            g.setColour (on ? style.accent : style.accent.withMultipliedSaturation (0.3f).withMultipliedBrightness (over ? 0.55f : 0.35f));
            g.fillEllipse (light);
        };
        addAndMakeVisible (power);

        remove.setTooltip ("Remove");
        remove.onClick = [this]
        {
            juce::MessageManager::callAsync ([&session = c.session, id = deviceId]
            {
                session.edit ([id] (Project& p)
                {
                    std::vector<DeviceState>* chain = nullptr;
                    if (p.findDeviceState (id, &chain) != nullptr)
                        std::erase_if (*chain, [id] (const DeviceState& d) { return d.id == id; });
                });
            });
        };
        remove.paint = [this] (juce::Graphics& g, bool over)
        {
            const auto cross = remove.getLocalBounds().toFloat().withSizeKeepingCentre (8.0f, 8.0f);
            g.setColour (style.ink.withAlpha (over ? 1.0f : 0.5f));
            g.drawLine ({ cross.getTopLeft(), cross.getBottomRight() }, 1.5f);
            g.drawLine ({ cross.getTopRight(), cross.getBottomLeft() }, 1.5f);
        };
        addAndMakeVisible (remove);

        trim.setTooltip ("Output level. Drag up or down, or double-click to type");
        trim.setFont (font (13.0f, Weight::medium));
        trim.setColour (juce::Label::textColourId, style.ink);
        trim.setColour (juce::Label::backgroundColourId, juce::Colours::black.withAlpha (0.35f));
        trim.onDragStart = [this] { c.session.beginGesture(); };
        trim.onNumber = [this] (double value) { change ([value] (DeviceState& d) { d.trimDb = (float) value; }); };
        addAndMakeVisible (trim);

        if (! info.steps.empty())
        {
            stepRow.onStep = [this] (int step, int value, bool first)
            {
                if (first)
                    c.session.beginGesture();
                change ([=] (DeviceState& d) { d.steps[(size_t) step] = value; });
            };
            addAndMakeVisible (stepRow);
        }

        const int trigger = info.findParam ("trig");
        for (const auto& pad : info.pads)
        {
            auto button = std::make_unique<PadButton> (pad.label);
            button->setTooltip ("Hold to play it");
            button->setColour (juce::TextButton::buttonColourId, style.accent.withMultipliedBrightness (0.45f));
            button->onHold = [this, trigger, index = info.findParam (pad.param), value = pad.value] (bool held)
            {
                change ([=] (DeviceState& d)
                {
                    if (held)
                        d.values[(size_t) index] = value;
                    if (trigger >= 0)
                        d.values[(size_t) trigger] = held ? 1.0f : 0.0f;
                });
            };
            addAndMakeVisible (*button);
            pads.push_back (std::move (button));
        }
        display = makeDisplay (info.display, style);
        if (display != nullptr)
            addAndMakeVisible (*display);
        refresh (state);
    }

    int getPreferredWidth (int height) const
    {
        return getControlsWidth (height) + (display != nullptr ? display->getPreferredWidth() + 8 : 0);
    }
    int getControlsWidth (int height) const
    {
        const int columns = ((int) knobs.size() + rowsFor (height) - 1) / rowsFor (height);
        return juce::jmax (columns * kKnobWidth + 20, info.steps.empty() ? 168 : 300,
                           (int) pads.size() * 64 + 20,
                           juce::roundToInt (juce::GlyphArrangement::getStringWidth (font (15.0f, Weight::semibold), info.name)) + 84);
    }

    void refresh (const DeviceState& state)
    {
        for (size_t i = 0; i < knobs.size() && i < state.values.size(); ++i)
            knobs[i]->setValue (state.values[i], juce::dontSendNotification);
        trim.setNumber (state.trimDb);
        steps = state.steps;
        power.setToggleState (! state.bypass, juce::dontSendNotification);
        for (auto& knob : knobs)
            knob->setAlpha (state.bypass ? 0.45f : 1.0f);
        repaint();
    }

    void tick (double beat, bool playing)
    {
        if (! info.steps.empty())
            stepRow.refresh (steps, playing ? (int) ((juce::int64) std::floor (beat * 4.0) & 15) : -1);
        if (display != nullptr)
        {
            std::array<float, 6> shown;
            for (size_t i = 0; i < shown.size(); ++i)
                shown[i] = c.session.getShown (deviceId, i);
            display->tick (shown, power.getToggleState());
        }
        const float db = juce::Decibels::gainToDecibels (c.session.takeDevicePeak (deviceId), -60.0f);
        const float next = juce::jmax (db, level - 1.6f, -60.0f);
        if (std::abs (next - level) > 0.05f)
        {
            level = next;
            repaint (meterArea);
        }
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        if (! e.mods.isPopupMenu())
            return;
        juce::PopupMenu menu;
        const auto edit = [&session = c.session, id = deviceId] (auto action)
        {
            return [&session, id, action]
            {
                session.edit ([&] (Project& p)
                {
                    std::vector<DeviceState>* chain = nullptr;
                    if (auto* device = p.findDeviceState (id, &chain))
                        action (p, *chain, *device);
                });
            };
        };
        menu.addItem ("Reset its settings", edit ([] (Project&, std::vector<DeviceState>&, DeviceState& d)
        {
            auto fresh = makeDeviceState (*findDevice (d.type));
            fresh.id = d.id;
            d = fresh;
        }));
        menu.addItem ("Duplicate", c.session.getProject().findDeviceState (deviceId) != nullptr, false,
                      edit ([] (Project& p, std::vector<DeviceState>& chain, DeviceState& d)
        {
            if ((int) chain.size() >= Project::kMaxDevices)
                return;
            auto copy = d;
            copy.id = p.nextId++;
            chain.insert (chain.begin() + (&d - chain.data()) + 1, copy);
        }));
        juce::PopupMenu targets;
        const auto copyTo = [&] (int trackId, const juce::String& name)
        {
            targets.addItem (name, edit ([trackId] (Project& p, std::vector<DeviceState>&, DeviceState& d)
            {
                auto copy = d;   // the chain it goes into may be the one it came from
                copy.id = p.nextId++;
                if (auto* chain = p.findChain (trackId); chain != nullptr && (int) chain->size() < Project::kMaxDevices)
                    chain->push_back (copy);
            }));
        };
        for (const auto& track : c.session.getProject().tracks)
            copyTo (track.id, track.name);
        copyTo (Project::kMaster, "Master");
        menu.addSubMenu ("Copy to", targets);
        menu.addItem ("Remove", [this] { remove.onClick(); });
        menu.showMenuAsync (juce::PopupMenu::Options().withMousePosition().withDeletionCheck (*this));
    }

    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (e.mods.isPopupMenu() || e.getMouseDownY() > kHeader || e.getDistanceFromDragStart() < 5)
            return;
        if (auto* container = juce::DragAndDropContainer::findParentDragContainerFor (this); container != nullptr && ! container->isDragAndDropActive())
            container->startDragging (Rack::kMoveId + juce::String (deviceId), this);
    }

    void paint (juce::Graphics& g) override
    {
        const auto bounds = getLocalBounds().toFloat().reduced (0.5f);
        g.setColour (style.plate);
        g.fillRoundedRectangle (bounds, 4.0f);
        g.setTiledImageFill (brushedMetal(), 0, 0, 1.0f);
        g.fillRoundedRectangle (bounds, 4.0f);
        g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.07f), 0.0f, 0.0f, juce::Colours::black.withAlpha (0.16f), 0.0f, bounds.getBottom(), false));
        g.fillRoundedRectangle (bounds, 4.0f);
        g.setColour (style.plateEdge);
        g.drawRoundedRectangle (bounds, 4.0f, 1.0f);

        // Header: name and number stamped into a darker band
        auto header = getLocalBounds().removeFromTop (kHeader).reduced (1, 1);
        g.setColour (juce::Colours::black.withAlpha (0.28f));
        g.fillRect (header.withTrimmedTop (2));
        g.setColour (style.accent.withAlpha (power.getToggleState() ? 1.0f : 0.35f));
        g.fillRect (header.removeFromTop (2).reduced (3, 0));
        g.setFont (font (15.0f, Weight::semibold));
        g.setColour (style.ink.withAlpha (power.getToggleState() ? 1.0f : 0.5f));
        g.drawText (info.name, header.withTrimmedLeft (28).withTrimmedRight (26), juce::Justification::centredLeft, true);

        // Footer: output meter and trim
        g.setColour (style.ink.withAlpha (0.6f));
        g.setFont (font (12.5f));
        g.drawText ("Out", meterArea.withX (10).withWidth (24), juce::Justification::centredLeft, false);
        auto bar = meterArea.toFloat().withSizeKeepingCentre ((float) meterArea.getWidth(), 5.0f);
        g.setColour (juce::Colours::black.withAlpha (0.5f));
        g.fillRect (bar);
        g.setColour (level > -0.1f ? Colours::record : style.accent);
        g.fillRect (bar.withWidth (bar.getWidth() * juce::jlimit (0.0f, 1.0f, (level + 60.0f) / 60.0f)));
    }

    void resized() override
    {
        auto area = getLocalBounds();
        auto header = area.removeFromTop (kHeader);
        power.setBounds (header.removeFromLeft (28).withTrimmedTop (2));
        remove.setBounds (header.removeFromRight (26).withTrimmedTop (2));
        auto footer = area.removeFromBottom (kFooter).reduced (10, 4);
        trim.setBounds (footer.removeFromRight (48));
        footer.removeFromRight (8);
        meterArea = footer.withTrimmedLeft (28);

        area.reduce (10, 4);
        if (display != nullptr)
        {
            display->setBounds (area.removeFromLeft (display->getPreferredWidth()).reduced (0, 2));
            area.removeFromLeft (8);
        }
        if (! info.steps.empty())
            stepRow.setBounds (area.removeFromBottom (26).withTrimmedTop (4));
        if (! pads.empty())
        {
            auto row = area.removeFromBottom (32).withTrimmedTop (4);
            const int width = juce::jmin (90, row.getWidth() / (int) pads.size());
            for (auto& pad : pads)
                pad->setBounds (row.removeFromLeft (width).reduced (1, 0));
        }

        const int rows = rowsFor (getHeight()), columns = ((int) knobs.size() + rows - 1) / rows;
        const int rowHeight = juce::jmin (86, area.getHeight() / rows);
        area = area.withSizeKeepingCentre (area.getWidth(), rowHeight * rows);
        for (size_t i = 0; i < knobs.size();)
        {
            auto row = area.removeFromTop (rowHeight);
            const int inRow = juce::jmin (columns, (int) (knobs.size() - i));
            const int width = juce::jmin (kKnobWidth + 14, row.getWidth() / columns);
            row = row.withSizeKeepingCentre (width * inRow, juce::jmin (rowHeight, 72));
            for (int k = 0; k < inRow; ++k, ++i)
                knobs[i]->setBounds (row.removeFromLeft (width));
        }
    }

    const int deviceId;
    const DeviceInfo& info;

private:
    static constexpr int kHeader = 30, kFooter = 28, kKnobWidth = 62;

    /** A plain little button that paints itself. */
    struct PaintedButton : juce::Button
    {
        PaintedButton() : Button ({}) {}
        void paintButton (juce::Graphics& g, bool over, bool) override    { paint (g, over); }
        std::function<void (juce::Graphics&, bool)> paint;
    };

    int rowsFor (int height) const
    {
        const int room = height - kHeader - kFooter - 8 - (info.steps.empty() ? 0 : 26) - (pads.empty() ? 0 : 32);
        return room >= 144 && knobs.size() > 2 ? 2 : 1;
    }
    void change (const std::function<void (DeviceState&)>& apply)
    {
        c.session.adjust ([&] (Project& p) { if (auto* device = p.findDeviceState (deviceId)) apply (*device); });
    }

    Context c;
    const ModuleStyle& style;
    std::vector<std::unique_ptr<Knob>> knobs;
    std::vector<std::unique_ptr<PadButton>> pads;
    std::unique_ptr<DeviceDisplay> display;
    std::vector<int> steps;
    StepRow stepRow;
    PaintedButton power, remove;
    NumberBox trim { -24.0, 24.0, 1 };
    juce::Rectangle<int> meterArea;
    float level = -60.0f;
    bool dragging = false;
};

//==============================================================================
Catalogue::Catalogue (const juce::String& moduleId) : module (moduleId)
{
    search.setTextToShowWhenEmpty ("Search", Colours::faint);
    search.setFont (font (15.0f));
    search.setIndents (8, 5);
    search.onTextChange = [this] { filter(); };
    search.onEscapeKey = [this] { search.clear(); filter(); giveAwayKeyboardFocus(); };
    search.onReturnKey = [this] { returnKeyPressed (0); };
    addAndMakeVisible (search);

    section.addItem ("All", 1);
    for (const auto& [kind, title] : { std::pair (DeviceKind::instrument, "Instruments"), std::pair (DeviceKind::notes, "Note machines"), std::pair (DeviceKind::effect, "Effects") })
        if (std::any_of (deviceCatalogue().begin(), deviceCatalogue().end(), [&] (const auto& info) { return offers (module, info) && info.kind == kind; }))
            section.addItem (title, 2 + (int) kind);
    section.addSeparator();
    juce::StringArray sections;
    for (const auto& info : deviceCatalogue())
        if (offers (module, info))
            sections.addIfNotAlreadyThere (info.section);
    section.addItemList (sections, 10);
    section.setSelectedId (1, juce::dontSendNotification);
    section.setTooltip ("Show one kind of machine, or machines made for one kind of music");
    section.onChange = [this] { filter(); };
    addAndMakeVisible (section);

    list.setRowHeight (42);
    list.setColour (juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
    list.getViewport()->setScrollBarThickness (9);
    addAndMakeVisible (list);
    filter();
}

void Catalogue::showInstruments()
{
    search.clear();
    section.setSelectedId (2 + (int) DeviceKind::instrument, juce::dontSendNotification);
    filter();
}

void Catalogue::filter()
{
    const auto words = juce::StringArray::fromTokens (search.getText().trim(), true);
    const auto find = [&] (bool everywhere)
    {
        shown.clear();
        for (const auto& info : deviceCatalogue())
        {
            const auto all = info.name + " " + info.section + " " + info.category + " " + info.blurb;
            const bool matches = std::all_of (words.begin(), words.end(), [&] (const auto& word) { return all.containsIgnoreCase (word); });
            const int id = section.getSelectedId();
            if (offers (module, info) && matches && (everywhere || id == 1 || id == 2 + (int) info.kind || section.getText() == info.section))
                shown.push_back (&info);
        }
    };
    find (false);
    if (shown.empty())
        find (true);   // it may be under another heading
    std::stable_partition (shown.begin(), shown.end(), [&] (const auto* info) { return info->module == module; });
    // Names that start with what was typed come first.
    if (! words.isEmpty())
        std::stable_partition (shown.begin(), shown.end(), [&] (const auto* info) { return info->name.startsWithIgnoreCase (words[0]); });
    list.updateContent();
    list.setVerticalPosition (0.0);
    list.repaint();
}

void Catalogue::paint (juce::Graphics& g)
{
    g.fillAll (Colours::panel);
    g.setColour (Colours::line);
    g.fillRect (getWidth() - 1, 0, 1, getHeight());
    if (shown.empty())
    {
        g.setColour (Colours::muted);
        g.setFont (font (14.5f));
        g.drawFittedText ("Nothing matches \"" + search.getText() + "\".", list.getBounds().removeFromTop (50).reduced (12, 0), juce::Justification::centredLeft, 2);
    }
}

void Catalogue::paintListBoxItem (int row, juce::Graphics& g, int width, int height, bool selected)
{
    if (! juce::isPositiveAndBelow (row, (int) shown.size()))
        return;
    const auto& info = *shown[(size_t) row];
    if (selected)
        g.fillAll (Colours::raised);
    const auto accent = styleOf (info.module).accent;
    g.setColour (accent.withAlpha (selected ? 1.0f : 0.45f));
    g.fillRect (0, 6, 2, height - 12);
    auto area = juce::Rectangle<int> (width, height).withTrimmedLeft (12).withTrimmedRight (8).reduced (0, 4);
    auto top = area.removeFromTop (19);
    g.setFont (font (12.5f));
    g.setColour (Colours::faint);
    g.drawText (info.category, top, juce::Justification::centredRight, false);
    g.setFont (font (15.0f, Weight::medium));
    g.setColour (Colours::text);
    g.drawText (info.name, top.withTrimmedRight (54), juce::Justification::centredLeft, true);
    g.setFont (font (12.5f));
    g.setColour (Colours::muted);
    g.drawText (info.blurb, area, juce::Justification::centredLeft, true);
}

void Catalogue::listBoxItemDoubleClicked (int row, const juce::MouseEvent&)    { returnKeyPressed (row); }

void Catalogue::returnKeyPressed (int row)
{
    if (juce::isPositiveAndBelow (row, (int) shown.size()))
        onChosen (shown[(size_t) row]->id);
}

juce::var Catalogue::getDragSourceDescription (const juce::SparseSet<int>& rows)
{
    return juce::isPositiveAndBelow (rows[0], (int) shown.size()) ? juce::var (Rack::kAddId + shown[(size_t) rows[0]]->id) : juce::var();
}

juce::String Catalogue::getTooltipForRow (int row)
{
    return juce::isPositiveAndBelow (row, (int) shown.size()) ? shown[(size_t) row]->blurb : juce::String();
}

void Catalogue::resized()
{
    auto area = getLocalBounds().withTrimmedRight (1);
    auto top = area.removeFromTop (38).reduced (8, 5);
    section.setBounds (top.removeFromRight (112));
    top.removeFromRight (6);
    search.setBounds (top);
    list.setBounds (area);
}

//==============================================================================
juce::String Catalogue::getInvitation() const
{
    return module == "echo" ? "Drag a vocal machine here, or double-click one in the list. Echo Channel is a good first one."
                            : "Drag a machine here, or double-click one in the list.";
}

//==============================================================================
Rack::Rack (Context context, const juce::String& module) : c (context), catalogue (module)
{
    catalogue.onChosen = [this] (const juce::String& type) { add (type, 1000); };
    addAndMakeVisible (catalogue);
    viewport.setViewedComponent (&content, false);
    viewport.setScrollBarsShown (false, true);
    viewport.setScrollBarThickness (9);
    addAndMakeVisible (viewport);
    c.session.addChangeListener (this);
    c.view.addChangeListener (this);
    startTimerHz (30);
}

Rack::~Rack()
{
    c.view.removeChangeListener (this);
    c.session.removeChangeListener (this);
}

void Rack::visibilityChanged()
{
    if (isVisible())
        changeListenerCallback (nullptr);
}

void Rack::add (const juce::String& type, int index)
{
    const int target = c.view.selectedTrack;
    const auto* chain = c.session.getProject().findChain (target);
    if (chain == nullptr)
        return c.session.onMessage ("Pick a track first, then add the machine to it.");
    if ((int) chain->size() >= Project::kMaxDevices)
        return c.session.onMessage ("That's the most one track can hold: " + juce::String (Project::kMaxDevices) + " machines.");
    if (const auto* info = findDevice (type); target == Project::kMaster && info != nullptr && info->kind != DeviceKind::effect)
        return c.session.onMessage (info->name + " plays notes, so it goes on a track. The master only takes effects.");
    int added = 0;
    c.session.edit ([&] (Project& p) { added = p.addDevice (target, type, index); });
    changeListenerCallback (nullptr);
    for (const auto& panel : panels)   // bring it into view
        if (panel->deviceId == added)
            viewport.setViewPosition (juce::jmax (0, panel->getRight() + kGap - viewport.getWidth()), 0);
}

void Rack::changeListenerCallback (juce::ChangeBroadcaster*)
{
    if (! isVisible())
        return;
    const auto* chain = c.session.getProject().findChain (c.view.selectedTrack);
    static const std::vector<DeviceState> none;
    const auto& devices = chain != nullptr ? *chain : none;

    bool same = devices.size() == panels.size();
    for (size_t i = 0; same && i < devices.size(); ++i)
        same = panels[i]->deviceId == devices[i].id && panels[i]->info.id == devices[i].type;
    if (! same)
    {
        // Keep the plates that are still there, so a knob being dragged isn't pulled out from under the mouse.
        std::vector<std::unique_ptr<DevicePanel>> next;
        for (const auto& device : devices)
        {
            const auto found = std::find_if (panels.begin(), panels.end(), [&] (const auto& p) { return p != nullptr && p->deviceId == device.id && p->info.id == device.type; });
            if (found != panels.end())
                next.push_back (std::move (*found));
            else if (const auto* info = findDevice (device.type))
            {
                next.push_back (std::make_unique<DevicePanel> (c, device, *info));
                content.addAndMakeVisible (*next.back());
                keepKeyboardFree (*next.back());
            }
        }
        panels = std::move (next);
        resized();
    }
    for (size_t i = 0; i < panels.size() && i < devices.size(); ++i)
        panels[i]->refresh (devices[i]);
    if (std::exchange (shownTrack, c.view.selectedTrack) != shownTrack)
        viewport.setViewPosition (0, 0);
    repaint();
}

void Rack::timerCallback()
{
    if (! isShowing())
        return;
    const double beat = c.playheadSeconds() * c.session.getProject().bpm / 60.0;
    for (auto& panel : panels)
        panel->tick (beat, c.engine.isPlaying());
}

void Rack::paint (juce::Graphics& g)
{
    g.fillAll (Colours::ground);
    auto heading = getLocalBounds().withTrimmedLeft (kCatalogueWidth).removeFromTop (kHeading).withTrimmedLeft (12);
    const auto& p = c.session.getProject();
    const auto* track = p.findTrack (c.view.selectedTrack);
    const bool master = c.view.selectedTrack == Project::kMaster;
    if (track == nullptr && ! master)
    {
        g.setColour (Colours::muted);
        g.setFont (font (15.0f));
        g.drawText ("Pick a track to see its machines.", viewport.getBounds(), juce::Justification::centred, true);
        return;
    }
    g.setColour (track != nullptr ? juce::Colour (track->colour) : Colours::muted);
    g.fillRect (heading.removeFromLeft (8).withSizeKeepingCentre (8, 8));
    heading.removeFromLeft (8);
    g.setColour (Colours::text);
    g.setFont (font (15.0f, Weight::semibold));
    const auto name = track != nullptr ? track->name : juce::String ("Master");
    g.drawText (name, heading, juce::Justification::centredLeft, true);
    if (panels.empty())
    {
        g.setColour (Colours::muted);
        g.setFont (font (15.0f));
        g.drawText (catalogue.getInvitation(), viewport.getBounds(), juce::Justification::centred, true);
    }
}

void Rack::paintOverChildren (juce::Graphics& g)
{
    if (dropIndex < 0)
        return;
    const int x = viewport.getX() + xOfGap (dropIndex) - viewport.getViewPositionX();
    g.setColour (styleOf ({}).accent);
    g.setColour (Colours::text);
    g.fillRect (juce::jlimit (viewport.getX(), getWidth() - 3, x - 1), viewport.getY() + 2, 3, viewport.getHeight() - 4);
}

int Rack::xOfGap (int index) const
{
    if (panels.empty())
        return kGap;
    return index < (int) panels.size() ? panels[(size_t) index]->getX() - kGap / 2 : panels.back()->getRight() + kGap / 2;
}

int Rack::indexAt (int x) const
{
    const int inside = x - viewport.getX() + viewport.getViewPositionX();
    int index = 0;
    while (index < (int) panels.size() && panels[(size_t) index]->getBounds().getCentreX() < inside)
        ++index;
    return index;
}

bool Rack::isInterestedInDragSource (const SourceDetails& details)
{
    const auto text = details.description.toString();
    return (text.startsWith (kAddId) || text.startsWith (kMoveId)) && c.session.getProject().findChain (c.view.selectedTrack) != nullptr;
}

void Rack::itemDragMove (const SourceDetails& details)
{
    dropIndex = details.localPosition.x < viewport.getX() ? -1 : indexAt (details.localPosition.x);
    repaint();
}

void Rack::itemDropped (const SourceDetails& details)
{
    const int index = std::exchange (dropIndex, -1);
    repaint();
    if (index < 0)
        return;
    const auto text = details.description.toString();
    if (text.startsWith (kAddId))
        return add (text.fromFirstOccurrenceOf (":", false, false), index);

    const int id = text.fromFirstOccurrenceOf (":", false, false).getIntValue();
    c.session.edit ([&] (Project& p)
    {
        std::vector<DeviceState>* chain = nullptr;
        if (p.findDeviceState (id, &chain) == nullptr)
            return;
        const auto from = std::find_if (chain->begin(), chain->end(), [id] (const auto& d) { return d.id == id; }) - chain->begin();
        auto device = (*chain)[(size_t) from];
        chain->erase (chain->begin() + from);
        chain->insert (chain->begin() + juce::jlimit (0, (int) chain->size(), index > from ? index - 1 : index), std::move (device));
    });
}

void Rack::resized()
{
    auto area = getLocalBounds();
    catalogue.setBounds (area.removeFromLeft (kCatalogueWidth));
    area.removeFromTop (kHeading);
    viewport.setBounds (area);

    const auto layOut = [&] (int height)
    {
        int x = kGap;
        for (auto& panel : panels)
        {
            const int width = panel->getPreferredWidth (height - kGap);
            panel->setBounds (x, 0, width, height - kGap);
            x += width + kGap;
        }
        content.setSize (x, height);
        return x;
    };
    if (layOut (area.getHeight()) > area.getWidth())
        layOut (area.getHeight() - viewport.getScrollBarThickness());
}

} // namespace root
