#pragma once

#include "engine/Export.h"
#include "View.h"

namespace root
{

/** What the person asked to export. */
struct ExportPlan
{
    bool mix = true, tracks = false;         // the whole mix, one file per track, or both
    ExportSettings settings;                 // everything but the file
};

/** Asks what to export, and how. The choices are remembered. */
void showExportOptions (juce::Component& parent, juce::PropertiesFile&, const Project&, std::function<void (ExportPlan)> then);

/** Audio devices, plugins, and what Root is. */
void showSettingsWindow (juce::Component& parent, juce::AudioDeviceManager&, juce::PropertiesFile& settings, int page);

void showShortcuts (juce::Component& parent);

} // namespace root
