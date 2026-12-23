#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace root::mac
{

/** Rounds the corners of a window that draws its own title bar, as other Mac windows have them. */
void roundCorners (juce::Component& window, float radius);
void darkenTitleBar (juce::Component& window);

} // namespace root::mac
