#include "MainView.h"
#include "engine/AutoMix.h"
#include "Controls.h"
#include "Dialogs.h"
#if JUCE_MAC
 #include "MacWindow.h"
#endif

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
        g.fillAll (juce::Colours::black.withAlpha (0.55f));
        const auto box = getBox();
        g.setColour (lookOf (currentApp()).dark);
        g.fillRoundedRectangle (box.toFloat(), 22.0f);
        glass::draw (g, box.toFloat(), 22.0f, glass::Piece::pedal, juce::Colours::white, 0.06f);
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

/** Over everything while auto mix listens. */
class MainView::MixPanel : public juce::Component, private juce::Thread, private juce::Timer
{
public:
    MixPanel (Session& session, Project p, double sampleRate, std::function<void (std::vector<AutoMix::Advice>)> callback)
        : Thread ("Root auto mix"), project (std::move (p)), rate (sampleRate), done (std::move (callback)),
          make ([&session] (const Project& what, double r) { return buildMix (what, session.getPool(), r); })
    {
        addAndMakeVisible (bar);
        addAndMakeVisible (cancel);
        cancel.onClick = [this] { signalThreadShouldExit(); cancel.setEnabled (false); };
        startThread();
        startTimerHz (20);
    }
    ~MixPanel() override    { stopThread (20000); }

    void paint (juce::Graphics& g) override
    {
        g.fillAll (juce::Colours::black.withAlpha (0.55f));
        const auto box = getBox();
        g.setColour (lookOf (currentApp()).dark);
        g.fillRoundedRectangle (box.toFloat(), 22.0f);
        glass::draw (g, box.toFloat(), 22.0f, glass::Piece::pedal, juce::Colours::white, 0.06f);
        g.setColour (Colours::text);
        g.setFont (font (18.0f, Weight::semibold));
        g.drawText ("Listening to every track", box.reduced (20, 16).removeFromTop (24), juce::Justification::centredLeft, true);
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
        // Plugins insist on being made on the message thread.
        const auto build = [this] (const Project& what) -> std::optional<RenderMix>
        {
            struct Made { std::optional<RenderMix> mix; juce::WaitableEvent ready; };
            const auto made = std::make_shared<Made>();
            juce::MessageManager::callAsync ([made, make = make, rate = rate, what = std::make_shared<Project> (what)]
            {
                made->mix.emplace (make (*what, rate));
                made->ready.signal();
            });
            while (! made->ready.wait (20))
                if (threadShouldExit())
                    return {};
            return std::move (made->mix);
        };
        result = AutoMix::listen (project, rate, build, [this] (double value) { progress = value; return ! threadShouldExit(); });
        stopped = threadShouldExit();
        finished = true;
    }
    void timerCallback() override
    {
        if (! finished)
            return;
        stopTimer();
        stopThread (20000);
        const auto then = std::move (done);    // it deletes this panel, so it mustn't live inside it
        then (stopped ? std::vector<AutoMix::Advice>() : std::move (result));
    }

    const Project project;
    const double rate;
    double progress = 0.0;
    std::function<void (std::vector<AutoMix::Advice>)> done;
    const std::function<RenderMix (const Project&, double)> make;
    std::vector<AutoMix::Advice> result;
    std::atomic<bool> finished { false }, stopped { false };
    juce::ProgressBar bar { progress };
    juce::TextButton cancel { "Cancel" };
};

void MainView::autoMix()
{
    if (! open || exportPanel != nullptr)
        return;
    if (session.isRecording())
        return showMessage ("Stop recording first.");
    const auto& tracks = session.getProject().tracks;
    if (std::none_of (tracks.begin(), tracks.end(), [] (const Track& t) { return ! t.isGroup && ! t.mute && ! t.clips.empty(); }))
        return showMessage ("There's nothing to mix yet: every track is empty or muted.");
    session.stopTransport();
    session.capturePlugins();
    exportPanel = std::make_unique<MixPanel> (session, session.getProject(), engine.getSampleRate(), [this] (std::vector<AutoMix::Advice> all)
    {
        exportPanel.reset();
        if (all.empty())
            return showMessage ("Auto mix stopped. Nothing was changed.");
        session.edit ([&] (Project& p) { AutoMix::apply (p, all); });
        const auto strips = std::count_if (all.begin(), all.end(), [] (const auto& advice) { return advice.strip.has_value(); });
        showMessage (juce::String (all.size()) + (all.size() == 1 ? " track is" : " tracks are") + " mixed: levels and panning" + (strips > 0 ? ", with EQ and compression on " + juce::String (strips) : juce::String()) + ". Undo puts everything back.");
    });
    addAndMakeVisible (*exportPanel);
    exportPanel->setBounds (getLocalBounds());
}

//==============================================================================
MainView::MainView (juce::AudioDeviceManager& d, juce::PropertiesFile& s) : GlassView (App::root), devices (d), settings (s)
{
    glass::setLively (settings.getBoolValue ("lively", true));
    addMouseListener (this, true);   // see mouseUp
    addAndMakeVisible (launcher);
    addAndMakeVisible (titleBar);
    addChildComponent (transport);
    addChildComponent (sidebar);
    for (auto* page : pages)
    {
        addChildComponent (page);
        page->onLayout = [this, page] (bool live) { if (page->isVisible()) repaintGlass (live); };
    }
    addChildComponent (help);
    help.onLayout = [this] (bool live) { if (helpShown) repaintGlass (live); };
    help.onClose = [this] { closeHelp(); };
    help.onGuide = [this] { closeHelp(); setGuide (true); walkThrough(); };
    help.onShortcuts = [this] { showShortcuts (*this); };
    Guide::setOn (settings.getBoolValue ("guide", true));
    Guide::onTurnedOff = [this] { setGuide (false); };
    controls.onlyInside = [this] { return exportPanel.get(); };
    fleet.onSettled = [this] { rememberWindows(); };

    message.setFont (font (15.5f));
    message.setJustificationType (juce::Justification::centredLeft);
    message.setColour (juce::Label::backgroundColourId, juce::Colour (0xf20c1211));
    message.setColour (juce::Label::outlineColourId, juce::Colours::white.withAlpha (0.35f));
    message.setBorderSize ({ 6, 14, 6, 14 });
    message.setInterceptsMouseClicks (true, false);
    addChildComponent (message);

    launcher.onTemplates = [this] { chooseTemplate(); };
    launcher.onCreate = [this] (const juce::File& folder, const juce::String& name)
    {
        if (const auto result = session.createProject (folder, name); result.failed())
            return launcher.showError (result.getErrorMessage());
        launcher.remember (session.getProjectFile());
        showStage (true);
    };
    launcher.onOpen = [this] (const juce::File& file) { openProject (file); };

    transport.onPlay = [this] { togglePlay(); };
    transport.onStop = [this] { session.stopTransport(); };
    transport.onRecord = [this] { toggleRecord(); };
    transport.onExport = song.onExport = [this] { chooseExport(); };
   #if JUCE_MAC
    mac::whenKeysChange ([safe = juce::Component::SafePointer<MainView> (this)] { if (safe != nullptr) safe->keyStateChanged (false); });
   #endif
    transport.onTyping = [this] { setTyping (! view.typeToPlay); };
    transport.onLatencyLimit = [this] (int samples)
    {
        settings.setValue ("lowLatencyLimit", samples);
        session.setLowLatencyLimit (samples);
    };
    applyRecordingSettings (context, settings);
    titleBar.onSave = [this] { save(); };
    titleBar.onSettings = [this] { showSettings(); };
    titleBar.onGuide = [this] { setGuide (! Guide::isOn()); if (Guide::isOn()) walkThrough(); };
    sidebar.onHelp = [this] { showHelp (getApp()); };
    titleBar.onMenu = [this] { showProjectMenu(); };
    titleBar.onToggleSide = [this] { sideShown = ! sideShown; resized(); };
    titleBar.onToggleDock = [this] { song.toggleDock(); resized(); };
    sidebar.onApp = [this] (App app) { showApp (app); };
    sidebar.onPop = [this] (App app)
    {
        if (isApart (app))
            putBack (app);
        else
            takeOut (app);
    };
    sidebar.onPopAll = [this]
    {
        if (isApart (App::kiln) && isApart (App::echo) && isApart (App::stomp))
            putAllBack();
        else
            takeAllOut();
    };
    sidebar.onPull = [this] (App app, juce::Point<int> mouse) { pull (app, mouse); };
    sidebar.onPullEnd = [this]
    {
        pulling = false;
        fleet.endDrag();
    };
    sidebar.getBrowser().onChosen = [this] (const juce::File& file)
    {
        if (! session.isRecording())
            session.importFiles ({ file }, view.selectedTrack, context.playheadSeconds());
    };
    view.openDock = [this] (int page) { openPart (page); };
    view.autoMix = [this] { autoMix(); };
    view.openPlugin = [this] (int device) { pluginWindows.open (device); };
    view.showPlugins = [this] { showSettings (kPluginsPage); };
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
    closeWindows();
    session.stopTransport();
    devices.removeAudioCallback (&engine);
    session.pump();   // finish a take that was still running, so its file is closed properly
}

void MainView::openProject (const juce::File& file)
{
    leaveProject ([this, file]
    {
        if (file != held && ! juce::InterProcessLock (nameOfHold (file)).enter (0))
        {
            const auto problem = file.getFileNameWithoutExtension() + " is open in another Root. Close it there first.";
            return open ? showMessage (problem) : launcher.showError (problem);
        }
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

juce::String MainView::nameOfHold (const juce::File& song)
{
    auto path = song.getFullPathName();
    if (! juce::File::areFileNamesCaseSensitive())
        path = path.toLowerCase();
    return "Root song " + juce::String::toHexString (path.hashCode64());
}

void MainView::showOpened (const juce::Result& result, const juce::File& file)
{
    if (result.failed())
    {
        showStage (false);
        return launcher.showError (result.getErrorMessage());
    }
    if (! session.isTemplate())
        launcher.remember (file);
    showStage (true);
    if (session.isTemplate())
        showMessage ("You're changing the template " + session.getProject().name + ". Save it and it's like this from now on.");
}

//==============================================================================
void MainView::chooseTemplate()
{
    if (session.isRecording())
        return showMessage ("Stop recording first.");
    TemplateActions actions;
    actions.onStart = [safe = SafePointer<MainView> (this)] (const TemplateInfo& info, Project start)
    {
        if (safe == nullptr)
            return;
        const auto folder = safe->launcher.getProjectsFolder();
        auto name = safe->open ? juce::String() : safe->launcher.getTypedName();
        if (name.isEmpty())
            name = folder.getNonexistentChildFile (juce::File::createLegalFileName (info.name), {}, true).getFileName();
        askForText (safe, "Name the new song", name, "Start", [safe, folder, start = std::move (start)] (const juce::String& typed)
        {
            if (safe != nullptr)
                safe->leaveProject ([safe, folder, typed, start] { safe->startFrom (folder, typed, start); });
        });
    };
    actions.onEdit = [safe = SafePointer<MainView> (this)] (const TemplateInfo& info)
    {
        if (safe != nullptr)
            safe->editTemplate (info);
    };
    if (open)
        actions.onAdd = [safe = SafePointer<MainView> (this)] (const TemplateInfo& info, Project from, const std::vector<juce::String>& parts, bool replace)
        {
            if (safe == nullptr)
                return;
            int first = 0;
            if (const auto result = safe->session.addParts (std::move (from), parts, replace, &first); result.failed())
                return safe->showMessage (result.getErrorMessage());
            if (first != 0)
                safe->view.select (first, 0);
            safe->showApp (App::root);
            safe->showMessage ((parts.size() == 1 ? parts.front() + " from " : juce::String (parts.size()) + " parts of ") + info.name + (parts.size() == 1 ? " is" : " are") + " in your song. Undo takes " + (parts.size() == 1 ? "it" : "them") + " out again.");
        };
    showTemplates (*this, context, launcher.getTemplatesFolder(), std::move (actions));
}

void MainView::startFrom (const juce::File& folder, const juce::String& name, const Project& start)
{
    if (const auto result = session.createProject (folder, name, start); result.failed())
        return open ? showMessage (result.getErrorMessage()) : launcher.showError (result.getErrorMessage());
    launcher.remember (session.getProjectFile());
    showStage (true);
    // Everything's there but the artist: the first empty track for a voice is ready to record.
    for (const auto& track : session.getProject().tracks)
        if (! track.isGroup && ! track.hasInstrument() && track.clips.empty())
        {
            const int id = track.id;
            session.setSwitch (id, [] (Track& t) { t.armed = true; });
            view.select (id, 0);
            return showMessage (session.getProject().findTrack (id)->name + " is ready to record. Press R when you are.");
        }
}

void MainView::editTemplate (const TemplateInfo& info)
{
    if (info.isOwn() && info.file.hasFileExtension ("root"))
        return openProject (info.file);
    // One that comes with Root, or one from before they kept their music: a copy of it takes its place.
    leaveProject ([this, info]
    {
        Project project;
        auto result = Templates::read (info, project);
        const auto folder = launcher.getTemplatesFolder();
        if (result.wasOk())
            result = folder.createDirectory();
        if (result.wasOk())
            result = session.createProject (folder, info.name, std::move (project));
        showOpened (result, session.getProjectFile());
    });
}

void MainView::saveAsTemplate()
{
    showSaveTemplate (*this, context, launcher.getTemplatesFolder(), [safe = SafePointer<MainView> (this)] (const juce::Result& result, const juce::String& name)
    {
        if (safe != nullptr)
            safe->showMessage (result.wasOk() ? name + " is a template now. Find it under Templates (F3) whenever you start a song." : result.getErrorMessage());
    });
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
    open = projectOpen;
    if (const auto song = open ? session.getProjectFile() : juce::File(); song != held)
    {
        held = song;
        hold = open ? std::make_unique<juce::InterProcessLock> (nameOfHold (song)) : nullptr;
        if (hold != nullptr)
            hold->enter (0);
    }
    launcher.setVisible (! open);
    helpShown = false;
    help.setVisible (false);
    transport.setVisible (open);
    titleBar.setSongOpen (open);
    showApp (App::root);
    if (open)
        openWindows();
    else
        closeWindows();
    if (open && wanted.has_value())
        showApp (*std::exchange (wanted, {}));
    view.sendChangeMessage();
    if (projectOpen)
        grabKeyboardFocus();
    else if (isShowing())
        launcher.focusName();
}

juce::String MainView::getScreen() const    { return open ? lookOf (getApp()).name : "Start"; }

void MainView::showHelp (App app, const juce::String& chapter)
{
    if (exportPanel != nullptr)
        return;
    helpShown = true;
    guide.endWalk();
    launcher.setVisible (false);
    for (size_t i = 0; i < pages.size(); ++i)
        if (! isApart ((App) i))
            pages[i]->setVisible (false);
    sidebar.showHelp();
    help.open (app, chapter);
    help.setVisible (true);
    resized();
    if (auto* top = getTopLevelComponent())
        top->toFront (true);
}

void MainView::closeHelp()
{
    if (! std::exchange (helpShown, false))
        return;
    help.setVisible (false);
    launcher.setVisible (! open);
    if (open)
        return showApp (getApp());
    resized();
    repaint();
}

void MainView::setGuide (bool on)
{
    Guide::setOn (on);
    settings.setValue ("guide", on);
    if (! on)
        guide.endWalk();
}

void MainView::walkThrough()
{
    const auto screen = getScreen();
    auto seen = juce::StringArray::fromTokens (settings.getValue ("guideSeen"), true);
    seen.addIfNotAlreadyThere (screen);
    settings.setValue ("guideSeen", seen.joinIntoString (" "));
    if (helpShown)
        closeHelp();

    const auto over = [this] (juce::Component& c) { return [this, safe = SafePointer<juce::Component> (&c)] { return safe != nullptr && safe->isShowing() ? getLocalArea (safe, safe->getLocalBounds()).expanded (4) : juce::Rectangle<int>(); }; };
    // The panels of a page, in the order it lays them out.
    const auto panel = [this] (int which)
    {
        return [this, which]
        {
            const auto& page = open ? *pages[(size_t) getApp()] : (juce::Component&) launcher;
            const auto& its = open ? pages[(size_t) getApp()]->getSlabs() : launcher.getSlabs();
            return juce::isPositiveAndBelow (which, (int) its.size()) ? its[(size_t) which].area.toNearestInt() + page.getPosition() : juce::Rectangle<int>();
        };
    };
    std::vector<Guide::Step> steps;
    if (! open)
        steps = { { "Welcome to Root", "This is where songs get made. A few steps show you where everything is. Leave whenever you like: the question mark at the top starts it again.", {} },
                  { "Start a song", "Type a name and press Create project for an empty one. Start from a template gives you a finished beat to record over: 50 come with Root, and you can listen first.", panel (3) },
                  { "Go on with one", "The songs you opened last are here. Open a project finds any other.", panel (4) },
                  { "Guide and settings", "The question mark turns this guide on and off. Next to it are the settings, where you choose your microphone and speakers.", over (titleBar) } };
    else if (getApp() == App::root)
        steps = { { "Four programs, one song", "Root records and mixes. Kiln has the instruments and effects, Echo looks after voices and Stomp has pedals, amps and things to play. Help has a book for each.", over (sidebar) },
                  { "Play and record", "Stop, play and record are on the left, then the loop and the metronome. Further on you set the tempo, the grid and the key of the song. Export is at the end.", over (transport) },
                  { "Your song", "Every track is a row and every recording a block you can move, cut and stretch. Drag along the numbers at the top to move through the song. Press R on a track, then the red button, to record on it.",
                    [this, panel] { return panel (song.isDockShown() ? 2 : 1)(); } },
                  { "Mix it", "A fader for every track, with the Mix Bus at the right. The tabs above switch to the notes of a clip and to mastering.", [this, panel] { return song.isDockShown() ? panel (1)() : juce::Rectangle<int>(); } },
                  { "One track up close", "What the chosen track records from, where it plays to, and the machines its sound goes through.", panel (0) },
                  { "Point at anything", "While the guide is on, whatever you point at lights up and tells you what it does. Press F4 or the question mark to turn it off.", {} } };
    else if (getApp() == App::kiln)
        steps = { { "Every machine", "Search by name or by what it does. Double-click one to put it on the chosen track, or drag it there.", panel (0) },
                  { "The one you're working on", "All its knobs. Drag up and down to turn one, and double-click to put it back. A and B hold two versions to compare.", panel (3) },
                  { "The chain", "The sound runs through these from left to right. Drag them into another order, or press a light to leave one out.", panel (2) },
                  { "Keys to play", "Click them, use a MIDI keyboard, or press F2 to play from the keyboard you type on.", panel (1) } };
    else if (getApp() == App::echo)
        steps = { { "Every note you sang", "Drag a note to the pitch you meant. Correct moves all of them into the key of the song.", panel (1) },
                  { "The room around the voice", "Echoes in time with the song, and a space to sing in.", panel (0) },
                  { "The voice itself", "The sliders a singer reaches for first. Double-click one to put it back.", panel (2) },
                  { "Takes", "Everything you've recorded on this track. Drag across the best lines and they're joined into one. Machines shows what the voice goes through.", panel (3) } };
    else
        steps = { { "Pedals, amps and instruments", "Search, then double-click one to put it on the board.", panel (0) },
                  { "The board", "Your pedals, joined by cables from left to right. Press a footswitch to turn one on or off.", panel (1) },
                  { "The amp", "Where most of a guitar's sound is made, with the speaker and the microphone in front of it.", panel (2) },
                  { "Play it", "Strings, keys or pads for whatever is on the track. Click them, or press F2 and use your keyboard.", panel (3) } };
    guide.walk (std::move (steps));
}

void MainView::startIn (App app, bool songIsComing)
{
    if (auto* top = findParentComponentOfClass<GlassWindow>())
    {
        top->setMinimised (false);
        top->toFront (true);
    }
    if (open && ! songIsComing)
        return showApp (app);
    wanted = app;
    if (app != App::root && ! songIsComing)
        showMessage ("Open a song or start a new one, and " + juce::String (lookOf (app).name) + " opens with it.");
}

void MainView::showApp (App app)
{
    if (isApart (app))
    {
        auto& its = *apart[(size_t) app];
        its.setMinimised (false);
        its.toFront (true);
        its.program->grabKeyboardFocus();
        return;
    }
    if (window != nullptr && fleet.size() > 1 && ! window->isActiveWindow())
        window->toFront (true);
    helpShown = false;
    help.setVisible (false);
    setApp (app);
    setActive (app);
    for (size_t i = 0; i < pages.size(); ++i)
        if (! isApart ((App) i))
            pages[i]->setVisible (open && i == (size_t) app);
    sidebar.show (app);
    resized();
    // Glass takes its light from the open program, so all of it changes.
    if (auto* top = getTopLevelComponent())
        top->repaint();
    view.sendChangeMessage();
}

//==============================================================================
static juce::String placeKey (App app)    { return "window." + juce::String (lookOf (app).name); }

void MainView::attachTo (GlassWindow& w)
{
    window = &w;
    fleet.add (w, 0);
}

GlassView& MainView::getActiveView()
{
    for (auto& its : apart)
        if (its != nullptr && its->isActiveWindow())
            return *its->program;
    return *this;
}

void MainView::takeOut (App app, std::optional<juce::Rectangle<int>> place)
{
    if (! open || app == App::root || isApart (app) || exportPanel != nullptr)
        return;
    if (getApp() == app)
        showApp (App::root);
    auto& page = *pages[(size_t) app];
    auto& its = apart[(size_t) app];
    const auto where = place.value_or (findPlaceFor (app));
    its = std::make_unique<ProgramWindow> (context, app, page, where);
    auto& shown = *its->program;
    shown.addMouseListener (this, true);    // see mouseUp
    shown.onKey = [this] (const juce::KeyPress& key) { return keyPressed (key); };
    shown.onKeyState = [this] { keyStateChanged (false); };
    shown.bar.onPlay = [this] { togglePlay(); };
    shown.bar.onStop = [this] { session.stopTransport(); };
    shown.bar.onRecord = [this] { toggleRecord(); };
    shown.bar.onTyping = [this] { setTyping (! view.typeToPlay); };
    shown.bar.onBack = [this, app] { putBack (app); };
    fleet.add (*its, (int) app);
    sidebar.setApart (app, true);
    view.sendChangeMessage();
    rememberWindows();
}

void MainView::putBack (App app)
{
    if (! isApart (app))
        return;
    rememberWindows();
    settings.setValue (placeKey (app), settings.getValue (placeKey (app)).replace ("open", "closed"));
    fleet.remove ((int) app);
    auto& page = *pages[(size_t) app];
    addChildComponent (page);
    page.onLayout = [this, &page] (bool live) { if (page.isVisible()) repaintGlass (live); };
    page.setVisible (false);
    // The button that was pressed may be on that window, so it goes a moment later.
    juce::MessageManager::callAsync ([its = std::shared_ptr<ProgramWindow> (std::move (apart[(size_t) app]))] {});
    sidebar.setApart (app, false);
    if (message.getParentComponent() != this)
        addChildComponent (message);
    showApp (app);
}

void MainView::takeAllOut()
{
    if (! open || window == nullptr || exportPanel != nullptr)
        return;
   #if JUCE_MAC
    // A window that fills the screen has a desktop of its own there, and takes a moment to leave it.
    bool leaving = false;
    for (auto* its : std::initializer_list<GlassWindow*> { window, apart[1].get(), apart[2].get(), apart[3].get() })
        if (its != nullptr && its->isFullScreen())
        {
            its->setFullScreen (false);
            leaving = true;
        }
    if (leaving)
    {
        juce::Timer::callAfterDelay (1500, [safe = juce::Component::SafePointer<MainView> (this)] { if (safe != nullptr) safe->takeAllOut(); });
        return;
    }
   #endif
    if (! window->isFullScreen() && ! settings.containsKey ("window.alone"))
        settings.setValue ("window.alone", window->getBounds().toString());
    const auto* display = juce::Desktop::getInstance().getDisplays().getDisplayForRect (window->getScreenBounds());
    if (display == nullptr)
        return;
    for (const auto app : { App::kiln, App::echo, App::stomp })
        takeOut (app);
    fleet.tile (display->userBounds.toNearestInt());
}

void MainView::putAllBack()
{
    for (const auto app : { App::kiln, App::echo, App::stomp })
        putBack (app);
    showApp (App::root);
    const auto before = juce::Rectangle<int>::fromString (settings.getValue ("window.alone"));
    settings.removeValue ("window.alone");
    if (window != nullptr && before.getWidth() > 300)
        window->setBounds (before);
}

void MainView::pull (App app, juce::Point<int> mouse)
{
    if (! open)
        return;
    if (! std::exchange (pulling, true))
    {
        // It comes out under the mouse, held by the top.
        const auto size = findPlaceFor (app);
        takeOut (app, size.withPosition (mouse.x - juce::jmin (300, size.getWidth() / 3), mouse.y - 20));
        if (isApart (app))
            fleet.startDrag (*apart[(size_t) app], mouse);
    }
    fleet.drag (mouse);
}

juce::Rectangle<int> MainView::findPlaceFor (App app) const
{
    const auto& displays = juce::Desktop::getInstance().getDisplays();
    const auto words = juce::StringArray::fromTokens (settings.getValue (placeKey (app)), " ", {});
    if (words.size() == 5)
    {
        const juce::Rectangle<int> last (words[1].getIntValue(), words[2].getIntValue(), words[3].getIntValue(), words[4].getIntValue());
        // Only where there's still a screen, and with its top in reach.
        for (const auto& display : displays.displays)
            if (last.getWidth() >= 300 && last.getHeight() >= 200 && display.userBounds.contains (last.toFloat().getCentreX(), (float) last.getY() + 12.0f))
                return last;
    }
    const auto root = window != nullptr ? window->getBounds() : juce::Rectangle<int> (100, 100, 1480, 880);
    const auto* display = displays.getDisplayForRect (root);
    const auto screen = display != nullptr ? display->userBounds.toNearestInt() : root;
    const juce::Point<int> size (juce::jmin (1180, screen.getWidth()), juce::jmin (760, screen.getHeight())), least (ProgramView::kSmallestWidth * 3 / 4, ProgramView::kSmallestHeight * 3 / 4);
    // Against a side of Root's window that has room, or else on top of it.
    if (const int room = screen.getRight() - root.getRight(); room >= least.x)
        return { root.getRight(), root.getY(), juce::jmin (room, size.x), juce::jmin (root.getHeight(), screen.getBottom() - root.getY()) };
    if (const int room = root.getX() - screen.getX(); room >= least.x)
        return { root.getX() - juce::jmin (room, size.x), root.getY(), juce::jmin (room, size.x), juce::jmin (root.getHeight(), screen.getBottom() - root.getY()) };
    const int step = 36 * (int) app;
    return juce::Rectangle<int> (root.getX() + 160 + step, root.getY() + 20 + step, size.x, size.y).constrainedWithin (screen);
}

void MainView::rememberWindows()
{
    if (window != nullptr)
        settings.setValue ("window", window->getWindowStateAsString());
    for (const auto app : { App::kiln, App::echo, App::stomp })
        if (const auto& its = apart[(size_t) app]; its != nullptr && ! its->isFullScreen() && ! its->isMinimised())
        {
            const auto b = its->getBounds();
            settings.setValue (placeKey (app), "open " + juce::String (b.getX()) + " " + juce::String (b.getY()) + " " + juce::String (b.getWidth()) + " " + juce::String (b.getHeight()));
        }
}

void MainView::openWindows()
{
    for (const auto app : { App::kiln, App::echo, App::stomp })
        if (settings.getValue (placeKey (app)).startsWith ("open"))
            takeOut (app);
}

void MainView::closeWindows()
{
    rememberWindows();
    for (const auto app : { App::kiln, App::echo, App::stomp })
    {
        if (! isApart (app))
            continue;
        fleet.remove ((int) app);
        auto& page = *pages[(size_t) app];
        addChildComponent (page);
        page.setVisible (false);
        page.onLayout = [this, &page] (bool live) { if (page.isVisible()) repaintGlass (live); };
        apart[(size_t) app].reset();
        sidebar.setApart (app, false);
    }
    addChildComponent (message);
}

void MainView::openPart (int page)
{
    if (! open)
        return;
    switch (page)
    {
        case ViewState::kMixer: case ViewState::kNotes:
            song.showDock (page);
            return showApp (App::root);
        case ViewState::kMastering:
            song.showDock (2);
            return showApp (App::root);
        case ViewState::kInstruments:
            kiln.showInstruments();
            return showApp (App::kiln);
        case ViewState::kKiln:    return showApp (App::kiln);
        case ViewState::kStomp:   return showApp (App::stomp);
        case ViewState::kTakes:
            echo.showTakes();
            return showApp (App::echo);
        default:                  return showApp (App::echo);
    }
}

void MainView::leaveProject (std::function<void()> action)
{
    if (session.isRecording())
        return showMessage ("Stop recording first.");
    if (exportPanel != nullptr || asking)
        return;
    session.capturePlugins();
    if (! open || ! session.hasUnsavedChanges())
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
juce::String MainView::startPlaying()
{
    if (! open)
        return "Open a song in Root first.";
    if (exportPanel != nullptr)
        return "Root is busy exporting.";
    if (devices.getCurrentAudioDevice() == nullptr)
        return "Root has no audio device to play through. Pick one in Audio settings.";
    engine.play();
    return {};
}

void MainView::togglePlay()
{
    if (exportPanel != nullptr)
        return;
    if (engine.isPlaying())
        session.stopTransport();
    else if (const auto problem = startPlaying(); problem.isNotEmpty())
        showMessage (problem);
}

juce::String MainView::startRecording()
{
    if (! open)
        return "Open a song in Root first.";
    if (exportPanel != nullptr)
        return "Root is busy exporting.";

    auto* device = devices.getCurrentAudioDevice();
    const auto& tracks = session.getProject().tracks;
    const bool needsInput = std::any_of (tracks.begin(), tracks.end(), [] (const Track& t) { return t.armed && ! t.hasInstrument() && t.input < Outside::kInterface; })
                         || std::none_of (tracks.begin(), tracks.end(), [] (const Track& t) { return t.armed; });
    if (device == nullptr || (needsInput && device->getActiveInputChannels().isZero()))
        return "Root has no input to record from. Turn one on in Audio settings.";
    return session.startRecording (transport.getCountInBars()).getErrorMessage();
}

void MainView::toggleRecord()
{
    if (session.isRecording())
        return session.stopTransport();
    if (exportPanel != nullptr)
        return;
    if (const auto problem = startRecording(); problem.isNotEmpty())
        showMessage (problem);
}

void MainView::letOthersIn (const juce::File& file)
{
    RemoteDesk::Hooks hooks;
    hooks.isSongOpen = [this] { return open; };
    hooks.isOpen = [this] (App app) { return app == App::root || (open && (isApart (app) || getApp() == app)); };
    hooks.play = [this] { return startPlaying(); };
    hooks.record = [this] { return startRecording(); };
    hooks.show = [this] (App app)
    {
        if (window != nullptr && ! isApart (app))
        {
            window->setMinimised (false);
            window->toFront (true);
        }
        if (open)
            showApp (app);
    };
    remote = std::make_unique<RemoteDesk> (context, file, std::move (hooks));
}

void MainView::openInbox()
{
    if (inbox == juce::File() || --inboxTicks > 0)
        return;
    inboxTicks = 4;    // once a second
    // Never in the middle of something: a recording, an export, or a question that's waiting for an answer.
    if (session.isRecording() || session.isLoading() || exportPanel != nullptr || asking || getNumCurrentlyModalComponents() > 0 || juce::ModifierKeys::currentModifiers.isAnyMouseButtonDown())
        return;
    const auto folder = Inbox::findNext (inbox);
    if (folder == juce::File())
        return;

    Inbox::Send send;
    if (const auto result = Inbox::read (folder, send); result.failed())
    {
        if (! Inbox::putAside (inbox, folder, result.getErrorMessage()))
            inboxTicks = 240;
        return showMessage ("Something that was sent to Root couldn't be used. " + result.getErrorMessage() + " It's kept in " + inbox.getChildFile ("Failed").getFullPathName());
    }
    auto taken = juce::StringArray::fromLines (settings.getValue ("inboxTaken"));
    if (taken.contains (send.id))    // it's here already, and only couldn't be cleared away
    {
        if (! Inbox::remove (inbox, folder))
            inboxTicks = 240;
        return;
    }

    const int parts = (int) send.song.tracks.size();
    juce::Result result = juce::Result::ok();
    if (open)
    {
        // Something made to this song goes to its own place, anything else to where the playhead is, from the beginning of its bar.
        const auto& song = session.getProject();
        const double bar = 60.0 / song.bpm * 4.0 / song.beatUnit * song.beatsPerBar, at = send.inSong ? 0.0 : std::floor (context.playheadSeconds() / bar + 1.0e-6) * bar;
        int first = 0;
        result = session.addTracks (std::move (send.song), at, &first);
        if (result.wasOk())
        {
            view.select (first, 0);
            this->song.timeline.showTrack (song.tracks.back().id);    // all of them, if there's room
            this->song.timeline.showTrack (first);
            showMessage (send.name + " came in from " + send.from + ", on " + (parts == 1 ? "a new track" : juce::String (parts) + " new tracks") + (send.inSong ? juce::String (", in its place in the song") : " from bar " + juce::String (juce::roundToInt (at / bar) + 1)) + ". Undo takes it out again.");
        }
    }
    else
    {
        const auto projects = launcher.getProjectsFolder();
        const auto name = projects.getNonexistentChildFile (juce::File::createLegalFileName (send.name), {}, true).getFileName();
        result = session.createProject (projects, name, std::move (send.song));
        if (result.wasOk())
        {
            launcher.remember (session.getProjectFile());
            showStage (true);
            showMessage (send.name + " came in from " + send.from + ". It's a new song now.");
        }
    }
    if (result.failed())
    {
        inboxTicks = 240;    // such as a full disk. It's tried again in a minute
        return showMessage (send.name + " from " + send.from + " couldn't be brought in. " + result.getErrorMessage());
    }
    taken.add (send.id);
    taken.removeEmptyStrings();
    if (taken.size() > 300)
        taken.removeRange (0, taken.size() - 300);
    settings.setValue ("inboxTaken", taken.joinIntoString ("\n"));
    settings.saveIfNeeded();
    if (! Inbox::remove (inbox, folder))
        inboxTicks = 240;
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

    showExportOptions (*this, settings, p, engine.getSampleRate(), [safe = SafePointer<MainView> (this)] (ExportPlan plan)
    {
        if (safe == nullptr)
            return;
        auto& self = *safe;
        const auto extension = juce::String (getFileKind (plan.settings.kind).extension);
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
    const auto exported = std::make_shared<const Project> (session.getProject());
    const double rate = engine.getSampleRate();
    std::vector<ExportPanel::Job> jobs;
    if (plan.mix)
    {
        auto e = plan.settings;
        e.file = file;
        e.title = exported->name;
        jobs.push_back ({ e, [this, exported, rate] { return buildMix (*exported, session.getPool(), rate); } });
    }
    juce::File folder;
    if (plan.tracks || plan.groups)
    {
        folder = file.getSiblingFile (file.getFileNameWithoutExtension() + " tracks");
        if (const auto made = folder.createDirectory(); made.failed())
            return showMessage ("Root couldn't make a folder for the tracks. " + made.getErrorMessage());
        int number = 0;
        std::vector<int> stems;
        if (plan.groups)
            stems = getStemGroups (*exported);
        if (plan.tracks)
            for (const int id : getStemTracks (*exported))
                stems.push_back (id);
        for (const int id : stems)
        {
            auto e = plan.settings;
            e.loudness.reset();
            e.title = exported->findTrack (id)->name;
            e.file = folder.getChildFile (juce::String (++number).paddedLeft ('0', 2) + " " + juce::File::createLegalFileName (exported->findTrack (id)->name) + getFileKind (e.kind).extension);
            jobs.push_back ({ e, [this, exported, rate, id, through = plan.throughMixBus] { return buildMix (isolateTrack (*exported, id, through), session.getPool(), rate); } });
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
                text = "Exported to " + file.getFullPathName() + ", " + describeSize ((double) file.getSize()) + ". Loudness " + juce::String (first.loudness, 1) + " LUFS, true peak " + juce::String (first.truePeakDb, 1) + " dB.";
                if (! plan.settings.loudness.has_value() && first.peak > 1.0f && plan.settings.bitsPerSample != 32)
                    text = "Exported " + file.getFileName() + ", but it clips: the mix peaks " + juce::String (juce::Decibels::gainToDecibels (first.peak), 1)
                             + " dB over the limit. Turn the Mix Bus down, or choose a loudness when you export.";
            }
            if (plan.tracks || plan.groups)
                text += (text.isEmpty() ? "" : "\n") + juce::String (plan.tracks ? "The tracks are in " : "The groups are in ") + folder.getFullPathName();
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
    showSettingsWindow (*this, context, settings, page);
}

void MainView::showProjectMenu()
{
    const bool canEdit = ! session.isRecording();
    juce::PopupMenu menu, versions;
    menu.addItem (keys ("Save    Ctrl+S"), session.hasUnsavedChanges(), false, [this] { save(); });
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
    menu.addItem ("Save as a template...", canEdit, false, [this] { saveAsTemplate(); });
    menu.addItem ("Templates...    F3", canEdit, false, [this] { chooseTemplate(); });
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
    menu.addItem ("Close this song", canEdit, false, [this] { leaveProject ([this] { showStage (false); }); });
    menu.addItem ("Show the project's folder", [this] { session.getProjectFile().revealToUser(); });
    menu.addSeparator();
    menu.addItem ("Help    Shift+F1", [this] { showHelp (getApp()); });
    menu.addItem ("Guide    F4", true, Guide::isOn(), [this] { titleBar.onGuide(); });
    menu.addItem ("Keyboard shortcuts    F1", [this] { showShortcuts (*this); });
    menu.addItem ("Settings", canEdit, false, [this] { showSettings(); });
    menu.addItem ("About Root", canEdit, false, [this] { showSettings (kAboutPage); });
    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (titleBar.getMenuButton()).withDeletionCheck (*this));
}

//==============================================================================
void MainView::showMessage (const juce::String& text)
{
    message.setText (text, juce::dontSendNotification);
    messageTicks = juce::jlimit (20, 60, text.length() / 3);
    getActiveView().addChildComponent (message);
    message.setVisible (true);
    message.toFront (false);
    placeMessage();
}

void MainView::timerCallback()
{
    if (std::exchange (wasRecording, session.isRecording()) != session.isRecording())
    {
        repaint();
        for (auto& its : apart)
            if (its != nullptr)
                its->program->repaint();
    }
    openInbox();
    hideStrayTooltip();
    for (auto& its : apart)
        if (its != nullptr)
            its->program->hideStrayTooltip();
    findOctave();
    // Every screen is explained once, the first time it's there with nothing in the way.
    if (Guide::isOn() && ! guide.isWalking() && ! helpShown && exportPanel == nullptr && ! asking && getNumCurrentlyModalComponents() == 0 && isShowing()
        && ! engine.isPlaying() && ! session.isRecording() && juce::Process::isForegroundProcess() && ! juce::ModifierKeys::currentModifiers.isAnyMouseButtonDown())
        if (const auto seen = juce::StringArray::fromTokens (settings.getValue ("guideSeen"), true); ! seen.contains (getScreen()))
            walkThrough();
    if (nudgeTicks > 0 && --nudgeTicks == 0)
        endNudge();
    fleet.tick (juce::Process::isForegroundProcess());
    if (message.isVisible() && --messageTicks <= 0)
        message.setVisible (false);
    // When a dialog closes, the keyboard goes to the window around this view or to nothing at all, and the
    // shortcuts would do nothing until the next click.
    const auto* focused = getCurrentlyFocusedComponent();
    auto& active = getActiveView();
    if ((focused == nullptr || focused == active.getTopLevelComponent()) && getNumCurrentlyModalComponents() == 0 && juce::Process::isForegroundProcess())
        active.grabKeyboardFocus();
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
            typist.releaseAll();
        else if (! view.ring)
            typist.releaseHeld();
        findOctave();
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
    if (dynamic_cast<GlassView*> (focused) == nullptr)
        typist.releaseAll();

    // After typing in a box, give the keyboard back to the shortcuts.
    if (focused == nullptr)
    {
        juce::Component::SafePointer<MainView> safe (this);
        juce::MessageManager::callAsync ([safe]
        {
            if (safe == nullptr || juce::Component::getCurrentlyFocusedComponent() != nullptr)
                return;
            auto& active = safe->getActiveView();
            if (active.isShowing() && active.getPeer() != nullptr && active.getPeer()->isFocused())
                active.grabKeyboardFocus();
        });
    }
}

void MainView::mouseDown (const juce::MouseEvent& e)
{
    clicked = e.originalComponent;
    auto* on = dynamic_cast<GlassView*> (e.originalComponent);
    if (on == nullptr)
        on = e.originalComponent->findParentComponentOfClass<GlassView>();
    if (on != nullptr)
        on->controls.clicked (e.originalComponent);
}

//==============================================================================
void MainView::setTyping (bool on)
{
    view.typeToPlay = on;
    view.sendChangeMessage();
    if (! on)
        return showMessage ("Your keyboard is back to shortcuts.");
    const auto played = getPlayedOn (context);
    const bool pads = played == PlayedOn::kit || played == PlayedOn::pads;
    const auto* track = session.getProject().findTrack (view.selectedTrack);
    showMessage ((track == nullptr ? juce::String ("Pick a track with an instrument and your keyboard plays it. ")
                    : ! track->hasInstrument() ? track->name + " has no instrument yet, so nothing sounds. " : "Your keyboard plays " + track->name + ". ")
                 + (pads ? "The pads are 1 2 3 4, Q W E R, A S D F and Z X C V." : "A to ' are the keys, 1 to 7 chords, Z and X the octave, C and V softer and harder.") + " F2 goes back to shortcuts.");
}

void MainView::findOctave()
{
    int id = 0, best = 4;
    if (const auto* track = session.getProject().findTrack (view.selectedTrack))
        for (const auto& device : track->devices)
            if (const auto* info = findDevice (device.type); info != nullptr && info->kind == DeviceKind::instrument)
            {
                id = device.id;
                best = info->octave;
                break;
            }
    if (shownInstrument == id)
    {
        if (id != 0)
            octaves[id] = view.playOctave;
        return;
    }
    shownInstrument = id;
    if (id != 0)
        view.setPlaying (octaves.try_emplace (id, best).first->second, view.touch, view.ring);
}

bool MainView::keyStateChanged (bool)
{
    if (view.typeToPlay && open && exportPanel == nullptr && dynamic_cast<GlassView*> (getCurrentlyFocusedComponent()) != nullptr)
        typist.update();
    return false;
}

void MainView::mouseUp (const juce::MouseEvent& e)
{
    // Clicking anywhere but a text box keeps the shortcuts working.
    if (open && dynamic_cast<juce::TextEditor*> (juce::Component::getCurrentlyFocusedComponent()) == nullptr)
    {
        auto* on = dynamic_cast<GlassView*> (e.eventComponent);
        if (on == nullptr)
            on = e.eventComponent->findParentComponentOfClass<GlassView>();
        if (on != nullptr)
            on->grabKeyboardFocus();
    }
}

//==============================================================================
void MainView::chooseTrack (int by)
{
    std::vector<int> all;
    for (const auto& track : session.getProject().tracks)
        all.push_back (track.id);
    all.push_back (Project::kMaster);
    const auto found = std::find (all.begin(), all.end(), view.selectedTrack);
    const int now = found == all.end() ? (by > 0 ? -1 : (int) all.size()) : (int) (found - all.begin());
    timeline.showTrack (all[(size_t) juce::jlimit (0, (int) all.size() - 1, now + by)]);
}

void MainView::nudgeVolume (double db)
{
    const int id = view.selectedTrack;
    if (id == 0)
        return;
    if (nudged != id)
    {
        endNudge();
        nudged = id;
        session.beginControl (id, Control::volume());
    }
    nudgeTicks = 3;
    const auto range = Control::volume().getRange();
    const float next = juce::jlimit (range.getStart(), range.getEnd(), juce::jmax (range.getStart(), session.getControlNow (id, Control::volume())) + (float) db);
    session.moveControl (id, Control::volume(), next);
    const auto* track = session.getProject().findTrack (id);
    showMessage ((track != nullptr ? track->name : juce::String ("Mix Bus")) + "  " + formatDb (next) + " dB");
}

void MainView::endNudge()
{
    nudgeTicks = 0;
    if (std::exchange (nudged, 0) != 0)
        session.endControl();
}

void MainView::moveMachine (int by)
{
    const auto* chain = session.getProject().findChain (view.selectedTrack);
    if (chain == nullptr || chain->empty())
        return showMessage ("There are no machines on this track yet.");
    int at = by > 0 ? -1 : (int) chain->size();
    for (int i = 0; i < (int) chain->size(); ++i)
        if ((*chain)[(size_t) i].id == view.featured)
            at = i;
    const auto& next = (*chain)[(size_t) juce::jlimit (0, (int) chain->size() - 1, at + by)];
    view.featured = next.id;
    view.sendChangeMessage();
    if (const auto* info = findDevice (next.type))
        showMessage (info->name);
}

/** Arrows for the tracks and the playhead, and Shift with a letter for the chosen track's own buttons. */
bool MainView::trackKey (const juce::KeyPress& key)
{
    using K = juce::KeyPress;
    constexpr int ctrl = juce::ModifierKeys::commandModifier, shift = juce::ModifierKeys::shiftModifier;
    const auto is = [&key] (int code, int modifiers = 0) { return key == K (code, modifiers, 0); };
    const bool canEdit = ! session.isRecording();
    const int id = view.selectedTrack;
    const auto* track = session.getProject().findTrack (id);

    if (is (K::upKey, shift))      return nudgeVolume (1.0), true;
    if (is (K::downKey, shift))    return nudgeVolume (-1.0), true;
    endNudge();
    if (is (K::upKey))             return chooseTrack (-1), true;
    if (is (K::downKey))           return chooseTrack (1), true;
    if (is (K::leftKey, ctrl))     return moveMachine (-1), true;
    if (is (K::rightKey, ctrl))    return moveMachine (1), true;
    if (const int by = key.getKeyCode() == K::rightKey ? 1 : key.getKeyCode() == K::leftKey ? -1 : 0; by != 0)
    {
        const auto& p = session.getProject();
        const double grid = key.getModifiers().isShiftDown() ? p.secondsPerBar() : p.secondsPerBeat(), place = context.playheadSeconds() / grid;
        const double next = by > 0 ? std::floor (place + 1.0e-3) + 1.0 : std::ceil (place - 1.0e-3) - 1.0;
        if (canEdit)
            engine.seek ((juce::int64) std::llround (juce::jmax (0.0, next * grid) * engine.getSampleRate()));
        return true;
    }

    // The same buttons as on its header. What isn't there for this kind of track isn't here either.
    const auto flip = [&] (bool Track::* field, bool there, const char* onText, const char* offText)
    {
        if (track == nullptr)
            return showMessage ("Pick a track first."), true;
        if (! there)
            return showMessage (track->name + " doesn't have that button."), true;
        const bool on = ! (track->*field);
        const auto name = track->name;
        session.setSwitch (id, [=] (Track& t) { t.*field = on; });
        return showMessage (name + (on ? onText : offText)), true;
    };
    if (is ('m', shift))    return flip (&Track::mute, true, " is muted.", " isn't muted any more.");
    if (is ('s', shift))    return flip (&Track::solo, true, " is solo.", " isn't solo any more.");
    if (is ('r', shift))    return canEdit ? flip (&Track::armed, track == nullptr || ! track->isGroup, " is armed for recording.", " isn't armed any more.") : true;
    if (is ('i', shift))    return flip (&Track::monitor, track == nullptr || (! track->isGroup && ! track->hasInstrument()), ": you hear its input. Use headphones.", ": its input is quiet again.");
    if (is ('a', shift))    return id != 0 ? (toggleAutomation (context, id), true) : true;
    if (track == nullptr || ! canEdit)
        return false;
    if (is ('r', ctrl))
    {
        askForText (this, "Name this track", track->name, "Rename", [safe = SafePointer<MainView> (this), id] (const juce::String& name)
        {
            if (safe != nullptr)
                safe->session.edit ([&] (Project& p) { if (auto* t = p.findTrack (id)) t->name = name; });
        });
        return true;
    }
    if (is ('d', ctrl | shift))
    {
        int copy = 0;
        session.edit ([&] (Project& p) { copy = p.duplicateTrack (id); });
        timeline.showTrack (copy);
        return true;
    }
    if (is (K::deleteKey, ctrl) || is (K::backspaceKey, ctrl))
    {
        const auto name = track->name;
        chooseTrack (track == &session.getProject().tracks.back() ? -1 : 1);
        session.edit ([id] (Project& p) { std::erase_if (p.tracks, [id] (const Track& t) { return t.id == id; }); });
        showMessage ("Deleted " + name + keys (". Ctrl+Z brings it back."));
        return true;
    }
    return false;
}

/** The four programs, their windows, and what's shown in them. */
bool MainView::windowKey (const juce::KeyPress& key)
{
    using K = juce::KeyPress;
    constexpr int ctrl = juce::ModifierKeys::commandModifier, shift = juce::ModifierKeys::shiftModifier;
    const auto is = [&key] (int code, int modifiers = 0) { return key == K (code, modifiers, 0); };
    static const std::array<int, 4> programs { K::F5Key, K::F6Key, K::F7Key, K::F8Key };
    auto& active = getActiveView();
    for (int i = 0; i < 4; ++i)
    {
        if (is (programs[(size_t) i]))
            return showApp ((App) i), true;
        if (i > 0 && is (programs[(size_t) i], shift))
        {
            if (isApart ((App) i))
                putBack ((App) i);
            else
                takeOut ((App) i);
            return true;
        }
    }
    if (is (K::F1Key))         return showShortcuts (active), true;
    if (is (K::F2Key))         return setTyping (! view.typeToPlay), true;
    if (is (K::F9Key))         return sidebar.onPopAll(), true;
    if (is ('m', ctrl | shift)) return autoMix(), true;
    if (is (K::F3Key))         return chooseTemplate(), true;
    if (is (K::F10Key))        return showProjectMenu(), true;
    if (is (K::F11Key))
    {
        if (auto* its = active.findParentComponentOfClass<GlassWindow>())
            its->maximiseButtonPressed();
        return true;
    }
    if (is ('w', ctrl))
    {
        if (&active != this)
            putBack (active.getApp());
        else if (! session.isRecording())
            leaveProject ([this] { showStage (false); });
        else
            showMessage ("Stop recording first.");
        return true;
    }
    if (is ('b', ctrl))        return titleBar.onToggleSide(), true;
    if (is ('m', juce::ModifierKeys::ctrlModifier))        return getApp() == App::root ? (titleBar.onToggleDock(), true) : true;
    if (is ('p', ctrl) || is (',', ctrl))    return showSettings(), true;
    if (is ('f', ctrl))
    {
        // The list of the program that's in front. Root's own page has none, so Kiln's comes up.
        auto app = &active != this ? active.getApp() : getApp();
        if (app == App::root)
            showApp (app = App::kiln);
        if (auto* search = pages[(size_t) app]->getSearch())
        {
            search->grabKeyboardFocus();
            search->selectAll();
        }
        return true;
    }
    return false;
}

bool MainView::keyPressed (const juce::KeyPress& key)
{
    auto& active = getActiveView();
    if (active.guide.handleKey (key))
        return true;
    if (key == juce::KeyPress (juce::KeyPress::F4Key) && exportPanel == nullptr)
        return titleBar.onGuide(), true;
    if (key == juce::KeyPress (juce::KeyPress::F1Key, juce::ModifierKeys::shiftModifier, 0) && exportPanel == nullptr)
        return helpShown ? closeHelp() : showHelp (active.getApp()), true;
    if (helpShown && key == juce::KeyPress (juce::KeyPress::escapeKey))
        return closeHelp(), true;
    if (helpShown && key == juce::KeyPress ('f', juce::ModifierKeys::commandModifier, 0))
        return help.getSearch()->grabKeyboardFocus(), true;
    if (key.getKeyCode() == juce::KeyPress::tabKey)
        if (auto* editor = dynamic_cast<juce::TextEditor*> (getCurrentlyFocusedComponent()))
        {
            // On from the box that was being typed in.
            active.controls.choose (editor);
            active.grabKeyboardFocus();
        }
   #if JUCE_MAC
    if (auto* its = active.findParentComponentOfClass<GlassWindow>())
    {
        if (key == juce::KeyPress ('m', juce::ModifierKeys::commandModifier, 0))              return its->minimiseButtonPressed(), true;
        if (key == juce::KeyPress ('f', juce::ModifierKeys::commandModifier | juce::ModifierKeys::ctrlModifier, 0))    return its->maximiseButtonPressed(), true;
        if (! open && key == juce::KeyPress ('w', juce::ModifierKeys::commandModifier, 0))    return its->closeButtonPressed(), true;
    }
   #endif
    if (! open || exportPanel != nullptr)
    {
        if (key == juce::KeyPress (juce::KeyPress::F1Key))
            return showShortcuts (active), true;
        if (key == juce::KeyPress (juce::KeyPress::F3Key) && exportPanel == nullptr)
            return chooseTemplate(), true;
        return active.controls.handleKey (key);
    }
    // What a text box, or something else that has the keyboard, had no use for isn't meant for the song.
    if (dynamic_cast<juce::TextEditor*> (getCurrentlyFocusedComponent()) != nullptr && ! key.getModifiers().isCommandDown() && key.getKeyCode() < 256)
        return false;

    const auto is = [&key] (int code, int modifiers = 0) { return key == juce::KeyPress (code, modifiers, 0); };
    constexpr int ctrl = juce::ModifierKeys::commandModifier, shift = juce::ModifierKeys::shiftModifier;

    if (view.typeToPlay && typist.keyPressed (key, [this] (const juce::String& text) { showMessage (text); }))
        return true;
    if (active.controls.handleKey (key))
        return true;
    if (clicked != nullptr)
        for (auto* page : pages)
            if (page->isShowing() && page->handleKey (key, clicked))
                return true;
    if (windowKey (key) || trackKey (key))
        return true;
    if (view.typeToPlay && is (juce::KeyPress::escapeKey))
        return setTyping (false), true;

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
    else if (is ('c', ctrl))                                        timeline.copySelection (false);
    else if (is ('x', ctrl))                                        { if (! session.isRecording()) timeline.copySelection (true); }
    else if (is ('v', ctrl))                                        timeline.paste();
    else if (is ('a', ctrl))                                        timeline.selectAll();
    else if (is ('g', ctrl))                                        timeline.addGroupTrack();
    else if (is (juce::KeyPress::homeKey))                          { if (! session.isRecording()) engine.seek (0); }
    else if (is (juce::KeyPress::endKey))                           { if (! session.isRecording()) engine.seek ((juce::int64) (session.getProject().getLength() * engine.getSampleRate())); }
    else if (is (juce::KeyPress::deleteKey) || is (juce::KeyPress::backspaceKey))  timeline.deleteSelection();
    else if (key.getKeyCode() >= '1' && key.getKeyCode() <= '5' && ! key.getModifiers().isAnyModifierKeyDown())  view.openDock (key.getKeyCode() - '1');
    else if (is ('6'))                                              view.openDock (ViewState::kMastering);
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
/** Its colour glows round the window while recording, so it's visible from across the room. */
void MainView::paint (juce::Graphics& g)
{
    GlassView::paint (g);
    if (session.isRecording())
        paintRecording (g);
}

void MainView::repaintGlass (bool live)
{
    startGlass();
    if (open)
    {
        if (sidebar.isVisible())
            slabs.push_back ({ glass::Slab::panel, sidebar.getBounds().toFloat().expanded (10.0f), 18.0f });
        slabs.push_back ({ glass::Slab::pill, transport.getBounds().toFloat(), 22.0f });
        if (! helpShown)
            addSlabs (*pages[(size_t) getApp()], pages[(size_t) getApp()]->getSlabs());
    }
    else if (! helpShown)
        addSlabs (launcher, launcher.getSlabs());
    if (helpShown)
        addSlabs (help, help.getSlabs());
    finishGlass (live);
}

void MainView::placeMessage()
{
    const auto* on = message.getParentComponent();
    if (on == nullptr)
        return;
    const int width = juce::jmin (on->getWidth() - 40, 640);
    const int lines = juce::jmax (1, (int) std::ceil (juce::GlyphArrangement::getStringWidth (message.getFont(), message.getText()) / (float) (width - 30)));
    message.setBounds (juce::Rectangle<int> (width, 16 + 20 * juce::jmax (lines, juce::StringArray::fromLines (message.getText()).size()))
                           .withCentre ({ on->getWidth() / 2, 0 }).withBottomY (on->getHeight() - 34));
}

void MainView::resized()
{
    if (exportPanel != nullptr)
        exportPanel->setBounds (getLocalBounds());
    GlassView::resized();
    auto area = getLocalBounds().reduced (fillsScreen() ? 4 : kEdge);
    titleBar.setBounds (area.removeFromTop (TitleBar::kHeight));
    titleBar.setPanels (sideShown, song.isDockShown() && getApp() == App::root, getApp() == App::root);
    area = area.reduced (10, 0).withTrimmedBottom (10);
    launcher.setBounds (area);
    if (! open)
        help.setBounds (area);

    sidebar.setVisible (open && sideShown);
    if (sideShown)
    {
        sidebar.setBounds (area.removeFromLeft (Sidebar::kWidth).reduced (10));
        area.removeFromLeft (Page::kGap);
    }
    transport.setBounds (area.removeFromTop (TransportBar::kHeight));
    area.removeFromTop (Page::kGap);
    for (auto* page : pages)
        if (page->isVisible() && page->getParentComponent() == this)
            page->setBounds (area);
    if (open)
        help.setBounds (area);
    placeMessage();
    repaintGlass (false);
}

} // namespace root
