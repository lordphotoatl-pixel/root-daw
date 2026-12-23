#pragma once

#include "Launcher.h"
#include "Pages.h"
#include "PluginWindows.h"
#include "Sidebar.h"
#include "TransportBar.h"
#include <map>

namespace root
{

/** The whole window: the launcher, or an open project. */
class MainView : public juce::Component,
                 public juce::DragAndDropContainer,
                 private juce::FocusChangeListener,
                 private juce::ChangeListener,
                 private juce::Timer
{
public:
    MainView (juce::AudioDeviceManager& devices, juce::PropertiesFile& settings);
    ~MainView() override;

    void openProject (const juce::File& file);
    /** Offers to save first when there are unsaved changes. Runs the action unless the person cancels. */
    void leaveProject (std::function<void()> action);
    void showMessage (const juce::String& message);
    /** Clicking an empty place gives the keyboard to the shortcuts, not to the first text box there is. */
    std::unique_ptr<juce::ComponentTraverser> createKeyboardFocusTraverser() override
    {
        struct Traverser : juce::KeyboardFocusTraverser { juce::Component* getDefaultComponent (juce::Component*) override { return nullptr; } };
        return std::make_unique<Traverser>();
    }
    TitleBar& getTitleBar()    { return titleBar; }
    bool isProjectOpen() const    { return open; }

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseDown (const juce::MouseEvent&) override;
    bool keyPressed (const juce::KeyPress&) override;
    bool keyStateChanged (bool) override;

private:
    class ExportPanel;

    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void enableNewMidiInputs();
    void releaseTypedKeys();
    void timerCallback() override;
    void globalFocusChanged (juce::Component*) override;
    void showStage (bool projectOpen);
    void showApp (App);
    void openPart (int page);
    void placeMessage();
    void repaintGlass (bool live);
    Page& getPage()    { return *pages[(size_t) currentApp()]; }
    void togglePlay();
    void toggleRecord();
    bool save();
    void chooseExport();
    void startExport (const struct ExportPlan& plan, const juce::File& file);
    void showSettings (int page = 0);
    void showProjectMenu();
    void showOpened (const juce::Result& result, const juce::File& file);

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
    const std::array<Page*, 4> pages { &song, &kiln, &echo, &stomp };
    Timeline& timeline = song.timeline;
    PluginWindows pluginWindows { context };
    glass::Backdrop backdrop;
    std::vector<glass::Slab> slabs;
    bool open = false, sideShown = true, wasRecording = false, coarse = false;
    juce::uint32 lastLayout = 0;
    juce::Rectangle<int> lastSize;
    /** Draws the sharp picture once the window stops changing size. */
    struct Settle : juce::Timer { std::function<void()> then; void timerCallback() override { stopTimer(); then(); } } settle;

    std::unique_ptr<ExportPanel> exportPanel;
    bool asking = false;                         // about unsaved work: one question at a time
    std::unique_ptr<juce::FileChooser> chooser;
    juce::TooltipWindow tooltips { this, 500 };

    juce::Label message;
    int messageTicks = 0;

    juce::MidiDeviceListConnection midiDevices = juce::MidiDeviceListConnection::make ([this] { enableNewMidiInputs(); });
    std::map<int, int> typedKeys;                // computer key to the pitch it's playing
    int typingOctave = 4;
    SafePointer<juce::Component> clicked;        // the last thing clicked
};

} // namespace root
