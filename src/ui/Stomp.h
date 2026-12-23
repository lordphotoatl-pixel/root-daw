#pragma once

#include "Controls.h"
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
    TrackPicker picker { c, false };
    juce::ComboBox kind, style, key, scale;
    juce::Slider touch;
    LetterButton ring { "Hold", "Notes ring on until they're played again, or this is off", Colours::text };
    juce::TextButton lower { "-" }, higher { "+" }, find { "Find an instrument" };
    std::vector<std::unique_ptr<juce::TextButton>> chords;
    std::unique_ptr<Surface> surface;
    juce::String shownKind, shownDevice, chordNames;
    int octave = 4, shownTrack = 0, chosenChord = -1;
    juce::Rectangle<int> octaveArea;
};

/** A keyboard to go along the bottom of a page. */
std::unique_ptr<juce::Component> makeKeyStrip (Context context);

} // namespace root
