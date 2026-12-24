#pragma once

#include "Theme.h"

namespace root
{

/** Something of Root's own that the keyboard can work: a list, or a switch. */
struct KeyTarget
{
    virtual ~KeyTarget() = default;
    /** Arrows and Enter while it's the chosen control. False if it has no use for this one. */
    virtual bool pressKey (const juce::KeyPress&) = 0;
};

/** The control that the keyboard is on, with a ring round it. Tab goes to the next one, the arrows turn it and Enter presses it.
    It never takes the keyboard itself, so everything else that keys do goes on working. */
class ControlCursor : public juce::Component, private juce::Timer
{
public:
    /** Goes through the controls inside this one. */
    explicit ControlCursor (juce::Component& inside);

    /** With the mouse only what has a value is worth keeping: the arrows then carry on from there. */
    void clicked (juce::Component* on);
    void choose (juce::Component*);
    void clear()                           { choose (nullptr); }
    juce::Component* getChosen() const     { return chosen; }
    /** Tab, and what the chosen control has a use for. */
    bool handleKey (const juce::KeyPress&);
    /** Ends a turn of a knob that began with the arrows, so it's one step to undo. */
    void finish();
    /** Only these can be reached while they're there, like a sheet over everything else. */
    std::function<juce::Component*()> onlyInside;

    static bool isControl (const juce::Component&);
    std::vector<juce::Component*> findControls() const;
    void paint (juce::Graphics&) override;

private:
    void timerCallback() override;
    void place();
    void go (int direction, bool wholePanel);
    bool goTowards (juce::Point<int> direction);
    bool turn (juce::Slider&, double steps, bool fine);
    bool press (bool menu);
    juce::Rectangle<int> areaOf (const juce::Component&) const;
    juce::Component* panelOf (juce::Component*) const;
    void say (const juce::String&);

    juce::Component& inside;
    SafePointer<juce::Component> chosen;
    SafePointer<juce::Slider> turning;
    int idle = 0, sayTicks = 0;
    juce::String words;
    juce::Rectangle<int> ring;
};

} // namespace root
