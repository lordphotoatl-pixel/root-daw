#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace root::mac
{

/** Rounds the corners of a window that draws its own title bar, as other Mac windows have them. */
void roundCorners (juce::Component& window, float radius);
void darkenTitleBar (juce::Component& window);

/** The system sometimes misses that the mouse button was let go after dragging a window's edge, while a plugin runs. The window
    would then follow the mouse until the next click. Called once, this ends such a drag as soon as no button is held. */
void letGoAfterResizing();

/** Asks whether Root may hear the audio inputs, the first time, and calls back on the message thread once that's answered.
    Opening an input without asking first would freeze Root until then. */
void askForInputs (std::function<void (bool allowed)>);

} // namespace root::mac
