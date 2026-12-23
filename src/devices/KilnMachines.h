#pragma once

#include "Device.h"

namespace root
{

/** Adds Kiln's machines, built from the chains in assets/data/kiln-effects.json. */
void addKilnMachines (std::vector<DeviceInfo>& list);

} // namespace root
