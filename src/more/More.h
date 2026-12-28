#pragma once

#include "../devices/Device.h"
#include <cstring>

/** Machines from open-source projects, and Root's own made with the Faust language. See third_party/README.md. */
namespace root::more
{

/** What a machine calls one of its knobs, in its own units. */
struct Knob
{
    std::string id, name, unit;
    float initial = 0.5f, low = 0.0f, high = 1.0f, step = 0.0f;
    bool log = false;
    std::vector<std::string> choices;
};

/** One running effect from somewhere else. Never asked for more than kMaxBlock samples at once. */
struct Machine
{
    static constexpr int kMaxBlock = DeviceProcessor::kMaxBlock;
    virtual ~Machine() = default;
    virtual void reset() = 0;
    virtual void set (int knob, float value) = 0;               // in the machine's own units
    virtual void process (float* left, float* right, int n) = 0;
    virtual void note (int pitch, float velocity)    { juce::ignoreUnused (pitch, velocity); }   // for instruments. As in DeviceProcessor
    virtual int latency() const                { return 0; }
    virtual std::vector<Knob> describe()       { return {}; }    // only used when the catalogue is made
    virtual std::string text (int, float)      { return {}; }    // what a knob shows, if the machine has its own idea of that
};

/** One note of an instrument from somewhere else. */
struct Voice
{
    static constexpr int kMaxBlock = DeviceProcessor::kMaxBlock;
    virtual ~Voice() = default;
    virtual void reset() = 0;
    virtual void set (int knob, float value) = 0;
    virtual void start (float hz, float velocity) = 0;
    virtual void stop() = 0;
    virtual void render (float* left, float* right, int n) = 0;  // writes over what's there
    virtual std::vector<Knob> describe()       { return {}; }
};

/** Where the machines come from. A key is what one is called in assets/data/more-machines.json. */
struct Source
{
    const char* id;
    juce::StringArray (*keys)();
    std::unique_ptr<Machine> (*make) (const juce::String& key, double rate);
};
const std::vector<Source>& getSources();

/** Starts one up. A key like "a+b" is one after the other. */
std::unique_ptr<Machine> makeMachine (const juce::String& source, const juce::String& key, double rate);

/** Plays several notes at once on an instrument that knows only one. */
std::unique_ptr<Machine> makePolyphonic (std::function<std::unique_ptr<Voice>()> make, int voices, double rate);

/** Adds them all to the catalogue. */
void addMoreMachines (std::vector<DeviceInfo>& list);

/** Remembers how a plain object looked when it was new, to put it back without allocating. The object must not own anything it changes. */
class Snapshot
{
public:
    void take (const void* object, size_t size)
    {
        bytes = size;
        const auto* from = static_cast<const char*> (object);
        for (size_t i = 0; i < size; i += kPiece)
        {
            const size_t count = std::min (kPiece, size - i);
            if (std::any_of (from + i, from + i + count, [] (char c) { return c != 0; }))
            {
                places.push_back (i);
                kept.insert (kept.end(), from + i, from + i + count);
            }
        }
    }
    void put (void* object) const
    {
        auto* to = static_cast<char*> (object);
        std::memset (to, 0, bytes);
        size_t at = 0;
        for (const size_t place : places)
        {
            const size_t count = std::min (kPiece, bytes - place);
            std::memcpy (to + place, kept.data() + at, count);
            at += count;
        }
    }

private:
    static constexpr size_t kPiece = 64;
    size_t bytes = 0;
    std::vector<size_t> places;
    std::vector<char> kept;
};

} // namespace root::more
