#pragma once

#include "Rack.h"

namespace root
{

/** The moving picture on a device's plate, such as the note being sung. */
class DeviceDisplay : public juce::Component
{
public:
    DeviceDisplay()    { setInterceptsMouseClicks (false, false); }
    virtual int getPreferredWidth() const    { return 190; }
    /** Called 30 times a second with the numbers the device is showing. */
    virtual void tick (const std::array<float, 6>& shown, bool on) = 0;
};

/** A machine's own picture if it has one, and otherwise a live one of what it does to the sound. */
std::unique_ptr<DeviceDisplay> makeDisplay (const DeviceInfo& info, const ModuleStyle& style, std::function<DeviceNodePtr()> source);

/** Paints a line with light spilling off it. */
void drawGlow (juce::Graphics& g, const juce::Path& path, juce::Colour colour, float thickness = 1.6f);

juce::String noteName (int pitch);

} // namespace root
