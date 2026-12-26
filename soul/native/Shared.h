#pragma once
// What the Soul app and every Soul plugin on this computer share. Only programs of the same signed-in person can open it.
#include "engine/Bridge.h"

namespace soul
{

/** Two programs may read the clock in either order, so a moment ahead counts as now. */
inline bool isRecent (juce::uint32 then, int milliseconds) noexcept    { return then != 0 && (juce::int32) (juce::Time::getMillisecondCounter() - then) < milliseconds; }

/** A short text one program writes and others read, whole or not at all. */
template <size_t size> struct SharedText
{
    std::atomic<juce::uint32> version;
    std::atomic<char> text[size];

    void set (const juce::String& s) noexcept
    {
        if (s == get())
            return;
        const auto* from = s.toRawUTF8();
        auto length = juce::jmin (size - 1, s.getNumBytesAsUTF8());
        while (length > 0 && length < s.getNumBytesAsUTF8() && (from[length] & 0xc0) == 0x80)
            --length;     // never half a letter
        ++version;
        for (size_t i = 0; i < size; ++i)
            text[i] = i < length ? from[i] : 0;
        ++version;
    }
    juce::String get() const
    {
        for (int tries = 0; tries < 50; ++tries)
        {
            char copy[size];
            const auto before = version.load();
            for (size_t i = 0; i < size; ++i)
                copy[i] = text[i];
            copy[size - 1] = 0;
            if (version == before && before % 2 == 0)
                return juce::String::fromUTF8 (copy);
            juce::Thread::yield();
        }
        return {};
    }
};

enum Mode { sendMode, receiveMode };

/** Where the song was at one sample of a plugin's sound. */
struct Mark
{
    std::atomic<juce::uint64> at;
    std::atomic<double> seconds, beats, bpm;
    std::atomic<int> playing;
};

/** One plugin, on one track of one DAW. */
struct Slot
{
    static constexpr int kMarks = 512;

    std::atomic<juce::uint32> owner, beat;     // who has it, and when they were last alive, in milliseconds
    std::atomic<int> mode, sending, wants;     // `sending` is the app's word. `wants`: 1 to start, 2 to stop, from the plugin's own button
    std::atomic<float> level;
    SharedText<96> name, host;
    std::atomic<juce::uint64> markCount;
    Mark marks[kMarks];
    root::BridgeRing ring;

    bool isAlive() const noexcept    { return owner != 0 && isRecent (beat, 8000); }
};

struct Memory
{
    static constexpr int kSlots = 32;

    std::atomic<juce::uint32> appBeat;
    SharedText<256> url;                       // the app's own page, with its key
    std::atomic<int> online, signedIn, people, mic, talking, recording, music;
    SharedText<128> room;
    std::atomic<int> askMic, askShow, askLeave, holdTalk;    // counted up by plugins
    Slot slots[kSlots];
    root::BridgeRing back;                     // everyone else's sound, for plugins that bring it into the DAW

    bool isAppAlive() const noexcept    { return isRecent (appBeat, 2500); }
};

/** Opens what's shared. */
class Link
{
public:
    Link();
    Memory* operator->() const noexcept    { return memory; }
    explicit operator bool() const noexcept { return memory != nullptr; }
    /** A free place for a plugin, or null when all are taken. */
    Slot* claim (juce::uint32 owner) const;

private:
    std::unique_ptr<root::SharedMemory> shared;
    Memory* memory = nullptr;
};

/** Writes sound into a ring. For one thread at a time. `block` is how unevenly it comes, as the reader should see it. */
void writeRing (root::BridgeRing&, const float* left, const float* right, int numSamples, double rate, int block) noexcept;

/** Notes where the song is, when that can't be told from the last note. */
class Marker
{
public:
    void mark (Slot&, juce::uint64 at, double rate, double seconds, double beats, double bpm, bool playing) noexcept;

private:
    juce::uint64 lastAt = 0;
    double lastSeconds = 0.0, lastBpm = 0.0;
    bool lastPlaying = false, any = false;
};

/** Takes one plugin's sound in pieces of 960 at 48 kHz, each knowing its place in the song. It follows the DAW's clock, not its own. */
class Feed
{
public:
    static constexpr int kPiece = 960;
    struct Piece { float sound[kPiece * 2]; double at, seconds, beats, bpm; bool playing; };    // `at` counts samples at 48 kHz

    /** From now on, and nothing from before. */
    void start (const Slot&) noexcept;
    /** False when there isn't a whole piece yet. */
    bool next (const Slot&, Piece&) noexcept;

private:
    void makeFilter (double rate);
    static constexpr int kPhases = 512;
    int reach = 0;    // half the filter's length
    double at = 0.0, madeFor = 0.0;
    std::vector<float> filter;
};

} // namespace soul
