// Paul Kellett's mda plugins, GPL 2 or later. See third_party/mda.
#include "mda/mda.h"
#include "More.h"

#define MDA(name) AudioEffectX* makeMda##name();
#include "mda/list.inc"
#undef MDA

namespace root::more
{

namespace
{

struct MdaMachine : Machine
{
    MdaMachine (AudioEffectX* p, double rate) : plugin (p)
    {
        events.body.count = 0;
        plugin->setSampleRate ((float) rate);
        plugin->setBlockSize (kMaxBlock);
        plugin->setEventInput (&events);
        plugin->setMidiEventType (1);
        plugin->resume();
        for (int i = 0; i < plugin->getNumParameters(); ++i)   // the rate has changed since it worked these out
            plugin->setParameter (i, plugin->getParameter (i));
    }
    void reset() override
    {
        note (-1, 0.0f);
        plugin->suspend();
        plugin->resume();
    }
    void set (int knob, float value) override    { plugin->setParameter (knob, value); }
    void note (int pitch, float velocity) override
    {
        if (pitch < 0)
        {
            for (int i = 0; i < 128; ++i)
                if (held[(size_t) i])
                    note (i, 0.0f);
            return;
        }
        if (events.body.count == 256)
            return;
        auto& e = events.body.events[events.body.count++];
        e.time.frames = 0;
        e.body = { 3, 1 };
        e.data[0] = 0x90;
        e.data[1] = (uint8_t) pitch;
        e.data[2] = (uint8_t) juce::jlimit (velocity > 0.0f ? 1 : 0, 127, juce::roundToInt (velocity * 127.0f));
        held[(size_t) (pitch & 127)] = velocity > 0.0f;
    }
    void process (float* l, float* r, int n) override
    {
        std::array<float, kMaxBlock + 1> inL {}, inR {}, outL {}, outR {};
        std::copy_n (l, n, inL.data());
        std::copy_n (r, n, inR.data());
        float *in[] { inL.data(), inR.data() }, *out[] { outL.data(), outR.data() };
        plugin->processReplacing (in, out, n);
        events.body.count = 0;
        std::copy_n (outL.data(), n, l);
        std::copy_n (outR.data(), n, r);
    }
    std::vector<Knob> describe() override
    {
        std::vector<Knob> knobs;
        for (int i = 0; i < plugin->getNumParameters(); ++i)
        {
            char name[256] {};
            plugin->getParameterName (i, name);
            Knob knob;
            knob.name = juce::String (name).trim().toStdString();
            knob.id = "p" + std::to_string (i);
            knob.initial = plugin->getParameter (i);
            knobs.push_back (knob);
        }
        return knobs;
    }
    std::string text (int knob, float value) override
    {
        char number[256] {}, unit[256] {};
        plugin->setParameter (knob, value);
        plugin->getParameterDisplay (knob, number);
        plugin->getParameterLabel (knob, unit);
        return (juce::String (number).trim() + " " + juce::String (unit).trim()).trim().toStdString();
    }

    std::unique_ptr<AudioEffectX> plugin;
    LV2_Atom_Sequence events {};
    std::array<bool, 128> held {};
};

struct Entry { const char* key; AudioEffectX* (*make)(); };
const Entry kEntries[] {
#define MDA(name) { #name, makeMda##name },
#include "mda/list.inc"
#undef MDA
};

} // namespace

juce::StringArray getMdaKeys()
{
    juce::StringArray keys;
    for (const auto& e : kEntries)
        keys.add (e.key);
    return keys;
}

std::unique_ptr<Machine> makeMda (const juce::String& key, double rate)
{
    for (const auto& e : kEntries)
        if (key == e.key)
            return std::make_unique<MdaMachine> (e.make(), rate);
    return nullptr;
}

} // namespace root::more
