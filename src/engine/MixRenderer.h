#pragma once

#include "AudioData.h"
#include "Automation.h"
#include "devices/Device.h"
#include <array>
#include <atomic>
#include <bitset>

namespace root
{

/** Raises a meter value. The UI takes the value and resets it to zero with exchange(). */
inline void raiseMeter (std::atomic<float>& meter, float value) noexcept
{
    float current = meter.load (std::memory_order_relaxed);
    while (value > current && ! meter.compare_exchange_weak (current, value, std::memory_order_relaxed)) {}
}

/** A control moving along the song, worked out in samples. */
struct RenderLane
{
    struct Point { juce::int64 time; float value; };
    std::vector<Point> points;                       // in order of time. Empty: nothing moves
    bool steps = false;
    int device = 0, knob = 0;                        // for a machine's knob: which machine in the chain, and which knob

    float at (juce::int64 position) const noexcept
    {
        const auto next = std::upper_bound (points.begin(), points.end(), position, [] (juce::int64 t, const Point& p) { return t < p.time; });
        if (next == points.begin())
            return next->value;
        const auto& before = *(next - 1);
        if (steps || next == points.end())
            return before.value;
        return before.value + (next->value - before.value) * (float) ((double) (position - before.time) / (double) (next->time - before.time));
    }
};

/** One way out of a track: to the master, or into a group. Keeps what it needs from block to block. */
struct RouteState
{
    std::atomic<float> gain { 1.0f };
    std::atomic<bool> beforeFader { false };

    // Touched only by the thread that renders it.
    float currentL = -1.0f, currentR = -1.0f;
    std::vector<float> lateL, lateR;                 // holds sound back where another way out takes longer. A power of two long, or empty
    size_t at = 0;
};

/** Live settings of one track: written by the UI, read by the audio thread, no locks. */
struct TrackChannel
{
    std::atomic<float> gain { 1.0f }, pan { 0.0f };
    std::atomic<bool>  mute { false }, solo { false }, armed { false }, monitor { false }, stereoInput { false };
    std::atomic<int>   input { 0 };

    std::atomic<float> peakL { 0.0f }, peakR { 0.0f }, peakIn { 0.0f };

    std::atomic<bool> keys { false };               // plays what comes in from the keyboard

    /** What has been played into a group so far in this block. */
    struct Bus { std::array<float, 512> left {}, right {}; };
    std::unique_ptr<Bus> bus;

    // Touched only by the thread that renders this channel.
    int lead = 0, outLead = 0;                      // how far ahead it takes sound in, and puts it out
    bool soloBefore = false, soloAfter = false, starting = false;
    float startRamp = 0.0f;
    std::array<juce::int64, 128> soundingUntil = [] { std::array<juce::int64, 128> none; none.fill (-1); return none; }();
    std::bitset<128> keysDown;
    juce::int64 expected = -1, expectedAudio = -1;  // where playback carries on from if nothing jumps
};

struct RenderClip
{
    AudioDataPtr data;
    juce::int64 start = 0, offset = 0, length = 0;   // in samples
    juce::int64 fadeIn = 0, fadeOut = 0;
    float gain = 1.0f;
};

struct RenderNote
{
    juce::int64 start = 0, end = 0;                  // in samples
    int pitch = 60;
    float velocity = 0.8f;
};

struct RenderRoute
{
    int target = -1;                                 // where in the list of tracks, always further on. -1 is the master
    std::shared_ptr<RouteState> state;
    RenderLane gain;                                 // in decibels
};

struct RenderTrack
{
    std::shared_ptr<TrackChannel> channel;
    std::vector<RenderRoute> routes;                 // the first is its output, the rest are sends
    RenderLane volume, pan;                          // in decibels, and from -1 to 1
    std::vector<RenderLane> knobs;
    std::vector<RenderClip> clips;
    std::vector<RenderNote> notes;                   // in order of start
    std::vector<DeviceNodePtr> devices;
    bool usesNotes = false;                          // it has something to play them with
};

/** What happens to the finished mix. */
struct RenderMaster
{
    std::vector<DeviceNodePtr> devices;
    RenderLane volume;
    std::vector<RenderLane> knobs;

    float gainAt (juce::int64 position, float byHand) const noexcept
    {
        return volume.points.empty() ? byHand : Control::gainOf (volume.at (position));
    }
    int latency() const noexcept
    {
        int total = 0;
        for (const auto& device : devices)
            total += device->latency();
        return total;
    }
};

/** Mixes tracks into a stereo bus. Used by both the live engine and the exporter,
    so an exported file is the same mix you hear. */
class MixRenderer
{
public:
    static constexpr int kMaxBlock = 512;

    void prepare (double sampleRate);

    static PlayContext contextAt (juce::int64 position, double rate, double bpm, bool playing, int beatsPerBar = 4, int beatUnit = 4)
    {
        return { rate, bpm, (double) position / rate * bpm / 60.0, playing, false, beatsPerBar, beatUnit };
    }

    /** Runs the master's devices over a finished mix. */
    void processMaster (const RenderMaster&, PlayContext, juce::int64 position, int numSamples, double* mixL, double* mixR) noexcept;

    void applyMasterGain (const RenderMaster&, float byHand, juce::int64 position, int numSamples, double* mixL, double* mixR) noexcept;

    /** Adds up to kMaxBlock samples to the mix. rampStart/rampStep fade the clips, not the live inputs. */
    void render (const std::vector<RenderTrack>& tracks, const PlayContext&, juce::int64 position, int numSamples,
                 bool playClips, float rampStart, float rampStep,
                 const float* const* inputs, int numInputs, int inputOffset, const NoteBuffer& keys,
                 double* mixL, double* mixR) noexcept;

private:
    struct Input { const float* const* data = nullptr; int count = 0, offset = 0; };
    void renderTrack (const std::vector<RenderTrack>& tracks, const RenderTrack&, const PlayContext&, juce::int64 position, int numSamples,
                      bool playClips, float rampStart, float rampStep, const Input&, const NoteBuffer& keys, bool anySolo, double* mixL, double* mixR) noexcept;
    void preRoll (const std::vector<RenderTrack>& tracks, const PlayContext&, juce::int64 position, int longest, bool anySolo) noexcept;
    void send (const std::vector<RenderTrack>& tracks, const RenderTrack&, int numSamples, juce::int64 heardAt, bool anySolo, double* mixL, double* mixR) noexcept;
    void applyRamp (float ramp, float step, int numSamples) noexcept;
    void runDevices (const std::vector<DeviceNodePtr>& devices, const std::vector<RenderLane>& knobs, PlayContext, juce::int64 position, int numSamples, NoteBuffer& notes) noexcept;
    static void collectNotes (const RenderTrack&, const PlayContext&, juce::int64 position, int numSamples, const NoteBuffer& keys, NoteBuffer& result) noexcept;
    static void addClip (const RenderClip&, juce::int64 position, int numSamples, float* left, float* right) noexcept;

    float smoothing = 0.005f, masterCurrent = -1.0f;
    std::array<float, kMaxBlock> left {}, right {}, afterL {}, afterR {};
    std::array<double, kMaxBlock> droppedL {}, droppedR {};
};

} // namespace root
