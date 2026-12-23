#pragma once

#include "Session.h"
#include <optional>

namespace root
{

struct ExportSettings
{
    enum class Format { wav, flac, ogg };

    juce::File file;
    double start = 0.0, end = 0.0;   // seconds
    int bitsPerSample = 24;          // 16, 24, or 32 for floating point (WAV only)
    bool tail = false;               // carry on past the end until echoes and reverbs have died away
    Format format = Format::wav;
    double sampleRate = 0.0;         // 0: the same as the project
    std::optional<float> loudness {};// bring it to this many LUFS, holding the peaks under the ceiling
    float ceilingDb = -1.0f;         // true peak
};

struct ExportResult
{
    juce::Result result { juce::Result::ok() };
    float peak = 0.0f;               // of the mix as it came. Above 1.0 it clips, unless the loudness was set
    float loudness = -70.0f;         // of the finished file, in LUFS
    float truePeakDb = -70.0f;
};

/** Renders the mix to a stereo file, faster than real time. Safe on any thread: the mix has its own channels and devices. */
ExportResult exportMix (RenderMix mix, double sampleRate,
                        const ExportSettings& settings, const std::function<bool (double)>& progress);

/** The song with only one track in it. It still goes through its groups and what it's sent to, but not the master's machines and fader. */
Project isolateTrack (const Project& project, int trackId);
/** The tracks that make sense as files of their own: not groups, not muted, and with something on them. */
std::vector<int> getStemTracks (const Project& project);

juce::String getExtension (ExportSettings::Format format);

} // namespace root
