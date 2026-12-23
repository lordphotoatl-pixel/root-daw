#pragma once

#include "Browser.h"
#include "Dock.h"
#include "Launcher.h"
#include "PluginWindows.h"
#include "Timeline.h"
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

    void paint (juce::Graphics&) override;
    void paintOverChildren (juce::Graphics&) override;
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
    TransportBar transport { context };
    Browser browser { context };
    Timeline timeline { context };
    Dock dock { context };
    PluginWindows pluginWindows { context };
    juce::StretchableLayoutManager columns, rows;
    juce::StretchableLayoutResizerBar columnBar { &columns, 1, true }, rowBar { &rows, 1, false };
    bool browserShown = true, dockShown = true, wasRecording = false;

    std::unique_ptr<ExportPanel> exportPanel;
    bool asking = false;                         // about unsaved work: one question at a time
    std::unique_ptr<juce::FileChooser> chooser;
    juce::TooltipWindow tooltips { this, 500 };

    juce::Label message;
    int messageTicks = 0;

    juce::MidiDeviceListConnection midiDevices = juce::MidiDeviceListConnection::make ([this] { enableNewMidiInputs(); });
    std::map<int, int> typedKeys;                // computer key to the pitch it's playing
    int typingOctave = 4;
    bool dockClicked = false;                   // the bottom panel was the last thing clicked
};

} // namespace root
