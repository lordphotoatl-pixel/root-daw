// Effects from swh-plugins, TAP-plugins, CMT and wah-plugins, all GPL 2 or later. See third_party/ladspa.
#include "ladspa/ladspa.h"
#include "More.h"
#include <map>

extern "C"
{
#define LADSPA_FILE(name) const LADSPA_Descriptor* name (unsigned long);
#include "ladspa/list.inc"
#undef LADSPA_FILE
}

namespace root::more
{

namespace
{

const std::map<juce::String, const LADSPA_Descriptor*>& plugins()
{
    static const auto all = []
    {
        std::map<juce::String, const LADSPA_Descriptor*> list;
        const auto add = [&] (const char* file, const LADSPA_Descriptor* (*get) (unsigned long))
        {
            const auto prefix = juce::String (file).upToFirstOccurrenceOf ("_", true, false);
            for (unsigned long i = 0; const auto* d = get (i); ++i)
                list[prefix + d->Label] = d;
        };
#define LADSPA_FILE(name) add (#name, name);
#include "ladspa/list.inc"
#undef LADSPA_FILE
        return list;
    }();
    return all;
}

float initialOf (const LADSPA_PortRangeHint& hint, float low, float high)
{
    const auto h = hint.HintDescriptor;
    const bool log = LADSPA_IS_HINT_LOGARITHMIC (h) && low > 0.0f;
    const auto between = [&] (float part) { return log ? std::exp (std::log (low) * (1.0f - part) + std::log (high) * part) : low * (1.0f - part) + high * part; };
    if (LADSPA_IS_HINT_DEFAULT_MINIMUM (h))  return low;
    if (LADSPA_IS_HINT_DEFAULT_LOW (h))      return between (0.25f);
    if (LADSPA_IS_HINT_DEFAULT_MIDDLE (h))   return between (0.5f);
    if (LADSPA_IS_HINT_DEFAULT_HIGH (h))     return between (0.75f);
    if (LADSPA_IS_HINT_DEFAULT_MAXIMUM (h))  return high;
    if (LADSPA_IS_HINT_DEFAULT_0 (h))        return 0.0f;
    if (LADSPA_IS_HINT_DEFAULT_1 (h))        return 1.0f;
    if (LADSPA_IS_HINT_DEFAULT_100 (h))      return 100.0f;
    if (LADSPA_IS_HINT_DEFAULT_440 (h))      return 440.0f;
    return LADSPA_IS_HINT_TOGGLED (h) ? 0.0f : between (0.5f);
}

struct LadspaMachine : Machine
{
    struct Copy
    {
        LADSPA_Handle handle = nullptr;
        std::vector<float> controls;
        std::array<std::array<float, kMaxBlock>, 2> in {}, out {};
    };

    LadspaMachine (const LADSPA_Descriptor* descriptor, double rate) : d (descriptor)
    {
        int ins = 0, outs = 0;
        for (unsigned long p = 0; p < d->PortCount; ++p)
        {
            const auto kind = d->PortDescriptors[p];
            if (LADSPA_IS_PORT_AUDIO (kind))
                ++(LADSPA_IS_PORT_INPUT (kind) ? ins : outs);
            else if (LADSPA_IS_PORT_INPUT (kind))
            {
                const auto& hint = d->PortRangeHints[p];
                const auto h = hint.HintDescriptor;
                const float scale = LADSPA_IS_HINT_SAMPLE_RATE (h) ? (float) rate : 1.0f;
                Knob knob;
                knob.name = d->PortNames[p];
                knob.id = juce::String (knob.name).toLowerCase().retainCharacters ("abcdefghijklmnopqrstuvwxyz0123456789").toStdString();
                knob.low = LADSPA_IS_HINT_BOUNDED_BELOW (h) ? hint.LowerBound * scale : 0.0f;
                knob.high = LADSPA_IS_HINT_BOUNDED_ABOVE (h) ? hint.UpperBound * scale : std::max (1.0f, knob.low + 1.0f);
                knob.step = LADSPA_IS_HINT_INTEGER (h) ? 1.0f : 0.0f;
                knob.log = LADSPA_IS_HINT_LOGARITHMIC (h) && knob.low > 0.0f;
                if (LADSPA_IS_HINT_TOGGLED (h))
                    knob.low = 0.0f, knob.high = 1.0f, knob.choices = { "Off", "On" };
                knob.initial = juce::jlimit (knob.low, knob.high, initialOf (hint, knob.low, knob.high));
                knobs.push_back (knob);
                ports.push_back (p);
            }
        }
        numIn = ins;
        numOut = outs;
        copies.resize (ins <= 1 && outs == 1 ? 2 : 1);
        for (auto& copy : copies)
        {
            copy.handle = d->instantiate (d, (unsigned long) rate);
            copy.controls.resize (d->PortCount);
            int in = 0, out = 0;
            size_t knob = 0;
            for (unsigned long p = 0; p < d->PortCount; ++p)
            {
                const auto kind = d->PortDescriptors[p];
                if (! LADSPA_IS_PORT_AUDIO (kind))
                {
                    if (LADSPA_IS_PORT_INPUT (kind))
                        copy.controls[p] = knobs[knob++].initial;
                    d->connect_port (copy.handle, p, &copy.controls[p]);
                }
                else if (LADSPA_IS_PORT_INPUT (kind))
                    d->connect_port (copy.handle, p, copy.in[(size_t) std::min (in++, 1)].data());
                else
                    d->connect_port (copy.handle, p, copy.out[(size_t) std::min (out++, 1)].data());
            }
            if (d->activate != nullptr)
                d->activate (copy.handle);
        }
        for (unsigned long p = 0; p < d->PortCount; ++p)   // some say how late they are, once they've run
            if (LADSPA_IS_PORT_CONTROL (d->PortDescriptors[p]) && LADSPA_IS_PORT_OUTPUT (d->PortDescriptors[p]) && juce::String (d->PortNames[p]).equalsIgnoreCase ("latency"))
            {
                d->run (copies[0].handle, kMaxBlock);
                late = juce::jlimit (0, 48000, juce::roundToInt (copies[0].controls[p]));
                LadspaMachine::reset();
            }
    }
    ~LadspaMachine() override
    {
        for (auto& copy : copies)
        {
            if (d->deactivate != nullptr)
                d->deactivate (copy.handle);
            d->cleanup (copy.handle);
        }
    }
    void reset() override
    {
        for (auto& copy : copies)
        {
            if (d->deactivate != nullptr) d->deactivate (copy.handle);
            if (d->activate != nullptr)   d->activate (copy.handle);
        }
    }
    void set (int knob, float value) override
    {
        if (juce::isPositiveAndBelow (knob, (int) ports.size()))
            for (auto& copy : copies)
                copy.controls[ports[(size_t) knob]] = value;
    }
    void process (float* l, float* r, int n) override
    {
        const auto count = (unsigned long) n;
        if (copies.size() == 2)
        {
            std::copy_n (l, n, copies[0].in[0].data());
            std::copy_n (r, n, copies[1].in[0].data());
            for (auto& copy : copies)
                d->run (copy.handle, count);
            std::copy_n (copies[0].out[0].data(), n, l);
            std::copy_n (copies[1].out[0].data(), n, r);
            return;
        }
        auto& copy = copies[0];
        for (int i = 0; i < n; ++i)
        {
            copy.in[0][(size_t) i] = numIn == 1 ? 0.5f * (l[i] + r[i]) : l[i];
            copy.in[1][(size_t) i] = r[i];
        }
        d->run (copy.handle, count);
        std::copy_n (copy.out[0].data(), n, l);
        std::copy_n (copy.out[numOut > 1 ? 1 : 0].data(), n, r);
    }
    int latency() const override              { return late; }
    std::vector<Knob> describe() override     { return knobs; }

    const LADSPA_Descriptor* d;
    std::vector<Copy> copies;
    std::vector<Knob> knobs;
    std::vector<unsigned long> ports;
    int numIn = 0, numOut = 0, late = 0;
};

} // namespace

juce::StringArray getLadspaKeys()
{
    juce::StringArray keys;
    for (const auto& [key, d] : plugins())
        keys.add (key);
    return keys;
}

std::unique_ptr<Machine> makeLadspa (const juce::String& key, double rate)
{
    const auto found = plugins().find (key);
    return found != plugins().end() ? std::make_unique<LadspaMachine> (found->second, rate) : nullptr;
}

} // namespace root::more
