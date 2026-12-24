// Airwindows by Chris Johnson, MIT licence. See third_party/airwindows.
#include "More.h"

#include <cstdlib>
#include <cstdint>
#include <set>
#include <string>
#include "airwindows/airwin_consolidated_base.h"
#include "airwindows/includes.inc"

namespace root::more
{

namespace
{

template <typename Effect>
struct Airwindow : Machine
{
    explicit Airwindow (double rate) : effect (0)
    {
        effect.setSampleRate ((float) rate);
        fresh.take (&effect, sizeof (effect));
    }
    void reset() override
    {
        std::array<float, Effect::kKnobs> kept {};
        for (int i = 0; i < (int) kept.size(); ++i)
            kept[(size_t) i] = effect.getParameter (i);
        fresh.put (&effect);
        for (int i = 0; i < (int) kept.size(); ++i)
            effect.setParameter (i, kept[(size_t) i]);
    }
    void set (int knob, float value) override     { effect.setParameter (knob, value); }
    void process (float* l, float* r, int n) override
    {
        std::array<float, kMaxBlock> inL, inR;
        std::copy_n (l, n, inL.data());
        std::copy_n (r, n, inR.data());
        float* in[] { inL.data(), inR.data() };
        float* out[] { l, r };
        effect.processReplacing (in, out, n);
    }
    std::vector<Knob> describe() override
    {
        std::vector<Knob> knobs;
        for (int i = 0; i < Effect::kKnobs; ++i)
        {
            char name[256] {};
            effect.getParameterName (i, name);
            Knob knob;
            knob.name = name;
            knob.initial = effect.getParameter (i);
            knobs.push_back (knob);
        }
        return knobs;
    }
    std::string text (int knob, float value) override
    {
        char shown[256] {}, unit[256] {};
        const float before = effect.getParameter (knob);
        effect.setParameter (knob, value);
        effect.getParameterDisplay (knob, shown);
        effect.getParameterLabel (knob, unit);
        effect.setParameter (knob, before);
        auto text = juce::String::fromUTF8 (shown).trim();
        if (text.containsOnly ("0123456789.-") && text.containsChar ('.'))
            text = juce::String (text.getDoubleValue(), 2);
        return (text + " " + juce::String::fromUTF8 (unit).trim()).trim().toStdString();
    }

    Effect effect;
    Snapshot fresh;
};

#define AIRWINDOW(name) struct name##Fx : airwinconsolidated::name::name { using airwinconsolidated::name::name::name; static constexpr int kKnobs = airwinconsolidated::name::kNumParameters; };
#include "airwindows/list.inc"
#undef AIRWINDOW

struct Entry
{
    const char* key;
    std::unique_ptr<Machine> (*make) (double rate);
};
const Entry kEntries[] {
#define AIRWINDOW(name) { #name, [] (double rate) -> std::unique_ptr<Machine> { return std::make_unique<Airwindow<name##Fx>> (rate); } },
#include "airwindows/list.inc"
#undef AIRWINDOW
};

} // namespace

juce::StringArray getAirwindowsKeys()
{
    juce::StringArray keys;
    for (const auto& entry : kEntries)
        keys.add (entry.key);
    return keys;
}

std::unique_ptr<Machine> makeAirwindows (const juce::String& key, double rate)
{
    if (AirwinConsolidatedBase::defaultSampleRate < 1.0f)
        AirwinConsolidatedBase::defaultSampleRate = 48000.0f;
    for (const auto& entry : kEntries)
        if (key == entry.key)
            return entry.make (rate);
    return nullptr;
}

} // namespace root::more
