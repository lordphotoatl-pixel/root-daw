#pragma once

#include "Project.h"

namespace root
{

/** Sounds people keep: settings for one machine, or a whole chain. Each is a small file that can be shared. */
namespace Presets
{
    /** Documents/Root Presets, unless it's been changed. */
    juce::File getFolder();
    void setFolder (const juce::File& folder);

    juce::StringArray list (const DeviceInfo& device);
    juce::Result save (const DeviceState& device, const juce::String& name);
    /** Settings to put in a device of the same type. Its id is 0. */
    std::optional<DeviceState> load (const DeviceInfo& device, const juce::String& name);
    void remove (const DeviceInfo& device, const juce::String& name);

    /** Chains that come with Root, and ones people have saved. */
    struct Chain { juce::String name; bool builtIn = false, instrument = false; };
    std::vector<Chain> listChains();
    juce::Result saveChain (const std::vector<DeviceState>& chain, const juce::String& name);
    /** Empty if it can't be read. Every id is 0. */
    std::vector<DeviceState> loadChain (const juce::String& name, bool builtIn);
    void removeChain (const juce::String& name);
}

} // namespace root
