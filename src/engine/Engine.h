#pragma once

#include "devices/Scope.h"
#include "Bridge.h"
#include "Loudness.h"
#include "MixRenderer.h"

namespace root
{

/** One pass of recording: a file being written for every armed track. */
struct RecordPass
{
    struct Take
    {
        int trackId = 0;
        juce::File file;
        int input = 0, channels = 1;
        bool fromMix = false;                        // records the finished mix instead of an input
        int latency = 0;                             // how much later than it was played this arrives, in samples
        std::unique_ptr<juce::AudioFormatWriter::ThreadedWriter> writer;
    };

    /** What was played on the keyboard, for a track with an instrument. */
    struct NoteTake
    {
        struct Event { juce::int64 time; int pitch; float velocity; };
        int trackId = 0;
        std::vector<Event> events = std::vector<Event> (65536);
        std::atomic<int> count { 0 };
    };

    /** One time round: where it sits on the timeline, and where it is in what was recorded. In samples. */
    struct Round { juce::int64 start = 0, from = 0, length = 0; };
    bool goesRound() const    { return loopTo > loopFrom && startSample >= 0 && startSample < loopTo; }
    Round getRound (int index) const
    {
        const juce::int64 first = loopTo - startSample, each = loopTo - loopFrom;
        return index == 0 ? Round { startSample, 0, first } : Round { loopFrom, first + (index - 1) * each, each };
    }
    int roundAt (juce::int64 samples) const
    {
        return ! goesRound() || samples < loopTo - startSample ? 0 : 1 + (int) ((samples - (loopTo - startSample)) / (loopTo - loopFrom));
    }

    std::vector<Take> takes;
    std::vector<std::unique_ptr<NoteTake>> noteTakes;
    std::atomic<bool> active { true };
    std::atomic<bool> lostAudio { false };           // the disk could not keep up
    std::atomic<juce::int64> startSample { -1 };     // where on the timeline recording began
    std::atomic<juce::int64> samplesWritten { 0 };
    juce::int64 loopFrom = 0, loopTo = 0;            // recording goes round this if it starts before the end. 0, 0: no loop
    int heardLate = 0;                               // samples the Mix Bus's inserts hold everything back by
};

/** Everything the audio thread needs, built on the message thread and never changed afterwards. */
struct RenderState
{
    std::vector<RenderTrack> tracks;
    RenderMaster master;
    std::shared_ptr<RecordPass> recording;
    AudioDataPtr reference;                          // a finished song to compare with
};

/** The real-time engine: transport, metronome, recording and playback.

    The audio thread never locks, allocates or frees memory. New RenderStates are handed over through
    an atomic pointer, and old ones come back through a FIFO to be deleted on the message thread. */
class Engine : public juce::AudioIODeviceCallback,
               public juce::MidiInputCallback
{
public:
    Engine();
    ~Engine() override;

    //==== Message thread ======================================================
    void setState (std::unique_ptr<RenderState> state);
    void collectGarbage();

    void play()                              { playing = true; }
    void stop();
    bool isPlaying() const                   { return playing; }
    void seek (juce::int64 sample)           { seekRequest = juce::jmax ((juce::int64) 0, sample); }
    juce::int64 getPlayhead() const;
    /** While the playhead is being dragged, the song plays on from where it was. It goes to the new place once it's let go. */
    void holdPlayhead (bool held)            { playheadHeld = held; }

    /** Clicks for this many samples before the playhead starts to move. */
    void setCountIn (juce::int64 samples)    { countInRequest = samples; }
    bool isCountingIn() const                { return countingIn; }

    /** A key going down, or up if the velocity is 0. Call from any thread but the audio thread. */
    void playKey (int pitch, float velocity) noexcept;
    void handleIncomingMidiMessage (juce::MidiInput*, const juce::MidiMessage&) override;

    double getSampleRate() const             { return sampleRate; }
    int    getLatencySamples() const         { return latency; }          // the interface's, in and out
    int    getOutputLatency() const          { return outputLatency; }

    /** Shares memory with the Root Bridge plugin in other DAWs, for the channels from Outside::kBridge. Happens by itself with a real
        audio device. Message thread. */
    void openBridge();
    /** Whether another program is sending to a lane, from 0 to 7. */
    bool isBridgeAlive (int lane) const    { const auto* b = bridge.load(); return b != nullptr && b->getRing (Bridge::toRoot, lane).isAlive(); }

    /** Sends one click out of a slot of the outside and listens on another. Ask for the result until it isn't kPinging. */
    void startPing (int outSlot, int inSlot);
    int  getPingResult() const               { return pingResult; }       // samples, or -1 if nothing came back
    static constexpr int kPinging = -2;
    /** The first of the two channels of the interface that the Mix Bus plays on. */
    std::atomic<int> mainOutput { 0 };

    std::atomic<double> bpm { 120.0 };
    std::atomic<int>    beatsPerBar { 4 }, beatUnit { 4 };
    std::atomic<bool>   metronome { false }, loopOn { false };
    std::atomic<juce::int64> loopStart { 0 }, loopEnd { 0 };
    Scope mixScope;                                   // the finished mix, left and right
    std::atomic<float>  masterGain { 1.0f }, masterPeakL { 0.0f }, masterPeakR { 0.0f },
                        masterBeforeL { 0.0f }, masterBeforeR { 0.0f };    // after the Mix Bus's inserts, ahead of its fader
    RmsMeter masterRms;
    Loudness loudness;                               // of what's playing, since the last time it started

    /** While this is on, the reference is heard in place of the mix, for as long as the song plays. Meters and recordings keep to the mix. */
    std::atomic<bool>   hearReference { false };
    std::atomic<float>  referenceGain { 1.0f };       // to bring it to the mix's level
    std::atomic<juce::int64> referencePosition { 0 }; // in samples. Set it to go somewhere else

    /** Plays something once, past the song, whether that plays or not. Null fades out what's playing. Message thread. */
    void playPreview (AudioDataPtr);
    bool isPreviewing() const                         { return previewing; }

    static double samplesPerBeat (double rate, double tempo, int unit)
    {
        return rate * 60.0 / juce::jmax (1.0, tempo) * 4.0 / juce::jmax (1, unit);
    }

    /** Called on the message thread after the audio device's sample rate changes. */
    std::function<void()> onSampleRateChanged;

    //==== Audio thread ========================================================
    void prepare (double newRate, int latencySamples, int outputLatencySamples = 0);
    void process (const float* const* inputs, int numInputs, float* const* outputs, int numOutputs, int numSamples) noexcept;

    void audioDeviceAboutToStart (juce::AudioIODevice*) override;
    void audioDeviceStopped() override;
    void audioDeviceIOCallbackWithContext (const float* const*, int, float* const*, int, int,
                                           const juce::AudioIODeviceCallbackContext&) override;

private:
    void adoptPendingState() noexcept;
    void makeClicks (juce::int64 position, int numSamples) noexcept;
    void addClicks (int late, int numSamples) noexcept;
    void ping (int numSamples) noexcept;
    void swapInReference (int numSamples, bool rolling) noexcept;
    void record (RecordPass&, int numSamples) noexcept;
    void recordMix (RecordPass&, int numSamples) noexcept;

    std::atomic<double> sampleRate { 48000.0 };
    std::atomic<int>    latency { 0 }, outputLatency { 0 };
    std::atomic<bool>   running { false };

    // State handover
    std::atomic<RenderState*> pending { nullptr };
    RenderState* current = nullptr;
    juce::AbstractFifo retiredFifo { 64 };
    std::array<RenderState*, 64> retired {};

    // Keys on their way to the audio thread. The lock is only between the threads that send them.
    juce::SpinLock keyLock;
    juce::AbstractFifo keyFifo { 256 };
    std::array<NoteEvent, 256> keyEvents {};
    std::atomic<bool> keysLost { false };
    std::bitset<128> keysHeld, keysSustained;
    bool pedal = false;

    // Something to listen to outside the song. The audio thread trades the next one in once the old one has faded, and never lets one go itself.
    juce::SpinLock previewLock;
    AudioDataPtr previewNext, previewNow;
    bool previewWaiting = false;                      // there's a next one, or silence
    std::atomic<bool> previewing { false };
    int previewAt = 0;
    float previewGain = 0.0f;
    void addPreview (int numSamples) noexcept;

    // Transport
    std::atomic<bool> playing { false }, countingIn { false }, playheadHeld { false };
    std::atomic<juce::int64> playhead { 0 }, seekRequest { -1 }, countInRequest { -1 };

    // Audio thread only
    juce::int64 position = 0, fadeOffset = 0, countInLeft = 0, countInPosition = 0;
    bool  wasPlaying = false;
    float ramp = 0.0f, referenceShare = 0.0f;
    float jumpGain = 1.0f;                           // goes down before a jump in the middle of playing, and up again after it
    double clickPhase = 0.0, clickStep = 0.0;
    float clickLevel = 0.0f, clickDecay = 0.999f;
    MixRenderer mixer;
    std::array<double, MixRenderer::kMaxBlock> mixL {}, mixR {};
    std::array<float, MixRenderer::kMaxBlock> seenL {}, seenR {};
    Outside outside;
    std::array<const float*, Outside::kSlots> slotsIn {};
    std::unique_ptr<Bridge> bridgeOwner;
    std::atomic<Bridge*> bridge { nullptr };
    static constexpr int kLongestBridged = 8192;     // a longer block than this goes without the bridge
    std::array<BridgeReader, Bridge::kLanes> bridgeReaders;
    std::vector<float> bridgeIn, bridgeOut;
    std::array<int, Bridge::kLanes> bridgeHold {};   // samples for which silence still goes out on a lane that was in use
    void readBridge (Bridge&, int numSamples) noexcept;
    void writeBridge (Bridge&, int numSamples) noexcept;
    bool needsRunIn = false;
    int runInLeft = 0;

    // The metronome goes past the Mix Bus, so it has to wait as long as the music does in there.
    static constexpr int kClickLine = 1 << 18;
    std::array<float, MixRenderer::kMaxBlock> clicks {};
    std::vector<float> clickLine = std::vector<float> ((size_t) kClickLine);
    int clickAt = 0;
    juce::int64 clicksUntil = 0;                     // samples for which something may still be on its way

    std::atomic<int> pingWanted { -1 }, pingResult { -1 };
    int pingOut = 0, pingIn = 0, pingAt = -1, pingBest = -1;
    bool pingListening = false;
    float pingNoise = 0.0f, pingPeak = 0.0f;
};

} // namespace root
