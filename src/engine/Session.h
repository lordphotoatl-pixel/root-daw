#pragma once

#include "Engine.h"
#include "Project.h"
#include "VoicePitch.h"
#include <map>
#include <set>

namespace root
{

/** Builds what the renderer needs from a project. Clips whose audio isn't loaded are skipped. */
std::vector<RenderTrack> buildTracks (const Project& project, const AudioPool& pool, double sampleRate,
                                      const std::function<std::shared_ptr<TrackChannel> (const Track&)>& channelFor,
                                      const std::function<DeviceNodePtr (const DeviceState&)>& deviceFor);
std::shared_ptr<TrackChannel> makeChannel (const Track& track);
DeviceNodePtr makeDevice (const DeviceState& state, double sampleRate);   // null if the type is unknown

/** The whole mix with channels and devices of its own, for rendering away from the live engine. */
struct RenderMix
{
    std::vector<RenderTrack> tracks;
    std::vector<DeviceNodePtr> masterDevices;
    float masterGain = 1.0f;
    double bpm = 120.0;
};
RenderMix buildMix (const Project& project, const AudioPool& pool, double sampleRate);

/** The open project: editing, undo, files and recording. Message thread only.
    Sends a change message whenever the project, or anything about its state, has changed. */
class Session : public juce::ChangeBroadcaster,
                private juce::Timer
{
public:
    explicit Session (Engine& engine);
    ~Session() override;

    //==== Project files =======================================================
    /** Creates <folder>/<name>/<name>.root with an Audio folder next to it. */
    juce::Result createProject (const juce::File& parentFolder, const juce::String& name);
    juce::Result openProject (const juce::File& file);
    juce::Result save();
    bool isOpen() const                      { return projectFile != juce::File(); }
    bool hasUnsavedChanges() const           { return dirty; }
    juce::File getProjectFile() const        { return projectFile; }
    juce::File getAudioFolder() const        { return projectFile.getSiblingFile ("Audio"); }

    //==== Editing =============================================================
    const Project& getProject() const        { return project; }
    /** Makes one undoable change. */
    void edit (const std::function<void (Project&)>& change);
    /** Call once when a drag starts, then adjust() while it moves: the whole drag is one undo step. */
    void beginGesture()                      { pushUndo(); }
    void adjust (const std::function<void (Project&)>& change);
    /** Changes a switch such as mute, solo or arm. These aren't part of undo. */
    void setSwitch (int trackId, const std::function<void (Track&)>& change);
    bool undo();
    bool redo();
    /** Goes up with every change, so a drag can tell if something else edited the project underneath it. */
    int getRevision() const                  { return revision; }
    bool canUndo() const                     { return ! undoStack.empty(); }
    bool canRedo() const                     { return ! redoStack.empty(); }

    //==== Audio files =========================================================
    /** Copies files into the project and adds them as clips. The first lands on trackId (0 = a new track). */
    void importFiles (const juce::Array<juce::File>& files, int trackId, double time);
    AudioDataPtr getAudio (const juce::File& file) const    { return pool.get (file); }
    bool isMissing (const juce::File& file) const           { return missing.count (file.getFullPathName()) > 0; }
    bool isLoading() const                                  { return jobsInFlight > 0; }
    const AudioPool& getPool() const                        { return pool; }

    //==== Singing =============================================================
    /** The pitch of a recording and the notes in it. Null while Root is still listening to it: ask again after a change message. */
    VoiceTracePtr getVoice (const juce::File& file);
    /** The sound of a clip as it plays, with its notes tuned. */
    AudioDataPtr getSound (const Clip& clip) const
    {
        const auto sound = clip.isTuned() ? pool.getTuned (clip.id) : nullptr;
        return sound != nullptr ? sound : pool.get (clip.file);
    }

    //==== Devices =============================================================
    /** What a device's display shows. The meaning of the number depends on the device. */
    float getShown (int deviceId, size_t index) const
    {
        const auto found = devices.find (deviceId);
        return found != devices.end() ? found->second->getShown (index) : 0.0f;
    }

    //==== Recording ===========================================================
    juce::Result startRecording (int countInBars);
    /** The track the keyboard plays, on top of any that are armed. */
    void setKeysTrack (int trackId);
    void stopTransport();
    bool isRecording() const                 { return activePass != nullptr; }
    /** Where the take being recorded now began: when going round a loop, this time round.
        False if the pass isn't running yet, for example during the count-in. */
    bool getRecordingStart (double& seconds) const;
    const std::vector<float>& getLiveWaveform (int trackId);     // one peak per kLiveInterval
    static constexpr double kLiveInterval = 1.0 / 30.0;

    //==== Meters, refreshed 30 times a second =================================
    struct Levels { float left = 0.0f, right = 0.0f, input = 0.0f; };
    Levels getLevels (int trackId) const;
    /** The loudest sample a device has put out since the last call. */
    float takeDevicePeak (int deviceId);
    Levels getMasterLevels() const           { return masterLevels; }

    /** Something the person should know about, such as a file that couldn't be read. */
    std::function<void (const juce::String&)> onMessage;

    /** Tests call this instead of waiting for the message loop. */
    void pump()                              { timerCallback(); }

private:
    void timerCallback() override;
    void changed();
    void rebuild();
    void pushUndo();
    void restore (Project);
    void resetFor (Project, const juce::File& file);
    void loadProjectAudio();
    void finishRecording();
    void tuneVoices();
    void say (const juce::String& message) const    { if (onMessage) onMessage (message); }

    Engine& engine;
    AudioPool pool;
    juce::ThreadPool loader { juce::ThreadPoolOptions{}.withNumberOfThreads (2) };
    juce::TimeSliceThread diskThread { "Root disk writer" };

    Project project;
    juce::File projectFile;
    bool dirty = false;
    std::vector<Project> undoStack, redoStack;
    std::map<int, std::shared_ptr<TrackChannel>> channels;
    std::map<int, DeviceNodePtr> devices;
    int keysTrack = 0;
    std::set<juce::String> missing;
    int generation = 0, voiceGeneration = 0, jobsInFlight = 0, revision = 0;

    std::shared_ptr<RecordPass> activePass, finishingPass;
    std::map<int, std::vector<float>> liveWaveforms;
    int liveRound = 0;

    /** The tuned sound of one clip, and what it was made from. */
    struct Tuned { AudioDataPtr sound; std::vector<TunedNote> notes; juce::File file; bool busy = false; };
    std::map<int, Tuned> tuned;
    std::map<juce::String, VoiceTracePtr> voices;    // null while being worked out
    std::map<int, Levels> levels;
    Levels masterLevels;

    JUCE_DECLARE_WEAK_REFERENCEABLE (Session)
};

} // namespace root
