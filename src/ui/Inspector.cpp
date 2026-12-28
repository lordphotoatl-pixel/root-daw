#include "Inspector.h"
#include "Routing.h"
#include "Rack.h"

namespace root
{

/** One machine of the chain: its light turns it on and off, its name opens it. */
class Inspector::DeviceRow : public juce::Component, public juce::SettableTooltipClient, public KeyTarget
{
public:
    DeviceRow (Context context, const DeviceState& state, const DeviceInfo& deviceInfo) : deviceId (state.id), info (deviceInfo), c (context)
    {
        setTooltip (info.blurb);
        setMouseCursor (juce::MouseCursor::PointingHandCursor);
    }
    void refresh (const DeviceState& state)
    {
        if (std::exchange (on, ! state.bypass) == state.bypass)
            repaint();
    }
    void tick()
    {
        const float now = juce::jlimit (0.0f, 1.0f, (juce::Decibels::gainToDecibels (c.getDevicePeak (deviceId), -54.0f) + 54.0f) / 54.0f);
        const float next = juce::jmax (now, level * 0.9f);
        const auto device = c.session.getDevice (deviceId);
        const auto state = c.session.hasCrashed (deviceId) ? juce::String ("stopped") : device != nullptr && device->suspended ? juce::String ("paused") : juce::String();
        if (std::exchange (notice, state) != state)
            repaint();
        if (std::abs (std::exchange (level, next) - next) > 0.004f)
            repaint();
    }
    void mouseEnter (const juce::MouseEvent&) override    { repaint(); }
    void mouseExit (const juce::MouseEvent&) override     { repaint(); }
    void mouseUp (const juce::MouseEvent& e) override
    {
        if (e.getDistanceFromDragStart() > 5)
            return;
        if (e.x < 28)
            return switchOn (! on);
        open();
    }
    /** Enter opens it. Left switches it off and right switches it on. */
    bool pressKey (const juce::KeyPress& key) override
    {
        const int code = key.getKeyCode();
        if (code == juce::KeyPress::returnKey)
            open();
        else if (code == juce::KeyPress::leftKey || code == juce::KeyPress::rightKey)
            switchOn (code == juce::KeyPress::rightKey);
        else
            return false;
        return true;
    }
    void switchOn (bool now)
    {
        if (now != on)
            c.session.edit ([this, now] (Project& p) { if (auto* device = p.findDeviceState (deviceId)) device->bypass = ! now; });
    }
    void open()
    {
        c.view.featured = deviceId;
        const int page = info.module == "stomp" ? ViewState::kStomp : info.module == "echo" ? ViewState::kEcho : ViewState::kKiln;
        juce::MessageManager::callAsync ([&view = c.view, page] { view.openDock (page); view.sendChangeMessage(); });
    }
    void paint (juce::Graphics& g) override
    {
        const auto area = getLocalBounds().toFloat().reduced (1.0f, 1.5f);
        glass::draw (g, area, 11.0f, glass::Piece::pill, juce::Colours::white, isMouseOver() ? 0.17f : 0.06f);
        const auto colour = info.colour != 0 ? juce::Colour (info.colour).withBrightness (1.0f) : lookOf (info.module == "stomp" ? App::stomp : info.module == "echo" ? App::echo : App::kiln).accent;
        glass::drawLight (g, { 15.0f, area.getCentreY() }, 9.0f, colour, on ? 0.45f + 0.55f * level : 0.0f);
        g.setFont (font (14.0f, Weight::medium));
        g.setColour (Colours::text.withAlpha (on ? 1.0f : 0.45f));
        auto text = getLocalBounds().withTrimmedLeft (28).withTrimmedRight (10);
        g.drawText (info.name, text, juce::Justification::centredLeft, true);
        const int used = juce::roundToInt (juce::GlyphArrangement::getStringWidth (font (14.0f, Weight::medium), info.name)) + 8;
        if (text.getWidth() - used > 40)
        {
            g.setFont (font (12.0f));
            g.setColour (notice.isNotEmpty() ? Colours::mute : Colours::faint);
            g.drawText (notice.isNotEmpty() ? notice : info.category, text.withTrimmedLeft (used), juce::Justification::centredRight, true);
        }
    }
    const int deviceId;
    const DeviceInfo& info;

private:
    Context c;
    bool on = true;
    float level = 0.0f;
    juce::String notice;     // it stopped working, or low-latency mode has it out of the way
};

//==============================================================================
Inspector::Inspector (Context context) : c (context), liquid (context), spectrum (context)
{
    setTitle ("The chosen track");
    setHelpText ("Everything about the track you clicked last: volume, pan, where it plays into, and its machines in order from top to bottom");
    addAndMakeVisible (liquid);
    addChildComponent (spectrum);
    name.setFont (font (18.0f, Weight::semibold));
    name.setEditable (false, true, false);
    name.setTooltip ("Double-click to rename");
    name.onTextChange = [this]
    {
        if (const auto text = name.getText().trim(); text.isNotEmpty())
            c.session.edit ([&] (Project& p) { if (auto* t = p.findTrack (c.view.selectedTrack)) t->name = text; });
        else
            refresh();
    };
    addAndMakeVisible (name);
    const auto hook = [this] (LetterButton& button, bool Track::* field)
    {
        addAndMakeVisible (button);
        button.onClick = [this, &button, field]
        {
            const bool on = button.getToggleState();
            c.session.setSwitch (c.view.selectedTrack, [=] (Track& t) { t.*field = on; });
        };
    };
    hook (arm, &Track::armed);
    hook (mute, &Track::mute);
    hook (solo, &Track::solo);
    hook (listen, &Track::monitor);

    const auto slider = [this] (MenuSlider& s, juce::Label& value, double low, double high, double rest, const char* title)
    {
        s.setSliderStyle (juce::Slider::LinearHorizontal);
        s.setTextBoxStyle (juce::Slider::NoTextBox, true, 0, 0);
        s.setRange (low, high, 0.0);
        s.setDoubleClickReturnValue (true, rest);
        s.setTitle (title);
        value.setFont (font (13.0f, Weight::medium));
        value.setJustificationType (juce::Justification::centredRight);
        value.setBorderSize ({});
        addAndMakeVisible (s);
        addAndMakeVisible (value);
    };
    slider (volume, volumeValue, -60.0, 6.0, 0.0, "Volume");
    volume.setSkewFactorFromMidPoint (-12.0);
    slider (pan, panValue, -1.0, 1.0, 0.0, "Pan");
    connectSlider (c, volume, [this] { return c.view.selectedTrack; }, Control::volume());
    connectSlider (c, pan, [this] { return c.view.selectedTrack; }, Control::pan());

    output.setTooltip ("Where this track plays into");
    output.onClick = [this] { makeOutputMenu (c, c.view.selectedTrack).showMenuAsync (juce::PopupMenu::Options().withTargetComponent (output).withDeletionCheck (*this)); };
    add.onClick = [this] { addMachine(); };
    vca.setTooltip ("Move this fader together with others");
    vca.onClick = [this] { makeVcaMenu (c, c.view.selectedTrack).showMenuAsync (juce::PopupMenu::Options().withTargetComponent (vca).withDeletionCheck (*this)); };
    addAndMakeVisible (output);
    addAndMakeVisible (vca);
    addAndMakeVisible (add);

    slider (gain, gainValue, -36.0, 24.0, 0.0, "Clip volume");
    gain.setSkewFactorFromMidPoint (0.0);
    slider (fadeIn, fadeInValue, 0.0, 8.0, 0.0, "Fade in");
    slider (fadeOut, fadeOutValue, 0.0, 8.0, 0.0, "Fade out");
    for (auto* s : { &fadeIn, &fadeOut })
        s->setSkewFactorFromMidPoint (1.0);
    for (auto* s : { &gain, &fadeIn, &fadeOut })
        s->onDragStart = [this] { c.session.beginGesture(); };
    gain.onValueChange    = [this] { changeClip ([v = (float) gain.getValue()] (Clip& clip) { clip.gainDb = v; }); };
    fadeIn.onValueChange  = [this] { changeClip ([v = fadeIn.getValue()] (Clip& clip) { clip.fadeIn = juce::jlimit (0.0, juce::jmax (0.0, clip.length - clip.fadeOut), v); }); };
    fadeOut.onValueChange = [this] { changeClip ([v = fadeOut.getValue()] (Clip& clip) { clip.fadeOut = juce::jlimit (0.0, juce::jmax (0.0, clip.length - clip.fadeIn), v); }); };
    clipName.setFont (font (15.0f, Weight::semibold));
    clipName.setBorderSize ({});
    clipName.setMinimumHorizontalScale (0.85f);
    addAndMakeVisible (clipName);

    keepKeyboardFree (*this);
    c.session.addChangeListener (this);
    c.view.addChangeListener (this);
    refresh();
    startTimerHz (30);
}

Inspector::~Inspector()
{
    c.view.removeChangeListener (this);
    c.session.removeChangeListener (this);
}

void Inspector::changeListenerCallback (juce::ChangeBroadcaster*)    { refresh(); }

const Clip* Inspector::getClip() const    { return c.view.selectedClip != 0 ? c.session.getProject().findClip (c.view.selectedClip) : nullptr; }

void Inspector::changeClip (const std::function<void (Clip&)>& change)
{
    if (c.session.isRecording())
        return;
    c.session.adjust ([&] (Project& p) { if (auto* clip = p.findClip (c.view.selectedClip)) change (*clip); });
}

void Inspector::addMachine()
{
    juce::PopupMenu menu;
    const auto* track = c.session.getProject().findTrack (c.view.selectedTrack);
    const bool effectsOnly = track == nullptr || track->isGroup;
    const auto put = [this] (const juce::String& id)
    {
        const int target = c.view.selectedTrack;
        if (const auto* chain = c.session.getProject().findChain (target); chain != nullptr && (int) chain->size() >= Project::kMaxDevices)
            return c.session.onMessage ("That's the most one track can hold: " + juce::String (Project::kMaxDevices) + " machines.");
        c.session.edit ([&] (Project& p) { c.view.featured = p.addDevice (target, id); });
    };
    for (const auto& [module, title] : { std::pair ("kiln", "Kiln"), std::pair ("echo", "Echo"), std::pair ("stomp", "Stomp") })
    {
        std::vector<const DeviceInfo*> play, notes, effects;
        for (const auto& info : deviceCatalogue())
            if (info.module == module && ! (effectsOnly && info.kind != DeviceKind::effect))
                (info.kind == DeviceKind::instrument ? play : info.kind == DeviceKind::notes ? notes : effects).push_back (&info);
        const auto chosen = [put] (const DeviceInfo& info) { put (info.id); };
        juce::PopupMenu machines;
        for (const auto& [name, those] : { std::pair ("Instruments", &play), std::pair ("Note machines", &notes) })
            if (! those->empty())
            {
                juce::PopupMenu some;
                addMachinesTo (some, *those, chosen);
                machines.addSubMenu (name, some);
            }
        if (machines.getNumItems() > 0)
            machines.addSeparator();
        addMachinesTo (machines, effects, chosen);
        menu.addSubMenu (title, machines);
    }
    juce::PopupMenu routing;
    for (const auto& info : deviceCatalogue())
        if (info.module == "root")
        {
            juce::PopupMenu::Item item (info.name);
            item.shortcutKeyDescription = info.category;
            item.action = [put, id = info.id] { put (id); };
            routing.addItem (std::move (item));
        }
    menu.addSubMenu ("Routing", routing);
    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (add).withMaximumNumColumns (3).withDeletionCheck (*this));
}

void Inspector::refresh()
{
    const auto& p = c.session.getProject();
    const int id = c.view.selectedTrack;
    const auto* track = p.findTrack (id);
    const auto* chain = p.findChain (id);
    const auto* clip = getClip();
    shownTrack = id;
    if (! name.isBeingEdited() || track == nullptr)
        name.setText (track != nullptr ? track->name : id == Project::kMaster ? juce::String ("Mix Bus") : juce::String ("No track"), juce::dontSendNotification);
    name.setEditable (false, track != nullptr, false);

    const auto colour = track != nullptr ? juce::Colour (track->colour) : accent();
    volume.setColour (juce::Slider::trackColourId, colour);
    pan.setColour (juce::Slider::trackColourId, colour);
    for (auto* child : std::initializer_list<juce::Component*> { &mute, &solo, &pan, &panValue, &output, &vca })
        child->setVisible (track != nullptr);
    const bool records = track != nullptr && ! track->isGroup;
    arm.setVisible (records);
    listen.setVisible (records && ! track->hasInstrument());
    volume.setVisible (chain != nullptr);
    volumeValue.setVisible (chain != nullptr);
    add.setVisible (chain != nullptr);
    if (track != nullptr)
    {
        arm.setToggleState (track->armed, juce::dontSendNotification);
        arm.setEnabled (! c.session.isRecording());
        mute.setToggleState (track->mute, juce::dontSendNotification);
        solo.setToggleState (track->solo, juce::dontSendNotification);
        listen.setToggleState (track->monitor, juce::dontSendNotification);
        solo.setHint (track->soloSafe);
        output.setButtonText ("Plays into " + getOutputName (p, *track));
        const auto* leader = p.findVca (track->vca);
        vca.setButtonText (leader != nullptr ? leader->name : juce::String ("VCA"));
    }

    // Machines
    static const std::vector<DeviceState> none;
    const auto& states = chain != nullptr ? *chain : none;
    bool same = devices.size() == states.size();
    for (size_t i = 0; same && i < states.size(); ++i)
        same = devices[i]->deviceId == states[i].id && devices[i]->info.id == states[i].type;
    if (! same)
    {
        devices.clear();
        for (const auto& state : states)
            if (const auto* info = findDevice (state.type))
            {
                devices.push_back (std::make_unique<DeviceRow> (c, state, *info));
                addAndMakeVisible (*devices.back());
            }
    }
    for (auto& row : devices)
        if (const auto* state = p.findDeviceState (row->deviceId))
            row->refresh (*state);

    // Sends
    const size_t count = track != nullptr ? track->sends.size() : 0;
    same = sends.size() == count;
    for (size_t i = 0; same && i < count; ++i)
        same = sends[i].group == track->sends[i].target;
    if (! same)
    {
        sends.clear();
        for (size_t i = 0; i < count; ++i)
        {
            SendLine line { track->sends[i].target, std::make_unique<MenuSlider>(), std::make_unique<juce::Label>() };
            line.slider->setSliderStyle (juce::Slider::LinearHorizontal);
            line.slider->setTextBoxStyle (juce::Slider::NoTextBox, true, 0, 0);
            line.slider->setRange (-60.0, 6.0, 0.1);
            line.slider->setSkewFactorFromMidPoint (-12.0);
            line.slider->setDoubleClickReturnValue (true, -12.0);
            line.slider->setTitle ("Send level");
            connectSlider (c, *line.slider, [this] { return c.view.selectedTrack; }, Control::send (line.group));
            line.value->setFont (font (13.0f, Weight::medium));
            line.value->setJustificationType (juce::Justification::centredRight);
            line.value->setBorderSize ({});
            addAndMakeVisible (*line.slider);
            addAndMakeVisible (*line.value);
            sends.push_back (std::move (line));
        }
        keepKeyboardFree (*this);
    }

    // The clip
    clipName.setVisible (clip != nullptr);
    const bool sound = clip != nullptr && ! clip->isNotes;
    for (auto* child : std::initializer_list<juce::Component*> { &gain, &gainValue, &fadeIn, &fadeInValue, &fadeOut, &fadeOutValue })
        child->setVisible (sound);
    if (clip != nullptr)
    {
        clipName.setText (clip->name, juce::dontSendNotification);
        for (const auto& [s, v] : { std::pair (&gain, (double) clip->gainDb), std::pair (&fadeIn, clip->fadeIn), std::pair (&fadeOut, clip->fadeOut) })
        {
            s->setColour (juce::Slider::trackColourId, colour);
            if (! s->isMouseButtonDown())
                s->setValue (v, juce::dontSendNotification);
        }
        gainValue.setText (formatDb (clip->gainDb) + " dB", juce::dontSendNotification);
        fadeInValue.setText (juce::String (clip->fadeIn, 2) + " s", juce::dontSendNotification);
        fadeOutValue.setText (juce::String (clip->fadeOut, 2) + " s", juce::dontSendNotification);
    }
    follow();
    resized();
    repaint();
}

void Inspector::follow()
{
    const int id = c.view.selectedTrack;
    const auto& p = c.session.getProject();
    if (p.findChain (id) == nullptr)
        return;
    const auto show = [&] (juce::Slider& slider, juce::Label& value, const Control& control)
    {
        const float now = c.session.getControlNow (id, control);
        if (! slider.isMouseButtonDown())
            slider.setValue (juce::jmax ((float) slider.getMinimum(), now), juce::dontSendNotification);
        value.setText (p.getControlText (control, now), juce::dontSendNotification);
    };
    show (volume, volumeValue, Control::volume());
    if (p.findTrack (id) != nullptr)
    {
        show (pan, panValue, Control::pan());
        for (auto& line : sends)
            show (*line.slider, *line.value, Control::send (line.group));
    }
}

void Inspector::timerCallback()
{
    if (! isShowing())
        return;
    follow();
    for (auto& row : devices)
        row->tick();
}

void Inspector::paint (juce::Graphics& g)
{
    const auto* track = c.session.getProject().findTrack (c.view.selectedTrack);
    glass::drawLight (g, { 10.0f, 16.0f }, 11.0f, track != nullptr ? juce::Colour (track->colour) : accent(), 1.0f);
    g.setFont (font (13.0f));
    g.setColour (Colours::muted);
    for (const auto& [text, area] : captions)
        g.drawText (text, area, juce::Justification::centredLeft, true);
    if (clipTop > 0)
    {
        g.setColour (Colours::line);
        g.fillRect (0, clipTop, getWidth(), 1);
    }
}

void Inspector::resized()
{
    captions.clear();
    auto area = getLocalBounds();
    name.setBounds (area.removeFromTop (32).withTrimmedLeft (20));
    area.removeFromTop (2);
    const auto* clip = getClip();
    const int clipHeight = clip == nullptr ? 0 : clip->isNotes ? 40 : 122;
    auto bottom = area.removeFromBottom (clipHeight);
    clipTop = clipHeight > 0 ? bottom.getY() : 0;

    // The drops take what room nothing else needs.
    const int others = 190 + 25 * (int) sends.size() + 32 * (int) devices.size();
    liquid.setBounds (area.removeFromTop (juce::jlimit (56, showsMix ? 104 : 230, area.getHeight() - others - (showsMix ? 220 : 10))));
    area.removeFromTop (8);
    if (mute.isVisible())
    {
        auto row = area.removeFromTop (25);
        for (auto* button : { &arm, &mute, &solo })
            if (button->isVisible())
            {
                button->setBounds (row.removeFromLeft (38));
                row.removeFromLeft (4);
            }
        listen.setBounds (row.removeFromRight (64));
        area.removeFromTop (6);
    }
    const auto line = [this] (juce::Rectangle<int>& from, const juce::String& caption, juce::Component& control, juce::Component& value)
    {
        auto row = from.removeFromTop (25);
        captions.push_back ({ caption, row.removeFromLeft (62) });
        value.setBounds (row.removeFromRight (58));
        control.setBounds (row);
    };
    if (volume.isVisible())
        line (area, "Volume", volume, volumeValue);
    if (pan.isVisible())
        line (area, "Pan", pan, panValue);
    for (auto& send : sends)
    {
        const auto* group = c.session.getProject().findTrack (send.group);
        line (area, group != nullptr ? group->name : juce::String ("Send"), *send.slider, *send.value);
    }
    area.removeFromTop (5);
    if (output.isVisible())
    {
        auto row = area.removeFromTop (27);
        vca.setBounds (row.removeFromRight (62));
        output.setBounds (row.withTrimmedRight (4));
        area.removeFromTop (8);
    }
    if (! add.isVisible())    // nothing chosen
    {
        captions.clear();
        captions.push_back ({ "Pick a track to see it here.", area.removeFromTop (20) });
        return;
    }
    captions.push_back ({ "Machines", area.removeFromTop (20) });
    const int room = area.getHeight() - 32, each = devices.empty() ? 32 : juce::jlimit (0, 32, room / (int) devices.size());
    for (auto& row : devices)
    {
        row->setBounds (area.removeFromTop (each));
        row->setVisible (each >= 20);
    }
    area.removeFromTop (3);
    add.setBounds (area.removeFromTop (27));
    // What room is left shows the whole mix.
    area.removeFromTop (10);
    if (clipHeight > 0)
        area.removeFromBottom (8);
    spectrum.setVisible (showsMix && area.getHeight() >= 100);
    if (spectrum.isVisible())
    {
        area = area.withTop (juce::jmax (area.getY(), area.getBottom() - 210));
        captions.push_back ({ "The whole mix", area.removeFromTop (20) });
        spectrum.setBounds (area);
    }

    if (clip != nullptr)
    {
        bottom.removeFromTop (9);
        clipName.setBounds (bottom.removeFromTop (26));
        line (bottom, "Volume", gain, gainValue);
        line (bottom, "Fade in", fadeIn, fadeInValue);
        line (bottom, "Fade out", fadeOut, fadeOutValue);
        if (clip->isNotes)
            captions.resize (captions.size() - 3);
    }
}

} // namespace root
