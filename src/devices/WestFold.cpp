#include "Instruments.h"

namespace root
{

using namespace dsp;

namespace
{

// WestFold's knobs, in the order they sit on the panel.
enum Knob { ratio, index, am, shape, symmetry, fold, envFold, envFm, mode, cutoff, resonance, ring, strike,
            rise1, fall1, cycle1, rise2, fall2, cycle2, randomRate, randomFold, randomSmooth, spring, springDecay, kCount };

struct Range { const char *id, *label; float low, high, skew, initial; const char* unit; };
constexpr std::array<Range, kCount> kRanges {{
    { "ratio", "Ratio", 0.25f, 12.0f, 0.45f, 2.0f, "x" },          { "index", "FM", 0.0f, 4.0f, 0.5f, 0.25f, "" },
    { "am", "AM", 0.0f, 1.0f, 1.0f, 0.0f, "%" },                   { "shape", "Shape", 0.0f, 1.0f, 1.0f, 0.0f, "%" },
    { "symmetry", "Symmetry", -0.8f, 0.8f, 1.0f, 0.0f, "" },       { "fold", "Fold", 0.0f, 1.0f, 1.0f, 0.35f, "%" },
    { "envfold", "Env > Fold", -1.0f, 1.0f, 1.0f, 0.4f, "%" },     { "envfm", "Env > FM", 0.0f, 1.0f, 1.0f, 0.2f, "%" },
    { "mode", "Gate", 0.0f, 2.0f, 1.0f, 1.0f, "mode" },            { "cutoff", "Cutoff", 40.0f, 16000.0f, 0.25f, 1400.0f, "Hz" },
    { "resonance", "Reso", 0.0f, 0.85f, 1.0f, 0.35f, "%" },        { "ring", "Ring", 0.0f, 1.0f, 1.0f, 0.45f, "%" },
    { "strike", "Strike", 0.0f, 1.0f, 1.0f, 0.8f, "%" },           { "rise1", "Amp rise", 0.001f, 4.0f, 0.3f, 0.005f, "s" },
    { "fall1", "Amp fall", 0.005f, 6.0f, 0.3f, 0.35f, "s" },       { "cycle1", "Amp loop", 0.0f, 1.0f, 1.0f, 0.0f, "switch" },
    { "rise2", "Env rise", 0.001f, 4.0f, 0.3f, 0.02f, "s" },       { "fall2", "Env fall", 0.005f, 6.0f, 0.3f, 0.22f, "s" },
    { "cycle2", "Env loop", 0.0f, 1.0f, 1.0f, 0.0f, "switch" },    { "randomrate", "Chance", 0.1f, 30.0f, 0.4f, 3.5f, "Hz" },
    { "randomfold", "Ch > Fold", 0.0f, 1.0f, 1.0f, 0.0f, "%" },    { "randomsmooth", "Smooth", 0.0f, 1.0f, 1.0f, 0.5f, "%" },
    { "spring", "Spring", 0.0f, 1.0f, 1.0f, 0.18f, "%" },          { "springdecay", "Boing", 0.0f, 1.0f, 1.0f, 0.45f, "%" } }};

float toValue (int knob, float t)
{
    const auto& r = kRanges[(size_t) knob];
    return r.low + (r.high - r.low) * std::pow (t, 1.0f / r.skew);
}

/** Five folding stages in a row, tabulated with their integral so they can be driven hard without aliasing. */
struct FoldCurve
{
    static constexpr int kSize = 16384;
    static constexpr double kReach = 12.0;
    struct Table { std::vector<double> value, integral; };

    static double diode (double x)    { return x > 0.65 ? 1.3 - x : x < -0.65 ? -1.3 - x : x; }
    static double formula (double x)
    {
        x = diode (std::sin (1.55 * x) * 1.35);
        x = diode (std::sin (1.45 * x) * 1.25);
        return std::tanh (1.35 * std::sin (1.25 * x));
    }
    static const Table& table()
    {
        static const Table t = []
        {
            Table result;
            result.value.resize (kSize + 1);
            result.integral.resize (kSize + 1);
            for (size_t i = 0; i <= kSize; ++i)
            {
                result.value[i] = formula ((double) i * 2.0 * kReach / kSize - kReach);
                if (i > 0)
                    result.integral[i] = result.integral[i - 1] + (result.value[i] + result.value[i - 1]) * kReach / kSize;
            }
            return result;
        }();
        return t;
    }
    static double value (double x, int)
    {
        const auto& t = table();
        const double p = (std::clamp (x, -kReach, kReach) + kReach) * (kSize / (2.0 * kReach));
        const auto i = std::min ((size_t) p, (size_t) kSize - 1);
        return t.value[i] + (p - (double) i) * (t.value[i + 1] - t.value[i]);
    }
    static double integral (double x, int)
    {
        const auto& t = table();
        const double p = (std::clamp (x, -kReach, kReach) + kReach) * (kSize / (2.0 * kReach));
        const auto i = std::min ((size_t) p, (size_t) kSize - 1);
        const double f = p - (double) i;
        return t.integral[i] + (f * t.value[i] + 0.5 * f * f * (t.value[i + 1] - t.value[i])) * (2.0 * kReach / kSize);
    }
};

/** Rises, falls, and can start over by itself. */
struct FunctionGenerator
{
    enum class Stage { idle, rise, fall };
    Stage stage = Stage::idle;
    float value = 0.0f;

    float next (float riseStep, float fallFactor, bool cycle)
    {
        if (stage == Stage::idle)
        {
            if (! cycle)
                return 0.0f;
            stage = Stage::rise;
        }
        if (stage == Stage::rise)
        {
            value += riseStep * (1.25f - 0.5f * value);
            if (value >= 1.0f)
            {
                value = 1.0f;
                stage = Stage::fall;
            }
        }
        else
        {
            value *= fallFactor;
            if (value <= 1.0e-4f)
            {
                value = 0.0f;
                stage = cycle ? Stage::rise : Stage::idle;
            }
        }
        return value;
    }
};

struct Voice
{
    int pitch = -1;
    bool active = false, held = false;
    float velocity = 0.0f, frequency = 440.0f;
    double phase = 0.0, modPhase = 0.0;
    FunctionGenerator amp, env;
    float fast = 0.0f, slow = 0.0f, ic1 = 0.0f, ic2 = 0.0f, stepped = 0.0f, smoothed = 0.0f, chancePhase = 0.0f, blockIn = 0.0f, blockOut = 0.0f;
    std::uint32_t age = 0;
    Shaper<FoldCurve> folder;
    std::array<Biquad, 2> halfband;
    Random random;
};

class WestFold : public DeviceProcessor
{
public:
    explicit WestFold (double sampleRate) : rate ((float) sampleRate)
    {
        FoldCurve::table();   // built here, not on the audio thread
        for (size_t i = 0; i < voices.size(); ++i)
            voices[i].random.seed = 0x57455354u + (std::uint32_t) i * 7919u;
        constexpr std::array<int, 4> lengths { 1487, 1993, 2531, 3109 };
        for (size_t i = 0; i < 4; ++i)
        {
            springs[i].prepare (0.09, sampleRate);
            springLength[i] = lengths[i] * sampleRate / 44100.0;
        }
        mix.prepare (0.02, sampleRate);
    }

    void reset() override
    {
        for (auto& v : voices)
        {
            const auto random = v.random;
            v = {};
            v.random = random;
        }
        for (auto& s : springs)
            s.clear();
        springState = {};
    }

    void note (int pitch, float velocity) noexcept override
    {
        if (velocity <= 0.0f)
        {
            for (auto& v : voices)
                if (v.pitch == pitch || pitch < 0)
                    let (v);
            return;
        }
        Voice* chosen = nullptr;
        for (auto& v : voices)
            if (v.active && v.pitch == pitch)
                chosen = &v;
        for (auto& v : voices)
            if (chosen == nullptr && ! v.active)
                chosen = &v;
        if (chosen == nullptr)
            chosen = &*std::min_element (voices.begin(), voices.end(), [] (const Voice& a, const Voice& b)
                     { return a.held != b.held ? ! a.held : a.age < b.age; });
        auto& v = *chosen;
        v.pitch = pitch;
        v.frequency = 440.0f * std::pow (2.0f, (float) (pitch - 69) / 12.0f);
        v.velocity = velocity;
        v.active = v.held = true;
        v.age = ++clock;
        v.amp.stage = v.env.stage = FunctionGenerator::Stage::rise;
        const float hit = std::clamp (velocity * (0.35f + 0.65f * strikeAmount), 0.0f, 1.0f);
        v.fast = std::max (v.fast, hit);
        v.slow = std::max (v.slow, hit * 0.72f);
    }

    void process (float* left, float* right, int n, const float* knobs, const int*, const PlayContext&) noexcept override
    {
        std::array<float, kCount> k;
        for (int i = 0; i < kCount; ++i)
            k[(size_t) i] = toValue (i, knobs[i]);
        strikeAmount = k[strike];
        for (auto& v : voices)
            if (v.active)
                render (v, k, left, n);

        // Four short springs, cross-coupled left and right
        const float feedback = std::clamp (0.35f + 0.55f * k[springDecay], 0.2f, 0.9f), damping = smoothingFor (1.0 / (2.0 * kPi * 3000.0), rate);
        mix.set (k[spring]);
        for (int i = 0; i < n; ++i)
        {
            const float dry = left[i], wet = mix.next();
            wobble += 1.8f / rate;
            wobble -= std::floor (wobble);
            const float chirp = 1.0f + 0.015f * std::sin (wobble * 6.2831853f);
            float sides[2] {};
            for (size_t s = 0; s < 4; ++s)
            {
                springState[s] += damping * (springs[s].read (springLength[s]) - springState[s]);
                springs[s].write (std::tanh (dry * 0.45f + springState[s] * feedback * chirp));
                sides[s & 1] += springState[s] * 0.8f;
            }
            left[i]  = dry * (1.0f - wet) + sides[0] * wet;
            right[i] = dry * (1.0f - wet) + sides[1] * wet;
        }
    }

private:
    static void let (Voice& v)
    {
        v.held = false;
        for (auto* g : { &v.amp, &v.env })
            if (g->stage == FunctionGenerator::Stage::rise)
                g->stage = FunctionGenerator::Stage::fall;
    }

    void render (Voice& v, const std::array<float, kCount>& k, float* out, int n)
    {
        const auto rise = [this] (float s) { return 1.0f / (std::max (0.0005f, s) * rate); };
        const auto fall = [this] (float s) { return std::exp (-5.0f / (std::max (0.001f, s) * rate)); };
        const auto time = [this] (float s) { return std::exp (-1.0f / (s * rate)); };
        const float ampRise = rise (k[rise1]), ampFall = fall (k[fall1]), envRise = rise (k[rise2]), envFall = fall (k[fall2]);
        const float quick = time (0.0022f), fastFall = time (0.018f + 0.06f * k[ring]), slowFall = time (0.09f + 1.45f * k[ring] * k[ring]);
        const float chanceSmoothing = std::clamp (k[randomRate] * 6.0f / rate, 0.0001f, 0.5f), dc = 1.0f - 6.2831853f * 12.0f / rate;
        const float damping = 2.0f - 1.85f * k[resonance];
        const bool cycleAmp = k[cycle1] > 0.5f && v.held, cycleEnv = k[cycle2] > 0.5f;
        const int gate = juce::roundToInt (k[mode]);
        for (size_t s = 0; s < 2; ++s)
            v.halfband[s].set (FilterType::lowpass, rate * 0.42, s == 0 ? 0.541 : 1.307, 0.0, rate * 2.0);

        for (int i = 0; i < n; ++i)
        {
            const float e = v.env.next (envRise, envFall, cycleEnv);
            v.chancePhase += k[randomRate] / rate;
            if (v.chancePhase >= 1.0f)
            {
                v.chancePhase -= 1.0f;
                v.stepped = v.random.bipolar();
            }
            v.smoothed += chanceSmoothing * (v.stepped - v.smoothed);
            const float chance = mixLinear (v.stepped, v.smoothed, k[randomSmooth]);
            const float fm = std::max (0.0f, k[index] + e * k[envFm] * 2.5f);
            const float drive = 1.0f + 9.0f * std::clamp (k[fold] + e * k[envFold] + chance * k[randomFold] * 0.5f, 0.0f, 1.0f);

            float x = 0.0f;
            for (int half = 0; half < 2; ++half)   // oscillator and folder run at twice the rate
            {
                v.modPhase += v.frequency * k[ratio] / (rate * 2.0f);
                v.modPhase -= std::floor (v.modPhase);
                const double mod = std::sin (v.modPhase * 2.0 * kPi);
                v.phase += v.frequency * (1.0 + fm * mod) / (rate * 2.0);
                v.phase -= std::floor (v.phase);
                const double sine = std::sin (v.phase * 2.0 * kPi), triangle = 4.0 * std::abs (v.phase - 0.5) - 1.0;
                const double wave = (sine + k[shape] * (triangle - sine)) * (1.0 - k[am] * (0.5 - 0.5 * mod));
                x = v.halfband[1].process (v.halfband[0].process (v.folder.process (wave * drive + k[symmetry], 0, 0), 0), 0);
            }
            v.blockOut = x - v.blockIn + dc * v.blockOut;
            v.blockIn = x;

            // The low-pass gate: a light-dependent resistor that lights quickly and fades slowly
            const float light = v.amp.next (ampRise, ampFall, cycleAmp);
            v.fast = light + (light > v.fast ? quick : fastFall) * (v.fast - light);
            v.slow = light + (light > v.slow ? quick : slowFall) * (v.slow - light);
            const float open = std::clamp (0.65f * v.fast + 0.35f * v.slow, 0.0f, 1.0f);
            float y = v.blockOut * open;
            if (gate != 2)
            {
                const float hz = std::clamp (35.0f + open * open * std::max (k[cutoff] - 35.0f, 20.0f), 25.0f, rate * 0.44f);
                const float g = std::tan ((float) kPi * hz / rate), a1 = 1.0f / (1.0f + g * (g + damping)), a2 = g * a1;
                const float v3 = v.blockOut - v.ic2, v1 = a1 * v.ic1 + a2 * v3, v2 = v.ic2 + a2 * v.ic1 + g * a2 * v3;
                v.ic1 = 2.0f * v1 - v.ic1;
                v.ic2 = 2.0f * v2 - v.ic2;
                y = std::tanh (v2) * (gate == 1 ? open : std::min (1.0f, open * 50.0f));
            }
            out[i] += y * v.velocity * 1.1f;
        }
        if (v.amp.stage == FunctionGenerator::Stage::idle && v.fast + v.slow < 1.0e-4f)
            v.active = false;
    }

    const float rate;
    std::array<Voice, 10> voices;
    float strikeAmount = 0.8f, wobble = 0.0f;
    std::uint32_t clock = 0;
    std::array<Delay, 4> springs;
    std::array<double, 4> springLength {};
    std::array<float, 4> springState {};
    Smooth mix;
};

} // namespace

void addWestFold (std::vector<DeviceInfo>& list)
{
    DeviceInfo info;
    info.id = "kiln.westfold";
    info.name = "WestFold";
    info.module = "kiln";
    info.section = "Lab";
    info.category = "Wavefold synth";
    info.blurb = "FM oscillator into a five-stage wavefolder and a plucky low-pass gate, with springs after it.";
    info.kind = DeviceKind::instrument;
    info.number = 221;
    info.octave = 3;
    for (int i = 0; i < kCount; ++i)
    {
        const auto& r = kRanges[(size_t) i];
        const juce::String unit (r.unit);
        DeviceParam param;
        param.id = r.id;
        param.label = r.label;
        param.initial = std::pow ((r.initial - r.low) / (r.high - r.low), r.skew);
        param.choices = unit == "mode" ? 3 : unit == "switch" ? 2 : 0;
        param.text = [i, unit] (float t)
        {
            const float v = toValue (i, t);
            if (unit == "mode")    return juce::String (juce::StringArray { "Filter", "Both", "Volume" }[juce::roundToInt (v)]);
            if (unit == "switch")  return juce::String (v > 0.5f ? "On" : "Off");
            if (unit == "%")       return juce::String (juce::roundToInt (v * 100.0f)) + "%";
            if (unit == "s")       return v < 1.0f ? juce::String (v * 1000.0f, v < 0.01f ? 1 : 0) + " ms" : juce::String (v, 2) + " s";
            if (unit == "Hz")      return v >= 1000.0f ? juce::String (v / 1000.0f, 2) + " kHz" : juce::String (v, v < 20.0f ? 1 : 0) + " Hz";
            return juce::String (v, 2) + unit;
        };
        info.params.push_back (std::move (param));
    }
    info.create = [] (double rate) { return std::make_unique<WestFold> (rate); };
    list.push_back (std::move (info));
}

} // namespace root
