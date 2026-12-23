#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <vector>

namespace root
{

/** A piece of an audio file on the timeline. All times are in seconds. */
struct Clip
{
    int id = 0;
    juce::String name;
    juce::File file;
    double start = 0.0, offset = 0.0, length = 0.0;   // offset: where in the file the clip begins
    double fadeIn = 0.0, fadeOut = 0.0;
    float  gainDb = 0.0f;

    double end() const    { return start + length; }
};

struct Track
{
    int id = 0;
    juce::String name;
    juce::uint32 colour = 0xffe5534b;
    float gainDb = 0.0f, pan = 0.0f;
    bool mute = false, solo = false, armed = false, monitor = false;
    int  input = 0;
    bool stereoInput = false;
    std::vector<Clip> clips;
};

/** The whole song, as plain data. Copying it is cheap, which is what makes undo simple. */
struct Project
{
    static constexpr double kMinClip = 0.01;

    juce::String name { "Untitled" };
    double bpm = 120.0;
    int beatsPerBar = 4, beatUnit = 4;
    bool loopOn = false;
    double loopStart = 0.0, loopEnd = 8.0;
    float masterDb = 0.0f;
    std::vector<Track> tracks;
    int nextId = 1;

    Track* findTrack (int trackId);
    const Track* findTrack (int trackId) const;
    Clip* findClip (int clipId, Track** owner = nullptr);
    const Clip* findClip (int clipId) const;

    Track& addTrack (const juce::String& trackName = {});

    /** Puts a clip on a track. Whatever it lands on is trimmed back or split, so clips never overlap. */
    void placeClip (Track& track, Clip clip);
    bool removeClip (int clipId);
    /** Splits a clip in two. Returns the id of the right-hand part, or 0 if the time isn't inside the clip. */
    int splitClip (int clipId, double time);

    double getLength() const;
    double secondsPerBeat() const    { return 60.0 / bpm * 4.0 / beatUnit; }
    double secondsPerBar() const     { return secondsPerBeat() * beatsPerBar; }

    /** File paths are stored relative to the project folder, so the folder can be moved. */
    juce::String toJson (const juce::File& folder) const;
    static juce::Result fromJson (const juce::String& text, const juce::File& folder, Project& result);
};

} // namespace root
