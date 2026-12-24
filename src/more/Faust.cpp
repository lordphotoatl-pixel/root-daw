// Machines written in the Faust language: Root's own, and ones from the Faust libraries and examples. See tools/more/faust.
#include "faust/faust.h"
#include "More.h"
#include <map>
#include <mutex>

namespace root::more
{

namespace
{

struct Collector : UI
{
    struct Item { std::string label; float* zone; float initial, low, high, step; std::map<std::string, std::string> meta; };
    void declare (float* zone, const char* key, const char* value) override    { pending[zone][key] = value; }
    void add (const char* label, float* zone, float initial, float low, float high, float step) override
    {
        *zone = initial;
        items.push_back ({ label, zone, initial, low, high, step, pending[zone] });
    }
    std::map<float*, std::map<std::string, std::string>> pending;
    std::vector<Item> items;
};

/** One running copy, with its knobs in the order they were written. */
struct Copy
{
    Copy (const FaustEntry& entry, double rate) : code (entry.make())
    {
        static std::mutex tables;   // the first of a kind fills in tables that all of them share
        const std::lock_guard<std::mutex> lock (tables);
        code->init ((int) rate);
        Collector ui;
        code->buildUserInterface (&ui);
        for (auto& item : ui.items)
            if (item.label == "freq")        freq = item.zone;
            else if (item.label == "gain")   gain = item.zone;
            else if (item.label == "gate")   gate = item.zone;
            else                             items.push_back (std::move (item));
        std::stable_sort (items.begin(), items.end(), [] (const auto& a, const auto& b) { return place (a) < place (b); });
    }
    static int place (const Collector::Item& item)
    {
        for (const auto& [key, value] : item.meta)
            if (! key.empty() && std::isdigit ((unsigned char) key[0]))
                return std::atoi (key.c_str());
        return 1000;
    }
    std::vector<Knob> describe() const
    {
        std::vector<Knob> knobs;
        for (const auto& item : items)
        {
            const auto get = [&] (const char* key) { const auto found = item.meta.find (key); return found != item.meta.end() ? found->second : std::string(); };
            Knob knob;
            knob.name = item.label;
            knob.id = juce::String (item.label).toLowerCase().retainCharacters ("abcdefghijklmnopqrstuvwxyz0123456789").toStdString();
            knob.initial = item.initial;
            knob.low = item.low;
            knob.high = item.high;
            knob.step = item.step >= 1.0f && item.high - item.low < 200.0f ? item.step : 0.0f;
            knob.unit = get ("unit");
            knob.log = get ("scale") == "log" && item.low > 0.0f;
            const juce::String style (get ("style"));
            if (style.startsWith ("menu") || style.startsWith ("radio"))
            {
                for (const auto& part : juce::StringArray::fromTokens (style.fromFirstOccurrenceOf ("{", false, false).upToLastOccurrenceOf ("}", false, false), ";", "'"))
                    knob.choices.push_back (part.upToLastOccurrenceOf (":", false, false).unquoted().toStdString());
                knob.step = 1.0f;
            }
            else if (item.low == 0.0f && item.high == 1.0f && item.step == 1.0f)
                knob.choices = { "Off", "On" };
            knobs.push_back (knob);
        }
        return knobs;
    }
    void set (int knob, float value)
    {
        if (juce::isPositiveAndBelow (knob, (int) items.size()))
            *items[(size_t) knob].zone = value;
    }
    void run (float* l, float* r, int n)
    {
        std::array<float, 32> inL, inR, spare;
        std::copy_n (l, n, inL.data());
        std::copy_n (r, n, inR.data());
        float *in[] { inL.data(), inR.data(), spare.data(), spare.data() }, *out[] { l, r, spare.data(), spare.data(), spare.data(), spare.data() };
        spare.fill (0.0f);
        code->compute (n, in, out);
        if (code->getNumOutputs() == 1)
            std::copy_n (l, n, r);
    }
    std::unique_ptr<::dsp> code;
    std::vector<Collector::Item> items;
    float *freq = nullptr, *gain = nullptr, *gate = nullptr;
};

struct FaustEffect : Machine
{
    FaustEffect (const FaustEntry& entry, double rate) : first (entry, rate)
    {
        if (first.code->getNumInputs() <= 1 && first.code->getNumOutputs() == 1)
            second = std::make_unique<Copy> (entry, rate);
    }
    void reset() override
    {
        first.code->instanceClear();
        if (second != nullptr) second->code->instanceClear();
    }
    void set (int knob, float value) override
    {
        first.set (knob, value);
        if (second != nullptr) second->set (knob, value);
    }
    void process (float* l, float* r, int n) override
    {
        if (second == nullptr)
        {
            if (first.code->getNumInputs() == 1)
                for (int i = 0; i < n; ++i)
                    l[i] = r[i] = 0.5f * (l[i] + r[i]);
            return first.run (l, r, n);
        }
        std::array<float, 32> spare;
        std::copy_n (r, n, spare.data());
        first.run (l, r, n);
        std::copy_n (spare.data(), n, r);
        second->run (r, spare.data(), n);
    }
    std::vector<Knob> describe() override    { return first.describe(); }

    Copy first;
    std::unique_ptr<Copy> second;
};

struct FaustVoice : Voice
{
    FaustVoice (const FaustEntry& entry, double rate) : copy (entry, rate)    {}
    void reset() override                        { *copy.gate = 0.0f; copy.code->instanceClear(); }
    void set (int knob, float value) override    { copy.set (knob, value); }
    void start (float hz, float velocity) override
    {
        if (copy.freq != nullptr) *copy.freq = hz;
        if (copy.gain != nullptr) *copy.gain = velocity;
        again = *copy.gate > 0.0f;               // let it see the key come up first
        *copy.gate = again ? 0.0f : 1.0f;
    }
    void stop() override                         { *copy.gate = 0.0f; again = false; }
    void render (float* l, float* r, int n) override
    {
        copy.run (l, r, n);
        if (std::exchange (again, false))
            *copy.gate = 1.0f;
    }
    std::vector<Knob> describe() override        { return copy.describe(); }

    Copy copy;
    bool again = false;
};

} // namespace

juce::StringArray getFaustKeys()
{
    juce::StringArray keys;
    for (int i = 0; i < kNumFaustEntries; ++i)
        keys.add (kFaustEntries[i].key);
    return keys;
}

std::unique_ptr<Machine> makeFaust (const juce::String& key, double rate)
{
    static const auto places = []
    {
        std::map<juce::String, int> map;
        for (int i = 0; i < kNumFaustEntries; ++i)
            map[kFaustEntries[i].key] = i;
        return map;
    }();
    const auto found = places.find (key);
    if (found == places.end())
        return nullptr;
    const auto& entry = kFaustEntries[found->second];
    const std::unique_ptr<::dsp> look (entry.make());
    Collector ui;
    look->init ((int) rate);
    look->buildUserInterface (&ui);
    for (const auto& item : ui.items)
        if (item.label == "gate")
            return makePolyphonic ([&entry, rate] { return std::make_unique<FaustVoice> (entry, rate); }, 8, rate);
    return std::make_unique<FaustEffect> (entry, rate);
}

} // namespace root::more
