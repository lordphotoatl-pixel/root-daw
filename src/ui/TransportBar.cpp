#include "TransportBar.h"
#include "devices/Ranges.h"
#include "devices/Scales.h"
#include <cmath>

namespace root
{

static constexpr float kLight = 13.0f, kLightGap = 21.0f, kFirstLight = 20.0f;

TitleBar::TitleBar (Context context) : c (context)
{
    title.setFont (font (15.5f, Weight::semibold));
    title.setJustificationType (juce::Justification::centred);
    title.setInterceptsMouseClicks (false, false);
    for (auto* child : std::initializer_list<juce::Component*> { &title, &more, &undo, &redo, &save, &side, &dock, &settings })
        addChildComponent (child);
    more.onClick     = [this] { onMenu(); };
    undo.onClick     = [this] { c.session.undo(); };
    redo.onClick     = [this] { c.session.redo(); };
    save.onClick     = [this] { onSave(); };
    side.onClick     = [this] { onToggleSide(); };
    dock.onClick     = [this] { onToggleDock(); };
    settings.onClick = [this] { onSettings(); };
    settings.setVisible (true);
    keepKeyboardFree (*this);
    c.session.addChangeListener (this);
    refresh();
    startTimerHz (2);
}

TitleBar::~TitleBar()
{
    c.session.removeChangeListener (this);
}

void TitleBar::setSongOpen (bool open)
{
    songOpen = open;
    for (auto* child : std::initializer_list<juce::Component*> { &title, &more, &undo, &redo, &save, &side, &dock })
        child->setVisible (open);
    refresh();
}

void TitleBar::setPanels (bool sideShown, bool dockShown, bool canDock)
{
    side.setToggleState (sideShown, juce::dontSendNotification);
    dock.setToggleState (dockShown, juce::dontSendNotification);
    dock.setEnabled (canDock);
}

void TitleBar::refresh()
{
    title.setText (c.session.getProject().name + (c.session.hasUnsavedChanges() ? " *" : ""), juce::dontSendNotification);
    undo.setEnabled (c.session.canUndo() && ! c.session.isRecording());
    redo.setEnabled (c.session.canRedo() && ! c.session.isRecording());
    save.setEnabled (c.session.hasUnsavedChanges());
    repaint();
}

void TitleBar::timerCallback()    { repaint (deviceArea); }

int TitleBar::lightAt (juce::Point<float> at)
{
    for (int i = 0; i < 3; ++i)
        if (at.getDistanceFrom ({ kFirstLight + kLightGap * (float) i, kHeight * 0.5f }) < 10.0f)
            return i + 1;
    return 0;
}

bool TitleBar::isEmptyAt (juce::Point<int> at)
{
    return getLocalBounds().contains (at) && lightAt (at.toFloat()) == 0 && getComponentAt (at) == this;
}

void TitleBar::mouseMove (const juce::MouseEvent& e)
{
    const bool now = e.x < (int) (kFirstLight + kLightGap * 2.0f) + 12;
    if (std::exchange (overLights, now) != now)
        repaint (0, 0, 80, getHeight());
}

void TitleBar::mouseExit (const juce::MouseEvent&)
{
    if (std::exchange (overLights, false))
        repaint (0, 0, 80, getHeight());
}

void TitleBar::mouseDown (const juce::MouseEvent& e)
{
    dragging = lightAt (e.position) == 0;
    if (auto* window = getTopLevelComponent(); dragging && window != nullptr)
        dragger.startDraggingComponent (window, e.getEventRelativeTo (window));
}

void TitleBar::mouseDrag (const juce::MouseEvent& e)
{
    auto* window = dynamic_cast<juce::ResizableWindow*> (getTopLevelComponent());
    if (dragging && window != nullptr && ! window->isFullScreen())
        dragger.dragComponent (window, e.getEventRelativeTo (window), nullptr);
}

void TitleBar::mouseUp (const juce::MouseEvent& e)
{
    const int light = lightAt (e.position);
    auto* window = dynamic_cast<juce::DocumentWindow*> (getTopLevelComponent());
    if (window == nullptr || dragging || light == 0 || light != lightAt (e.mouseDownPosition))
        return;
    if (light == 1)       window->closeButtonPressed();
    else if (light == 2)  window->minimiseButtonPressed();
    else                  window->maximiseButtonPressed();
}

void TitleBar::mouseDoubleClick (const juce::MouseEvent& e)
{
    if (auto* window = dynamic_cast<juce::DocumentWindow*> (getTopLevelComponent()); window != nullptr && lightAt (e.position) == 0)
        window->maximiseButtonPressed();
}

void TitleBar::resized()
{
    const auto put = [] (juce::Rectangle<int>& from, juce::Component& button, bool right = false)
    {
        button.setBounds ((right ? from.removeFromRight (32) : from.removeFromLeft (32)).withSizeKeepingCentre (30, 30));
    };
    auto area = getLocalBounds().reduced (12, 0);
    for (auto* button : { &settings, &dock, &side })
        put (area, *button, true);
    deviceArea = area.removeFromRight (150).withTrimmedRight (10);
    const int width = juce::jlimit (90, 260, juce::roundToInt (juce::GlyphArrangement::getStringWidth (title.getFont(), title.getText())) + 24);
    auto middle = getLocalBounds().withSizeKeepingCentre (width, getHeight());
    title.setBounds (middle);
    auto left = middle.withRight (middle.getX()).withLeft (middle.getX() - 100);
    for (auto* button : { &save, &redo, &undo })
        put (left, *button, true);
    auto right = middle.withLeft (middle.getRight()).withWidth (32);
    put (right, more);
}

void TitleBar::paint (juce::Graphics& g)
{
    static const juce::Colour lights[] = { juce::Colour (0xffff5a52), juce::Colour (0xffffbd3a), juce::Colour (0xff36cf55) };
    for (int i = 0; i < 3; ++i)
    {
        const juce::Point<float> centre (kFirstLight + kLightGap * (float) i, kHeight * 0.5f);
        glass::drawLight (g, centre, kLight, lights[i], 0.9f);
        if (! overLights)
            continue;
        g.setColour (juce::Colours::black.withAlpha (0.65f));
        const float r = 2.7f;
        if (i == 0)
        {
            g.drawLine (centre.x - r, centre.y - r, centre.x + r, centre.y + r, 1.4f);
            g.drawLine (centre.x + r, centre.y - r, centre.x - r, centre.y + r, 1.4f);
        }
        else
        {
            g.drawLine (centre.x - r - 0.5f, centre.y, centre.x + r + 0.5f, centre.y, 1.4f);
            if (i == 2)
                g.drawLine (centre.x, centre.y - r - 0.5f, centre.x, centre.y + r + 0.5f, 1.4f);
        }
    }
    const auto app = currentApp();
    drawLogo (g, app, { 88.0f, 9.0f, 22.0f, 22.0f }, lookOf (app).accent);
    g.setColour (Colours::text);
    g.setFont (font (18.0f, Weight::semibold));
    g.drawText (lookOf (app).name, 116, 0, 120, getHeight(), juce::Justification::centredLeft, false);

    g.setFont (font (13.0f));
    if (auto* device = c.devices.getCurrentAudioDevice())
    {
        g.setColour (Colours::muted);
        g.drawText (juce::String (device->getCurrentSampleRate() / 1000.0, 1) + " kHz    CPU " + juce::String (juce::roundToInt (c.devices.getCpuUsage() * 100.0)) + "%", deviceArea, juce::Justification::centredRight, false);
    }
    else
    {
        g.setColour (Colours::mute);
        g.drawText ("No audio device", deviceArea, juce::Justification::centredRight, false);
    }
}

//==============================================================================
void DelayButton::update()
{
    const auto latency = c.session.getLatency (juce::jmax (0, c.view.selectedTrack));
    const auto now = c.devices.getCurrentAudioDevice() != nullptr ? juce::String (latency.milliseconds(), latency.milliseconds() < 100.0 ? 1 : 0) + " ms" : juce::String ("-");
    setToggleState (c.session.isLowLatencyMode(), juce::dontSendNotification);
    if (std::exchange (text, now) == now)
        return;
    const auto ms = [&] (int samples) { return juce::String (samples * 1000.0 / latency.rate, 1) + " ms"; };
    setTooltip ("From the microphone to your ears: " + ms (latency.input) + " in, " + ms (latency.inserts) + " for the machines, " + ms (latency.output)
                + " out. Press for low latency: slow machines step aside while you record. Right-click for more");
    repaint();
}

void DelayButton::paintButton (juce::Graphics& g, bool over, bool down)
{
    const auto area = getLocalBounds().toFloat().reduced (0.5f);
    const bool on = getToggleState();
    if (on)
    {
        g.setColour (Colours::listen.withAlpha (0.5f));
        g.fillRoundedRectangle (area, area.getHeight() * 0.5f);
    }
    glass::draw (g, area, area.getHeight() * 0.5f, glass::Piece::pill, juce::Colours::white, down ? 0.03f : over ? 0.2f : 0.08f);
    g.setColour (Colours::text);
    g.setFont (font (14.0f, Weight::medium));
    g.drawText (text, area, juce::Justification::centred, false);
}

TransportBar::TransportBar (Context context) : c (context), delay (context)
{
    addAndMakeVisible (delay);
    delay.onClick = [this] { c.session.setLowLatencyMode (! c.session.isLowLatencyMode()); };
    delay.onMenu = [this]
    {
        juce::PopupMenu menu;
        menu.addItem ("Low latency while recording", true, c.session.isLowLatencyMode(), [this] { delay.onClick(); });
        menu.addSeparator();
        menu.addSectionHeader ("Machines step aside when slower than");
        for (const int samples : { 32, 64, 128, 256, 512 })
            menu.addItem (juce::String (samples) + " samples    " + juce::String (samples * 1000.0 / c.engine.getSampleRate(), 1) + " ms", true, c.session.getLowLatencyLimit() == samples,
                          [this, samples] { onLatencyLimit (samples); });
        menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (delay).withDeletionCheck (*this));
    };
    for (auto* child : std::initializer_list<juce::Component*> { &toStart, &stop, &play, &record, &loop, &metronome, &automation, &countIn, &signature, &snap, &key, &scale, &tempo, &exportMix })
        addAndMakeVisible (child);
    for (auto* button : { &toStart, &stop, &loop, &metronome, &automation })
        button->makeRound();
    play.makeRound (Colours::play);
    record.makeRound (Colours::record);

    toStart.onClick   = [this] { if (! c.session.isRecording()) c.engine.seek (0); };
    stop.onClick      = [this] { onStop(); };
    play.onClick      = [this] { onPlay(); };
    record.onClick    = [this] { onRecord(); };
    loop.onClick      = [this] { c.session.adjust ([] (Project& p) { p.loopOn = ! p.loopOn; }); };
    metronome.onClick = [this] { c.engine.metronome = ! c.engine.metronome; refresh(); };
    automation.onClick = [this] { c.session.setWritingAutomation (! c.session.isWritingAutomation()); };
    exportMix.onClick = [this] { onExport(); };
    exportMix.setTooltip (keys ("Export the mix, or a file for each track (Ctrl+E)"));
    key.addItemList (juce::StringArray::fromTokens (kKeyNames, "|", {}), 1);
    key.setTooltip ("The key of the song. Tuning, harmonies and chords follow it");
    key.onChange = [this] { c.session.edit ([this] (Project& p) { p.key = key.getSelectedItemIndex(); }); };
    scale.addItemList (juce::StringArray::fromTokens (kScaleNames, "|", {}), 1);
    scale.setTooltip ("The scale of the song");
    scale.onChange = [this] { c.session.edit ([this] (Project& p) { p.scale = scale.getSelectedItemIndex(); }); };

    countIn.addItemList ({ "None", "1 bar", "2 bars" }, 1);
    countIn.setSelectedId (2, juce::dontSendNotification);
    countIn.setTooltip ("Clicks before recording starts");

    signature.addItemList ({ "2/4", "3/4", "4/4", "5/4", "7/4", "6/8", "7/8", "12/8" }, 1);
    signature.setTooltip ("Time signature");
    signature.onChange = [this]
    {
        const auto parts = juce::StringArray::fromTokens (signature.getText(), "/", {});
        if (parts.size() == 2)
            c.session.edit ([&] (Project& p) { p.beatsPerBar = parts[0].getIntValue(); p.beatUnit = parts[1].getIntValue(); });
    };

    const std::pair<const char*, double> grids[] = { { "Off", 0.0 }, { "Bar", -1.0 }, { "1/4", 1.0 }, { "1/8", 0.5 }, { "1/16", 0.25 }, { "1/8 trip.", 1.0 / 3.0 } };
    int id = 1;
    for (const auto& [name, beats] : grids)
        snap.addItem (name, id++);
    snap.setSelectedId (3, juce::dontSendNotification);
    snap.setTooltip ("Snap to grid. Hold Alt while dragging to ignore it");
    snap.onChange = [this]
    {
        static constexpr double beats[] = { 0.0, -1.0, 1.0, 0.5, 0.25, 1.0 / 3.0 };
        c.view.snapBeats = beats[juce::jlimit (0, 5, snap.getSelectedItemIndex())];
        c.view.sendChangeMessage();
    };

    tempo.setFont (font (19.0f, Weight::medium));
    tempo.setTooltip ("Tempo. Drag up or down, or double-click to type");
    tempo.onDragStart = [this] { c.session.beginGesture(); beforeTempo = c.session.getProject(); };
    tempo.onNumber    = [this] (double value)
    {
        // Always from where the drag began, so passing through a tempo leaves no mark on the clips.
        c.session.adjust ([&] (Project& p) { p.tracks = beforeTempo.tracks; p.loopStart = beforeTempo.loopStart; p.loopEnd = beforeTempo.loopEnd; p.markers = beforeTempo.markers; p.masterAutomation = beforeTempo.masterAutomation; p.bpm = beforeTempo.bpm; p.setTempo (value); });
    };

    keepKeyboardFree (*this);
    c.session.addChangeListener (this);
    refresh();
    startTimerHz (30);
}

TransportBar::~TransportBar()
{
    c.session.removeChangeListener (this);
}

void TransportBar::refresh()
{
    const auto& p = c.session.getProject();
    loop.setToggleState (p.loopOn, juce::dontSendNotification);
    metronome.setToggleState (c.engine.metronome, juce::dontSendNotification);
    automation.setToggleState (c.session.isWritingAutomation(), juce::dontSendNotification);
    signature.setText (juce::String (p.beatsPerBar) + "/" + juce::String (p.beatUnit), juce::dontSendNotification);
    tempo.setNumber (p.bpm);
    key.setSelectedItemIndex (p.key, juce::dontSendNotification);
    scale.setSelectedItemIndex (p.scale, juce::dontSendNotification);
    record.setToggleState (c.session.isRecording(), juce::dontSendNotification);
    repaint();
}

void TransportBar::timerCallback()
{
    play.setToggleState (c.engine.isPlaying(), juce::dontSendNotification);

    float level = 0.0f;
    for (const auto& track : c.session.getProject().tracks)
        if (track.armed)
            level = juce::jmax (level, c.session.getLevels (track.id).input);
    inputLevel = juce::jmax (level, inputLevel * 0.85f);

    delay.update();
    repaint (counterArea);
    repaint (armArea);
}

void TransportBar::resized()
{
    captions.clear();
    auto area = getLocalBounds().reduced (10, 0);
    const auto icon = [&] (juce::Component& button, int size)
    {
        button.setBounds (area.removeFromLeft (size).withSizeKeepingCentre (size, size));
        area.removeFromLeft (3);
    };
    const bool tight = getWidth() < 1040;
    const auto captioned = [&] (juce::Component& control, int width, const juce::String& caption)
    {
        const auto cell = area.removeFromLeft (width);
        captions.push_back ({ cell.withTrimmedTop (7).withHeight (15), caption });
        control.setBounds (cell.withTrimmedTop (24).withHeight (26));
        area.removeFromLeft (6);
    };
    exportMix.setBounds (area.removeFromRight (84).withSizeKeepingCentre (84, 32));
    area.removeFromRight (10);

    icon (toStart, 34);
    icon (stop, 34);
    icon (play, 46);
    icon (record, 46);
    icon (loop, 34);
    icon (metronome, 34);
    icon (automation, 34);
    area.removeFromLeft (7);
    counterArea = area.removeFromLeft (tight ? 146 : 164).withSizeKeepingCentre (tight ? 146 : 164, 46);
    area.removeFromLeft (9);

    captioned (tempo, 56, "Tempo");
    captioned (signature, 66, "Time");
    captioned (key, 62, "Key");
    // In a small window the last ones go, so they're the ones that can also be reached elsewhere or wait.
    if (! tight)
        captioned (scale, 104, "Scale");
    captioned (snap, 80, "Snap");
    if (! tight)
        captioned (countIn, 78, "Count-in");
    captioned (delay, 72, "Delay");
    scale.setVisible (! tight);
    countIn.setVisible (! tight);
    area.removeFromLeft (2);
    armArea = area.withSizeKeepingCentre (juce::jmin (area.getWidth(), 230), 42).withX (area.getX());
}

void TransportBar::paint (juce::Graphics& g)
{
    g.setFont (font (12.5f));
    g.setColour (Colours::muted);
    for (const auto& [area, text] : captions)
        g.drawText (text, area, juce::Justification::centred, false);
    glass::draw (g, tempo.getBounds().toFloat(), 13.0f, glass::Piece::pill, juce::Colours::white, 0.08f);

    // Position
    const auto& p = c.session.getProject();
    const bool recording = c.session.isRecording();
    const double seconds = c.playheadSeconds();
    const double beats = seconds / p.secondsPerBeat() + 1.0e-6;
    const auto beat = (juce::int64) beats;
    const auto box = counterArea.toFloat();
    glass::draw (g, box, 15.0f, glass::Piece::well);
    if (recording)
    {
        g.setColour (Colours::record);
        g.drawRoundedRectangle (box.reduced (0.7f), 14.5f, 1.4f);
    }
    const auto position = juce::String (beat / p.beatsPerBar + 1).paddedLeft ('0', 3) + "." + juce::String (beat % p.beatsPerBar + 1)
                            + "." + juce::String ((int) ((beats - (double) beat) * 100.0)).paddedLeft ('0', 2);
    const auto big = box.reduced (16.0f, 3.0f).withHeight (25.0f);
    if (c.engine.isCountingIn())
    {
        g.setFont (font (20.0f, Weight::medium));
        g.setColour (Colours::record);
        g.drawText ("Count-in", big, juce::Justification::centredLeft, false);
    }
    else
        drawCounter (g, position, big, 24.0f, recording ? Colours::record : Colours::text);
    const auto ms = (juce::int64) (seconds * 1000.0 + 0.5);
    drawCounter (g, juce::String (ms / 60000).paddedLeft ('0', 2) + ":" + juce::String (ms / 1000 % 60).paddedLeft ('0', 2) + "."
                      + juce::String (ms % 1000).paddedLeft ('0', 3),
                 box.reduced (16.0f, 4.0f).removeFromBottom (15.0f), 13.0f, accent().interpolatedWith (juce::Colours::white, 0.25f));

    // What will be recorded
    if (armArea.getWidth() < 84)
        return;
    juce::StringArray armed;
    for (const auto& track : p.tracks)
        if (track.armed)
            armed.add (track.name);

    auto arm = armArea;
    if (! armed.isEmpty())
    {
        g.setColour (Colours::record.withAlpha (recording ? 0.34f : 0.18f));
        g.fillRoundedRectangle (arm.toFloat(), 14.0f);
    }
    glass::draw (g, arm.toFloat(), 14.0f, glass::Piece::pill, juce::Colours::white, 0.04f);
    arm.reduce (13, 4);
    g.setFont (font (13.0f, Weight::medium));
    g.setColour (armed.isEmpty() ? Colours::muted : Colours::record.brighter (0.5f));
    g.drawText (armed.isEmpty() ? "Nothing armed" : recording ? "Recording" : "Ready to record", arm.removeFromTop (15), juce::Justification::centredLeft, true);
    g.setFont (font (13.0f));
    g.setColour (armed.isEmpty() ? Colours::faint : Colours::text);
    g.drawText (armed.isEmpty() ? "Press R on a track" : armed.joinIntoString (", "), arm.removeFromTop (15), juce::Justification::centredLeft, true);
    if (! armed.isEmpty())
    {
        const auto meter = arm.toFloat().removeFromBottom (3.0f);
        g.setColour (juce::Colours::black.withAlpha (0.4f));
        g.fillRoundedRectangle (meter, 1.5f);
        const float db = juce::Decibels::gainToDecibels (inputLevel, -60.0f);
        g.setColour (db > -3.0f ? Colours::record : db > -12.0f ? Colours::solo : Colours::play);
        g.fillRoundedRectangle (meter.withWidth (meter.getWidth() * juce::jlimit (0.0f, 1.0f, (db + 60.0f) / 60.0f)), 1.5f);
    }
}

} // namespace root
