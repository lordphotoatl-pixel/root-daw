#include "RootMachines.h"
#include "Ranges.h"
#include "engine/Outside.h"

namespace root
{

namespace
{

constexpr int kPairs = (Outside::kInterface + Outside::kBridgeChannels) / 2, kLongestDelay = 65535;

int channelOf (float value)
{
    const int pair = juce::jlimit (0, kPairs - 1, juce::roundToInt (value * (kPairs - 1)));
    const int slot = pair * 2;
    return slot < Outside::kInterface ? slot : Outside::kBridge + slot - Outside::kInterface;
}
float valueOf (int channel)    { return (float) (juce::jmax (0, Outside::slotOf (channel)) / 2) / (float) (kPairs - 1); }

juce::String nameOf (float value)
{
    const int channel = channelOf (value);
    return channel >= Outside::kBridge ? "Bridge " + juce::String ((channel - Outside::kBridge) / 2 + 1)
                                       : juce::String (channel + 1) + "-" + juce::String (channel + 2);
}

float gainOf (float value)    { return value <= 0.0f ? 0.0f : std::pow (10.0f, (value * 48.0f - 36.0f) * 0.05f); }    // 0 dB at three quarters
juce::String gainText (float value)    { return value <= 0.0f ? juce::String ("Off") : juce::String (value * 48.0f - 36.0f, 1) + " dB"; }

//==============================================================================
/** Sends the sound out through the audio interface and takes in what comes back, as if the gear were a plugin. */
class HardwareInsert : public DeviceProcessor
{
public:
    enum Knob { sendTo, returnFrom, sendLevel, returnLevel, delay };

    HardwareInsert()    { dry.resize (2 * kSize); }

    void reset() override                                   { std::fill (dry.begin(), dry.end(), 0.0f); }
    int latency() const noexcept override                   { return late.load (std::memory_order_relaxed); }
    void settingsChanged (const std::vector<float>& values) override
    {
        if (values.size() > delay)
            late = juce::jlimit (0, kLongestDelay, juce::roundToInt (values[delay] * kLongestDelay));
    }

    void process (float* left, float* right, int numSamples, const float* v, const int*, const PlayContext& context) noexcept override
    {
        const int out = Outside::slotOf (channelOf (v[sendTo])), in = Outside::slotOf (channelOf (v[returnFrom]));
        const float sent = gainOf (v[sendLevel]), returned = gainOf (v[returnLevel]);
        const float* backL = context.outside != nullptr ? context.outside->in (in) : nullptr;
        const float* backR = context.outside != nullptr ? context.outside->in (in + 1) : nullptr;
        float* toL = backL != nullptr ? context.outside->out (out) + context.outsideOffset : nullptr;
        float* toR = backL != nullptr ? context.outside->out (out + 1) + context.outsideOffset : nullptr;
        const auto wait = (size_t) latency();
        for (int n = 0; n < numSamples; ++n)
        {
            dry[at * 2] = left[n];
            dry[at * 2 + 1] = right[n];
            const auto then = (at - wait) & (kSize - 1);
            at = (at + 1) & (kSize - 1);
            if (backL != nullptr)
            {
                toL[n] += left[n] * sent;
                toR[n] += right[n] * sent;
                left[n] = backL[context.outsideOffset + n] * returned;
                right[n] = (backR != nullptr ? backR : backL)[context.outsideOffset + n] * returned;
            }
            else   // nothing's connected, or this is a file being made: the sound goes by, just as late
            {
                left[n] = dry[then * 2];
                right[n] = dry[then * 2 + 1];
            }
        }
        shown[0].store (backL != nullptr ? 1.0f : 0.0f, std::memory_order_relaxed);
    }

private:
    static constexpr size_t kSize = 65536;
    std::vector<float> dry;
    size_t at = 0;
    std::atomic<int> late { 0 };
};

//==============================================================================
/** Turns down when the track it listens to gets loud. With no sidechain it listens to itself, as any compressor does. */
class Ducker : public DeviceProcessor
{
public:
    enum Knob { threshold, ratio, attack, release, depth, gain, kCount };
    static constexpr std::array<ParamRange, kCount> kRanges {{
        { "threshold", "Threshold", -60.0f, 0.0f, 1.0f, -24.0f, "dB" }, { "ratio", "Ratio", 1.0f, 20.0f, 0.4f, 4.0f, ":1" },
        { "attack", "Attack", 0.0001f, 0.1f, 0.4f, 0.005f, "s" },       { "release", "Release", 0.02f, 1.5f, 0.4f, 0.15f, "s" },
        { "depth", "Most", 0.0f, 48.0f, 1.0f, 24.0f, "dB" },            { "gain", "Gain", -12.0f, 12.0f, 1.0f, 0.0f, "dB" } }};

    explicit Ducker (double sampleRate) : rate (sampleRate)    {}
    void reset() override    { level = reduction = 0.0f; }

    void process (float* left, float* right, int numSamples, const float* v, const int*, const PlayContext& context) noexcept override
    {
        const auto get = [v] (Knob k) { return kRanges[k].get (v[k]); };
        const float over = get (threshold), slope = 1.0f - 1.0f / get (ratio), most = get (depth), makeUp = std::pow (10.0f, get (gain) * 0.05f);
        const float up = dsp::smoothingFor (get (attack), rate), down = dsp::smoothingFor (get (release), rate), fall = dsp::smoothingFor (0.01, rate);
        const float* keyL = context.keyL != nullptr ? context.keyL : left;
        const float* keyR = context.keyR != nullptr ? context.keyR : right;
        for (int n = 0; n < numSamples; ++n)
        {
            const float now = std::max (std::abs (keyL[n]), std::abs (keyR[n]));
            level = now > level ? now : level + fall * (now - level);
            const float wanted = std::min (most, std::max (0.0f, 20.0f * std::log10 (std::max (level, 1.0e-6f)) - over) * slope);
            reduction += (wanted > reduction ? up : down) * (wanted - reduction);
            const float g = std::pow (10.0f, -reduction * 0.05f) * makeUp;
            left[n] *= g;
            right[n] *= g;
        }
        shown[0].store (-reduction, std::memory_order_relaxed);
    }

private:
    const double rate;
    float level = 0.0f, reduction = 0.0f;
};

} // namespace

void addRootMachines (std::vector<DeviceInfo>& list)
{
    DeviceInfo hardware;
    hardware.id = kHardwareInsert;
    hardware.name = "Hardware Insert";
    hardware.module = "root";
    hardware.section = "Routing";
    hardware.category = "Outboard";
    hardware.blurb = "Sends the sound out to real gear, or to another program through the bridge, and brings it back in time.";
    hardware.number = 1;
    hardware.display = "hardware";
    hardware.goesOutside = true;
    // Not the first pair: the mix plays on that one, and a microphone may be on it.
    hardware.params = { { "send", "Send to", valueOf (2), nameOf, kPairs }, { "return", "Return from", valueOf (2), nameOf, kPairs },
                        { "sendLevel", "Send level", 0.75f, gainText }, { "returnLevel", "Return level", 0.75f, gainText },
                        { "delay", "Delay", 0.0f, [] (float v) { return juce::String (juce::roundToInt (v * kLongestDelay)) + " smp"; } } };
    hardware.create = [] (double) { return std::make_unique<HardwareInsert>(); };
    list.push_back (std::move (hardware));

    DeviceInfo ducker;
    ducker.id = kDucker;
    ducker.name = "Sidechain Ducker";
    ducker.module = "root";
    ducker.section = "Dynamics";
    ducker.category = "Compressor";
    ducker.blurb = "Turns this track down whenever another one gets loud, such as a bass under a kick drum.";
    ducker.number = 2;
    ducker.display = "reduction";
    ducker.takesKey = true;
    addParams (ducker, Ducker::kRanges);
    ducker.create = [] (double rate) { return std::make_unique<Ducker> (rate); };
    list.push_back (std::move (ducker));
}

//==============================================================================
bool getInsertChannels (const DeviceState& state, int& out, int& in)
{
    if (state.type != kHardwareInsert || state.values.size() <= HardwareInsert::delay)
        return false;
    out = channelOf (state.values[HardwareInsert::sendTo]);
    in = channelOf (state.values[HardwareInsert::returnFrom]);
    return true;
}

void setInsertChannels (DeviceState& state, int out, int in)
{
    if (state.type != kHardwareInsert || state.values.size() <= HardwareInsert::delay)
        return;
    state.values[HardwareInsert::sendTo] = valueOf (out);
    state.values[HardwareInsert::returnFrom] = valueOf (in);
}

int getInsertDelay (const DeviceState& state)
{
    return state.type == kHardwareInsert && state.values.size() > HardwareInsert::delay ? juce::roundToInt (state.values[HardwareInsert::delay] * kLongestDelay) : 0;
}

void setInsertDelay (DeviceState& state, int samples)
{
    if (state.type == kHardwareInsert && state.values.size() > HardwareInsert::delay)
        state.values[HardwareInsert::delay] = (float) juce::jlimit (0, kLongestDelay, samples) / (float) kLongestDelay;
}

} // namespace root
