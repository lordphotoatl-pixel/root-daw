#pragma once

#include "GlassWindow.h"
#include "View.h"

namespace root
{

/** The top of Root's own window: also the song's name, and what there's always need of. */
class TitleBar : public WindowBar,
                 private juce::ChangeListener,
                 private juce::Timer
{
public:
    explicit TitleBar (Context context);
    ~TitleBar() override;

    std::function<void()> onSave, onSettings, onToggleSide, onToggleDock, onMenu, onGuide;
    juce::Component& getMenuButton()    { return more; }
    void setPanels (bool sideShown, bool dockShown, bool canDock);
    /** On the launcher there's no song. */
    void setSongOpen (bool open);

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override    { refresh(); }
    void timerCallback() override;
    void refresh();

    Context c;
    juce::Label title;
    IconButton more { Icon::menu, "Save a copy, go back to an earlier version, shortcuts" };
    IconButton undo { Icon::undo, keys ("Undo (Ctrl+Z)") }, redo { Icon::redo, keys ("Redo (Ctrl+Y)") }, save { Icon::save, keys ("Save (Ctrl+S)") };
    IconButton side { Icon::browser, "Show or hide the side bar" }, dock { Icon::mixer, "Show or hide the mixer and notes" };
    IconButton guide { Icon::help, "Guide on or off (F4). Lights up whatever you point at and says what it does" };
    IconButton settings { Icon::settings, "Audio devices, plugins and about Root" };
    juce::Rectangle<int> deviceArea;
    bool songOpen = false;
};

/** How long it takes from the microphone to the headphones, and the switch that shortens it. */
class DelayButton : public juce::Button, public KeyTarget
{
public:
    explicit DelayButton (Context context) : Button ("Low latency"), c (context)    {}
    std::function<void()> onMenu;
    void update();
    void mouseDown (const juce::MouseEvent& e) override    { if (e.mods.isPopupMenu()) onMenu(); else Button::mouseDown (e); }
    void paintButton (juce::Graphics&, bool over, bool down) override;
    bool pressKey (const juce::KeyPress& key) override
    {
        const bool menu = key == juce::KeyPress (juce::KeyPress::returnKey, juce::ModifierKeys::shiftModifier, 0);
        if (menu)
            onMenu();
        return menu;
    }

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

    std::function<void()> onPlay, onStop, onRecord, onExport, onTyping;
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
    IconButton typing { Icon::keys, "Play the chosen track from your computer's keyboard (F2). F1 shows which key does what", Colours::listen };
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
