#pragma once

#include "View.h"
#include <set>

namespace root
{

/** Echo's pitch editor: every sung note of the selected clip, to drag where it should be. */
class PitchEditor : public juce::Component,
                    private juce::ChangeListener,
                    private juce::Timer
{
public:
    explicit PitchEditor (Context context);
    ~PitchEditor() override;

    /** Editing keys, while the editor was the last thing clicked. False if it has no use for this one. */
    bool handleKey (const juce::KeyPress& key);

    void paint (juce::Graphics&) override;
    void resized() override;
    void visibilityChanged() override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

    /** The recording that's shown: the chosen clip, or else the first one on the track. */
    int getClipId() const    { const auto* clip = getClip(); return clip != nullptr ? clip->id : 0; }

private:
    class Sheet;

    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void timerCallback() override;
    const Clip* getClip() const;
    void showSelection();
    void updateScrollBars();

    Context c;
    std::unique_ptr<Sheet> sheet;
    juce::ComboBox key, scale;
    juce::TextButton correct { "Correct" }, reset { "Put back" };
    juce::Label wobbleLabel { {}, "Movement" }, formantLabel { {}, "Throat" };
    juce::Slider wobble { juce::Slider::LinearHorizontal, juce::Slider::NoTextBox }, formant { juce::Slider::LinearHorizontal, juce::Slider::NoTextBox };
    std::unique_ptr<juce::ScrollBar::Listener> scroller;
    juce::ScrollBar horizontal { false }, vertical { true };
};

} // namespace root
