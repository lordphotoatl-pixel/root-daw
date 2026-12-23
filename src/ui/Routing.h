#pragma once

#include "Controls.h"

namespace root
{

/** The channels the audio interface has turned on, in the order the engine numbers them. */
juce::StringArray getChannelNames (Context& c, bool inputs);
/** "Out 3-4", or "Bridge 2" for a lane to another program. */
juce::String getPairName (int channel, bool input);

/** Pairs of channels to pick from: the interface's, and the bridge to other programs. chosen is the first of a pair, or -1. */
juce::PopupMenu makePairMenu (Context& c, bool inputs, int chosen, std::function<void (int channel)> then);
/** What turns a track up and down together with others. */
juce::PopupMenu makeVcaMenu (Context& c, int trackId);
/** What a machine listens to besides its own track. */
juce::PopupMenu makeSidechainMenu (Context& c, int deviceId);
juce::String getSidechainName (Context& c, int deviceId);
/** VCA, solo safe and printing, for a track's or the Mix Bus's own menu. */
void addMixItems (Context& c, juce::PopupMenu& menu, int trackId);
/** Which side of the faders the meters look at. */
juce::PopupMenu makeMeterMenu (Context& c);

} // namespace root
