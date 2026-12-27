#include "Pages.h"

namespace root
{

Switch::Switch (const std::vector<Item>& all) : items (all)    { setRepaintsOnMouseActivity (true); }

void Switch::show (int which)
{
    chosen = which;
    repaint();
}

int Switch::getIdealWidth() const
{
    float widest = 0.0f;
    for (const auto& item : items)
        widest = juce::jmax (widest, juce::GlyphArrangement::getStringWidth (font (14.0f, Weight::semibold), item.name));
    return ((int) widest + 32) * (int) items.size();
}

void Switch::mouseUp (const juce::MouseEvent& e)
{
    if (! getLocalBounds().contains (e.getPosition()))
        return;
    show (itemAt (e.x));
    if (onChosen)
        onChosen (chosen);
}

bool Switch::pressKey (const juce::KeyPress& key)
{
    const int by = key.getKeyCode() == juce::KeyPress::rightKey ? 1 : key.getKeyCode() == juce::KeyPress::leftKey ? -1 : 0;
    if (by == 0 || ! juce::isPositiveAndBelow (chosen + by, (int) items.size()))
        return by != 0;
    show (chosen + by);
    if (onChosen)
        onChosen (chosen);
    return true;
}

void Switch::paint (juce::Graphics& g)
{
    const auto area = getLocalBounds().toFloat().reduced (1.0f);
    const float round = area.getHeight() * 0.5f, width = area.getWidth() / (float) items.size();
    glass::draw (g, area, round, glass::Piece::tube, juce::Colours::white, 0.3f);
    for (int i = 0; i < (int) items.size(); ++i)
    {
        const auto cell = area.withX (area.getX() + width * (float) i).withWidth (width);
        if (i == chosen)
        {
            g.setColour (accent().withAlpha (0.28f));
            g.fillRoundedRectangle (cell.reduced (2.0f), round - 2.0f);
            glass::draw (g, cell.reduced (2.0f), round - 2.0f, glass::Piece::button, juce::Colours::white, 0.14f);
        }
        g.setColour (i == chosen ? Colours::text : i == over ? Colours::text.withAlpha (0.85f) : Colours::muted);
        g.setFont (font (14.0f, Weight::semibold));
        g.drawText (items[(size_t) i].name, cell, juce::Justification::centred, false);
    }
}

//==============================================================================
SongPage::SongPage (Context context) : timeline (context), c (context), mixer (context), notes (context), inspector (context), master (context)
{
    master.onExport = [this] { if (onExport) onExport(); };
    addChildComponent (master);
    for (auto* child : std::initializer_list<juce::Component*> { &timeline, &inspector, &mixer, &tabs, &divider })
        addAndMakeVisible (child);
    addChildComponent (notes);
    tabs.onChosen = [this] (int which) { showDock (which); };
    mixer.onLayout = [this] { inspector.setShowsMix (! mixer.isShowingMix()); };
    divider.onStart = [this] { heightBefore = dockHeight; };
    divider.onMove = [this] (int distance, bool live)
    {
        dockHeight = juce::jlimit (250, juce::jmax (250, getHeight() - 220), heightBefore - distance);
        place (live);
    };
}

void SongPage::showDock (int which)
{
    dockShown = true;
    tabs.show (which);
    if (which == 2)
        c.view.select (Project::kMaster, 0);
    resized();
}

bool SongPage::handleKey (const juce::KeyPress& key, juce::Component* clicked)
{
    return notes.isVisible() && (clicked == &notes || notes.isParentOf (clicked)) && notes.handleKey (key);
}

void SongPage::resized()    { place (false); }

void SongPage::place (bool live)
{
    slabs.clear();
    auto area = getLocalBounds();
    const bool showNotes = tabs.getChosen() == 1, mastering = dockShown && tabs.getChosen() == 2;
    inspector.setBounds (addPanel (area.removeFromRight (Inspector::kWidth), 12));
    area.removeFromRight (kGap);
    mixer.setVisible (dockShown && ! showNotes && ! mastering);
    notes.setVisible (dockShown && showNotes);
    tabs.setVisible (dockShown);
    divider.setVisible (dockShown && ! mastering);
    timeline.setVisible (! mastering);
    if (mastering)
    {
        auto all = addPanel (area);
        tabs.setBounds (all.removeFromTop (28).removeFromLeft (tabs.getIdealWidth()));
        master.setBounds (all.withTrimmedTop (8));
    }
    master.setVisible (mastering);
    if (dockShown && ! mastering)
    {
        auto dock = addPanel (area.removeFromBottom (juce::jmin (dockHeight, area.getHeight() - 200)));
        divider.setBounds (area.removeFromBottom (kGap));
        tabs.setBounds (dock.removeFromTop (28).removeFromLeft (tabs.getIdealWidth()));
        if (showNotes)
            notes.setBounds (dock.withTrimmedTop (4));
        else
            mixer.setBounds (dock.withTrimmedTop (6));
    }
    if (! mastering)
        timeline.setBounds (addPanel (area, 8));
    inspector.setShowsMix (! mixer.isShowingMix());
    if (onLayout)
        onLayout (live);
}

//==============================================================================
KilnPage::KilnPage (Context context)
    : feature (context, {}, "Double-click a machine on the left, or drag it to the row below. The one you're working on is shown here. Or start with one of these.",
               { { "kiln.westfold", "WestFold" }, { "kiln.spinzforge", "SpinzForge" }, { "kiln.oxidetape", "OxideTape" }, { "kiln.fractaverb", "FractaVerb" } }),
      rack (context, catalogue, true), keys (makeKeyStrip (context))
{
    for (auto* child : std::initializer_list<juce::Component*> { &catalogue, &feature, &rack, keys.get() })
        addAndMakeVisible (child);
}

void KilnPage::resized()
{
    slabs.clear();
    auto area = getLocalBounds();
    catalogue.setBounds (addPanel (area.removeFromLeft (240)));
    area.removeFromLeft (kGap);
    const bool tall = area.getHeight() > 620;
    keys->setBounds (addPanel (area.removeFromBottom (tall ? 118 : 86)));
    area.removeFromBottom (kGap);
    rack.setBounds (addPanel (area.removeFromBottom (tall ? 262 : 236), 8));
    area.removeFromBottom (kGap);
    feature.setBounds (addPanel (area));
    if (onLayout)
        onLayout (false);
}

//==============================================================================
int findPlaceInVoice (const std::vector<DeviceState>& chain, const juce::String& type)
{
    int at = type == "echo.tune" || type == "echo.poor" ? 0 : 1000;
    if (at == 0)
        for (const auto& device : chain)
            if (const auto* other = findDevice (device.type); other != nullptr && other->kind != DeviceKind::effect)
                ++at;
    if (type == "echo.tune")    // a clean voice is easier to tune
        for (int i = 0; i < (int) chain.size(); ++i)
            if (chain[(size_t) i].type == "echo.poor")
                at = juce::jmax (at, i + 1);
    if (type != "echo.space")
        for (int i = 0; i < (int) chain.size(); ++i)
            if (chain[(size_t) i].type == "echo.space")
                at = juce::jmin (at, i);
    return at;
}

VoicePanel::VoicePanel (Context context) : c (context)
{
    setTitle ("The voice");
    setHelpText ("One slider for each part of the vocal sound: tuning, cleaning, body, harmonies and space. Moving one adds the machine it needs");
    const auto add = [this] (const char* name, const char* type, const char* param, bool always = false)
    {
        auto row = std::make_unique<Row>();
        row->name = name;
        row->type = type;
        row->param = param;
        row->always = always;
        auto& slider = row->slider;
        slider.setSliderStyle (juce::Slider::LinearHorizontal);
        slider.setTextBoxStyle (juce::Slider::NoTextBox, true, 0, 0);
        slider.setRange (0.0, 1.0);
        slider.setTitle (name);
        const auto* info = findDevice (type);
        const int index = info->findParam (param);
        slider.textFromValueFunction = [info, index] (double value) { return info->params[(size_t) index].text ((float) value); };
        slider.setTooltip (info->name + ": " + info->params[(size_t) index].label + ". Moving it puts the machine on the track if it isn't there yet");
        slider.onDragStart = [this, r = row.get(), index]
        {
            const bool fresh = r->device == 0;
            if (r->device == 0)
            {
                const auto* chain = c.session.getProject().findChain (c.view.selectedTrack);
                if (chain == nullptr || (int) chain->size() >= Project::kMaxDevices)
                    return c.session.onMessage (chain == nullptr ? juce::String ("Pick a track first.") : "That's the most one track can hold: " + juce::String (Project::kMaxDevices) + " machines.");
                const int at = findPlaceInVoice (*chain, r->type);
                c.session.edit ([&] (Project& p) { r->device = p.addDevice (c.view.selectedTrack, r->type, at); });
            }
            c.session.beginControl (c.view.selectedTrack, Control::device (r->device, index), ! fresh);    // adding it and turning it are one step to undo
        };
        slider.onValueChange = [this, r = row.get(), index]
        {
            if (r->device != 0)
                c.session.moveControl (c.view.selectedTrack, Control::device (r->device, index), (float) r->slider.getValue());
        };
        slider.onDragEnd = [this] { c.session.endControl(); };
        addAndMakeVisible (slider);
        rows.push_back (std::move (row));
    };
    addAndMakeVisible (poor);
    poor.setTitle ("Poor");
    poor.setTooltip ("For a cheap microphone. One press takes out hiss, hum and room, mends a boxy or dull sound and evens out the level. Press again to hear it without");
    poor.setColour (juce::TextButton::buttonOnColourId, Colours::echo.withAlpha (0.75f));
    poor.onClick = [this] { pressPoor(); };
    add ("Tuning", "echo.tune", "amount", true);
    add ("Speed", "echo.tune", "speed", true);
    add ("Human", "echo.tune", "human");
    add ("Throat", "echo.tune", "formant", true);
    add ("Low cut", "echo.channel", "lowcut");
    add ("Gate", "echo.channel", "gate");
    add ("De-ess", "echo.channel", "deess", true);
    add ("Press", "echo.channel", "comp", true);
    add ("Body", "echo.channel", "body");
    add ("Presence", "echo.channel", "presence");
    add ("Air", "echo.channel", "air", true);
    add ("Warmth", "echo.channel", "warmth", true);
    add ("Harmony", "echo.harmony", "level", true);
    add ("Spread", "echo.harmony", "spread");
    add ("Double", "echo.double", "mix", true);
    add ("Detune", "echo.double", "detune");
    add ("Echoes", "echo.space", "echoes", true);
    add ("Repeats", "echo.space", "feedback");
    add ("Room", "echo.space", "room", true);
    add ("Size", "echo.space", "size");
    add ("Decay", "echo.space", "decay");
    add ("Duck", "echo.space", "duck");
    keepKeyboardFree (*this);
    c.session.addChangeListener (this);
    c.view.addChangeListener (this);
    refresh();
    startTimerHz (20);
}

VoicePanel::~VoicePanel()
{
    c.view.removeChangeListener (this);
    c.session.removeChangeListener (this);
}

void VoicePanel::pressPoor()
{
    const int track = c.view.selectedTrack;
    const auto* chain = c.session.getProject().findChain (track);
    if (chain == nullptr)
        return c.session.onMessage ("Pick a track first.");
    for (const auto& device : *chain)
        if (device.type == "echo.poor")
            return (void) c.session.edit ([track, id = device.id] (Project& p)
            {
                if (auto* devices = p.findChain (track))
                    for (auto& d : *devices)
                        if (d.id == id)
                            d.bypass = ! d.bypass;
            });
    if ((int) chain->size() >= Project::kMaxDevices)
        return c.session.onMessage ("That's the most one track can hold: " + juce::String (Project::kMaxDevices) + " machines.");
    const int at = findPlaceInVoice (*chain, "echo.poor");
    c.session.edit ([&] (Project& p) { p.addDevice (track, "echo.poor", at); });
}

void VoicePanel::refresh()
{
    const auto* chain = c.session.getProject().findChain (c.view.selectedTrack);
    poor.setEnabled (chain != nullptr);
    poor.setToggleState (chain != nullptr && std::any_of (chain->begin(), chain->end(), [] (const DeviceState& d) { return d.type == "echo.poor" && ! d.bypass; }), juce::dontSendNotification);
    for (auto& row : rows)
    {
        if (row->slider.isMouseButtonDown())
            continue;
        row->device = 0;
        if (chain != nullptr)
            for (const auto& device : *chain)
                if (device.type == row->type)
                    row->device = device.id;
        row->slider.setEnabled (chain != nullptr);
        const auto* info = findDevice (row->type);
        const auto& param = info->params[(size_t) info->findParam (row->param)];
        const bool bothWays = param.text (0.0f).startsWith ("-") && ! param.text (1.0f).startsWith ("-");
        row->slider.setDoubleClickReturnValue (row->device != 0 && bothWays, 0.5);
        if (row->device == 0)
            row->slider.getProperties().set ("unused", true);
        else
            row->slider.getProperties().remove ("unused");
        row->slider.setColour (juce::Slider::trackColourId, row->device != 0 ? Colours::echo : Colours::muted);
    }
    timerCallback();
    repaint();
}

void VoicePanel::timerCallback()
{
    if (! isShowing())
        return;
    for (auto& row : rows)
    {
        const auto* info = findDevice (row->type);
        const int index = info->findParam (row->param);
        juce::String text = "off";
        if (row->device != 0)
        {
            const float now = c.session.getControlNow (c.view.selectedTrack, Control::device (row->device, index));
            if (! row->slider.isMouseButtonDown())
                row->slider.setValue (now, juce::dontSendNotification);
            text = info->params[(size_t) index].text ((float) row->slider.getValue());
        }
        else if (! row->slider.isMouseButtonDown())
            row->slider.setValue (info->params[(size_t) index].initial, juce::dontSendNotification);
        if (std::exchange (row->value, text) != text)
            repaint (row->caption.withRight (row->slider.getRight() + 60));
    }
}

void VoicePanel::paint (juce::Graphics& g)
{
    g.setColour (Colours::text);
    g.setFont (font (16.0f, Weight::semibold));
    g.drawText ("Voice", 2, 0, getWidth() - 90, 24, juce::Justification::centredLeft, true);
    for (const auto& row : rows)
    {
        if (! row->slider.isVisible())
            continue;
        g.setFont (font (13.5f));
        g.setColour (row->device != 0 ? Colours::text : Colours::muted);
        g.drawText (row->name, row->caption, juce::Justification::centredLeft, false);
        g.setFont (font (13.0f, Weight::medium));
        g.setColour (row->device != 0 ? Colours::text : Colours::faint);
        g.drawText (row->value, row->caption.withX (row->slider.getRight()).withWidth (60), juce::Justification::centredRight, false);
    }
}

void VoicePanel::resized()
{
    auto area = getLocalBounds();
    poor.setBounds (area.removeFromTop (28).removeFromRight (74).withTrimmedBottom (4));
    // Everything in two columns when there's room, or just what's reached for most.
    const bool all = getWidth() >= 420;
    const int each = (int) rows.size() / 2, height = juce::jlimit (18, 30, area.getHeight() / each);
    auto second = all ? area.removeFromRight (area.getWidth() / 2 - 10) : juce::Rectangle<int>();
    if (all)
        area.removeFromRight (20);
    int placed = 0;
    for (auto& row : rows)
    {
        row->slider.setVisible (all || row->always);
        if (! row->slider.isVisible())
            continue;
        auto line = (placed++ < each ? area : second).removeFromTop (height);
        row->caption = line.removeFromLeft (66).withTrimmedLeft (2);
        row->slider.setBounds (line.withTrimmedRight (60));
    }
}

//==============================================================================
EchoPage::EchoPage (Context context)
    : c (context), pitch (context), space (context, [] (const DeviceInfo& info) { return info.id == "echo.space"; }, "Echoes in time with the song, and a room behind the voice.", { { "echo.space", "Add Echo Space" } }),
      picker (context, false), voice (context), takes (context), rack (context, catalogue, false)
{
    for (auto* child : std::initializer_list<juce::Component*> { &picker, &clips, &pitch, &space, &voice, &takes, &views })
        addAndMakeVisible (child);
    addChildComponent (catalogue);
    addChildComponent (rack);
    views.onChosen = [this] (int view) { choose (view); };
    clips.setTooltip ("Which recording on this track to tune");
    clips.setTextWhenNoChoicesAvailable ("Nothing recorded here");
    clips.onChange = [this] { if (const int id = clips.getSelectedId(); id > 0) c.view.select (c.view.selectedTrack, id); };
    c.session.addChangeListener (this);
    c.view.addChangeListener (this);
}

EchoPage::~EchoPage()
{
    c.view.removeChangeListener (this);
    c.session.removeChangeListener (this);
}

void EchoPage::visibilityChanged()    { changeListenerCallback (nullptr); }

void EchoPage::changeListenerCallback (juce::ChangeBroadcaster*)
{
    if (! isVisible())
        return;
    clips.clear (juce::dontSendNotification);
    if (const auto* track = c.session.getProject().findTrack (c.view.selectedTrack))
        for (const auto& clip : track->clips)
            if (! clip.isNotes)
                clips.addItem (clip.name + "    " + juce::String (clip.start, 1) + " s", clip.id);
    clips.setTextWhenNothingSelected (clips.getNumItems() > 0 ? "Pick a recording" : "Nothing recorded here");
    clips.setSelectedId (pitch.getClipId(), juce::dontSendNotification);
    clips.setEnabled (clips.getNumItems() > 0);
}

void EchoPage::choose (int view)
{
    views.show (view);
    takes.setVisible (view == 0);
    catalogue.setVisible (view == 1);
    rack.setVisible (view == 1);
    resized();
}

bool EchoPage::handleKey (const juce::KeyPress& key, juce::Component* clicked)
{
    return (clicked == &pitch || pitch.isParentOf (clicked)) && pitch.handleKey (key);
}

void EchoPage::resized()
{
    slabs.clear();
    auto area = getLocalBounds();
    auto bottom = area.removeFromBottom (juce::jlimit (266, 390, area.getHeight() * 47 / 100));
    area.removeFromBottom (kGap);
    space.setBounds (addPanel (area.removeFromRight (juce::jlimit (330, 460, area.getWidth() * 34 / 100))));
    area.removeFromRight (kGap);
    auto song = addPanel (area);
    auto heading = song.removeFromTop (30);
    clips.setBounds (heading.removeFromRight (juce::jmin (240, heading.getWidth() / 2)).withTrimmedBottom (2));
    picker.setBounds (heading);
    pitch.setBounds (song.withTrimmedTop (2));

    if (views.getChosen() == 0)
    {
        voice.setVisible (true);
        voice.setBounds (addPanel (bottom.removeFromLeft (bottom.getWidth() >= 960 ? 480 : 300), 12));
    }
    else
    {
        voice.setVisible (false);
        catalogue.setBounds (addPanel (bottom.removeFromLeft (240)));
    }
    bottom.removeFromLeft (kGap);
    auto inside = addPanel (bottom);
    const int width = views.getIdealWidth();
    if (views.getChosen() == 0)
    {
        views.setBounds (inside.removeFromTop (28).removeFromLeft (width));
        takes.setBounds (inside.withTrimmedTop (6));
    }
    else
    {
        rack.setBounds (inside);
        views.setBounds (inside.withHeight (28).withTrimmedRight (104).removeFromRight (width).translated (0, 2));
        views.toFront (false);
    }
    if (onLayout)
        onLayout (false);
}

//==============================================================================
StompPage::StompPage (Context context)
    : board (context, catalogue, false),
      amp (context, [] (const DeviceInfo& info) { return info.look == "amp"; }, "A guitar wants an amp. Pick one to put on the end of the board.", []
           {
               std::vector<std::pair<juce::String, juce::String>> amps;
               for (const auto& info : deviceCatalogue())
                   if (info.look == "amp" && amps.size() < 4)
                       amps.push_back ({ info.id, info.name });
               return amps;
           }()),
      play (context)
{
    for (auto* child : std::initializer_list<juce::Component*> { &catalogue, &board, &amp, &play })
        addAndMakeVisible (child);
    play.onFindInstrument = [this] { catalogue.showInstruments(); };
}

void StompPage::resized()
{
    slabs.clear();
    auto area = getLocalBounds();
    catalogue.setBounds (addPanel (area.removeFromLeft (240)));
    area.removeFromLeft (kGap);
    auto bottom = area.removeFromBottom (juce::jlimit (260, 370, area.getHeight() * 45 / 100));
    area.removeFromBottom (kGap);
    board.setBounds (addPanel (area, 8));
    amp.setBounds (addPanel (bottom.removeFromLeft (juce::jlimit (290, 560, bottom.getWidth() * (bottom.getWidth() < 900 ? 46 : 40) / 100))));
    bottom.removeFromLeft (kGap);
    play.setBounds (addPanel (bottom));
    if (onLayout)
        onLayout (false);
}

} // namespace root
