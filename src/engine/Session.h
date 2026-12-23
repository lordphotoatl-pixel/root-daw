#pragma once

#include "Engine.h"
#include "Project.h"
#include "VoicePitch.h"
#include <map>
#include <set>

namespace root
{

/** Where the renderer's channels, devices and routes come from: the live ones are kept from edit to edit, an export gets its own. */
struct RenderParts
{
    std::function<std::shared_ptr<TrackChannel> (const Track&)> channelFor;
    std::function<DeviceNodePtr (const DeviceState&)> deviceFor;
    std::function<std::shared_ptr<RouteState> (int from, int to)> routeFor;    // to is 0 for the master
};

/** Builds what the renderer needs from a project. Clips whose audio isn't loaded are skipped. */
std::vector<RenderTrack> buildTracks (const Project& project, const AudioPool& pool, double sampleRate, const RenderParts& parts);
RenderMaster buildMaster (const Project& project, double sampleRate, const RenderParts& parts);
std::shared_ptr<TrackChannel> makeChannel (const Track& track);
DeviceNodePtr makeDevice (const DeviceState& state, double sampleRate, bool offline = false);   // null if the type is unknown

/** The whole mix with channels and devices of its own, for rendering away from the live engine. */
struct RenderMix
{
    std::vector<RenderTrack> tracks;
    RenderMaster master;
    float masterGain = 1.0f;
    double bpm = 120.0;
    int beatsPerBar = 4, beatUnit = 4;
};
RenderMix buildMix (const Project& project, const AudioPool& pool, double sampleRate);

/** The open project: editing, undo, files and recording. Message thread only.
    Sends a change message whenever the project, or anything about its state, has changed. */
class Session : public juce::ChangeBroadcaster,
                private juce::Timer,
                private juce::ChangeListener
{
public:
    explicit Session (Engine& engine);
    ~Session() override;

    //==== Project files =======================================================
    /** Creates <folder>/<name>/<name>.root with an Audio folder next to it. */
    juce::Result createProject (const juce::File& parentFolder, const juce::String& name);
    /** With recover, opens what was there when Root last closed without saving. */
    juce::Result openProject (const juce::File& file, bool recover = false);
    juce::Result save();
    /** Makes a project of its own out of this one, with every recording it uses. This one stays open. */
    juce::Result saveCopy (const juce::File& parentFolder, const juce::String& name);

    //==== Backups =============================================================
    /** While there are unsaved changes, a copy of the project is kept here. It's there after a crash, and gone after saving. */
    static juce::File getRecoveryFile (const juce::File& projectFile);
    /** The unsaved changes aren't wanted. */
    void discardRecovery();
    /** Earlier versions, newest first. Saving puts the version before it aside, at most once in five minutes. */
    std::vector<juce::File> getBackups() const;
    /** Goes back to an earlier version, as one step that can be undone. */
    juce::Result restoreBackup (const juce::File& backup);
    int backupSeconds = 15;                  // how often the recovery copy is brought up to date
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

    /** Turning a knob or a fader. If it's automated, or automation is being written, the move goes into the song at the playhead. */
    void beginControl (int trackId, const Control& control);
    void moveControl (int trackId, const Control& control, float value);
    void endControl();
    /** Leaves a trace of everything that's turned while playing. */
    bool isWritingAutomation() const         { return writeAutomation; }
    void setWritingAutomation (bool on)      { writeAutomation = on; sendChangeMessage(); }
    /** Where a control is now, following its automation. */
    float getControlNow (int trackId, const Control& control) const    { return project.getValueAt (trackId, control, getPlayheadSeconds()); }
    double getPlayheadSeconds() const        { return (double) engine.getPlayhead() / engine.getSampleRate(); }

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

    /** The running device itself, for opening a plugin's own window. Null if there is none. */
    DeviceNodePtr getDevice (int deviceId) const
    {
        const auto found = devices.find (deviceId);
        return found != devices.end() ? found->second : nullptr;
    }
    /** Brings what other companies' plugins remember into the project. Call before saving or exporting. */
    void capturePlugins();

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
    const Loudness& getLoudness() const      { return engine.loudness; }
    Scope& getScope() const                  { return engine.scope; }

    /** Something the person should know about, such as a file that couldn't be read. */
    std::function<void (const juce::String&)> onMessage;

    /** Tests call this instead of waiting for the message loop. */
    void pump()                              { timerCallback(); }

private:
    void timerCallback() override;
    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void changed();
    void rebuild();
    void pushUndo();
    void restore (Project);
    void resetFor (Project, const juce::File& file);
    void loadProjectAudio();
    void finishRecording();
    void tuneVoices();
    void writeRecovery();
    void followPlugins();
    void followTouch();
    void writePoint (int trackId, const Control& control, float value);
    void say (const juce::String& message) const    { if (onMessage) onMessage (message); }

    Engine& engine;
    AudioPool pool;
    juce::ThreadPool loader { juce::ThreadPoolOptions{}.withNumberOfThreads (2) };
    juce::TimeSliceThread diskThread { "Root disk writer" };

    Project project;
    juce::File projectFile;
    bool dirty = false;

    /** Keeps a copy that's still being written from turning up after it was thrown away. */
    struct RecoverySlot { juce::CriticalSection lock; bool closed = false; };
    std::shared_ptr<RecoverySlot> recoverySlot = std::make_shared<RecoverySlot>();
    int recoveredRevision = 0;
    juce::uint32 lastRecovery = 0;
    bool recordingNoted = false;

    /** A control that's being held right now. */
    struct Touch
    {
        bool open = false, writing = false;
        int trackId = 0;
        Control control;
        float value = 0.0f;
        double started = 0.0, last = 0.0;
        AutoLane before;
    };
    Touch touch;
    bool writeAutomation = false;
    std::vector<Project> undoStack, redoStack;
    std::map<int, std::shared_ptr<TrackChannel>> channels;
    std::map<int, DeviceNodePtr> devices;
    std::map<std::pair<int, int>, std::shared_ptr<RouteState>> routes;
    std::map<int, int> pluginLatency;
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
