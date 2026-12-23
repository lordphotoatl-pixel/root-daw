#include "Testing.h"
#include "devices/Chords.h"
#include "devices/Tubes.h"
#include <complex>

using namespace root;

namespace
{

using Buffer = juce::AudioBuffer<float>;
using Knobs = std::initializer_list<std::pair<const char*, float>>;
constexpr double kRate = 48000.0;

struct Timed { double seconds; int pitch; float velocity; };

/** Runs a device by itself. Knobs are set in their own units: a dB knob takes dB. */
struct Bench
{
    Bench (const char* id, Knobs knobs, double sampleRate = kRate) : rate (sampleRate)
    {
        const auto* info = findDevice (id);
        CHECK (info != nullptr);
        if (info == nullptr)
            return;
        auto state = makeDeviceState (*info);
        for (const auto& [knob, value] : knobs)
        {
            const int index = info->findParam (knob);
            CHECK (index >= 0);
            if (index >= 0)
                state.values[(size_t) index] = value;
        }
        node = std::make_unique<DeviceNode> (*info, rate);
        node->apply (state);
    }
    Buffer run (Buffer audio, const std::vector<Timed>& events = {})
    {
        PlayContext context { rate, 120.0, 0.0, false, true };
        for (int at = 0; at < audio.getNumSamples(); at += 480)
        {
            const int count = juce::jmin (480, audio.getNumSamples() - at);
            NoteBuffer notes;
            for (const auto& event : events)
                if (const int time = (int) (event.seconds * rate); time >= at && time < at + count)
                    notes.add ({ time - at, event.pitch, event.velocity });
            context.beat = at / rate * 2.0;
            node->process (audio.getWritePointer (0, at), audio.getWritePointer (1, at), count, context, notes);
        }
        return audio;
    }
    Buffer play (const std::vector<Timed>& events, double seconds)
    {
        Buffer audio (2, (int) (seconds * rate));
        audio.clear();
        return run (std::move (audio), events);
    }
    const double rate;
    std::unique_ptr<DeviceNode> node;
};

double levelAt (const Buffer& audio, double hz, double from, double to, double rate = kRate)
{
    double re = 0.0, im = 0.0, weight = 0.0;
    const int first = (int) (from * rate), count = juce::jmin (audio.getNumSamples(), (int) (to * rate)) - first;
    for (int n = 0; n < count; ++n)
    {
        const double window = 0.5 - 0.5 * std::cos (2.0 * dsp::kPi * n / count), angle = 2.0 * dsp::kPi * hz * n / rate;
        re += audio.getSample (0, first + n) * window * std::cos (angle);
        im += audio.getSample (0, first + n) * window * std::sin (angle);
        weight += window;
    }
    return 20.0 * std::log10 (2.0 * std::sqrt (re * re + im * im) / weight + 1.0e-9);
}

double loud (const Buffer& audio, double from, double to)
{
    return juce::Decibels::gainToDecibels ((double) audio.getRMSLevel (0, (int) (from * kRate), (int) ((to - from) * kRate)), -140.0);
}

/** How far from the note a sound is, in cents: the shift at which it repeats best. */
double centsOff (const Buffer& audio, double hz, double from, double rate = kRate)
{
    const int start = (int) (from * rate), count = (int) juce::jmax (0.05 * rate, 12.0 * rate / hz);
    const double trips = std::max (1.0, std::floor (0.02 * hz));   // several cycles away, for a finer reading
    const auto match = [&] (double cents)
    {
        const double lag = trips * rate / (hz * std::exp2 (cents / 1200.0));
        double both = 0.0, a2 = 0.0, b2 = 0.0;
        for (int n = start; n < start + count; ++n)
        {
            const double at = n + lag, f = at - std::floor (at);
            const int i = (int) at;
            const double a = audio.getSample (0, n), b = audio.getSample (0, i) * (1.0 - f) + audio.getSample (0, i + 1) * f;
            both += a * b; a2 += a * a; b2 += b * b;
        }
        return both / std::sqrt (a2 * b2 + 1.0e-20);
    };
    double best = 0.0, most = -2.0;
    for (double c = -45.0; c <= 45.0; c += 1.0)
        if (const double m = match (c); m > most)
        {
            most = m;
            best = c;
        }
    return most > 0.5 ? best : 999.0;
}

double hzOf (int pitch)    { return 440.0 * std::exp2 ((pitch - 69) / 12.0); }

/** The tone controls of the circuit, solved from its parts at one frequency. */
double circuitGain (const dsp::ToneStack::Parts& p, double bass, double middle, double treble, double hz)
{
    using C = std::complex<double>;
    const C s (0.0, 2.0 * dsp::kPi * hz);
    enum Node { top, slope, low, mid, wiper, kNodes };
    std::array<std::array<C, kNodes + 1>, kNodes> m {};
    const auto join = [&] (int a, int b, C conductance)    // b: another node, -1 for ground, -2 for the input, which is at 1 V
    {
        m[(size_t) a][(size_t) a] += conductance;
        if (b >= 0)
        {
            m[(size_t) b][(size_t) b] += conductance;
            m[(size_t) a][(size_t) b] -= conductance;
            m[(size_t) b][(size_t) a] -= conductance;
        }
        else if (b == -2)
            m[(size_t) a][kNodes] += conductance;
    };
    const auto ohms = [] (double r) { return C (1.0 / std::max (r, 1.0e-3)); };
    join (top, -2, s * p.c1);
    join (slope, -2, ohms (p.r4));
    join (top, low, ohms (p.r1));
    join (slope, low, s * p.c2);
    join (slope, wiper, s * p.c3);
    join (low, mid, ohms (p.r2 * bass));
    join (mid, wiper, ohms (p.r3 * (1.0 - middle)));
    join (wiper, -1, ohms (p.r3 * middle));
    for (size_t i = 0; i < kNodes; ++i)
        for (size_t row = 0; row < kNodes; ++row)
            if (row != i)
            {
                const C f = m[row][i] / m[i][i];
                for (size_t k = i; k <= kNodes; ++k)
                    m[row][k] -= f * m[i][k];
            }
    const C a = m[top][kNodes] / m[top][top], b = m[low][kNodes] / m[low][low];
    return 20.0 * std::log10 (std::abs (b + treble * (a - b)) + 1.0e-12);
}

} // namespace

void testStomp()
{
    juce::ScopedNoDenormals noDenormals;
    const auto expect = [] (bool condition, const juce::String& what)
    {
        CHECK (condition);
        if (! condition)
            std::cout << "    " << what << "\n";
    };
    const auto text = [] (double x) { return juce::String (x, 2); };

    // Oversampling by itself changes nothing you can hear.
    for (const double hz : { 60.0, 1000.0, 10000.0, 18000.0 })
    {
        dsp::Oversampler over;
        over.prepare();
        auto tone = sine (hz, kRate, 0.5);
        for (int n = 0; n < tone.getNumSamples(); ++n)
            tone.setSample (0, n, over.process (tone.getSample (0, n), [] (float x) { return x; }));
        expect (near (levelAt (tone, hz, 0.1, 0.5), -6.02, 0.1), "oversampling at " + text (hz) + " Hz: " + text (levelAt (tone, hz, 0.1, 0.5)));
    }

    // An amp's tone controls do what the parts in the circuit say they do.
    {
        const dsp::ToneStack::Parts parts { 250.0e3, 1.0e6, 25.0e3, 56.0e3, 250.0e-12, 20.0e-9, 20.0e-9 };
        double worst = 0.0;
        for (const float bass : { 0.0f, 0.5f, 1.0f })
            for (const float middle : { 0.0f, 0.5f, 1.0f })
                for (const float treble : { 0.0f, 0.5f, 1.0f })
                    for (const double hz : { 60.0, 400.0, 1500.0, 5000.0 })
                    {
                        dsp::ToneStack stack;
                        stack.set (parts, bass, middle, treble, kRate * 4.0);
                        auto tone = sine (hz, kRate * 4.0, 0.25, 1.0f);
                        for (int n = 0; n < tone.getNumSamples(); ++n)
                            tone.setSample (0, n, stack.process (tone.getSample (0, n), 0));
                        const double real = circuitGain (parts, std::pow (bass, 2.2) * 0.999 + 0.001, middle, treble, hz), got = levelAt (tone, hz, 0.08, 0.25, kRate * 4.0);
                        worst = juce::jmax (worst, real > -50.0 ? std::abs (real - got) : 0.0);
                    }
        expect (worst < 0.3, "tone controls are off by " + text (worst) + " dB");
    }

    // Hard clipping a high note doesn't alias: whatever is folded back at the inner rate stays far below the note's own harmonics.
    for (const char* id : { "stomp.boost", "stomp.overdrive", "stomp.distortion", "stomp.fuzz", "stomp.amber", "stomp.thicket", "stomp.timberwolf", "stomp.loam" })
        for (const double hz : { 1318.5, 3135.9 })
        {
            const auto driven = Bench (id, {}).run (sine (hz, kRate, 0.6, 0.3f, 2));
            double own = 0.0, folded = 0.0;
            for (int k = 1; k * hz < 20000.0; ++k)
                own += std::pow (10.0, levelAt (driven, k * hz, 0.2, 0.6) / 10.0);
            for (int k = (int) (172000.0 / hz); k * hz < 212000.0; ++k)
                if (const double f = std::abs (192000.0 - k * hz); f < 20000.0 && f > 40.0 && std::abs (f / hz - std::round (f / hz)) * hz > 30.0)
                    folded += std::pow (10.0, levelAt (driven, f, 0.2, 0.6) / 10.0);
            const double difference = 10.0 * std::log10 (own / (folded + 1.0e-12));
            expect (difference > 45.0, juce::String (id) + " aliases at " + text (hz) + ": " + text (difference));
        }

    // More gain is more grit, and the controls lean the right way.
    for (const char* id : { "stomp.amber", "stomp.thicket", "stomp.timberwolf", "stomp.loam" })
    {
        const auto grit = [&] (float gain)
        {
            const auto out = Bench (id, { { "gain", gain }, { "cab", 0.0f } }).run (sine (220.0, kRate, 0.6, 0.04f, 2));
            double sum = 0.0;
            for (int k = 2; k < 8; ++k)
                sum += std::pow (10.0, levelAt (out, 220.0 * k, 0.2, 0.6) / 10.0);
            return 10.0 * std::log10 (sum) - levelAt (out, 220.0, 0.2, 0.6);
        };
        const double little = grit (0.0f), lots = grit (0.95f);
        expect (lots > little + 6.0 && lots > -32.0, juce::String (id) + " gain: " + text (little) + " to " + text (lots));
        const auto tilt = [&] (Knobs knobs, double hz) { return levelAt (Bench (id, knobs).run (sine (hz, kRate, 0.5, 0.02f, 2)), hz, 0.2, 0.5); };
        expect (tilt ({ { "gain", 0.0f }, { "treble", 1.0f } }, 3000.0) > tilt ({ { "gain", 0.0f }, { "treble", 0.0f } }, 3000.0) + 5.0, juce::String (id) + " treble");
        expect (tilt ({ { "gain", 0.0f }, { "bass", 1.0f } }, 80.0) > tilt ({ { "gain", 0.0f }, { "bass", 0.0f } }, 80.0) + 5.0, juce::String (id) + " bass");
        expect (tilt ({ { "gain", 0.0f }, { "cab", 0.0f } }, 11000.0) > tilt ({ { "gain", 0.0f } }, 11000.0) + 12.0, juce::String (id) + " speaker");
        // Mono in, mono out, and one side alone stays on its side.
        auto single = sine (300.0, kRate, 0.5, 0.2f, 2);
        single.clear (1, 0, single.getNumSamples());
        const auto left = Bench (id, {}).run (single);
        expect (left.getMagnitude (1, 0, left.getNumSamples()) < 1.0e-4f && left.getMagnitude (0, 0, left.getNumSamples()) > 0.01f, juce::String (id) + " leaks across");
    }

    // The tuner reads each string of a guitar and a bass to within a cent or two, also when A isn't 440.
    for (const int pitch : { 28, 33, 40, 45, 50, 55, 59, 64 })
    {
        Bench tuner ("stomp.tuner", {});
        const auto tone = sine (hzOf (pitch) * std::exp2 (12.0 / 1200.0), kRate, 1.5, 0.2f, 2);
        const auto out = tuner.run (tone);
        const double shown = tuner.node->getShown (0);
        expect (near (shown, pitch + 0.12, 0.025), "tuner reads " + text (shown) + " for " + juce::String (pitch));
        expect (near (out.getSample (0, 40000), tone.getSample (0, 40000), 1.0e-5), "the tuner changes the sound");
    }
    {
        Bench low ("stomp.tuner", { { "reference", 0.1f }, { "mute", 1.0f } });   // A is 432
        const auto out = low.run (sine (432.0, kRate, 1.0, 0.2f, 2));
        expect (near (low.node->getShown (0), 69.0, 0.03), "tuner at 432: " + text (low.node->getShown (0)));
        expect (out.getMagnitude (0, 24000, 24000) < 1.0e-4f, "muting while tuning");
    }

    // Pedals do what it says on them.
    {
        const auto down = Bench ("stomp.octave", { { "sub", 1.0f }, { "dry", 0.0f } }).run (sine (220.0, kRate, 1.0, 0.3f, 2));
        expect (levelAt (down, 110.0, 0.4, 1.0) > levelAt (down, 220.0, 0.4, 1.0) + 10.0, "an octave down");
        const auto up = Bench ("stomp.octave", { { "sub", 0.0f }, { "up", 1.0f }, { "dry", 0.0f } }).run (sine (220.0, kRate, 1.0, 0.3f, 2));
        expect (levelAt (up, 440.0, 0.4, 1.0) > levelAt (up, 220.0, 0.4, 1.0) + 20.0, "an octave up");
        expect (loud (Bench ("stomp.gate", {}).run (sine (100.0, kRate, 1.0, 0.002f, 2)), 0.5, 1.0) < -80.0, "the gate lets hum through");
        expect (near (loud (Bench ("stomp.gate", {}).run (sine (100.0, kRate, 1.0, 0.2f, 2)), 0.5, 1.0), -17.0, 0.2), "the gate changes what it lets through");
        const auto boosted = Bench ("stomp.eq", { { "b100", 0.5f }, { "b400", 1.0f }, { "b1600", 0.5f }, { "b3200", 0.5f } }).run (sine (400.0, kRate, 0.6, 0.05f, 2));
        expect (near (levelAt (boosted, 400.0, 0.2, 0.6), -26.0 + 12.0, 1.0), "an EQ slider: " + text (levelAt (boosted, 400.0, 0.2, 0.6)));
        const auto squeeze = [] (float level) { return loud (Bench ("stomp.squeeze", { { "sustain", 0.8f } }).run (sine (300.0, kRate, 1.0, level, 2)), 0.5, 1.0); };
        expect (squeeze (0.5f) - squeeze (0.05f) < 12.0, "the compressor evens out only to " + text (squeeze (0.5f) - squeeze (0.05f)));
        const auto swell = Bench ("stomp.tremolo", { { "sync", 0.0f }, { "depth", 1.0f } }).run (sine (1000.0, kRate, 1.0, 0.3f, 2));
        double least = 0.0, most = -200.0;
        for (double t = 0.4; t < 0.95; t += 0.01)
        {
            const double now = loud (swell, t, t + 0.01);
            least = std::min (least, now);
            most = std::max (most, now);
        }
        expect (most - least > 15.0, "the tremolo only swings " + text (most - least));
    }

    // Every tuned instrument is in tune over its whole range, at any sample rate.
    struct Range { const char* id; Knobs knobs; int low, high; };
    for (const auto& [id, knobs, low, high] : { Range { "stomp.acoustic", { { "ring", 1.0f }, { "body", 0.0f } }, 40, 88 }, Range { "stomp.acoustic", { { "type", 0.5f }, { "body", 0.0f } }, 40, 84 }, Range { "stomp.electric", {}, 40, 88 },
                                                Range { "stomp.electric", { { "mute", 0.4f }, { "pickup", 1.0f } }, 40, 64 }, Range { "stomp.bass", {}, 23, 60 }, Range { "stomp.bass", { { "style", 1.0f } }, 28, 55 },
                                                Range { "stomp.keys", { { "tremolo", 0.0f }, { "chorus", 0.0f } }, 28, 96 }, Range { "stomp.mallets", { { "type", 0.25f }, { "motor", 0.0f }, { "room", 0.0f } }, 48, 90 },
                                                Range { "stomp.organ", { { "rotary", 0.0f }, { "d16", 0.0f }, { "d513", 0.0f }, { "room", 0.0f } }, 36, 84 }, Range { "stomp.synth", { { "mix", 0.0f }, { "sub", 0.0f }, { "chorus", 0.0f } }, 28, 90 } })
        for (int pitch = low; pitch <= high; pitch += 5)
            for (const double rate : { 48000.0, 96000.0 })
            {
                const auto audio = Bench (id, knobs, rate).play ({ { 0.0, pitch, 0.6f } }, 0.75);
                const double off = centsOff (audio, hzOf (pitch), 0.25, rate);
                expect (std::abs (off) <= 5.0, juce::String (id) + " note " + juce::String (pitch) + " at " + juce::String (rate) + " is off by " + text (off));
            }

    // A chord is strummed from the lowest string up. A hand on the bridge cuts notes short.
    {
        const std::vector<Timed> chord { { 0.0, 64, 0.8f }, { 0.0, 40, 0.8f }, { 0.0, 52, 0.8f } };
        const auto slow = Bench ("stomp.electric", { { "strum", 1.0f } }).play (chord, 0.5);   // 50 ms between strings
        expect (levelAt (slow, hzOf (40), 0.0, 0.045) > levelAt (slow, hzOf (64), 0.0, 0.045) + 12.0, "the lowest string comes first");
        expect (levelAt (slow, hzOf (64), 0.15, 0.5) > -50.0, "the highest string is heard at last");
        const auto open = Bench ("stomp.electric", {}).play ({ { 0.0, 40, 0.8f } }, 1.0), muted = Bench ("stomp.electric", { { "mute", 0.8f } }).play ({ { 0.0, 40, 0.8f } }, 1.0);
        expect (loud (open, 0.6, 0.9) > loud (muted, 0.6, 0.9) + 20.0, "palm mute");
        // Notes let go before the strum reaches them still sound, but don't hang.
        const auto brief = Bench ("stomp.electric", { { "strum", 1.0f } }).play ({ { 0.0, 40, 0.8f }, { 0.0, 47, 0.8f }, { 0.0, 52, 0.8f }, { 0.02, 40, 0.0f }, { 0.02, 47, 0.0f }, { 0.02, 52, 0.0f } }, 2.0);
        expect (levelAt (brief, hzOf (52), 0.1, 0.2) > -50.0 && loud (brief, 1.8, 2.0) < -70.0, "a quick strum: " + text (loud (brief, 1.8, 2.0)));
    }

    // Drawbars add the pitches they say, and percussion sounds only on the first of joined-up notes.
    {
        const Knobs onlyOne { { "d16", 0.0f }, { "d513", 0.0f }, { "d8", 0.0f }, { "d4", 1.0f }, { "d1", 0.0f }, { "drive", 0.0f }, { "click", 0.0f }, { "rotary", 0.0f }, { "room", 0.0f } };
        const auto four = Bench ("stomp.organ", onlyOne).play ({ { 0.0, 57, 0.8f } }, 0.6);
        expect (levelAt (four, 440.0, 0.2, 0.6) > levelAt (four, 220.0, 0.2, 0.6) + 40.0, "the 4' drawbar");
        const Knobs hit { { "d16", 0.0f }, { "d513", 0.0f }, { "d8", 1.0f }, { "d4", 0.0f }, { "d1", 0.0f }, { "drive", 0.0f }, { "click", 0.0f }, { "rotary", 0.0f }, { "room", 0.0f }, { "perc", 0.5f } };
        const auto joined = Bench ("stomp.organ", hit).play ({ { 0.0, 57, 0.8f }, { 1.0, 64, 0.8f } }, 1.3);
        expect (levelAt (joined, 440.0, 0.0, 0.2) > levelAt (joined, hzOf (76), 1.0, 1.2) + 20.0, "percussion on the first note only");
    }

    // The kit: a low kick, a high hat, and closing the hats stops the open one.
    {
        Bench kit ("stomp.drums", { { "room", 0.0f } });
        const auto kick = kit.play ({ { 0.0, 36, 0.9f } }, 1.0);
        expect (levelAt (kick, 55.0, 0.05, 0.4) > levelAt (kick, 3000.0, 0.05, 0.4) + 25.0, "the kick is low");
        const auto open = Bench ("stomp.drums", { { "room", 0.0f } }).play ({ { 0.0, 46, 0.9f } }, 0.6);
        const auto shut = Bench ("stomp.drums", { { "room", 0.0f } }).play ({ { 0.0, 46, 0.9f }, { 0.1, 44, 0.3f } }, 0.6);
        expect (loud (open, 0.35, 0.5) > loud (shut, 0.35, 0.5) + 12.0, "closing the hats: " + text (loud (open, 0.35, 0.5)) + " to " + text (loud (shut, 0.35, 0.5)));
        for (int pitch = 35; pitch <= 82; ++pitch)
        {
            const auto one = Bench ("stomp.drums", {}).play ({ { 0.0, pitch, 0.9f } }, 0.3);
            expect (one.getMagnitude (0, one.getNumSamples()) > 0.08f, "drum " + juce::String (pitch) + " is only " + text (one.getMagnitude (0, one.getNumSamples())));
        }
    }

    // Each instrument says what it's played on.
    for (const auto& info : deviceCatalogue())
        if (info.module == "stomp")
            expect (info.kind == DeviceKind::instrument ? juce::StringArray { "keys", "strings", "bass", "pads" }.contains (info.surface) : (info.look == "pedal" || info.look == "amp"), info.id + " has no look");
}

void testChords()
{
    const auto shape = [] (const char* name, int key, int degree, ChordStyle style = ChordStyle::triads)
    {
        const auto chord = chordsOfKey (key, 0, style)[(size_t) degree];
        CHECK (chord.name == name);
        juce::String text;
        for (const int fret : shapeFor (chord, kGuitarStrings, style == ChordStyle::power ? 3 : 6))
            text << (fret < 0 ? juce::String ("x") : juce::String (fret));
        return text;
    };
    // The shapes everybody learns first
    for (const auto& [name, key, degree, expected] : { std::tuple ("C", 0, 0, "x32010"), std::tuple ("Dm", 0, 1, "xx0231"), std::tuple ("Em", 0, 2, "022000"), std::tuple ("F", 0, 3, "133211"), std::tuple ("G", 0, 4, "320003"),
                                                        std::tuple ("Am", 0, 5, "x02210"), std::tuple ("D", 2, 0, "xx0232"), std::tuple ("A", 2, 4, "x02220"), std::tuple ("E", 4, 0, "022100"), std::tuple ("Bm", 2, 5, "x24432") })
    {
        const auto got = shape (name, key, degree);
        CHECK (got == expected);
        if (got != expected)
            std::cout << "    " << name << " is played " << got << ", not " << expected << "\n";
    }
    CHECK (shape ("G7", 0, 4, ChordStyle::sevenths).isNotEmpty() && shape ("Cmaj7", 0, 0, ChordStyle::sevenths).isNotEmpty() && shape ("Bm7b5", 0, 6, ChordStyle::sevenths).isNotEmpty());
    CHECK (shape ("G5", 0, 4, ChordStyle::power) == "355xxx");

    // Whatever the key, every shape has the root at the bottom, all of the chord's notes and nothing else, within reach of one hand.
    for (int key = 0; key < 12; ++key)
        for (int scale = 0; scale < 5; ++scale)
            for (const auto style : { ChordStyle::triads, ChordStyle::sevenths, ChordStyle::power })
                for (const auto& chord : chordsOfKey (key, scale, style))
                {
                    const auto frets = shapeFor (chord, kGuitarStrings, style == ChordStyle::power ? 3 : 6);
                    int low = 99, high = 0;
                    bool first = true, right = true;
                    std::array<bool, 4> seen {};
                    for (size_t s = 0; s < 6; ++s)
                    {
                        if (frets[s] < 0)
                            continue;
                        const int above = ((kGuitarStrings[s] + frets[s] - chord.root) % 12 + 12) % 12;
                        right = right && (! std::exchange (first, false) || above == 0);
                        const auto found = std::find (chord.steps.begin(), chord.steps.end(), above);
                        right = right && found != chord.steps.end();
                        if (found != chord.steps.end())
                            seen[(size_t) (found - chord.steps.begin())] = true;
                        if (frets[s] > 0)
                        {
                            low = std::min (low, frets[s]);
                            high = std::max (high, frets[s]);
                        }
                    }
                    for (size_t i = 0; i < 4; ++i)
                        right = right && (chord.steps[i] < 0 || seen[i]);
                    CHECK (right && ! first && high - low <= 3);
                }
}
