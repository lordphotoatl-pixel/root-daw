#include "NoteMachines.h"
#include <RootData.h>

namespace root
{

namespace
{

/** The same "random" number for the same step every time, so a song always plays back the same way. */
float chance (std::int64_t step, int salt)
{
    auto x = (std::uint64_t) (step * 7919 + salt * 104729 + 12345) * 0x9e3779b97f4a7c15ull;
    x ^= x >> 29;
    x *= 0xbf58476d1ce4e5b9ull;
    x ^= x >> 32;
    return (float) (x & 0xffffff) / 16777216.0f;
}

enum class Trick { euclid, roll, topLoop, chordsDark, chordsHouse, chordsPop, arp, melody, swing, garage, bassSplit };
constexpr std::pair<const char*, Trick> kTricks[] = {
    { "euclidean", Trick::euclid }, { "roll", Trick::roll }, { "toploop", Trick::topLoop }, { "chords-dark", Trick::chordsDark },
    { "chords-house", Trick::chordsHouse }, { "chords-pop", Trick::chordsPop }, { "arp", Trick::arp }, { "melody", Trick::melody },
    { "swing", Trick::swing }, { "garage", Trick::garage }, { "basssplit", Trick::bassSplit } };

class NoteMachine : public DeviceProcessor
{
public:
    NoteMachine (double sampleRate, Trick t) : rate (sampleRate), trick (t) {}

    void reset() override
    {
        heldCount = queued = 0;
        lastStep = -1;
        delays = {};
        mapped.fill (-1);
        free = 0.0;
    }

    void processNotes (NoteBuffer& notes, int n, const float* v, const int* steps, const PlayContext& context) noexcept override
    {
        values = v;
        pattern = steps;
        out.count = 0;
        perStep = 60.0 / std::max (20.0, context.bpm) / 4.0 * rate;
        if (std::exchange (wasPlaying, context.playing) != context.playing)
            lastStep = -1;
        if (! context.playing && heldCount == 0)
            free = 0.0;   // so a pattern starts the moment a key goes down
        const double start = context.playing ? context.beat * 4.0 : free;   // in 16ths

        int next = 0;
        bool started = false;
        const bool grid = trick != Trick::swing && trick != Trick::garage && trick != Trick::bassSplit;
        double step = std::ceil (start - 1.0e-6);
        for (;;)
        {
            const int stepAt = grid ? std::max (0, (int) std::lround ((step - start) * perStep)) : n;
            const int noteAt = next < notes.count ? notes.events[(size_t) next].offset : n;
            if (std::min (stepAt, noteAt) >= n)
                break;
            if (noteAt <= stepAt)
            {
                const auto event = notes.events[(size_t) next++];
                const double here = start + event.offset / perStep;
                take (event, here);
                started = started || (event.velocity > 0.0f && event.pitch >= 0);
                // A chord that lands on the step, or just after it, plays that step.
                const bool chordDone = next >= notes.count || notes.events[(size_t) next].offset != event.offset;
                if (grid && chordDone && std::exchange (started, false))
                    if (const double nearest = std::round (here); std::abs (here - nearest) < 0.2 && here >= nearest - 1.0e-6)
                        fire ((std::int64_t) nearest, event.offset);
            }
            else
            {
                fire ((std::int64_t) step, stepAt);
                step += 1.0;
            }
        }
        free = context.playing ? 0.0 : start + n / perStep;

        // Send whatever is due, and keep the rest for later blocks.
        int kept = 0;
        for (int i = 0; i < queued; ++i)
        {
            auto item = queue[(size_t) i];
            if (item.offset < n)
                out.add (item);
            else
            {
                item.offset -= n;
                queue[(size_t) kept++] = item;
            }
        }
        queued = kept;
        notes = out;
    }

private:
    struct Held { int pitch; float velocity; };

    float knob (int i) const              { return values[i]; }
    int   whole (int i, int low, int high) const    { return low + juce::roundToInt (values[i] * (float) (high - low)); }

    void push (int offset, int pitch, float velocity)
    {
        if (pitch >= 0 && pitch < 128 && queued < (int) queue.size())
            queue[(size_t) queued++] = { offset, pitch, velocity };
    }
    void play (double offset, int pitch, float velocity, double steps)
    {
        if (queued + 2 > (int) queue.size())
            return;
        for (int i = 0; i < queued; ++i)   // the same pitch still sounding ends here, not halfway through this one
            if (auto& item = queue[(size_t) i]; item.pitch == pitch && item.velocity <= 0.0f && item.offset > (int) offset)
                item.offset = (int) offset;
        push ((int) offset, pitch, juce::jlimit (0.02f, 1.0f, velocity));
        push ((int) (offset + std::max (0.05, steps) * perStep), pitch, 0.0f);
    }

    void take (NoteEvent event, double here)
    {
        if (event.pitch < 0)
        {
            reset();
            out.add (event);
            return;
        }
        const auto pitch = (size_t) event.pitch;
        const bool on = event.velocity > 0.0f;
        const bool lowest = std::none_of (held.begin(), held.begin() + heldCount, [&] (const Held& h) { return h.pitch < event.pitch; });

        int kept = 0;
        for (int i = 0; i < heldCount; ++i)
            if (held[(size_t) i].pitch != event.pitch)
                held[(size_t) kept++] = held[(size_t) i];
        heldCount = kept;
        if (on && heldCount < (int) held.size())
            held[(size_t) heldCount++] = { event.pitch, event.velocity };

        switch (trick)
        {
            case Trick::swing:
            case Trick::garage:
            {
                const auto step = (std::int64_t) std::floor (here + 0.1);
                if (on)
                {
                    const bool offBeat = (step & 1) != 0, late = std::abs (here - (double) step) < 0.3;
                    if (trick == Trick::garage && step % 4 == 2 && chance (step, event.pitch) < knob (0) * 0.8f)
                    {
                        delays[pitch] = -1;   // skipped
                        return;
                    }
                    delays[pitch] = offBeat && late ? (int) (knob (trick == Trick::garage ? 1 : 0) * 0.66 * perStep) : 0;
                }
                if (delays[pitch] >= 0)
                    push (event.offset + delays[pitch], event.pitch, event.velocity);
                return;
            }
            case Trick::bassSplit:
                if (on)
                {
                    mapped[pitch] = lowest ? event.pitch - 12 : event.pitch;
                    push (event.offset, mapped[pitch], juce::jlimit (0.05f, 1.0f, event.velocity * (lowest ? 1.4f - 0.8f * knob (0) : 0.6f + 0.8f * knob (0))));
                }
                else if (mapped[pitch] >= 0)
                    push (event.offset, std::exchange (mapped[pitch], -1), 0.0f);
                return;
            case Trick::melody:
                push (event.offset, event.pitch, event.velocity);   // the counter-melody goes on top
                return;
            case Trick::euclid: case Trick::roll: case Trick::topLoop: case Trick::arp:
            case Trick::chordsDark: case Trick::chordsHouse: case Trick::chordsPop:
                return;   // the grid plays these
        }
    }

    void fire (std::int64_t step, int offset)
    {
        if (step == lastStep || heldCount == 0)
            return;
        lastStep = step;
        const int in16 = (int) (step & 15);
        const auto& last = held[(size_t) heldCount - 1];

        const auto chord = [&] (std::initializer_list<int> intervals, double length)
        {
            for (const int interval : intervals)
                play (offset, last.pitch + interval, last.velocity * 0.85f, length);
        };

        switch (trick)
        {
            case Trick::euclid:
            {
                const int size = whole (0, 5, 16), pulses = std::min (size, whole (1, 1, 16)), turn = whole (2, 0, 15);
                const int at = (int) (((step - turn) % size + size) % size);
                if ((at * pulses) % size < pulses)
                    for (int i = 0; i < heldCount; ++i)
                        play (offset, held[(size_t) i].pitch, held[(size_t) i].velocity, 0.8);
                break;
            }
            case Trick::roll:
            {
                const int repeats = whole (0, 1, 4);
                const double late = (step & 1) != 0 ? knob (1) * 0.5 * perStep : 0.0, room = perStep - late;
                for (int r = 0; r < repeats; ++r)
                    for (int i = 0; i < heldCount; ++i)
                        play (offset + late + r * room / repeats, held[(size_t) i].pitch, held[(size_t) i].velocity * (1.0f - 0.16f * (float) r), 0.8 / repeats);
                break;
            }
            case Trick::topLoop:
                if (pattern[in16] > 0)
                    for (int i = 0; i < heldCount; ++i)
                        play (offset, held[(size_t) i].pitch, held[(size_t) i].velocity * (in16 % 4 == 2 ? 1.0f : 1.0f - 0.65f * knob (0)), 0.8);
                break;
            case Trick::chordsDark:
                if (step % 8 == 0)
                {
                    if (knob (0) < 0.25f)       chord ({ 0, 3, 7 }, 3.0);
                    else if (knob (0) < 0.5f)   chord ({ 0, 3, 7, 10 }, 3.0);
                    else if (knob (0) < 0.75f)  chord ({ 0, 3, 7, 10, 14 }, 3.0);
                    else                        chord ({ 0, 3, 7, 10, 13 }, 3.0);
                }
                break;
            case Trick::chordsHouse:
                if (step % 4 == 2)
                {
                    if (knob (0) < 0.33f)       chord ({ 0, 3, 7 }, 1.2);
                    else if (knob (0) < 0.67f)  chord ({ 0, 3, 7, 10 }, 1.2);
                    else                        chord ({ 0, 3, 7, 10, 14 }, 1.2);
                }
                break;
            case Trick::chordsPop:
                if (step % 8 == 0)
                {
                    if (knob (0) < 0.33f)       chord ({ 0, 4, 7 }, 4.0);
                    else if (knob (0) < 0.67f)  chord ({ 0, 4, 7, 11 }, 4.0);
                    else                        chord ({ 0, 4, 7, 11, 14 }, 4.0);
                }
                break;
            case Trick::arp:
            {
                const int every = whole (0, 1, 4);
                if (step % every != 0)
                    break;
                std::array<int, 16> tones {};
                int count = 0;
                if (heldCount == 1)
                    for (const int interval : { 0, 3, 7, 10 })
                        tones[(size_t) count++] = last.pitch + interval;
                else
                    for (int i = 0; i < std::min (heldCount, 12); ++i)
                        tones[(size_t) count++] = held[(size_t) i].pitch;
                std::sort (tones.begin(), tones.begin() + count);
                const int octaves = 1 + juce::roundToInt (knob (1) * 2.0f);
                const auto at = (int) ((step / every) % (count * octaves));
                play (offset, tones[(size_t) (at % count)] + 12 * (at / count), last.velocity * (at == 0 ? 1.0f : 0.82f), every * (0.25 + 0.8 * knob (2)));
                break;
            }
            case Trick::melody:
                if (step % 2 == 0 && chance (step % 32, 3) < 0.45f + knob (1) * 0.5f)
                {
                    static constexpr std::array<int, 7> kMinor { 0, 2, 3, 5, 7, 8, 10 };
                    const int mutate = juce::roundToInt (knob (0) * 8.0f);
                    int degree = 4;   // walks by steps from the fifth, and starts again every two bars
                    for (int s = 0; s <= (int) (step % 32); s += 2)
                        degree = juce::jlimit (0, 9, degree + (int) std::floor (chance (s, 11 + mutate) * 3.0f) - 1);
                    play (offset, held[0].pitch + 12 + kMinor[(size_t) (degree % 7)] + 12 * (degree / 7), last.velocity * 0.7f, 0.6 + 1.6 * knob (1));
                }
                break;
            case Trick::swing: case Trick::garage: case Trick::bassSplit:
                break;
        }
    }

    const double rate;
    const Trick trick;
    const float* values = nullptr;
    const int* pattern = nullptr;
    double perStep = 6000.0, free = 0.0;
    bool wasPlaying = false;
    std::int64_t lastStep = -1;
    std::array<Held, 24> held {};
    int heldCount = 0, queued = 0;
    std::array<NoteEvent, 200> queue {};
    std::array<int, 128> delays {}, mapped = [] { std::array<int, 128> none; none.fill (-1); return none; }();
    NoteBuffer out;
};

} // namespace

DeviceInfo readMachineInfo (const juce::var& machine)
{
    static const std::pair<const char*, const char*> sections[] = { { "lab", "Lab" }, { "rap", "Rap" }, { "house", "House" }, { "pop", "Pop" } };
    DeviceInfo info;
    info.id = "kiln." + machine["id"].toString();
    info.name = machine["name"].toString();
    info.module = "kiln";
    info.kind = machine["kind"].toString() == "notes" ? DeviceKind::notes : DeviceKind::instrument;
    info.category = machine["category"].toString();
    info.blurb = machine["blurb"].toString();
    info.number = machine["num"];
    info.octave = machine["octave"];
    for (const auto& [id, name] : sections)
        if (machine["section"].toString() == id)
            info.section = name;
    for (const auto& p : *machine["params"].getArray())
    {
        DeviceParam param;
        param.id = p["id"].toString();
        param.label = p["label"].toString();
        param.initial = p["def"];
        if (p.hasProperty ("max"))
        {
            const int low = p["min"], high = p["max"];
            param.choices = high - low + 1;
            param.text = [low, high] (float v) { return juce::String (low + juce::roundToInt (v * (float) (high - low))); };
        }
        else
            param.text = [] (float v) { return juce::String (juce::roundToInt (v * 100.0f)) + "%"; };
        info.params.push_back (std::move (param));
    }
    if (const auto* steps = machine["steps"].getArray())
        for (const auto& step : *steps)
            info.steps.push_back (step);
    return info;
}

void addNoteMachines (std::vector<DeviceInfo>& list)
{
    const auto machines = juce::JSON::parse (juce::String::fromUTF8 (RootData::kilninstruments_json, RootData::kilninstruments_jsonSize));
    for (const auto& machine : *machines.getArray())
        for (const auto& [name, trick] : kTricks)
            if (machine["engine"].toString() == name)
            {
                auto info = readMachineInfo (machine);
                info.create = [t = trick] (double rate) { return std::make_unique<NoteMachine> (rate, t); };
                list.push_back (std::move (info));
            }
}

} // namespace root
