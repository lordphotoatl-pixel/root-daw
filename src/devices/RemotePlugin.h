#pragma once

#include "Plugins.h"
#include "SharedMemory.h"
#include <juce_events/juce_events.h>
#include <juce_gui_basics/juce_gui_basics.h>

namespace root
{

/** What Root and the process a plugin runs in both see.

    Root fills in a block and raises `asked`. The plugin's process works on it in place and sets `answered` to match.
    While the two differ the block belongs to the plugin, and Root keeps its hands off it. */
struct PluginExchange
{
    static constexpr int kLongestBlock = 512, kMostMoves = 256;

    std::atomic<juce::uint32> asked, answered;
    std::atomic<juce::uint32> statesSent, statesSet;    // while these differ, it's still being given its settings
    std::atomic<int> latency;
    std::atomic<bool> ready, closing, rootInFront;

    float sound[2][kLongestBlock], key[2][kLongestBlock];
    int numSamples;
    bool hasKey, reset;
    double rate, bpm, beat;
    bool playing;
    int beatsPerBar, beatUnit;
    int numMoves;
    struct { int knob; float value; } moves[kMostMoves];
    NoteBuffer notes;
};

/** Someone else's plugin, running in a process of its own. If it crashes, Root and the rest of the song carry on. */
class RemotePlugin : public HostedPlugin,
                     private juce::InterprocessConnection
{
public:
    /** Returns before the plugin is up, unless it's for an export, which has to have it. */
    RemotePlugin (const juce::File& program, const juce::PluginDescription& description, double rate, bool offline);
    ~RemotePlugin() override;

    //==== Message thread ======================================================
    bool isHere() const override            { return ! failed; }
    bool isReady() const override           { return exchange != nullptr && exchange->ready; }
    bool hasCrashed() const override        { return crashed; }
    juce::String takeProblem() override;
    juce::String getState() override;
    void setState (const juce::String& state) override;
    bool takeEdited() override;
    std::vector<Move> takeMoves() override;
    void showWindow (const juce::String& title) override;
    void hideWindow() override;
    void setRootInFront (bool inFront) override    { if (exchange != nullptr) exchange->rootInFront = inFront; }

    //==== Audio thread ========================================================
    void reset() override                   { resetWanted = true; }
    int latency() const noexcept override   { return exchange != nullptr && ! crashed && exchange->ready ? exchange->latency.load (std::memory_order_relaxed) : 0; }
    void automate (int index, float value) noexcept override;
    void processWhole (float* left, float* right, int numSamples, const NoteBuffer& notes, const PlayContext&) noexcept override;

    /** Added to how long a block may take, in milliseconds, for tests on a busy computer. */
    static inline std::atomic<double> patience { 0.0 };

private:
    void connectionMade() override {}
    void connectionLost() override {}
    void messageReceived (const juce::MemoryBlock&) override;
    void send (const juce::MemoryBlock&);
    bool isRunning();
    void watch();
    bool ask (int milliseconds);
    void stopWith (const juce::String& problem);

    const juce::String name;
    const bool isOffline;
    std::unique_ptr<SharedMemory> memory;
    std::unique_ptr<SharedSignal> toPlugin, toRoot;
    PluginExchange* exchange = nullptr;
    juce::ChildProcess process;
    juce::CriticalSection processLock;            // an export asks after it from its own thread
    std::atomic<bool> crashed { false }, failed { false };

    // Message thread
    juce::String problem;
    juce::uint32 stuckSince = 0, started = 0, stuckAt = 0;

    // Shared with the thread that hears from the plugin
    juce::CriticalSection lock;
    bool connected = false, edited = false;
    std::vector<juce::MemoryBlock> waiting;
    juce::String known;                           // what it remembers, as far as Root has heard
    std::vector<Move> moves;
    juce::String openError;
    int asks = 0, replies = 0;
    juce::WaitableEvent replied;

    // Audio thread
    std::atomic<bool> resetWanted { false };
    std::array<std::pair<int, float>, PluginExchange::kMostMoves> pending {};
    int numPending = 0;
    bool lostNotes = false;
};

/** The other side: what a copy of Root does when it's started to run one plugin. */
class PluginHostProcess
{
public:
    static constexpr const char* kArgument = "--host-plugin";
    static bool isWanted (const juce::StringArray& arguments)    { return arguments.contains (kArgument); }

    /** Needs a message loop to run in. The process ends by itself when Root lets go of it, or is gone. */
    explicit PluginHostProcess (const juce::StringArray& arguments);
    ~PluginHostProcess();

    /** Dresses the plugin's window. */
    static inline std::function<void (juce::TopLevelWindow&)> onWindow;
    /** The same, before anything is in it. */
    static inline std::function<void (juce::DocumentWindow&)> onNewWindow;

private:
    struct Host;
    std::unique_ptr<Host> host;
};

} // namespace root
