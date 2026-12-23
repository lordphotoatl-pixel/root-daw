#include "TransportBar.h"
#include <cmath>

namespace root
{

TransportBar::TransportBar (Context context) : c (context)
{
    for (auto* child : std::initializer_list<juce::Component*> { &home, &title, &more, &undo, &redo, &toStart, &stop, &play, &record, &loop, &metronome, &automation,
                                                                 &countIn, &signature, &snap, &tempo, &save, &exportMix, &browser, &mixer, &settings })
        addAndMakeVisible (child);

    home.onClick      = [this] { onHome(); };
    undo.onClick      = [this] { c.session.undo(); };
    redo.onClick      = [this] { c.session.redo(); };
    toStart.onClick   = [this] { if (! c.session.isRecording()) c.engine.seek (0); };
    stop.onClick      = [this] { onStop(); };
    play.onClick      = [this] { onPlay(); };
    record.onClick    = [this] { onRecord(); };
    loop.onClick      = [this] { c.session.adjust ([] (Project& p) { p.loopOn = ! p.loopOn; }); };
    metronome.onClick = [this] { c.engine.metronome = ! c.engine.metronome; refresh(); };
    automation.onClick = [this] { c.session.setWritingAutomation (! c.session.isWritingAutomation()); };
    more.onClick      = [this] { onMenu(); };
    save.onClick      = [this] { onSave(); };
    exportMix.onClick = [this] { onExport(); };
    settings.onClick  = [this] { onSettings(); };
    browser.onClick   = [this] { onToggleBrowser(); };
    mixer.onClick     = [this] { onToggleMixer(); };

    title.setFont (font (18.0f, Weight::semibold));
    title.setMinimumHorizontalScale (0.8f);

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

    setPanels (true, true);
    keepKeyboardFree (*this);
    c.session.addChangeListener (this);
    refresh();
    startTimerHz (30);
}

TransportBar::~TransportBar()
{
    c.session.removeChangeListener (this);
}

void TransportBar::setPanels (bool browserShown, bool mixerShown)
{
    browser.setToggleState (browserShown, juce::dontSendNotification);
    mixer.setToggleState (mixerShown, juce::dontSendNotification);
}

void TransportBar::refresh()
{
    const auto& p = c.session.getProject();
    title.setText (p.name + (c.session.hasUnsavedChanges() ? " *" : ""), juce::dontSendNotification);
    title.setTooltip (c.session.hasUnsavedChanges() ? "There are unsaved changes" : c.session.getProjectFile().getFullPathName());
    undo.setEnabled (c.session.canUndo() && ! c.session.isRecording());
    redo.setEnabled (c.session.canRedo() && ! c.session.isRecording());
    save.setEnabled (c.session.hasUnsavedChanges());
    loop.setToggleState (p.loopOn, juce::dontSendNotification);
    metronome.setToggleState (c.engine.metronome, juce::dontSendNotification);
    automation.setToggleState (c.session.isWritingAutomation(), juce::dontSendNotification);
    signature.setText (juce::String (p.beatsPerBar) + "/" + juce::String (p.beatUnit), juce::dontSendNotification);
    tempo.setNumber (p.bpm);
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

    repaint (counterArea);
    repaint (armArea);
    if (++ticks % 15 == 0)
        repaint (deviceArea);
}

void TransportBar::resized()
{
    captions.clear();
    captionText.clear();
    auto area = getLocalBounds().reduced (10, 0);
    const auto icon = [&] (juce::Rectangle<int>& from, juce::Component& button, int size)
    {
        button.setBounds (from.removeFromLeft (size).withSizeKeepingCentre (size, size));
        from.removeFromLeft (2);
    };
    const auto captioned = [&] (juce::Component& control, int width, const juce::String& caption)
    {
        auto cell = area.removeFromLeft (width);
        captions.add ({ cell.getX(), width });
        captionText.add (caption);
        control.setBounds (cell.withTrimmedTop (27).withHeight (24));
        area.removeFromLeft (6);
    };

    icon (area, home, 32);
    title.setBounds (area.removeFromLeft (juce::jlimit (90, 220, getWidth() / 9)));
    icon (area, more, 22);
    icon (area, undo, 28);
    icon (area, redo, 28);
    area.removeFromLeft (10);

    auto right = area.removeFromRight (5 * 34);
    for (auto* button : { &save, &exportMix, &browser, &mixer, &settings })
        icon (right, *button, 32);
    deviceArea = area.removeFromRight (100);

    icon (area, toStart, 34);
    icon (area, stop, 34);
    icon (area, play, 42);
    icon (area, record, 42);
    icon (area, loop, 34);
    icon (area, metronome, 34);
    icon (area, automation, 34);
    area.removeFromLeft (8);
    counterArea = area.removeFromLeft (158).withSizeKeepingCentre (158, 48);
    area.removeFromLeft (10);

    captioned (tempo, 58, "Tempo");
    captioned (signature, 64, "Time");
    captioned (snap, 82, "Snap");
    captioned (countIn, 76, "Count-in");
    area.removeFromLeft (4);
    armArea = area.withSizeKeepingCentre (area.getWidth(), 48);
}

void TransportBar::paint (juce::Graphics& g)
{
    g.fillAll (Colours::panel);
    g.setColour (Colours::line);
    g.fillRect (0, getHeight() - 1, getWidth(), 1);

    g.setFont (font (13.0f));
    g.setColour (Colours::muted);
    for (int i = 0; i < captions.size(); ++i)
        g.drawText (captionText[i], captions[i].first, 9, captions[i].second, 16, juce::Justification::centred, false);

    // Position
    const auto& p = c.session.getProject();
    const bool recording = c.session.isRecording();
    const double seconds = c.playheadSeconds();
    const double beats = seconds / p.secondsPerBeat() + 1.0e-6;
    const auto beat = (juce::int64) beats;
    const auto box = counterArea.toFloat();
    g.setColour (Colours::ground);
    g.fillRoundedRectangle (box, 5.0f);
    if (recording)
    {
        g.setColour (Colours::record);
        g.drawRoundedRectangle (box.reduced (0.5f), 5.0f, 1.0f);
    }
    const auto position = juce::String (beat / p.beatsPerBar + 1).paddedLeft ('0', 3) + "." + juce::String (beat % p.beatsPerBar + 1)
                            + "." + juce::String ((int) ((beats - (double) beat) * 100.0)).paddedLeft ('0', 2);
    const auto big = box.reduced (12.0f, 2.0f).withHeight (28.0f);
    if (c.engine.isCountingIn())
    {
        g.setFont (font (21.0f, Weight::medium));
        g.setColour (Colours::record);
        g.drawText ("Count-in", big, juce::Justification::centredLeft, false);
    }
    else
        drawCounter (g, position, big, 25.0f, recording ? Colours::record : Colours::text);
    const auto ms = (juce::int64) (seconds * 1000.0 + 0.5);
    drawCounter (g, juce::String (ms / 60000).paddedLeft ('0', 2) + ":" + juce::String (ms / 1000 % 60).paddedLeft ('0', 2) + "."
                      + juce::String (ms % 1000).paddedLeft ('0', 3),
                 box.reduced (12.0f, 3.0f).removeFromBottom (16.0f), 14.0f, Colours::muted);

    // What will be recorded
    if (armArea.getWidth() > 90)
    {
        juce::StringArray armed;
        for (const auto& track : p.tracks)
            if (track.armed)
                armed.add (track.name);

        auto arm = armArea;
        g.setColour (armed.isEmpty() ? Colours::ground : Colours::record.withAlpha (0.13f));
        g.fillRoundedRectangle (arm.toFloat(), 5.0f);
        arm.reduce (10, 5);
        g.setFont (font (13.0f, Weight::medium));
        g.setColour (armed.isEmpty() ? Colours::muted : Colours::record.brighter (0.3f));
        g.drawText (armed.isEmpty() ? "Nothing armed" : recording ? "Recording" : "Ready to record", arm.removeFromTop (16), juce::Justification::centredLeft);
        g.setFont (font (14.0f));
        g.setColour (armed.isEmpty() ? Colours::faint : Colours::text);
        g.drawText (armed.isEmpty() ? "Press R on a track" : armed.joinIntoString (", "), arm.removeFromTop (17), juce::Justification::centredLeft, true);
        if (! armed.isEmpty())
        {
            const auto meter = arm.toFloat().removeFromBottom (3.0f);
            g.setColour (Colours::ground);
            g.fillRect (meter);
            const float db = juce::Decibels::gainToDecibels (inputLevel, -60.0f);
            g.setColour (db > -3.0f ? Colours::record : db > -12.0f ? Colours::solo : Colours::play);
            g.fillRect (meter.withWidth (meter.getWidth() * juce::jlimit (0.0f, 1.0f, (db + 60.0f) / 60.0f)));
        }
    }

    // Audio device
    auto info = deviceArea.withSizeKeepingCentre (deviceArea.getWidth() - 10, 34);
    g.setFont (font (13.0f));
    if (auto* device = c.devices.getCurrentAudioDevice())
    {
        g.setColour (Colours::muted);
        g.drawText (juce::String (device->getCurrentSampleRate() / 1000.0, 1) + " kHz", info.removeFromTop (17), juce::Justification::centredRight);
        g.drawText ("CPU " + juce::String (juce::roundToInt (c.devices.getCpuUsage() * 100.0)) + "%", info, juce::Justification::centredRight);
    }
    else
    {
        g.setColour (Colours::mute);
        g.drawText ("No audio device", info, juce::Justification::centredRight);
    }
}

} // namespace root
