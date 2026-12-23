#pragma once

#include "View.h"

namespace root
{

class TransportBar : public juce::Component,
                     private juce::ChangeListener,
                     private juce::Timer
{
public:
    juce::Component& getMenuButton()    { return more; }
    explicit TransportBar (Context context);
    ~TransportBar() override;

    std::function<void()> onHome, onPlay, onStop, onRecord, onSave, onExport, onSettings, onToggleBrowser, onToggleMixer, onMenu;
    int getCountInBars() const    { return countIn.getSelectedId() - 1; }
    void setPanels (bool browserShown, bool mixerShown);

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override    { refresh(); }
    void timerCallback() override;
    void refresh();

    Context c;
    IconButton home { Icon::home, "Back to the launcher" };
    juce::Label title;
    IconButton more { Icon::menu, "Save a copy, go back to an earlier version, shortcuts" };
    IconButton undo { Icon::undo, "Undo (Ctrl+Z)" }, redo { Icon::redo, "Redo (Ctrl+Y)" };
    IconButton toStart { Icon::toStart, "Back to the start (Home)" }, stop { Icon::stop, "Stop" };
    IconButton play { Icon::play, "Play or stop (Space)", Colours::play }, record { Icon::record, "Record armed tracks (R)", Colours::record };
    IconButton loop { Icon::loop, "Loop (L). Drag along the top of the ruler to set it", Colours::listen };
    IconButton metronome { Icon::metronome, "Metronome (K)", Colours::text };
    IconButton automation { Icon::automation, "Write automation (A). While it's on, whatever you turn during playback is remembered", Colours::record };
    juce::ComboBox countIn, signature, snap;
    NumberBox tempo { 20.0, 400.0, 1 };
    Project beforeTempo;
    IconButton save { Icon::save, "Save (Ctrl+S)" }, exportMix { Icon::exportMix, "Export the mix, or a file for each track (Ctrl+E)" };
    IconButton browser { Icon::browser, "Show or hide the file browser" }, mixer { Icon::mixer, "Show or hide the mixer and modules" };
    IconButton settings { Icon::settings, "Audio devices, plugins and about Root" };

    juce::Rectangle<int> counterArea, armArea, deviceArea;
    juce::Array<std::pair<int, int>> captions;   // x, width
    juce::StringArray captionText;
    float inputLevel = 0.0f;
    int ticks = 0;
};

} // namespace root
