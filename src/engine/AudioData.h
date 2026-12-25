#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <cmath>
#include <map>
#include <memory>
#include <vector>

namespace root
{

/** Min/max overview of a file, so long waveforms draw quickly at any zoom. */
class PeakCache
{
public:
    static constexpr int kBase = 256;   // samples per entry in the finest level
    static constexpr int kFactor = 4;   // each level is this much coarser

    void build (const juce::AudioBuffer<float>& buffer);

    /** Lowest and highest sample in [start, end). Reads raw audio when zoomed right in. */
    juce::Range<float> getRange (const juce::AudioBuffer<float>& buffer, juce::int64 start, juce::int64 end) const;

private:
    std::vector<std::vector<juce::Range<float>>> levels;
};

/** One audio file, decoded into memory at the engine's sample rate. Immutable once loaded. */
struct AudioData
{
    juce::File file;
    juce::AudioBuffer<float> buffer;
    PeakCache peaks;
    double sampleRate = 0.0;

    double getLengthSeconds() const   { return sampleRate > 0.0 ? buffer.getNumSamples() / sampleRate : 0.0; }
};

using AudioDataPtr = std::shared_ptr<const AudioData>;

/** Band-limited (windowed-sinc) sample-rate conversion. Offline use only. */
class RateConverter
{
public:
    RateConverter (double sourceRate, double targetRate);
    juce::int64 getLength (juce::int64 inLength) const    { return (juce::int64) std::ceil ((double) inLength / step); }
    /** Sample n of the result. Stride is how far apart one channel's samples are. */
    float at (juce::int64 n, const float* in, juce::int64 inLength, int stride = 1) const;

private:
    static constexpr int resolution = 512;
    double step;
    int half;
    std::vector<float> kernel;
};
juce::AudioBuffer<float> resample (const juce::AudioBuffer<float>& source, double sourceRate, double targetRate);

/** Files the current project uses, keyed by path. Message thread only, except loadFile(). */
class AudioPool
{
public:
    AudioPool();

    /** What had to be done to a file that was damaged. */
    struct Repair
    {
        juce::String what;                  // empty if nothing was wrong
        juce::AudioBuffer<float> sound;     // at its own rate
        double rate = 0.0;
        /** Keeps it as a file of its own, that any program can open. */
        bool save (const juce::File&) const;
    };

    /** Decodes a file of any quality. Safe on any thread. A damaged one gives whatever is left in it, with silence for what's lost.
        On failure returns null and fills in the error. */
    AudioDataPtr loadFile (const juce::File& file, double targetRate, juce::String& error, Repair* repair = nullptr) const;

    AudioDataPtr get (const juce::File& file) const;
    void put (const AudioDataPtr& data);
    void clear()    { loaded.clear(); tuned.clear(); }

    /** The retuned version of a clip's audio, or null if there is none yet. */
    AudioDataPtr getTuned (int clipId) const    { const auto found = tuned.find (clipId); return found != tuned.end() ? found->second : nullptr; }
    void setTuned (std::map<int, AudioDataPtr> versions)    { tuned = std::move (versions); }

    juce::String getWildcard() const;
    bool canRead (const juce::File& file) const;

private:
    mutable juce::AudioFormatManager formats;
    std::map<juce::String, AudioDataPtr> loaded;
    std::map<int, AudioDataPtr> tuned;
};

} // namespace root
