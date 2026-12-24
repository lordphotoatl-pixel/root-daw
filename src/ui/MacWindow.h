#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace root::mac
{

/** Rounds the corners of a window that draws its own title bar, as other Mac windows have them. */
void roundCorners (juce::Component& window, float radius);
void darkenTitleBar (juce::Component& window);

/** Asks whether Root may hear the audio inputs, the first time, and calls back on the message thread once that's answered.
    Opening an input without asking first would freeze Root until then. */
void askForInputs (std::function<void (bool allowed)>);

/** Whether a letter's or a number's key is held. JUCE forgets every key that's held as soon as Shift changes, which would cut off the notes being played. */
bool isKeyHeld (char key);

} // namespace root::mac
