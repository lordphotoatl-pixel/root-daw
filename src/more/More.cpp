#include "More.h"
#include "RootData.h"
#include "../devices/Ranges.h"
#include <mutex>

namespace root::more
{

#define MORE_SOURCE(name) juce::StringArray get##name##Keys(); std::unique_ptr<Machine> make##name (const juce::String& key, double rate);
#include "sources.inc"
#undef MORE_SOURCE

const std::vector<Source>& getSources()
{
    static const std::vector<Source> all {
#define MORE_SOURCE(name) { #name, get##name##Keys, make##name },
#include "sources.inc"
#undef MORE_SOURCE
    };
    return all;
}

namespace
{

/** Machines one after the other. Their knobs are counted on from one to the next. */
struct Row : Machine
{
    void reset() override                               { for (auto& part : parts) part->reset(); }
    void process (float* l, float* r, int n) override   { for (auto& part : parts) part->process (l, r, n); }
    void note (int pitch, float velocity) override      { parts[0]->note (pitch, velocity); }
    void set (int knob, float value) override
    {
        for (size_t i = 0; i < parts.size(); ++i)
        {
            if (knob < counts[i])
                return parts[i]->set (knob, value);
            knob -= counts[i];
        }
    }
    int latency() const override
    {
        int total = 0;
        for (const auto& part : parts)
            total += part->latency();
        return total;
    }
    std::vector<Knob> describe() override
    {
        std::vector<Knob> all;
        for (auto& part : parts)
            for (auto& knob : part->describe())
                all.push_back (knob);
        return all;
    }
    std::vector<std::unique_ptr<Machine>> parts;
    std::vector<int> counts;
};

class Polyphonic : public Machine
{
public:
    Polyphonic (const std::function<std::unique_ptr<Voice>()>& make, int count, double rate) : quietBlocks (juce::roundToInt (rate * 0.05 / kMaxBlock) + 1), playing ((size_t) count)
    {
        for (int i = 0; i < count; ++i)
            voices.push_back (make());
    }
    void reset() override
    {
        for (size_t i = 0; i < voices.size(); ++i)
        {
            voices[i]->reset();
            playing[i] = {};
        }
    }
    void set (int knob, float value) override    { for (auto& voice : voices) voice->set (knob, value); }
    void note (int pitch, float velocity) override
    {
        if (velocity <= 0.0f)
        {
            for (size_t i = 0; i < voices.size(); ++i)
                if (playing[i].held && (pitch < 0 || playing[i].pitch == pitch))
                {
                    voices[i]->stop();
                    playing[i].held = false;
                }
            return;
        }
        size_t best = 0;   // the same note again, or one that's silent, or the oldest let go, or the oldest
        juce::int64 bestScore = -1;
        for (size_t i = 0; i < voices.size(); ++i)
        {
            const auto& p = playing[i];
            const juce::int64 age = now - p.since;
            const juce::int64 score = p.pitch == pitch && p.sounding ? 4000000000LL : ! p.sounding ? 3000000000LL : ! p.held ? 2000000000LL + age : age;
            if (score > bestScore)
                bestScore = score, best = i;
        }
        voices[best]->start (440.0f * std::exp2 ((float) (pitch - 69) / 12.0f), velocity);
        playing[best] = { pitch, 0, ++now, true, true };
    }
    void process (float* l, float* r, int n) override
    {
        std::fill_n (l, n, 0.0f);
        std::fill_n (r, n, 0.0f);
        for (size_t i = 0; i < voices.size(); ++i)
        {
            auto& p = playing[i];
            if (! p.sounding)
                continue;
            std::array<float, kMaxBlock> left {}, right {};
            voices[i]->render (left.data(), right.data(), n);
            float peak = 0.0f;
            for (int s = 0; s < n; ++s)
            {
                l[s] += left[(size_t) s];
                r[s] += right[(size_t) s];
                peak = std::max ({ peak, std::abs (left[(size_t) s]), std::abs (right[(size_t) s]) });
            }
            p.quiet = peak < 0.0001f ? p.quiet + 1 : 0;
            if (! p.held && p.quiet > quietBlocks)
                p.sounding = false;
        }
    }
    std::vector<Knob> describe() override    { return voices[0]->describe(); }

private:
    struct Playing
    {
        int pitch = -1, quiet = 0;
        juce::int64 since = 0;
        bool held = false, sounding = false;
    };
    const int quietBlocks;
    std::vector<std::unique_ptr<Voice>> voices;
    std::vector<Playing> playing;
    juce::int64 now = 0;
};

const Source* findSource (const juce::String& id)
{
    for (const auto& source : getSources())
        if (id == source.id)
            return &source;
    return nullptr;
}

//==============================================================================
/** Turns one knob from 0 to 1 into what the machine wants. */
struct Scale
{
    int knob = 0;
    float low = 0.0f, high = 1.0f, step = 0.0f;
    bool log = false;

    float get (float t) const noexcept
    {
        const float v = log ? low * std::pow (high / low, t) : low + (high - low) * t;
        return step > 0.0f ? low + step * std::round ((v - low) / step) : v;
    }
};

constexpr int kVolume = -1;   // the one knob of a machine that has none of its own

struct Recipe
{
    juce::String source, key;
    float level = 1.0f;
    int mix = -1;                               // which knob blends it with what came in
    float usualMix = 1.0f;
    std::vector<Scale> scales;
    std::vector<std::pair<int, float>> fixed;   // knobs that aren't shown, and where they're left
};

/** Held while a machine is made or taken apart: some of them share tables with all of their kind. */
std::mutex& making()
{
    static std::mutex mutex;
    return mutex;
}

class MoreProcessor : public DeviceProcessor
{
public:
    MoreProcessor (std::shared_ptr<const Recipe> r, double rate, DeviceKind k)
        : recipe (std::move (r)), plays (k == DeviceKind::instrument), tail ((int) (rate * 18.0)), fade (1.0f / (float) (rate * 1.5)), release (std::exp (-1.0f / (float) (rate * 0.15)))
    {
        {
            const std::scoped_lock lock (making());
            machine = makeMachine (recipe->source, recipe->key, rate);
        }
        last.assign (recipe->scales.size(), -1.0f);
        late = machine->latency();
        open = plays ? 1.0f : 0.0f;
        quiet = tail;
        for (const auto& [knob, value] : recipe->fixed)
            machine->set (knob, value);
    }
    ~MoreProcessor() override
    {
        const std::scoped_lock lock (making());
        machine.reset();
    }
    void reset() override
    {
        machine->reset();
        open = plays ? 1.0f : 0.0f;
        quiet = tail;
        held = 1.0f;
    }
    int latency() const noexcept override     { return late; }
    void note (int pitch, float velocity) noexcept override    { machine->note (pitch, velocity); }
    void process (float* l, float* r, int n, const float* values, const int*, const PlayContext& context) noexcept override
    {
        for (size_t i = 0; i < last.size(); ++i)
            if (std::abs (values[i] - last[i]) > 1.0e-6f)
            {
                last[i] = values[i];
                const float value = recipe->scales[i].get (values[i]);
                if (recipe->scales[i].knob == kVolume)
                    volume = juce::Decibels::decibelsToGain (value);
                else
                    machine->set (recipe->scales[i].knob, value);
            }

        // Many of them hiss, hum or ring for good. With the song stopped and nothing coming in, that fades away.
        if (! plays)
        {
            const auto left = juce::FloatVectorOperations::findMinAndMax (l, n), right = juce::FloatVectorOperations::findMinAndMax (r, n);
            const bool sound = std::max ({ -left.getStart(), left.getEnd(), -right.getStart(), right.getEnd() }) > 1.0e-6f;
            quiet = sound || context.playing ? 0 : std::min (quiet + n, tail);
            if (quiet == 0)
                open = 1.0f;
            else if (open <= 0.0f)
            {
                std::fill_n (l, n, 0.0f);
                std::fill_n (r, n, 0.0f);
                return;
            }
        }

        machine->process (l, r, n);

        bool sane = true;
        for (int i = 0; i < n; ++i)
            sane = sane && std::abs (l[i]) + std::abs (r[i]) < 1.0e6f;   // not a number isn't less than anything
        if (! sane)   // it has blown up, and would stay that way: silence, and a fresh start
        {
            std::fill_n (l, n, 0.0f);
            std::fill_n (r, n, 0.0f);
            machine->reset();
            return;
        }

        // How loud it is was evened out for its own sound, so not for the part that goes by it.
        const float level = volume * (recipe->mix < 0 ? recipe->level : std::pow (recipe->level, std::min (1.0f, values[recipe->mix] / recipe->usualMix)));
        if (gain < 0.0f)
            gain = level;
        const float step = (level - gain) / (float) n;
        const float ceiling = plays ? 1.9f : kLoudest;
        for (int i = 0; i < n; ++i)
        {
            gain += step;
            if (! plays && quiet >= tail)
                open = std::max (0.0f, open - fade);
            l[i] *= gain * open;
            r[i] *= gain * open;
            const float peak = std::max (std::abs (l[i]), std::abs (r[i]));
            held = std::min (peak * held > ceiling ? ceiling / peak : held, 1.0f);
            l[i] *= held;
            r[i] *= held;
            held = 1.0f - (1.0f - held) * release;
        }
        gain = level;
    }

private:
    static constexpr float kLoudest = 8.0f;   // 18 dB over full scale. Nothing gets there unless a feedback runs away
    std::shared_ptr<const Recipe> recipe;
    const bool plays;
    const int tail;                 // in samples: how long it may go on after the last sound
    const float fade, release;
    std::unique_ptr<Machine> machine;
    std::vector<float> last;
    float volume = 1.0f, gain = -1.0f, open = 1.0f, held = 1.0f;
    int quiet = 0, late = 0;
};

/** The machine itself, asked what its knobs would show. Made when one is first looked at. Message thread only. */
struct Probe
{
    juce::String ask (const Recipe& recipe, int knob, float value)
    {
        if (machine == nullptr)
        {
            const std::scoped_lock lock (making());
            machine = makeMachine (recipe.source, recipe.key, 48000.0);
        }
        return machine->text (knob, value);
    }
    std::unique_ptr<Machine> machine;
};

juce::String show (float v, const juce::String& unit, float range)
{
    if (unit == "%")   return juce::String (juce::roundToInt (v * 100.0f)) + "%";
    if (unit == "percent")   return juce::String (juce::roundToInt (v)) + "%";
    if (unit == "s")   return v < 1.0f ? juce::String (v * 1000.0f, v < 0.01f && v > 0.0f ? 1 : 0) + " ms" : juce::String (v, 2) + " s";
    if (unit == "Hz")  return v >= 1000.0f ? juce::String (v / 1000.0f, 2) + " kHz" : juce::String (v, v < 20.0f ? 1 : 0) + " Hz";
    const auto number = range >= 200.0f ? juce::String (juce::roundToInt (v)) : juce::String (v, range >= 20.0f ? 1 : 2);
    return unit.isEmpty() ? number : number + " " + unit;
}

} // namespace

std::unique_ptr<Machine> makeMachine (const juce::String& sourceId, const juce::String& key, double rate)
{
    const auto* source = findSource (sourceId);
    if (source == nullptr)
        return nullptr;
    const auto keys = juce::StringArray::fromTokens (key, "+", {});
    if (keys.size() == 1)
        return source->make (key, rate);
    auto row = std::make_unique<Row>();
    for (const auto& one : keys)
    {
        auto part = source->make (one, rate);
        if (part == nullptr)
            return nullptr;
        row->counts.push_back ((int) part->describe().size());
        row->parts.push_back (std::move (part));
    }
    return row;
}

std::unique_ptr<Machine> makePolyphonic (std::function<std::unique_ptr<Voice>()> make, int voices, double rate)
{
    return std::make_unique<Polyphonic> (make, voices, rate);
}

static juce::String originOf (const juce::String& source, const juce::String& key)
{
    if (source == "Faust")        return key.startsWith ("fi_") || key.startsWith ("fl_") ? "From the Faust libraries" : "Made for Root";
    if (source == "Airwindows")   return "From Airwindows, by Chris Johnson";
    if (source == "Guitarix")     return "From Guitarix";
    if (source == "Mda")          return "From mda, by Paul Kellett";
    if (source == "Modules")      return "From the open-source modules of Emilie Gillet";
    return key.startsWith ("swh") ? "From Steve Harris's LADSPA plugins" : key.startsWith ("tap") ? "From Tom Szilagyi's TAP plugins"
         : key.startsWith ("cmt") ? "From the Computer Music Toolkit" : "From Fons Adriaensen's LADSPA plugins";
}

void addMoreMachines (std::vector<DeviceInfo>& list)
{
    const auto json = juce::JSON::parse (juce::String::fromUTF8 (RootData::moremachines_json, RootData::moremachines_jsonSize));
    const auto* machines = json.getArray();
    if (machines == nullptr)
    {
        jassertfalse;
        return;
    }
    list.reserve (list.size() + (size_t) machines->size());
    for (const auto& m : *machines)
    {
        DeviceInfo info;
        info.id = m["id"].toString();
        info.name = m["name"].toString();
        info.module = info.id.upToFirstOccurrenceOf (".", false, false);
        info.section = m["section"].toString();
        info.category = m["category"].toString();
        info.blurb = m["blurb"].toString();
        info.kind = m["plays"] ? DeviceKind::instrument : DeviceKind::effect;
        info.look = m["look"].toString();
        info.colour = (std::uint32_t) m["colour"].toString().getHexValue32();
        info.surface = m["surface"].toString();
        info.octave = m.getProperty ("octave", 4);

        auto recipe = std::make_shared<Recipe>();
        recipe->source = m["source"].toString();
        recipe->key = m["key"].toString();
        info.origin = originOf (recipe->source, recipe->key);
        recipe->level = juce::Decibels::decibelsToGain ((float) m["level"]);
        if (const auto* fixed = m["fixed"].getArray())
            for (const auto& f : *fixed)
                recipe->fixed.push_back ({ (int) f[0], (float) f[1] });
        const auto probe = std::make_shared<Probe>();
        if (const auto* params = m["params"].getArray())
            for (const auto& p : *params)
            {
                Scale scale;
                scale.knob = p["i"];
                scale.low = p.getProperty ("min", 0.0f);
                scale.high = p.getProperty ("max", 1.0f);
                scale.step = p.getProperty ("step", 0.0f);
                scale.log = p["log"];
                DeviceParam param;
                param.id = p["id"].toString();
                param.label = p["label"].toString();
                param.initial = p["def"];
                juce::StringArray names;
                if (const auto* choices = p["choices"].getArray())
                    for (const auto& c : *choices)
                        names.add (c.toString());
                param.choices = names.size();
                if (! names.isEmpty())
                    param.text = [names] (float t) { return names[juce::roundToInt (t * (float) (names.size() - 1))]; };
                else if (p["asks"])
                    param.text = [probe, recipe, scale] (float t) { return probe->ask (*recipe, scale.knob, scale.get (t)); };
                else
                    param.text = [scale, unit = p["unit"].toString()] (float t) { return show (scale.get (t), unit, std::abs (scale.high - scale.low)); };
                if ((param.id == "mix" || param.id == "drywet" || param.id == "wet") && scale.low == 0.0f && ! scale.log && info.kind == DeviceKind::effect)
                {
                    recipe->mix = (int) info.params.size();
                    recipe->usualMix = std::max (0.05f, param.initial);
                }
                info.params.push_back (std::move (param));
                recipe->scales.push_back (scale);
            }
        if (info.params.empty())
        {
            const Scale scale { kVolume, -24.0f, 12.0f, 0.0f, false };
            DeviceParam param;
            param.id = "volume";
            param.label = "Volume";
            param.initial = 24.0f / 36.0f;
            param.text = [scale] (float t) { return juce::String (scale.get (t), 1) + " dB"; };
            info.params.push_back (std::move (param));
            recipe->scales.push_back (scale);
        }
        jassert (info.params.size() <= DeviceNode::kMaxValues);
        info.create = [recipe, kind = info.kind] (double rate) { return std::make_unique<MoreProcessor> (recipe, rate, kind); };
        list.push_back (std::move (info));
    }
}

} // namespace root::more
