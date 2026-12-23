#include "Sidebar.h"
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
            g.setGradientFill (juce::ColourGradient (lookOf (*app).tile.withAlpha (0.35f), 0.0f, area.getY(), lookOf (*app).accent.withAlpha (0.42f), 0.0f, area.getBottom(), false));
            g.fillRoundedRectangle (area, 13.0f);
        }
        if (on || over)
            glass::draw (g, area, 13.0f, on ? glass::Piece::button : glass::Piece::card, juce::Colours::white, down ? 0.03f : on ? 0.08f : 0.07f);
        auto text = getLocalBounds().withTrimmedLeft (app ? 44 : 14);
        if (app)
            drawLogoTile (g, *app, { 9.0f, ((float) getHeight() - 26.0f) * 0.5f, 26.0f, 26.0f });
        g.setFont (font (app ? 15.5f : 14.0f, on || app ? Weight::medium : Weight::regular));
        g.setColour (on || over ? Colours::text : Colours::text.withAlpha (0.78f));
        g.drawText (getName(), text, juce::Justification::centredLeft, true);
        if (! app)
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

private:
    const std::optional<App> app;
};

static constexpr const char* kGroups[] = { "Drums", "Bass", "Keys and synths", "Vocals", "Guitars", "My sounds" };

Sidebar::Sidebar (Context context) : c (context), browser (context)
{
    static constexpr std::array<const char*, 4> kHints { "Record, arrange and mix", "Instruments, effects and plugins (3)", "Tuning, takes and vocal sound (4)", "Pedals, amps and instruments to play (5)" };
    static constexpr std::array<const char*, 4> kNames { "Song", "Kiln", "Echo", "Stomp" };
    for (int i = 0; i < 4; ++i)
    {
        auto item = std::make_unique<Item> (kNames[(size_t) i], kHints[(size_t) i], (App) i);
        item->onClick = [this, i] { onApp ((App) i); };
        addAndMakeVisible (*item);
        apps.push_back (std::move (item));
    }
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
    for (const auto& info : deviceCatalogue())
        if (belongs (info))
            menu.addItem (info.name + "    " + info.category, canEdit, false, [this, &info] { addSound (info); });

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
    const auto& loudness = c.session.getLoudness();
    const auto text = [] (float value, const char* unit) { return value <= -69.9f ? juce::String ("-") : juce::String (value, 1) + unit; };
    g.setFont (font (13.0f));
    g.setColour (Colours::muted);
    g.drawText (text (loudness.getShortTerm(), " LUFS"), heading, juce::Justification::centredRight, false);
    area.removeFromTop (5);
    for (size_t i = 0; i < 2; ++i)
    {
        const auto tube = area.removeFromTop (9).toFloat();
        area.removeFromTop (4);
        glass::draw (g, tube, 4.5f, glass::Piece::tube);
        const auto inside = tube.reduced (1.5f);
        const auto place = [&] (float db) { return inside.getWidth() * juce::jlimit (0.0f, 1.0f, (db + 60.0f) / 60.0f); };
        if (const float width = place (level[i]); width > 2.0f)
        {
            const auto colour = level[i] > -1.0f ? Colours::record : accent();
            g.setGradientFill (juce::ColourGradient (colour.withMultipliedBrightness (0.45f), inside.getX(), 0.0f, colour.brighter (0.5f), inside.getRight(), 0.0f, false));
            g.fillRoundedRectangle (inside.withWidth (width), 3.0f);
        }
        if (held[i] > -59.5f)
        {
            g.setColour (Colours::text);
            g.fillRect (inside.getX() + place (held[i]) - 1.0f, inside.getY(), 1.5f, inside.getHeight());
        }
    }
    g.setFont (font (12.5f));
    g.setColour (loudness.getTruePeak() > -1.0f ? Colours::mute : Colours::faint);
    g.drawText ("Peak " + text (loudness.getTruePeak(), " dB"), area.removeFromTop (17), juce::Justification::centredLeft, false);
}

void Sidebar::resized()
{
    auto area = getLocalBounds();
    for (auto& item : apps)
        item->setBounds (area.removeFromTop (40));
    outputArea = area.removeFromBottom (80);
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
