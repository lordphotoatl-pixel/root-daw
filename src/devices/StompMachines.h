#pragma once

#include "Device.h"

namespace root
{

/** Stomp: pedals, amps and speaker cabinets. */
void addStompPedals (std::vector<DeviceInfo>& list);
/** Stomp: guitars, bass, keys and drums that are worked out as they sound, not played back from recordings. */
void addStompInstruments (std::vector<DeviceInfo>& list);

} // namespace root
