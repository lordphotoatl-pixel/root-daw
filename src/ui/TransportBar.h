#pragma once

#include "View.h"

namespace root
{

/** The very top of the window: its three lights, the program's name, the song's, and what there's always need of. */
class TitleBar : public juce::Component,
                 private juce::ChangeListener,
                 private juce::Timer
{
public:
    explicit TitleBar (Context context);
    ~TitleBar() override;

    std::function<void()> onSave, onSettings, onToggleSide, onToggleDock, onMenu;
    juce::Component& getMenuButton()    { return more; }
    void setPanels (bool sideShown, bool dockShown, bool canDock);
    /** On the launcher there's no song. */
    void setSongOpen (bool open);

    /** Which light is here: 1 closes the window, 2 puts it away, 3 fills the screen. 0 is none. */
    static int lightAt (juce::Point<float> inBar);
    /** Whether dragging here moves the window. */
    bool isEmptyAt (juce::Point<int> inBar);

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseMove (const juce::MouseEvent&) override;
    void mouseExit (const juce::MouseEvent&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseDoubleClick (const juce::MouseEvent&) override;

    static constexpr int kHeight = 40;

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override    { refresh(); }
    void timerCallback() override;
    void refresh();

    Context c;
    juce::Label title;
    IconButton more { Icon::menu, "Save a copy, go back to an earlier version, shortcuts" };
    IconButton undo { Icon::undo, keys ("Undo (Ctrl+Z)") }, redo { Icon::redo, keys ("Redo (Ctrl+Y)") }, save { Icon::save, keys ("Save (Ctrl+S)") };
    IconButton side { Icon::browser, "Show or hide the side bar" }, dock { Icon::mixer, "Show or hide the mixer and notes" };
    IconButton settings { Icon::settings, "Audio devices, plugins and about Root" };
    juce::Rectangle<int> deviceArea;
    juce::ComponentDragger dragger;
    bool songOpen = false, overLights = false, dragging = false;
};

/** How long it takes from the microphone to the headphones, and the switch that shortens it. */
class DelayButton : public juce::Button
{
public:
    explicit DelayButton (Context context) : Button ("Low latency"), c (context)    {}
    std::function<void()> onMenu;
    void update();
    void mouseDown (const juce::MouseEvent& e) override    { if (e.mods.isPopupMenu()) onMenu(); else Button::mouseDown (e); }
    void paintButton (juce::Graphics&, bool over, bool down) override;

private:
    Context c;
    juce::String text;
};

/** Playing, recording, the clock and what the grid does. */
class TransportBar : public juce::Component,
                     private juce::ChangeListener,
                     private juce::Timer
{
public:
    explicit TransportBar (Context context);
    ~TransportBar() override;

    std::function<void()> onPlay, onStop, onRecord, onExport;
    std::function<void (int samples)> onLatencyLimit;    // chosen from the delay button's menu
    int getCountInBars() const    { return countIn.getSelectedId() - 1; }

    void paint (juce::Graphics&) override;
    void resized() override;
    static constexpr int kHeight = 58;

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override    { refresh(); }
    void timerCallback() override;
    void refresh();

    Context c;
    IconButton toStart { Icon::toStart, "Back to the start (Home)" }, stop { Icon::stop, "Stop" };
    IconButton play { Icon::play, "Play or stop (Space)", Colours::play }, record { Icon::record, "Record armed tracks (R)", Colours::record };
    IconButton loop { Icon::loop, "Loop (L). Drag along the top of the ruler to set it", Colours::listen };
    IconButton metronome { Icon::metronome, "Metronome (K)", Colours::text };
    IconButton automation { Icon::automation, "Write automation (A). While it's on, whatever you turn during playback is remembered", Colours::record };
    juce::ComboBox countIn, signature, snap, key, scale;
    NumberBox tempo { 20.0, 400.0, 1 };
    Project beforeTempo;
    juce::TextButton exportMix { "Export" };
    DelayButton delay;

    juce::Rectangle<int> counterArea, armArea;
    std::vector<std::pair<juce::Rectangle<int>, juce::String>> captions;
    float inputLevel = 0.0f;
};

} // namespace root
