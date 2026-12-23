#pragma once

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
    int latency = 0;                                 // samples between Root playing a sound and hearing it back
};

/** Everything the audio thread needs, built on the message thread and never changed afterwards. */
struct RenderState
{
    std::vector<RenderTrack> tracks;
    RenderMaster master;
    std::shared_ptr<RecordPass> recording;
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

    /** Clicks for this many samples before the playhead starts to move. */
    void setCountIn (juce::int64 samples)    { countInRequest = samples; }
    bool isCountingIn() const                { return countingIn; }

    /** A key going down, or up if the velocity is 0. Call from any thread but the audio thread. */
    void playKey (int pitch, float velocity) noexcept;
    void handleIncomingMidiMessage (juce::MidiInput*, const juce::MidiMessage&) override;

    double getSampleRate() const             { return sampleRate; }
    int    getLatencySamples() const         { return latency; }

    std::atomic<double> bpm { 120.0 };
    std::atomic<int>    beatsPerBar { 4 }, beatUnit { 4 };
    std::atomic<bool>   metronome { false }, loopOn { false };
    std::atomic<juce::int64> loopStart { 0 }, loopEnd { 0 };
    std::atomic<float>  masterGain { 1.0f }, masterPeakL { 0.0f }, masterPeakR { 0.0f };
    Scope scope;                                     // the finished mix, left and right
    Loudness loudness;                               // of what's playing, since the last time it started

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
    void addClicks (juce::int64 position, int numSamples) noexcept;
    void record (RecordPass&, const float* const* inputs, int numInputs, int offset, int numSamples) noexcept;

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

    // Transport
    std::atomic<bool> playing { false }, countingIn { false };
    std::atomic<juce::int64> playhead { 0 }, seekRequest { -1 }, countInRequest { -1 };

    // Audio thread only
    juce::int64 position = 0, fadeOffset = 0, countInLeft = 0, countInPosition = 0;
    bool  wasPlaying = false;
    float ramp = 0.0f;
    double clickPhase = 0.0, clickStep = 0.0;
    float clickLevel = 0.0f, clickDecay = 0.999f;
    MixRenderer mixer;
    std::array<double, MixRenderer::kMaxBlock> mixL {}, mixR {};
    std::array<float, MixRenderer::kMaxBlock> seenL {}, seenR {};
};

} // namespace root
