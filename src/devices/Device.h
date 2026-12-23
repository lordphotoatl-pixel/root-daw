#pragma once

#include "Dsp.h"
#include <juce_audio_basics/juce_audio_basics.h>
#include <atomic>
#include <functional>
#include <memory>

namespace root
{

/** What a device knows about the song while it runs. */
struct PlayContext
{
    double rate = 48000.0, bpm = 120.0;
    double beat = 0.0;        // quarter notes from the start of the song, at the start of the block
    bool playing = false;
};

/** The sound of one device. Created on the message thread, then used only by the thread that renders it. */
class DeviceProcessor
{
public:
    static constexpr int kMaxBlock = 32;
    static constexpr int kSteps = 16;

    virtual ~DeviceProcessor() = default;
    virtual void reset() = 0;
    /** Up to kMaxBlock samples, in place. Values run from 0 to 1 and are already smoothed. */
    virtual void process (float* left, float* right, int numSamples, const float* values, const int* steps, const PlayContext&) noexcept = 0;
};

struct DeviceParam
{
    juce::String id, label;
    float initial = 0.5f;
    std::function<juce::String (float)> text;      // what the knob shows
    int choices = 0;                               // more than 1: the knob clicks between this many settings
};

struct DevicePad
{
    juce::String label, param;
    float value = 0.0f;
};

/** One machine in the catalogue. */
struct DeviceInfo
{
    juce::String id, name, module, section, category, blurb;
    int number = 0;
    std::vector<DeviceParam> params;
    std::vector<int> steps;                        // empty if it has no step sequencer
    bool cycleSteps = false;                       // steps choose an effect instead of on or off
    std::vector<DevicePad> pads;
    std::function<std::unique_ptr<DeviceProcessor> (double rate)> create;

    int findParam (const juce::String& paramId) const
    {
        for (size_t i = 0; i < params.size(); ++i)
            if (params[i].id == paramId)
                return (int) i;
        return -1;
    }
};

/** Every device Root has, from all modules. Built once, on first use. */
const std::vector<DeviceInfo>& deviceCatalogue();
const DeviceInfo* findDevice (const juce::String& id);

/** A device in a track's chain, as saved in the project. */
struct DeviceState
{
    int id = 0;
    juce::String type;
    std::vector<float> values;
    std::vector<int> steps;
    float trimDb = 0.0f;
    bool bypass = false;
};

DeviceState makeDeviceState (const DeviceInfo& info);

/** A running device: settings written by the UI, sound made by the audio thread, no locks between them. */
class DeviceNode
{
public:
    static constexpr int kMaxValues = 24;

    DeviceNode (const DeviceInfo& info, double sampleRate);
    void apply (const DeviceState& state);
    void process (float* left, float* right, int numSamples, PlayContext context) noexcept;

    const juce::String type;
    const double rate;
    std::atomic<float> peak { 0.0f };

private:
    std::unique_ptr<DeviceProcessor> processor;
    int numValues = 0;
    std::array<std::atomic<float>, kMaxValues> targets {};
    std::array<std::atomic<int>, DeviceProcessor::kSteps> steps {};
    std::atomic<float> trim { 1.0f };
    std::atomic<bool> bypass { false };

    // Audio thread only
    std::array<float, kMaxValues> values {};
    float active = -1.0f, currentTrim = 1.0f;
    bool started = false;
};

using DeviceNodePtr = std::shared_ptr<DeviceNode>;

} // namespace root
