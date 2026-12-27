#pragma once

#include "Theme.h"

namespace root
{

/** Lights up what the mouse points at and says what it does, on top of everything in a window. It can also walk through a few places first.
    It's the same in every window: on in all of them, or in none. */
class Guide : public juce::Component, private juce::Timer
{
public:
    /** One stop on a walk: a place to light up, or none for a word in the middle. */
    struct Step { juce::String title, text; std::function<juce::Rectangle<int>()> place; };

    explicit Guide (juce::Component& view);
    ~Guide() override;

    static void setOn (bool);
    static bool isOn()    { return on; }
    /** Told when somebody presses its own button to turn it off. */
    static std::function<void()> onTurnedOff;

    void walk (std::vector<Step>, std::function<void()> then = {});
    bool isWalking() const    { return ! steps.empty(); }
    void endWalk();
    /** Enter and the arrows go through the steps, Escape leaves. */
    bool handleKey (const juce::KeyPress&);

    /** What there is to say about a control, or about the nearest thing it's in. */
    struct Words { juce::String name, text; const juce::Component* about = nullptr; };
    static Words explain (const juce::Component& at, const juce::Component& within);

    bool hitTest (int x, int y) override;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void show (juce::Rectangle<int> lit, const juce::String& name, const juce::String& text);
    void go (int by);
    juce::Rectangle<int> placeCard (int height) const;

    static bool on;
    juce::Component& view;
    std::vector<Step> steps;
    std::function<void()> finished;
    size_t step = 0;
    juce::Rectangle<int> lit, card, wanted;
    juce::String name, text;
    juce::TextLayout words;
    juce::TextButton next { "Next" }, back { "Back" }, skip { "Skip" }, off { "Guide is on. Point at anything. F4 turns it off" };
    int resting = 0;
};

} // namespace root
