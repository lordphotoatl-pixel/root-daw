#pragma once

#include "Dsp.h"
#include "Scope.h"
#include <juce_audio_basics/juce_audio_basics.h>
#include <atomic>
#include <bitset>
#include <functional>
#include <memory>

namespace root
{

class Outside;   // see engine/Outside.h

/** What a device knows about the song while it runs. */
struct PlayContext
{
    double rate = 48000.0, bpm = 120.0;
    double beat = 0.0;        // quarter notes from the start of the song, at the start of the block
    bool playing = false;
    bool trackHasNotes = false;   // then step rows stay quiet and leave the playing to the notes
    int beatsPerBar = 4, beatUnit = 4;
    const float* keyL = nullptr;  // the sidechain, if this device has one
    const float* keyR = nullptr;
    Outside* outside = nullptr;   // the audio interface, for devices that go out through it and back. Null in an export
    int outsideOffset = 0;        // where in the outside's block this one begins
};

/** A note starting or ending inside a block. Velocity 0 ends it. Pitch -1 ends every note. */
struct NoteEvent
{
    int offset = 0, pitch = 0;
    float velocity = 0.0f;
};

/** The notes passing down a track's chain in one block, in order of time. */
struct NoteBuffer
{
    std::array<NoteEvent, 256> events;
    int count = 0;

    void add (NoteEvent event) noexcept
    {
        if (count == (int) events.size())
        {
            events.back() = { events.back().offset, -1, 0.0f };   // far too many: silence beats a stuck note
            return;
        }
        int at = count++;
        for (; at > 0 && events[(size_t) at - 1].offset > event.offset; --at)
            events[(size_t) at] = events[(size_t) at - 1];
        events[(size_t) at] = event;
    }
};

/** The sound of one device. Created on the message thread, then used only by the thread that renders it. */
class DeviceProcessor
{
public:
    static constexpr int kMaxBlock = 32;
    static constexpr int kSteps = 16;

    virtual ~DeviceProcessor() = default;
    virtual void reset() = 0;
    /** How many samples late the sound comes out. The mixer plays the track that much early to make up for it. */
    virtual int latency() const noexcept    { return 0; }
    /** Message thread: told whenever its settings change, for a device whose delay depends on them. */
    virtual void settingsChanged (const std::vector<float>& values)    { juce::ignoreUnused (values); }
    /** What the device's display shows, such as the note being sung. Written by the audio thread. */
    std::array<std::atomic<float>, 6> shown {};
    /** Up to kMaxBlock samples, in place. Values run from 0 to 1 and are already smoothed. */
    virtual void process (float* left, float* right, int numSamples, const float* values, const int* steps, const PlayContext&) noexcept
    {
        juce::ignoreUnused (left, right, numSamples, values, steps);
    }
    /** Instruments: a note starts, or ends if the velocity is 0. Pitch -1 ends them all. */
    virtual void note (int pitch, float velocity) noexcept    { juce::ignoreUnused (pitch, velocity); }
    /** Note machines: rewrites a block of notes, of any length. */
    virtual void processNotes (NoteBuffer&, int numSamples, const float* values, const int* steps, const PlayContext&) noexcept
    {
        juce::ignoreUnused (numSamples, values, steps);
    }

    /** Someone else's plugins take each block in one piece, with its notes, and look after their own knobs. */
    virtual bool takesWholeBlocks() const noexcept            { return false; }
    virtual void automate (int knob, float value) noexcept    { juce::ignoreUnused (knob, value); }
    virtual void processWhole (float* left, float* right, int numSamples, const NoteBuffer&, const PlayContext&) noexcept
    {
        juce::ignoreUnused (left, right, numSamples);
    }
};

enum class DeviceKind { effect, instrument, notes };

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
    DeviceKind kind = DeviceKind::effect;
    int number = 0;
    int octave = 4;                                // where an instrument sounds best
    std::vector<DeviceParam> params;
    std::vector<int> steps;                        // empty if it has no step sequencer
    juce::StringArray stepNames { "" };             // what a step can be when it's on. One name means on or off.
    std::vector<DevicePad> pads;
    juce::String look;                             // "pedal" or "amp", or empty for a rack plate
    std::uint32_t colour = 0;                      // of a pedal or amp
    juce::String surface;                          // what an instrument is played on in Stomp: "keys", "strings", "bass" or "pads"
    juce::String origin;                           // the open-source project it comes from, or "Made for Root". Empty for the ones Root started with
    juce::String display;                          // which picture the panel shows above its knobs, if any
    std::function<std::unique_ptr<DeviceProcessor> (double rate)> create;
    bool plugin = false, missing = false;          // someone else's, and not on this computer
    bool takesKey = false;                         // it listens to a sidechain
    bool goesOutside = false;                      // it sends the sound out of the computer and back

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
/** Finds one of Root's own, or a plugin. */
const DeviceInfo* findDevice (const juce::String& id);

/** A device in a track's chain, as saved in the project. */
struct DeviceState
{
    int id = 0;
    juce::String type;
    std::vector<float> values;
    std::vector<int> steps;
    float trimDb = 0.0f;
    float inDb = 0.0f;                             // turned up on the way in, to push it harder
    float blend = 1.0f;                            // how much of an effect is heard: at 0 only what went in
    float width = 1.0f;                            // of what comes out: 0 is mono, 2 twice as wide
    bool bypass = false;
    juce::String plugin, pluginState;              // for someone else's plugin: its name, and all it remembers
    int sidechain = 0;                             // the track it listens to, or 0 for none
    bool separate = true;                          // for someone else's plugin: runs in a process of its own, so it can crash without taking Root along
};

DeviceState makeDeviceState (const DeviceInfo& info);

/** A running device: settings written by the UI, sound made by the audio thread, no locks between them. */
class DeviceNode
{
public:
    static constexpr int kMaxValues = 32;

    /** With separate, someone else's plugin gets a process of its own. */
    DeviceNode (const DeviceInfo& info, double sampleRate, bool offline = false, bool separate = false);
    void apply (const DeviceState& state);
    void process (float* left, float* right, int numSamples, PlayContext context, NoteBuffer& notes) noexcept;

    /** Audio thread: holds a knob at a value for the next block, whatever it was set to by hand. */
    void automate (int knob, float value) noexcept
    {
        if (whole)
            processor->automate (knob, value);
        else if (juce::isPositiveAndBelow (knob, kMaxValues))
        {
            automated[(size_t) knob] = value;
            isAutomated.set ((size_t) knob);
        }
    }

    /** How late it could ever be, whether or not it's switched on. */
    int fullLatency() const noexcept         { return processor->latency(); }
    int latency() const noexcept             { return isOn() ? processor->latency() : 0; }
    bool isOn() const noexcept               { return ! bypass.load (std::memory_order_relaxed) && ! suspended.load (std::memory_order_relaxed); }

    /** Out of the way while recording, because it's too slow to play through. The project doesn't know about it. */
    std::atomic<bool> suspended { false };

    float getShown (size_t index) const      { return processor->shown[index].load (std::memory_order_relaxed); }

    DeviceProcessor* getProcessor() const    { return processor.get(); }

    const juce::String type;
    const DeviceKind kind;
    const bool missing, goesOutside, separate;
    const double rate;
    std::atomic<float> peak { 0.0f };
    Scope scope;                                   // what goes in, and what comes out

private:
    std::unique_ptr<DeviceProcessor> processor;
    int numValues = 0;
    bool whole = false;
    std::array<bool, kMaxValues> isChoice {};
    std::array<std::atomic<float>, kMaxValues> targets {};
    std::array<std::atomic<int>, DeviceProcessor::kSteps> steps {};
    std::atomic<float> trim { 1.0f }, gainIn { 1.0f }, blend { 1.0f }, width { 1.0f };

    /** What went in, kept until the effect has caught up, so blending the two doesn't sound hollow. Made when it's first needed. */
    struct DryLine
    {
        static constexpr size_t kSize = 65536;
        std::array<float, kSize> left {}, right {};
        size_t at = 0;
    };
    std::unique_ptr<DryLine> dryOwner;
    std::atomic<DryLine*> dryLine { nullptr };
    std::atomic<bool> bypass { false };

    void smoothValues (int numSamples) noexcept;

    // Audio thread only
    std::array<float, kMaxValues> values {}, automated {};
    std::bitset<kMaxValues> isAutomated;
    float active = -1.0f, currentTrim = 1.0f, currentIn = 1.0f, currentBlend = 1.0f, currentWidth = 1.0f;
    bool started = false, wasOn = true;
};

using DeviceNodePtr = std::shared_ptr<DeviceNode>;

} // namespace root
