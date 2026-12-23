#pragma once

#include "Rack.h"
#include "ViewSwitch.h"
#include <bitset>

namespace root
{

/** Plays the selected track's instrument with the mouse, on strings, keys or pads. */
class PlayView : public juce::Component,
                 private juce::ChangeListener,
                 private juce::Timer
{
public:
    explicit PlayView (Context context);
    ~PlayView() override;
    std::function<void()> onFindInstrument;

    void paint (juce::Graphics&) override;
    void resized() override;
    void visibilityChanged() override;

    class Surface;

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void timerCallback() override;
    void chooseSurface();
    void updateChords();

    Context c;
    juce::ComboBox kind, style, key, scale;
    juce::TextButton lower { "-" }, higher { "+" }, find { "Find an instrument" };
    std::vector<std::unique_ptr<juce::TextButton>> chords;
    std::unique_ptr<Surface> surface;
    juce::String shownKind, shownDevice, chordNames;
    int octave = 4, shownTrack = 0, chosenChord = -1;
    juce::Rectangle<int> chordArea, octaveArea;
};

/** The instrument module: the board of pedals and amps, and something to play. */
class Stomp : public juce::Component
{
public:
    explicit Stomp (Context context);

    /** The buttons that switch between the views, for the row of tabs. */
    juce::Component& getSwitch()    { return buttons; }
    void showView (int view);
    void resized() override;

private:
    Rack board;
    PlayView play;
    ViewSwitch buttons;
};

} // namespace root
