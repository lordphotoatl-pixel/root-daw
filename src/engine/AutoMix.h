#pragma once

#include "Export.h"

namespace root
{

/** Listens to every track of a song and works out a first mix: levels, places between left and right, and a channel strip
    with EQ and compression. What somebody has already decided stays: muted tracks, automated volume and pan, tracks
    that have been panned, and strips that are there. */
namespace AutoMix
{
    enum class Role { kit, kick, snare, clap, hats, percussion, bass, lead, voice, backing, keys, guitar, pad, effect, other };

    struct Advice
    {
        int track = 0;
        Role role = Role::other;
        std::optional<float> gainDb, pan;
        std::optional<DeviceState> strip;     // to be added. Its id is given when it is
    };

    /** What a track is, by its name, or else by what plays on it. */
    Role findRole (const Project&, const Track&);

    /** Makes a mix to render. Called on other threads, up to three at a time. Nothing means: stop. */
    using Build = std::function<std::optional<RenderMix> (const Project&)>;

    /** Takes a while: call it off the message thread. Empty if it was stopped, or if there's nothing to mix. */
    std::vector<Advice> listen (const Project&, double sampleRate, const Build&, const std::function<bool (double)>& progress);

    /** Puts it to work, in one go. */
    void apply (Project&, const std::vector<Advice>&);
}

} // namespace root
