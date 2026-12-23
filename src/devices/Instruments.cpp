#include "Instruments.h"
#include "NoteMachines.h"
#include <RootData.h>

namespace root
{

using namespace dsp;

namespace
{

enum class Wave { sine, triangle, saw, square };

struct Osc { Wave wave = Wave::sine; float ratio = 1.0f, cents = 0.0f, level = 1.0f, pan = 0.0f; };

/** Everything that shapes a voice. Each kind of instrument fills one in from its knobs. */
struct Patch
{
    std::array<Osc, 7> oscs {};
    int count = 0;
    void add (Wave wave, float ratio, float amount, float cents = 0.0f, float pan = 0.0f)
    {
        if (count < (int) oscs.size())
            oscs[(size_t) count++] = { wave, ratio, cents, amount, pan };
    }

    float fmRatio = 1.0f, fmIndex = 0.0f, fmDecay = 0.3f, fmFloor = 0.0f;      // sine modulator on the first oscillator
    float noise = 0.0f, noiseDecay = 0.1f, noiseCut = 1000.0f;                 // noiseDecay 0: lasts as long as the note
    float pitchFrom = 1.0f, pitchTo = 1.0f, pitchTime = 0.03f;
    int   filter = 1;                                                          // 0 none, 1 lowpass, 2 highpass
    float cutoff = 18000.0f, sweep = 1.0f, sweepTime = 0.1f, q = 0.7f, track = 0.0f;   // sweep: how far above the cutoff a note starts
    float attack = 0.002f, decay = 0.5f, sustain = 0.0f, release = 0.05f;
    bool  oneShot = false, backwards = false;
    float drive = 0.0f, vibratoRate = 5.0f, vibrato = 0.0f, tremoloRate = 4.5f, tremolo = 0.0f, drift = 0.0f;
    bool  mono = false;
    float glide = 0.0f, vowel = -1.0f;
    int   flams = 1;
    float flamGap = 0.01f, level = 0.3f, accent = 0.0f;
};

struct Knobs
{
    std::vector<juce::String> ids;
    /** The value of the first of these that the instrument has. */
    int find (std::initializer_list<const char*> names) const
    {
        for (const char* name : names)
            for (size_t i = 0; i < ids.size(); ++i)
                if (ids[i] == name)
                    return (int) i;
        return -1;
    }
};

struct SawStack { float cents, pan; };
constexpr std::array<SawStack, 7> kStack {{ { 0.0f, 0.0f }, { -0.37f, -0.45f }, { 0.41f, 0.45f }, { -0.71f, 0.75f }, { 0.67f, -0.75f }, { -1.0f, -0.95f }, { 1.0f, 0.95f } }};

void addStack (Patch& p, float cents, int size)
{
    for (int i = 0; i < size; ++i)
        p.add (Wave::saw, 1.0f, i == 0 ? 0.42f : 0.3f, kStack[(size_t) i].cents * cents, kStack[(size_t) i].pan);
}

/** d: the Decay knob, a/b/c: the instrument's other main knobs in the order named beside each kind. */
using Maker = void (*) (Patch&, float d, float a, float b, float c);
struct Kind { const char* name; std::array<const char*, 3> knobs; Maker make; float level; int stepPitch; };

const Kind kKinds[] = {
    { "kick", { "punch", "click", "drive" }, [] (Patch& p, float d, float punch, float click, float drive)
    {
        p.add (Wave::sine, 1.0f, 1.0f);
        p.pitchFrom = 3.0f + punch * 5.0f;
        p.pitchTime = 0.012f + punch * 0.012f;
        p.noise = click * 0.5f;
        p.noiseDecay = 0.006f;
        p.noiseCut = 1800.0f;
        p.filter = 0;
        p.attack = 0.0005f;
        p.decay = 0.15f + d * 0.9f;
        p.oneShot = true;
        p.drive = drive;
    }, 0.75f, 36 },
    { "808", { "punch", "tone", "drive" }, [] (Patch& p, float d, float punch, float tone, float drive)
    {
        p.add (Wave::sine, 1.0f, 1.0f);
        p.add (Wave::triangle, 2.0f, tone * 0.3f);
        p.pitchFrom = 1.0f + punch * 4.0f;
        p.pitchTime = 0.014f + punch * 0.016f;
        p.cutoff = 250.0f + tone * tone * 6000.0f;
        p.track = 0.5f;
        p.attack = 0.001f;
        p.decay = 0.4f + d * d * 4.5f;
        p.release = 0.12f;
        p.mono = true;
        p.glide = 0.07f;
        p.drive = drive;
    }, 0.6f, 36 },
    { "glide", { "cut", "grit", "" }, [] (Patch& p, float d, float cut, float grit, float)
    {
        p.add (Wave::saw, 1.0f, 0.7f);
        p.add (Wave::sine, 1.0f, 0.55f);
        p.cutoff = 90.0f + cut * cut * 2600.0f;
        p.sweep = 4.0f;
        p.sweepTime = 0.05f + d * 0.25f;
        p.q = 1.6f;
        p.track = 0.5f;
        p.decay = 0.12f + d * d * 4.0f;
        p.sustain = d > 0.45f ? 0.6f : 0.12f;
        p.release = 0.05f;
        p.mono = true;
        p.glide = 0.03f + d * 0.1f;
        p.drive = grit;
    }, 0.45f, 33 },
    { "acid", { "cut", "res", "grit" }, [] (Patch& p, float d, float cut, float res, float grit)
    {
        p.add (Wave::saw, 1.0f, 0.9f);
        p.cutoff = 70.0f * std::pow (30.0f, cut);
        p.sweep = 5.0f;
        p.sweepTime = 0.05f + d * 0.4f;
        p.q = 1.0f + res * res * 16.0f;
        p.track = 0.3f;
        p.decay = 0.9f;
        p.sustain = 0.35f;
        p.release = 0.03f;
        p.mono = true;
        p.glide = 0.06f;
        p.drive = 0.15f + grit * 0.85f;
        p.accent = 1.0f;
    }, 0.4f, 33 },
    { "bell", { "ratio", "index", "" }, [] (Patch& p, float d, float ratio, float index, float)
    {
        p.add (Wave::sine, 1.0f, 0.8f, 0.0f, -0.15f);
        p.add (Wave::sine, 2.76f, 0.12f, 0.0f, 0.4f);
        p.fmRatio = 1.4f + ratio * 3.2f;
        p.fmIndex = 0.4f + index * 3.4f;
        p.fmDecay = 0.15f + d * 1.2f;
        p.filter = 2;
        p.cutoff = 160.0f;
        p.decay = 0.5f + d * 4.0f;
        p.release = 0.5f + d;
    }, 0.36f, 72 },
    { "supersaw", { "detune", "cut", "" }, [] (Patch& p, float d, float detune, float cut, float)
    {
        addStack (p, 4.0f + detune * detune * 60.0f, 7);
        p.cutoff = 300.0f * std::pow (50.0f, cut);
        p.sweep = 1.6f;
        p.sweepTime = 0.25f;
        p.track = 0.4f;
        p.attack = 0.004f;
        p.decay = 0.8f;
        p.sustain = 0.75f;
        p.release = 0.04f + d * d * 2.5f;
        p.drift = 3.0f;
    }, 0.24f, 60 },
    { "brass", { "detune", "bite", "drive" }, [] (Patch& p, float d, float detune, float bite, float drive)
    {
        addStack (p, 4.0f + detune * 26.0f, 5);
        p.pitchFrom = 0.93f;
        p.pitchTime = 0.03f;
        p.cutoff = 1200.0f + bite * 5000.0f;
        p.sweep = 0.2f;                      // opens up as the note starts
        p.sweepTime = 0.03f;
        p.q = 1.0f;
        p.attack = 0.008f;
        p.decay = 0.25f + d * 2.0f;
        p.sustain = 0.45f;
        p.release = 0.09f;
        p.drive = drive * 0.8f;
    }, 0.26f, 60 },
    { "organ", { "draw", "cut", "" }, [] (Patch& p, float d, float draw, float cut, float)
    {
        p.add (Wave::sine, 1.0f, 0.62f);
        p.add (Wave::sine, 2.0f, 0.34f);
        p.add (Wave::sine, 3.0f, 0.3f * draw);
        p.add (Wave::sine, 4.0f, 0.16f);
        p.add (Wave::sine, 6.0f, 0.12f * draw);
        p.add (Wave::square, 1.0f, 0.12f);
        p.noise = 0.12f;
        p.noiseDecay = 0.004f;
        p.noiseCut = 1500.0f;
        p.cutoff = 300.0f * std::pow (30.0f, cut);
        p.sweep = 3.0f;
        p.sweepTime = 0.03f + d * 0.2f;
        p.attack = 0.001f;
        p.decay = 0.1f + d;
        p.sustain = 0.55f;
        p.release = 0.03f;
        p.drive = 0.15f;
    }, 0.42f, 36 },
    { "pluck", { "cut", "", "" }, [] (Patch& p, float d, float cut, float, float)
    {
        p.add (Wave::triangle, 1.0f, 0.8f);
        p.add (Wave::saw, 1.0f, 0.18f, 6.0f, 0.3f);
        p.add (Wave::sine, 4.0f, 0.12f, 0.0f, -0.3f);
        p.cutoff = 500.0f;
        p.sweep = 2.0f + cut * 22.0f;
        p.sweepTime = 0.04f + d * 0.3f;
        p.q = 1.1f;
        p.track = 0.6f;
        p.attack = 0.001f;
        p.decay = 0.2f + d * 2.2f;
        p.release = 0.12f + d * 0.5f;
    }, 0.42f, 60 },
    { "flute", { "breath", "cut", "" }, [] (Patch& p, float d, float breath, float cut, float)
    {
        p.add (Wave::triangle, 1.0f, 0.7f);
        p.add (Wave::sine, 2.0f, 0.12f);
        p.noise = breath * 0.22f;
        p.noiseDecay = 0.0f;
        p.noiseCut = 1600.0f;
        p.cutoff = 700.0f + cut * 5000.0f;
        p.pitchFrom = 0.985f;
        p.pitchTime = 0.04f;
        p.attack = 0.035f;
        p.decay = 1.0f;
        p.sustain = 0.85f;
        p.release = 0.05f + d * 0.8f;
        p.vibrato = 0.0045f;
        p.mono = true;
        p.glide = 0.03f;
    }, 0.36f, 72 },
    { "clap", { "flam", "", "" }, [] (Patch& p, float d, float flam, float, float)
    {
        p.noise = 1.0f;
        p.noiseDecay = 0.035f + d * 0.22f;
        p.noiseCut = 900.0f;
        p.flams = 4;
        p.flamGap = 0.004f + flam * 0.014f;
        p.filter = 1;
        p.cutoff = 7500.0f;
        p.attack = 0.0005f;
        p.decay = 4.0f;
        p.oneShot = true;
    }, 0.62f, 60 },
    { "snap", { "flam", "", "" }, [] (Patch& p, float d, float flam, float, float)
    {
        p.add (Wave::sine, 4.0f, 0.35f);
        p.pitchFrom = 1.8f;
        p.pitchTime = 0.006f;
        p.noise = 0.8f;
        p.noiseDecay = 0.012f + d * 0.1f;
        p.noiseCut = 1900.0f;
        p.flams = 3;
        p.flamGap = 0.002f + flam * 0.012f;
        p.filter = 0;
        p.attack = 0.0005f;
        p.decay = 0.05f + d * 0.25f;
        p.oneShot = true;
    }, 0.6f, 60 },
    { "perc", { "snap", "grit", "" }, [] (Patch& p, float d, float snap, float grit, float)
    {
        p.add (Wave::sine, 1.0f, 0.8f);
        p.add (Wave::triangle, 1.503f, 0.25f);
        p.pitchFrom = 1.0f + snap * 1.6f;
        p.pitchTime = 0.014f;
        p.noise = snap * 0.45f;
        p.noiseDecay = 0.02f + d * 0.08f;
        p.noiseCut = 1400.0f;
        p.filter = 0;
        p.attack = 0.0005f;
        p.decay = 0.08f + d * 0.9f;
        p.oneShot = true;
        p.drive = grit * 0.8f;
    }, 0.55f, 60 },
    { "siren", { "rate", "depth", "" }, [] (Patch& p, float d, float rate, float depth, float)
    {
        p.add (Wave::square, 1.0f, 0.6f);
        p.cutoff = 3800.0f;
        p.vibratoRate = 0.5f * std::pow (24.0f, rate);
        p.vibrato = 0.04f + depth * 0.4f;
        p.attack = 0.01f;
        p.decay = 1.0f;
        p.sustain = 1.0f;
        p.release = 0.05f + d * 1.2f;
        p.mono = true;
        p.glide = 0.08f;
    }, 0.3f, 60 },
    { "drop", { "drop", "grit", "" }, [] (Patch& p, float d, float fall, float grit, float)
    {
        p.add (Wave::sine, 1.0f, 1.0f);
        p.add (Wave::saw, 1.0f, grit * 0.35f);
        p.pitchFrom = 2.0f + fall * 5.0f;
        p.pitchTo = 0.6f;
        p.pitchTime = 0.12f + d * 0.8f;
        p.cutoff = 1200.0f;
        p.noise = 0.35f;
        p.noiseDecay = 0.03f;
        p.noiseCut = 150.0f;
        p.decay = 1.2f + d * 5.0f;
        p.oneShot = true;
        p.drive = grit;
    }, 0.55f, 36 },
    { "riser", { "cut", "", "" }, [] (Patch& p, float d, float bright, float, float)
    {
        addStack (p, 22.0f, 5);
        const float length = 1.0f + d * 7.0f;
        p.pitchTo = 4.0f;
        p.pitchTime = length * 0.8f;
        p.noise = 0.35f;
        p.noiseDecay = 0.0f;
        p.noiseCut = 900.0f;
        p.cutoff = 1500.0f + bright * 9000.0f;
        p.sweep = 0.12f;
        p.sweepTime = length * 0.6f;
        p.q = 1.4f;
        p.attack = length;
        p.decay = 1.0f;
        p.sustain = 1.0f;
        p.release = 0.15f;
    }, 0.3f, 60 },
    { "choir", { "vowel", "dark", "swell" }, [] (Patch& p, float, float vowel, float dark, float swell)
    {
        addStack (p, 17.0f, 7);
        p.vowel = vowel;
        p.cutoff = 9000.0f * std::pow (0.12f, dark);
        p.attack = 0.04f + swell * 1.4f;
        p.decay = 1.0f;
        p.sustain = 0.95f;
        p.release = 0.4f + swell * 1.2f;
        p.vibrato = 0.004f;
        p.drift = 6.0f;
    }, 0.42f, 60 },
    { "strings", { "swell", "brightness", "vib" }, [] (Patch& p, float, float swell, float bright, float vibrato)
    {
        addStack (p, 13.0f, 7);
        p.cutoff = 700.0f * std::pow (14.0f, bright);
        p.track = 0.3f;
        p.attack = 0.04f + swell * 1.6f;
        p.decay = 1.0f;
        p.sustain = 0.95f;
        p.release = 0.3f + swell;
        p.vibrato = vibrato * 0.01f;
        p.drift = 5.0f;
    }, 0.26f, 60 },
    { "rhodes", { "bark", "drive", "" }, [] (Patch& p, float d, float bark, float drive, float)
    {
        p.add (Wave::sine, 1.0f, 0.75f);
        p.add (Wave::sine, 2.0f, 0.1f);
        p.add (Wave::sine, 14.02f, 0.025f);
        p.fmRatio = 1.0f;
        p.fmIndex = 0.35f + bark * 2.4f;
        p.fmDecay = 0.35f;
        p.fmFloor = 0.25f;
        p.cutoff = 6500.0f;
        p.noise = 0.05f;
        p.noiseDecay = 0.005f;
        p.noiseCut = 700.0f;
        p.decay = 1.0f + d * 6.0f;
        p.release = 0.08f + d * 0.5f;
        p.tremolo = 0.16f;
        p.drive = drive;
    }, 0.42f, 60 },
    { "keys", { "brightness", "", "" }, [] (Patch& p, float d, float bright, float, float)
    {
        const float tilt = 1.7f - bright * 0.9f;
        for (int k = 1; k <= 7; ++k)   // stretched partials, like a stiff string
            p.add (Wave::sine, (float) k * std::sqrt (1.0f + 0.0007f * (float) (k * k)), 0.7f / std::pow ((float) k, tilt), 0.0f, k % 2 == 0 ? 0.35f : -0.2f);
        p.noise = 0.18f;
        p.noiseDecay = 0.007f;
        p.noiseCut = 500.0f;
        p.cutoff = 900.0f + bright * 3000.0f;
        p.sweep = 4.0f;
        p.sweepTime = 0.25f;
        p.track = 0.5f;
        p.attack = 0.001f;
        p.decay = 0.4f + d * 5.0f;
        p.release = 0.07f + d * 0.3f;
    }, 0.36f, 60 },
    { "reverse", { "swell", "tone", "" }, [] (Patch& p, float d, float swell, float tone, float)
    {
        for (int k = 1; k <= 6; ++k)
            p.add (Wave::sine, (float) k * std::sqrt (1.0f + 0.0007f * (float) (k * k)), 0.7f / std::pow ((float) k, 1.3f), 0.0f, k % 2 == 0 ? 0.4f : -0.3f);
        p.cutoff = 900.0f * std::pow (9.0f, tone);
        p.backwards = true;
        p.attack = 0.2f + (0.4f * d + 0.6f * swell) * 2.4f;
        p.release = 0.03f;
    }, 0.4f, 60 },
};

//==============================================================================
/** Sawtooth and square edges smoothed so they don't alias. */
inline float edge (float phase, float step)
{
    if (phase < step)          { phase /= step; return phase + phase - phase * phase - 1.0f; }
    if (phase > 1.0f - step)   { phase = (phase - 1.0f) / step; return phase * phase + phase + phase + 1.0f; }
    return 0.0f;
}

inline float oscillate (Wave wave, float phase, float step)
{
    switch (wave)
    {
        case Wave::sine:      return std::sin (phase * 6.2831853f);
        case Wave::triangle:  return 1.0f - 4.0f * std::abs (phase - 0.5f);
        case Wave::saw:       return 2.0f * phase - 1.0f - edge (phase, step);
        case Wave::square:
        {
            const float half = phase < 0.5f ? phase + 0.5f : phase - 0.5f;
            return (phase < 0.5f ? 1.0f : -1.0f) + edge (phase, step) - edge (half, step);
        }
    }
    return 0.0f;
}

/** State-variable filter: stays well behaved while its cutoff moves quickly. */
struct Svf
{
    float a1 = 0.0f, a2 = 0.0f, a3 = 0.0f, k = 1.0f;
    float s1[2] {}, s2[2] {};

    void set (float hz, float q, float rate)
    {
        const float g = std::tan (3.14159265f * std::clamp (hz, 20.0f, rate * 0.45f) / rate);
        k = 1.0f / q;
        a1 = 1.0f / (1.0f + g * (g + k));
        a2 = g * a1;
        a3 = g * a2;
    }
    float process (float x, int ch, bool highpass)
    {
        const float v3 = x - s2[ch], v1 = a1 * s1[ch] + a2 * v3, v2 = s2[ch] + a2 * s1[ch] + a3 * v3;
        s1[ch] = 2.0f * v1 - s1[ch];
        s2[ch] = 2.0f * v2 - s2[ch];
        return highpass ? x - k * v1 - v2 : v2;
    }
    void reset()    { s1[0] = s1[1] = s2[0] = s2[1] = 0.0f; }
};

struct Voice
{
    int pitch = -1;
    float velocity = 0.0f, frequency = 440.0f, target = 440.0f;
    bool active = false, held = false, attacking = false;
    float amp = 0.0f, pitchEnv = 1.0f, sweepEnv = 1.0f, fmEnv = 1.0f, noiseEnv = 0.0f, accent = 0.0f;
    int flamsLeft = 0, flamTimer = 0;
    std::uint32_t age = 0;
    std::array<float, 7> phases {};
    float fmPhase = 0.0f, driftPhase = 0.0f, driftRate = 0.3f;
    Svf filter;
    float noiseState[2] {};
};

class KilnInstrument : public DeviceProcessor
{
public:
    KilnInstrument (double sampleRate, const Kind& k, const Knobs& knobs, float trim)
        : rate ((float) sampleRate), kind (k), level (k.level * juce::Decibels::decibelsToGain (trim)), decayKnob (knobs.find ({ "decay" })), stepPitch (k.stepPitch)
    {
        for (size_t i = 0; i < 3; ++i)
            others[i] = juce::String (kind.knobs[i]).isNotEmpty() ? knobs.find ({ kind.knobs[i] }) : -1;
        gain.prepare (0.02, sampleRate);
    }

    void reset() override
    {
        voices = {};
        heldCount = 0;
        stepNote = false;
        for (auto& f : formants)
            f.reset();
        shaper.reset();
    }

    void note (int pitch, float velocity) noexcept override
    {
        if (pitch < 0)
        {
            heldCount = 0;
            for (auto& voice : voices)
                voice.held = false;
            return;
        }
        if (velocity > 0.0f)
        {
            stepPitch = pitch;
            start (pitch, velocity, 0.0f);
        }
        else
            release (pitch);
    }

    void process (float* left, float* right, int n, const float* values, const int* steps, const PlayContext& context) noexcept override
    {
        const auto value = [&] (int index) { return index >= 0 ? values[index] : 0.0f; };
        patch = {};
        kind.make (patch, decayKnob >= 0 ? values[decayKnob] : 0.4f, value (others[0]), value (others[1]), value (others[2]));

        // The machine's own step row, started on the sample each step falls on
        const bool stepping = context.playing && ! context.trackHasNotes;
        int done = 0;
        while (done < n)
        {
            int count = n - done;
            if (stepping)
            {
                const double perSample = context.bpm / 60.0 / context.rate, now = (context.beat + done * perSample) * 4.0 + 1.0e-7;
                const auto step = (std::int64_t) std::floor (now);
                if (step != lastStep)
                {
                    lastStep = step;
                    if (std::exchange (stepNote, false))
                        release (steppedPitch);
                    if (const int on = steps[(size_t) (step & 15)]; on > 0)
                    {
                        stepNote = true;
                        steppedPitch = stepPitch;
                        start (stepPitch, on > 1 ? 1.0f : 0.78f, on > 1 ? 1.0f : 0.0f);
                    }
                }
                count = std::clamp ((int) std::ceil (((double) step + 1.0 - now) / (perSample * 4.0)), 1, count);
            }
            else
            {
                lastStep = -1;
                if (std::exchange (stepNote, false))
                    release (steppedPitch);
            }
            for (auto& voice : voices)
                if (voice.active)
                    render (voice, left + done, right + done, count);
            done += count;
        }

        finish (left, right, n);
    }

private:
    void start (int pitch, float velocity, float accent)
    {
        const float hz = 440.0f * std::pow (2.0f, (float) (pitch - 69) / 12.0f);
        if (patch.mono)
        {
            remove (pitch);
            if (heldCount < (int) heldNotes.size())
                heldNotes[(size_t) heldCount++] = pitch;
            auto& voice = voices[0];
            if (voice.active && voice.held)   // overlapping notes slide
            {
                voice.pitch = pitch;
                voice.target = hz;
                return;
            }
            begin (voice, pitch, hz, velocity, accent);
            return;
        }

        Voice* chosen = nullptr;
        for (auto& voice : voices)
            if (voice.active && voice.pitch == pitch && voice.held)
                chosen = &voice;
        for (auto& voice : voices)
            if (chosen == nullptr && ! voice.active)
                chosen = &voice;
        if (chosen == nullptr)   // take the quietest one that's been let go, or else the oldest
            chosen = &*std::min_element (voices.begin(), voices.end(), [] (const Voice& a, const Voice& b)
                     { return a.held != b.held ? ! a.held : a.held ? a.age < b.age : a.amp < b.amp; });
        begin (*chosen, pitch, hz, velocity, accent);
    }

    void begin (Voice& voice, int pitch, float hz, float velocity, float accent)
    {
        const float before = voice.active ? voice.amp : 0.0f;
        if (! voice.active)
        {
            voice.filter.reset();
            for (size_t i = 0; i < voice.phases.size(); ++i)   // stacked oscillators start apart, single ones at zero
                voice.phases[i] = patch.count > 4 && patch.oscs[0].wave == Wave::saw ? random.next() : 0.0f;
            voice.fmPhase = 0.0f;
        }
        voice.pitch = pitch;
        voice.velocity = 0.25f + 0.75f * velocity;
        voice.frequency = voice.target = hz;
        voice.active = voice.held = voice.attacking = true;
        voice.amp = patch.backwards ? 0.0f : before;
        voice.pitchEnv = voice.sweepEnv = voice.fmEnv = 1.0f;
        voice.noiseEnv = 1.0f;
        voice.flamsLeft = patch.flams - 1;
        voice.flamTimer = 0;
        voice.accent = accent;
        voice.age = ++clock;
        voice.driftPhase = random.next();
        voice.driftRate = 0.2f + 0.5f * random.next();
    }

    void remove (int pitch)
    {
        int kept = 0;
        for (int i = 0; i < heldCount; ++i)
            if (heldNotes[(size_t) i] != pitch)
                heldNotes[(size_t) kept++] = heldNotes[(size_t) i];
        heldCount = kept;
    }

    void release (int pitch)
    {
        if (patch.mono)
        {
            remove (pitch);
            auto& voice = voices[0];
            if (heldCount == 0)
                voice.held = false;
            else if (voice.pitch == pitch)   // back to the key that's still down
            {
                voice.pitch = heldNotes[(size_t) heldCount - 1];
                voice.target = 440.0f * std::pow (2.0f, (float) (voice.pitch - 69) / 12.0f);
            }
            return;
        }
        for (auto& voice : voices)
            if (voice.pitch == pitch)
                voice.held = false;
    }

    void render (Voice& v, float* left, float* right, int n)
    {
        const auto& p = patch;
        const auto fall = [this] (float seconds) { return std::exp (-1.0f / (std::max (0.0005f, seconds) * rate)); };
        const float pitchFall = fall (p.pitchTime), sweepFall = fall (p.sweepTime), fmFall = fall (p.fmDecay);
        const float noiseFall = p.noiseDecay > 0.0f ? fall (p.noiseDecay) : 1.0f;
        const float attackStep = 1.0f / (p.attack * rate), decayFall = fall (p.decay * 0.33f), releaseFall = fall (p.release * 0.4f);
        const float glide = p.glide > 0.0f ? 1.0f - fall (p.glide * 0.4f) : 1.0f;
        const float noiseAmount = 1.0f - std::exp (-6.2831853f * std::min (p.noiseCut, rate * 0.4f) / rate);
        const bool stays = p.sustain > 0.0f;

        v.driftPhase += v.driftRate * (float) n / rate;
        const float wander = p.drift > 0.0f ? std::pow (2.0f, std::sin (v.driftPhase * 6.2831853f) * p.drift / 1200.0f) : 1.0f;
        const float vibrato = p.vibrato > 0.0f ? 1.0f + p.vibrato * lfo (p.vibratoRate) : 1.0f;

        std::array<float, 7> ratios, gainL, gainR;
        for (int i = 0; i < p.count; ++i)
        {
            const auto& o = p.oscs[(size_t) i];
            ratios[(size_t) i] = o.ratio * std::pow (2.0f, o.cents / 1200.0f) * wander * vibrato / rate;
            gainL[(size_t) i] = o.level * std::min (1.0f, 1.0f - o.pan);
            gainR[(size_t) i] = o.level * std::min (1.0f, 1.0f + o.pan);
        }

        if (p.filter > 0)
        {
            const float boost = v.accent > 0.0f && p.accent > 0.0f ? 1.8f : 1.0f;
            const float sweep = 1.0f + (p.sweep * (p.sweep > 1.0f ? 0.4f + 0.6f * v.velocity : 1.0f) - 1.0f) * v.sweepEnv;
            const float follow = p.track > 0.0f ? std::pow (v.frequency / 261.6f, p.track) : 1.0f;
            v.filter.set (p.cutoff * sweep * follow * boost, p.q * (boost > 1.0f ? 1.25f : 1.0f), rate);
        }

        for (int s = 0; s < n; ++s)
        {
            v.frequency += glide * (v.target - v.frequency);
            v.pitchEnv *= pitchFall;
            v.sweepEnv *= sweepFall;
            v.fmEnv *= fmFall;
            const float hz = v.frequency * (p.pitchTo + (p.pitchFrom - p.pitchTo) * v.pitchEnv);

            // Loudness over time
            if (p.backwards)
            {
                if (v.held && v.attacking)
                {
                    v.amp += attackStep;
                    if (v.amp >= 1.0f)
                        v.attacking = false;
                }
                else
                    v.amp *= releaseFall;
            }
            else if (v.attacking && (v.held || p.oneShot))
            {
                v.amp += attackStep * (1.05f - v.amp * 0.5f) * 1.4f;
                if (v.amp >= 1.0f)
                {
                    v.amp = 1.0f;
                    v.attacking = false;
                }
            }
            else if (v.held || p.oneShot)
                v.amp = p.sustain + (v.amp - p.sustain) * decayFall;
            else
                v.amp *= releaseFall;

            float l = 0.0f, r = 0.0f, bend = 0.0f;
            if (p.fmIndex > 0.0f)
            {
                v.fmPhase += hz * p.fmRatio / rate;
                v.fmPhase -= std::floor (v.fmPhase);
                bend = std::sin (v.fmPhase * 6.2831853f) * p.fmIndex * (p.fmFloor + (1.0f - p.fmFloor) * v.fmEnv) * v.velocity * 0.15915494f;
            }
            for (int i = 0; i < p.count; ++i)
            {
                auto& phase = v.phases[(size_t) i];
                const float step = std::min (0.45f, hz * ratios[(size_t) i]);
                phase += step;
                phase -= std::floor (phase);
                if (step >= 0.45f)
                    continue;   // too high to play
                float at = phase;
                if (i == 0 && std::abs (bend) > 0.0f)
                    at -= std::floor (at + bend) - bend;
                const float x = oscillate (p.oscs[(size_t) i].wave, at, step);
                l += x * gainL[(size_t) i];
                r += x * gainR[(size_t) i];
            }
            if (p.noise > 0.0f)
            {
                if (v.flamsLeft > 0 && ++v.flamTimer >= (int) (p.flamGap * rate))
                {
                    v.flamTimer = 0;
                    --v.flamsLeft;
                    v.noiseEnv = 1.0f;
                }
                v.noiseEnv *= v.flamsLeft > 0 ? std::min (noiseFall, 1.0f - 1.0f / (0.004f * rate)) : noiseFall;
                for (int ch = 0; ch < 2; ++ch)
                {
                    const float white = random.bipolar();
                    v.noiseState[ch] += noiseAmount * (white - v.noiseState[ch]);
                    (ch == 0 ? l : r) += (white - v.noiseState[ch]) * v.noiseEnv * p.noise;
                }
            }
            if (p.filter > 0)
            {
                l = v.filter.process (l, 0, p.filter == 2);
                r = v.filter.process (r, 1, p.filter == 2);
            }
            const float loud = (p.backwards && v.attacking ? v.amp * v.amp * v.amp : v.amp) * v.velocity;
            left[s]  += l * loud;
            right[s] += r * loud;
        }

        const bool finished = v.amp < 1.0e-4f && ! v.attacking;
        if (finished || (! stays && ! v.attacking && p.count == 0 && v.flamsLeft == 0 && v.noiseEnv < 1.0e-4f) || (! v.held && ! p.oneShot && v.amp < 1.0e-4f))
            v.active = false;
    }

    float lfo (float hz) const    { return (float) std::sin (time * hz * 2.0 * kPi); }

    void finish (float* left, float* right, int n)
    {
        time += n / (double) rate;
        if (time > 3600.0)
            time -= 3600.0;

        if (patch.vowel >= 0.0f)
        {
            for (int k = 0; k < 4; ++k)
                formants[(size_t) k].set (FilterType::bandpass, vowelFormant (patch.vowel, k), 6.0 + k * 1.5, 0.0, rate);
            for (int i = 0; i < n; ++i)
                for (int ch = 0; ch < 2; ++ch)
                {
                    float& x = ch == 0 ? left[i] : right[i];
                    float sum = x * 0.12f;
                    for (int k = 0; k < 4; ++k)
                        sum += formants[(size_t) k].process (x, ch) * (k == 0 ? 1.4f : k == 1 ? 1.2f : 0.7f);
                    x = sum;
                }
        }

        const float amount = patch.drive;
        gain.set (1.0f + amount * amount * 14.0f);
        const float wobble = patch.tremolo > 0.0f ? lfo (patch.tremoloRate) * patch.tremolo : 0.0f;
        for (int i = 0; i < n; ++i)
        {
            tremolo += 0.01f * (wobble - tremolo);
            const float g = gain.next();
            if (amount > 0.0f || g > 1.001f)
            {
                const float back = std::pow (g, -0.6f);
                left[i]  = shaper.process (left[i] * g, 0, 0) * back;
                right[i] = shaper.process (right[i] * g, 1, 0) * back;
            }
            left[i]  *= level * (1.0f - tremolo);
            right[i] *= level * (1.0f + tremolo);
        }
    }

    const float rate;
    const Kind& kind;
    const float level;
    int decayKnob;
    std::array<int, 3> others {};
    Patch patch;
    std::array<Voice, 12> voices;
    std::array<int, 16> heldNotes {};
    int heldCount = 0, stepPitch, steppedPitch = 0;
    bool stepNote = false;
    std::int64_t lastStep = -1;
    std::uint32_t clock = 0;
    double time = 0.0;
    float tremolo = 0.0f;
    Random random;
    std::array<Biquad, 4> formants;
    Shaper<ClipCurve> shaper;
    Smooth gain;
};

} // namespace

void addInstruments (std::vector<DeviceInfo>& list)
{
    const auto machines = juce::JSON::parse (juce::String::fromUTF8 (RootData::kilninstruments_json, RootData::kilninstruments_jsonSize));
    for (const auto& machine : *machines.getArray())
    {
        const Kind* kind = nullptr;
        for (const auto& k : kKinds)
            if (machine["engine"].toString() == k.name)
                kind = &k;
        if (kind == nullptr || machine["kind"].toString() != "instrument")
            continue;
        auto info = readMachineInfo (machine);
        if (juce::String (kind->name) == "acid")
            info.stepNames = { "Note", "Accent" };
        Knobs knobs;
        for (const auto& param : info.params)
            knobs.ids.push_back (param.id);
        info.create = [kind, knobs, trim = (float) machine["level"]] (double rate) { return std::make_unique<KilnInstrument> (rate, *kind, knobs, trim); };
        list.push_back (std::move (info));
    }
}

} // namespace root
