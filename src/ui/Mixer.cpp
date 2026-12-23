#include "Mixer.h"
#include "Controls.h"

namespace root
{

static constexpr int kStripWidth = 92, kMasterWidth = 112, kLoudnessWidth = 176;

/** A quiet little button in a channel strip: what's in it, or an invitation when it's empty. */
class StripButton : public juce::Button
{
public:
    explicit StripButton (const juce::String& tooltip) : Button (tooltip)    { setTooltip (tooltip); }
    void show (const juce::String& newText, juce::Colour newColour)
    {
        if (std::exchange (text, newText) != newText || std::exchange (colour, newColour) != newColour)
            repaint();
    }
    void paintButton (juce::Graphics& g, bool over, bool) override
    {
        glass::draw (g, getLocalBounds().toFloat().reduced (0.5f), 9.0f, glass::Piece::pill, juce::Colours::white, over ? 0.18f : 0.05f);
        g.setColour (over && colour == Colours::faint ? Colours::muted : colour);
        g.setFont (font (13.0f, Weight::medium));
        g.drawText (text, getLocalBounds().reduced (4, 0), juce::Justification::centred, true);
    }

private:
    juce::String text;
    juce::Colour colour = Colours::faint;
};

//==============================================================================
/** How much of a track goes to each group, opened from its channel strip. */
class SendsPanel : public juce::Component, private juce::ChangeListener, private juce::Timer
{
public:
    SendsPanel (Context context, int track) : c (context), trackId (track)
    {
        newGroup.onClick = [this]
        {
            addGroup (c, [id = trackId] (Project& p, int group) { if (auto* t = p.findTrack (id)) t->sends.push_back ({ group }); });
        };
        addAndMakeVisible (newGroup);
        c.session.addChangeListener (this);
        changeListenerCallback (nullptr);
        startTimerHz (30);
    }
    ~SendsPanel() override    { c.session.removeChangeListener (this); }

    void paint (juce::Graphics& g) override
    {
        g.setColour (Colours::text);
        g.setFont (font (15.0f, Weight::semibold));
        const auto* track = c.session.getProject().findTrack (trackId);
        g.drawText ("Also send " + (track != nullptr ? track->name : juce::String()) + " to", 10, 6, getWidth() - 20, 22, juce::Justification::centredLeft, true);
        if (rows.empty())
        {
            g.setColour (Colours::muted);
            g.setFont (font (14.0f));
            g.drawFittedText ("A group can carry a shared echo or room. Make one, put the machine on it, then turn up its send here.", 10, 30, getWidth() - 20, 40, juce::Justification::topLeft, 3);
        }
    }

    void resized() override
    {
        int y = 32;
        for (auto& row : rows)
        {
            row->on.setBounds (10, y, 116, 24);
            row->level.setBounds (130, y, 130, 24);
            row->value.setBounds (262, y, 62, 24);
            row->before.setBounds (326, y, 92, 24);
            y += 30;
        }
        newGroup.setBounds (10, getHeight() - 36, 110, 26);
    }

private:
    struct Row
    {
        int group = 0;
        juce::ToggleButton on;
        MenuSlider level;
        juce::Label value;
        juce::ToggleButton before { "Before fader" };
    };

    void changeListenerCallback (juce::ChangeBroadcaster*) override
    {
        const auto& p = c.session.getProject();
        const auto* track = p.findTrack (trackId);
        if (track == nullptr)
            return;
        std::vector<int> groups;
        for (const auto& t : p.tracks)
            if (t.isGroup && (track->findSend (t.id) != nullptr || p.canRoute (trackId, t.id)))
                groups.push_back (t.id);
        bool same = groups.size() == rows.size();
        for (size_t i = 0; same && i < groups.size(); ++i)
            same = rows[i]->group == groups[i];
        if (! same)
        {
            rows.clear();
            for (const int group : groups)
            {
                auto row = std::make_unique<Row>();
                row->group = group;
                row->on.onClick = [this, group, r = row.get()]
                {
                    c.session.edit ([&, on = r->on.getToggleState()] (Project& project)
                    {
                        if (auto* t = project.findTrack (trackId))
                        {
                            std::erase_if (t->sends, [group] (const Send& send) { return send.target == group; });
                            if (on)
                                t->sends.push_back ({ group });
                        }
                    });
                };
                row->before.setTooltip ("Send it at the same level wherever the fader is");
                row->before.onClick = [this, group, r = row.get()]
                {
                    c.session.edit ([&, on = r->before.getToggleState()] (Project& project)
                    {
                        if (auto* t = project.findTrack (trackId))
                            if (auto* send = t->findSend (group))
                                send->beforeFader = on;
                    });
                };
                row->level.setSliderStyle (juce::Slider::LinearHorizontal);
                row->level.setTextBoxStyle (juce::Slider::NoTextBox, true, 0, 0);
                row->level.setRange (-60.0, 6.0, 0.1);
                row->level.setSkewFactorFromMidPoint (-12.0);
                row->level.setDoubleClickReturnValue (true, -12.0);
                row->level.setTitle ("Send level");
                connectSlider (c, row->level, [this] { return trackId; }, Control::send (group));
                row->value.setFont (font (13.5f));
                row->value.setJustificationType (juce::Justification::centredRight);
                for (auto* child : std::initializer_list<juce::Component*> { &row->on, &row->level, &row->value, &row->before })
                    addAndMakeVisible (child);
                rows.push_back (std::move (row));
            }
            keepKeyboardFree (*this);
            setSize (428, juce::jmax (32 + 30 * (int) rows.size(), 74) + 42);
            resized();
        }
        for (auto& row : rows)
        {
            const auto* send = track->findSend (row->group);
            row->on.setButtonText (p.findTrack (row->group)->name);
            row->on.setToggleState (send != nullptr, juce::dontSendNotification);
            row->level.setEnabled (send != nullptr);
            row->before.setEnabled (send != nullptr);
            row->before.setToggleState (send != nullptr && send->beforeFader, juce::dontSendNotification);
        }
        timerCallback();
    }

    void timerCallback() override
    {
        const auto* track = c.session.getProject().findTrack (trackId);
        for (auto& row : rows)
        {
            const auto control = Control::send (row->group);
            const bool on = track != nullptr && track->findSend (row->group) != nullptr;
            const float now = c.session.getControlNow (trackId, control);
            if (! row->level.isMouseButtonDown())
                row->level.setValue (juce::jmax (-60.0f, now), juce::dontSendNotification);
            row->value.setText (on ? c.session.getProject().getControlText (control, now) : juce::String(), juce::dontSendNotification);
        }
    }

    Context c;
    const int trackId;
    std::vector<std::unique_ptr<Row>> rows;
    juce::TextButton newGroup { "New group" };
};

/** One channel of the mixer. Track id 0 is the master. */
class ChannelStrip : public juce::Component
{
public:
    ChannelStrip (Context context, int track) : trackId (track), c (context), meter (true)
    {
        fader.setSliderStyle (juce::Slider::LinearVertical);
        fader.setRange (-60.0, 6.0, 0.1);
        fader.setSkewFactorFromMidPoint (-12.0);
        fader.setDoubleClickReturnValue (true, 0.0);
        fader.setTextBoxStyle (juce::Slider::NoTextBox, true, 0, 0);
        fader.setTitle ("Volume");
        addAndMakeVisible (fader);
        connectSlider (c, fader, [this] { return chainId(); }, Control::volume());

        level.setFont (font (14.0f, Weight::medium));
        level.setJustificationType (juce::Justification::centred);
        addAndMakeVisible (level);
        addAndMakeVisible (meter);

        chain.onClick = [this]
        {
            c.view.select (chainId(), 0);
            c.view.openDock (ViewState::kKiln);
        };
        addAndMakeVisible (chain);
        lines.setTooltip ("Automation: show or hide how this channel moves along the song");
        lines.setClickingTogglesState (false);
        lines.onClick = [this] { toggleAutomation (c, chainId()); };
        addAndMakeVisible (lines);

        if (trackId == 0)
            return;

        sends.onClick = [this]
        {
            juce::CallOutBox::launchAsynchronously (std::make_unique<SendsPanel> (c, trackId), sends.getScreenBounds(), nullptr);
        };
        output.onClick = [this]
        {
            makeOutputMenu (c, trackId).showMenuAsync (juce::PopupMenu::Options().withTargetComponent (output).withDeletionCheck (*this));
        };
        addAndMakeVisible (sends);
        addAndMakeVisible (output);

        pan.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        pan.setRange (-1.0, 1.0, 0.01);
        pan.setDoubleClickReturnValue (true, 0.0);
        pan.setTextBoxStyle (juce::Slider::NoTextBox, true, 0, 0);
        pan.setPopupDisplayEnabled (true, true, nullptr);
        pan.setTitle ("Pan");
        pan.textFromValueFunction = [] (double value)
        {
            const int amount = juce::roundToInt (std::abs (value) * 100.0);
            return amount == 0 ? juce::String ("Centre") : juce::String (amount) + (value < 0.0 ? " left" : " right");
        };
        addAndMakeVisible (pan);
        connectSlider (c, pan, [this] { return trackId; }, Control::pan());

        const auto hook = [this] (LetterButton& button, bool Track::* field)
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
    }

    void refresh()
    {
        const auto& p = c.session.getProject();
        const auto* track = p.findTrack (trackId);
        if (const auto* devices = p.findChain (chainId()))
        {
            const auto count = (int) devices->size();
            chain.show (count > 0 ? juce::String (count) + (count == 1 ? " machine" : " machines") : "+ Machine", count > 0 ? accent() : Colours::faint);
        }
        const auto* automation = p.findAutomation (chainId());
        lines.setToggleState (automation != nullptr && ! automation->empty() && c.view.isShowingAutomation (chainId()), juce::dontSendNotification);
        lines.setHint (automation != nullptr && ! automation->empty());
        if (track != nullptr)
        {
            const auto sendCount = track->sends.size();
            sends.show (sendCount == 0 ? "+ Send" : sendCount == 1 ? "1 send" : juce::String (sendCount) + " sends", sendCount > 0 ? Colours::text : Colours::faint);
            const auto* group = p.findTrack (track->output);
            output.show ("to " + getOutputName (p, *track), group != nullptr ? juce::Colour (group->colour).brighter (0.6f) : Colours::muted);
            arm.setVisible (! track->isGroup);
            pan.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (track->colour));
            meter.setColour (juce::Colour (track->colour));
            arm.setToggleState (track->armed, juce::dontSendNotification);
            arm.setEnabled (! c.session.isRecording());
            mute.setToggleState (track->mute, juce::dontSendNotification);
            solo.setToggleState (track->solo, juce::dontSendNotification);
        }
        followAutomation();
        repaint();
    }

    /** Faders and pans move by themselves where they've been told to. */
    void followAutomation()
    {
        const float db = c.session.getControlNow (chainId(), Control::volume());
        if (! fader.isMouseButtonDown())
            fader.setValue (juce::jmax (-60.0f, db), juce::dontSendNotification);
        level.setText (formatDb (db), juce::dontSendNotification);
        if (trackId != 0 && ! pan.isMouseButtonDown())
            pan.setValue (c.session.getControlNow (trackId, Control::pan()), juce::dontSendNotification);
    }

    void updateMeter()
    {
        followAutomation();
        const auto levels = trackId == 0 ? c.session.getMasterLevels() : c.session.getLevels (trackId);
        meter.update (levels.left, levels.right);
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        c.view.select (chainId(), 0);
        if (! e.mods.isPopupMenu())
            return;
        juce::PopupMenu menu;
        menu.addSubMenu ("Automate", makeAutomationMenu (c, chainId()));
        menu.addItem ("Add a group    Ctrl+G", ! c.session.isRecording(), false, [this] { c.view.select (addGroup (c), 0); });
        menu.showMenuAsync (juce::PopupMenu::Options().withMousePosition().withDeletionCheck (*this));
    }

    void paint (juce::Graphics& g) override
    {
        const auto* track = c.session.getProject().findTrack (trackId);
        const bool selected = c.view.selectedTrack == chainId();
        glass::draw (g, getLocalBounds().toFloat().reduced (2.0f), 14.0f, glass::Piece::card, juce::Colours::white, selected ? 0.13f : 0.035f);
        auto top = getLocalBounds().removeFromTop (32).withTrimmedTop (7);
        if (track != nullptr)
            glass::drawLight (g, { (float) getWidth() * 0.5f, 7.0f }, 6.0f, juce::Colour (track->colour), track->mute ? 0.15f : 1.0f);
        g.setColour (Colours::text);
        g.setFont (font (14.0f, Weight::medium));
        g.drawText (track != nullptr ? track->name : "Master", top.reduced (6, 0), juce::Justification::centred, true);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (10, 5);
        area.removeFromTop (28);
        chain.setBounds (area.removeFromTop (19));
        area.removeFromTop (3);
        if (trackId != 0)
        {
            sends.setBounds (area.removeFromTop (19));
            area.removeFromTop (4);
            auto buttons = area.removeFromTop (22);
            const int width = (buttons.getWidth() - 6) / 3;
            for (auto* button : { &arm, &mute, &solo })
            {
                button->setBounds (buttons.removeFromLeft (width));
                buttons.removeFromLeft (3);
            }
            area.removeFromTop (3);
            area.removeFromBottom (3);
            output.setBounds (area.removeFromBottom (19));
            auto row = area.removeFromTop (38);
            pan.setBounds (row.withSizeKeepingCentre (38, 38));
            lines.setBounds (row.removeFromRight (18).withSizeKeepingCentre (18, 18));
        }
        level.setBounds (area.removeFromBottom (22));
        if (trackId == 0)
            lines.setBounds (level.getBounds().removeFromRight (18).withSizeKeepingCentre (18, 18));
        area.removeFromTop (3);
        meter.setBounds (area.removeFromRight (trackId == 0 ? 26 : 18));
        fader.setBounds (area);
    }

    const int trackId;

private:
    int chainId() const    { return trackId == 0 ? Project::kMaster : trackId; }

    Context c;
    StripButton chain { "Open this channel's machines" }, sends { "Send some of this track to a group, for a shared echo or room" }, output { "Where this track plays into" };
    MenuSlider fader, pan;
    juce::Label level;
    Meter meter;
    LetterButton arm { "R", "Arm for recording", Colours::record }, mute { "M", "Mute", Colours::mute }, solo { "S", "Solo", Colours::solo };
    LetterButton lines { "A", "Automation", Colours::listen };
};

//==============================================================================
/** How loud the song is, measured the way streaming services do it. */
class LoudnessPanel : public juce::Component, public juce::SettableTooltipClient
{
public:
    explicit LoudnessPanel (Context context) : c (context)
    {
        setTooltip ("Starts again each time you press Play. Play the whole song to see its loudness");
    }

    void update()
    {
        const auto& loudness = c.session.getLoudness();
        const std::array<float, 4> next { loudness.getMomentary(), loudness.getShortTerm(), loudness.getIntegrated(), loudness.getTruePeak() };
        if (next != shown)
        {
            shown = next;
            repaint();
        }
    }

    void paint (juce::Graphics& g) override
    {
        auto area = getLocalBounds().reduced (14, 0);
        g.setColour (Colours::text);
        g.setFont (font (14.0f, Weight::medium));
        g.drawText ("Loudness", area.removeFromTop (28), juce::Justification::centredLeft, false);

        const auto text = [] (float value, const char* unit) { return value <= -69.9f ? juce::String ("-") : juce::String (value, 1) + unit; };
        g.setFont (font (34.0f, Weight::semibold));
        g.setColour (shown[2] <= -69.9f ? Colours::faint : Colours::text);
        g.drawText (text (shown[2], ""), area.removeFromTop (38), juce::Justification::centredLeft, false);
        g.setFont (font (13.0f));
        g.setColour (Colours::muted);
        g.drawText ("LUFS, the song so far", area.removeFromTop (17), juce::Justification::centredLeft, false);
        area.removeFromTop (12);

        // The last three seconds, with a mark where streaming services play things at.
        const auto place = [] (float lufs) { return juce::jlimit (0.0f, 1.0f, (lufs + 36.0f) / 33.0f); };
        const auto bar = area.removeFromTop (10).toFloat();
        glass::draw (g, bar, 5.0f, glass::Piece::tube);
        g.setColour (shown[1] > -8.0f ? Colours::mute : accent());
        if (const float width = (bar.getWidth() - 3.0f) * place (shown[1]); width > 1.0f)
            g.fillRoundedRectangle (bar.reduced (1.5f).withWidth (width), 3.5f);
        const float target = bar.getX() + bar.getWidth() * place (-14.0f);
        g.setColour (Colours::text);
        g.fillRect (target, bar.getY() - 3.0f, 1.5f, bar.getHeight() + 6.0f);
        g.setFont (font (12.5f));
        g.setColour (Colours::faint);
        g.drawText ("-14 streaming", juce::Rectangle<float> (90.0f, 15.0f).withCentre ({ target, bar.getBottom() + 12.0f }), juce::Justification::centred, false);
        area.removeFromTop (28);

        const auto line = [&] (const char* name, const juce::String& value, juce::Colour colour)
        {
            if (area.getHeight() < 19)
                return;
            const auto row = area.removeFromTop (20);
            g.setFont (font (13.5f));
            g.setColour (Colours::muted);
            g.drawText (name, row, juce::Justification::centredLeft, false);
            g.setColour (colour);
            g.setFont (font (13.5f, Weight::medium));
            g.drawText (value, row, juce::Justification::centredRight, false);
        };
        line ("True peak", text (shown[3], " dB"), shown[3] > -1.0f ? Colours::mute : Colours::text);
        line ("Last 3 seconds", text (shown[1], ""), Colours::text);
        line ("Right now", text (shown[0], ""), Colours::text);
    }

private:
    Context c;
    std::array<float, 4> shown { -70.0f, -70.0f, -70.0f, -70.0f };
};

//==============================================================================
Mixer::Mixer (Context context) : c (context)
{
    viewport.setViewedComponent (&content, false);
    viewport.setScrollBarsShown (false, true);
    viewport.setScrollBarThickness (9);
    addAndMakeVisible (viewport);
    master = std::make_unique<ChannelStrip> (c, 0);
    addAndMakeVisible (*master);
    loudness = std::make_unique<LoudnessPanel> (c);
    addAndMakeVisible (*loudness);
    addChildComponent (spectrum);
    c.session.addChangeListener (this);
    c.view.addChangeListener (this);
    changeListenerCallback (nullptr);
    startTimerHz (30);
}

Mixer::~Mixer()
{
    c.view.removeChangeListener (this);
    c.session.removeChangeListener (this);
}

void Mixer::changeListenerCallback (juce::ChangeBroadcaster*)
{
    const auto& tracks = c.session.getProject().tracks;
    bool same = tracks.size() == strips.size();
    for (size_t i = 0; same && i < tracks.size(); ++i)
        same = strips[i]->trackId == tracks[i].id;

    if (! same)
    {
        strips.clear();
        for (const auto& track : tracks)
        {
            strips.push_back (std::make_unique<ChannelStrip> (c, track.id));
            content.addAndMakeVisible (*strips.back());
        }
        resized();
        keepKeyboardFree (*this);
    }
    for (auto& strip : strips)
        strip->refresh();
    master->refresh();
}

void Mixer::timerCallback()
{
    if (! isShowing())
        return;
    for (auto& strip : strips)
        strip->updateMeter();
    master->updateMeter();
    loudness->update();
}

void Mixer::paint (juce::Graphics&) {}

void Mixer::resized()
{
    auto area = getLocalBounds();
    master->setBounds (area.removeFromRight (kMasterWidth));
    loudness->setBounds (area.removeFromRight (kLoudnessWidth));
    area.removeFromRight (2);
    const int width = (int) strips.size() * kStripWidth;
    // The frequencies of the whole mix, where the channels leave room.
    const int spare = area.getWidth() - width - 12;
    spectrum.setVisible (spare > 220);
    if (spectrum.isVisible())
        spectrum.setBounds (area.removeFromRight (juce::jmin (spare, 560)).reduced (4, 2));
    viewport.setBounds (area);
    const int height = area.getHeight() - (width > area.getWidth() ? viewport.getScrollBarThickness() : 0);
    content.setSize (juce::jmax (1, width), juce::jmax (1, height));
    for (size_t i = 0; i < strips.size(); ++i)
        strips[i]->setBounds ((int) i * kStripWidth, 0, kStripWidth, height);
    if (onLayout)
        onLayout();
}

} // namespace root
