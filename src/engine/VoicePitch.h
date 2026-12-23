#pragma once

#include "AudioData.h"
#include "Project.h"

namespace root
{

/** What a recording's voice does: its pitch over time, and the notes that makes. */
struct VoiceTrace
{
    double origin = 0.0, hop = 0.005;       // the time of the first entry, and the time between entries
    std::vector<float> pitch;               // as a note number with decimals, or 0 where nothing is sung
    std::vector<TunedNote> notes;

    float at (double seconds) const
    {
        const auto index = (juce::int64) std::llround ((seconds - origin) / hop);
        return index >= 0 && index < (juce::int64) pitch.size() ? pitch[(size_t) index] : 0.0f;
    }
};

using VoiceTracePtr = std::shared_ptr<const VoiceTrace>;

/** Works out the pitch of a single voice. Takes about a second for each minute, so not on the message thread. */
VoiceTracePtr traceVoice (const AudioData& audio);

/** A copy of a recording with its notes moved to where they should be. Everything between the notes stays as recorded.
    Give it the last version and the notes that made it, and only the phrases that changed are worked out again. */
AudioDataPtr tuneVoice (const AudioData& audio, const VoiceTrace& trace, const std::vector<TunedNote>& notes,
                        const AudioDataPtr& before = {}, const std::vector<TunedNote>& notesBefore = {});

/** How far a note's sound is shifted at one moment, in semitones, given what was sung there (0 = nothing clear). */
float shiftOf (const TunedNote& note, float sung);

} // namespace root
