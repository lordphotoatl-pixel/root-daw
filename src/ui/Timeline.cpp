#include "Timeline.h"
#include "Routing.h"
#include "engine/Outside.h"
#include <cmath>

namespace root
{

//==============================================================================
/** Name, switches and input of one track. */
class TrackHeader : public juce::Component
{
public:
    TrackHeader (Context context, int track) : trackId (track), c (context), meter (true)
    {
        setTitle ("A track");
        setHelpText ("Click it to choose the track, and drag it up or down to move it. Right-click for more: copy it, colour it, delete it");
        name.setEditable (false, true, false);
        name.setFont (font (16.0f, Weight::medium));
        name.setTooltip ("Double-click to rename");
        name.setMinimumHorizontalScale (0.85f);
        name.onTextChange = [this]
        {
            const auto text = name.getText().trim();
            if (text.isNotEmpty())
                c.session.edit ([&] (Project& p) { if (auto* t = p.findTrack (trackId)) t->name = text; });
            else
                refresh ({});
        };
        name.addMouseListener (this, false);
        lines.setClickingTogglesState (false);
        addAndMakeVisible (name);

        const auto hook = [this] (juce::Button& button, bool Track::* field)
        {
            addAndMakeVisible (button);
            button.onClick = [this, &button, field]
            {
                const bool on = button.getToggleState();
                c.session.setSwitch (trackId, [=] (Track& t) { t.*field = on; });
            };
        };
        hook (arm, &Track::armed);
        hook (mute, &Track::mute);
        hook (solo, &Track::solo);
        hook (listen, &Track::monitor);
        lines.onClick = [this] { toggleAutomation (c, trackId); };
        addAndMakeVisible (lines);

        input.setTooltip ("What this track records from");
        input.setTextWhenNothingSelected ("No input");
        input.onChange = [this]
        {
            const int id = input.getSelectedId();
            if (id > 0)
                c.session.setSwitch (trackId, [id] (Track& t) { t.stereoInput = (id - 1) % 2 == 1; t.input = (id - 1) / 2; });
        };
        addAndMakeVisible (input);
        addAndMakeVisible (meter);
        keepKeyboardFree (*this);
    }

    void refresh (const juce::StringArray& inputs)
    {
        const auto* track = c.session.getProject().findTrack (trackId);
        if (track == nullptr)
            return;
        if (! name.isBeingEdited())
            name.setText (track->name, juce::dontSendNotification);
        meter.setColour (juce::Colour (track->colour));
        arm.setToggleState (track->armed, juce::dontSendNotification);
        mute.setToggleState (track->mute, juce::dontSendNotification);
        solo.setToggleState (track->solo, juce::dontSendNotification);
        listen.setToggleState (track->monitor, juce::dontSendNotification);
        arm.setEnabled (! c.session.isRecording());
        input.setEnabled (! c.session.isRecording());

        if (inputs != shownInputs)
        {
            shownInputs = inputs;
            input.clear (juce::dontSendNotification);
            for (int i = 0; i < inputs.size(); ++i)
                input.addItem (inputs[i], idOf (i, false));
            for (int i = 0; i + 1 < inputs.size(); i += 2)
                input.addItem (juce::String (i + 1) + " + " + juce::String (i + 2) + " (stereo)", idOf (i, true));
            input.addSeparator();
            input.addItem ("The finished mix", idOf (Track::kMixInput, true));
            juce::PopupMenu bridge;
            for (int lane = 0; lane < Outside::kBridgeChannels / 2; ++lane)
                bridge.addItem (idOf (Outside::kBridge + lane * 2, true), "Bridge " + juce::String (lane + 1));
            input.getRootMenu()->addSubMenu ("Another program (Root Bridge)", bridge);
        }
        const bool records = ! track->hasInstrument() && ! track->isGroup;
        input.setVisible (records);
        listen.setVisible (records);
        arm.setVisible (! track->isGroup);
        lines.setToggleState (! track->automation.empty() && c.view.isShowingAutomation (trackId), juce::dontSendNotification);
        lines.setHint (! track->automation.empty());
        solo.setHint (track->soloSafe);
        input.setSelectedId (idOf (track->input, track->stereoInput), juce::dontSendNotification);
        repaint();
    }

    void updateMeter()
    {
        const auto levels = c.session.getLevels (trackId);
        const auto* track = c.session.getProject().findTrack (trackId);
        // An armed track shows what is coming in, so you can set the level before you record.
        if (track != nullptr && track->armed)
            meter.update (juce::jmax (levels.input, levels.left), juce::jmax (levels.input, levels.right));
        else
            meter.update (levels.left, levels.right);
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        c.view.select (trackId, 0);
        if (! e.mods.isPopupMenu())
            return;

        const auto* track = c.session.getProject().findTrack (trackId);
        if (track == nullptr)
            return;
        const bool canEdit = ! c.session.isRecording();
        juce::PopupMenu menu, colours;
        menu.addItem ("Rename", [this] { name.showEditor(); });
        menu.addItem ("Duplicate", canEdit, false, [&context = c, id = trackId]
        {
            int copy = 0;
            context.session.edit ([&] (Project& p) { copy = p.duplicateTrack (id); });
            context.view.select (copy, 0);
        });
        static const std::pair<const char*, juce::uint32> kColours[] = { { "Red", 0xffe5534b }, { "Orange", 0xffee8a35 }, { "Yellow", 0xffe2b93b }, { "Green", 0xff57b560 }, { "Teal", 0xff3fa7a3 },
                                                                         { "Blue", 0xff4a8fe0 }, { "Purple", 0xff9367d6 }, { "Pink", 0xffdc6aa0 }, { "Grey", 0xff8a94a0 } };
        for (const auto& [colourName, value] : kColours)
        {
            juce::PopupMenu::Item item (colourName);
            item.colour = juce::Colour (value);
            item.isTicked = track->colour == value;
            item.action = [&session = c.session, id = trackId, value = value] { session.edit ([=] (Project& p) { if (auto* t = p.findTrack (id)) t->colour = value; }); };
            colours.addItem (std::move (item));
        }
        menu.addSubMenu ("Colour", colours);
        menu.addSubMenu ("Plays into", makeOutputMenu (c, trackId));
        menu.addSubMenu ("Automate", makeAutomationMenu (c, trackId));
        addMixItems (c, menu, trackId);
        menu.addSeparator();
        menu.addItem (track->isGroup ? "Delete group" : "Delete track", canEdit, false, [id = trackId, &session = c.session]
        {
            session.edit ([id] (Project& p) { std::erase_if (p.tracks, [id] (const Track& t) { return t.id == id; }); });
        });
        menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (nullptr).withMousePosition()
                                .withDeletionCheck (*this));
    }

    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (e.mods.isPopupMenu() || std::abs (e.getDistanceFromDragStartY()) < 6 || c.session.isRecording() || name.isBeingEdited())
            return;
        if (auto* container = juce::DragAndDropContainer::findParentDragContainerFor (this); container != nullptr && ! container->isDragAndDropActive())
            container->startDragging (Timeline::kTrackDragId + juce::String (trackId), this);
    }

    void paint (juce::Graphics& g) override
    {
        const auto& p = c.session.getProject();
        const auto* track = p.findTrack (trackId);
        if (track == nullptr)
            return;
        if (c.view.selectedTrack == trackId)
            glass::draw (g, getLocalBounds().toFloat().reduced (3.0f, 3.0f), 14.0f, glass::Piece::card, juce::Colours::white, 0.10f);
        const juce::Colour colour (track->colour);
        glass::drawLight (g, { 16.0f, 20.0f }, 10.0f, colour, track->mute ? 0.15f : 1.0f);
        g.setColour (Colours::faint);

        int number = 1;
        for (const auto& t : p.tracks)
        {
            if (t.id == trackId)
                break;
            ++number;
        }
        g.setFont (font (12.5f, Weight::medium));
        g.drawText (juce::String (number), 5, 36, 22, 18, juce::Justification::centred, false);
        if (track->hasInstrument() || track->isGroup)
        {
            g.setColour (Colours::muted);
            g.setFont (font (14.0f));
            const auto feeding = std::count_if (p.tracks.begin(), p.tracks.end(), [this] (const Track& t) { return t.output == trackId || t.findSend (trackId) != nullptr; });
            g.drawText (! track->isGroup ? juce::String ("Your keyboard")
                          : feeding == 0 ? juce::String ("Empty group")
                                         : "Group of " + juce::String ((int) feeding) + (feeding == 1 ? " track" : " tracks"), input.getBounds().withRight (track->isGroup || ! listen.isVisible() ? lines.getX() - 4 : input.getRight()).withTrimmedLeft (6), juce::Justification::centredLeft, true);
        }
        g.setColour (Colours::line);
        g.fillRect (0, getHeight() - 1, getWidth(), 1);
    }

    void resized() override
    {
        auto area = getLocalBounds().withTrimmedBottom (1).withTrimmedLeft (10).withTrimmedRight (6);
        meter.setBounds (area.removeFromRight (20).reduced (3, 8));
        area.removeFromRight (4);
        area.removeFromTop (8);
        auto top = area.removeFromTop (24);
        for (auto* button : { &solo, &mute, &arm })
        {
            button->setBounds (top.removeFromRight (26).reduced (0, 1));
            top.removeFromRight (3);
        }
        name.setBounds (top.withTrimmedLeft (14));
        area.removeFromTop (4);
        auto bottom = area.removeFromTop (22).withTrimmedLeft (18);
        lines.setBounds (bottom.removeFromRight (26));
        bottom.removeFromRight (3);
        listen.setBounds (bottom.removeFromRight (55));
        bottom.removeFromRight (4);
        input.setBounds (bottom);
    }

    const int trackId;

private:
    static int idOf (int channel, bool stereo)    { return channel * 2 + (stereo ? 2 : 1); }
    Context c;
    juce::Label name;
    LetterButton arm { "R", "Arm for recording", Colours::record }, mute { "M", "Mute", Colours::mute }, solo { "S", "Solo", Colours::solo };
    LetterButton lines { "A", "Automation: show or hide how this track moves along the song", Colours::listen };
    LetterButton listen { "Listen", "Hear the input live. Use headphones, or a microphone will feed back", Colours::listen };
    juce::ComboBox input;
    juce::StringArray shownInputs { "?" };
    Meter meter;
};

//==============================================================================
/** Name and switch of one line of automation. */
class LaneHeader : public juce::Component
{
public:
    LaneHeader (Context context, int track, const Control& laneControl) : trackId (track), control (laneControl), c (context)
    {
        on.setClickingTogglesState (false);
        on.onClick = [this] { c.session.edit ([this] (Project& p) { if (auto* lane = p.findLane (trackId, control)) lane->on = ! lane->on; }); };
        addAndMakeVisible (on);
        more.onClick = [this] { showMenu(); };
        addAndMakeVisible (more);
        keepKeyboardFree (*this);
    }

    void refresh()
    {
        if (const auto* lane = c.session.getProject().findLane (trackId, control))
            on.setToggleState (lane->on, juce::dontSendNotification);
        repaint();
    }

    void tick()
    {
        const float now = c.session.getControlNow (trackId, control);
        if (std::abs (std::exchange (value, now) - now) > 1.0e-6f)
            repaint();
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        c.view.select (trackId, 0);
        if (e.mods.isPopupMenu())
            showMenu();
    }

    void paint (juce::Graphics& g) override
    {
        const auto& p = c.session.getProject();
        const auto* track = p.findTrack (trackId);
        glass::drawLight (g, { 14.0f, 18.0f }, 6.0f, juce::Colour (track != nullptr ? track->colour : 0xff8a94a0), 0.5f);
        auto area = getLocalBounds().withTrimmedLeft (30).withTrimmedRight (66).withTrimmedTop (8);
        g.setFont (font (14.0f, Weight::medium));
        g.setColour (Colours::text);
        g.drawText (p.getControlName (trackId, control), area.removeFromTop (18), juce::Justification::centredLeft, true);
        g.setFont (font (13.5f));
        g.setColour (Colours::muted);
        g.drawText (p.getControlText (control, value), area.removeFromTop (18), juce::Justification::centredLeft, true);
        g.setColour (Colours::line);
        g.fillRect (0, getHeight() - 1, getWidth(), 1);
    }

    void resized() override
    {
        on.setBounds (getWidth() - 62, 10, 28, 20);
        more.setBounds (getWidth() - 30, 9, 22, 22);
    }

    const int trackId;
    const Control control;

private:
    void showMenu()
    {
        juce::PopupMenu menu;
        const auto change = [&session = c.session, id = trackId, control_ = control] (auto action)
        {
            return [&session, id, control_, action] { session.edit ([&] (Project& p) { if (auto* lanes = p.findAutomation (id)) action (p, *lanes, control_); }); };
        };
        menu.addSubMenu ("Automate something else", makeAutomationMenu (c, trackId));
        menu.addItem ("Flatten to where it is now", change ([value_ = value] (Project&, std::vector<AutoLane>& lanes, const Control& which)
        {
            for (auto& lane : lanes)
                if (lane.control == which)
                    lane.points = { { 0.0, value_ } };
        }));
        menu.addItem ("Remove this automation", change ([] (Project&, std::vector<AutoLane>& lanes, const Control& which)
        {
            std::erase_if (lanes, [&] (const AutoLane& lane) { return lane.control == which; });
        }));
        menu.addItem ("Hide", [&view = c.view, id = trackId] { view.showAutomation (id, false); });
        menu.showMenuAsync (juce::PopupMenu::Options().withMousePosition().withDeletionCheck (*this));
    }

    Context c;
    LetterButton on { "On", "Follow this line. Off, it stays where it's put by hand", Colours::listen };
    IconButton more { Icon::menu, "More about this automation" };
    float value = 0.0f;
};

/** Stands above the master's automation. */
class MasterHeader : public juce::Component
{
public:
    explicit MasterHeader (Context context) : c (context)
    {
        hide.onClick = [this] { c.view.showAutomation (Project::kMaster, false); };
        addAndMakeVisible (hide);
        keepKeyboardFree (*this);
    }
    void mouseDown (const juce::MouseEvent&) override    { c.view.select (Project::kMaster, 0); }
    void resized() override                              { hide.setBounds (getWidth() - 30, 2, 22, 22); }
    void paint (juce::Graphics& g) override
    {
        if (c.view.selectedTrack == Project::kMaster)
            glass::draw (g, getLocalBounds().toFloat().reduced (3.0f, 1.0f), 11.0f, glass::Piece::card, juce::Colours::white, 0.10f);
        g.setColour (Colours::text);
        g.setFont (font (15.0f, Weight::medium));
        g.drawText ("Mix Bus", 30, 0, 150, getHeight(), juce::Justification::centredLeft, false);
        g.setColour (Colours::line);
        g.fillRect (0, getHeight() - 1, getWidth(), 1);
    }

private:
    Context c;
    IconButton hide { Icon::menu, "Hide the Mix Bus's automation" };
};

//==============================================================================
/** Bars and beats. Top strip: drag to set the loop. Middle: markers. Bottom: click to move the playhead. */
class Timeline::Ruler : public juce::Component, public juce::SettableTooltipClient
{
public:
    explicit Ruler (Timeline& t) : owner (t)
    {
        setTooltip ("Drag along the top to set the loop, along the bottom to move the playhead. Double-click the middle to add a marker");
    }
    ~Ruler() override { owner.c.engine.holdPlayhead (false); }

    void paint (juce::Graphics& g) override
    {
        const auto& p = owner.c.session.getProject();
        const auto& view = owner.c.view;
        const auto loop = juce::Rectangle<float>::leftTopRightBottom (owner.xFor (p.loopStart), 3.0f, owner.xFor (p.loopEnd), 13.0f);
        g.setColour (p.loopOn ? accent().withAlpha (0.55f) : Colours::line);
        g.fillRoundedRectangle (loop, 5.0f);
        if (p.loopOn && loop.getWidth() > 8.0f)
            glass::draw (g, loop, 5.0f, glass::Piece::button, juce::Colours::white, 0.05f);

        const double bar = p.secondsPerBar(), beat = p.secondsPerBeat();
        int barStep = 1;
        while (barStep * bar * view.pixelsPerSecond < 44.0)
            barStep *= 2;
        const bool showBeats = beat * view.pixelsPerSecond > 14.0;

        g.setFont (font (14.0f, Weight::medium));
        const auto end = owner.timeAt (getWidth());
        for (auto number = (juce::int64) (view.scrollSeconds / bar) / barStep * barStep; (double) number * bar <= end; number += barStep)
        {
            const float x = owner.xFor ((double) number * bar);
            g.setColour (Colours::muted);
            g.fillRect (x, (float) kBars + 2.0f, 1.0f, (float) (getHeight() - kBars) - 2.0f);
            g.drawText (juce::String (number + 1), juce::Rectangle<float> (x + 5.0f, (float) kBars + 1.0f, 60.0f, 18.0f), juce::Justification::centredLeft, false);
            if (showBeats)
            {
                g.setColour (Colours::faint);
                for (int i = 1; i < p.beatsPerBar * barStep; ++i)
                    g.fillRect (owner.xFor ((double) number * bar + i * beat), (float) getHeight() - 6.0f, 1.0f, 6.0f);
            }
        }
        g.setFont (font (12.5f, Weight::medium));
        for (const auto& marker : p.markers)
        {
            const auto flag = getFlag (p, marker);
            if (flag.getRight() < 0.0f || flag.getX() > (float) getWidth())
                continue;
            g.setColour (marker.id == moving ? Colours::text : accent().interpolatedWith (juce::Colours::white, 0.45f));
            g.fillRoundedRectangle (flag, 4.0f);
            g.fillRect (flag.getX(), flag.getY(), 1.5f, (float) getHeight() - flag.getY());
            g.setColour (Colours::ink);
            g.drawText (marker.name, flag.reduced (5.0f, 0.0f), juce::Justification::centredLeft, true);
        }
        g.setColour (Colours::line);
        g.fillRect (0, getHeight() - 1, getWidth(), 1);
    }

    void mouseMove (const juce::MouseEvent& e) override
    {
        setMouseCursor (markerAt (e.getPosition()) != 0 ? juce::MouseCursor::PointingHandCursor : juce::MouseCursor::NormalCursor);
    }

    void mouseDoubleClick (const juce::MouseEvent& e) override
    {
        if (e.y < kMarkers || e.y >= kBars)
            return;
        if (const int id = markerAt (e.getPosition()); id != 0)
            rename (id);
        else
            owner.c.session.edit ([time = snapped (e)] (Project& p) { p.addMarker (time); });
    }

    void mouseUp (const juce::MouseEvent&) override
    {
        owner.c.engine.holdPlayhead (false);
        if (std::exchange (moving, 0) != 0)
            repaint();
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        moving = 0;
        if (e.y >= kMarkers && e.y < kBars)
        {
            settingLoop = false;
            moved = false;
            const int id = markerAt (e.getPosition());
            if (id == 0)
                return;
            if (e.mods.isPopupMenu())
                return showMarkerMenu (id);
            moving = id;
            for (const auto& marker : owner.c.session.getProject().markers)
                if (marker.id == id && ! owner.c.session.isRecording())
                    owner.c.engine.seek ((juce::int64) std::llround (marker.time * owner.c.engine.getSampleRate()));
            return;
        }
        settingLoop = e.y < kMarkers;
        if (settingLoop)
        {
            loopAnchor = snapped (e);
            loopMoved = false;
        }
        else
        {
            owner.c.engine.holdPlayhead (true);    // until it's let go, or every little move would cut the sound
            seek (e);
        }
    }

    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (moving != 0)
        {
            if (! moved && e.getDistanceFromDragStart() < 4)
                return;
            if (! std::exchange (moved, true))
                owner.c.session.beginGesture();
            owner.c.session.adjust ([&] (Project& p)
            {
                for (auto& marker : p.markers)
                    if (marker.id == moving)
                        marker.time = snapped (e);
                p.sortMarkers();
            });
            return;
        }
        if (e.getMouseDownY() >= kMarkers && e.getMouseDownY() < kBars)
            return;
        if (! settingLoop)
        {
            seek (e);
            return;
        }
        const double other = snapped (e);
        if (std::abs (other - loopAnchor) < 0.02)
            return;
        loopMoved = true;
        owner.c.session.adjust ([&] (Project& p)
        {
            p.loopStart = juce::jmin (loopAnchor, other);
            p.loopEnd = juce::jmax (loopAnchor, other);
            p.loopOn = true;
        });
    }

private:
    static constexpr int kMarkers = 15, kBars = 32;

    /** As wide as its name, but never over the next one. */
    juce::Rectangle<float> getFlag (const Project& p, const Marker& marker) const
    {
        float width = juce::GlyphArrangement::getStringWidth (font (12.5f, Weight::medium), marker.name) + 11.0f;
        for (const auto& other : p.markers)
            if (other.time > marker.time)
            {
                width = juce::jmin (width, owner.xFor (other.time) - owner.xFor (marker.time) - 1.0f);
                break;
            }
        return { owner.xFor (marker.time), (float) kMarkers + 1.0f, juce::jmax (4.0f, width), (float) (kBars - kMarkers) - 2.0f };
    }
    int markerAt (juce::Point<int> position) const
    {
        const auto& p = owner.c.session.getProject();
        for (auto marker = p.markers.rbegin(); marker != p.markers.rend(); ++marker)
            if (getFlag (p, *marker).expanded (1.0f).contains (position.toFloat()))
                return marker->id;
        return 0;
    }
    void rename (int id)
    {
        for (const auto& marker : owner.c.session.getProject().markers)
            if (marker.id == id)
                askForText (this, "Name this marker", marker.name, "Rename", [&session = owner.c.session, id] (const juce::String& name)
                {
                    session.edit ([&] (Project& p) { for (auto& m : p.markers) if (m.id == id) m.name = name; });
                });
    }
    void showMarkerMenu (int id)
    {
        juce::PopupMenu menu;
        menu.addItem ("Rename", [this, id] { rename (id); });
        menu.addItem ("Loop from here to the next marker", [&session = owner.c.session, id]
        {
            session.adjust ([id] (Project& p)
            {
                for (size_t i = 0; i < p.markers.size(); ++i)
                    if (p.markers[i].id == id)
                    {
                        const double end = i + 1 < p.markers.size() ? p.markers[i + 1].time : p.getLength();
                        if (end > p.markers[i].time + 0.05)
                        {
                            p.loopStart = p.markers[i].time;
                            p.loopEnd = end;
                            p.loopOn = true;
                        }
                    }
            });
        });
        menu.addItem ("Delete", [&session = owner.c.session, id] { session.edit ([id] (Project& p) { std::erase_if (p.markers, [id] (const Marker& m) { return m.id == id; }); }); });
        menu.showMenuAsync (juce::PopupMenu::Options().withMousePosition().withDeletionCheck (*this));
    }

    double snapped (const juce::MouseEvent& e) const
    {
        const double time = owner.timeAt (e.x);
        return e.mods.isAltDown() ? juce::jmax (0.0, time) : owner.c.view.snap (time, owner.c.session.getProject());
    }

    void seek (const juce::MouseEvent& e)
    {
        if (! owner.c.session.isRecording())
            owner.c.engine.seek ((juce::int64) std::llround (snapped (e) * owner.c.engine.getSampleRate()));
    }

    Timeline& owner;
    int moving = 0;
    bool settingLoop = false, loopMoved = false, moved = false;
    double loopAnchor = 0.0;
};

//==============================================================================
/** The clips, and every way of editing them. */
class Timeline::Lanes : public juce::Component
{
public:
    explicit Lanes (Timeline& t) : owner (t)
    {
        setTitle ("The timeline");
        setHelpText ("Recordings and notes lie here in time. Drag a clip to move it, its edges to trim it, and double-click an empty spot on an instrument to write notes. Right-click a clip for more");
        setInterceptsMouseClicks (true, true);
    }

    void paint (juce::Graphics& g) override
    {
        const auto& p = shown();
        const auto dirty = g.getClipBounds();
        const auto visible = [&] (const Row& row) { const int y = row.y - owner.c.view.scrollY; return y <= dirty.getBottom() && y + row.height >= dirty.getY(); };
        for (const auto& row : owner.rows)
        {
            if (! visible (row))
                continue;
            const bool selected = row.trackId == owner.c.view.selectedTrack;
            const auto* track = row.track >= 0 && row.track < (int) p.tracks.size() ? &p.tracks[(size_t) row.track] : nullptr;
            g.setColour (row.isLane ? juce::Colours::black.withAlpha (0.38f)
                         : track != nullptr && track->armed ? Colours::record.withAlpha (0.10f)
                         : selected ? juce::Colours::white.withAlpha (0.055f) : juce::Colours::black.withAlpha (0.24f));
            g.fillRect (dirty.getX(), row.y - owner.c.view.scrollY, dirty.getWidth(), row.height - 1);
        }

        paintGrid (g, p, dirty);

        for (const auto& row : owner.rows)
        {
            if (! visible (row))
                continue;
            const int y = row.y - owner.c.view.scrollY;
            if (row.isLane)
                paintLane (g, p, row, y, dirty);
            else if (row.track >= 0 && row.track < (int) p.tracks.size())
            {
                const auto& track = p.tracks[(size_t) row.track];
                if (track.isGroup)
                    paintGroup (g, track, y, dirty);
                for (const auto& clip : track.clips)
                    paintClip (g, track, clip, y, dirty);
                paintRecording (g, track, y);
            }
        }

        // Dragged below the last track, it gets one of its own.
        for (int i = (int) owner.c.session.getProject().tracks.size(); preview.has_value() && i < (int) p.tracks.size(); ++i)
        {
            const int y = owner.getContentHeight() - owner.c.view.scrollY;
            g.setColour (Colours::text.withAlpha (0.08f));
            g.fillRect (dirty.getX(), y, dirty.getWidth(), kTrackHeight - 1);
            for (const auto& clip : p.tracks[(size_t) i].clips)
                paintClip (g, p.tracks[(size_t) i], clip, y, dirty);
        }
        if (preview.has_value() && snappedTo >= 0.0)
        {
            g.setColour (Colours::text.withAlpha (0.75f));
            g.fillRect (std::floor (owner.xFor (snappedTo)), (float) dirty.getY(), 1.0f, (float) dirty.getHeight());
        }

        if (! band.isEmpty())
        {
            g.setColour (Colours::text.withAlpha (0.08f));
            g.fillRect (band);
            g.setColour (Colours::text.withAlpha (0.5f));
            g.drawRect (band, 1);
        }

        if (p.tracks.empty() || p.getLength() <= 0.0)
            paintHint (g);

        if (owner.dropTrack >= 0)
        {
            const int y = owner.yOfTrack (owner.dropTrack);
            const float x = owner.xFor (owner.dropTime);
            g.setColour (Colours::text.withAlpha (0.08f));
            g.fillRect (x, (float) y, (float) getWidth(), (float) kTrackHeight - 1.0f);
            g.setColour (Colours::text);
            g.fillRect (x, (float) y, 2.0f, (float) kTrackHeight - 1.0f);
            if (owner.dropTrack >= (int) p.tracks.size())
            {
                g.setFont (font (15.0f));
                g.drawText ("Add on a new track", (int) x + 12, y, 200, kTrackHeight, juce::Justification::centredLeft);
            }
        }
    }

    //==== Mouse ===============================================================
    void mouseMove (const juce::MouseEvent& e) override
    {
        if (const auto* row = owner.rowAt (e.y); row != nullptr && row->isLane)
        {
            setMouseCursor (pointAt (*row, e.position) >= 0 ? juce::MouseCursor::DraggingHandCursor : juce::MouseCursor::CrosshairCursor);
            return;
        }
        const auto hit = findHit (e.getPosition());
        setMouseCursor (hit.zone == Zone::left || hit.zone == Zone::right ? juce::MouseCursor::LeftRightResizeCursor
                      : hit.zone == Zone::fadeIn || hit.zone == Zone::fadeOut ? juce::MouseCursor::PointingHandCursor
                      : juce::MouseCursor::NormalCursor);
        if (hit.clip != hovered)
        {
            hovered = hit.clip;
            repaint();
        }
    }

    void mouseExit (const juce::MouseEvent&) override
    {
        hovered = 0;
        repaint();
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        held_ = {};
        if (const auto* row = owner.rowAt (e.y); row != nullptr && row->isLane)
        {
            drag = {};
            return pressLane (*row, e);
        }

        auto& view = owner.c.view;
        drag = findHit (e.getPosition());
        dragStarted = false;
        grabbed = owner.timeAt (e.x);
        band = {};
        if (drag.clip != 0 && ! e.mods.isPopupMenu())
            beginDragAutoRepeat (30);    // so it goes on at the edge of the window, where the mouse can't move any further
        const auto& tracks = owner.c.session.getProject().tracks;
        const int index = owner.trackIndexAt (e.y);
        const int trackId = juce::isPositiveAndBelow (index, (int) tracks.size()) ? tracks[(size_t) index].id : 0;
        const bool adding = e.mods.isCommandDown() || e.mods.isShiftDown();

        if (drag.clip != 0 && adding && ! e.mods.isPopupMenu())
        {
            auto clips = view.selectedClips;
            if (! clips.insert (drag.clip).second)
                clips.erase (drag.clip);
            view.selectedTrack = trackId;
            view.selectedClip = clips.contains (drag.clip) ? drag.clip : 0;
            view.selectClips (std::move (clips));
            drag = {};
            return;
        }
        if (drag.clip != 0 && view.selectedClips.size() > 1 && view.selectedClips.contains (drag.clip))
        {
            view.selectedTrack = trackId;    // part of several: they stay together, to be moved or cut
            view.selectedClip = drag.clip;
            view.sendChangeMessage();
        }
        else if (drag.clip != 0 || ! adding)
            view.select (trackId, drag.clip);
        bandBefore = view.selectedClips;

        if (e.mods.isPopupMenu())
        {
            showMenu();
            drag = {};
        }
        else if (drag.clip == 0 && ! owner.c.session.isRecording())
        {
            const double time = e.mods.isAltDown() ? juce::jmax (0.0, owner.timeAt (e.x)) : view.snap (owner.timeAt (e.x), owner.c.session.getProject());
            owner.c.engine.seek ((juce::int64) std::llround (time * owner.c.engine.getSampleRate()));
        }
    }

    void mouseDrag (const juce::MouseEvent& e) override
    {
        auto& session = owner.c.session;
        if (held_.index >= 0)
            return dragPoint (e);
        if (e.mods.isPopupMenu())
            return;
        if (drag.clip == 0)
        {
            const auto* row = owner.rowAt (e.getMouseDownY());
            if ((band.isEmpty() && e.getDistanceFromDragStart() < 6) || (row != nullptr && row->isLane))
                return;
            band = juce::Rectangle<int> (e.getMouseDownPosition(), e.getPosition());
            auto clips = bandBefore;
            for (const auto& r : owner.rows)
                if (! r.isLane && r.track >= 0 && band.getBottom() > r.y - owner.c.view.scrollY && band.getY() < r.y + r.height - owner.c.view.scrollY)
                    for (const auto& clip : session.getProject().tracks[(size_t) r.track].clips)
                        if (owner.xFor (clip.end()) > (float) band.getX() && owner.xFor (clip.start) < (float) band.getRight())
                            clips.insert (clip.id);
            if (clips != owner.c.view.selectedClips)
                owner.c.view.selectClips (std::move (clips));
            repaint();
            return;
        }
        if (session.isRecording())
            return;
        if (! dragStarted)
        {
            if (e.getDistanceFromDragStart() < 4)
                return;
            dragStarted = true;
            sideways = false;
            down = 0;
        }

        // Near an edge the song moves along underneath.
        const auto push = [] (int at, int size) { return at < 24 ? juce::jmax (-60, at - 24) : at > size - 24 ? juce::jmin (60, at - size + 24) : 0; };
        if (const int by = push (e.x, getWidth()); by != 0 && std::abs (e.getDistanceFromDragStartX()) >= 4)
            owner.scrollTo (owner.c.view.scrollSeconds + by * 0.35 / owner.c.view.pixelsPerSecond);
        if (const int by = push (e.y, getHeight()); by != 0 && drag.zone == Zone::body && std::abs (e.getDistanceFromDragStartY()) >= 4)
            owner.vertical.setCurrentRangeStart (owner.vertical.getCurrentRangeStart() + by * 0.2);

        // The song itself is only changed when it's let go. Until then it's a drawing, and what's heard stays as it was.
        const auto& now = session.getProject();
        const auto* original = now.findClip (drag.clip);
        if (original == nullptr)
            return letGo();    // it was taken away meanwhile
        const double delta = owner.timeAt (e.x) - grabbed;
        sideways = sideways || std::abs (e.getDistanceFromDragStartX()) >= 6;
        snappedTo = -1.0;
        if (drag.zone == Zone::body)
            wanted = moveClips (*original, sideways ? delta : 0.0, e.mods.isAltDown(), owner.trackIndexAt (e.y));
        else
        {
            const auto clip = reshape (*original, delta, e.mods.isAltDown());
            wanted = [clip] (Project& p)
            {
                Track* source = nullptr;
                if (p.findClip (clip.id, &source) == nullptr)
                    return;
                p.removeClip (clip.id);
                p.placeClip (*source, clip);
            };
        }
        preview = now;
        wanted (*preview);
        repaint();
    }

    void mouseDoubleClick (const juce::MouseEvent& e) override
    {
        if (const auto* row = owner.rowAt (e.y); row != nullptr && row->isLane)
            return;
        const auto hit = findHit (e.getPosition());
        if (hit.clip != 0)
        {
            if (const auto* clip = owner.c.session.getProject().findClip (hit.clip); clip != nullptr)
                owner.c.view.openDock (clip->isNotes ? ViewState::kNotes : ViewState::kPitch);
        }
        else if (addNoteClipAt (owner.c, owner.c.view.selectedTrack, owner.timeAt (e.x)) != 0)
            owner.c.view.openDock (ViewState::kNotes);
    }

    void mouseUp (const juce::MouseEvent& e) override
    {
        // A plain click on one of several selected clips picks just that one.
        if (drag.clip != 0 && ! dragStarted && ! e.mods.isPopupMenu() && owner.c.view.selectedClips.size() > 1)
            owner.c.view.select (owner.c.view.selectedTrack, drag.clip);
        auto change = dragStarted ? std::exchange (wanted, {}) : nullptr;
        if (preview.has_value())
        {
            Track *here = nullptr, *there = nullptr;
            auto now = owner.c.session.getProject();
            const auto *was = now.findClip (drag.clip, &here), *is = preview->findClip (drag.clip, &there);
            if (was != nullptr && is != nullptr && here->id == there->id && juce::exactlyEqual (was->start, is->start) && juce::exactlyEqual (was->length, is->length)
                 && juce::exactlyEqual (was->fadeIn, is->fadeIn) && juce::exactlyEqual (was->fadeOut, is->fadeOut))
                change = nullptr;    // back where it came from: nothing to undo
        }
        letGo();
        if (! band.isEmpty() || held_.index >= 0)
            repaint();
        band = {};
        held_ = {};
        if (change == nullptr || owner.c.session.isRecording())
            return;
        const int clip = owner.c.view.selectedClip;
        owner.c.session.edit (change);
        Track* track = nullptr;
        auto after = owner.c.session.getProject();
        if (after.findClip (clip, &track) != nullptr && track->id != owner.c.view.selectedTrack)
        {
            owner.c.view.selectedTrack = track->id;
            owner.c.view.sendChangeMessage();
        }
    }

private:
    enum class Zone { none, body, left, right, fadeIn, fadeOut };
    struct Hit { int clip = 0; Zone zone = Zone::none; };

    /** What's on the screen: the song, or how it will be once the mouse lets go. */
    const Project& shown() const    { return preview.has_value() ? *preview : owner.c.session.getProject(); }

    void letGo()
    {
        drag = {};
        dragStarted = false;
        wanted = {};
        if (preview.has_value())
            repaint();
        preview.reset();
        snappedTo = -1.0;
    }

    /** The edge of another clip, or the playhead, if one of these times comes near it. How far there, or nothing. */
    std::optional<double> pull (std::initializer_list<double> times, const Track* track, const std::set<int>& moving)
    {
        if (std::abs (owner.c.view.snapBeats) < 1.0e-9)
            return {};
        double nearest = 8.0 / owner.c.view.pixelsPerSecond;
        std::optional<double> found;
        const auto look = [&] (double edge)
        {
            for (const double time : times)
                if (std::abs (edge - time) < nearest)
                {
                    nearest = std::abs (edge - time);
                    found = edge - time;
                    snappedTo = edge;
                }
        };
        if (track != nullptr)
            for (const auto& clip : track->clips)
                if (! moving.contains (clip.id))
                {
                    look (clip.start);
                    look (clip.end());
                }
        if (! owner.c.engine.isPlaying())
            look (owner.c.playheadSeconds());
        return found;
    }

    /** Everything that's selected moves by the same amount, and down or up by the same number of tracks. */
    std::function<void (Project&)> moveClips (const Clip& held, double by, bool freely, int target)
    {
        const auto& now = owner.c.session.getProject();
        const auto moving = owner.c.view.selectedClips;
        const int count = (int) now.tracks.size();
        int from = 0;
        double earliest = 1.0e9;
        std::set<int> places;
        for (int i = 0; i < count; ++i)
            for (const auto& clip : now.tracks[(size_t) i].clips)
                if (moving.contains (clip.id))
                {
                    places.insert (i);
                    earliest = juce::jmin (earliest, clip.start);
                    if (clip.id == held.id)
                        from = i;
                }

        // Where one of them couldn't go, all of them stay on the last tracks that had room.
        const bool ownTrack = target >= count && places.size() == 1;
        if (const int step = juce::jmin (count - 1, target) - from; ! ownTrack
                && std::all_of (places.begin(), places.end(), [&] (int i) { return juce::isPositiveAndBelow (i + step, count) && ! now.tracks[(size_t) (i + step)].isGroup; }))
            down = step;

        if (std::abs (by) > 0.0 && ! freely)
        {
            const auto* onto = ownTrack ? nullptr : &now.tracks[(size_t) (from + down)];
            if (const auto edge = pull ({ held.start + by, held.end() + by }, onto, moving))
                by += *edge;
            else
                by = owner.c.view.snap (held.start + by, now) - held.start;
        }
        by = juce::jmax (by, -earliest);

        return [moving, by, step = down, ownTrack] (Project& p)
        {
            struct Moving { Clip clip; int track; };
            std::vector<Moving> all;
            for (const auto& track : p.tracks)
                for (const auto& clip : track.clips)
                    if (moving.contains (clip.id))
                        all.push_back ({ clip, track.id });
            for (const auto& m : all)
                p.removeClip (m.clip.id);
            int own = 0;
            if (ownTrack && ! all.empty())
            {
                // It takes its machines along, or notes would have nothing to play them.
                const auto machines = p.findTrack (all.front().track)->devices;
                const bool plays = p.findTrack (all.front().track)->hasInstrument();
                auto& fresh = p.addTrack();
                own = fresh.id;
                if (plays)
                    fresh.devices = machines;
                for (auto& device : fresh.devices)
                {
                    device.id = p.nextId++;
                    device.sidechain = 0;
                }
            }
            for (auto& m : all)
            {
                m.clip.start += by;
                const auto was = std::find_if (p.tracks.begin(), p.tracks.end(), [&] (const Track& t) { return t.id == m.track; });
                const auto at = (was - p.tracks.begin()) + step;
                auto* onto = own != 0 ? p.findTrack (own) : at >= 0 && at < (std::ptrdiff_t) p.tracks.size() && ! p.tracks[(size_t) at].isGroup ? &p.tracks[(size_t) at] : &*was;
                p.placeClip (*onto, m.clip);
            }
        };
    }

    /** With one of its ends or fades somewhere else. */
    Clip reshape (const Clip& original, double delta, bool freely)
    {
        const auto& now = owner.c.session.getProject();
        auto clip = original;
        const auto audio = owner.c.session.getAudio (clip.file);
        const double fileLength = clip.isNotes ? 1.0e6 : audio != nullptr ? audio->getLengthSeconds() : clip.offset + clip.length;
        const auto snap = [&] (double time)
        {
            if (freely)
                return juce::jmax (0.0, time);
            const Track* on = nullptr;
            for (const auto& track : now.tracks)
                for (const auto& c : track.clips)
                    if (c.id == clip.id)
                        on = &track;
            if (const auto edge = pull ({ time }, on, { clip.id }))
                return time + *edge;
            return owner.c.view.snap (time, now);
        };
        switch (drag.zone)
        {
            case Zone::left:
            {
                const double start = juce::jlimit (juce::jmax (0.0, original.start - original.offset), original.end() - Project::kMinClip, snap (original.start + delta));
                clip.offset += start - original.start;
                clip.length = original.end() - start;
                clip.start = start;
                break;
            }
            case Zone::right:
                clip.length = juce::jlimit (Project::kMinClip, juce::jmax (Project::kMinClip, fileLength - clip.offset), snap (original.end() + delta) - clip.start);
                break;
            case Zone::fadeIn:   clip.fadeIn  = juce::jlimit (0.0, juce::jmax (0.0, clip.length - clip.fadeOut), original.fadeIn + delta); break;
            case Zone::fadeOut:  clip.fadeOut = juce::jlimit (0.0, juce::jmax (0.0, clip.length - clip.fadeIn), original.fadeOut - delta); break;
            case Zone::body:
            case Zone::none:     break;
        }
        clip.fadeIn  = juce::jmin (clip.fadeIn, clip.length);
        clip.fadeOut = juce::jmin (clip.fadeOut, clip.length - clip.fadeIn);
        return clip;
    }

    //==== Automation ==========================================================
    int pointAt (const Row& row, juce::Point<float> position) const
    {
        const auto* lane = owner.c.session.getProject().findLane (row.trackId, row.control);
        int nearest = -1;
        float distance = 8.0f;
        for (size_t i = 0; lane != nullptr && i < lane->points.size(); ++i)
        {
            const juce::Point<float> point (owner.xFor (lane->points[i].time), laneY (row.control, lane->points[i].value, row.y - owner.c.view.scrollY));
            if (const float d = point.getDistanceFrom (position); d < distance)
            {
                distance = d;
                nearest = (int) i;
            }
        }
        return nearest;
    }

    void pressLane (const Row& row, const juce::MouseEvent& e)
    {
        auto& session = owner.c.session;
        const int trackId = row.trackId, y = row.y - owner.c.view.scrollY;
        const auto control = row.control;
        owner.c.view.select (trackId != 0 ? trackId : owner.c.view.selectedTrack, 0);
        if (session.getProject().findLane (trackId, control) == nullptr)
            return;
        int index = pointAt (row, e.position);
        if (e.mods.isPopupMenu() || (index >= 0 && e.mods.isAltDown()))
        {
            if (index >= 0 && session.getProject().findLane (trackId, control)->points.size() > 1)
                session.edit ([&] (Project& p) { if (auto* lane = p.findLane (trackId, control)) lane->points.erase (lane->points.begin() + index); });
            return;
        }
        if (e.getNumberOfClicks() > 1 && index >= 0)
            return;
        session.beginGesture();
        if (index < 0)
        {
            const double time = e.mods.isAltDown() ? juce::jmax (0.0, owner.timeAt (e.x)) : owner.c.view.snap (owner.timeAt (e.x), session.getProject());
            const float value = laneValue (control, e.position.y, y);
            session.adjust ([&] (Project& p) { if (auto* lane = p.findLane (trackId, control)) index = (int) lane->put (time, value); });
        }
        held_ = { trackId, control, index };
        repaint();
    }

    void dragPoint (const juce::MouseEvent& e)
    {
        const Row* row = nullptr;
        for (const auto& r : owner.rows)
            if (r.isLane && r.trackId == held_.trackId && r.control == held_.control)
                row = &r;
        if (row == nullptr)
            return;
        const int y = row->y - owner.c.view.scrollY;
        const double place = e.mods.isAltDown() ? juce::jmax (0.0, owner.timeAt (e.x)) : owner.c.view.snap (owner.timeAt (e.x), owner.c.session.getProject());
        const bool moves = std::abs (e.getDistanceFromDragStartX()) > 4;
        owner.c.session.adjust ([&] (Project& p)
        {
            auto* lane = p.findLane (held_.trackId, held_.control);
            if (lane == nullptr || held_.index >= (int) lane->points.size())
                return;
            auto& points = lane->points;
            const auto i = (size_t) held_.index;
            if (moves)
            {
                const double low = i > 0 ? points[i - 1].time + 0.001 : 0.0;
                const double high = i + 1 < points.size() ? points[i + 1].time - 0.001 : 1.0e6;
                points[i].time = juce::jlimit (low, juce::jmax (low, high), place);
            }
            points[i].value = laneValue (held_.control, e.position.y, y);
        });
    }

    Hit findHit (juce::Point<int> position) const
    {
        const auto& tracks = owner.c.session.getProject().tracks;
        const auto* row = owner.rowAt (position.y);
        if (row == nullptr || row->isLane || ! juce::isPositiveAndBelow (row->track, (int) tracks.size()))
            return {};
        const int index = row->track;
        const auto x = (float) position.x;
        const int inTrack = position.y + owner.c.view.scrollY - row->y;

        for (const auto& clip : tracks[(size_t) index].clips)
        {
            const float left = owner.xFor (clip.start), right = owner.xFor (clip.end());
            if (x < left || x > right)
                continue;
            const float width = right - left;
            if (inTrack < 18 && width > 50.0f && ! clip.isNotes)
            {
                if (std::abs (x - owner.xFor (clip.start + clip.fadeIn) - 5.0f) < 7.0f)   return { clip.id, Zone::fadeIn };
                if (std::abs (x - owner.xFor (clip.end() - clip.fadeOut) + 5.0f) < 7.0f)  return { clip.id, Zone::fadeOut };
            }
            const float grip = juce::jmin (7.0f, width * 0.25f);
            if (x - left < grip)    return { clip.id, Zone::left };
            if (right - x < grip)   return { clip.id, Zone::right };
            return { clip.id, Zone::body };
        }
        return {};
    }

    void showMenu()
    {
        juce::PopupMenu menu;
        const bool canEdit = ! owner.c.session.isRecording();
        if (drag.clip != 0)
        {
            if (const auto* clip = owner.c.session.getProject().findClip (drag.clip); clip != nullptr && clip->isNotes)
                menu.addItem ("Edit notes", [this] { owner.c.view.openDock (ViewState::kNotes); });
            else
                menu.addItem ("Edit pitch", [this] { owner.c.view.openDock (ViewState::kPitch); });
            menu.addItem ("Split at the playhead    S", canEdit, false, [this] { owner.splitAtPlayhead(); });
            menu.addSeparator();
            menu.addItem (keys ("Cut    Ctrl+X"), canEdit, false, [this] { owner.copySelection (true); });
            menu.addItem (keys ("Copy    Ctrl+C"), [this] { owner.copySelection (false); });
            menu.addItem (keys ("Duplicate    Ctrl+D"), canEdit, false, [this] { owner.duplicateSelection(); });
            menu.addItem ("Delete    Del", canEdit, false, [this] { owner.deleteSelection(); });
            menu.addSeparator();
            menu.addItem ("Rename", canEdit, false, [this, id = drag.clip]
            {
                if (const auto* clip = owner.c.session.getProject().findClip (id))
                    askForText (this, "Name this clip", clip->name, "Rename", [&session = owner.c.session, id] (const juce::String& name)
                    {
                        session.edit ([&] (Project& p) { if (auto* c = p.findClip (id)) c->name = name; });
                    });
            });
            if (const auto* clip = owner.c.session.getProject().findClip (drag.clip); clip != nullptr && ! clip->isNotes)
            {
                juce::PopupMenu gain;
                const auto change = [this] (auto newGain)
                {
                    return [this, newGain]
                    {
                        const auto ids = owner.c.view.selectedClips;
                        owner.c.session.edit ([&] (Project& p)
                        {
                            for (const int id : ids)
                                if (auto* c = p.findClip (id); c != nullptr && ! c->isNotes)
                                    c->gainDb = juce::jlimit (-36.0f, 24.0f, newGain (*c));
                        });
                    };
                };
                for (const float step : { 6.0f, 3.0f, 1.0f, -1.0f, -3.0f, -6.0f })
                    gain.addItem ((step > 0.0f ? "+" : "") + juce::String (step, 0) + " dB", canEdit, false, change ([step] (const Clip& c) { return c.gainDb + step; }));
                gain.addSeparator();
                gain.addItem ("Bring its loudest point to -1 dB", canEdit, false, change ([&session = owner.c.session] (const Clip& c)
                {
                    const auto audio = session.getSound (c);
                    if (audio == nullptr)
                        return c.gainDb;
                    const auto range = audio->peaks.getRange (audio->buffer, (juce::int64) (c.offset * audio->sampleRate), (juce::int64) ((c.offset + c.length) * audio->sampleRate));
                    const float peak = juce::jmax (std::abs (range.getStart()), std::abs (range.getEnd()));
                    return peak > 1.0e-5f ? -1.0f - juce::Decibels::gainToDecibels (peak) : c.gainDb;
                }));
                gain.addItem ("Back to 0 dB", canEdit, false, change ([] (const Clip&) { return 0.0f; }));
                menu.addSubMenu ("Clip volume, " + formatDb (clip->gainDb) + " dB", gain);
            }
        }
        else
        {
            const double time = owner.timeAt (getMouseXYRelative().x);
            const auto* track = owner.c.session.getProject().findTrack (owner.c.view.selectedTrack);
            menu.addItem (keys ("Paste at the playhead    Ctrl+V"), canEdit && ! owner.clipboard.empty(), false, [this] { owner.paste(); });
            menu.addItem ("Add a note clip", canEdit && track != nullptr && ! track->isGroup, false, [this, time]
            {
                if (addNoteClipAt (owner.c, owner.c.view.selectedTrack, time) != 0)
                    owner.c.view.openDock (ViewState::kNotes);
            });
            menu.addItem ("Add a marker here", [this, time] { owner.c.session.edit ([&] (Project& p) { p.addMarker (owner.c.view.snap (time, p)); }); });
            menu.addItem (keys ("Add track    Ctrl+T"), canEdit, false, [this] { owner.addTrack(); });
        }
        menu.showMenuAsync (juce::PopupMenu::Options().withMousePosition().withDeletionCheck (*this));
    }

    void paintGrid (juce::Graphics& g, const Project& p, juce::Rectangle<int> dirty) const
    {
        const auto& view = owner.c.view;
        const double beat = p.secondsPerBeat();
        const double finest = view.snapBeats > 0.0 ? juce::jmin (beat, view.snapBeats * 60.0 / p.bpm) : beat;
        const int height = juce::jmin (dirty.getBottom(), owner.getContentHeight() - view.scrollY);

        const auto drawLines = [&] (double spacing, juce::Colour colour)
        {
            if (spacing * view.pixelsPerSecond < 9.0)
                return;
            g.setColour (colour);
            const double end = owner.timeAt (dirty.getRight());
            for (auto i = (juce::int64) (owner.timeAt (dirty.getX()) / spacing); (double) i * spacing <= end; ++i)
                g.fillRect (std::floor (owner.xFor ((double) i * spacing)), (float) dirty.getY(), 1.0f, (float) (height - dirty.getY()));
        };
        drawLines (finest, juce::Colours::white.withAlpha (0.025f));
        drawLines (beat, juce::Colours::white.withAlpha (0.03f));
        double bars = p.secondsPerBar();
        while (bars * view.pixelsPerSecond < 9.0)
            bars *= 4.0;
        drawLines (bars, juce::Colours::white.withAlpha (0.07f));
    }

    void paintClip (juce::Graphics& g, const Track& track, const Clip& clip, int y, juce::Rectangle<int> dirty) const
    {
        const float left = owner.xFor (clip.start), right = owner.xFor (clip.end());
        if (right < (float) dirty.getX() || left > (float) dirty.getRight())
            return;

        const auto body = juce::Rectangle<float>::leftTopRightBottom (left, (float) y + 2.0f, juce::jmax (left + 2.0f, right - 1.0f), (float) y + kTrackHeight - 3.0f);
        const bool selected = owner.c.view.selectedClips.contains (clip.id);
        const bool missing = ! clip.isNotes && owner.c.session.isMissing (clip.file);
        const auto colour = missing ? Colours::record : juce::Colour (track.colour).withMultipliedSaturation (track.mute ? 0.2f : 1.0f).withMultipliedBrightness (track.mute ? 0.5f : 1.0f);

        const float corner = juce::jmin (10.0f, body.getWidth() * 0.4f);
        g.setGradientFill (juce::ColourGradient (colour.withMultipliedBrightness (selected ? 0.75f : 0.5f).withAlpha (0.62f), 0.0f, body.getY(), colour.withMultipliedBrightness (selected ? 0.5f : 0.3f).withAlpha (0.55f), 0.0f, body.getBottom(), false));
        g.fillRoundedRectangle (body, corner);

        const auto wave = body.withTrimmedTop (17.0f).reduced (0.0f, 2.0f);
        if (clip.isNotes)
            paintNotes (g, clip, wave, colour.brighter (0.25f), dirty);
        else if (const auto audio = owner.c.session.getSound (clip))
        {
            juce::RectangleList<float> columns;
            const int first = juce::jmax (dirty.getX(), (int) std::floor (body.getX()) + 1);
            const int last  = juce::jmin (dirty.getRight(), (int) body.getRight());
            const float middle = wave.getCentreY(), half = wave.getHeight() * 0.5f;
            for (int x = first; x < last; ++x)
            {
                const double from = owner.timeAt (x) - clip.start, to = owner.timeAt (x + 1) - clip.start;
                const auto range = audio->peaks.getRange (audio->buffer, (juce::int64) ((clip.offset + from) * audio->sampleRate),
                                                          (juce::int64) ((clip.offset + to) * audio->sampleRate) + 1);
                float gain = juce::Decibels::decibelsToGain (clip.gainDb);
                if (from < clip.fadeIn)
                    gain *= (float) std::sin (juce::MathConstants<double>::halfPi * juce::jmax (0.0, from / clip.fadeIn));
                if (clip.length - from < clip.fadeOut)
                    gain *= (float) std::sin (juce::MathConstants<double>::halfPi * juce::jmax (0.0, (clip.length - from) / clip.fadeOut));
                const float top = middle - juce::jmin (1.0f, range.getEnd() * gain) * half;
                const float bottom = middle - juce::jmax (-1.0f, range.getStart() * gain) * half;
                columns.addWithoutMerging ({ (float) x, top, 1.0f, juce::jmax (1.0f, bottom - top) });
            }
            juce::ColourGradient light (colour.brighter (0.15f), 0.0f, wave.getY(), colour.brighter (0.15f), 0.0f, wave.getBottom(), false);
            light.addColour (0.5, colour.interpolatedWith (juce::Colours::white, 0.7f));
            g.setGradientFill (light);
            g.fillRectList (columns);

            g.setColour (Colours::text.withAlpha (0.7f));
            const auto fade = [&] (double length, bool in)
            {
                if (length <= 0.0)
                    return;
                juce::Path path;
                const float w = (float) (length * owner.c.view.pixelsPerSecond);
                for (int i = 0; i <= 16; ++i)
                {
                    const float t = (float) i / 16.0f;
                    const juce::Point<float> point (in ? body.getX() + t * w : body.getRight() - t * w,
                                                    wave.getBottom() - std::sin (juce::MathConstants<float>::halfPi * t) * wave.getHeight());
                    if (i == 0) path.startNewSubPath (point); else path.lineTo (point);
                }
                g.strokePath (path, juce::PathStrokeType (1.3f));
            };
            fade (clip.fadeIn, true);
            fade (clip.fadeOut, false);
        }

        // Name, kept in view when the clip starts off-screen.
        auto strip = body.withHeight (17.0f);
        glass::draw (g, body, corner, glass::Piece::clip, colour.interpolatedWith (juce::Colours::white, 0.3f), selected ? 0.16f : 0.05f);
        const float textLeft = juce::jmax (0.0f, strip.getX());
        const auto label = strip.withLeft (textLeft).reduced (hovered == clip.id || selected ? 14.0f : 6.0f, 0.0f);
        if (label.getWidth() > 16.0f)
        {
            g.setColour (Colours::text);
            g.setFont (font (13.0f, Weight::medium));
            const juce::String note = missing ? "  (file missing)" : ! clip.isNotes && owner.c.session.getAudio (clip.file) == nullptr ? "  (loading)" : "";
            g.drawText (clip.name + note, label, juce::Justification::centredLeft, true);
        }

        if ((hovered == clip.id || selected) && body.getWidth() > 50.0f && ! clip.isNotes)
        {
            g.setColour (Colours::text);
            g.fillEllipse (juce::Rectangle<float> (8.0f, 8.0f).withCentre ({ owner.xFor (clip.start + clip.fadeIn) + 5.0f, strip.getCentreY() }));
            g.fillEllipse (juce::Rectangle<float> (8.0f, 8.0f).withCentre ({ owner.xFor (clip.end() - clip.fadeOut) - 6.0f, strip.getCentreY() }));
        }
        if (selected)
        {
            g.setColour (Colours::text);
            g.drawRoundedRectangle (body.reduced (0.7f), corner, 1.5f);
        }
    }

    /** The notes in miniature, spread over at least an octave and a half. */
    void paintNotes (juce::Graphics& g, const Clip& clip, juce::Rectangle<float> area, juce::Colour colour, juce::Rectangle<int> dirty) const
    {
        if (clip.notes.empty())
            return;
        const auto [lowest, highest] = std::minmax_element (clip.notes.begin(), clip.notes.end(), [] (const Note& a, const Note& b) { return a.pitch < b.pitch; });
        const int spare = juce::jmax (0, 18 - (highest->pitch - lowest->pitch)) / 2, low = lowest->pitch - spare, range = highest->pitch + spare - low + 1;
        const float row = area.getHeight() / (float) range;
        const double beat = 60.0 / owner.c.session.getProject().bpm;
        juce::RectangleList<float> shapes;
        for (const auto& note : clip.notes)
        {
            const double start = clip.start - clip.offset + note.start * beat, end = juce::jmin (clip.end(), start + note.length * beat);
            const float left = owner.xFor (start), right = owner.xFor (end);
            if (start >= clip.start - 1.0e-6 && start < clip.end() && right >= (float) dirty.getX() && left <= (float) dirty.getRight())
                shapes.addWithoutMerging ({ left, area.getBottom() - (float) (note.pitch - low + 1) * row, juce::jmax (1.5f, right - left - 1.0f), juce::jmax (1.5f, row - 0.5f) });
        }
        g.setColour (colour);
        g.fillRectList (shapes);
    }

    /** Where the tracks that play into a group have something, drawn faintly. */
    void paintGroup (juce::Graphics& g, const Track& group, int y, juce::Rectangle<int> dirty) const
    {
        juce::RectangleList<float> shapes;
        const auto& tracks = shown().tracks;
        const auto feeding = std::count_if (tracks.begin(), tracks.end(), [&] (const Track& t) { return t.output == group.id || t.findSend (group.id) != nullptr; });
        const float height = juce::jmin (10.0f, 72.0f / (float) juce::jmax ((std::ptrdiff_t) 1, feeding));
        float top = (float) y + 8.0f;
        for (const auto& track : tracks)
        {
            if (track.output != group.id && track.findSend (group.id) == nullptr)
                continue;
            for (const auto& clip : track.clips)
                if (const float left = owner.xFor (clip.start), right = owner.xFor (clip.end()); right > (float) dirty.getX() && left < (float) dirty.getRight())
                    shapes.addWithoutMerging ({ left, top, juce::jmax (1.0f, right - left - 1.0f), height - 2.0f });
            top += height;
        }
        g.setColour (juce::Colour (group.colour).withAlpha (group.mute ? 0.15f : 0.32f));
        g.fillRectList (shapes);
    }

    static float laneY (const Control& control, float value, int y)
    {
        return (float) y + 7.0f + (float) (1.0 - toProportion (control, value)) * (kLaneHeight - 15.0f);
    }
    static float laneValue (const Control& control, float mouseY, int y)
    {
        return fromProportion (control, 1.0 - (double) (mouseY - (float) y - 7.0f) / (kLaneHeight - 15.0));
    }

    void paintLane (juce::Graphics& g, const Project& p, const Row& row, int y, juce::Rectangle<int> dirty) const
    {
        const auto* lane = p.findLane (row.trackId, row.control);
        if (lane == nullptr || lane->points.empty())
            return;
        const auto* track = p.findTrack (row.trackId);
        const auto colour = lane->on ? juce::Colour (track != nullptr ? track->colour : 0xffb8c0ca).brighter (0.15f) : Colours::faint;
        const bool steps = p.isStepped (row.control);
        const float right = (float) dirty.getRight() + 2.0f;

        if (row.control.isVolume() || row.control.kind == Control::Kind::pan)   // where it does nothing: 0 dB, or the centre
        {
            g.setColour (Colours::line);
            g.fillRect ((float) dirty.getX(), laneY (row.control, 0.0f, y), (float) dirty.getWidth(), 1.0f);
        }

        juce::Path line;
        line.startNewSubPath (juce::jmin (-2.0f, owner.xFor (0.0)), laneY (row.control, lane->points.front().value, y));
        float last = laneY (row.control, lane->points.front().value, y);
        for (size_t i = 0; i < lane->points.size(); ++i)
        {
            const float x = owner.xFor (lane->points[i].time), at = laneY (row.control, lane->points[i].value, y);
            if (steps)
                line.lineTo (x, last);
            else if (row.control.isVolume() && i > 0)
            {
                // Straight in decibels is a gentle bend on a fader's scale.
                const auto& earlier = lane->points[i - 1];
                for (int k = 1; k < 8; ++k)
                {
                    const float t = (float) k / 8.0f;
                    line.lineTo (owner.xFor (earlier.time + (lane->points[i].time - earlier.time) * t), laneY (row.control, earlier.value + (lane->points[i].value - earlier.value) * t, y));
                }
            }
            line.lineTo (x, at);
            last = at;
        }
        line.lineTo (juce::jmax (right, owner.xFor (lane->points.back().time)), last);

        g.saveState();
        g.reduceClipRegion (dirty.getX(), y, dirty.getWidth(), kLaneHeight - 1);
        auto under = line;
        under.lineTo (juce::jmax (right, owner.xFor (lane->points.back().time)), (float) y + kLaneHeight);
        under.lineTo (juce::jmin (-2.0f, owner.xFor (0.0)), (float) y + kLaneHeight);
        under.closeSubPath();
        g.setColour (colour.withAlpha (0.10f));
        g.fillPath (under);
        g.setColour (colour);
        g.strokePath (line, juce::PathStrokeType (1.6f));
        for (size_t i = 0; i < lane->points.size(); ++i)
        {
            const auto& point = lane->points[i];
            const float x = owner.xFor (point.time);
            if (x < (float) dirty.getX() - 8.0f || x > right + 8.0f)
                continue;
            const bool held = held_.index == (int) i && held_.trackId == row.trackId && held_.control == row.control;
            const auto dot = juce::Rectangle<float> (held ? 9.0f : 6.5f, held ? 9.0f : 6.5f).withCentre ({ x, laneY (row.control, point.value, y) });
            g.setColour (juce::Colours::black.withAlpha (0.6f));
            g.fillEllipse (dot.expanded (1.0f));
            g.setColour (held ? Colours::text : colour);
            g.fillEllipse (dot);
            if (held)
            {
                g.setFont (font (13.0f, Weight::medium));
                const auto label = juce::Rectangle<float> (70.0f, 17.0f).withPosition (x + 10.0f, juce::jlimit ((float) y + 1.0f, (float) y + kLaneHeight - 19.0f, dot.getCentreY() - 8.0f));
                g.setColour (juce::Colours::black.withAlpha (0.6f));
                g.fillRoundedRectangle (label, 3.0f);
                g.setColour (Colours::text);
                g.drawText (p.getControlText (row.control, point.value), label, juce::Justification::centred, false);
            }
        }
        g.restoreState();
    }

    void paintRecording (juce::Graphics& g, const Track& track, int y) const
    {
        double start = 0.0;
        if (! track.armed || ! owner.c.session.getRecordingStart (start))
            return;
        const float left = owner.xFor (start), right = owner.xFor (owner.c.playheadSeconds());
        const auto body = juce::Rectangle<float>::leftTopRightBottom (left, (float) y + 2.0f, juce::jmax (left + 1.0f, right), (float) y + kTrackHeight - 3.0f);
        g.setColour (Colours::record.withAlpha (0.34f));
        g.fillRoundedRectangle (body, 8.0f);

        const auto& wave = owner.c.session.getLiveWaveform (track.id);
        const float step = (float) (Session::kLiveInterval * owner.c.view.pixelsPerSecond);
        g.setColour (Colours::record.brighter (0.3f));
        for (size_t i = 0; i < wave.size(); ++i)
        {
            const float x = left + (float) i * step;
            if (x + step < 0.0f || x > (float) getWidth())
                continue;
            const float height = juce::jmax (1.0f, juce::jmin (1.0f, wave[i]) * (kTrackHeight - 12.0f));
            g.fillRect (x, body.getCentreY() - height * 0.5f, juce::jmax (1.0f, step), height);
        }
    }

    void paintHint (juce::Graphics& g) const
    {
        if (owner.c.session.isRecording() || owner.dropTrack >= 0)
            return;
        auto area = getLocalBounds().withTrimmedTop (owner.getContentHeight());
        area = area.withSizeKeepingCentre (juce::jmin (460, area.getWidth() - 20), 70);
        g.setColour (Colours::muted);
        g.setFont (font (18.0f, Weight::medium));
        g.drawText ("Drop audio here, or arm a track and press R to record", area.removeFromTop (28), juce::Justification::centred);
        g.setColour (Colours::faint);
        g.setFont (font (15.0f));
        g.drawText ("Double-click a track to write notes. Drag in a Kiln instrument to play.", area.removeFromTop (22), juce::Justification::centred);
    }

    Timeline& owner;
    int hovered = 0, down = 0;
    Hit drag;
    bool dragStarted = false, sideways = false;
    double grabbed = 0.0, snappedTo = -1.0;
    std::optional<Project> preview;
    std::function<void (Project&)> wanted;
    juce::Rectangle<int> band;                   // drawn around clips to select them
    std::set<int> bandBefore;
    struct Held { int trackId = 0; Control control; int index = -1; } held_;    // the point of automation under the mouse button
};

//==============================================================================
/** Its own small component, so moving it doesn't redraw the whole timeline. */
class Timeline::Playhead : public juce::Component
{
public:
    static constexpr int kWidth = 13;

    Playhead()    { setInterceptsMouseClicks (false, false); }

    void setRecording (bool now)
    {
        if (std::exchange (recording, now) != now)
            repaint();
    }

    void paint (juce::Graphics& g) override
    {
        const auto colour = recording ? Colours::record : accent();
        const float x = (float) (kWidth / 2) + 0.5f;
        g.setGradientFill (juce::ColourGradient (colour.withAlpha (0.38f), x, 0.0f, colour.withAlpha (0.0f), x + 6.0f, 0.0f, false));
        g.fillRect (x, 46.0f, 6.0f, (float) getHeight() - 46.0f);
        g.setGradientFill (juce::ColourGradient (colour.withAlpha (0.38f), x, 0.0f, colour.withAlpha (0.0f), x - 6.0f, 0.0f, false));
        g.fillRect (x - 6.0f, 46.0f, 6.0f, (float) getHeight() - 46.0f);
        g.setColour (juce::Colours::white);
        g.fillRect (kWidth / 2, 46, 1, getHeight() - 46);
        glass::drawLight (g, { x, 42.0f }, 11.0f, colour, 1.0f);
    }

private:
    bool recording = false;
};

//==============================================================================
Timeline::Timeline (Context context)
    : c (context), ruler (std::make_unique<Ruler> (*this)), lanes (std::make_unique<Lanes> (*this)), playhead (std::make_unique<Playhead>())
{
    addAndMakeVisible (*ruler);
    addAndMakeVisible (*lanes);
    addAndMakeVisible (headerArea);
    addAndMakeVisible (horizontal);
    addAndMakeVisible (vertical);
    addChildComponent (*playhead);

    c.view.wheelTimeline = [this] (int x, const juce::ModifierKeys& mods, const juce::MouseWheelDetails& wheel) { moveBy (x, mods, wheel); };
    addButton.onClick = [this] { addTrack(); };
    addButton.setTooltip (keys ("Add an empty track (Ctrl+T)"));
    groupButton.onClick = [this] { addGroupTrack(); };
    groupButton.setTooltip (keys ("Add a group, for tracks to play into or share an effect on (Ctrl+G)"));
    for (auto* button : { &addButton, &groupButton })
        headerArea.addAndMakeVisible (button);
    horizontal.setAutoHide (false);
    horizontal.addListener (this);
    vertical.addListener (this);

    keepKeyboardFree (*this);
    c.session.addChangeListener (this);
    c.view.addChangeListener (this);
    c.devices.addChangeListener (this);
    changeListenerCallback (nullptr);
    startTimerHz (60);
}

Timeline::~Timeline()
{
    c.devices.removeChangeListener (this);
    c.view.removeChangeListener (this);
    c.session.removeChangeListener (this);
}

void Timeline::changeListenerCallback (juce::ChangeBroadcaster*)
{
    const auto& tracks = c.session.getProject().tracks;
    bool same = tracks.size() == headers.size();
    for (size_t i = 0; same && i < tracks.size(); ++i)
        same = headers[i]->trackId == tracks[i].id;
    if (! same)
    {
        headers.clear();
        for (const auto& track : tracks)
        {
            headers.push_back (std::make_unique<TrackHeader> (c, track.id));
            headerArea.addAndMakeVisible (*headers.back());
        }
    }

    layOutRows();
    same = true;
    size_t lane = 0;
    for (const auto& row : rows)
        if (row.isLane)
        {
            same = same && lane < laneHeaders.size() && laneHeaders[lane]->trackId == row.trackId && laneHeaders[lane]->control == row.control;
            ++lane;
        }
    if (! same || lane != laneHeaders.size())
    {
        laneHeaders.clear();
        for (const auto& row : rows)
            if (row.isLane)
            {
                laneHeaders.push_back (std::make_unique<LaneHeader> (c, row.trackId, row.control));
                headerArea.addAndMakeVisible (*laneHeaders.back());
            }
    }
    if (masterHeader == nullptr)
    {
        masterHeader = std::make_unique<MasterHeader> (c);
        headerArea.addChildComponent (*masterHeader);
    }
    for (auto& header : laneHeaders)
        header->refresh();

    auto inputs = getChannelNames (c, true);
    for (int i = 0; i < inputs.size(); ++i)
        inputs.set (i, juce::String (i + 1) + ": " + inputs[i]);
    for (auto& header : headers)
        header->refresh (inputs);

    std::erase_if (c.view.selectedClips, [this] (int id) { return c.session.getProject().findClip (id) == nullptr; });
    if (c.view.selectedClip != 0 && ! c.view.selectedClips.contains (c.view.selectedClip))
        c.view.selectedClip = c.view.selectedClips.empty() ? 0 : *c.view.selectedClips.begin();
    if (c.view.selectedTrack != 0 && c.session.getProject().findChain (c.view.selectedTrack) == nullptr)
        c.view.selectedTrack = 0;

    updateScrollBars();
    resized();
    ruler->repaint();
    lanes->repaint();
}

void Timeline::timerCallback()
{
    if (! isShowing())
        return;

    const bool recording = c.session.isRecording();
    playhead->setRecording (recording);

    // Turn the page when the playhead runs off the right-hand side.
    if (c.engine.isPlaying() && ! isMouseButtonDownAnywhere())
    {
        const float x = xFor (c.playheadSeconds());
        if (x > (float) lanes->getWidth() - 20.0f || x < 0.0f)
            scrollTo (c.playheadSeconds() - 20.0 / c.view.pixelsPerSecond);
    }
    placePlayhead();

    if (++ticks % 2 == 0)
    {
        for (auto& header : headers)
            header->updateMeter();
        for (auto& header : laneHeaders)
            header->tick();
        double start = 0.0;
        if (recording && c.session.getRecordingStart (start))
        {
            const double now = c.playheadSeconds(), before = std::exchange (drawnUpTo, now);
            if (now < before)
                lanes->repaint();   // round the loop again: what's drawn is the last take
            else
            {
                const int left = juce::jmax (0, (int) xFor (before) - 40);
                lanes->repaint (left, 0, (int) xFor (now) + 20 - left, lanes->getHeight());
            }
        }
    }
}

void Timeline::placePlayhead()
{
    const int x = juce::roundToInt (xFor (c.playheadSeconds()));
    playhead->setVisible (x >= 0 && x < lanes->getWidth());
    playhead->setBounds (lanes->getX() + x - Playhead::kWidth / 2, 0, Playhead::kWidth, lanes->getBottom());
}

//==============================================================================
void Timeline::layOutRows()
{
    rows.clear();
    const auto& p = c.session.getProject();
    int y = 0;
    const auto add = [&] (int track, int id, bool isLane, const Control& control, int height)
    {
        rows.push_back ({ y, height, track, id, isLane, control });
        y += height;
    };
    const auto addLanes = [&] (int track, int id, const std::vector<AutoLane>& automation)
    {
        if (c.view.isShowingAutomation (id))
            for (const auto& lane : automation)
                add (track, id, true, lane.control, kLaneHeight);
    };
    for (size_t i = 0; i < p.tracks.size(); ++i)
    {
        add ((int) i, p.tracks[i].id, false, {}, kTrackHeight);
        addLanes ((int) i, p.tracks[i].id, p.tracks[i].automation);
    }
    if (c.view.isShowingAutomation (Project::kMaster) && ! p.masterAutomation.empty())
    {
        add (-1, Project::kMaster, false, {}, kMasterHeight);
        addLanes (-1, Project::kMaster, p.masterAutomation);
    }
}

const Timeline::Row* Timeline::rowAt (int y) const
{
    for (const auto& row : rows)
        if (y + c.view.scrollY >= row.y && y + c.view.scrollY < row.y + row.height)
            return &row;
    return nullptr;
}

int Timeline::trackIndexAt (int y) const
{
    if (y + c.view.scrollY < 0)
        return 0;
    const auto* row = rowAt (y);
    return row != nullptr && row->track >= 0 ? row->track : (int) c.session.getProject().tracks.size();
}

int Timeline::yOfTrack (int index) const
{
    for (const auto& row : rows)
        if (! row.isLane && row.track == index)
            return row.y - c.view.scrollY;
    return getContentHeight() - c.view.scrollY;
}

void Timeline::scrollTo (double seconds)
{
    c.view.scrollSeconds = juce::jmax (0.0, seconds);
    updateScrollBars();
    ruler->repaint();
    lanes->repaint();
    placePlayhead();
}

void Timeline::updateScrollBars()
{
    const auto& p = c.session.getProject();
    const double visible = juce::jmax (1, lanes->getWidth()) / c.view.pixelsPerSecond;
    const double total = juce::jmax (p.getLength() + visible * 0.5, c.view.scrollSeconds + visible, 60.0);
    horizontal.setRangeLimits (0.0, total, juce::dontSendNotification);
    horizontal.setCurrentRange (c.view.scrollSeconds, visible, juce::dontSendNotification);

    const int content = getContentHeight() + 44;   // room for the Add track button
    const int height = juce::jmax (1, lanes->getHeight());
    c.view.scrollY = juce::jlimit (0, juce::jmax (0, content - height), c.view.scrollY);
    vertical.setRangeLimits (0.0, content, juce::dontSendNotification);
    vertical.setCurrentRange (c.view.scrollY, height, juce::dontSendNotification);
}

void Timeline::scrollBarMoved (juce::ScrollBar* bar, double newStart)
{
    if (bar == &horizontal)
        scrollTo (newStart);
    else
    {
        c.view.scrollY = juce::roundToInt (newStart);
        resized();
        lanes->repaint();
    }
}

void Timeline::zoom (double factor, int anchorX)
{
    const double anchor = timeAt (anchorX);
    c.view.pixelsPerSecond = juce::jlimit (0.5, 4000.0, c.view.pixelsPerSecond * factor);
    scrollTo (anchor - anchorX / c.view.pixelsPerSecond);
}

void Timeline::zoomToFit()
{
    const double length = juce::jmax (c.session.getProject().getLength(), 4.0);
    c.view.pixelsPerSecond = juce::jlimit (0.5, 4000.0, lanes->getWidth() / (length * 1.05));
    scrollTo (0.0);
}

void Timeline::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel)
{
    moveBy (juce::jmax (0, e.getEventRelativeTo (lanes.get()).x), e.mods, wheel);
}

void Timeline::moveBy (int x, const juce::ModifierKeys& mods, const juce::MouseWheelDetails& wheel)
{
    if (mods.isCommandDown())
        zoom (std::pow (2.0, wheel.deltaY * 1.5), x);
    else if (mods.isShiftDown() || std::abs (wheel.deltaX) > std::abs (wheel.deltaY))
        scrollTo (c.view.scrollSeconds - (std::abs (wheel.deltaX) > std::abs (wheel.deltaY) ? wheel.deltaX : wheel.deltaY) * 400.0 / c.view.pixelsPerSecond);
    else
        vertical.setCurrentRangeStart (vertical.getCurrentRangeStart() - wheel.deltaY * 240.0);
}

//==============================================================================
void Timeline::addTrack()
{
    if (c.session.isRecording())
        return;
    int id = 0;
    c.session.edit ([&] (Project& p) { id = p.addTrack().id; });
    showTrack (id);
}

void Timeline::addGroupTrack()
{
    if (! c.session.isRecording())
        showTrack (addGroup (c));
}

void Timeline::showTrack (int trackId)
{
    c.view.select (trackId, 0);
    changeListenerCallback (nullptr);
    for (const auto& row : rows)
        if (row.trackId == trackId && ! row.isLane)
        {
            if (row.y < c.view.scrollY)
                c.view.scrollY = row.y;
            else if (row.y + row.height + 44 > c.view.scrollY + lanes->getHeight())
                c.view.scrollY = row.y + row.height + 44 - lanes->getHeight();
        }
    resized();
    lanes->repaint();
}

void Timeline::deleteSelection()
{
    const auto clips = c.view.selectedClips;
    if (! clips.empty() && ! c.session.isRecording())
        c.session.edit ([&] (Project& p) { for (const int id : clips) p.removeClip (id); });
}

void Timeline::splitAtPlayhead()
{
    if (c.session.isRecording())
        return;
    const double time = c.playheadSeconds();
    const auto& p = c.session.getProject();
    auto clips = c.view.selectedClips;
    if (clips.empty())   // nothing picked: whatever is under the playhead on this track
        if (const auto* track = p.findTrack (c.view.selectedTrack))
            for (const auto& clip : track->clips)
                clips.insert (clip.id);
    std::erase_if (clips, [&] (int id)
    {
        const auto* clip = p.findClip (id);
        return clip == nullptr || time <= clip->start + Project::kMinClip || time >= clip->end() - Project::kMinClip;
    });
    if (clips.empty())
        return;
    std::set<int> right;
    c.session.edit ([&] (Project& project) { for (const int id : clips) right.insert (project.splitClip (id, time)); });
    c.view.selectClips (right);
}

void Timeline::duplicateSelection()
{
    if (c.view.selectedClips.empty() || c.session.isRecording())
        return;
    std::set<int> copies;
    c.session.edit ([&] (Project& p)
    {
        struct Copy { int track; Clip clip; };
        std::vector<Copy> clips;
        double start = 1.0e9, end = 0.0;
        for (const auto& track : p.tracks)
            for (const auto& clip : track.clips)
                if (c.view.selectedClips.contains (clip.id))
                {
                    clips.push_back ({ track.id, clip });
                    start = juce::jmin (start, clip.start);
                    end = juce::jmax (end, clip.end());
                }
        for (auto& copy : clips)
        {
            copy.clip.start += end - start;
            copy.clip.id = p.nextId++;
            copies.insert (copy.clip.id);
            p.placeClip (*p.findTrack (copy.track), copy.clip);
        }
    });
    c.view.selectClips (copies);
}

void Timeline::copySelection (bool cut)
{
    const auto& tracks = c.session.getProject().tracks;
    std::vector<Copied> copied;
    for (size_t i = 0; i < tracks.size(); ++i)
        for (const auto& clip : tracks[i].clips)
            if (c.view.selectedClips.contains (clip.id))
                copied.push_back ({ (int) i, clip });
    if (copied.empty())
        return;
    double start = 1.0e9;
    for (const auto& item : copied)
        start = juce::jmin (start, item.clip.start);
    const int top = copied.front().track;
    for (auto& item : copied)
    {
        item.track -= top;
        item.clip.start -= start;
    }
    clipboard = std::move (copied);
    c.view.selectedTrack = tracks[(size_t) top].id;    // so it's pasted back on the same tracks, unless another is picked
    c.view.sendChangeMessage();
    if (cut)
        deleteSelection();
}

void Timeline::paste()
{
    if (clipboard.empty() || c.session.isRecording())
        return;
    const double time = c.playheadSeconds();
    std::set<int> pasted;
    c.session.edit ([&] (Project& p)
    {
        const auto found = std::find_if (p.tracks.begin(), p.tracks.end(), [this] (const Track& t) { return t.id == c.view.selectedTrack; });
        size_t first = found != p.tracks.end() ? (size_t) (found - p.tracks.begin()) : 0;
        std::map<int, int> places;   // from the copied track to the one it goes on, stepping over groups
        for (const auto& item : clipboard)
        {
            if (! places.contains (item.track))
            {
                size_t at = places.empty() ? first : (size_t) places.rbegin()->second + 1;
                while (at < p.tracks.size() && p.tracks[at].isGroup)
                    ++at;
                if (at >= p.tracks.size())
                {
                    p.addTrack();
                    at = p.tracks.size() - 1;
                }
                places[item.track] = (int) at;
            }
            auto clip = item.clip;
            clip.id = p.nextId++;
            clip.start += time;
            pasted.insert (clip.id);
            p.placeClip (p.tracks[(size_t) places[item.track]], std::move (clip));
        }
    });
    c.view.selectClips (pasted);
}

void Timeline::selectAll()
{
    std::set<int> clips;
    for (const auto& track : c.session.getProject().tracks)
        for (const auto& clip : track.clips)
            clips.insert (clip.id);
    c.view.selectClips (std::move (clips));
}

void Timeline::addMarkerAtPlayhead()
{
    c.session.edit ([time = c.playheadSeconds()] (Project& p) { p.addMarker (time); });
}

void Timeline::jumpToMarker (int direction)
{
    if (c.session.isRecording())
        return;
    const double now = c.playheadSeconds();
    double to = direction < 0 ? 0.0 : now;
    for (const auto& marker : c.session.getProject().markers)
    {
        if (direction > 0 && marker.time > now + 0.01)
        {
            to = marker.time;
            break;
        }
        // While playing, going back twice gets past the one just passed.
        if (direction < 0 && marker.time < now - (c.engine.isPlaying() ? 0.5 : 0.01))
            to = marker.time;
    }
    c.engine.seek ((juce::int64) std::llround (to * c.engine.getSampleRate()));
    if (const float x = xFor (to); x < 0.0f || x > (float) lanes->getWidth())
        scrollTo (to - 40.0 / c.view.pixelsPerSecond);
}

//==============================================================================
bool Timeline::isInterestedInFileDrag (const juce::StringArray& files)
{
    for (const auto& path : files)
        if (c.session.getPool().canRead (juce::File (path)))
            return true;
    return false;
}

void Timeline::showDrop (juce::Point<int> position)
{
    const auto local = position - lanes->getPosition();
    dropTime = c.view.snap (timeAt (juce::jmax (0, local.x)), c.session.getProject());
    dropTrack = juce::jlimit (0, (int) c.session.getProject().tracks.size(), trackIndexAt (juce::jmax (0, local.y)));
    if (const auto& tracks = c.session.getProject().tracks; dropTrack < (int) tracks.size() && tracks[(size_t) dropTrack].isGroup && ! droppingMachine)
        dropTrack = (int) tracks.size();   // clips don't go on groups
    lanes->repaint();
}

void Timeline::hideDrop()
{
    dropTrack = dropGap = -1;
    lanes->repaint();
    repaint();
}

void Timeline::drop (const juce::Array<juce::File>& files, juce::Point<int> position)
{
    showDrop (position);
    const auto& tracks = c.session.getProject().tracks;
    const int trackId = juce::isPositiveAndBelow (dropTrack, (int) tracks.size()) ? tracks[(size_t) dropTrack].id : 0;
    if (! c.session.isRecording())
        c.session.importFiles (files, trackId, dropTime);
    hideDrop();
}

void Timeline::filesDropped (const juce::StringArray& paths, int x, int y)
{
    juce::Array<juce::File> files;
    for (const auto& path : paths)
        if (juce::File file (path); c.session.getPool().canRead (file))
            files.add (file);
    drop (files, { x, y });
}

bool Timeline::isInterestedInDragSource (const SourceDetails& details)
{
    return details.description == Browser::kDragId || details.description.toString().startsWith (kTrackDragId) || details.description.toString().startsWith (Rack::kAddId);
}

void Timeline::itemDragMove (const SourceDetails& details)
{
    if (details.description.toString().startsWith (kTrackDragId))
    {
        const int y = details.localPosition.y - lanes->getY(), count = (int) c.session.getProject().tracks.size();
        dropGap = juce::jlimit (0, count, trackIndexAt (y));
        if (dropGap < count && y > yOfTrack (dropGap) + kTrackHeight / 2)
            ++dropGap;
        repaint();
        return;
    }
    droppingMachine = details.description != Browser::kDragId;
    showDrop (details.localPosition);
    if (droppingMachine)
        dropTime = c.view.scrollSeconds;   // a machine goes on the whole track
}

void Timeline::itemDropped (const SourceDetails& details)
{
    if (const auto text = details.description.toString(); text.startsWith (kTrackDragId))
    {
        itemDragMove (details);
        const int id = text.fromFirstOccurrenceOf (":", false, false).getIntValue(), gap = dropGap;
        hideDrop();
        const auto& tracks = c.session.getProject().tracks;
        const auto found = std::find_if (tracks.begin(), tracks.end(), [id] (const Track& t) { return t.id == id; });
        const int from = (int) (found - tracks.begin());
        if (found == tracks.end() || gap == from || gap == from + 1 || c.session.isRecording())
            return;
        c.session.edit ([&] (Project& p)
        {
            auto track = std::move (p.tracks[(size_t) from]);
            p.tracks.erase (p.tracks.begin() + from);
            p.tracks.insert (p.tracks.begin() + (gap > from ? gap - 1 : gap), std::move (track));
        });
        return;
    }
    droppingMachine = details.description != Browser::kDragId;
    if (const auto text = details.description.toString(); text.startsWith (Rack::kAddId))
    {
        showDrop (details.localPosition);
        const auto type = text.fromFirstOccurrenceOf (":", false, false);
        const auto* info = findDevice (type);
        const auto& tracks = c.session.getProject().tracks;
        int trackId = juce::isPositiveAndBelow (dropTrack, (int) tracks.size()) ? tracks[(size_t) dropTrack].id : 0;
        hideDrop();
        if (info == nullptr || c.session.isRecording())
            return;
        if (const auto* track = c.session.getProject().findTrack (trackId); track != nullptr && track->isGroup && info->kind != DeviceKind::effect)
            trackId = 0;   // no notes reach a group
        int added = 0;
        c.session.edit ([&] (Project& p)
        {
            if (trackId == 0)
                trackId = p.addTrack (info->kind == DeviceKind::instrument ? info->name : juce::String()).id;
            added = p.addDevice (trackId, type);
        });
        if (added == 0)
            c.session.onMessage ("That's the most one track can hold: " + juce::String (Project::kMaxDevices) + " machines.");
        c.view.select (trackId, 0);
        return;
    }

    if (auto* browser = details.sourceComponent != nullptr ? details.sourceComponent->findParentComponentOfClass<Browser>() : nullptr)
        drop (browser->getSelectedFiles(), details.localPosition);
    else
        hideDrop();
}

//==============================================================================
void Timeline::paint (juce::Graphics& g)
{
    g.setColour (Colours::text);
    g.setFont (font (16.0f, Weight::semibold));
    g.drawText ("Tracks", 14, 0, 120, kRulerHeight, juce::Justification::centredLeft);
    g.setColour (Colours::line);
    g.fillRect (0, kRulerHeight - 1, kHeaderWidth, 1);
}

void Timeline::paintOverChildren (juce::Graphics& g)
{
    if (dropGap < 0)
        return;
    g.setColour (Colours::text);
    g.fillRect (0, lanes->getY() + yOfTrack (dropGap) - 1, getWidth(), 2);
}

void Timeline::resized()
{
    auto area = getLocalBounds();
    auto top = area.removeFromTop (kRulerHeight);
    auto bottom = area.removeFromBottom (12);
    vertical.setBounds (area.removeFromRight (12));
    headerArea.setBounds (area.removeFromLeft (kHeaderWidth));
    lanes->setBounds (area);
    ruler->setBounds (top.withLeft (kHeaderWidth).withTrimmedRight (12));
    horizontal.setBounds (bottom.withLeft (kHeaderWidth).withTrimmedRight (12));

    updateScrollBars();
    size_t lane = 0;
    bool master = false;
    for (const auto& row : rows)
    {
        const juce::Rectangle<int> place (0, row.y - c.view.scrollY, kHeaderWidth, row.height);
        if (row.isLane && lane < laneHeaders.size())
            laneHeaders[lane++]->setBounds (place);
        else if (! row.isLane && row.track < 0 && masterHeader != nullptr)
        {
            masterHeader->setBounds (place);
            master = true;
        }
        else if (! row.isLane && row.track < (int) headers.size())
            headers[(size_t) row.track]->setBounds (place);
    }
    if (masterHeader != nullptr)
        masterHeader->setVisible (master);
    auto buttons = juce::Rectangle<int> (12, getContentHeight() - c.view.scrollY + 10, kHeaderWidth - 24, 26);
    addButton.setBounds (buttons.removeFromLeft (buttons.getWidth() / 2 - 3));
    groupButton.setBounds (buttons.withTrimmedLeft (6));
    placePlayhead();
}

} // namespace root
