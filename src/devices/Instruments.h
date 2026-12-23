#pragma once

#include "Device.h"

namespace root
{

/** Kiln's instruments, described in assets/data/kiln-instruments.json and played by one shared voice engine. */
void addInstruments (std::vector<DeviceInfo>& list);
/** WestFold: a complex oscillator into a wavefolder and a low-pass gate. */
void addWestFold (std::vector<DeviceInfo>& list);

} // namespace root
