#pragma once

#include "Device.h"
#include <juce_audio_processors/juce_audio_processors.h>
#include <map>
#include <mutex>
#include <set>

namespace root
{

/** Someone else's plugin, running as a device, in this process or in one of its own. */
class HostedPlugin : public DeviceProcessor
{
public:
    //==== Message thread ======================================================
    /** False if it isn't on this computer, or couldn't be opened. */
    virtual bool isHere() const = 0;
    /** False while it's still being opened. */
    virtual bool isReady() const                      { return isHere(); }
    virtual bool hasCrashed() const                   { return false; }
    /** What went wrong, once, or nothing. */
    virtual juce::String takeProblem()                { return {}; }

    /** Everything the plugin remembers, as text. */
    virtual juce::String getState() = 0;
    /** Empty text means how it was when it was new. */
    virtual void setState (const juce::String& state) = 0;
    /** Something was changed in the plugin's own window since the last call, and nothing more for a moment. */
    virtual bool takeEdited() = 0;

    struct Move { enum Kind { begin, change, end } kind; int index; float value; };
    virtual std::vector<Move> takeMoves() = 0;

    /** The plugin itself, if it runs in this process. Then its window can be opened from here. */
    virtual juce::AudioPluginInstance* getInstance() const    { return nullptr; }
    /** If it runs in a process of its own, its window opens there. */
    virtual void showWindow (const juce::String& title)       { juce::ignoreUnused (title); }
    virtual void hideWindow() {}
    /** Plugin windows stay above Root's while Root is the program in front. */
    virtual void setRootInFront (bool)                        {}

    bool takesWholeBlocks() const noexcept override           { return true; }
};

/** A plugin in this process. */
class PluginProcessor : public HostedPlugin,
                        private juce::AudioProcessorListener
{
public:
    /** Null, with the reason, if it can't be opened. A plugin that only works in mono gets a twin for the right side. */
    static std::unique_ptr<PluginProcessor> open (juce::AudioPluginFormatManager&, const juce::PluginDescription&, double rate, bool offline, juce::String& error);

    /** The instance may be null: a plugin that isn't on this computer lets sound through, or stays silent if it's an instrument. */
    PluginProcessor (std::unique_ptr<juce::AudioPluginInstance> plugin, std::unique_ptr<juce::AudioPluginInstance> twin, double rate, bool offline);
    ~PluginProcessor() override;

    bool isHere() const override                              { return instance != nullptr; }
    juce::AudioPluginInstance* getInstance() const override   { return instance.get(); }
    bool isPair() const                                       { return twin != nullptr; }

    //==== Message thread ======================================================
    juce::String getState() override;
    void setState (const juce::String& state) override;
    bool takeEdited() override;
    std::vector<Move> takeMoves() override            { return std::exchange (moves, {}); }

    //==== Audio thread ========================================================
    void reset() override;
    int latency() const noexcept override             { return late.load (std::memory_order_relaxed); }
    void automate (int index, float value) noexcept override;
    void processWhole (float* left, float* right, int numSamples, const NoteBuffer& notes, const PlayContext&) noexcept override;

private:
    struct PlayHead : juce::AudioPlayHead
    {
        juce::Optional<PositionInfo> getPosition() const override    { return position; }
        PositionInfo position;
    };
    void audioProcessorParameterChanged (juce::AudioProcessor*, int index, float value) override;
    void audioProcessorChanged (juce::AudioProcessor*, const ChangeDetails&) override;
    void audioProcessorParameterChangeGestureBegin (juce::AudioProcessor*, int index) override;
    void audioProcessorParameterChangeGestureEnd (juce::AudioProcessor*, int index) override;
    void noteEdit (Move);

    std::unique_ptr<juce::AudioPluginInstance> instance, twin;
    PlayHead playHead;
    juce::AudioBuffer<float> buffer, twinBuffer;
    juce::MidiBuffer midi, twinMidi;
    int keyChannel = -1, keyChannels = 0;         // where the plugin takes its sidechain
    std::vector<float> lastAutomated;
    std::bitset<128> sounding;
    std::atomic<int> late { 0 };
    std::atomic<bool> resetWanted { false };
    juce::String firstState, lastState;
    std::vector<Move> moves;
    bool edited = false;
    juce::uint32 lastEdit = 0;
};

/** What the copy of Root that looks at plugins writes down, one line at a time. One file can hold hundreds of plugins, as
    Waves' shell does. If one of them crashes, what was found before it counts, and the next copy goes on after it. */
class ScanReport
{
public:
    /** From what the copy was started with: the file to look at, where to write, and what to skip. */
    explicit ScanReport (const juce::StringArray& arguments);
    bool isValid() const                                      { return output != nullptr; }
    juce::String getFile() const                              { return file; }

    bool skips (const juce::String& id) const                 { return toSkip.contains (id); }
    void trying (const juce::String& id, const juce::String& name)    { write ("TRY " + id + "\t" + name); }
    void found (const juce::XmlElement& plugin);
    void done()                                               { write ("DONE"); }

private:
    void write (const juce::String& line);
    juce::String file;
    juce::StringArray toSkip;
    std::unique_ptr<juce::FileOutputStream> output;
};

/** The plugins found on this computer. Looking for new ones happens in a separate copy of Root,
    so a plugin that crashes takes only that copy down. Message thread only. */
class PluginStore : public juce::ChangeBroadcaster,
                    private juce::Thread
{
public:
    static PluginStore& get();

    /** Where the list is kept, and which program to run to look at one plugin. Call once when starting. */
    void open (const juce::File& listFile, const juce::File& program = juce::File::getSpecialLocation (juce::File::currentExecutableFile));
    void close();

    /** Every plugin that can be used, in order of name. */
    std::vector<const DeviceInfo*> getAll() const;
    const DeviceInfo* find (const juce::String& type) const;
    /** Stands in for a plugin a project uses that isn't here. If it turns up later, it takes over. */
    const DeviceInfo* expect (const juce::String& type, const juce::String& name, bool instrument);
    /** With separate, it gets a process of its own. */
    std::unique_ptr<DeviceProcessor> create (const DeviceInfo& info, double rate, bool offline, bool separate);

    juce::StringArray getFolders() const;
    juce::StringArray getExtraFolders() const         { return extraFolders; }
    void setExtraFolders (const juce::StringArray&);
    /** Plugins that crashed, hung or couldn't be opened. They're skipped until they change, or until asked again. */
    juce::StringArray getFailed() const;

    /** Looks for plugins that are new or have changed. */
    void scan (bool tryFailedAgain);
    /** Whether to look for Audio Units as well. They only exist on a Mac. */
    std::atomic<bool> findAudioUnits { true };
    void stopScan();
    bool isScanning() const                           { return isThreadRunning(); }
    juce::String getProgress() const                  { const juce::ScopedLock l (lock); return progress; }

    static constexpr const char* kPrefix = "vst3:";    // for Audio Units too. What follows it says which kind it is
    static constexpr const char* kScanArgument = "--scan-plugin";
    /** What the separate copy does: looks at one file and writes down what it finds. */
    static bool scanOne (const juce::StringArray& arguments);

private:
    PluginStore();
    ~PluginStore() override;
    void run() override;
    struct Found { juce::int64 changed = 0; bool good = false; std::shared_ptr<juce::XmlElement> details; };
    /** path is a file, or what the system calls an Audio Unit. */
    Found look (const juce::String& path, const juce::String& name, const juce::String& where);
    void rebuild();
    void save() const;

    juce::AudioPluginFormatManager formats;
    juce::File listFile, program;
    juce::StringArray extraFolders;
    std::map<juce::String, Found> found;              // by path
    struct Entry { DeviceInfo info; juce::PluginDescription description; };
    std::map<juce::String, std::unique_ptr<Entry>> entries;    // by type. Never removed, because devices point at them

    juce::CriticalSection lock;                       // for what the scanning thread shares
    juce::String progress;
    bool retry = false;
};

} // namespace root
