#include "Sidebar.h"
#include "Rack.h"
#include "engine/Presets.h"

namespace root
{

/** A line in the side bar. The open program sits on a piece of glass. */
class Sidebar::Item : public juce::Button
{
public:
    Item (const juce::String& name, const juce::String& tooltip, std::optional<App> program = {}) : Button (name), app (program)
    {
        setTooltip (tooltip);
        setMouseClickGrabsKeyboardFocus (false);
        setWantsKeyboardFocus (false);
    }
    void paintButton (juce::Graphics& g, bool over, bool down) override
    {
        const auto area = getLocalBounds().toFloat().reduced (1.0f, 2.0f);
        const bool on = getToggleState();
        if (on)
        {
            g.setGradientFill (juce::ColourGradient ((app ? lookOf (*app).tile : accent()).withAlpha (0.35f), 0.0f, area.getY(), (app ? lookOf (*app).accent : accent()).withAlpha (0.42f), 0.0f, area.getBottom(), false));
            g.fillRoundedRectangle (area, 13.0f);
        }
        if (on || over)
            glass::draw (g, area, 13.0f, on ? glass::Piece::button : glass::Piece::card, juce::Colours::white, down ? 0.03f : on ? 0.08f : 0.07f);
        auto words = getLocalBounds().withTrimmedLeft (app || asks ? 44 : 14);
        if (canPop() || spreads)
            drawPop (g, over);
        if (app)
            drawLogoTile (g, *app, { 9.0f, ((float) getHeight() - 26.0f) * 0.5f, 26.0f, 26.0f });
        if (asks)
        {
            const auto ring = juce::Rectangle<float> (10.0f, ((float) getHeight() - 24.0f) * 0.5f, 24.0f, 24.0f);
            g.setColour (Colours::text.withAlpha (on || over ? 0.95f : 0.7f));
            g.drawEllipse (ring.reduced (1.0f), 1.6f);
            g.setFont (font (15.0f, Weight::semibold));
            g.drawText ("?", ring, juce::Justification::centred, false);
        }
        g.setFont (font (app || asks ? 15.5f : 14.0f, on || app || asks ? Weight::medium : Weight::regular));
        g.setColour (on || over ? Colours::text : Colours::text.withAlpha (0.78f));
        g.drawText (getName(), words, juce::Justification::centredLeft, true);
        if (! app && ! spreads && ! asks)
        {
            juce::Path arrow;
            const float x = (float) getWidth() - 14.0f, y = (float) getHeight() * 0.5f;
            arrow.startNewSubPath (x - 2.0f, y - 3.5f);
            arrow.lineTo (x + 1.5f, y);
            arrow.lineTo (x - 2.0f, y + 3.5f);
            g.setColour (Colours::faint);
            g.strokePath (arrow, juce::PathStrokeType (1.4f));
        }
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        popping = canPop() && popArea().contains (e.position);
        pulling = false;
        if (! popping)
            Button::mouseDown (e);
    }
    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (! popping)
            Button::mouseDrag (e);
        if (! canPop() || (apart && ! pulling))
            return;
        // Out of the side bar, or a good way off: it has come loose.
        const auto at = e.getEventRelativeTo (getParentComponent()).getPosition();
        pulling = pulling || at.x > getParentWidth() + 16 || at.x < -40 || std::abs (e.getDistanceFromDragStartY()) > 200;
        if (pulling && onPull)
            onPull (e.getScreenPosition());
    }
    void mouseUp (const juce::MouseEvent& e) override
    {
        if (std::exchange (pulling, false))
        {
            onPullEnd();
            setState (buttonNormal);
        }
        else if (popping)
        {
            if (popArea().contains (e.position))
                onPop();
        }
        else
            Button::mouseUp (e);
        popping = false;
    }
    void mouseMove (const juce::MouseEvent& e) override
    {
        Button::mouseMove (e);
        if (std::exchange (overPop, canPop() && popArea().contains (e.position)) != overPop)
            repaint();
    }
    juce::String getTooltip() override
    {
        if (canPop() && popArea().contains (getMouseXYRelative().toFloat()))
            return apart ? "Put it back into Root's window" : "Give it a window of its own. You can also drag it out";
        return Button::getTooltip();
    }

    std::function<void()> onPop, onPullEnd;
    std::function<void (juce::Point<int>)> onPull;
    bool apart = false, spreads = false, asks = false;    // spreads: the line that takes all of them apart. asks: help

private:
    bool canPop() const                        { return app && *app != App::root; }
    juce::Rectangle<float> popArea() const     { return getLocalBounds().toFloat().removeFromRight (36.0f); }
    /** A small window with an arrow out of it, or into it. */
    void drawPop (juce::Graphics& g, bool over) const
    {
        const auto box = popArea().withSizeKeepingCentre (13.0f, 11.0f);
        g.setColour (apart ? (app ? lookOf (*app).accent : accent()).withAlpha (overPop || ! app ? 1.0f : 0.85f) : Colours::text.withAlpha (overPop ? 1.0f : over ? 0.75f : 0.4f));
        juce::Path line;
        line.startNewSubPath (box.getX() + 5.0f, box.getY());
        line.lineTo (box.getTopLeft());
        line.lineTo (box.getBottomLeft());
        line.lineTo (box.getBottomRight());
        line.lineTo (box.getRight(), box.getY() + 6.0f);
        const auto inner = box.getCentre().translated (-1.0f, 1.0f), outer = box.getTopRight().translated (1.0f, -1.5f);
        line.startNewSubPath (inner);
        line.lineTo (outer);
        const auto tip = apart ? inner : outer;
        const float way = apart ? 1.0f : -1.0f;
        line.startNewSubPath (tip.translated (way * 4.0f, 0.0f));
        line.lineTo (tip);
        line.lineTo (tip.translated (0.0f, -way * 4.0f));
        g.strokePath (line, juce::PathStrokeType (1.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    const std::optional<App> app;
    bool popping = false, pulling = false, overPop = false;
};

static constexpr const char* kGroups[] = { "Drums", "Bass", "Keys and synths", "Vocals", "Guitars", "My sounds" };

Sidebar::Sidebar (Context context) : c (context), browser (context)
{
    static constexpr std::array<const char*, 4> kHints { "The song: record, arrange and mix", "Instruments, effects and plugins (3)", "Tuning, takes and vocal sound (4)", "Pedals, amps and instruments to play (5)" };
    static constexpr std::array<const char*, 4> kNames { "Root", "Kiln", "Echo", "Stomp" };
    for (int i = 0; i < 4; ++i)
    {
        auto item = std::make_unique<Item> (kNames[(size_t) i], kHints[(size_t) i], (App) i);
        item->onClick = [this, i] { onApp ((App) i); };
        item->onPop = [this, i] { onPop ((App) i); };
        item->onPull = [this, i] (juce::Point<int> mouse) { onPull ((App) i, mouse); };
        item->onPullEnd = [this] { onPullEnd(); };
        addAndMakeVisible (*item);
        apps.push_back (std::move (item));
    }
    help = std::make_unique<Item> ("Help", "The books of all four programs, with a search (Shift+F1)");
    help->asks = true;
    help->onClick = [this] { onHelp(); };
    addAndMakeVisible (*help);
    popAll = std::make_unique<Item> ("All side by side", "Every program in a window of its own, to see all of them at once");
    popAll->spreads = true;
    popAll->onClick = [this] { onPopAll(); };
    addAndMakeVisible (*popAll);
    for (int i = 0; i < (int) std::size (kGroups); ++i)
    {
        auto item = std::make_unique<Item> (kGroups[i], "Pick a sound for the chosen track");
        item->onClick = [this, i, button = item.get()] { showSounds (i, *button); };
        addAndMakeVisible (*item);
        sounds.push_back (std::move (item));
    }
    addAndMakeVisible (browser);
    startTimerHz (30);
}

Sidebar::~Sidebar() = default;

void Sidebar::show (App app)
{
    for (size_t i = 0; i < apps.size(); ++i)
        apps[i]->setToggleState (i == (size_t) app, juce::dontSendNotification);
    help->setToggleState (false, juce::dontSendNotification);
    repaint();
}

void Sidebar::showHelp()
{
    for (auto& item : apps)
        item->setToggleState (false, juce::dontSendNotification);
    help->setToggleState (true, juce::dontSendNotification);
    repaint();
}

void Sidebar::setApart (App app, bool apart)
{
    apps[(size_t) app]->apart = apart;
    popAll->apart = std::all_of (apps.begin() + 1, apps.end(), [] (const auto& item) { return item->apart; });
    popAll->setName (popAll->apart ? "All in one window" : "All side by side");
    popAll->setTooltip (popAll->apart ? "Put every program back into Root's window" : "Every program in a window of its own, to see all of them at once");
    repaint();
}

void Sidebar::showSounds (int group, juce::Component& near)
{
    const auto belongs = [group] (const DeviceInfo& info)
    {
        const auto text = (info.category + " " + info.name).toLowerCase();
        const auto any = [&] (std::initializer_list<const char*> words) { return std::any_of (words.begin(), words.end(), [&] (const char* word) { return text.contains (word); }); };
        const bool plays = info.kind == DeviceKind::instrument, drums = any ({ "drum", "kick", "808", "hat ", "clap", "perc", "snap" }), bass = any ({ "bass", "808" });
        switch (group)
        {
            case 0:   return plays && drums;
            case 1:   return plays && bass;
            case 2:   return plays && ! drums && ! bass && ! any ({ "guitar" });
            case 3:   return info.module == "echo";
            case 4:   return info.module == "stomp" && (info.look == "amp" || any ({ "guitar" }));
            default:  return false;
        }
    };
    juce::PopupMenu menu;
    const bool canEdit = ! c.session.isRecording();
    std::vector<const DeviceInfo*> those;
    for (const auto& info : deviceCatalogue())
        if (belongs (info))
            those.push_back (&info);
    addMachinesTo (menu, those, [this] (const DeviceInfo& info) { addSound (info); }, canEdit);

    const auto chains = Presets::listChains();
    bool titled = false;
    for (const auto& chain : chains)
    {
        const auto name = chain.name.toLowerCase();
        const auto any = [&] (std::initializer_list<const char*> words) { return std::any_of (words.begin(), words.end(), [&] (const char* word) { return name.contains (word); }); };
        const bool wanted = group == 5 ? ! chain.builtIn : chain.builtIn && (group == 0 ? any ({ "drum" }) : group == 1 ? any ({ "bass" }) : group == 2 ? any ({ "key", "synth", "piano" }) : group == 3 ? any ({ "voc", "voice", "lead", "sing", "rap" }) && ! any ({ "guitar" }) : any ({ "guitar" }));
        if (! wanted)
            continue;
        if (! std::exchange (titled, true) && group != 5)
            menu.addSectionHeader ("Whole chains");
        menu.addItem (chain.name, canEdit, false, [this, chain] { useChain (chain.name, chain.builtIn, chain.instrument); });
    }
    if (menu.getNumItems() == 0)
        menu.addItem ("Nothing saved yet. Save a chain under Chains, on any track", false, false, [] {});
    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (near).withPreferredPopupDirection (juce::PopupMenu::Options::PopupDirection::downwards).withMaximumNumColumns (2).withDeletionCheck (*this));
}

void Sidebar::addSound (const DeviceInfo& info)
{
    const auto* track = c.session.getProject().findTrack (c.view.selectedTrack);
    const bool plays = info.kind != DeviceKind::effect;
    const bool fresh = track == nullptr || (plays && (track->isGroup || track->hasInstrument() || std::any_of (track->clips.begin(), track->clips.end(), [] (const Clip& clip) { return ! clip.isNotes; })));
    if (! fresh && (int) track->devices.size() >= Project::kMaxDevices)
        return c.session.onMessage ("That's the most one track can hold: " + juce::String (Project::kMaxDevices) + " machines.");
    int trackId = fresh ? 0 : track->id, added = 0;
    c.session.edit ([&] (Project& p)
    {
        if (fresh)
            trackId = p.addTrack (info.name).id;
        added = p.addDevice (trackId, info.id);
    });
    c.view.featured = added;
    c.view.select (trackId, 0);
    c.view.sendChangeMessage();
    c.session.onMessage (info.name + (fresh ? " is on a track of its own." : " is on " + c.session.getProject().findTrack (trackId)->name + "."));
}

void Sidebar::useChain (const juce::String& name, bool builtIn, bool instrument)
{
    auto loaded = Presets::loadChain (name, builtIn);
    if (loaded.empty())
        return c.session.onMessage ("That chain couldn't be read.");
    const auto* track = c.session.getProject().findTrack (c.view.selectedTrack);
    const bool fresh = track == nullptr || (instrument && (track->isGroup || ! track->clips.empty() || track->hasInstrument())) || (int) (track->devices.size() + loaded.size()) > Project::kMaxDevices;
    int trackId = fresh ? 0 : track->id;
    c.session.edit ([&] (Project& p)
    {
        if (fresh)
            trackId = p.addTrack (name).id;
        if (auto* chain = p.findChain (trackId))
            for (auto& device : loaded)
            {
                device.id = p.nextId++;
                chain->push_back (device);
            }
    });
    c.view.select (trackId, 0);
    c.session.onMessage (name + (fresh ? " is on a track of its own." : " is on " + c.session.getProject().findTrack (trackId)->name + ", after what was there."));
}

void Sidebar::timerCallback()
{
    if (! isShowing())
        return;
    const auto levels = c.session.getMasterLevels();
    bool moved = false;
    for (size_t i = 0; i < 2; ++i)
    {
        const float now = juce::Decibels::gainToDecibels (i == 0 ? levels.left : levels.right, -60.0f), next = juce::jmax (now, level[i] - 1.4f, -60.0f);
        moved = moved || std::abs (next - level[i]) > 0.05f || held[i] > -59.9f;
        level[i] = next;
        held[i] = juce::jmax (next, held[i] - 0.25f, -60.0f);
    }
    if (moved)
        repaint (outputArea);
}

void Sidebar::paint (juce::Graphics& g)
{
    g.setColour (Colours::text);
    g.setFont (font (15.0f, Weight::semibold));
    if (! sounds.empty())
        g.drawText ("Sounds", 6, sounds.front()->getY() - 24, 100, 22, juce::Justification::centredLeft, false);

    auto area = outputArea;
    g.setColour (Colours::line);
    g.fillRect (area.removeFromTop (1));
    area.removeFromTop (8);
    auto heading = area.removeFromTop (18);
    g.setColour (Colours::text);
    g.setFont (font (14.0f, Weight::semibold));
    g.drawText ("Output", heading, juce::Justification::centredLeft, false);
    area.removeFromTop (8);
    auto tubes = area.removeFromLeft (44).withTrimmedLeft (4);
    for (size_t i = 0; i < 2; ++i)
    {
        const auto tube = tubes.removeFromLeft (14).toFloat();
        tubes.removeFromLeft (6);
        const auto place = [] (float db) { return juce::jlimit (0.0f, 1.0f, (db + 60.0f) / 60.0f); };
        glass::drawTube (g, tube, place (level[i]), place (held[i]), level[i] > -1.0f ? Colours::record : accent());
    }
    area.removeFromLeft (12);
    const auto& loudness = c.session.getLoudness();
    const auto show = [&] (float value, const char* unit, bool tooMuch)
    {
        auto cell = area.removeFromTop (area.getHeight() > 60 ? 44 : 36);
        g.setColour (tooMuch ? Colours::mute : Colours::text);
        g.setFont (font (23.0f, Weight::medium));
        g.drawText (value <= -69.9f ? juce::String ("-") : juce::String (value, 1), cell.removeFromTop (24), juce::Justification::centredLeft, false);
        g.setColour (Colours::muted);
        g.setFont (font (12.5f));
        g.drawText (unit, cell.removeFromTop (15), juce::Justification::centredLeft, false);
    };
    show (loudness.getShortTerm(), "LUFS", false);
    show (loudness.getTruePeak(), "dB true peak", loudness.getTruePeak() > -1.0f);
}

void Sidebar::resized()
{
    auto area = getLocalBounds();
    const int tall = getHeight() > 600 ? 40 : 34;
    for (auto& item : apps)
        item->setBounds (area.removeFromTop (tall));
    help->setBounds (area.removeFromTop (tall));
    popAll->setBounds (area.removeFromTop (30));
    outputArea = area.removeFromBottom (124);
    area.removeFromTop (8);
    const bool roomy = area.getHeight() > 420;
    area.removeFromTop (24);
    for (auto& item : sounds)
        item->setBounds (area.removeFromTop (roomy ? 28 : 25));
    area.removeFromTop (8);
    area.removeFromBottom (6);
    browser.setBounds (area);
    browser.setVisible (area.getHeight() > 110);
}

} // namespace root
