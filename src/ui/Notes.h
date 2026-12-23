#pragma once

#include "View.h"
#include <set>

namespace root
{

/** The piano roll: the notes of the selected clip, a keyboard to play, and how hard each note is hit. */
class NoteEditor : public juce::Component,
                   private juce::ChangeListener,
                   private juce::Timer
{
public:
    explicit NoteEditor (Context context);
    ~NoteEditor() override;

    /** Editing keys, while the piano roll was the last thing clicked. False if it has no use for this one. */
    bool handleKey (const juce::KeyPress& key);

    void paint (juce::Graphics&) override;
    void resized() override;
    void visibilityChanged() override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

private:
    class Roll;

    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void timerCallback() override;
    const Clip* getClip() const;
    void addClip();

    Context c;
    std::unique_ptr<Roll> roll;
    juce::ComboBox grid;
    juce::TextButton quantise { "Quantize" }, addButton { "Add a note clip" }, findInstrument { "Pick an instrument" };
    juce::ToggleButton typing { "Type to play" };
    std::unique_ptr<juce::ScrollBar::Listener> scroller;
    juce::ScrollBar horizontal { false }, vertical { true };
    juce::Rectangle<int> messageArea;
};

/** Adds an empty one-bar clip for notes at the bar this time falls in, or fills the gap if it's shorter. Returns its id, or 0. */
int addNoteClipAt (Context& context, int trackId, double time);

} // namespace root
