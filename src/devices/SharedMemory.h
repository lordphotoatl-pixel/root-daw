#pragma once

#include <juce_core/juce_core.h>

namespace root
{

/** A piece of memory that two programs on this computer both see. It starts out as zeros. */
class SharedMemory
{
public:
    /** Null if it couldn't be made, or if a name that must be new is taken. */
    static std::unique_ptr<SharedMemory> create (const juce::String& name, size_t size, bool mustBeNew);
    static std::unique_ptr<SharedMemory> open (const juce::String& name, size_t size);
    ~SharedMemory();

    void* data() const noexcept    { return memory; }

private:
    SharedMemory() = default;
    void* memory = nullptr;
    void* handle = nullptr;
    size_t size = 0;
    juce::String ownName;    // set if this one tidies up after itself
};

/** Wakes a thread in another program. Neither set() nor wait() takes a lock or asks for memory. */
class SharedSignal
{
public:
    static std::unique_ptr<SharedSignal> create (const juce::String& name);
    static std::unique_ptr<SharedSignal> open (const juce::String& name);
    ~SharedSignal();

    void set() noexcept;
    /** False if nothing came in time. */
    bool wait (double milliseconds) noexcept;

private:
    SharedSignal() = default;
    void* handle = nullptr;
    int pipe = -1, queue = -1;    // on a Mac
    juce::String ownName;
};

/** Tells whether another program is still running. */
class ProcessWatch
{
public:
    static int ownId();
    explicit ProcessWatch (int processId);
    ~ProcessWatch();
    bool isRunning() const;

private:
    const int id;
    void* handle = nullptr;
};

} // namespace root
