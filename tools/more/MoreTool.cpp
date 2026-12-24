// Looks at every machine in third_party and src/more, and measures it. catalogue.py makes assets/data/more-machines.json from the result.
#include "more/More.h"
#include <juce_dsp/juce_dsp.h>
#include <juce_events/juce_events.h>
#include <chrono>
#include <iostream>

using namespace root;
using namespace root::more;

namespace
{

constexpr double kRate = 48000.0;
using Stereo = std::array<std::vector<float>, 2>;

/** A guitar-like riff, a drum hit or two, and a sweep: a bit of everything an effect may care about. */
Stereo makeTest()
{
    const auto length = (size_t) (kRate * 4.0);
    Stereo s { std::vector<float> (length), std::vector<float> (length) };
    juce::Random random (5);
    const auto pluck = [&] (double at, double hz, float gain, float pan)
    {
        std::vector<float> string ((size_t) (kRate / hz));
        for (auto& v : string) v = random.nextFloat() * 2.0f - 1.0f;
        size_t p = 0;
        float last = 0.0f;
        for (size_t i = (size_t) (at * kRate); i < std::min (length, (size_t) ((at + 1.4) * kRate)); ++i)
        {
            const float out = string[p];
            string[p] = 0.4985f * (out + last);
            last = out;
            p = (p + 1) % string.size();
            s[0][i] += out * gain * (1.0f - pan);
            s[1][i] += out * gain * pan;
        }
    };
    int i = 0;
    for (const double hz : { 110.0, 164.8, 220.0, 277.2, 329.6, 440.0 })
        pluck (0.05 + 0.25 * i++, hz, 0.5f, 0.35f + 0.06f * (float) i);
    for (const double hz : { 82.4, 123.5, 164.8, 207.7 })
        pluck (1.8, hz, 0.35f, 0.5f);
    for (const double at : { 0.0, 1.0, 2.0, 3.0 })       // kick
        for (size_t n = 0; n < 9600; ++n)
        {
            const double t = (double) n / kRate;
            const auto v = (float) (0.5 * std::exp (-t * 18.0) * std::sin (juce::MathConstants<double>::twoPi * (48.0 * t + 6.0 * (1.0 - std::exp (-t * 40.0)))));
            for (auto& c : s) c[(size_t) (at * kRate) + n] += v;
        }
    for (const double at : { 0.5, 1.5, 2.5 })            // snare
        for (size_t n = 0; n < 7200; ++n)
            for (auto& c : s) c[(size_t) (at * kRate) + n] += 0.3f * std::exp (-(float) n / 1500.0f) * (random.nextFloat() * 2.0f - 1.0f);
    for (size_t n = 0; n < (size_t) (kRate * 0.6); ++n)  // sweep
    {
        const double t = (double) n / kRate;
        const auto v = (float) (0.2 * std::sin (juce::MathConstants<double>::twoPi * 60.0 * 0.6 / std::log (200.0) * (std::exp (t / 0.6 * std::log (200.0)) - 1.0)));
        for (auto& c : s) c[(size_t) (kRate * 3.2) + n] += v;
    }
    return s;
}

/** How loud each of 20 bands is in each of 16 pieces, in dB, for left and right. Two machines that sound alike look alike here. */
std::vector<float> look (const Stereo& s)
{
    constexpr int order = 11, size = 1 << order;
    juce::dsp::FFT fft (order);
    std::vector<float> result;
    for (const auto& channel : s)
    {
        const size_t piece = channel.size() / 16;
        for (size_t k = 0; k < 16; ++k)
        {
            std::array<double, 20> bands {};
            for (size_t at = k * piece; at + size <= std::min (channel.size(), (k + 1) * piece + size); at += size)
            {
                std::vector<float> data (size * 2);
                for (size_t i = 0; i < size; ++i)
                    data[i] = channel[at + i] * 0.5f * (1.0f - std::cos (juce::MathConstants<float>::twoPi * (float) i / size));
                fft.performFrequencyOnlyForwardTransform (data.data(), true);
                for (int bin = 1; bin < size / 2; ++bin)
                {
                    const double hz = bin * kRate / size;
                    const int band = juce::jlimit (0, 19, (int) (std::log2 (hz / 25.0) * 2.05));
                    bands[(size_t) band] += (double) data[(size_t) bin] * data[(size_t) bin];
                }
            }
            for (const double b : bands)
                result.push_back ((float) std::max (-40.0, 10.0 * std::log10 (b + 1.0e-9)));
        }
    }
    return result;
}

double rms (const std::vector<float>& v)
{
    double sum = 0.0;
    for (const float x : v) sum += (double) x * x;
    return std::sqrt (sum / (double) std::max<size_t> (1, v.size()));
}

juce::var numbers (const std::vector<float>& v)
{
    juce::Array<juce::var> a;
    for (const float x : v) a.add (std::round (x * 10.0f) / 10.0f);
    return a;
}

using Settings = std::map<int, float>;

/** Neutral until somebody turns something? Then finds the fewest, smallest turns that make a difference you can hear without breaking the sound. */
Settings tune (const juce::String& source, const juce::String& key, const Stereo& test, double target)
{
    const size_t length = (size_t) (kRate * 1.5) / 32 * 32;
    Stereo part { std::vector<float> (test[0].begin(), test[0].begin() + (long) length), std::vector<float> (test[1].begin(), test[1].begin() + (long) length) };
    const auto dry = look (part);
    const double dryLevel = rms (part[0]);
    const auto knobs = makeMachine (source, key, kRate)->describe();
    // 0 is the best mark; 100 and up is no good.
    const auto mark = [&] (const Settings& settings)
    {
        auto machine = makeMachine (source, key, kRate);
        for (int i = 0; i < (int) knobs.size(); ++i) machine->set (i, knobs[(size_t) i].initial);
        for (const auto& [knob, value] : settings) machine->set (knob, value);
        machine->reset();
        auto out = part;
        for (size_t at = 0; at < length; at += 32)
            machine->process (out[0].data() + at, out[1].data() + at, 32);
        const double level = std::max (rms (out[0]), rms (out[1]));
        if (! std::isfinite (level) || level < dryLevel * 0.05 || level > dryLevel * 12.0) return 1000.0;
        const auto wet = look (out);
        std::vector<float> d (dry.size());
        for (size_t i = 0; i < d.size(); ++i) d[i] = wet[i] - dry[i];
        auto sorted = d;
        std::nth_element (sorted.begin(), sorted.begin() + (long) sorted.size() / 2, sorted.end());
        double sum = 0.0;
        for (const float x : d) sum += juce::square ((double) x - sorted[sorted.size() / 2]);
        const double distance = std::sqrt (sum / (double) d.size());
        return distance < 0.8 ? 500.0 - distance * 100.0 : std::abs (distance - target);
    };
    Settings best;
    double bestMark = mark (best);
    const auto attempt = [&] (const Settings& settings) { const double m = mark (settings); if (m < bestMark - 0.01) { bestMark = m; best = settings; } };
    const auto at = [&] (int i, float part01)
    {
        const auto& k = knobs[(size_t) i];
        if (! k.choices.empty()) return std::round (part01 * (float) (k.choices.size() - 1));
        const float v = k.log ? k.low * std::pow (k.high / k.low, part01) : k.low + part01 * (k.high - k.low);
        return k.step > 0.0f ? k.low + std::round ((v - k.low) / k.step) * k.step : v;
    };
    const int count = std::min (12, (int) knobs.size());
    for (int i = 0; i < count; ++i)
        for (const float p : { 0.3f, 0.7f, 0.0f, 1.0f }) attempt ({ { i, at (i, p) } });
    if (bestMark >= 0.5 * target)
        for (const float p : { 0.35f, 0.5f, 0.65f, 0.8f, 0.2f })
        {
            Settings all;
            for (int i = 0; i < count; ++i) all[i] = at (i, p);
            attempt (all);
        }
    if (bestMark >= 0.5 * target)
    {
        const auto base = best;
        for (int i = 0; i < count; ++i)
            for (const float p : { 0.3f, 0.7f, 1.0f }) { auto two = base; two[i] = at (i, p); attempt (two); }
    }
    return best;
}

juce::var measure (const juce::String& source, const juce::String& key, const Stereo& test, const Settings& settings = {})
{
    auto* o = new juce::DynamicObject();
    juce::var result (o);
    o->setProperty ("source", source);
    o->setProperty ("key", key);
    auto machine = makeMachine (source, key, kRate);
    if (machine == nullptr)
    {
        o->setProperty ("missing", true);
        return result;
    }
    if (! settings.empty())
    {
        int i = 0;
        for (const auto& k : machine->describe()) machine->set (i++, k.initial);
        auto* set = new juce::DynamicObject();
        for (const auto& [knob, value] : settings)
        {
            machine->set (knob, value);
            set->setProperty (juce::String (knob), value);
        }
        machine->reset();
        o->setProperty ("set", set);
    }
    juce::Array<juce::var> knobs;
    int index = 0;
    for (const auto& k : machine->describe())
    {
        auto* p = new juce::DynamicObject();
        p->setProperty ("i", index);
        p->setProperty ("id", juce::String (k.id));
        p->setProperty ("name", juce::String (k.name));
        p->setProperty ("unit", juce::String (k.unit));
        p->setProperty ("initial", k.initial);
        p->setProperty ("low", k.low);
        p->setProperty ("high", k.high);
        p->setProperty ("step", k.step);
        p->setProperty ("log", k.log);
        p->setProperty ("text", juce::String (machine->text (index, k.initial)));
        juce::Array<juce::var> choices;
        for (const auto& c : k.choices) choices.add (juce::String (c));
        p->setProperty ("choices", choices);
        knobs.add (p);
        ++index;
    }
    o->setProperty ("knobs", knobs);
    o->setProperty ("latency", machine->latency());

    const auto run = [&] (const Stereo& in, bool notes)
    {
        auto out = in;
        const size_t length = in[0].size();
        for (size_t at = 0; at < length; at += DeviceProcessor::kMaxBlock)
        {
            if (notes)
            {
                const auto beat = [&] (double t) { const auto s = (size_t) (t * kRate) / DeviceProcessor::kMaxBlock * DeviceProcessor::kMaxBlock; return s == at; };
                int i = 0;
                for (const int pitch : { 48, 55, 60, 64, 72 })
                {
                    if (beat (0.35 * i))         machine->note (pitch, 0.8f);
                    if (beat (0.35 * i + 0.3))   machine->note (pitch, 0.0f);
                    ++i;
                }
                for (const int pitch : { 48, 60, 64, 67 })
                {
                    if (beat (1.9))   machine->note (pitch, 0.7f);
                    if (beat (3.0))   machine->note (pitch, 0.0f);
                }
            }
            const int n = (int) std::min<size_t> (DeviceProcessor::kMaxBlock, length - at);
            machine->process (out[0].data() + at, out[1].data() + at, n);
        }
        return out;
    };
    const Stereo silence { std::vector<float> (test[0].size()), std::vector<float> (test[0].size()) };
    const auto start = std::chrono::steady_clock::now();
    const auto out = run (test, false);
    const double took = std::chrono::duration<double> (std::chrono::steady_clock::now() - start).count();
    const auto finite = [] (const Stereo& s) { for (const auto& c : s) for (const float v : c) if (! std::isfinite (v)) return false; return true; };
    const auto peak = [] (const Stereo& s) { float p = 0.0f; for (const auto& c : s) for (const float v : c) p = std::max (p, std::abs (v)); return p; };
    o->setProperty ("load", took / 4.0);
    o->setProperty ("finite", finite (out));
    o->setProperty ("peak", peak (out));
    o->setProperty ("rms", std::max (rms (out[0]), rms (out[1])));
    o->setProperty ("look", numbers (look (out)));

    machine->reset();
    const auto quiet = run (silence, false);     // what it says with nothing going in
    o->setProperty ("hum", std::max (rms (quiet[0]), rms (quiet[1])));
    machine->reset();
    const auto again = run (test, false);        // the same again, after a reset
    double difference = 0.0;
    for (size_t i = 0; i < out[0].size(); ++i)
        difference = std::max (difference, (double) std::abs (out[0][i] - again[0][i]));
    o->setProperty ("resetDiffers", difference);
    machine->reset();
    const auto played = run (silence, true);     // and what it plays
    o->setProperty ("plays", std::max (rms (played[0]), rms (played[1])));
    if (rms (played[0]) > 1.0e-4 && rms (quiet[0]) < 1.0e-5)
    {
        o->setProperty ("playsLook", numbers (look (played)));
        o->setProperty ("playsPeak", peak (played));
        o->setProperty ("finite", finite (played));
    }
    // How late the sound comes out: a click, and where it peaks.
    machine->reset();
    Stereo click { std::vector<float> (24000), std::vector<float> (24000) };
    click[0][12000] = click[1][12000] = 0.5f;
    const auto clicked = run (click, false);
    size_t top = 0;
    for (size_t i = 12000; i < clicked[0].size(); ++i)
        if (std::abs (clicked[0][i]) > std::abs (clicked[0][top]))
            top = i;
    o->setProperty ("click", (int) top - 12000);
    return result;
}

} // namespace

int main (int argc, char** argv)
{
    const juce::ScopedJuceInitialiser_GUI init;
    const auto test = makeTest();
    if (argc == 2 && juce::String (argv[1]) == "keys")
    {
        for (const auto& source : getSources())
            for (const auto& key : source.keys())
                std::cout << source.id << " " << key << "\n";
        return 0;
    }
    if (argc == 2 && juce::String (argv[1]) == "dry")
    {
        std::cout << juce::JSON::toString (numbers (look (test)), true) << "\n";
        return 0;
    }
    if (argc == 3)
    {
        std::cout << juce::JSON::toString (measure (argv[1], argv[2], test), true) << "\n";
        return 0;
    }
    if (argc > 3)
    {
        Settings settings;
        if (juce::String (argv[3]) == "tune")
            settings = tune (argv[1], argv[2], test, argc > 4 ? juce::String (argv[4]).getDoubleValue() : 3.0);
        else
            for (int i = 3; i < argc; ++i)
            {
                const auto pair = juce::StringArray::fromTokens (argv[i], "=", "");
                settings[pair[0].getIntValue()] = pair[1].getFloatValue();
            }
        std::cout << juce::JSON::toString (measure (argv[1], argv[2], test, settings), true) << "\n";
        return 0;
    }
    std::cerr << "MoreTool keys | dry | <source> <key> [tune [how much] | knob=value ...]\n";
    return 1;
}
