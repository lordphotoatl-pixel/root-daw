#pragma once

#include "engine/Export.h"
#include "View.h"

namespace root
{

/** What the person asked to export. */
struct ExportPlan
{
    bool mix = true, tracks = false, groups = false;    // the whole mix, a file per track, a file per group
    bool throughMixBus = false;              // whether those files get the Mix Bus's machines and fader too
    ExportSettings settings;                 // everything but the file
};

/** Asks what to export, and how. The choices are remembered. */
void showExportOptions (juce::Component& parent, juce::PropertiesFile&, const Project&, double rate, std::function<void (ExportPlan)> then);

/** Audio devices, plugins, and what Root is. */
enum SettingsPage { kAudioPage, kRecordingPage, kPluginsPage, kLookPage, kAboutPage };
void showSettingsWindow (juce::Component& parent, Context&, juce::PropertiesFile& settings, int page);
/** Puts what was chosen on the Recording page back to work. */
void applyRecordingSettings (Context&, juce::PropertiesFile& settings);

void showShortcuts (juce::Component& parent);

} // namespace root
