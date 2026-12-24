#pragma once

#include "Codecs.h"
#include "Session.h"
#include <optional>

namespace root
{

struct ExportSettings
{
    juce::File file;
    double start = 0.0, end = 0.0;   // seconds
    int bitsPerSample = 24;          // 16, 24, or 32 for floating point (WAV only)
    int kbps = 256;                  // for the kinds that leave out what's hard to hear
    bool tail = false;               // carry on past the end until echoes and reverbs have died away
    FileKind kind = FileKind::wav;
    juce::String title;              // for players to show
    double sampleRate = 0.0;         // 0: the same as the project
    std::optional<float> loudness {};// bring it to this many LUFS, holding the peaks under the ceiling
    float ceilingDb = -1.0f;         // true peak
    bool dither = true;              // for 16 and 24 bits: a trace of noise, so quiet endings fade away instead of breaking up
    double speed = 1.0;              // for film and video that's been pulled: plays this many times faster, pitch and all. See kPullDown
    static constexpr double kPullDown = 1000.0 / 1001.0, kPullUp = 1001.0 / 1000.0;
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

/** The song with only one track in it, or only one group with everything that plays into it. It still goes through
    its groups and what it's sent to, and tracks its devices listen to still set them off. The master's machines and
    fader are left out, unless throughMaster is set. */
Project isolateTrack (const Project& project, int trackId, bool throughMaster = false);
/** The tracks that make sense as files of their own: not groups, not muted, and with something on them. */
std::vector<int> getStemTracks (const Project& project);
/** The groups that something plays into and that aren't muted, for stems of drums, vocals and so on. */
std::vector<int> getStemGroups (const Project& project);
/** Something in the song goes out through the audio interface and back. A file made faster than real time has to do without it:
    record the Mix Bus on a track instead (Track::kMixInput). */
bool usesHardware (const Project& project);


} // namespace root
