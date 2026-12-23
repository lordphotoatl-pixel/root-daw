#pragma once

#include "Device.h"

namespace root
{

/** Machines that rewrite the notes on their way to an instrument: rolls, swing, chords, arpeggios. */
void addNoteMachines (std::vector<DeviceInfo>& list);

/** Fills in what every machine from kiln-instruments.json has in common. */
DeviceInfo readMachineInfo (const juce::var& machine);

} // namespace root
