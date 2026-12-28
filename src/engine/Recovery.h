#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <optional>

namespace root
{

/** Sound got out of a file that the usual readers turn away, or would play wrong. */
struct Recovered
{
    juce::AudioBuffer<float> sound;
    double rate = 0.0;
    bool damaged = false;            // false when nothing was wrong with the file: it's only a kind the usual readers don't take
    bool cutShort = false;           // the end is missing
    bool guessed = false;            // the file no longer says what kind of sound it holds, or how fast it goes
    double silentSeconds = 0.0;      // what couldn't be read, kept as silence so the rest stays in time

    /** What was wrong, in a sentence or two. */
    juce::String describe() const;
};

/** Everything in a file. Parts that the disk can't read any more are zeros. */
struct FileBytes
{
    explicit FileBytes (const juce::File& file);
    juce::MemoryBlock data;
    bool unreadable = false;         // some of it was
};

/** False if a file of a kind Root knows is cut short or damaged. A kind it doesn't know counts as whole. */
bool looksWhole (const juce::MemoryBlock& file);

/** Gets out whatever sound is left, going by what's in the file and not by its name.
    The extension only matters once nothing in the file says what it is. */
std::optional<Recovered> recoverSound (const juce::MemoryBlock& file, const juce::String& extension);

} // namespace root
