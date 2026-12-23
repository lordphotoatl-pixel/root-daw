#include "MainView.h"
#include "Controls.h"
#include "Dialogs.h"

namespace root
{

/** Covers the window while files are written, with a progress bar and Cancel. */
class MainView::ExportPanel : public juce::Component, private juce::Thread, private juce::Timer
{
public:
    /** One file to write. Its mix is put together on the message thread just before, because plugins insist on that. */
    struct Job { ExportSettings settings; std::function<RenderMix()> make; };

    ExportPanel (std::vector<Job> j, double sampleRate, std::function<void (std::vector<ExportResult>)> callback)
        : Thread ("Root export"), jobs (std::move (j)), rate (sampleRate), onDone (std::move (callback))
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
        auto area = box.reduced (20, 16);
        g.setColour (Colours::text);
        g.setFont (font (18.0f, Weight::semibold));
        const auto& now = jobs[(size_t) juce::jlimit (0, (int) jobs.size() - 1, current.load())];
        if (jobs.size() > 1)
        {
            g.setFont (font (14.0f));
            g.drawText (juce::String (shownJob + 1) + " of " + juce::String (jobs.size()), area.withHeight (24), juce::Justification::centredRight, false);
            area.removeFromRight (60);
            g.setFont (font (18.0f, Weight::semibold));
        }
        g.drawText ("Exporting " + now.settings.file.getFileName(), area.removeFromTop (24), juce::Justification::centredLeft, true);
    }

    void resized() override
    {
        auto box = getBox().reduced (20, 16).withTrimmedTop (36);
        bar.setBounds (box.removeFromTop (20));
        cancel.setBounds (box.removeFromBottom (30).removeFromRight (90));
    }

private:
    juce::Rectangle<int> getBox() const    { return getLocalBounds().withSizeKeepingCentre (440, 150); }

    void run() override
    {
        for (size_t i = 0; i < jobs.size() && ! threadShouldExit(); ++i)
        {
            current = (int) i;
            struct Made { std::optional<RenderMix> mix; juce::WaitableEvent ready; };
            const auto made = std::make_shared<Made>();
            juce::MessageManager::callAsync ([made, make = jobs[i].make]
            {
                made->mix.emplace (make());
                made->ready.signal();
            });
            while (! made->ready.wait (50))
                if (threadShouldExit())
                    break;
            if (threadShouldExit())
                break;
            auto result = exportMix (std::move (*made->mix), rate, jobs[i].settings, [this, i] (double value)
            {
                progress = ((double) i + value) / (double) jobs.size();
                return ! threadShouldExit();
            });
            const bool failed = result.result.failed();
            results.push_back (std::move (result));
            if (failed)
                break;
        }
        if (results.empty())
            results.push_back ({ juce::Result::fail ("Export cancelled.") });
        finished = true;
    }

    void timerCallback() override
    {
        if (std::exchange (shownJob, current.load()) != current)
            repaint();
        if (finished)
        {
            stopTimer();
            stopThread (10000);
            const auto done = std::move (onDone);   // done deletes this panel, so it mustn't live inside it
            done (std::move (results));
        }
    }

    const std::vector<Job> jobs;
    double rate, progress = 0.0;
    std::function<void (std::vector<ExportResult>)> onDone;
    std::vector<ExportResult> results;
    std::atomic<bool> finished { false };
    std::atomic<int> current { 0 };
    int shownJob = 0;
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
    rows.setItemLayout (2, 304, 600, 346);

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
    transport.onMenu = [this] { showProjectMenu(); };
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
    view.openPlugin = [this] (int device) { pluginWindows.open (device); };
    view.showPlugins = [this] { showSettings (1); };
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
    pluginWindows.closeAll();
    session.stopTransport();
    devices.removeAudioCallback (&engine);
    session.pump();   // finish a take that was still running, so its file is closed properly
}

void MainView::openProject (const juce::File& file)
{
    leaveProject ([this, file]
    {
        if (! Session::getRecoveryFile (file).existsAsFile())
            return showOpened (session.openProject (file), file);
        juce::AlertWindow::showAsync (juce::MessageBoxOptions()
                                          .withIconType (juce::MessageBoxIconType::NoIcon)
                                          .withTitle ("Bring back your unsaved work?")
                                          .withMessage ("Root closed before the latest changes to " + file.getFileNameWithoutExtension() + " were saved. It kept a copy.")
                                          .withButton ("Bring it back")
                                          .withButton ("Open the last saved version")
                                          .withButton ("Cancel")
                                          .withAssociatedComponent (this),
                                      [safe = SafePointer<MainView> (this), file] (int button)
        {
            if (safe != nullptr && button != 0)
                safe->showOpened (safe->session.openProject (file, button == 1), file);
        });
    });
}

void MainView::showOpened (const juce::Result& result, const juce::File& file)
{
    if (result.failed())
    {
        showStage (false);
        return launcher.showError (result.getErrorMessage());
    }
    launcher.remember (file);
    showStage (true);
}

void MainView::showStage (bool projectOpen)
{
    session.stopTransport();
    pluginWindows.closeAll();
    view.selectedClip = 0;
    view.selectedClips.clear();
    view.automationShown.clear();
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
    if (exportPanel != nullptr || asking)
        return;
    session.capturePlugins();
    if (! transport.isVisible() || ! session.hasUnsavedChanges())
        return action();
    asking = true;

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
        asking = false;
        if (button == 2)
            session.discardRecovery();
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

    showExportOptions (*this, settings, p, [safe = SafePointer<MainView> (this)] (ExportPlan plan)
    {
        if (safe == nullptr)
            return;
        auto& self = *safe;
        const auto extension = getExtension (plan.settings.format);
        const auto folder = self.session.getProjectFile().getParentDirectory();
        const auto songName = self.session.getProjectFile().getFileNameWithoutExtension();
        if (plan.mix)
        {
            self.chooser = std::make_unique<juce::FileChooser> ("Export the mix", folder.getChildFile (songName + " mix" + extension), "*" + extension);
            self.chooser->launchAsync (juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles | juce::FileBrowserComponent::warnAboutOverwriting,
                                       [&self, plan, extension] (const juce::FileChooser& result)
            {
                // Added rather than replaced, so "Song v1.2" keeps its ".2".
                const auto file = result.getResult();
                if (file != juce::File())
                    self.startExport (plan, file.hasFileExtension (extension) ? file : file.getSiblingFile (file.getFileName() + extension));
            });
        }
        else
        {
            self.chooser = std::make_unique<juce::FileChooser> ("Where should the folder of tracks go?", folder);
            self.chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectDirectories, [&self, plan, songName, extension] (const juce::FileChooser& result)
            {
                if (result.getResult() != juce::File())
                    self.startExport (plan, result.getResult().getChildFile (songName + extension));
            });
        }
    });
}

void MainView::startExport (const ExportPlan& plan, const juce::File& file)
{
    session.stopTransport();
    session.capturePlugins();
    const auto song = std::make_shared<const Project> (session.getProject());
    const double rate = engine.getSampleRate();
    std::vector<ExportPanel::Job> jobs;
    if (plan.mix)
    {
        auto e = plan.settings;
        e.file = file;
        jobs.push_back ({ e, [this, song, rate] { return buildMix (*song, session.getPool(), rate); } });
    }
    juce::File folder;
    if (plan.tracks)
    {
        folder = file.getSiblingFile (file.getFileNameWithoutExtension() + " tracks");
        if (const auto made = folder.createDirectory(); made.failed())
            return showMessage ("Root couldn't make a folder for the tracks. " + made.getErrorMessage());
        int number = 0;
        for (const int id : getStemTracks (*song))
        {
            auto e = plan.settings;
            e.loudness.reset();
            e.file = folder.getChildFile (juce::String (++number).paddedLeft ('0', 2) + " " + juce::File::createLegalFileName (song->findTrack (id)->name) + getExtension (e.format));
            jobs.push_back ({ e, [this, song, rate, id] { return buildMix (isolateTrack (*song, id), session.getPool(), rate); } });
        }
    }
    if (jobs.empty())
        return showMessage ("There's nothing to export: every track is empty or muted.");

    exportPanel = std::make_unique<ExportPanel> (std::move (jobs), rate, [this, plan, file, folder] (std::vector<ExportResult> outcomes)
    {
        juce::String text;
        const auto& first = outcomes.front();
        const auto& last = outcomes.back();
        if (last.result.failed())
            text = last.result.getErrorMessage();
        else
        {
            if (plan.mix)
            {
                text = "Exported to " + file.getFullPathName() + ". Loudness " + juce::String (first.loudness, 1) + " LUFS, true peak " + juce::String (first.truePeakDb, 1) + " dB.";
                if (! plan.settings.loudness.has_value() && first.peak > 1.0f && plan.settings.bitsPerSample != 32)
                    text = "Exported " + file.getFileName() + ", but it clips: the mix peaks " + juce::String (juce::Decibels::gainToDecibels (first.peak), 1)
                             + " dB over the limit. Turn the master down, or choose a loudness when you export.";
            }
            if (plan.tracks)
                text += (text.isEmpty() ? "" : "\n") + juce::String ("The tracks are in ") + folder.getFullPathName();
        }
        exportPanel.reset();
        showMessage (text);
    });
    addAndMakeVisible (*exportPanel);
    exportPanel->setBounds (getLocalBounds());
}

void MainView::showSettings (int page)
{
    if (session.isRecording())
        return showMessage ("Stop recording first.");
    showSettingsWindow (*this, devices, page);
}

void MainView::showProjectMenu()
{
    const bool canEdit = ! session.isRecording();
    juce::PopupMenu menu, versions;
    menu.addItem ("Save    Ctrl+S", session.hasUnsavedChanges(), false, [this] { save(); });
    menu.addItem ("Save a copy...", canEdit, false, [this]
    {
        askForText (this, "Name the copy", session.getProject().name + " 2", "Save a copy", [safe = SafePointer<MainView> (this)] (const juce::String& name)
        {
            if (safe == nullptr)
                return;
            const auto folder = safe->session.getProjectFile().getParentDirectory().getParentDirectory();
            const auto result = safe->session.saveCopy (folder, name);
            safe->showMessage (result.wasOk() ? "Saved a copy in " + folder.getChildFile (name).getFullPathName() + ". You're still working on the original." : result.getErrorMessage());
        });
    });
    for (const auto& backup : session.getBackups())
    {
        const auto when = backup.getLastModificationTime();
        versions.addItem (when.toString (true, true, false), canEdit, false, [this, backup]
        {
            const auto result = session.restoreBackup (backup);
            showMessage (result.wasOk() ? "This is the song as it was then. Undo brings back where you were." : result.getErrorMessage());
        });
        if (versions.getNumItems() >= 20)
            break;
    }
    menu.addSubMenu ("Go back to an earlier version", versions, versions.getNumItems() > 0);
    menu.addItem ("Show the project's folder", [this] { session.getProjectFile().revealToUser(); });
    menu.addSeparator();
    menu.addItem ("Keyboard shortcuts    F1", [this] { showShortcuts (*this); });
    menu.addItem ("Settings", canEdit, false, [this] { showSettings(); });
    menu.addItem ("About Root", canEdit, false, [this] { showSettings (2); });
    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (transport.getMenuButton()).withDeletionCheck (*this));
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
    // When a dialog closes, the keyboard goes to the window around this view or to nothing at all, and the
    // shortcuts would do nothing until the next click.
    const auto* focused = getCurrentlyFocusedComponent();
    if (transport.isVisible() && (focused == nullptr || focused == getTopLevelComponent()) && getNumCurrentlyModalComponents() == 0 && juce::Process::isForegroundProcess())
        grabKeyboardFocus();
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
    dockClicked = e.originalComponent != nullptr && dock.isParentOf (e.originalComponent);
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
    if (dockClicked && dock.isVisible() && dock.handleKey (key))
        return true;

    if (is (juce::KeyPress::spaceKey))                              togglePlay();
    else if (is ('r'))                                              toggleRecord();
    else if (is ('l'))                                              session.adjust ([] (Project& p) { p.loopOn = ! p.loopOn; });
    else if (is ('k'))                                              { engine.metronome = ! engine.metronome; session.sendChangeMessage(); }
    else if (is ('s'))                                              timeline.splitAtPlayhead();
    else if (is ('f'))                                              timeline.zoomToFit();
    else if (is ('m'))                                              timeline.addMarkerAtPlayhead();
    else if (is ('a'))                                              session.setWritingAutomation (! session.isWritingAutomation());
    else if (key.getTextCharacter() == ',')                         timeline.jumpToMarker (-1);
    else if (key.getTextCharacter() == '.')                         timeline.jumpToMarker (1);
    else if (is (juce::KeyPress::F1Key))                            showShortcuts (*this);
    else if (is ('c', ctrl))                                        timeline.copySelection (false);
    else if (is ('x', ctrl))                                        { if (! session.isRecording()) timeline.copySelection (true); }
    else if (is ('v', ctrl))                                        timeline.paste();
    else if (is ('a', ctrl))                                        timeline.selectAll();
    else if (is ('g', ctrl))                                        timeline.addGroupTrack();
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
