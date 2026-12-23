#pragma once

#include "devices/SharedMemory.h"

namespace root
{

/** One way of one lane: stereo sound written by one program and read by another, with no locks. */
struct BridgeRing
{
    static constexpr int kSize = 32768;

    std::atomic<juce::uint64> written;         // samples since it was first used
    std::atomic<double> rate;                  // of the program that writes
    std::atomic<int> block;                    // and how much it writes at a time
    std::atomic<juce::uint32> writer, lastWrite;    // who writes, and when they last did, in milliseconds
    float sound[2][kSize];

    bool isAlive() const noexcept              { return written > 0 && juce::Time::getMillisecondCounter() - lastWrite < 500; }
};

/** Takes sound out of a lane at its own pace.

    The two programs may run at different rates, with blocks of different sizes, and on clocks that don't quite agree. It keeps
    a steady distance behind the writer. While that holds the samples are passed on exactly as they are; when the distance drifts
    too far, it plays a touch faster or slower until it's right again. */
class BridgeReader
{
public:
    void reset() noexcept                      { running = false; }
    /** False, and silence, if nobody's writing, or not enough yet. */
    bool read (const BridgeRing& ring, float* left, float* right, int numSamples, double rate) noexcept;
    bool isExact() const noexcept              { return running && ! nudging && std::abs (speed - 1.0) < 1.0e-9; }
    /** How far it stays behind, in samples of its own. */
    int getDistance() const noexcept           { return distance; }

private:
    bool running = false, nudging = false, finishing = false;
    double at = 0.0, average = 0.0, usual = 0.0, speed = 1.0;    // the distance now, and what it was to start with
    double settled = 0.0;                                         // seconds it has been measured for
    int fadeIn = 0, distance = 0;
};

/** What Root and the Root Bridge plugin in another DAW share: eight stereo lanes each way. */
class Bridge
{
public:
    static constexpr int kLanes = 8;

    /** Null if this computer won't share memory. */
    static std::unique_ptr<Bridge> open();

    enum Way { toRoot, fromRoot };
    const BridgeRing& getRing (Way way, int lane) const noexcept    { return shared->rings[way][lane]; }

    /** Audio thread. False if another program is already writing to this lane. */
    bool write (Way way, int lane, const float* left, const float* right, int numSamples, double rate) noexcept;

private:
    struct Shared { BridgeRing rings[2][kLanes]; };
    std::unique_ptr<SharedMemory> memory;
    Shared* shared = nullptr;
    juce::uint32 self = 0;
};

} // namespace root
