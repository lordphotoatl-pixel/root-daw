// Rakarrack's guitar effects, GPL 2. See third_party/rakarrack.
#include "rakarrack/rakarrack.h"
#include "More.h"

namespace root::more
{

namespace
{

/** They work on 32 samples at a time, so the sound goes through a waiting line that long. */
struct RakarrackMachine : Machine
{
    static constexpr int kBlock = 32;

    RakarrackMachine (const RakEntry& e, int preset, double r) : entry (e), rate (r)
    {
        setRakRate (rate);
        fx.reset (entry.make());
        fx->preset (preset);
        fx->clear();
        setRakRate (rate);
    }
    void reset() override
    {
        setRakRate (rate);
        fx->clear();
        at = 0;
        for (auto* line : { &in, &out })
            for (auto& c : *line) c.fill (0.0f);
    }
    void set (int knob, float value) override
    {
        if (! juce::isPositiveAndBelow (knob, entry.numKnobs))
            return;
        const auto& k = entry.knobs[knob];
        const int v = juce::roundToInt (value) + k.add;
        setRakRate (rate);
        if (fx->value (k.what) != v)
            fx->change (k.what, v);
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            in[0][(size_t) at] = l[i];
            in[1][(size_t) at] = r[i];
            l[i] = out[0][(size_t) at];
            r[i] = out[1][(size_t) at];
            if (++at == kBlock)
                run();
        }
    }
    void run()
    {
        at = 0;
        setRakRate (rate);
        out = in;
        fx->out (out[0].data(), out[1].data());
        const float dryness = fx->dryness();
        if (dryness < 0.0f)
            return;
        const float wet = dryness < 0.5f ? 1.0f : (1.0f - dryness) * 2.0f, dry = dryness < 0.5f ? dryness * 2.0f : 1.0f;
        for (size_t c = 0; c < 2; ++c)
            for (size_t i = 0; i < kBlock; ++i)
                out[c][i] = in[c][i] * dry + out[c][i] * wet;
    }
    int latency() const override    { return kBlock; }
    std::vector<Knob> describe() override
    {
        std::vector<Knob> knobs;
        for (int i = 0; i < entry.numKnobs; ++i)
        {
            const auto& k = entry.knobs[i];
            Knob knob;
            knob.name = k.name;
            knob.id = "p" + std::to_string (k.what);
            knob.low = k.low;
            knob.high = k.high;
            knob.step = 1.0f;
            knob.initial = juce::jlimit (k.low, k.high, (float) (fx->value (k.what) - k.add));
            for (const auto& c : juce::StringArray::fromTokens (k.choices, "|", {}))
                knob.choices.push_back (c.toStdString());
            knobs.push_back (knob);
        }
        return knobs;
    }

    const RakEntry& entry;
    const double rate;
    std::unique_ptr<RakEffect> fx;
    std::array<std::array<float, kBlock>, 2> in {}, out {};
    int at = 0;
};

} // namespace

juce::StringArray getRakarrackKeys()
{
    juce::StringArray keys;
    for (int i = 0; i < kNumRakEffects; ++i)
        if (juce::String (kRakEffects[i].key) == "StompBox")
            for (int mode = 0; mode < 8; ++mode)
                keys.add ("StompBox." + juce::String (mode));
        else
            keys.add (kRakEffects[i].key);
    return keys;
}

/** A key ends in the number of the effect's own preset to begin with, if it isn't the first. */
std::unique_ptr<Machine> makeRakarrack (const juce::String& key, double rate)
{
    const auto name = key.upToFirstOccurrenceOf (".", false, false);
    for (int i = 0; i < kNumRakEffects; ++i)
        if (name == kRakEffects[i].key)
            return std::make_unique<RakarrackMachine> (kRakEffects[i], name == "Flanger" ? 5 : key.fromFirstOccurrenceOf (".", false, false).getIntValue(), rate);
    return nullptr;
}

} // namespace root::more
