// The sound engines of two open-source synthesizer modules, under the MIT licence. See third_party/plaits_braids.
#include "plaits_braids/engines.h"
#include "More.h"

namespace root::more
{

namespace
{

/** Turns sound made at one rate, in blocks of one size, into another rate and any size. */
class RateChanger
{
public:
    void prepare (double from, double to, int blockSize)
    {
        step = from / to;
        block = blockSize;
        same = std::abs (step - 1.0) < 1.0e-6;
        const double cut = std::min (1.0, 1.0 / step) * 0.94;
        for (int p = 0; p <= kPhases; ++p)
            for (int t = 0; t < kTaps; ++t)
            {
                const double x = t - (kTaps / 2 - 1) - (double) p / kPhases;
                const double sinc = std::abs (x) < 1.0e-9 ? cut : std::sin (juce::MathConstants<double>::pi * x * cut) / (juce::MathConstants<double>::pi * x);
                const double w = 0.5 + 0.5 * std::cos (juce::MathConstants<double>::pi * std::clamp (x / (kTaps / 2), -1.0, 1.0));
                table[(size_t) p][(size_t) t] = (float) (sinc * w);
            }
        clear();
    }
    void clear()
    {
        for (auto& h : history) h.fill (0.0f);
        have = kTaps;
        at = 0.0;
    }
    /** render fills left and right with one block. */
    template <typename Render>
    void pull (float* left, float* right, int n, Render&& render)
    {
        for (int i = 0; i < n; ++i)
        {
            while ((int) at + kTaps >= have)
            {
                const int drop = (int) at;
                for (auto& h : history)
                    std::copy (h.begin() + drop, h.begin() + have, h.begin());
                have -= drop;
                at -= drop;
                render (history[0].data() + have, history[1].data() + have);
                have += block;
            }
            const int whole = (int) at;
            if (same)
            {
                left[i] = history[0][(size_t) whole];
                right[i] = history[1][(size_t) whole];
            }
            else
            {
                const auto& taps = table[(size_t) ((at - whole) * kPhases + 0.5)];
                float l = 0.0f, r = 0.0f;
                for (int t = 0; t < kTaps; ++t)
                {
                    l += taps[(size_t) t] * history[0][(size_t) (whole + t)];
                    r += taps[(size_t) t] * history[1][(size_t) (whole + t)];
                }
                left[i] = l;
                right[i] = r;
            }
            at += step;
        }
    }

private:
    static constexpr int kTaps = 32, kPhases = 128;
    std::array<std::array<float, kTaps>, kPhases + 1> table {};
    std::array<std::array<float, kTaps * 2 + 96>, 2> history {};
    double step = 1.0, at = 0.0;
    int block = 0, have = 0;
    bool same = false;
};

struct ModulePlayer : Voice
{
    ModulePlayer (bool isMacro, int index, double r) : macro (isMacro), number (index), rate (r)    { build(); }
    void build()
    {
        voice.reset (macro ? makeMacro (number) : makePlaits (number));
        std::copy (std::begin (kInitial), std::end (kInitial), voice->knobs);
        changer.prepare (voice->rate, rate, voice->blockSize());
    }
    void reset() override                           { voice->stop(); changer.clear(); restLeft = restRight = 0.0f; muted = true; }
    void set (int knob, float value) override       { if (juce::isPositiveAndBelow (knob, 5)) voice->knobs[knob] = value; }
    void start (float hz, float velocity) override  { muted = false; voice->start (69.0f + 12.0f * std::log2 (hz / 440.0f), velocity); }
    void stop() override                            { voice->stop(); }
    void render (float* left, float* right, int n) override
    {
        if (muted)
        {
            std::fill_n (left, n, 0.0f);
            std::fill_n (right, n, 0.0f);
            return;
        }
        changer.pull (left, right, n, [this] (float* l, float* r) { voice->render (l, r); });
        // Several rest away from the middle, by a different amount each note: take that out below 10 Hz.
        for (int s = 0; s < n; ++s)
        {
            restLeft += slow * (left[s] - restLeft);
            restRight += slow * (right[s] - restRight);
            left[s] -= restLeft;
            right[s] -= restRight;
        }
    }
    std::vector<Knob> describe() override
    {
        std::vector<Knob> knobs;
        int i = 0;
        static constexpr std::array names { "Timbre", "Colour", "Attack", "Release", "Movement", "Harmonics", "Timbre", "Morph", "Decay", "Movement" };
        for (size_t n = macro ? 0 : 5; i < 5; ++n)
        {
            Knob knob;
            knob.name = names[n];
            knob.id = juce::String (names[n]).toLowerCase().toStdString();
            knob.initial = kInitial[i++];
            knobs.push_back (knob);
        }
        return knobs;
    }

    static constexpr float kInitial[] { 0.4f, 0.4f, 0.1f, 0.4f, 0.5f };
    const bool macro;
    const int number;
    const double rate;
    std::unique_ptr<ModuleVoice> voice;
    RateChanger changer;
    float restLeft = 0.0f, restRight = 0.0f;
    const float slow = 1.0f - std::exp (-62.83f / (float) rate);
    bool muted = true;
};

} // namespace

juce::StringArray getModulesKeys()
{
    juce::StringArray keys;
    for (const char* name : kMacroNames)   keys.add ("m." + juce::String (name));
    for (const char* name : kPlaitsNames)  keys.add ("p." + juce::String (name));
    return keys;
}

std::unique_ptr<Machine> makeModules (const juce::String& key, double rate)
{
    const int index = getModulesKeys().indexOf (key);
    if (index < 0)
        return nullptr;
    const bool macro = index < kNumMacros;
    return makePolyphonic ([=] { return std::make_unique<ModulePlayer> (macro, macro ? index : index - kNumMacros, rate); }, 6, rate);
}

} // namespace root::more
