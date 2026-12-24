#pragma once

#include "AudioGraph.h"
#include "Automation.h"
#include "Outside.h"
#include "devices/Device.h"
#include <juce_audio_utils/juce_audio_utils.h>
#include <optional>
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

/** How much of a track also goes to a group, on its way to the mix. */
struct Send
{
    int target = 0;
    float gainDb = -12.0f;
    bool beforeFader = false;
    bool operator== (const Send&) const = default;
};

/** Where a track or a send can go besides a group: straight out of the computer, without passing the Mix Bus.
    Channels are numbered as in Outside: the audio interface's from 0, the bridge to other DAWs from Outside::kBridge. */
struct DirectOut
{
    static constexpr int kFirst = -1000;
    static int to (int channel)          { return kFirst - channel; }
    static bool is (int target)          { return target <= kFirst && Outside::slotOf (kFirst - target) >= 0 && Outside::slotOf (kFirst - target + 1) >= 0; }
    static int channelOf (int target)    { return kFirst - target; }
};

/** A fader for several tracks at once. No sound goes through it: it turns its tracks up and down, on top of their own faders. */
struct Vca
{
    int id = 0;
    juce::String name;
    float gainDb = 0.0f;
    bool mute = false, solo = false;
};

struct Marker
{
    int id = 0;
    double time = 0.0;
    juce::String name;
};

struct Track
{
    bool hasInstrument() const;
    const Send* findSend (int group) const
    {
        const auto found = std::find_if (sends.begin(), sends.end(), [group] (const Send& send) { return send.target == group; });
        return found != sends.end() ? &*found : nullptr;
    }
    Send* findSend (int group)          { return const_cast<Send*> (std::as_const (*this).findSend (group)); }
    int id = 0;
    juce::String name;
    juce::uint32 colour = 0xffe5534b;
    float gainDb = 0.0f, pan = 0.0f;
    bool mute = false, solo = false, armed = false, monitor = false;
    bool soloSafe = false;              // stays on when something else is on solo, as an echo return should
    int  vca = 0;                       // the VCA that turns it up and down with others, or 0
    static constexpr int kMixInput = 2000;
    int  input = 0;                     // a channel, numbered as in Outside, or kMixInput to record the finished mix
    bool stereoInput = false;
    std::vector<Clip> clips;
    std::vector<Clip> takes;            // everything recorded here, oldest first, to pick the best parts from
    std::vector<DeviceState> devices;   // the sound passes through these in order
    bool isGroup = false;               // it carries the sound of other tracks and has no clips of its own
    int output = 0;                     // the group it plays into, 0 for the Mix Bus, or a DirectOut
    std::vector<Send> sends;
    std::vector<AutoLane> automation;
};

/** Devices as they're saved, in projects and presets. An empty answer: there's no such device. */
juce::var devicesToVar (const std::vector<DeviceState>& devices);
std::optional<DeviceState> deviceFromVar (const juce::var& saved);

/** The whole song, as plain data. Copying it is cheap, which is what makes undo simple. */
struct Project
{
    static constexpr int kVersion = 5;           // of the file format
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
    std::vector<AutoLane> masterAutomation;
    std::vector<Vca> vcas;
    std::vector<Marker> markers;                 // in order of time
    juce::File reference;                        // a finished song to hold this one against while mastering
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
    /** A track that other tracks play into, or send to. */
    Track& addGroup (const juce::String& groupName = {});
    /** Copies a track with everything on it. Returns the copy's id, or 0. */
    int duplicateTrack (int trackId);
    Vca& addVca (const juce::String& vcaName = {});
    Vca* findVca (int vcaId);
    const Vca* findVca (int vcaId) const;
    /** What a track's VCA adds to its fader, as a gain. */
    float getVcaGain (const Track& track) const;

    /** Whether one track may play into another: only groups take sound in, and it must never come back round.
        The Mix Bus (0) and direct outs always can. */
    bool canRoute (int from, int to) const;
    /** Whether a device on a track, or on the master, may listen to another track. */
    bool canListen (int trackId, int to) const;
    /** What a device listens to. 0 for nothing. False if that would go round in a circle. */
    bool setSidechain (int deviceId, int trackId);
    /** The track a device is on, kMaster, or 0. */
    int findOwner (int deviceId) const;
    /** Everything that plays into something, sidechains too. */
    AudioGraph makeGraph (const std::function<int (const DeviceState&)>& latencyOf = {}) const;
    /** Tracks in an order where everything that plays into a group comes before it. */
    std::vector<int> getMixOrder() const;

    //==== Automation ==========================================================
    std::vector<AutoLane>* findAutomation (int trackId);
    const std::vector<AutoLane>* findAutomation (int trackId) const;
    AutoLane* findLane (int trackId, const Control& control);
    const AutoLane* findLane (int trackId, const Control& control) const;
    /** Starts automating a control, with one point where it is now. */
    AutoLane* addLane (int trackId, const Control& control);
    /** Where a control has been put by hand. */
    float getValue (int trackId, const Control& control) const;
    void setValue (int trackId, const Control& control, float value);
    /** Where a control is at a moment in the song, automation and all. */
    float getValueAt (int trackId, const Control& control, double time) const;
    bool isStepped (const Control& control) const;
    juce::String getControlName (int trackId, const Control& control) const;
    juce::String getControlText (const Control& control, float value) const;

    int addMarker (double time, const juce::String& markerName = {});
    void sortMarkers();

    /** Clears up after an edit: routes to groups that are gone, and automation of things that are gone. */
    void tidy();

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
