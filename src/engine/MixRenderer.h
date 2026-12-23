#pragma once

#include "AudioData.h"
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

/** Live settings of one track: written by the UI, read by the audio thread, no locks. */
struct TrackChannel
{
    std::atomic<float> gain { 1.0f }, pan { 0.0f };
    std::atomic<bool>  mute { false }, solo { false }, armed { false }, monitor { false }, stereoInput { false };
    std::atomic<int>   input { 0 };

    std::atomic<float> peakL { 0.0f }, peakR { 0.0f }, peakIn { 0.0f };

    std::atomic<bool> keys { false };               // plays what comes in from the keyboard

    // Touched only by the thread that renders this channel.
    float currentL = -1.0f, currentR = -1.0f;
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

struct RenderTrack
{
    std::shared_ptr<TrackChannel> channel;
    std::vector<RenderClip> clips;
    std::vector<RenderNote> notes;                   // in order of start
    std::vector<DeviceNodePtr> devices;
    bool usesNotes = false;                          // it has something to play them with
};

/** Mixes tracks into a stereo bus. Used by both the live engine and the exporter,
    so an exported file is the same mix you hear. */
class MixRenderer
{
public:
    static constexpr int kMaxBlock = 512;

    void prepare (double sampleRate);

    static PlayContext contextAt (juce::int64 position, double rate, double bpm, bool playing)
    {
        return { rate, bpm, (double) position / rate * bpm / 60.0, playing };
    }

    /** Runs the master's devices over a finished mix. */
    void processMaster (const std::vector<DeviceNodePtr>& devices, const PlayContext&, int numSamples, double* mixL, double* mixR) noexcept;

    /** Adds up to kMaxBlock samples to the mix. rampStart/rampStep fade the clips, not the live inputs. */
    void render (const std::vector<RenderTrack>& tracks, const PlayContext&, juce::int64 position, int numSamples,
                 bool playClips, float rampStart, float rampStep,
                 const float* const* inputs, int numInputs, int inputOffset, const NoteBuffer& keys,
                 double* mixL, double* mixR) noexcept;

private:
    void applyRamp (float ramp, float step, int numSamples) noexcept;
    void runDevices (const RenderTrack&, PlayContext, juce::int64 position, int numSamples, const NoteBuffer& keys) noexcept;
    static void collectNotes (const RenderTrack&, const PlayContext&, juce::int64 position, int numSamples, const NoteBuffer& keys, NoteBuffer& result) noexcept;
    static void addClip (const RenderClip&, juce::int64 position, int numSamples, float* left, float* right) noexcept;

    float smoothing = 0.005f;
    std::array<float, kMaxBlock> left {}, right {};
};

} // namespace root
