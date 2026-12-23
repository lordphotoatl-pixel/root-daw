#pragma once

#include <array>
#include <bitset>
#include <juce_core/juce_core.h>

namespace root
{

/** The channels that lead out of Root: the audio interface's, and those of the Root Bridge to other DAWs.

    Everything that names a channel uses one numbering. The interface's come first, from 0. The bridge's start at
    kBridge. Inside a block they share one set of slots, so nothing else has to know the difference. */
class Outside
{
public:
    static constexpr int kInterface = 64;            // channels of the interface that can be used
    static constexpr int kBridge = 1000, kBridgeChannels = 16;
    static constexpr int kSlots = kInterface + kBridgeChannels;
    static constexpr int kMaxBlock = 512;

    /** Where a channel is, or -1 if there's no such channel. */
    static int slotOf (int channel) noexcept
    {
        return juce::isPositiveAndBelow (channel, kInterface) ? channel
             : juce::isPositiveAndBelow (channel - kBridge, kBridgeChannels) ? kInterface + channel - kBridge : -1;
    }

    //==== Audio thread ========================================================
    void begin() noexcept    { touched.reset(); }

    /** A buffer to add sound to, for one slot. Silent when it's first asked for in a block. */
    float* out (int slot) noexcept
    {
        auto& buffer = outs[(size_t) slot];
        if (! touched[(size_t) slot])
        {
            touched.set ((size_t) slot);
            buffer.fill (0.0f);
        }
        return buffer.data();
    }
    bool isUsed (int slot) const noexcept    { return touched[(size_t) slot]; }

    /** What comes in on a slot, from the start of this block. Null if nothing does. */
    const float* in (int slot) const noexcept
    {
        return inputs != nullptr && juce::isPositiveAndBelow (slot, numInputs) && inputs[slot] != nullptr ? inputs[slot] + inputOffset : nullptr;
    }

    const float* const* inputs = nullptr;
    int numInputs = 0, inputOffset = 0;

private:
    std::array<std::array<float, kMaxBlock>, kSlots> outs {};
    std::bitset<kSlots> touched;
};

} // namespace root
