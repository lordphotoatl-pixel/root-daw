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
/** Whether starting Root again brings the open one to the front. It's on unless it's switched off. */
inline constexpr const char* kOpenOnceKey = "openOnce";
/** Set in a Root that was opened beside another one. Its settings are never saved, so this isn't either. */
inline constexpr const char* kExtraKey = "extra";
/** Puts what was chosen on the Recording page back to work. */
void applyRecordingSettings (Context&, juce::PropertiesFile& settings);

void showShortcuts (juce::Component& parent);

/** A window that has to be closed before going on. It deletes itself. */
void launchDialog (juce::Component& parent, const juce::String& title, std::unique_ptr<juce::Component> content);
/** Closes the one this is in. */
void closeDialog (juce::Component& inside);

} // namespace root
