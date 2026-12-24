#include "Rack.h"
#include "Routing.h"
#include "devices/RootMachines.h"
#include "Controls.h"
#include "devices/Plugins.h"
#include "Display.h"
#include "engine/Presets.h"

namespace root
{

static constexpr int kHeading = 34;

const ModuleStyle& styleOf (const juce::String& module)
{
    static const auto make = [] (App app) { const auto& look = lookOf (app); return ModuleStyle { look.accent, look.tile, look.dark, juce::Colours::white }; };
    static const ModuleStyle kiln = make (App::kiln), echo = make (App::echo), stomp = make (App::stomp);
    return module == "echo" ? echo : module == "stomp" ? stomp : kiln;
}

//==============================================================================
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
            const float round = juce::jmin (7.0f, cell.getHeight() * 0.35f);
            g.setColour (value > 0 ? accent.withAlpha (i == playing ? 1.0f : 0.75f) : juce::Colours::black.withAlpha (i % 8 < 4 ? 0.34f : 0.2f));
            g.fillRoundedRectangle (cell, round);
            glass::draw (g, cell, round, glass::Piece::button, juce::Colours::white, i == playing ? 0.3f : 0.03f);
            if (value > 0 && names.size() > 1)
            {
                g.setColour (Colours::ink);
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
/** What every machine has besides its own knobs. */
static const std::array<DeviceParam, 4>& commonParams()
{
    const auto level = [] (float v) { return juce::String (v * 48.0f - 24.0f, 1) + " dB"; };
    const auto percent = [] (float most) { return [most] (float v) { return juce::String (juce::roundToInt (v * most)) + "%"; }; };
    static const std::array<DeviceParam, 4> params { { { "in", "In", 0.5f, level }, { "blend", "Blend", 1.0f, percent (100.0f) }, { "width", "Width", 0.5f, percent (200.0f) }, { "out", "Out", 0.5f, level } } };
    return params;
}

class DevicePanel : public juce::Component
{
public:
    /** A card shows the first few knobs, a full panel all of them, and the feature takes up all the room it's given. */
    enum class Size { card, full, feature };

    DevicePanel (Context context, const DeviceState& state, const DeviceInfo& deviceInfo, Size panelSize)
        : deviceId (state.id), info (deviceInfo), c (context), size (panelSize), style (makeStyle (deviceInfo)), stepRow (style.accent, deviceInfo.stepNames)
    {
        for (size_t i = 0; i < info.params.size() && ! info.plugin; ++i)
        {
            auto knob = std::make_unique<Knob> (info.params[i], style.accent);
            connectSlider (c, *knob, [this] { return findTrack(); }, Control::device (deviceId, (int) i));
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
            if (pedal)
                return paintFootswitch (g, over);
            glass::drawLight (g, power.getLocalBounds().toFloat().getCentre(), size == Size::feature ? 14.0f : 11.0f, style.accent, on ? 1.0f : over ? 0.3f : 0.0f);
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

        presets.setTooltip ("Presets: save these settings, or bring back others");
        presets.onClick = [this] { showPresets(); };
        presets.paint = [this] (juce::Graphics& g, bool over)
        {
            const auto centre = presets.getLocalBounds().toFloat().getCentre();
            juce::Path arrow;
            arrow.startNewSubPath (centre.x - 5.0f, centre.y - 2.5f);
            arrow.lineTo (centre.x, centre.y + 2.5f);
            arrow.lineTo (centre.x + 5.0f, centre.y - 2.5f);
            g.setColour (style.ink.withAlpha (over ? 1.0f : 0.6f));
            g.strokePath (arrow, juce::PathStrokeType (1.8f));
        };
        addAndMakeVisible (presets);

        if (info.plugin)
        {
            open.setTooltip ("Open the plugin's own window");
            open.onClick = [this] { c.view.openPlugin (deviceId); };
            addAndMakeVisible (open);
        }

        trim.setTooltip ("Output level. Drag up or down, or double-click to type");
        trim.setFont (font (13.0f, Weight::medium));
        trim.setColour (juce::Label::textColourId, style.ink);
        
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
            button->setColour (juce::TextButton::buttonColourId, style.accent.withAlpha (0.4f));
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
        if (! (pedal || amp) || info.display.isNotEmpty() || size == Size::feature)
        {
            display = makeDisplay (info, style, [&session = c.session, id = deviceId] { return session.getDevice (id); });
            addAndMakeVisible (*display);
        }
        if (info.goesOutside)
        {
            for (const bool in : { false, true })
                addRoute (in ? "Where it comes back from" : "Where it's sent", [this, in]
                {
                    int out = 0, back = 0;
                    if (const auto* now = c.session.getProject().findDeviceState (deviceId); now != nullptr && getInsertChannels (*now, out, back))
                        return makePairMenu (c, in, in ? back : out, [this, in] (int channel)
                        {
                            c.session.edit ([&] (Project& p)
                            {
                                int send = 0, returned = 0;
                                if (auto* device = p.findDeviceState (deviceId); device != nullptr && getInsertChannels (*device, send, returned))
                                    setInsertChannels (*device, in ? send : channel, in ? channel : returned);
                            });
                        });
                    return juce::PopupMenu();
                });
            auto measure = std::make_unique<juce::TextButton> ("Measure the delay");
            measure->setTooltip ("Sends a click through your gear and times how long it takes to come back. Turn your speakers down first");
            measure->onClick = [this]
            {
                c.session.measureInsert (deviceId, [&session = c.session] (int samples)
                {
                    session.onMessage (samples < 0 ? juce::String ("Nothing came back. Check the cables, and that these are the right channels.")
                                                   : "It takes " + juce::String (samples) + " samples to come back. Root plays everything else that much later to match.");
                });
            };
            addAndMakeVisible (*measure);
            routes.push_back (std::move (measure));
        }
        if (info.takesKey)
            addRoute ("Sidechain: the track that sets this machine off", [this] { return makeSidechainMenu (c, deviceId); });
        if (size == Size::feature)
        {
            for (size_t i = 0; i < 4; ++i)
            {
                if (i == 1 && info.kind != DeviceKind::effect)
                    continue;
                auto knob = std::make_unique<Knob> (commonParams()[i], Colours::text);
                static constexpr const char* tips[] = { "How hard this machine is pushed", "How much of it is heard, against what went in", "How wide it comes out: 0% is mono", "How loud it comes out" };
                knob->setTooltip (tips[i]);
                knob->onDragStart = [this] { c.session.beginGesture(); };
                knob->onValueChange = [this, i, k = knob.get()]
                {
                    change ([i, v = (float) k->getValue()] (DeviceState& d)
                    {
                        if (i == 0)       d.inDb = v * 48.0f - 24.0f;
                        else if (i == 1)  d.blend = v;
                        else if (i == 2)  d.width = v * 2.0f;
                        else              d.trimDb = v * 48.0f - 24.0f;
                    });
                };
                addAndMakeVisible (*knob);
                common[i] = std::move (knob);
            }
            other = state;
            for (auto* button : std::initializer_list<juce::Button*> { &compare, &dice, &before, &after })
                addAndMakeVisible (button);
            dice.setVisible (! info.goesOutside && ! info.plugin);    // nobody wants their cables moved at random
            compare.setTooltip ("Keeps two versions of these settings, A and B. Press to hear the other one");
            compare.onClick = [this]
            {
                const auto* now = c.session.getProject().findDeviceState (deviceId);
                if (now == nullptr)
                    return;
                const auto next = std::exchange (other, *now);
                onB = ! onB;
                compare.setButtonText (onB ? "B" : "A");
                c.session.edit ([&] (Project& p)
                {
                    if (auto* device = p.findDeviceState (deviceId))
                    {
                        device->values = next.values;
                        device->steps = next.steps;
                        device->trimDb = next.trimDb;
                        device->inDb = next.inDb;
                        device->blend = next.blend;
                        device->width = next.width;
                    }
                });
            };
            dice.setTooltip ("Turns every knob somewhere new, for ideas. Undo brings the old settings back");
            dice.onClick = [this]
            {
                c.session.edit ([this] (Project& p)
                {
                    if (auto* device = p.findDeviceState (deviceId))
                        for (size_t i = 0; i < device->values.size() && i < info.params.size(); ++i)
                        {
                            auto& random = juce::Random::getSystemRandom();
                            const auto& param = info.params[i];
                            const auto name = param.label.toLowerCase();
                            if (name.contains ("level") || name.contains ("output") || name.contains ("volume") || name.contains ("mix"))
                                continue;     // how loud it is stays as it was
                            device->values[i] = param.choices > 1 ? (float) random.nextInt (param.choices) / (float) (param.choices - 1)
                                                                  : juce::jlimit (0.0f, 1.0f, 0.6f * random.nextFloat() + 0.4f * param.initial);
                        }
                });
            };
            before.setTooltip ("The machine before this one");
            after.setTooltip ("The machine after this one");
            before.onClick = [this] { step (-1); };
            after.onClick = [this] { step (1); };
        }
        refresh (state);
    }

    int getPreferredWidth (int height) const
    {
        if (size == Size::card)
            return 232;
        return getControlsWidth (height) + (display != nullptr ? display->getPreferredWidth() + 8 : 0);
    }
    int getControlsWidth (int height) const
    {
        const int columns = ((int) knobs.size() + rowsFor (height) - 1) / rowsFor (height);
        if (pedal)
            return juce::jmax (columns * kKnobWidth + 24, 164, juce::roundToInt (juce::GlyphArrangement::getStringWidth (font (17.0f, Weight::semibold), info.name)) + 78);
        if (info.plugin)
            return juce::jlimit (210, 330, juce::roundToInt (juce::GlyphArrangement::getStringWidth (font (15.0f, Weight::semibold), info.name)) + 100);
        return juce::jmax (columns * kKnobWidth + 20, info.steps.empty() ? 168 : 300,
                           juce::jmax ((int) pads.size() * 64 + 20, (int) routes.size() * 150 + 10),
                           juce::roundToInt (juce::GlyphArrangement::getStringWidth (font (15.0f, Weight::semibold), info.name)) + 106);
    }

    void refresh (const DeviceState& state)
    {
        values = state.values;
        followAutomation();
        open.setVisible (! info.missing);
        const float everywhere[] = { (state.inDb + 24.0f) / 48.0f, state.blend, state.width * 0.5f, (state.trimDb + 24.0f) / 48.0f };
        for (size_t i = 0; i < common.size(); ++i)
            if (common[i] != nullptr && ! common[i]->isMouseButtonDown())
                common[i]->setValue (everywhere[i], juce::dontSendNotification);
        if (int out = 0, in = 0; routes.size() >= 2 && getInsertChannels (state, out, in))
        {
            routes[0]->setButtonText ("Sent to " + getPairName (out, false));
            routes[1]->setButtonText ("Back from " + getPairName (in, true));
        }
        if (info.takesKey && ! routes.empty())
            routes.back()->setButtonText ("Listens to " + getSidechainName (c, deviceId));
        trim.setNumber (state.trimDb);
        steps = state.steps;
        power.setToggleState (! state.bypass, juce::dontSendNotification);
        for (auto& knob : knobs)
            knob->setAlpha (state.bypass ? 0.45f : 1.0f);
        repaint();
    }

    void followAutomation()
    {
        const auto& p = c.session.getProject();
        const int track = findTrack();
        const auto* lanes = p.findAutomation (track);
        for (size_t i = 0; i < knobs.size() && i < values.size(); ++i)
        {
            const auto control = Control::device (deviceId, (int) i);
            const auto* lane = lanes != nullptr && ! lanes->empty() ? p.findLane (track, control) : nullptr;
            const bool moves = lane != nullptr && lane->isActive();
            knobs[i]->setAutomated (moves);
            if (! knobs[i]->isMouseButtonDown())
                knobs[i]->setValue (moves ? c.session.getControlNow (track, control) : values[i], juce::dontSendNotification);
        }
    }

    void tick (double beat, bool playing)
    {
        followAutomation();
        if (! info.steps.empty())
            stepRow.refresh (steps, playing ? (int) ((juce::int64) std::floor (beat * 4.0) & 15) : -1);
        if (display != nullptr)
        {
            std::array<float, 6> shown;
            for (size_t i = 0; i < shown.size(); ++i)
                shown[i] = c.session.getShown (deviceId, i);
            display->tick (shown, power.getToggleState());
        }
        const auto device = c.session.getDevice (deviceId);
        const auto state = c.session.hasCrashed (deviceId)               ? juce::String ("It stopped working. The song plays on without it")
                         : device != nullptr && device->suspended.load() ? juce::String ("Out of the way for low latency") : juce::String();
        if (std::exchange (notice, state) != state)
        {
            open.setButtonText (c.session.hasCrashed (deviceId) ? "Start again" : "Open");
            repaint();
        }
        const float db = juce::Decibels::gainToDecibels (c.getDevicePeak (deviceId), -60.0f);
        if (size == Size::card)
        {
            const bool lit = c.view.featured == deviceId;
            if (std::exchange (chosen, lit) != lit)
                repaint();
        }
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
        {
            if (c.view.featured != deviceId)
            {
                c.view.featured = deviceId;
                c.view.sendChangeMessage();
            }
            return;
        }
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
        if (info.plugin && ! info.missing)
            menu.addItem ("Open its window", [this] { c.view.openPlugin (deviceId); });
        menu.addItem ("Presets...", [this] { showPresets(); });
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
        if (info.takesKey)
            menu.addSubMenu ("Listens to", makeSidechainMenu (c, deviceId));
        if (const auto* state = c.session.getProject().findDeviceState (deviceId); info.plugin && ! info.missing && state != nullptr)
        {
            if (c.session.hasCrashed (deviceId))
                menu.addItem ("Start it again", [this] { c.session.restartPlugin (deviceId); });
            menu.addItem ("Runs in a program of its own, so it can't take the song down", true, state->separate, edit ([] (Project&, std::vector<DeviceState>&, DeviceState& d) { d.separate = ! d.separate; }));
        }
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
        copyTo (Project::kMaster, "Mix Bus");
        menu.addSubMenu ("Copy to", targets);
        menu.addItem ("Remove", [this] { remove.onClick(); });
        menu.showMenuAsync (juce::PopupMenu::Options().withMousePosition().withDeletionCheck (*this));
    }

    void paintOverChildren (juce::Graphics& g) override
    {
        if (notice.isEmpty())
            return;
        g.setFont (font (13.0f, Weight::medium));
        const int width = juce::jmin (getWidth() - 12, juce::roundToInt (juce::GlyphArrangement::getStringWidth (font (13.0f, Weight::medium), notice)) + 26);
        const auto pill = juce::Rectangle<int> (width, 26).withCentre ({ getWidth() / 2, header() + 14 }).toFloat();
        g.setColour (juce::Colour (0xe6101514));
        g.fillRoundedRectangle (pill, 13.0f);
        g.setColour (Colours::mute);
        g.drawRoundedRectangle (pill.reduced (0.5f), 12.5f, 1.0f);
        g.drawText (notice, pill.reduced (10.0f, 0.0f), juce::Justification::centred, true);
    }

    void mouseDoubleClick (const juce::MouseEvent&) override
    {
        if (info.plugin && ! info.missing)
            c.view.openPlugin (deviceId);
    }

    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (size == Size::feature || e.mods.isPopupMenu() || e.getMouseDownY() > (amp ? grille.getBottom() : header()) || e.getDistanceFromDragStart() < 5)
            return;
        if (auto* container = juce::DragAndDropContainer::findParentDragContainerFor (this); container != nullptr && ! container->isDragAndDropActive())
            container->startDragging (Rack::kMoveId + juce::String (deviceId), this, juce::ScaledImage(), true);    // also onto other windows
    }

    void paint (juce::Graphics& g) override
    {
        if (pedal)
            return paintPedal (g);
        if (amp)
            return paintAmp (g);
        paintSide (g);
        const bool on = power.getToggleState();
        if (size != Size::feature)
        {
            const auto bounds = getLocalBounds().toFloat().reduced (1.0f);
            glass::draw (g, bounds, 16.0f, glass::Piece::card, info.colour != 0 ? style.accent : juce::Colours::white, chosen ? 0.16f : 0.06f);
            if (chosen)
            {
                g.setColour (style.accent.withAlpha (0.65f));
                g.drawRoundedRectangle (bounds.reduced (1.5f), 14.5f, 1.4f);
            }
        }
        auto band = getLocalBounds().removeFromTop (header()).withTrimmedLeft (size == Size::feature ? 34 : 30).withTrimmedRight (size == Size::feature ? 220 : 50);
        g.setFont (font (size == Size::feature ? 21.0f : 15.0f, Weight::semibold));
        g.setColour (Colours::text.withAlpha (on ? 1.0f : 0.5f));
        g.drawText (info.name, band, juce::Justification::centredLeft, true);
        if (size == Size::feature)
        {
            band.removeFromLeft (juce::roundToInt (juce::GlyphArrangement::getStringWidth (font (21.0f, Weight::semibold), info.name)) + 14);
            g.setFont (font (14.0f));
            g.setColour (Colours::muted);
            if (band.getWidth() > 130)
                g.drawText (info.blurb, band.withTrimmedTop (3), juce::Justification::centredLeft, true);
        }

        if (info.plugin)
        {
            auto area = getLocalBounds().withTrimmedTop (header()).withTrimmedBottom (footer()).reduced (14, 8);
            g.setFont (font (14.0f));
            g.setColour (style.ink.withAlpha (0.75f));
            g.drawText (info.category, area.removeFromTop (20), juce::Justification::centred, true);
            if (info.missing)
                g.drawFittedText (juce::String ("This plugin isn't on this computer. ") + (info.kind == DeviceKind::instrument ? "It stays silent" : "Sound passes through")
                                      + ", and its settings are kept.", area, juce::Justification::centred, 4, 1.0f);
        }
        paintMeter (g);
    }

    void paintSide (juce::Graphics& g)
    {
        if (! side.isEmpty())
            glass::draw (g, side.toFloat(), 16.0f, glass::Piece::pill, juce::Colours::white, 0.05f);
    }

    void paintMeter (juce::Graphics& g)
    {
        g.setColour (Colours::muted);
        g.setFont (font (12.5f));
        g.drawText ("Out", meterArea.withX (meterArea.getX() - 28).withWidth (24), juce::Justification::centredLeft, false);
        const auto bar = meterArea.toFloat().withSizeKeepingCentre ((float) meterArea.getWidth(), 7.0f);
        glass::draw (g, bar, 3.5f, glass::Piece::tube);
        const auto lit = bar.reduced (1.5f).withWidth ((bar.getWidth() - 3.0f) * juce::jlimit (0.0f, 1.0f, (level + 60.0f) / 60.0f));
        if (lit.getWidth() > 1.0f)
        {
            const auto colour = level > -0.1f ? Colours::record : style.accent;
            g.setGradientFill (juce::ColourGradient (colour.withMultipliedBrightness (0.5f), bar.getX(), 0.0f, colour.brighter (0.4f), bar.getRight(), 0.0f, false));
            g.fillRoundedRectangle (lit, 2.0f);
        }
    }

    /** A stompbox cast in coloured glass: name at the top, a switch for your foot at the bottom. */
    void paintPedal (juce::Graphics& g)
    {
        const auto box = getLocalBounds().toFloat().reduced (3.0f, 2.0f).withTrimmedBottom (6.0f);
        const bool on = power.getToggleState();
        g.setGradientFill (juce::ColourGradient (style.plate.withMultipliedBrightness (0.55f).withAlpha (0.55f), 0.0f, box.getY(), style.plate.withMultipliedBrightness (1.15f).withAlpha (on ? 0.62f : 0.3f), 0.0f, box.getBottom(), false));
        g.fillRoundedRectangle (box, 24.0f);
        glass::draw (g, box, 24.0f, glass::Piece::pedal, style.plate.interpolatedWith (juce::Colours::white, 0.25f), 0.10f);
        g.setFont (font (17.0f, Weight::semibold));
        g.setColour (Colours::text.withAlpha (on ? 1.0f : 0.6f));
        g.drawText (info.name, getLocalBounds().removeFromTop (header()).withTrimmedLeft (20).withTrimmedRight (58).withTrimmedTop (8), juce::Justification::centredLeft, true);

        // The light beside the switch glows with what comes out of the pedal.
        const float glow = on ? 0.45f + 0.55f * juce::jlimit (0.0f, 1.0f, (level + 50.0f) / 44.0f) : 0.0f;
        glass::drawLight (g, meterArea.toFloat().getCentre(), 12.0f, juce::Colour (0xffff4a4a), glow);
    }

    void paintFootswitch (juce::Graphics& g, bool over)
    {
        const auto whole = power.getLocalBounds().toFloat();
        const auto cap = whole.withSizeKeepingCentre (whole.getHeight() - 4.0f, whole.getHeight() - 4.0f).translated (0.0f, power.isDown() ? 1.0f : 0.0f);
        glass::draw (g, cap.expanded (2.0f), 40.0f, glass::Piece::well);
        glass::draw (g, cap.reduced (2.0f), 40.0f, glass::Piece::cap, juce::Colours::white, over ? 0.62f : 0.46f);
    }

    /** An amp: a dark grille with the speakers glowing through it, and a glass panel with the controls below. */
    void paintAmp (juce::Graphics& g)
    {
        const auto box = getLocalBounds().toFloat().reduced (2.0f).withTrimmedBottom (4.0f);
        const auto tint = style.plate;
        const bool on = power.getToggleState();
        paintSide (g);
        if (size != Size::feature)
        {
            g.setGradientFill (juce::ColourGradient (tint.withMultipliedBrightness (0.5f).withAlpha (0.45f), 0.0f, box.getY(), tint.withMultipliedBrightness (0.85f).withAlpha (0.5f), 0.0f, box.getBottom(), false));
            g.fillRoundedRectangle (box, 24.0f);
            glass::draw (g, box, 24.0f, glass::Piece::pedal, tint.interpolatedWith (juce::Colours::white, 0.3f), 0.08f);
        }
        if (! grille.isEmpty())
        {
            const auto cloth = grille.toFloat();
            glass::draw (g, cloth, 16.0f, glass::Piece::well, juce::Colours::white, 0.55f);
            juce::Graphics::ScopedSaveState state (g);
            juce::Path inside;
            inside.addRoundedRectangle (cloth.reduced (1.5f), 14.5f);
            g.reduceClipRegion (inside);
            const float cone = cloth.getHeight() * 1.25f, loud = on ? juce::jlimit (0.0f, 1.0f, (level + 50.0f) / 50.0f) : 0.0f;
            const int cones = juce::jmax (1, (int) (cloth.getWidth() / (cone * 1.05f)));
            for (int i = 0; i < cones; ++i)
            {
                const juce::Point<float> centre (cloth.getX() + cloth.getWidth() * ((float) i + 0.5f) / (float) cones, cloth.getCentreY());
                const auto ring = juce::Rectangle<float> (cone, cone).withCentre (centre);
                g.setGradientFill (juce::ColourGradient (style.accent.withAlpha (0.08f + 0.42f * loud), centre, style.accent.withAlpha (0.0f), centre.translated (cone * (0.35f + 0.15f * loud), 0.0f), true));
                g.fillEllipse (ring);
                g.setColour (juce::Colours::white.withAlpha (0.14f));
                g.drawEllipse (ring.reduced (2.0f), 1.6f);
                g.setColour (juce::Colours::white.withAlpha (0.08f));
                g.drawEllipse (ring.reduced (cone * 0.12f), 1.0f);
                g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.16f), centre.x, centre.y - cone * 0.16f, juce::Colours::black.withAlpha (0.4f), centre.x, centre.y + cone * 0.16f, false));
                g.fillEllipse (ring.withSizeKeepingCentre (cone * 0.30f, cone * 0.30f));
            }
            g.setColour (juce::Colours::black.withAlpha (0.30f));
            for (float x = cloth.getX() - cloth.getHeight(); x < cloth.getRight(); x += 6.0f)
            {
                g.drawLine (x, cloth.getBottom(), x + cloth.getHeight(), cloth.getY(), 1.6f);
                g.drawLine (x, cloth.getY(), x + cloth.getHeight(), cloth.getBottom(), 1.6f);
            }
        }
        const auto badge = juce::Rectangle<float> (juce::GlyphArrangement::getStringWidth (font (16.0f, Weight::semibold), info.name) + 28.0f, 26.0f).withPosition ((float) power.getRight() + 2.0f, (float) power.getY() + 1.0f);
        glass::draw (g, badge, 13.0f, glass::Piece::pill, juce::Colours::white, 0.16f);
        g.setColour (Colours::text);
        g.setFont (font (16.0f, Weight::semibold));
        g.drawText (info.name, badge, juce::Justification::centred, false);
        if (! controls.isEmpty())
            glass::draw (g, controls.toFloat(), 16.0f, glass::Piece::pill, juce::Colours::white, 0.07f);
        paintMeter (g);
    }

    void resized() override
    {
        auto area = getLocalBounds();
        auto top = area.removeFromTop (amp ? 12 : header());
        auto bottom = area.removeFromBottom (footer());
        const bool big = size == Size::feature;
        if (pedal && ! big)
        {
            remove.setBounds (top.removeFromRight (34).withTrimmedTop (6).withTrimmedRight (8));
            presets.setBounds (top.removeFromRight (22).withTrimmedTop (6));
            bottom.removeFromBottom (12);
            power.setBounds (bottom.withSizeKeepingCentre (38, 38));
            meterArea = bottom.withWidth (24).withX (power.getX() - 38);
            trim.setBounds (bottom.removeFromRight (60).withTrimmedRight (16).withSizeKeepingCentre (44, 20));
        }
        else
        {
            bottom = bottom.withTrimmedLeft (amp ? 16 : 12).withTrimmedRight (amp ? 16 : 12).withTrimmedBottom (amp ? 9 : 5).withTrimmedTop (3);
            trim.setBounds (bottom.removeFromRight (48));
            bottom.removeFromRight (8);
            meterArea = bottom.withTrimmedLeft (28);
            if (! amp)
            {
                top.reduce (4, 0);
                power.setBounds (top.removeFromLeft (26));
                remove.setBounds (top.removeFromRight (24));
                presets.setBounds (top.removeFromRight (24));
                if (big)
                {
                    top = top.withSizeKeepingCentre (top.getWidth(), 28);
                    after.setBounds (top.removeFromRight (30));
                    before.setBounds (top.removeFromRight (30));
                    top.removeFromRight (6);
                    dice.setBounds (top.removeFromRight (64));
                    top.removeFromRight (6);
                    compare.setBounds (top.removeFromRight (34));
                }
            }
        }
        // What every machine has stands at the right.
        const bool room = big && getWidth() >= 470 && getHeight() >= 190;
        side = {};
        for (auto& knob : common)
            if (knob != nullptr)
                knob->setVisible (room || (big && amp && getHeight() >= 290));
        const bool under = ! room && big && amp && getHeight() >= 290;    // beneath the amp's own knobs
        trim.setVisible (! room && ! under);
        if (room)
        {
            side = area.removeFromRight (148).withTrimmedLeft (8).withTrimmedBottom (4);
            auto cells = side.reduced (6, 6);
            const int columns = 2, height = juce::jmin (110, cells.getHeight() / 2);
            cells = cells.withSizeKeepingCentre (cells.getWidth(), height * 2);
            for (size_t i = 0; i < common.size(); ++i)
                if (common[i] != nullptr)
                    common[i]->setBounds (cells.getX() + (int) (i % 2) * cells.getWidth() / columns, cells.getY() + (int) (i / 2) * height, cells.getWidth() / columns, height);
        }
        for (auto& route : routes)
            route->setVisible (size != Size::card);
        if (! routes.empty() && size != Size::card)
        {
            auto row = area.removeFromBottom (32).reduced (10, 2);
            const int width = juce::jmin (190, row.getWidth() / (int) routes.size());
            row = row.withSizeKeepingCentre (width * (int) routes.size(), row.getHeight());
            for (auto& route : routes)
                route->setBounds (row.removeFromLeft (width).reduced (3, 0));
        }
        if (amp)
        {
            area.reduce (big ? 6 : 14, 0);
            controls = area.removeFromBottom (under ? 156 : juce::jlimit (86, 116, area.getHeight() / 2));
            area.removeFromBottom (8);
            grille = area;
            power.setBounds (juce::Rectangle<int> (28, 28).withPosition (grille.getX() + 8, grille.getY() + 8));
            remove.setBounds (juce::Rectangle<int> (26, 26).withPosition (grille.getRight() - 34, grille.getY() + 8));
            presets.setBounds (remove.getBounds().translated (-24, 0));
            if (big)
            {
                // Beside the name, or under it when there is no room.
                auto row = juce::Rectangle<int> (presets.getX() - 180, grille.getY() + 8, 174, 27);
                if (grille.getWidth() < 440)
                    row.setPosition (grille.getX() + 8, grille.getBottom() - 36);
                after.setBounds (row.removeFromRight (30));
                before.setBounds (row.removeFromRight (30));
                row.removeFromRight (6);
                dice.setBounds (row.removeFromRight (64));
                row.removeFromRight (6);
                compare.setBounds (row.removeFromRight (34));
                if (display != nullptr)
                    display->setBounds (grille.withTrimmedTop (42).withTrimmedBottom (8).reduced (10, 0).removeFromRight (juce::jmin (240, grille.getWidth() / 2)));
            }
            area = controls.reduced (10, 4);
            if (under)
            {
                auto row = area.removeFromBottom (74).withSizeKeepingCentre (juce::jmin (320, area.getWidth()), 74);
                for (auto& knob : common)
                    if (knob != nullptr)
                        knob->setBounds (row.removeFromLeft (row.getWidth() / juce::jmax (1, (int) (&common.back() - &knob) + 1)));
            }
        }
        else
            area.reduce (12, 4);
        if (info.plugin)
            open.setBounds (area.withTrimmedTop (22).withSizeKeepingCentre (120, 32));

        int rows = rowsFor (getHeight()), shown = (int) knobs.size();
        if (big && ! amp)
            rows = juce::jmax (1, (shown * 70 + area.getWidth() - 1) / juce::jmax (70, area.getWidth()));
        if (display != nullptr && ! amp)
        {
            if (size == Size::full)
            {
                display->setBounds (area.removeFromLeft (display->getPreferredWidth()).reduced (0, 2));
                area.removeFromLeft (8);
            }
            else if (info.plugin)
                display->setBounds (area.removeFromTop (juce::jmin (size == Size::card ? 40 : area.getHeight() - 90, area.getHeight() / 2)));
            else
            {
                const int below = (info.steps.empty() || ! big ? 0 : 38) + (pads.empty() || ! big ? 0 : 38), knobHeight = shown == 0 ? 0 : big ? juce::jlimit (78, 118, (area.getHeight() - below) * 2 / 5 / rows) : 76;
                display->setBounds (area.removeFromTop (juce::jmax (24, area.getHeight() - below - knobHeight * rows - (big ? 10 : 4))));
                area.removeFromTop (big ? 10 : 4);
            }
        }
        const bool extras = size != Size::card;
        stepRow.setVisible (! info.steps.empty() && extras);
        if (stepRow.isVisible())
            stepRow.setBounds (area.removeFromBottom (big ? 36 : 28).withTrimmedTop (4));
        for (auto& pad : pads)
            pad->setVisible (extras);
        if (! pads.empty() && extras)
        {
            auto row = area.removeFromBottom (big ? 38 : 32).withTrimmedTop (4);
            const int width = juce::jmin (big ? 130 : 90, row.getWidth() / (int) pads.size());
            for (auto& pad : pads)
                pad->setBounds (row.removeFromLeft (width).reduced (2, 0));
        }

        if (size == Size::card)
        {
            rows = 1;
            shown = juce::jmin (shown, juce::jmax (1, area.getWidth() / 52));
        }
        for (size_t i = 0; i < knobs.size(); ++i)
            knobs[i]->setVisible ((int) i < shown);
        if (shown == 0)
            return;
        const int columns = (shown + rows - 1) / rows, rowHeight = juce::jmin (big ? 122 : 86, area.getHeight() / rows);
        area = area.withSizeKeepingCentre (area.getWidth(), rowHeight * rows);
        for (int i = 0; i < shown;)
        {
            auto row = area.removeFromTop (rowHeight);
            const int inRow = juce::jmin (columns, shown - i), width = juce::jmin (big ? 118 : kKnobWidth + 14, row.getWidth() / columns);
            row = row.withSizeKeepingCentre (width * inRow, big ? rowHeight : juce::jmin (rowHeight, 74));
            for (int k = 0; k < inRow; ++k, ++i)
                knobs[(size_t) i]->setBounds (row.removeFromLeft (width));
        }
    }

    const int deviceId;
    const DeviceInfo& info;

private:
    static constexpr int kKnobWidth = 62;
    /** A button that says where the sound goes to or comes from, and opens a menu to change it. */
    void addRoute (const juce::String& tooltip, std::function<juce::PopupMenu()> menu)
    {
        auto button = std::make_unique<juce::TextButton>();
        button->setTooltip (tooltip);
        button->onClick = [this, b = button.get(), menu] { menu().showMenuAsync (juce::PopupMenu::Options().withTargetComponent (b).withDeletionCheck (*this)); };
        addAndMakeVisible (*button);
        routes.push_back (std::move (button));
    }
    int header() const    { return size == Size::feature ? 42 : pedal ? 34 : 32; }
    int footer() const    { return size == Size::feature ? 30 : pedal ? 56 : amp ? 38 : 30; }

    /** Shows the machine before or after this one in the chain instead. */
    void step (int by)
    {
        const auto* chain = c.session.getProject().findChain (c.view.selectedTrack);
        if (chain == nullptr)
            return;
        for (int i = 0; i < (int) chain->size(); ++i)
            if ((*chain)[(size_t) i].id == deviceId && juce::isPositiveAndBelow (i + by, (int) chain->size()))
            {
                c.view.featured = (*chain)[(size_t) (i + by)].id;
                juce::MessageManager::callAsync ([&view = c.view] { view.sendChangeMessage(); });
                return;
            }
    }

    /** Pedals come in their own colours, and instruments wear theirs on the edge. */
    static ModuleStyle makeStyle (const DeviceInfo& info)
    {
        auto result = styleOf (info.module);
        if (info.colour == 0)
            return result;
        const juce::Colour own (info.colour);
        if (info.look == "pedal")
        {
            result.plate = own;
            result.plate = own.withMultipliedSaturation (1.25f);
            result.accent = own.withMultipliedSaturation (0.75f).withBrightness (1.0f);
        }
        else if (info.look == "amp")
        {
            result.plate = own;
            result.accent = juce::Colour (0xffffa63d);
        }
        else
        {
            result.plate = own;
            result.accent = own.withMultipliedSaturation (0.85f).withBrightness (1.0f);
        }
        return result;
    }

    /** A plain little button that paints itself. */
    struct PaintedButton : juce::Button
    {
        PaintedButton() : Button ({}) {}
        void paintButton (juce::Graphics& g, bool over, bool) override    { paint (g, over); }
        std::function<void (juce::Graphics&, bool)> paint;
    };

    int rowsFor (int height) const
    {
        if (amp)
            return 1;
        const int room = height - header() - footer() - 12 - (routes.empty() ? 0 : 32) - (info.steps.empty() ? 0 : 26) - (pads.empty() ? 0 : 32);
        return room >= 144 && knobs.size() > 2 ? 2 : 1;
    }
    /** The track this device is on now: it can be moved. */
    int findTrack() const
    {
        for (const auto& track : c.session.getProject().tracks)
            for (const auto& device : track.devices)
                if (device.id == deviceId)
                    return track.id;
        return Project::kMaster;
    }

    void showPresets()
    {
        juce::PopupMenu menu, gone;
        const auto names = Presets::list (info);
        for (const auto& name : names)
        {
            menu.addItem (name, [this, name]
            {
                if (auto loaded = Presets::load (info, name))
                    c.session.edit ([&] (Project& p)
                    {
                        if (auto* device = p.findDeviceState (deviceId))
                        {
                            loaded->id = deviceId;
                            loaded->bypass = device->bypass;
                            *device = *loaded;
                        }
                    });
                else
                    c.session.onMessage ("That preset couldn't be read.");
            });
            gone.addItem (name, [this, name] { Presets::remove (info, name); });
        }
        if (names.isEmpty())
            menu.addItem ("No presets of your own yet", false, false, [] {});
        menu.addSeparator();
        menu.addItem ("Save these settings...", ! info.missing, false, [this]
        {
            askForText (this, "Save " + info.name + "'s settings as", {}, "Save", [safe = SafePointer<DevicePanel> (this)] (const juce::String& name)
            {
                if (safe == nullptr)
                    return;
                auto& session = safe->c.session;
                session.capturePlugins();
                if (const auto* device = session.getProject().findDeviceState (safe->deviceId))
                {
                    const auto result = Presets::save (*device, name);
                    session.onMessage (result.wasOk() ? "Saved. It's under the arrow on every " + safe->info.name + "." : result.getErrorMessage());
                }
            });
        });
        if (! names.isEmpty())
            menu.addSubMenu ("Delete", gone);
        menu.addItem ("Show the presets folder", [] { Presets::getFolder().createDirectory(); Presets::getFolder().startAsProcess(); });
        menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (presets).withDeletionCheck (*this));
    }

    void change (const std::function<void (DeviceState&)>& apply)
    {
        c.session.adjust ([&] (Project& p) { if (auto* device = p.findDeviceState (deviceId)) apply (*device); });
    }

    Context c;
    const Size size;
    const bool pedal = info.look == "pedal" && size == Size::full, amp = info.look == "amp" && size != Size::card;
    const ModuleStyle style;
    juce::Rectangle<int> grille, controls, side;
    std::vector<std::unique_ptr<Knob>> knobs;
    std::array<std::unique_ptr<Knob>, 4> common;
    std::vector<std::unique_ptr<juce::TextButton>> routes;
    juce::String notice;
    std::vector<std::unique_ptr<PadButton>> pads;
    std::unique_ptr<DeviceDisplay> display;
    std::vector<int> steps;
    StepRow stepRow;
    PaintedButton power, remove, presets;
    juce::TextButton open { "Open" }, compare { "A" }, dice { "Ideas" };
    IconButton before { Icon::back, "" }, after { Icon::forward, "" };
    DeviceState other;
    bool onB = false, chosen = false;
    std::vector<float> values;
    NumberBox trim { -24.0, 24.0, 1 };
    juce::Rectangle<int> meterArea;
    float level = -60.0f;
};

//==============================================================================
void addMachinesTo (juce::PopupMenu& menu, const std::vector<const DeviceInfo*>& machines, std::function<void (const DeviceInfo&)> chosen, bool enabled)
{
    static constexpr size_t kFew = 40;
    const auto put = [&] (juce::PopupMenu& into, const DeviceInfo& info)
    {
        juce::PopupMenu::Item item (info.name);
        item.shortcutKeyDescription = info.category;
        item.isEnabled = enabled;
        item.action = [chosen, &info] { chosen (info); };
        into.addItem (std::move (item));
    };
    std::vector<std::pair<juce::String, std::vector<const DeviceInfo*>>> sections;
    if (machines.size() > kFew)
        for (const auto* info : machines)
        {
            auto found = std::find_if (sections.begin(), sections.end(), [&] (const auto& s) { return s.first == info->section; });
            if (found == sections.end())
                found = sections.insert (sections.end(), { info->section, {} });
            found->second.push_back (info);
        }
    if (sections.size() < 2)
    {
        for (const auto* info : machines)
            put (menu, *info);
        return;
    }
    for (const auto& [title, those] : sections)
    {
        juce::PopupMenu section;
        for (const auto* info : those)
            put (section, *info);
        menu.addSubMenu (title, section);
    }
}

void Catalogue::collect()
{
    all.clear();
    const auto add = [this] (const DeviceInfo& info)
    {
        all.push_back ({ &info, info.name.toLowerCase(), (info.name + " " + info.section + " " + info.category + " " + info.blurb + " " + info.origin).toLowerCase() });
    };
    // Its own machines first, then what it borrows from the others.
    for (const bool own : { true, false })
        for (const auto& info : deviceCatalogue())
            if (offers (module, info) && (info.module == module) == own)
                add (info);
    if (module == "kiln")
        for (const auto* info : PluginStore::get().getAll())
            add (*info);
    search.setTextToShowWhenEmpty ("Search " + juce::String (all.size()) + " machines", Colours::faint);
}

Catalogue::~Catalogue()
{
    PluginStore::get().removeChangeListener (this);
}

Catalogue::Catalogue (const juce::String& moduleId) : module (moduleId)
{
    PluginStore::get().addChangeListener (this);
    plugins.setTooltip ("Find VST3 plugins on this computer");
    plugins.onClick = [this] { onPlugins(); };
    if (module == "kiln")
        addAndMakeVisible (plugins);

    search.setFont (font (15.0f));
    search.setIndents (8, 5);
    search.onTextChange = [this] { filter(); };
    search.onEscapeKey = [this] { search.clear(); filter(); giveAwayKeyboardFocus(); };
    search.onReturnKey = [this] { returnKeyPressed (0); };
    addAndMakeVisible (search);

    collect();
    fillSections();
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

void Catalogue::fillSections()
{
    auto& menu = *section.getRootMenu();
    const auto put = [&menu] (int id, const juce::String& title, int count)
    {
        juce::PopupMenu::Item item (title);
        item.itemID = id;
        item.shortcutKeyDescription = count > 0 ? juce::String (count) : juce::String();
        menu.addItem (std::move (item));
    };
    const auto count = [this] (auto&& wanted) { return (int) std::count_if (all.begin(), all.end(), [&] (const Offer& offer) { return wanted (*offer.info); }); };
    put (1, "All", (int) all.size());
    for (const auto& [kind, title] : { std::pair (DeviceKind::instrument, "Instruments"), std::pair (DeviceKind::notes, "Note machines"), std::pair (DeviceKind::effect, "Effects") })
        if (const int found = count ([k = kind] (const DeviceInfo& info) { return info.kind == k; }); found > 0)
            put (2 + (int) kind, title, found);

    static const juce::StringArray styles { "Lab", "Rap", "House", "Pop", "Vocal" };
    juce::StringArray groups[3];   // for one kind of music, things to play, and things to play through
    for (const auto& offer : all)
    {
        const auto& name = offer.info->section;
        if (name == kPluginSection || name == "Instruments")   // they have a line of their own
            continue;
        const int playing = count ([&] (const DeviceInfo& info) { return info.section == name && info.kind == DeviceKind::instrument; });
        if (! groups[0].contains (name) && ! groups[1].contains (name) && ! groups[2].contains (name))
            groups[styles.contains (name) ? 0 : playing * 2 > count ([&] (const DeviceInfo& info) { return info.section == name; }) ? 1 : 2].add (name);
    }
    if (module == "kiln")
    {
        sections.add (kPluginSection);
        put (kFirstSection, kPluginSection, 0);
    }
    static constexpr const char* kTitles[] = { "Made for", "To play", "Effects" };
    const bool many = groups[0].size() + groups[1].size() + groups[2].size() > 10;
    for (int i = 0; i < 3; ++i)
    {
        if (groups[i].isEmpty())
            continue;
        if (i > 0)
            groups[i].sort (true);
        if (many && i == 2)
            menu.addColumnBreak();
        if (many)
            menu.addSectionHeader (kTitles[i]);
        else
            menu.addSeparator();
        for (const auto& name : groups[i])
        {
            put (kFirstSection + sections.size(), name, count ([&] (const DeviceInfo& info) { return info.section == name; }));
            sections.add (name);
        }
    }
}

void Catalogue::showInstruments()
{
    search.clear();
    section.setSelectedId (2 + (int) DeviceKind::instrument, juce::dontSendNotification);
    filter();
}

void Catalogue::filter()
{
    const auto words = juce::StringArray::fromTokens (search.getText().trim().toLowerCase(), true);
    const int id = section.getSelectedId();
    const auto heading = sections[id - kFirstSection];
    const auto find = [&] (bool everywhere)
    {
        // Names that start with what was typed come first, then the other names it's in, then the rest.
        std::vector<const DeviceInfo*> ranks[3];
        for (const auto& [info, name, text] : all)
            if ((everywhere || id == 1 || id == 2 + (int) info->kind || (id >= kFirstSection && heading == info->section))
                && std::all_of (words.begin(), words.end(), [&t = text] (const auto& word) { return t.contains (word); }))
                ranks[words.isEmpty() || name.startsWith (words[0]) ? 0 : name.contains (words[0]) ? 1 : 2].push_back (info);
        shown = std::move (ranks[0]);
        for (int i = 1; i < 3; ++i)
            shown.insert (shown.end(), ranks[i].begin(), ranks[i].end());
    };
    find (false);
    if (shown.empty() && ! words.isEmpty())
        find (true);   // it may be under another heading
    list.updateContent();
    list.setVerticalPosition (0.0);
    list.repaint();
}

void Catalogue::paint (juce::Graphics& g)
{
    if (shown.empty())
    {
        g.setColour (Colours::muted);
        g.setFont (font (14.5f));
        g.drawFittedText (search.isEmpty() ? juce::String ("No plugins yet. Press Plugins below to look for them.") : "Nothing matches \"" + search.getText() + "\".", list.getBounds().removeFromTop (50).reduced (12, 0), juce::Justification::centredLeft, 2, 1.0f);
    }
}

void Catalogue::paintListBoxItem (int row, juce::Graphics& g, int width, int height, bool selected)
{
    if (! juce::isPositiveAndBelow (row, (int) shown.size()))
        return;
    const auto& info = *shown[(size_t) row];
    const auto accent = styleOf (info.module).accent;
    if (selected)
        glass::draw (g, juce::Rectangle<int> (width, height).toFloat().reduced (3.0f, 1.0f), 12.0f, glass::Piece::pill, juce::Colours::white, 0.16f);
    glass::drawLight (g, { 13.0f, 15.0f }, 7.0f, info.colour != 0 ? juce::Colour (info.colour).withBrightness (0.95f) : accent, selected ? 1.0f : 0.55f);
    auto area = juce::Rectangle<int> (width, height).withTrimmedLeft (24).withTrimmedRight (12).reduced (0, 4);
    auto top = area.removeFromTop (18);
    g.setFont (font (12.5f));
    g.setColour (Colours::faint);
    g.drawText (info.category, top, juce::Justification::centredRight, false);
    g.setFont (font (15.0f, Weight::medium));
    g.setColour (Colours::text);
    g.drawText (info.name, top.withTrimmedRight (juce::roundToInt (juce::GlyphArrangement::getStringWidth (font (12.5f), info.category)) + 6), juce::Justification::centredLeft, true);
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
    if (! juce::isPositiveAndBelow (row, (int) shown.size()))
        return {};
    const auto& info = *shown[(size_t) row];
    return info.origin.isEmpty() ? info.blurb : info.blurb + "\n" + info.origin;
}

void Catalogue::resized()
{
    auto area = getLocalBounds();
    search.setBounds (area.removeFromTop (30).reduced (2, 0));
    area.removeFromTop (6);
    section.setBounds (area.removeFromTop (28).reduced (2, 0));
    area.removeFromTop (6);
    if (plugins.isVisible())
        plugins.setBounds (area.removeFromBottom (34).reduced (2, 2));
    list.setBounds (area);
}

//==============================================================================
juce::String Catalogue::getInvitation() const
{
    if (module == "stomp")
        return "Drag a pedal, an amp or an instrument here, or double-click one in the list.";
    return module == "echo" ? "Drag a vocal machine here, or double-click one in the list. Echo Channel is a good first one."
                            : "Drag a machine here, or double-click one in the list.";
}

//==============================================================================
/** What the devices stand on. Stomp's is a wooden board, with a cable from each pedal to the next. */
class Rack::Content : public juce::Component
{
public:
    explicit Content (Rack& r) : rack (r)    {}
    void paint (juce::Graphics& g) override
    {
        if (rack.gap < 10)
            return;
        for (size_t i = 0; i <= rack.panels.size() && ! rack.panels.empty(); ++i)
        {
            const float y = (float) getHeight() * 0.36f;
            const float from = i == 0 ? -4.0f : (float) rack.panels[i - 1]->getRight() - 4.0f, to = i < rack.panels.size() ? (float) rack.panels[i]->getX() + 4.0f : from + 60.0f;
            juce::Path cable;
            cable.startNewSubPath (from, y);
            cable.cubicTo (from + (to - from) * 0.7f, y + 3.0f, from + (to - from) * 0.3f, y + 21.0f, to, y + 18.0f);
            g.setColour (juce::Colours::black.withAlpha (0.4f));
            g.strokePath (cable, juce::PathStrokeType (8.0f), juce::AffineTransform::translation (0.0f, 3.0f));
            g.setColour (juce::Colours::white.withAlpha (0.30f));
            g.strokePath (cable, juce::PathStrokeType (6.0f));
            drawGlow (g, cable, accent().withAlpha (0.8f), 1.6f);
        }
    }

private:
    Rack& rack;
};

Rack::Rack (Context context, Catalogue& list, bool cards)
    : gap (list.module == "stomp" ? 24 : 8), showCards (cards), c (context), catalogue (list), contentHolder (std::make_unique<Content> (*this)), content (*contentHolder)
{
    catalogue.onChosen = [this] (const juce::String& type) { add (type, 1000); };
    catalogue.onPlugins = [this] { c.view.showPlugins(); };
    chains.setTooltip ("Whole chains of machines: ones to start from, and your own");
    chains.onClick = [this] { showChains(); };
    addChildComponent (chains);
    around.setTooltip ("Switches every machine off, to hear what they do. Press again to bring them back");
    around.onClick = [this]
    {
        const auto* chain = c.session.getProject().findChain (c.view.selectedTrack);
        if (chain == nullptr)
            return;
        const bool back = around.getToggleState();
        c.session.edit ([&] (Project& p)
        {
            for (auto& device : *p.findChain (c.view.selectedTrack))
            {
                const auto* info = findDevice (device.type);
                if (back && silenced.erase (device.id) > 0)
                    device.bypass = false;
                else if (! back && ! device.bypass && info != nullptr && info->kind == DeviceKind::effect)
                {
                    device.bypass = true;
                    silenced.insert (device.id);
                }
            }
        });
    };
    addChildComponent (around);
    viewport.setViewedComponent (&content, false);
    viewport.setScrollBarsShown (false, true);
    viewport.setScrollBarThickness (9);
    addAndMakeVisible (viewport);
    addAndMakeVisible (picker);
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
    const auto* track = c.session.getProject().findTrack (target);
    if (const auto* info = findDevice (type); (track == nullptr || track->isGroup) && info != nullptr && info->kind != DeviceKind::effect)
        return c.session.onMessage (info->name + " plays notes, so it goes on a track. " + (track != nullptr ? "A group" : "The master") + " only takes effects.");
    int added = 0;
    c.session.edit ([&] (Project& p) { added = p.addDevice (target, type, index); });
    c.view.featured = added;
    c.view.sendChangeMessage();
    changeListenerCallback (nullptr);
    for (const auto& panel : panels)   // bring it into view
        if (panel->deviceId == added)
            viewport.setViewPosition (juce::jmax (0, panel->getRight() + gap - viewport.getWidth()), 0);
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
                next.push_back (std::make_unique<DevicePanel> (c, device, *info, showCards || (info->look == "amp" && catalogue.module == "stomp") ? DevicePanel::Size::card : DevicePanel::Size::full));
                content.addAndMakeVisible (*next.back());
                keepKeyboardFree (*next.back());
            }
        }
        panels = std::move (next);
        resized();
    }
    for (size_t i = 0; i < panels.size() && i < devices.size(); ++i)
        panels[i]->refresh (devices[i]);
    chains.setVisible (chain != nullptr);
    const auto* now = c.session.getProject().findChain (c.view.selectedTrack);
    around.setVisible (now != nullptr && ! now->empty());
    // One that was switched back on by hand is no longer ours to bring back.
    bool any = false;
    if (now != nullptr)
        for (const auto& device : *now)
        {
            if (! device.bypass)
                silenced.erase (device.id);
            any = any || silenced.contains (device.id);
        }
    around.setToggleState (any, juce::dontSendNotification);
    around.setButtonText (any ? "Bring back" : "Go around");
    if (std::exchange (shownTrack, c.view.selectedTrack) != shownTrack)
        viewport.setViewPosition (0, 0);
    repaint();
}

void Rack::showChains()
{
    const int trackId = c.view.selectedTrack;
    const auto* track = c.session.getProject().findTrack (trackId);
    const auto* chain = c.session.getProject().findChain (trackId);
    if (chain == nullptr)
        return;
    const bool effectsOnly = track == nullptr || track->isGroup;
    juce::PopupMenu menu, gone;
    const auto all = Presets::listChains();
    for (const bool builtIn : { false, true })
    {
        if (std::none_of (all.begin(), all.end(), [=] (const auto& item) { return item.builtIn == builtIn; }))
            continue;
        menu.addSectionHeader (builtIn ? "To start from" : "Yours");
        for (const auto& item : all)
        {
            if (item.builtIn != builtIn)
                continue;
            menu.addItem (item.name, ! (item.instrument && effectsOnly), false, [this, trackId, item]
            {
                auto loaded = Presets::loadChain (item.name, item.builtIn);
                if (loaded.empty())
                    return c.session.onMessage ("That chain couldn't be read.");
                c.session.edit ([&] (Project& p)
                {
                    if (auto* target = p.findChain (trackId))
                    {
                        // An instrument that's there stays, unless the chain brings its own.
                        const auto* t = p.findTrack (trackId);
                        if (t != nullptr && t->hasInstrument() && ! item.instrument)
                            std::erase_if (*target, [] (const DeviceState& d) { const auto* info = findDevice (d.type); return info != nullptr && info->kind == DeviceKind::effect; });
                        else
                            target->clear();
                        for (auto& device : loaded)
                            if ((int) target->size() < Project::kMaxDevices)
                            {
                                device.id = p.nextId++;
                                target->push_back (device);
                            }
                    }
                });
            });
            if (! builtIn)
                gone.addItem (item.name, [name = item.name] { Presets::removeChain (name); });
        }
    }
    menu.addSeparator();
    menu.addItem ("Save this chain...", ! chain->empty(), false, [this, trackId]
    {
        askForText (this, "Save this chain as", {}, "Save", [safe = SafePointer<Rack> (this), trackId] (const juce::String& name)
        {
            if (safe == nullptr)
                return;
            auto& session = safe->c.session;
            session.capturePlugins();
            if (const auto* devices = session.getProject().findChain (trackId))
            {
                const auto result = Presets::saveChain (*devices, name);
                session.onMessage (result.wasOk() ? "Saved. You'll find it under Chains on any track." : result.getErrorMessage());
            }
        });
    });
    if (gone.getNumItems() > 0)
        menu.addSubMenu ("Delete", gone);
    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (chains).withDeletionCheck (*this));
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
    g.setColour (Colours::text);
    g.fillRect (juce::jlimit (viewport.getX(), getWidth() - 3, x - 1), viewport.getY() + 2, 3, viewport.getHeight() - 4);
}

int Rack::xOfGap (int index) const
{
    if (panels.empty())
        return gap;
    return index < (int) panels.size() ? panels[(size_t) index]->getX() - gap / 2 : panels.back()->getRight() + gap / 2;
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
    auto top = area.removeFromTop (kHeading);
    chains.setBounds (top.removeFromRight (96).reduced (4, 4));
    around.setBounds (top.removeFromRight (106).reduced (4, 4));
    picker.setBounds (top.removeFromLeft (juce::jmin (260, top.getWidth())).translated (0, 0));
    viewport.setBounds (area);

    const auto layOut = [&] (int height)
    {
        int x = gap;
        for (auto& panel : panels)
        {
            const int width = panel->getPreferredWidth (height - 6);
            panel->setBounds (x, 0, width, height - 6);
            x += width + gap;
        }
        content.setSize (gap < 10 ? x : juce::jmax (x + 30, area.getWidth()), height);
        content.repaint();
        return x;
    };
    if (layOut (area.getHeight()) > area.getWidth())
        layOut (area.getHeight() - viewport.getScrollBarThickness());
}

//==============================================================================
Feature::Feature (Context context, std::function<bool (const DeviceInfo&)> which, const juce::String& text, std::vector<std::pair<juce::String, juce::String>> offers)
    : c (context), fits (std::move (which)), invitation (text)
{
    for (const auto& [type, label] : offers)
    {
        jassert (findDevice (type) != nullptr);
        auto button = std::make_unique<juce::TextButton> (label);
        button->onClick = [this, type = type]
        {
            const int target = c.view.selectedTrack;
            const auto* chain = c.session.getProject().findChain (target);
            if (chain == nullptr)
                return c.session.onMessage ("Pick a track first, then add the machine to it.");
            if ((int) chain->size() >= Project::kMaxDevices)
                return c.session.onMessage ("That's the most one track can hold: " + juce::String (Project::kMaxDevices) + " machines.");
            int added = 0;
            c.session.edit ([&] (Project& p) { added = p.addDevice (target, type); });
            c.view.featured = added;
            c.view.sendChangeMessage();
        };
        addChildComponent (*button);
        buttons.push_back (std::move (button));
    }
    keepKeyboardFree (*this);
    c.session.addChangeListener (this);
    c.view.addChangeListener (this);
    startTimerHz (30);
}

Feature::~Feature()
{
    c.view.removeChangeListener (this);
    c.session.removeChangeListener (this);
}

void Feature::changeListenerCallback (juce::ChangeBroadcaster*)
{
    if (! isVisible())
        return;
    const auto* chain = c.session.getProject().findChain (c.view.selectedTrack);
    const DeviceState* device = nullptr;
    const DeviceInfo* info = nullptr;
    if (chain != nullptr)
        for (const auto& candidate : *chain)
            if (const auto* found = findDevice (candidate.type); found != nullptr && (! fits || fits (*found)))
                if (device == nullptr || candidate.id == c.view.featured)
                {
                    device = &candidate;
                    info = found;
                }
    if (device == nullptr)
        panel.reset();
    else if (panel == nullptr || panel->deviceId != device->id || &panel->info != info)
    {
        panel = std::make_unique<DevicePanel> (c, *device, *info, DevicePanel::Size::feature);
        addAndMakeVisible (*panel);
        keepKeyboardFree (*panel);
        resized();
    }
    if (panel != nullptr)
        panel->refresh (*device);
    for (auto& button : buttons)
        button->setVisible (panel == nullptr && chain != nullptr);
    repaint();
}

void Feature::timerCallback()
{
    if (isShowing() && panel != nullptr)
        panel->tick (c.playheadSeconds() * c.session.getProject().bpm / 60.0, c.engine.isPlaying());
}

void Feature::paint (juce::Graphics& g)
{
    if (panel != nullptr)
        return;
    g.setColour (Colours::muted);
    g.setFont (font (15.0f));
    auto area = getLocalBounds().withSizeKeepingCentre (juce::jmin (getWidth() - 30, 420), 44);
    if (! buttons.empty())
        area.translate (0, -28);
    juce::AttributedString text;
    text.setJustification (juce::Justification::centred);
    text.setWordWrap (juce::AttributedString::byWord);
    text.setLineSpacing (4.0f);
    text.append (c.session.getProject().findChain (c.view.selectedTrack) == nullptr ? juce::String ("Pick a track first.") : invitation, font (16.0f), Colours::text.withAlpha (0.8f));
    text.draw (g, area.toFloat());
}

void Feature::resized()
{
    if (panel != nullptr)
        panel->setBounds (getLocalBounds());
    if (buttons.empty())
        return;
    const int width = juce::jmin (150, (getWidth() - 20) / (int) buttons.size());
    auto row = getLocalBounds().withSizeKeepingCentre (width * (int) buttons.size(), 32).translated (0, 24);
    for (auto& button : buttons)
        button->setBounds (row.removeFromLeft (width).reduced (4, 0));
}

} // namespace root
