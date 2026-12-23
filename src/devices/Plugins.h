#pragma once

#include "Device.h"
#include <juce_audio_processors/juce_audio_processors.h>
#include <map>
#include <mutex>
#include <set>

namespace root
{

/** Someone else's plugin, running as a device. */
class PluginProcessor : public DeviceProcessor,
                        private juce::AudioProcessorListener
{
public:
    /** The instance may be null: a plugin that isn't on this computer lets sound through, or stays silent if it's an instrument. */
    PluginProcessor (std::unique_ptr<juce::AudioPluginInstance> plugin, bool instrument, double rate, bool offline);
    ~PluginProcessor() override;

    juce::AudioPluginInstance* getInstance() const    { return instance.get(); }

    //==== Message thread ======================================================
    /** Everything the plugin remembers, as text. */
    juce::String getState() const;
    /** Empty text means how it was when it was new. */
    void setState (const juce::String& state);
    /** Something was changed in the plugin's own window since the last call, and nothing more for a moment. */
    bool takeEdited();

    struct Move { enum Kind { begin, change, end } kind; int index; float value; };
    std::vector<Move> takeMoves()                     { return std::exchange (moves, {}); }

    //==== Audio thread ========================================================
    void reset() override;
    int latency() const noexcept override             { return late.load (std::memory_order_relaxed); }
    bool takesWholeBlocks() const noexcept override   { return true; }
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

    std::unique_ptr<juce::AudioPluginInstance> instance;
    const bool isInstrument;
    PlayHead playHead;
    juce::AudioBuffer<float> buffer;
    juce::MidiBuffer midi;
    std::vector<float> lastAutomated;
    std::bitset<128> sounding;
    std::atomic<int> late { 0 };
    std::atomic<bool> resetWanted { false };
    juce::String firstState, lastState;
    std::vector<Move> moves;
    bool edited = false;
    juce::uint32 lastEdit = 0;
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
    std::unique_ptr<DeviceProcessor> create (const DeviceInfo& info, double rate, bool offline, juce::String* error = nullptr);

    juce::StringArray getFolders() const;
    juce::StringArray getExtraFolders() const         { return extraFolders; }
    void setExtraFolders (const juce::StringArray&);
    /** Plugins that crashed, hung or couldn't be opened. They're skipped until they change, or until asked again. */
    juce::StringArray getFailed() const;

    /** Looks for plugins that are new or have changed. */
    void scan (bool tryFailedAgain);
    void stopScan();
    bool isScanning() const                           { return isThreadRunning(); }
    juce::String getProgress() const                  { const juce::ScopedLock l (lock); return progress; }

    static constexpr const char* kPrefix = "vst3:";
    static constexpr const char* kScanArgument = "--scan-plugin";
    /** What the separate copy does: looks at one plugin and writes down what it finds. */
    static bool scanOne (const juce::StringArray& arguments);

private:
    PluginStore();
    ~PluginStore() override;
    void run() override;
    struct Found { juce::int64 changed = 0; bool good = false; std::shared_ptr<juce::XmlElement> details; };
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
