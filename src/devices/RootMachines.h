#pragma once

#include "Device.h"

namespace root
{

/** Machines that belong to the mixer rather than to a module: the hardware insert, and a ducker that listens to another track. */
void addRootMachines (std::vector<DeviceInfo>&);

constexpr const char* kHardwareInsert = "root.hardware";
constexpr const char* kDucker = "root.ducker";

/** The first channel of each pair a hardware insert uses, numbered as in Outside. False if it isn't one. */
bool getInsertChannels (const DeviceState&, int& out, int& in);
void setInsertChannels (DeviceState&, int out, int in);
/** How long the sound takes to go out and come back, in samples. */
int getInsertDelay (const DeviceState&);
void setInsertDelay (DeviceState&, int samples);

} // namespace root
