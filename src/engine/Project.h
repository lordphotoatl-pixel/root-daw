#pragma once

#include "devices/Device.h"
#include <juce_audio_utils/juce_audio_utils.h>
#include <vector>

namespace root
{

/** One note in a clip. Times are in quarter notes, so notes follow the tempo. */
struct Note
{
    double start = 0.0, length = 0.25;
    int pitch = 60;
    float velocity = 0.8f;
    bool operator== (const Note&) const = default;
};

/** One sung note in a recording. Times are in seconds from the start of the file. */
struct TunedNote
{
    double start = 0.0, length = 0.0;
    float sung = 60.0f, target = 60.0f;    // where the voice was, and where it should be
    float wobble = 1.0f;                   // how much of the singer's own movement stays: 0 is dead straight
    float formant = 0.0f;                  // the size of the mouth, in semitones

    double end() const                     { return start + length; }
    bool isChanged() const                 { return std::abs (target - sung) > 1.0e-4f || std::abs (wobble - 1.0f) > 1.0e-4f || std::abs (formant) > 1.0e-4f; }
    bool operator== (const TunedNote&) const = default;
};

/** A piece of an audio file, or a run of notes, on the timeline. All times are in seconds. */
struct Clip
{
    int id = 0;
    juce::String name;
    juce::File file;
    double start = 0.0, offset = 0.0, length = 0.0;   // offset: where in the file the clip begins
    double fadeIn = 0.0, fadeOut = 0.0;
    float  gainDb = 0.0f;
    bool   isNotes = false;                           // then there is no file
    std::vector<Note> notes {};                       // timed from where the clip's start would be with no offset

    std::vector<TunedNote> tuning {};                 // every sung note in the file, once one has been changed

    double end() const    { return start + length; }
    bool isTuned() const  { return std::any_of (tuning.begin(), tuning.end(), [] (const auto& note) { return note.isChanged(); }); }
};

struct Track
{
    bool hasInstrument() const;
    int id = 0;
    juce::String name;
    juce::uint32 colour = 0xffe5534b;
    float gainDb = 0.0f, pan = 0.0f;
    bool mute = false, solo = false, armed = false, monitor = false;
    int  input = 0;
    bool stereoInput = false;
    std::vector<Clip> clips;
    std::vector<Clip> takes;            // everything recorded here, oldest first, to pick the best parts from
    std::vector<DeviceState> devices;   // the sound passes through these in order
};

/** The whole song, as plain data. Copying it is cheap, which is what makes undo simple. */
struct Project
{
    static constexpr double kMinClip = 0.01;
    static constexpr int kMaxDevices = 12;       // per track
    static constexpr int kMaster = -1;           // stands for the master wherever a track id is expected

    juce::String name { "Untitled" };
    double bpm = 120.0;
    int key = 0, scale = 0;                      // the song's key, for tuning: 0 is C, and see kScaleNames
    int beatsPerBar = 4, beatUnit = 4;
    bool loopOn = false;
    double loopStart = 0.0, loopEnd = 8.0;
    float masterDb = 0.0f;
    std::vector<Track> tracks;
    std::vector<DeviceState> masterDevices;
    int nextId = 1;

    Track* findTrack (int trackId);
    const Track* findTrack (int trackId) const;
    Clip* findClip (int clipId, Track** owner = nullptr);
    const Clip* findClip (int clipId) const;

    /** The device chain of a track, or of the master. Null if the track is gone. */
    std::vector<DeviceState>* findChain (int trackId);
    const std::vector<DeviceState>* findChain (int trackId) const;
    DeviceState* findDeviceState (int deviceId, std::vector<DeviceState>** chain = nullptr);
    const DeviceState* findDeviceState (int deviceId) const;
    /** Returns the new device's id, or 0 if the type is unknown or the chain is full. */
    int addDevice (int trackId, const juce::String& type, int index = 1000);

    Track& addTrack (const juce::String& trackName = {});

    /** Puts a clip on a track. Whatever it lands on is trimmed back or split, so clips never overlap. */
    void placeClip (Track& track, Clip clip);
    bool removeClip (int clipId);
    /** Splits a clip in two. Returns the id of the right-hand part, or 0 if the time isn't inside the clip. */
    int splitClip (int clipId, double time);

    /** Puts part of a take on the track itself, over whatever is there. Returns the new clip's id, or 0. */
    int useTake (int trackId, int takeId, double from, double to);

    /** Changes the tempo. Notes keep their place in the bar. Recorded audio stays where it is in seconds. */
    void setTempo (double newBpm);
    /** Adds an empty clip for notes. Returns its id, or 0. */
    int addNoteClip (int trackId, double start, double length);

    double getLength() const;
    double secondsPerBeat() const    { return 60.0 / bpm * 4.0 / beatUnit; }
    double secondsPerBar() const     { return secondsPerBeat() * beatsPerBar; }

    /** File paths are stored relative to the project folder, so the folder can be moved. */
    juce::String toJson (const juce::File& folder) const;
    static juce::Result fromJson (const juce::String& text, const juce::File& folder, Project& result);
};

} // namespace root
