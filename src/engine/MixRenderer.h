#pragma once

#include "AudioData.h"
#include "AudioGraph.h"
#include "Automation.h"
#include "Outside.h"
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

/** The average level over the last third of a second or so. Written by the audio thread, read by anyone. */
struct RmsMeter
{
    void prepare (double rate) noexcept    { speed = 1.0f - std::exp (-1.0f / (0.3f * (float) rate)); }
    template <typename Sample>
    void process (const Sample* left, const Sample* right, int numSamples) noexcept
    {
        const float s = speed.load (std::memory_order_relaxed);
        float l = squareL.load (std::memory_order_relaxed), r = squareR.load (std::memory_order_relaxed);
        for (int n = 0; n < numSamples; ++n)
        {
            const auto a = (float) left[n], b = (float) right[n];
            l += s * (a * a - l);
            r += s * (b * b - r);
        }
        squareL = l < 1.0e10f ? l : 0.0f;   // written so that what isn't a number goes too
        squareR = r < 1.0e10f ? r : 0.0f;
    }
    float left() const     { return std::sqrt (squareL.load (std::memory_order_relaxed)); }
    float right() const    { return std::sqrt (squareR.load (std::memory_order_relaxed)); }

private:
    std::atomic<float> speed { 0.00007f }, squareL { 0.0f }, squareR { 0.0f };
};

/** One way out of a track: to the master, into a group, out of the computer, or to a device that listens to it.
    Keeps what it needs from block to block. */
struct RouteState
{
    std::atomic<float> gain { 1.0f };
    std::atomic<bool> beforeFader { false };

    // Touched only by the thread that renders it.
    float currentL = -1.0f, currentR = -1.0f;
    std::vector<float> lateL, lateR;                 // holds sound back where another way out takes longer. A power of two long, or empty
    size_t at = 0;
    std::array<float, 512> keyL {}, keyR {};         // this block's sound, for a device that listens to it
};

/** Live settings of one track: written by the UI, read by the audio thread, no locks. */
struct TrackChannel
{
    std::atomic<float> gain { 1.0f }, pan { 0.0f };
    std::atomic<bool>  mute { false }, solo { false }, armed { false }, monitor { false }, stereoInput { false };
    std::atomic<int>   input { 0 };

    std::atomic<float> vcaGain { 1.0f };            // from the VCA it belongs to, on top of its own fader
    std::atomic<bool>  soloSafe { false };          // stays on when something else is on solo

    std::atomic<float> peakL { 0.0f }, peakR { 0.0f }, peakIn { 0.0f };
    std::atomic<float> beforeL { 0.0f }, beforeR { 0.0f };    // ahead of the fader
    RmsMeter rms;

    std::atomic<bool> keys { false };               // plays what comes in from the keyboard

    /** What has been played into a group so far in this block. */
    struct Bus { std::array<double, 512> left {}, right {}; };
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
    bool operator== (const RenderClip&) const = default;
};

struct RenderNote
{
    juce::int64 start = 0, end = 0;                  // in samples
    int pitch = 60;
    float velocity = 0.8f;
};

struct RenderRoute
{
    static constexpr int kMaster = -1, kOutside = -2;

    int target = kMaster;                            // where in the list of tracks, always further on. From kOutside down: a slot of the outside
    int insert = -1;                                 // it's the sidechain of this device there, and isn't heard itself
    std::shared_ptr<RouteState> state;
    RenderLane gain;                                 // in decibels
};

/** How late a chain comes out, or its first few devices. */
inline int latencyOf (const std::vector<DeviceNodePtr>& devices, int count = 1 << 20) noexcept
{
    int total = 0;
    for (size_t i = 0; i < devices.size() && (int) i < count; ++i)
        total += devices[i]->latency();
    return total;
}

struct RenderTrack
{
    std::shared_ptr<TrackChannel> channel;
    std::vector<RenderRoute> routes;                 // the first is its output, the rest are sends
    RenderLane volume, pan;                          // in decibels, and from -1 to 1
    std::vector<RenderLane> knobs;
    std::vector<RenderClip> clips;
    std::vector<RenderClip> before;                  // what was here until a moment ago, while it's faded over to what's here now
    std::vector<RenderClip> nothing { 1 };           // one clip without a sound, for a track that had none
    mutable int blended = 0;                         // how far that is, in samples
    static constexpr int kBlend = 480;
    std::vector<RenderNote> notes;                   // in order of start
    std::vector<DeviceNodePtr> devices;
    std::vector<std::shared_ptr<RouteState>> keys;   // what each device listens to. Empty if none does
    bool usesNotes = false;                          // it has something to play them with
};

/** What happens to the finished mix. */
struct RenderMaster
{
    std::vector<DeviceNodePtr> devices;
    std::vector<std::shared_ptr<RouteState>> keys;
    RenderLane volume;
    std::vector<RenderLane> knobs;

    float gainAt (juce::int64 position, float byHand) const noexcept
    {
        return volume.points.empty() ? byHand : Control::gainOf (volume.at (position));
    }
    int latency() const noexcept    { return latencyOf (devices); }
};

/** What a mix is part of, where it matters: the Mix Bus it goes to, and the way out of the computer. */
struct RenderSurroundings
{
    const RenderMaster* master = nullptr;
    Outside* outside = nullptr;
    bool runningIn = false;                          // only feeding hardware inserts, so they've something to give back when playback starts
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
                 double* mixL, double* mixR, const RenderSurroundings& = {}) noexcept;

    /** How far ahead tracks with a hardware insert have to run: the sound needs that long to go out and come back. */
    static int hardwareLead (const std::vector<RenderTrack>& tracks, const RenderMaster&) noexcept;

private:
    struct Input { const float* const* data = nullptr; int count = 0, offset = 0; };
    void renderTrack (const std::vector<RenderTrack>& tracks, const RenderTrack&, const PlayContext&, juce::int64 position, int numSamples,
                      bool playClips, float rampStart, float rampStep, const Input&, const NoteBuffer& keys, bool anySolo, double* mixL, double* mixR, const RenderSurroundings&) noexcept;
    void preRoll (const std::vector<RenderTrack>& tracks, const PlayContext&, juce::int64 position, int longest, bool anySolo, const RenderSurroundings&) noexcept;
    void send (const std::vector<RenderTrack>& tracks, const RenderTrack&, int numSamples, juce::int64 heardAt, bool anySolo, double* mixL, double* mixR, const RenderSurroundings&) noexcept;
    static void updateTiming (const std::vector<RenderTrack>& tracks, const RenderMaster*) noexcept;
    static int wantedBy (const std::vector<RenderTrack>& tracks, const RenderRoute&, const RenderMaster*) noexcept;
    void applyRamp (float ramp, float step, int numSamples) noexcept;
    void runDevices (const std::vector<DeviceNodePtr>& devices, const std::vector<std::shared_ptr<RouteState>>& keys, const std::vector<RenderLane>& knobs, PlayContext, juce::int64 position, int numSamples, NoteBuffer& notes) noexcept;
    static void collectNotes (const RenderTrack&, const PlayContext&, juce::int64 position, int numSamples, const NoteBuffer& keys, NoteBuffer& result) noexcept;
    static void addClip (const RenderClip&, juce::int64 position, int numSamples, float* left, float* right) noexcept;

    float smoothing = 0.005f, masterCurrent = -1.0f;
    std::array<float, kMaxBlock> left {}, right {}, afterL {}, afterR {};
    std::array<double, kMaxBlock> droppedL {}, droppedR {};
};

} // namespace root
