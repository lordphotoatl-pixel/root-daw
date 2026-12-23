#include "MainView.h"
#include "engine/Export.h"

namespace root
{

/** Covers the window while the mix is written, with a progress bar and Cancel. */
class MainView::ExportPanel : public juce::Component, private juce::Thread, private juce::Timer
{
public:
    ExportPanel (RenderMix m, double sampleRate, ExportSettings e, std::function<void (ExportResult)> callback)
        : Thread ("Root export"), mix (std::move (m)), rate (sampleRate), settings (std::move (e)), onDone (std::move (callback))
    {
        addAndMakeVisible (bar);
        addAndMakeVisible (cancel);
        cancel.onClick = [this] { signalThreadShouldExit(); };
        startThread();
        startTimerHz (20);
    }

    ~ExportPanel() override    { stopThread (10000); }

    void paint (juce::Graphics& g) override
    {
        g.fillAll (Colours::ground.withAlpha (0.8f));
        const auto box = getBox();
        g.setColour (Colours::panel);
        g.fillRoundedRectangle (box.toFloat(), 8.0f);
        g.setColour (Colours::line);
        g.drawRoundedRectangle (box.toFloat(), 8.0f, 1.0f);
        g.setColour (Colours::text);
        g.setFont (font (18.0f, Weight::semibold));
        g.drawText ("Exporting " + settings.file.getFileName(), box.reduced (20, 16).removeFromTop (24), juce::Justification::centredLeft, true);
    }

    void resized() override
    {
        auto box = getBox().reduced (20, 16).withTrimmedTop (36);
        bar.setBounds (box.removeFromTop (20));
        cancel.setBounds (box.removeFromBottom (30).removeFromRight (90));
    }

private:
    juce::Rectangle<int> getBox() const    { return getLocalBounds().withSizeKeepingCentre (400, 150); }

    void run() override
    {
        result = exportMix (std::move (mix), rate, settings, [this] (double value)
        {
            progress = value;
            return ! threadShouldExit();
        });
        finished = true;
    }

    void timerCallback() override
    {
        if (finished)
        {
            stopTimer();
            const auto done = std::move (onDone);   // done deletes this panel, so it mustn't live inside it
            done (std::move (result));
        }
    }

    RenderMix mix;
    double rate, progress = 0.0;
    ExportSettings settings;
    std::function<void (ExportResult)> onDone;
    ExportResult result;
    std::atomic<bool> finished { false };
    juce::ProgressBar bar { progress };
    juce::TextButton cancel { "Cancel" };
};

//==============================================================================
MainView::MainView (juce::AudioDeviceManager& d, juce::PropertiesFile& s) : devices (d), settings (s)
{
    setWantsKeyboardFocus (true);
    addMouseListener (this, true);   // see mouseUp
    addAndMakeVisible (launcher);
    for (auto* child : std::initializer_list<juce::Component*> { &transport, &browser, &timeline, &dock, &columnBar, &rowBar })
        addChildComponent (child);

    columns.setItemLayout (0, 180, 520, 240);
    columns.setItemLayout (1, 5, 5, 5);
    columns.setItemLayout (2, 400, -1.0, -1.0);
    rows.setItemLayout (0, 200, -1.0, -1.0);
    rows.setItemLayout (1, 5, 5, 5);
    rows.setItemLayout (2, 304, 560, 312);

    message.setFont (font (15.5f));
    message.setJustificationType (juce::Justification::centredLeft);
    message.setColour (juce::Label::backgroundColourId, Colours::raised);
    message.setColour (juce::Label::outlineColourId, Colours::muted);
    message.setBorderSize ({ 6, 14, 6, 14 });
    message.setInterceptsMouseClicks (true, false);
    addChildComponent (message);

    launcher.onCreate = [this] (const juce::File& folder, const juce::String& name)
    {
        if (const auto result = session.createProject (folder, name); result.failed())
            return launcher.showError (result.getErrorMessage());
        launcher.remember (session.getProjectFile());
        showStage (true);
    };
    launcher.onOpen = [this] (const juce::File& file) { openProject (file); };

    transport.onHome = [this] { leaveProject ([this] { showStage (false); }); };
    transport.onPlay = [this] { togglePlay(); };
    transport.onStop = [this] { session.stopTransport(); };
    transport.onRecord = [this] { toggleRecord(); };
    transport.onSave = [this] { save(); };
    transport.onExport = [this] { chooseExport(); };
    transport.onSettings = [this] { showSettings(); };
    transport.onToggleBrowser = [this] { browserShown = ! browserShown; resized(); };
    transport.onToggleMixer = [this] { dockShown = ! dockShown; resized(); };
    browser.onChosen = [this] (const juce::File& file)
    {
        if (! session.isRecording())
            session.importFiles ({ file }, view.selectedTrack, context.playheadSeconds());
    };
    view.openDock = [this] (int page)
    {
        dock.show (page);
        dockShown = true;
        resized();
    };
    session.onMessage = [this] (const juce::String& text) { showMessage (text); };

    devices.addAudioCallback (&engine);
    devices.addMidiInputDeviceCallback ({}, &engine);
    enableNewMidiInputs();
    devices.addChangeListener (this);
    view.addChangeListener (this);
    juce::Desktop::getInstance().addFocusChangeListener (this);
    startTimerHz (4);
}

MainView::~MainView()
{
    juce::Desktop::getInstance().removeFocusChangeListener (this);
    view.removeChangeListener (this);
    devices.removeChangeListener (this);
    devices.removeMidiInputDeviceCallback ({}, &engine);
    exportPanel.reset();
    session.stopTransport();
    devices.removeAudioCallback (&engine);
    session.pump();   // finish a take that was still running, so its file is closed properly
}

void MainView::openProject (const juce::File& file)
{
    leaveProject ([this, file]
    {
        if (const auto result = session.openProject (file); result.failed())
        {
            showStage (false);
            return launcher.showError (result.getErrorMessage());
        }
        launcher.remember (file);
        showStage (true);
    });
}

void MainView::showStage (bool projectOpen)
{
    session.stopTransport();
    view.selectedClip = 0;
    view.selectedTrack = projectOpen && ! session.getProject().tracks.empty() ? session.getProject().tracks.front().id : 0;
    view.scrollSeconds = 0.0;
    view.scrollY = 0;
    launcher.refresh();
    launcher.setVisible (! projectOpen);
    transport.setVisible (projectOpen);
    resized();
    view.sendChangeMessage();
    if (projectOpen)
        grabKeyboardFocus();
}

void MainView::leaveProject (std::function<void()> action)
{
    if (session.isRecording())
        return showMessage ("Stop recording first.");
    if (! transport.isVisible() || ! session.hasUnsavedChanges())
        return action();

    juce::AlertWindow::showAsync (juce::MessageBoxOptions()
                                      .withIconType (juce::MessageBoxIconType::NoIcon)
                                      .withTitle ("Save " + session.getProject().name + "?")
                                      .withMessage ("Your latest changes haven't been saved.")
                                      .withButton ("Save")
                                      .withButton ("Don't save")
                                      .withButton ("Cancel")
                                      .withAssociatedComponent (this),
                                  [this, action] (int button)
    {
        if (button == 2 || (button == 1 && save()))
            action();
    });
}

//==============================================================================
void MainView::togglePlay()
{
    if (devices.getCurrentAudioDevice() == nullptr)
        return showMessage ("Root has no audio device to play through. Pick one in Audio settings.");
    if (engine.isPlaying())
        session.stopTransport();
    else
        engine.play();
}

void MainView::toggleRecord()
{
    if (session.isRecording())
        return session.stopTransport();

    auto* device = devices.getCurrentAudioDevice();
    const auto& tracks = session.getProject().tracks;
    const bool needsInput = std::any_of (tracks.begin(), tracks.end(), [] (const Track& t) { return t.armed && ! t.hasInstrument(); })
                         || std::none_of (tracks.begin(), tracks.end(), [] (const Track& t) { return t.armed; });
    if (device == nullptr || (needsInput && device->getActiveInputChannels().isZero()))
        return showMessage ("Root has no input to record from. Turn one on in Audio settings.");
    if (const auto result = session.startRecording (transport.getCountInBars()); result.failed())
        showMessage (result.getErrorMessage());
}

bool MainView::save()
{
    const auto result = session.save();
    if (result.failed())
        showMessage (result.getErrorMessage());
    return result.wasOk();
}

void MainView::chooseExport()
{
    const auto& p = session.getProject();
    if (session.isRecording())
        return showMessage ("Stop recording first.");
    if (session.isLoading())
        return showMessage ("Some audio is still loading. Try again in a moment.");
    if (p.getLength() <= 0.0)
        return showMessage ("There is nothing to export yet.");
    if (! p.loopOn || p.loopEnd <= p.loopStart)
        return startExport (0.0, p.getLength());

    juce::PopupMenu menu;
    menu.addItem ("Export the whole song", [this] { startExport (0.0, session.getProject().getLength()); });
    menu.addItem ("Export just the loop", [this] { startExport (session.getProject().loopStart, session.getProject().loopEnd); });
    menu.showMenuAsync (juce::PopupMenu::Options().withMousePosition().withDeletionCheck (*this));
}

void MainView::startExport (double start, double end)
{
    const auto suggested = session.getProjectFile().getSiblingFile (session.getProjectFile().getFileNameWithoutExtension() + " mix.wav");
    chooser = std::make_unique<juce::FileChooser> ("Export the mix", suggested, "*.wav");
    chooser->launchAsync (juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles | juce::FileBrowserComponent::warnAboutOverwriting,
                          [this, start, end] (const juce::FileChooser& result)
    {
        if (result.getResult() == juce::File())
            return;
        session.stopTransport();
        const auto file = result.getResult().withFileExtension ("wav");
        const auto& p = session.getProject();
        exportPanel = std::make_unique<ExportPanel> (buildMix (p, session.getPool(), engine.getSampleRate()), engine.getSampleRate(),
                                                     ExportSettings { file, start, end, 24, end >= p.getLength() },
                                                     [this, file] (ExportResult outcome)
        {
            const auto text = outcome.result.failed() ? outcome.result.getErrorMessage()
                            : outcome.peak > 1.0f ? "Exported " + file.getFileName() + ", but it clips: the mix peaks "
                                                      + juce::String (juce::Decibels::gainToDecibels (outcome.peak), 1) + " dB over the limit. Turn the master down and export again."
                            : "Exported to " + file.getFullPathName();
            exportPanel.reset();
            showMessage (text);
        });
        addAndMakeVisible (*exportPanel);
        exportPanel->setBounds (getLocalBounds());
    });
}

void MainView::showSettings()
{
    if (session.isRecording())
        return showMessage ("Stop recording first.");

    auto selector = std::make_unique<juce::AudioDeviceSelectorComponent> (devices, 0, 64, 1, 2, true, false, false, false);
    selector->setSize (560, 480);
    juce::DialogWindow::LaunchOptions options;
    options.dialogTitle = "Audio settings";
    options.dialogBackgroundColour = Colours::panel;
    options.content.setOwned (selector.release());
    options.componentToCentreAround = this;
    options.useNativeTitleBar = true;
    options.resizable = false;
    options.launchAsync();
}

//==============================================================================
void MainView::showMessage (const juce::String& text)
{
    message.setText (text, juce::dontSendNotification);
    messageTicks = juce::jlimit (20, 60, text.length() / 3);
    message.setVisible (true);
    message.toFront (false);
    resized();
}

void MainView::timerCallback()
{
    if (std::exchange (wasRecording, session.isRecording()) != session.isRecording())
        repaint();
    if (message.isVisible() && --messageTicks <= 0)
        message.setVisible (false);
}

void MainView::enableNewMidiInputs()
{
    // Every keyboard works as soon as it's plugged in. One that was turned off in the settings stays off.
    auto known = juce::StringArray::fromLines (settings.getValue ("midiInputs"));
    bool added = false;
    for (const auto& input : juce::MidiInput::getAvailableDevices())
        if (! known.contains (input.identifier))
        {
            known.add (input.identifier);
            devices.setMidiInputDeviceEnabled (input.identifier, true);
            added = true;
        }
    if (added)
        settings.setValue ("midiInputs", known.joinIntoString ("\n"));
}

void MainView::changeListenerCallback (juce::ChangeBroadcaster* source)
{
    if (source == &view)
    {
        session.setKeysTrack (view.selectedTrack);
        if (! view.typeToPlay)
            releaseTypedKeys();
        return;
    }

    if (auto state = devices.createStateXml())
    {
        settings.setValue ("audioDevice", state.get());
        settings.saveIfNeeded();
    }
}

void MainView::globalFocusChanged (juce::Component* focused)
{
    if (focused != this)
        releaseTypedKeys();

    // After typing in a box, give the keyboard back to the shortcuts.
    if (focused == nullptr && transport.isVisible())
    {
        juce::Component::SafePointer<MainView> safe (this);
        juce::MessageManager::callAsync ([safe]
        {
            if (safe != nullptr && juce::Component::getCurrentlyFocusedComponent() == nullptr
                 && safe->isShowing() && safe->getPeer() != nullptr && safe->getPeer()->isFocused())
                safe->grabKeyboardFocus();
        });
    }
}

void MainView::mouseDown (const juce::MouseEvent& e)
{
    notesClicked = e.originalComponent != nullptr && (e.originalComponent == &dock.getNotes() || dock.getNotes().isParentOf (e.originalComponent));
}

//==============================================================================
/** The bottom two rows of a piano on the letters, as most music software lays them out. */
static constexpr const char* kTypingKeys = "awsedftgyhujkolp";

void MainView::releaseTypedKeys()
{
    for (const auto& [key, pitch] : typedKeys)
        engine.playKey (pitch, 0.0f);
    typedKeys.clear();
}

bool MainView::keyStateChanged (bool)
{
    if (! view.typeToPlay || ! transport.isVisible() || ! hasKeyboardFocus (false))
        return false;
    const bool shortcut = juce::ModifierKeys::currentModifiers.isCtrlDown() || juce::ModifierKeys::currentModifiers.isAltDown();
    for (int i = 0; kTypingKeys[i] != 0; ++i)
    {
        const int key = kTypingKeys[i];
        const bool down = juce::KeyPress::isKeyCurrentlyDown (key) || juce::KeyPress::isKeyCurrentlyDown (juce::CharacterFunctions::toUpperCase ((char) key));
        const auto found = typedKeys.find (key);
        if (down && found == typedKeys.end() && ! shortcut)
        {
            const int pitch = 12 * (typingOctave + 1) + i;
            typedKeys[key] = pitch;
            engine.playKey (pitch, 0.8f);
        }
        else if (! down && found != typedKeys.end())
        {
            engine.playKey (found->second, 0.0f);
            typedKeys.erase (found);
        }
    }
    return false;
}

void MainView::mouseUp (const juce::MouseEvent&)
{
    // Clicking anywhere but a text box keeps the shortcuts working.
    if (transport.isVisible() && dynamic_cast<juce::TextEditor*> (juce::Component::getCurrentlyFocusedComponent()) == nullptr)
        grabKeyboardFocus();
}

bool MainView::keyPressed (const juce::KeyPress& key)
{
    if (! transport.isVisible() || exportPanel != nullptr)
        return false;

    const auto is = [&key] (int code, int modifiers = 0) { return key == juce::KeyPress (code, modifiers, 0); };
    constexpr int ctrl = juce::ModifierKeys::commandModifier, shift = juce::ModifierKeys::shiftModifier;

    if (view.typeToPlay && ! key.getModifiers().isCtrlDown() && ! key.getModifiers().isAltDown())
    {
        const auto letter = juce::CharacterFunctions::toLowerCase ((juce::juce_wchar) key.getKeyCode());
        if (letter == 'z' || letter == 'x')
        {
            typingOctave = juce::jlimit (0, 8, typingOctave + (letter == 'z' ? -1 : 1));
            showMessage ("Your keyboard now starts at C" + juce::String (typingOctave) + ".");
            return true;
        }
        if (juce::String (kTypingKeys).containsChar (letter))
            return true;
    }
    if (notesClicked && dock.isVisible() && dock.getPage() == ViewState::kNotes && dock.getNotes().handleKey (key))
        return true;

    if (is (juce::KeyPress::spaceKey))                              togglePlay();
    else if (is ('r'))                                              toggleRecord();
    else if (is ('l'))                                              session.adjust ([] (Project& p) { p.loopOn = ! p.loopOn; });
    else if (is ('k'))                                              { engine.metronome = ! engine.metronome; session.sendChangeMessage(); }
    else if (is ('s'))                                              timeline.splitAtPlayhead();
    else if (is ('f'))                                              timeline.zoomToFit();
    else if (is (juce::KeyPress::homeKey))                          { if (! session.isRecording()) engine.seek (0); }
    else if (is (juce::KeyPress::deleteKey) || is (juce::KeyPress::backspaceKey))  timeline.deleteSelection();
    else if (key.getKeyCode() >= '1' && key.getKeyCode() < '1' + dock.getNumPages() && ! key.getModifiers().isAnyModifierKeyDown())  view.openDock (key.getKeyCode() - '1');
    else if (is ('s', ctrl))                                        save();
    else if (is ('e', ctrl))                                        chooseExport();
    else if (is ('d', ctrl))                                        timeline.duplicateSelection();
    else if (is ('t', ctrl))                                        timeline.addTrack();
    else if (is ('z', ctrl))                                        session.undo();
    else if (is ('y', ctrl) || is ('z', ctrl | shift))              session.redo();
    else if (key.getTextCharacter() == '+' || key.getTextCharacter() == '=')  timeline.zoom (1.5, (int) (( context.playheadSeconds() - view.scrollSeconds) * view.pixelsPerSecond));
    else if (key.getTextCharacter() == '-')                         timeline.zoom (1.0 / 1.5, (int) ((context.playheadSeconds() - view.scrollSeconds) * view.pixelsPerSecond));
    else
        return false;
    return true;
}

//==============================================================================
void MainView::paint (juce::Graphics& g)
{
    g.fillAll (Colours::ground);
}

void MainView::paintOverChildren (juce::Graphics& g)
{
    // The whole window wears a red edge while recording, so it's visible from across the room.
    if (session.isRecording())
    {
        g.setColour (Colours::record);
        g.drawRect (getLocalBounds(), 2);
    }
}

void MainView::resized()
{
    const bool open = transport.isVisible();
    launcher.setBounds (getLocalBounds());
    if (exportPanel != nullptr)
        exportPanel->setBounds (getLocalBounds());

    timeline.setVisible (open);
    browser.setVisible (open && browserShown);
    columnBar.setVisible (open && browserShown);
    dock.setVisible (open && dockShown);
    rowBar.setVisible (open && dockShown);
    transport.setPanels (browserShown, dockShown);

    auto area = getLocalBounds();
    transport.setBounds (area.removeFromTop (60));
    if (dockShown)
    {
        juce::Component* parts[] = { nullptr, &rowBar, &dock };
        rows.layOutComponents (parts, 3, area.getX(), area.getY(), area.getWidth(), area.getHeight(), true, true);
        area = area.withBottom (rowBar.getY());
    }
    if (browserShown)
    {
        juce::Component* parts[] = { &browser, &columnBar, &timeline };
        columns.layOutComponents (parts, 3, area.getX(), area.getY(), area.getWidth(), area.getHeight(), false, true);
    }
    else
        timeline.setBounds (area);

    const int width = juce::jmin (getWidth() - 40, 640);
    const int lines = juce::jmax (1, (int) std::ceil (juce::GlyphArrangement::getStringWidth (message.getFont(), message.getText()) / (float) (width - 30)));
    message.setBounds (juce::Rectangle<int> (width, 16 + 20 * juce::jmax (lines, juce::StringArray::fromLines (message.getText()).size()))
                           .withCentre ({ getWidth() / 2, 0 }).withBottomY (dockShown && open ? dock.getY() - 14 : getHeight() - 24));
}

} // namespace root
