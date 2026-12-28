#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

/** A real hand on the mouse and the keyboard: what it does goes through the operating system, the way a person's does,
    so it finds a button that's covered by something, or a window that isn't where it says it is. */
struct Hand
{
    Hand();
    ~Hand();
    /** False where there's no screen, or no way to move its mouse. */
    bool works() const;

    enum Button { left, right };
    void moveTo (juce::Point<int> screen);
    /** Waits until the program has noticed. False if it never does. */
    bool press (Button = left);
    bool letGo (Button = left);
    bool click (juce::Point<int> screen, Button = left);
    bool doubleClick (juce::Point<int> screen);
    /** In steps, as a real one goes. */
    bool drag (juce::Point<int> from, juce::Point<int> to, Button = left, int steps = 6);
    void wheel (int notches);     // up is positive

    /** A key by JUCE's code for it. Letters are typed small. */
    void keyDown (int code);
    void keyUp (int code);
    void key (int code, int modifiers = 0);
    void type (const juce::String& text);
    void hold (int modifiers);
    void letGoOf (int modifiers);

    /** Lets the program run for a while. */
    static void wait (int milliseconds);

private:
    void postMove (juce::Point<int>);
    void postButton (Button, bool down);
    void postWheel (int notches);
    void postKey (int code, bool down);
    struct Native;
    std::unique_ptr<Native> native;
    juce::Point<int> at;
    juce::uint32 lastUp = 0;
};
