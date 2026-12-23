#pragma once

#include "Session.h"

namespace root
{

struct ExportSettings
{
    juce::File file;
    double start = 0.0, end = 0.0;   // seconds
    int bitsPerSample = 24;
};

struct ExportResult
{
    juce::Result result { juce::Result::ok() };
    float peak = 0.0f;               // above 1.0 the file clips
};

/** Renders the mix to a stereo WAV, faster than real time. Safe on any thread: pass tracks with their own channels. */
ExportResult exportMix (std::vector<RenderTrack> tracks, float masterGain, double sampleRate,
                        const ExportSettings& settings, const std::function<bool (double)>& progress);

} // namespace root
