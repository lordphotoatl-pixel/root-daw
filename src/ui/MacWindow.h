#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace root::mac
{

/** Rounds the corners of a window that draws its own title bar, as other Mac windows have them. */
void roundCorners (juce::Component& window, float radius);

/** Asks whether Root may hear the audio inputs, the first time, and calls back on the message thread once that's answered.
    Opening an input without asking first would freeze Root until then. */
void askForInputs (std::function<void (bool allowed)>);

/** Whether a letter's or a number's key is held. JUCE forgets every key that's held as soon as Shift changes, which would cut off the notes being played. */
bool isKeyHeld (char key);

/** Calls back on the message thread after a key went down or up. A key that's let go isn't always told to the window that heard it go down, and its note would play on. */
void whenKeysChange (std::function<void()>);

/** How long apart two clicks may be, as this person set it on their Mac. */
int doubleClickTime();

} // namespace root::mac
