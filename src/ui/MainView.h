#pragma once

#include "Help.h"
#include "Launcher.h"
#include "Pages.h"
#include "PluginWindows.h"
#include "Programs.h"
#include "RemoteDesk.h"
#include "engine/Inbox.h"
#include "Sidebar.h"
#include "TemplateWindow.h"
#include "TransportBar.h"
#include "Typing.h"
#include <map>

namespace root
{

/** Root's own window: the launcher, or an open project. Kiln, Echo and Stomp are pages in it, or in windows of their own. */
class MainView : public GlassView,
                 private juce::FocusChangeListener,
                 private juce::ChangeListener,
                 private juce::Timer
{
public:
    MainView (juce::AudioDeviceManager& devices, juce::PropertiesFile& settings);
    ~MainView() override;

    void openProject (const juce::File& file);
    /** Goes to a program, now or as soon as a song is open. */
    void startIn (App, bool songIsComing);
    /** Offers to save first when there are unsaved changes. Runs the action unless the person cancels. */
    void leaveProject (std::function<void()> action);
    void showMessage (const juce::String& message);
    /** The window this is in. Its magnets work from then on. */
    void attachTo (GlassWindow&);
    TitleBar& getTitleBar()    { return titleBar; }
    bool isProjectOpen() const    { return open; }
    /** Lets Soul, on this computer, see and press what's open here. */
    void letOthersIn (const juce::File& file);
    /** Looks there for what other programs send, and puts it in the song that's open, or in a new one. */
    void takeFrom (const juce::File& folder)    { inbox = folder; }

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseDown (const juce::MouseEvent&) override;
    bool keyPressed (const juce::KeyPress&) override;
    bool keyStateChanged (bool) override;

private:
    friend struct UiProbe;       // the tests, which look at what the mouse did
    class ExportPanel;
    class MixPanel;

    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void enableNewMidiInputs();
    /** Turns playing from the computer keyboard on or off. */
    void setTyping (bool);
    /** Every instrument starts in the octave that suits it, and later where it was left. */
    void findOctave();
    bool trackKey (const juce::KeyPress&);
    bool windowKey (const juce::KeyPress&);
    void chooseTrack (int by);
    void nudgeVolume (double db);
    void endNudge();
    void moveMachine (int by);
    void timerCallback() override;
    void globalFocusChanged (juce::Component*) override;
    void showStage (bool projectOpen);
    void showApp (App);
    /** The books, in place of the open page or the first screen. */
    void showHelp (App, const juce::String& chapter = {});
    void closeHelp();
    void setGuide (bool on);
    /** Walks through what's on the screen now. */
    void walkThrough();
    /** Which screen this is, to walk through each of them once. */
    juce::String getScreen() const;
    void openPart (int page);
    void placeMessage();
    void repaintGlass (bool live);
    bool isApart (App app) const    { return apart[(size_t) app] != nullptr; }
    /** Gives a program a window of its own, there or wherever it was the last time. */
    void takeOut (App, std::optional<juce::Rectangle<int>> place = {});
    void putBack (App);
    void takeAllOut();
    void putAllBack();
    void pull (App, juce::Point<int> mouse);
    /** Brings back the windows that were open the last time. */
    void openWindows();
    void closeWindows();
    void rememberWindows();
    juce::Rectangle<int> findPlaceFor (App) const;
    /** What the person is working in now: this, or a program in its own window. */
    GlassView& getActiveView();
    void togglePlay();
    void toggleRecord();
    /** These say what's in the way, or nothing if it worked. */
    juce::String startPlaying();
    juce::String startRecording();
    bool save();
    void chooseExport();
    void startExport (const struct ExportPlan& plan, const juce::File& file);
    void showSettings (int page = 0);
    void showProjectMenu();
    void chooseTemplate();
    /** Listens to the song and sets levels, places, EQ and compression. Tucked away: Ctrl+Shift+M, or the Mix Bus's own menu. */
    void autoMix();
    void saveAsTemplate();
    void startFrom (const juce::File& folder, const juce::String& name, const Project& start);
    void editTemplate (const TemplateInfo&);
    void showOpened (const juce::Result& result, const juce::File& file);
    /** The open song is held, so that a second Root can't open it and save over it. */
    static juce::String nameOfHold (const juce::File& song);
    std::unique_ptr<juce::InterProcessLock> hold;
    juce::File held;

    juce::AudioDeviceManager& devices;
    juce::PropertiesFile& settings;
    Engine engine;
    Session session { engine };
    ViewState view;
    Context context { engine, session, view, devices };

    Launcher launcher { settings };
    TitleBar titleBar { context };
    TransportBar transport { context };
    Sidebar sidebar { context };
    SongPage song { context };
    KilnPage kiln { context };
    EchoPage echo { context };
    StompPage stomp { context };
    HelpPage help;
    const std::array<Page*, 4> pages { &song, &kiln, &echo, &stomp };
    Timeline& timeline = song.timeline;
    PluginWindows pluginWindows { context };
    bool helpShown = false;
    bool open = false, sideShown = true, wasRecording = false;
    std::optional<App> wanted;               // the program to open the next song in

    Fleet fleet;
    GlassWindow* window = nullptr;
    std::array<std::unique_ptr<ProgramWindow>, 4> apart;     // the first, Root itself, never is
    bool pulling = false;                                    // one is being dragged out of the side bar

    std::unique_ptr<juce::Component> exportPanel;    // or auto mix, while it listens
    bool asking = false;                         // about unsaved work: one question at a time
    std::unique_ptr<juce::FileChooser> chooser;

    std::unique_ptr<RemoteDesk> remote;
    juce::File inbox;
    int inboxTicks = 0;                          // until it's looked into again
    void openInbox();

    juce::Label message;
    int messageTicks = 0;

    juce::MidiDeviceListConnection midiDevices = juce::MidiDeviceListConnection::make ([this] { enableNewMidiInputs(); });
    Typist typist { context };
    std::map<int, int> octaves;                  // of every instrument that's been chosen
    int shownInstrument = 0;
    int nudged = 0, nudgeTicks = 0;              // the track whose volume the keys are moving
    SafePointer<juce::Component> clicked;        // the last thing clicked
};

} // namespace root
