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
    std::function<std::shared_ptr<RouteState> (int from, int to)> routeFor;    // to is 0 for the master, a DirectOut, or the device that listens
};

/** Builds what the renderer needs from a project. Clips whose audio isn't loaded are skipped. */
std::vector<RenderTrack> buildTracks (const Project& project, const AudioPool& pool, double sampleRate, const RenderParts& parts, RenderMaster& master);
RenderMaster buildMaster (const Project& project, double sampleRate, const RenderParts& parts);     // comes first: the tracks are fitted to it
std::shared_ptr<TrackChannel> makeChannel (const Project& project, const Track& track, double sampleRate);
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
    juce::Result createProject (const juce::File& parentFolder, const juce::String& name, const juce::File& fromTemplate = {});
    /** The same, beginning with a song that's already there. What it uses is copied. */
    juce::Result createProject (const juce::File& parentFolder, const juce::String& name, Project start);
    /** With recover, opens what was there when Root last closed without saving. */
    juce::Result openProject (const juce::File& file, bool recover = false);
    juce::Result save();
    /** Makes a project of its own out of this one, with every recording it uses. This one stays open. */
    juce::Result saveCopy (const juce::File& parentFolder, const juce::String& name);

    //==== Templates ===========================================================
    /** A song to start other songs from, in a folder of its own with all it uses. Only the kept tracks keep what's on them. */
    juce::Result saveTemplate (const juce::File& templates, const juce::String& name, const std::set<int>& kept);
    /** Puts a template in the computer's bin. */
    static bool removeTemplate (const juce::File& file);
    static juce::Result renameTemplate (const juce::File& file, const juce::String& name);
    /** Whether what's open is a template, being changed. */
    bool isTemplate() const    { return projectFile.getParentDirectory().getParentDirectory().getFileName() == "Templates"; }
    static constexpr const char* kTemplateSuffix = ".roottemplate";    // before 0.8.4 a template was a file, without music
    /** Brings parts of another song into this one, in its tempo and key. Can be undone. */
    juce::Result addParts (Project from, const std::vector<juce::String>& names, bool replace, int* firstTrack = nullptr);
    /** Puts every track of another song on a new track of this one, beginning at a time. They stay in step with each other, whatever tempo this song has. Can be undone. */
    juce::Result addTracks (Project from, double at, int* firstTrack = nullptr);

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
    void beginControl (int trackId, const Control& control, bool newStep = true);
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
    /** Copies a finished song into the project, to compare with. An empty file takes it out again. Not part of undo. */
    void setReference (const juce::File& file);
    AudioDataPtr getReference() const                       { return project.reference != juce::File() ? pool.get (project.reference) : nullptr; }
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
    /** A plugin that runs in a process of its own (DeviceState::separate) can stop working while the song plays on without it. */
    bool hasCrashed (int deviceId) const;
    /** Starts a plugin afresh, with the settings it last had. */
    void restartPlugin (int deviceId);

    //==== Delays ===============================================================
    /** While tracks are armed or monitored, machines slower than the limit are taken out of the way between them and
        the speakers, the Mix Bus's included. Everything else is lined up again around that. Exports aren't affected. */
    void setLowLatencyMode (bool on);
    bool isLowLatencyMode() const            { return lowLatency; }
    void setLowLatencyLimit (int samples);   // 128 to start with
    int getLowLatencyLimit() const           { return lowLatencyLimit; }
    /** Taken out of the way by low-latency mode at this moment. */
    bool isSuspended (int deviceId) const    { const auto device = getDevice (deviceId); return device != nullptr && device->suspended; }

    struct Latency
    {
        int input = 0, output = 0;           // the audio interface
        int inserts = 0;                     // everything from the track to the end of the Mix Bus
        double rate = 48000.0;
        int samples() const                  { return input + inserts + output; }
        double milliseconds() const          { return samples() * 1000.0 / rate; }
    };
    /** From the microphone to the headphones, by way of a track. With no track, by way of an empty one. */
    Latency getLatency (int trackId = 0) const;
    /** How late one device makes the sound now, in samples. */
    int getDeviceLatency (int deviceId) const    { const auto device = getDevice (deviceId); return device != nullptr ? device->latency() : 0; }

    /** Sends a click out through a hardware insert and listens for it to come back, then sets the insert's delay to match.
        done gets the delay in samples, or -1 if nothing came back. Takes about a second. */
    void measureInsert (int deviceId, std::function<void (int samples)> done);

    //==== Printing ============================================================
    /** Renders a track, a group, or the Mix Bus (kMaster) between two times into a new track, inserts and all.
        A print of the Mix Bus starts out muted, or it would be heard twice. */
    void print (int trackId, double start, double end);

    //==== Recording ===========================================================
    juce::Result startRecording (int countInBars);
    /** Recordings are 24-bit, or 32-bit floating point, which can't clip once it's in the computer. */
    bool recordFloat = false;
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
    struct Levels
    {
        float left = 0.0f, right = 0.0f, input = 0.0f;          // peaks, after the fader
        float beforeLeft = 0.0f, beforeRight = 0.0f;            // peaks, ahead of the fader
        float rmsLeft = 0.0f, rmsRight = 0.0f;                  // average level, after the fader
    };
    Levels getLevels (int trackId) const;
    /** The loudest sample a device has put out since the last call. */
    float takeDevicePeak (int deviceId);
    Levels getMasterLevels() const           { return masterLevels; }
    const Loudness& getLoudness() const      { return engine.loudness; }
    Scope& getScope() const                  { return engine.mixScope; }

    /** Something the person should know about, such as a file that couldn't be read. */
    std::function<void (const juce::String&)> onMessage;

    /** Tests call this instead of waiting for the message loop. */
    void pump()                              { timerCallback(); }

private:
    void timerCallback() override;
    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void changed();
    void rebuild();
    void suspendSlowDevices();
    void followMeasurement();
    AudioGraph getTimedGraph() const;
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
    bool lowLatency = false;
    int lowLatencyLimit = 128;
    int measuring = 0;                       // the device being measured
    std::function<void (int)> measured;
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
