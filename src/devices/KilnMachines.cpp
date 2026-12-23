#include "KilnMachines.h"
#include <RootData.h>

namespace root
{

using namespace dsp;

namespace
{

using juce::var;

int paramIndex (const var& params, const var& id)
{
    if (id.isString())
        for (int i = 0; i < params.size(); ++i)
            if (params[i]["id"].toString() == id.toString())
                return i;
    return -1;
}

/** A setting that is either fixed or driven by a knob through a range. */
struct Setting
{
    enum class Law { linear, exponential, squared, inverted };

    int param = -1;
    float low = 0.0f, high = 1.0f, fixed = 0.0f;
    Law law = Law::linear;

    Setting() = default;
    Setting (const var& params, const var& id, float l, float h, Law w = Law::linear, float fallback = 0.0f)
        : param (paramIndex (params, id)), low (l), high (h), fixed (fallback), law (w) {}

    float map (float t) const
    {
        if (law == Law::exponential)  return mapExp (t, low, high);
        if (law == Law::squared)      return mixLinear (low, high, t * t);
        if (law == Law::inverted)     return mixLinear (low, high, 1.0f - t);
        return mixLinear (low, high, t);
    }
    float get (const float* values) const    { return param >= 0 ? map (values[param]) : fixed; }
};

float number (const var& step, const char* key, float fallback)    { return step.hasProperty (key) ? (float) step[key] : fallback; }

Setting ranged (const var& params, const var& step, const char* idKey, const char* rangeKey, float low, float high, Setting::Law law, float fallback)
{
    if (const auto* range = step[rangeKey].getArray(); range != nullptr && range->size() == 2)
    {
        low = (float) range->getReference (0);
        high = (float) range->getReference (1);
    }
    return { params, step[idKey], low, high, law, fallback };
}

Setting::Law lawFrom (const var& step)
{
    const auto name = step["law"].toString();
    return name == "lin" ? Setting::Law::linear : name == "pow2" ? Setting::Law::squared
         : name == "inv" ? Setting::Law::inverted : Setting::Law::exponential;
}

constexpr std::array<float, 6> kDelayBeats { 0.25f, 0.5f, 0.75f, 1.0f, 1.5f, 2.0f };
constexpr std::array<float, 5> kPingBeats  { 0.25f, 0.375f, 0.5f, 0.75f, 1.0f };
constexpr std::array<float, 7> kSliceBeats { 0.125f, 1.0f / 6.0f, 0.25f, 1.0f / 3.0f, 0.5f, 1.0f, 2.0f };

template <size_t N>
float pick (const std::array<float, N>& table, float t)    { return table[(size_t) juce::roundToInt (t * (float) (N - 1))]; }

//==============================================================================
/** One stage of a machine. update() runs every 32 samples at most, then process(). */
struct Stage
{
    virtual ~Stage() = default;
    virtual void reset() {}
    virtual void update (const float* values, const int* steps, const PlayContext&) = 0;
    virtual void process (float* l, float* r, int n) = 0;
    /** How much louder this stage makes a quiet sound. Used to keep a machine's level steady as it's driven harder. */
    virtual float boost() const    { return 1.0f; }
};

struct Rated : Stage
{
    explicit Rated (double sampleRate) : rate (sampleRate) {}
    double rate;
};

//==============================================================================
struct GainStage : Rated
{
    GainStage (double sr, Setting s) : Rated (sr), setting (s)    { gain.prepare (0.005, sr); }
    void update (const float* v, const int*, const PlayContext&) override    { gain.set (setting.get (v)); }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            const float g = gain.next();
            l[i] *= g;
            r[i] *= g;
        }
    }
    float boost() const override    { return std::abs (gain.target); }
    Setting setting;
    Smooth gain;
};

/** The seven curves, tabulated with their integrals. Inputs beyond +-1 hold the end value. */
struct TableCurve
{
    static constexpr int kSize = 4096;
    struct Table { std::array<double, kSize + 1> value {}, integral {}; };

    static double formula (double x, int curve)
    {
        switch (curve)
        {
            case 0:  return std::tanh (x * 1.6);
            case 1:  return std::atan (x * 2.2) / 1.2;
            case 2:  return std::clamp (x * 1.8, -1.0, 1.0);
            case 3:  return std::sin (x * 2.2);
            case 4:  return x >= 0.0 ? std::tanh (x * 2.4) : std::tanh (x * 0.6) * 0.85;
            case 5:  return std::tanh (x + 0.18 * x * x * (x < 0.0 ? -1.0 : 1.0));
            default: return std::clamp (x - 0.35 * x * x * x, -1.0, 1.0);
        }
    }
    static const std::array<Table, 7>& tables()
    {
        static const auto all = []
        {
            std::array<Table, 7> result;
            for (int c = 0; c < 7; ++c)
            {
                auto& t = result[(size_t) c];
                for (int i = 0; i <= kSize; ++i)
                    t.value[(size_t) i] = formula (i * 2.0 / kSize - 1.0, c);
                for (size_t i = 1; i <= kSize; ++i)
                    t.integral[i] = t.integral[i - 1] + (t.value[i] + t.value[i - 1]) / kSize;
            }
            return result;
        }();
        return all;
    }
    static double value (double x, int curve)
    {
        const auto& t = tables()[(size_t) curve];
        const double p = (std::clamp (x, -1.0, 1.0) + 1.0) * (kSize / 2);
        const auto i = std::min ((size_t) p, (size_t) kSize - 1);
        return t.value[i] + (p - (double) i) * (t.value[i + 1] - t.value[i]);
    }
    static double integral (double x, int curve)
    {
        const auto& t = tables()[(size_t) curve];
        if (x >= 1.0)   return t.integral[kSize] + (x - 1.0) * t.value[kSize];
        if (x <= -1.0)  return (x + 1.0) * t.value[0];
        const double p = (x + 1.0) * (kSize / 2);
        const auto i = std::min ((size_t) p, (size_t) kSize - 1);
        const double f = p - (double) i;
        return t.integral[i] + (f * t.value[i] + 0.5 * f * f * (t.value[i + 1] - t.value[i])) * (2.0 / kSize);
    }
};

struct ShapeStage : Rated
{
    ShapeStage (double sr, const var& params, const var& step) : Rated (sr), drive (params, step["drive"], 0.6f, 3.8f, Setting::Law::linear, 1.88f)
    {
        curve = juce::jmax (0, juce::StringArray { "tanh", "atan", "hard", "fold", "diode", "even", "cubic" }.indexOf (step["curve"].toString()));
        gain.prepare (0.005, sr);
        TableCurve::tables();   // build them here, not on the audio thread
    }
    void reset() override    { shaper.reset(); blocker = {}; }
    void update (const float* v, const int*, const PlayContext&) override    { gain.set (drive.get (v)); }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            const float g = gain.next();
            l[i] = block (shaper.process (l[i] * g, 0, curve), 0);
            r[i] = block (shaper.process (r[i] * g, 1, curve), 1);
        }
    }
    float block (float x, size_t ch)   // lopsided curves add an offset: take it out
    {
        blocker[ch] += 0.0005f * (x - blocker[ch]);
        return x - blocker[ch];
    }
    float boost() const override
    {
        static constexpr std::array<float, 7> kSlope { 1.6f, 1.83f, 1.8f, 2.2f, 1.45f, 1.0f, 1.0f };
        return gain.target * kSlope[(size_t) curve];
    }
    Setting drive;
    Smooth gain;
    int curve = 0;
    Shaper<TableCurve> shaper;
    std::array<float, 2> blocker {};
};

struct ClipCurve
{
    static double value (double x, int c)      { return c == 0 ? std::tanh (x) : c == 1 ? x / (1.0 + std::abs (x)) : std::sin (x * 1.15); }
    static double integral (double x, int c)
    {
        const double a = std::abs (x);
        return c == 0 ? a + std::log1p (std::exp (-2.0 * a)) : c == 1 ? a - std::log1p (a) : -std::cos (x * 1.15) / 1.15;
    }
};

struct ClipStage : Rated
{
    ClipStage (double sr, const var& params, const var& step)
        : Rated (sr), drive (params, step["drive"], 0, 1), asym (params, step["asym"], -0.35f, 0.35f), curve (params, step["curve"], 0, 1)
    {
        for (auto* s : { &gain, &offset, &level })
            s->prepare (0.005, sr);
    }
    void reset() override    { shaper.reset(); }
    void update (const float* v, const int*, const PlayContext&) override
    {
        const float a = drive.get (v), c = curve.get (v);
        gain.set (1.0f + a * 16.0f);
        offset.set (asym.get (v) * (0.25f + a));
        level.set (0.45f + (1.0f - a) * 0.55f);
        shape = c < 0.34f ? 0 : c < 0.67f ? 1 : 2;
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            const float g = gain.next(), o = offset.next(), out = level.next();
            const float still = (float) ClipCurve::value (o, shape);
            l[i] = (shaper.process (l[i] * g + o, 0, shape) - still) * out;
            r[i] = (shaper.process (r[i] * g + o, 1, shape) - still) * out;
        }
    }
    float boost() const override    { return gain.target * level.target; }
    Setting drive, asym, curve;
    Smooth gain, offset, level;
    int shape = 0;
    Shaper<ClipCurve> shaper;
};

//==============================================================================
struct FilterStage : Rated
{
    FilterStage (double sr, const var& params, const var& step) : Rated (sr)
    {
        const int index = juce::StringArray { "lowpass", "highpass", "bandpass", "notch", "allpass", "peaking", "lowshelf", "highshelf" }
                              .indexOf (step["type"].toString());
        type = (FilterType) juce::jmax (0, index);
        frequency = ranged (params, step, "freq", "range", 20.0f, 18000.0f, lawFrom (step), number (step, "freqHz", 1000.0f));
        q = ranged (params, step, "qParam", "qRange", 0.5f, 8.0f, Setting::Law::linear, number (step, "q", 0.707f));
        gain = ranged (params, step, "gainParam", "gainRange", 0.0f, 8.0f, Setting::Law::linear, number (step, "gain", 0.0f));
    }
    void reset() override    { filter.reset(); }
    void update (const float* v, const int*, const PlayContext&) override
    {
        // Lowpass and highpass resonance is in decibels, as it was in the browser version.
        const float amount = q.get (v);
        const bool resonant = type == FilterType::lowpass || type == FilterType::highpass;
        filter.set (type, frequency.get (v), resonant ? std::pow (10.0f, amount * 0.05f) : amount, gain.get (v), rate);
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            l[i] = filter.process (l[i], 0);
            r[i] = filter.process (r[i], 1);
        }
    }
    FilterType type;
    Setting frequency, q, gain;
    Biquad filter;
};

/** Several filters side by side (added together) or one after another. */
struct FilterBankStage : Rated
{
    enum class Kind { lattice, formant, harmonics, tilt };

    FilterBankStage (double sr, Kind k, const var& params, const var& step) : Rated (sr), kind (k)
    {
        const char* keys[][4] = { { "tune", "q", "inharm", "" }, { "x", "y", "q", "" }, { "root", "tilt", "q", "gain" }, { "tilt", "", "", "" } };
        for (size_t i = 0; i < 4; ++i)
            knobs[i] = { params, step[keys[(int) k][i]], 0.0f, 1.0f, Setting::Law::linear, 0.5f };
        count = k == Kind::lattice ? 8 : k == Kind::formant ? 4 : k == Kind::harmonics ? 6 : 2;
    }
    void reset() override    { for (auto& f : filters) f.reset(); }
    void update (const float* v, const int*, const PlayContext&) override
    {
        const float a = knobs[0].get (v), b = knobs[1].get (v), c = knobs[2].get (v), d = knobs[3].get (v);
        for (int i = 0; i < count; ++i)
        {
            auto& f = filters[(size_t) i];
            const float harmonic = (float) (i + 1);
            if (kind == Kind::lattice)
            {
                static constexpr std::array<float, 8> kGlass { 1.0f, 2.32f, 4.06f, 5.9f, 8.1f, 10.4f, 13.2f, 16.1f };
                const float ratio = mixLinear (harmonic, kGlass[(size_t) i], c);
                f.set (FilterType::bandpass, std::clamp (mapExp (a, 55.0f, 320.0f) * ratio, 40.0f, 14000.0f), mixLinear (6.0f, 26.0f, b), 0.0, rate);
            }
            else if (kind == Kind::formant)
            {
                static constexpr float kVowels[6][4] = { { 730, 1090, 2440, 3600 }, { 530, 1840, 2480, 3700 }, { 270, 2290, 3010, 3900 },
                                                         { 570, 840, 2410, 3300 }, { 440, 1020, 2240, 3200 }, { 325, 700, 2530, 3500 } };
                const float x = a * 5.0f;
                const int first = juce::jmin (4, (int) x);
                const float hz = mixLinear (kVowels[first][i], kVowels[first + 1][i], x - (float) first) * (0.65f + b * 0.7f);
                f.set (FilterType::bandpass, std::clamp (hz, 80.0f, 8000.0f), mixLinear (3.0f, 14.0f, c), 0.0, rate);
            }
            else if (kind == Kind::harmonics)
            {
                const float side = i % 2 == 1 ? 1.0f : -1.0f;
                const float gain = d * 8.0f * (0.35f + (b * 2.0f - 1.0f) * side * 0.45f) * (1.0f - (float) i * 0.08f);
                f.set (FilterType::peaking, std::clamp (mapExp (a, 42.0f, 220.0f) * harmonic, 30.0f, 16000.0f), mixLinear (1.5f, 10.0f, c), gain, rate);
            }
            else
            {
                const float t = (a * 2.0f - 1.0f) * 8.0f;
                f.set (i == 0 ? FilterType::lowshelf : FilterType::highshelf, i == 0 ? 220.0 : 4500.0, 0.707, i == 0 ? -t : t, rate);
            }
        }
    }
    void process (float* l, float* r, int n) override
    {
        const bool parallel = kind == Kind::lattice || kind == Kind::formant;
        const float level = kind == Kind::lattice ? 0.42f : 0.7f;
        for (int i = 0; i < n; ++i)
            for (int ch = 0; ch < 2; ++ch)
            {
                float& x = ch == 0 ? l[i] : r[i];
                if (parallel)
                {
                    float sum = 0.0f;
                    for (int k = 0; k < count; ++k)
                        sum += filters[(size_t) k].process (x, ch);
                    x = sum * level;
                }
                else
                    for (int k = 0; k < count; ++k)
                        x = filters[(size_t) k].process (x, ch);
            }
    }
    Kind kind;
    int count;
    std::array<Setting, 4> knobs;
    std::array<Biquad, 8> filters;
};

//==============================================================================
struct DelayStage : Rated
{
    DelayStage (double sr, const var& params, const var& step) : Rated (sr)
    {
        sync = step["sync"];
        time = ranged (params, step, "time", "range", 0.0f, 1.0f, Setting::Law::linear, 0.0f);
        if (sync)
            time.low = 0.0f, time.high = 1.0f;
        feedback = { params, step["fb"], 0.0f, number (step, "fbMax", 0.72f) };
        cut = { params, step["cut"], 800.0f, 12000.0f, Setting::Law::exponential, 4500.0f };
        for (auto& line : lines)
            line.prepare (2.3, sr);
        distance.prepare (0.05, sr);
    }
    void reset() override    { for (auto& line : lines) line.clear(); for (auto& f : tone) f.state = 0.0f; returned = {}; }
    void update (const float* v, const int*, const PlayContext& context) override
    {
        const double seconds = sync ? pick (kDelayBeats, time.get (v)) * 60.0 / std::max (40.0, context.bpm) : time.get (v) * 0.001;
        distance.set ((float) (std::clamp (seconds, 0.0, 2.2) * rate));
        amount = feedback.get (v);
        for (auto& f : tone)
            f.setCutoff (cut.get (v), rate);
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            const float d = distance.next();
            for (size_t ch = 0; ch < 2; ++ch)
            {
                float& x = ch == 0 ? l[i] : r[i];
                lines[ch].write (x + returned[ch]);
                x = lines[ch].read (d);
                returned[ch] = std::tanh (tone[ch].process (x)) * amount;
            }
        }
    }
    bool sync = false;
    Setting time, feedback, cut;
    Smooth distance;
    float amount = 0.0f;
    std::array<Delay, 2> lines;
    std::array<OnePole, 2> tone;
    std::array<float, 2> returned {};
};

struct PingPongStage : Rated
{
    PingPongStage (double sr, const var& params, const var& step)
        : Rated (sr), time (params, step["time"], 0, 1), feedback (params, step["fb"], 0.0f, 0.8f)
    {
        sync = ! step.hasProperty ("sync") || (bool) step["sync"];
        for (auto& line : lines)
            line.prepare (1.9, sr);
        distance.prepare (0.05, sr);
    }
    void reset() override    { for (auto& line : lines) line.clear(); }
    void update (const float* v, const int*, const PlayContext& context) override
    {
        const double beats = sync ? pick (kPingBeats, time.get (v)) : 0.33;
        distance.set ((float) (std::clamp (beats * 60.0 / std::max (40.0, context.bpm), 0.01, 1.8) * rate));
        amount = feedback.get (v);
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            const float d = distance.next();
            const float a = lines[0].read (d), b = lines[1].read (d);
            lines[0].write (0.7f * (l[i] + r[i]) + std::tanh (b) * amount);   // in on the left, then back and forth
            lines[1].write (a);
            l[i] = a;
            r[i] = b;
        }
    }
    bool sync;
    Setting time, feedback;
    Smooth distance;
    float amount = 0.0f;
    std::array<Delay, 2> lines;
};

struct ChorusStage : Rated
{
    ChorusStage (double sr, const var& params, const var& step)
        : Rated (sr), depth (params, step["depth"], 0.0008f, 0.008f), speed (params, step["rate"], 0.08f, 2.4f, Setting::Law::exponential)
    {
        for (auto& line : lines)
            line.prepare (0.09, sr);
        swing.prepare (0.05, sr);
    }
    void reset() override    { for (auto& line : lines) line.clear(); }
    void update (const float* v, const int*, const PlayContext&) override
    {
        swing.set (depth.get (v) * (float) rate);
        for (size_t k = 0; k < 3; ++k)
            advance[k] = speed.get (v) * (0.8 + (double) k * 0.25) / rate;
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            lines[0].write (l[i]);
            lines[1].write (r[i]);
            const float width = swing.next();
            std::array<float, 3> taps[2];
            for (size_t k = 0; k < 3; ++k)
            {
                phase[k] += advance[k];
                phase[k] -= std::floor (phase[k]);
                const double d = (0.012 + (double) k * 0.006) * rate + std::sin (phase[k] * 2.0 * kPi) * width * (0.7 + (double) k * 0.2);
                taps[0][k] = lines[0].read (d);
                taps[1][k] = lines[1].read (d);
            }
            l[i] = 0.55f * (taps[0][0] * 0.98f + taps[0][1] * 0.71f + taps[0][2] * 0.2f);
            r[i] = 0.55f * (taps[1][0] * 0.2f + taps[1][1] * 0.71f + taps[1][2] * 0.98f);
        }
    }
    Setting depth, speed;
    Smooth swing;
    std::array<double, 3> phase { 0.0, 0.33, 0.66 }, advance {};
    std::array<Delay, 2> lines;
};

struct PhaserStage : Rated
{
    PhaserStage (double sr, const var& params, const var& step)
        : Rated (sr), depth (params, step["depth"], 80.0f, 1800.0f), speed (params, step["rate"], 0.05f, 3.0f, Setting::Law::exponential) {}
    void reset() override    { for (auto& f : filters) f.reset(); }
    void update (const float* v, const int*, const PlayContext&) override
    {
        const float swing = depth.get (v), centre = 300.0f + swing;
        for (auto& f : filters)
            f.set (FilterType::allpass, std::max (90.0, centre + std::sin (phase * 2.0 * kPi) * swing), 0.7, 0.0, rate);
        advance = speed.get (v) / rate;
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
            for (auto& f : filters)
            {
                l[i] = f.process (l[i], 0);
                r[i] = f.process (r[i], 1);
            }
        phase += advance * n;
        phase -= std::floor (phase);
    }
    Setting depth, speed;
    double phase = 0.0, advance = 0.0;
    std::array<Biquad, 4> filters;
};

/** Six prime-length delays feeding each other, with two all-passes in front to thicken the start. */
struct ReverbStage : Rated
{
    ReverbStage (double sr, const var& params, const var& step)
        : Rated (sr), decay (params, step["decay"], 0, 1, Setting::Law::linear, 0.4f), damp (params, step["damp"], 0, 1, Setting::Law::linear, 0.5f)
    {
        dampIsDark = step["damp"].toString() == "damp";   // a knob called Damp should darken as it goes up
        for (auto& line : lines)
            line.prepare (0.25, sr);
        for (auto& line : diffusers)
            line.prepare (0.03, sr);
        size.prepare (0.15, sr);
    }
    void reset() override
    {
        for (auto& line : lines) line.clear();
        for (auto& line : diffusers) line.clear();
        for (auto& f : filters) f.state = 0.0f;
    }
    void update (const float* v, const int*, const PlayContext&) override
    {
        const float d = decay.get (v), tone = damp.get (v);
        size.set (mixLinear (0.7f, 1.7f, d));
        const float seconds = mapExp (d, 0.35f, 9.0f);
        for (size_t i = 0; i < 6; ++i)
        {
            gain[i] = std::pow (10.0f, -3.0f * kPrimes[i] / 48000.0f * size.target / seconds);
            filters[i].setCutoff (mapExp (dampIsDark ? 1.0f - tone : tone, 1200.0f, 14000.0f), rate);
        }
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            const float scale = size.next() * (float) (rate / 48000.0);
            float in[2] { l[i], r[i] };
            for (size_t ch = 0; ch < 2; ++ch)
                for (size_t k = 0; k < 2; ++k)
                {
                    auto& line = diffusers[ch * 2 + k];
                    const float old = line.read ((k == 0 ? 241.0 : 556.0) * rate / 48000.0 + (double) ch * 17.0);
                    const float x = in[ch] - 0.6f * old;
                    line.write (x);
                    in[ch] = old + 0.6f * x;
                }
            std::array<float, 6> out;
            float sum = 0.0f;
            wander += 0.4 / rate;
            wander -= std::floor (wander);
            for (size_t k = 0; k < 6; ++k)
            {
                const double drift = k < 2 ? std::sin ((wander + (double) k * 0.5) * 2.0 * kPi) * 6.0 : 0.0;
                out[k] = filters[k].process (lines[k].read (kPrimes[k] * scale + drift)) * gain[k];
                sum += out[k];
            }
            sum *= 1.0f / 3.0f;
            for (size_t k = 0; k < 6; ++k)
                lines[k].write (in[k & 1] * 0.5f + out[k] - sum);
            l[i] = 0.75f * (out[0] - out[2] + out[4] + 0.3f * out[5]);
            r[i] = 0.75f * (out[1] - out[3] + out[5] + 0.3f * out[4]);
        }
    }
    static constexpr std::array<float, 6> kPrimes { 1553, 1861, 2203, 2593, 2903, 3301 };
    Setting decay, damp;
    bool dampIsDark = false;
    Smooth size;
    double wander = 0.0;
    std::array<float, 6> gain {};
    std::array<OnePole, 6> filters;
    std::array<Delay, 6> lines;
    std::array<Delay, 4> diffusers;
};

//==============================================================================
struct CompStage : Rated
{
    CompStage (double sr, const var& params, const var& step)
        : Rated (sr), threshold (params, step["thresh"], -36.0f, -6.0f), release (params, step["release"], 0.04f, 0.4f, Setting::Law::linear, 0.2f)
    {
        ratio = number (step, "ratio", 4.0f);
        attack = smoothingFor (number (step, "attack", 0.008f), sr);
    }
    void reset() override    { comp.reset(); }
    void update (const float* v, const int*, const PlayContext&) override
    {
        thresholdNow = threshold.get (v);
        releaseNow = smoothingFor (release.get (v), rate);
        // Give back a little over half of what a full-scale signal would lose.
        makeup = std::pow (10.0f, -0.6f * Compressor::curve (0.0f, thresholdNow, ratio, 10.0f) * 0.05f);
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            const float g = comp.next (std::max (std::abs (l[i]), std::abs (r[i])), thresholdNow, ratio, 10.0f, attack, releaseNow) * makeup;
            l[i] *= g;
            r[i] *= g;
        }
    }
    float boost() const override    { return makeup; }
    Setting threshold, release;
    float ratio, attack, thresholdNow = -20.0f, releaseNow = 0.0f, makeup = 1.0f;
    Compressor comp;
};

/** Hiss that only runs while the song plays, so an idle project stays silent. */
struct NoiseStage : Rated
{
    NoiseStage (double sr, const var& params, const var& step)
        : Rated (sr), level (params, step["level"], 0.0f, 0.18f, Setting::Law::squared)
    {
        filter.set (FilterType::highpass, number (step, "hp", 1200.0f), 0.707, 0.0, sr);
        gain.prepare (0.05, sr);
    }
    void reset() override    { filter.reset(); gain.value = 0.0f; }
    void update (const float* v, const int*, const PlayContext& context) override    { gain.set (context.playing ? level.get (v) : 0.0f); }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            const float g = gain.next();
            l[i] += filter.process (random.bipolar(), 0) * g;
            r[i] += filter.process (random.bipolar(), 1) * g;
        }
    }
    Setting level;
    Smooth gain;
    Random random;
    Biquad filter;
};

struct PanStage : Rated
{
    PanStage (double sr, const var& params, const var& step)
        : Rated (sr), width (params, step["width"], 0, 1), speed (params, step["rate"], 0.05f, 2.5f, Setting::Law::exponential)    { depth.prepare (0.02, sr); }
    void update (const float* v, const int*, const PlayContext&) override    { depth.set (width.get (v)); advance = speed.get (v) / rate; }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            phase += advance;
            phase -= std::floor (phase);
            const float p = (float) std::sin (phase * 2.0 * kPi) * depth.next();
            const float x = (p <= 0.0f ? p + 1.0f : p) * 1.5707963f, c = std::cos (x), s = std::sin (x);
            const float a = l[i], b = r[i];
            l[i] = p <= 0.0f ? a + b * c : a * c;
            r[i] = p <= 0.0f ? b * s : b + a * s;
        }
    }
    Setting width, speed;
    Smooth depth;
    double phase = 0.0, advance = 0.0;
};

struct TremoloStage : Rated
{
    TremoloStage (double sr, const var& params, const var& step) : Rated (sr), depth (params, step["depth"], 0.0f, 0.48f), speed (params, step["rate"], 0, 1)    { amount.prepare (0.02, sr); }
    void update (const float* v, const int*, const PlayContext& context) override
    {
        amount.set (depth.get (v));
        advance = mapExp (speed.get (v), 0.2f, (float) std::max (2.0, context.bpm / 30.0)) / rate;
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            phase += advance;
            phase -= std::floor (phase);
            const float d = amount.next(), g = 1.0f - d + d * (float) std::sin (phase * 2.0 * kPi);
            l[i] *= g;
            r[i] *= g;
        }
    }
    Setting depth, speed;
    Smooth amount;
    double phase = 0.0, advance = 0.0;
};

/** Width, optionally only above a crossover with everything below it in mono. */
struct WidthStage : Rated
{
    WidthStage (double sr, const var& params, const var& step, bool monoBelow)
        : Rated (sr), split (monoBelow), width (params, step["width"], 0.0f, monoBelow ? 1.8f : 2.0f, Setting::Law::linear, 1.0f)
    {
        frequency = ranged (params, step, "freq", "range", 60.0f, 300.0f, Setting::Law::exponential, 120.0f);
        amount.prepare (0.02, sr);
    }
    void reset() override    { for (auto& f : low) f.reset(); }
    void update (const float* v, const int*, const PlayContext&) override
    {
        amount.set (width.get (v));
        for (auto& f : low)
            f.setCutoff (frequency.get (v));
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            const float mid = 0.5f * (l[i] + r[i]);
            float side = 0.5f * (l[i] - r[i]);
            if (split)   // taking the lows out of the difference leaves them in mono
                side = low[1].process (low[0].process (side));
            side *= amount.next();
            l[i] = mid + side;
            r[i] = mid - side;
        }
    }
    struct HighPass
    {
        double rate = 48000.0;
        OnePole lp;
        void setCutoff (double hz)      { lp.setCutoff (hz, rate); }
        float process (float x)         { return x - lp.process (x); }
        void reset()                    { lp.state = 0.0f; }
    };
    bool split;
    Setting width, frequency;
    Smooth amount;
    std::array<HighPass, 2> low { HighPass { rate, {} }, HighPass { rate, {} } };
};

struct CrossoverStage : Rated
{
    CrossoverStage (double sr, const var& params, const var& step)
        : Rated (sr), low (params, step["low"], 0, 1, Setting::Law::linear, 1.0f), high (params, step["high"], 0, 1, Setting::Law::linear, 1.0f)
    {
        frequency = ranged (params, step, "freq", "range", 60.0f, 400.0f, Setting::Law::exponential, 120.0f);
        lowGain.prepare (0.01, sr);
        highGain.prepare (0.01, sr);
    }
    void reset() override    { for (auto& f : filters) f.reset(); }
    void update (const float* v, const int*, const PlayContext&) override
    {
        for (size_t i = 0; i < 4; ++i)
            filters[i].set (i < 2 ? FilterType::lowpass : FilterType::highpass, frequency.get (v), 0.70710678, 0.0, rate);
        lowGain.set (low.get (v));
        highGain.set (high.get (v));
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            const float a = lowGain.next(), b = highGain.next();
            for (int ch = 0; ch < 2; ++ch)
            {
                float& x = ch == 0 ? l[i] : r[i];
                x = a * filters[1].process (filters[0].process (x, ch), ch) + b * filters[3].process (filters[2].process (x, ch), ch);
            }
        }
    }
    Setting frequency, low, high;
    Smooth lowGain, highGain;
    std::array<Biquad, 4> filters;
};

/** Volume that follows the song: a dip on every beat, or a 16-step gate. */
struct RhythmStage : Rated
{
    RhythmStage (double sr, bool isGate, const var& params, const var& step) : Rated (sr), gate (isGate), depth (params, step["depth"], 0, 1)
    {
        gain.prepare (gate ? 0.002 : 0.0015, sr);
    }
    void update (const float* v, const int* steps, const PlayContext& context) override
    {
        amount = depth.get (v);
        beat = context.beat;
        perSample = context.bpm / 60.0 / rate;
        playing = context.playing;
        std::copy_n (steps, DeviceProcessor::kSteps, pattern.data());
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            float target = 1.0f;
            if (playing)
            {
                const double now = beat + i * perSample;
                if (gate)
                    target = pattern[(size_t) ((std::int64_t) std::floor (now * 4.0) & 15)] > 0 ? 1.0f : 1.0f - amount;
                else
                    target = 1.0f - amount * 0.9f * (float) std::max (0.0, 1.0 - (now - std::floor (now)) / 0.85);
            }
            gain.set (target);
            const float g = gain.next();
            l[i] *= g;
            r[i] *= g;
        }
    }
    bool gate, playing = false;
    Setting depth;
    float amount = 0.0f;
    double beat = 0.0, perSample = 0.0;
    std::array<int, DeviceProcessor::kSteps> pattern {};
    Smooth gain;
};

//==============================================================================
struct CrushStage : Rated
{
    CrushStage (double sr, const var& params, const var& step)
        : Rated (sr), bits (params, step["bits"], 2.0f, 14.0f), down (params, step["down"], 0, 1), jitter (params, step["jitter"], 0, 1) {}
    void reset() override    { heldL = heldR = left = 0.0f; }
    void update (const float* v, const int*, const PlayContext&) override
    {
        levels = std::pow (2.0f, bits.get (v) - 1.0f);
        const float d = down.get (v);
        hold = 1.0f + d * d * (float) (rate / 500.0);
        wobble = jitter.get (v);
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            left -= 1.0f;
            if (left <= 0.0f)
            {
                left += std::max (1.0f, hold + wobble * hold * (random.next() - 0.5f));
                heldL = std::round (l[i] * levels) / levels;
                heldR = std::round (r[i] * levels) / levels;
            }
            l[i] = heldL;
            r[i] = heldR;
        }
    }
    Setting bits, down, jitter;
    float levels = 128.0f, hold = 1.0f, wobble = 0.0f, left = 0.0f, heldL = 0.0f, heldR = 0.0f;
    Random random;
};

struct GrainStage : Rated
{
    GrainStage (double sr, const var& params, const var& step)
        : Rated (sr), size (params, step["size"], 0.012f, 0.392f), density (params, step["density"], 0, 1), pitch (params, step["pitch"], -24.0f, 24.0f),
          feedback (params, step["fb"], 0.0f, 0.65f), freeze (params, step["freeze"], 0, 1)
    {
        for (auto& line : lines)
            line.prepare (4.0, sr);
    }
    void reset() override
    {
        for (auto& line : lines) line.clear();
        for (auto& g : grains) g.length = 0;
        lastL = lastR = 0.0f;
    }
    void update (const float* v, const int*, const PlayContext&) override
    {
        length = (int) (size.get (v) * rate);
        cloud = density.get (v);
        speed = std::pow (2.0, pitch.get (v) / 12.0);
        back = feedback.get (v);
        frozen = freeze.param >= 0 && freeze.get (v) > 0.5f;
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            if (! frozen)
            {
                lines[0].write (std::tanh (l[i] + lastL * back));
                lines[1].write (std::tanh (r[i] + lastR * back));
            }
            untilNext -= 1.0f;
            if (untilNext <= 0.0f && cloud > 0.02f)
            {
                untilNext = (float) rate / (3.0f + cloud * 42.0f);
                auto& g = grains[next++ % grains.size()];
                g.age = 0;
                g.length = std::max (80, length);
                g.speed = speed;
                g.delay = 4.0 + g.length * std::max (1.0, speed) + random.next() * cloud * rate * 0.25;
                g.delay = std::min (g.delay, lines[0].size() - 8.0);
                g.origin = lines[0].getHead();
                const float pan = random.bipolar();
                g.left  = std::min (1.0f, 1.0f - pan);
                g.right = std::min (1.0f, 1.0f + pan);
            }
            float sumL = 0.0f, sumR = 0.0f;
            int active = 0;
            for (auto& g : grains)
            {
                if (g.age >= g.length)
                    continue;
                const float window = std::sin ((float) kPi * (float) g.age / (float) g.length);
                const double position = g.origin - g.delay + g.age * g.speed;
                sumL += lines[0].at (position) * window * g.left;
                sumR += lines[1].at (position) * window * g.right;
                ++g.age;
                ++active;
            }
            level += 0.0005f * (1.0f / std::sqrt ((float) std::max (1, active)) - level);
            lastL = l[i] = sumL * level;
            lastR = r[i] = sumR * level;
        }
    }
    struct Grain { int age = 0, length = 0, origin = 0; double delay = 0.0, speed = 1.0; float left = 1.0f, right = 1.0f; };
    Setting size, density, pitch, feedback, freeze;
    int length = 1000;
    float cloud = 0.0f, back = 0.0f, untilNext = 0.0f, level = 0.5f, lastL = 0.0f, lastR = 0.0f;
    double speed = 1.0;
    bool frozen = false;
    size_t next = 0;
    std::array<Grain, 14> grains;
    std::array<Delay, 2> lines;
    Random random;
};

/** Catches a slice of what just played and repeats it. Started by a step, a pad or the Hold knob. */
struct GlitchStage : Rated
{
    GlitchStage (double sr, const var& params, const var& step)
        : Rated (sr), slice (params, step["div"], 0, 1), flavour (params, step["flavor"], 0, 1), hold (params, step["trig"], 0, 1)
    {
        for (auto& line : lines)
            line.prepare (6.5, sr);
        blend.prepare (0.003, sr);
    }
    void reset() override    { for (auto& line : lines) line.clear(); running = false; }
    void update (const float* v, const int* steps, const PlayContext& context) override
    {
        length = std::clamp (pick (kSliceBeats, slice.get (v)) * 60.0 / std::max (40.0, context.bpm), 0.01, 3.0) * rate;
        knob = flavour.get (v);
        held = hold.get (v) > 0.5f;
        beat = context.beat;
        perSample = context.bpm / 60.0 / rate;
        playing = context.playing;
        std::copy_n (steps, DeviceProcessor::kSteps, pattern.data());
    }
    void start (int newKind)
    {
        kind = newKind;
        running = true;
        position = 0.0;
        speed = 1.0;
        sliceLength = std::max (64.0, length);
        origin = 0.0;
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            for (size_t ch = 0; ch < 2; ++ch)
                lines[ch].write (ch == 0 ? l[i] : r[i]);
            origin += 1.0;   // how far the write head has moved since the slice was caught

            const auto step = playing ? (std::int64_t) std::floor ((beat + i * perSample) * 4.0) : -1;
            const int value = step >= 0 ? pattern[(size_t) (step & 15)] : 0;
            if (held)
            {
                const int wanted = knob < 0.16f ? 1 : knob < 0.32f ? 2 : knob < 0.48f ? 3 : knob < 0.64f ? 4 : knob < 0.8f ? 5 : knob < 0.92f ? 6 : 7;
                if (! running || wanted != kind || ! byHand)
                    start (wanted);
                byHand = true;
            }
            else if (step != lastStep || byHand)
            {
                byHand = false;
                if (value > 0)
                    start (value);
                else
                    running = false;
            }
            lastStep = step;

            float a = l[i], b = r[i];
            if (running)
            {
                if (kind == 7)
                    a = b = 0.0f;
                else if (kind == 6)   // hold every eighth sample or so
                {
                    if (std::fmod (position, 12.0) < 1.0) { keptL = a; keptR = b; }
                    a = keptL;
                    b = keptR;
                    position += 1.0;
                }
                else
                {
                    if (kind == 4)
                        speed = std::max (0.0, speed - 1.0 / (rate * 0.9));
                    const double rateNow = kind == 3 ? 0.5 : kind == 4 ? speed : kind == 5 ? std::pow (2.0, std::floor (position / sliceLength) * 2.0 / 12.0) : 1.0;
                    const double loop = kind == 4 ? position : std::fmod (position, sliceLength);
                    const double inSlice = kind == 2 ? sliceLength - loop : loop;
                    const double behind = kind == 4 ? origin - position : origin + sliceLength - inSlice;
                    const float edge = kind == 4 ? (float) std::min (1.0, speed * 8.0)
                                                 : (float) std::clamp (std::min (loop, sliceLength - loop) / (0.002 * rate), 0.0, 1.0);
                    a = lines[0].read (behind) * edge;
                    b = lines[1].read (behind) * edge;
                    position += rateNow;
                    if (kind == 5 && position > sliceLength * 6.0)
                        position = 0.0;
                }
            }
            blend.set (running ? 1.0f : 0.0f);
            const float t = blend.next();
            if (running) { wetL = a; wetR = b; }
            l[i] += t * (wetL - l[i]);
            r[i] += t * (wetR - r[i]);
        }
    }
    Setting slice, flavour, hold;
    double length = 4800.0, sliceLength = 4800.0, position = 0.0, origin = 0.0, speed = 1.0, beat = 0.0, perSample = 0.0;
    float knob = 0.0f, keptL = 0.0f, keptR = 0.0f, wetL = 0.0f, wetR = 0.0f;
    bool held = false, byHand = false, playing = false, running = false;
    int kind = 1;
    std::int64_t lastStep = -1;
    std::array<int, DeviceProcessor::kSteps> pattern {};
    std::array<Delay, 2> lines;
    Smooth blend;
};

struct TransientStage : Rated
{
    TransientStage (double sr, const var& params, const var& step)
        : Rated (sr), attack (params, step["attack"], -2.5f, 2.5f), sustain (params, step["sustain"], -1.6f, 1.6f)
    {
        const double at48k[] = { 0.25, 0.03, 0.03, 0.004 };
        for (size_t i = 0; i < 4; ++i)
            speed[i] = (float) (1.0 - std::pow (1.0 - at48k[i], 48000.0 / sr));
    }
    void reset() override    { fast = slow = 0.0f; }
    void update (const float* v, const int*, const PlayContext&) override    { a = attack.get (v); s = sustain.get (v); }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            const float x = std::abs (0.5f * (l[i] + r[i]));
            fast += (x > fast ? speed[0] : speed[1]) * (x - fast);
            slow += (x > slow ? speed[2] : speed[3]) * (x - slow);
            const float g = std::clamp (1.0f + a * std::min (1.0f, std::max (0.0f, fast - slow) * 10.0f) + s * std::min (1.0f, slow * 5.0f), 0.0f, 4.0f);
            l[i] *= g;
            r[i] *= g;
        }
    }
    Setting attack, sustain;
    std::array<float, 4> speed;
    float a = 0.0f, s = 0.0f, fast = 0.0f, slow = 0.0f;
};

struct SubStage : Rated
{
    SubStage (double sr, const var& params, const var& step) : Rated (sr), amount (params, step["amt"], 0, 1), octave (params, step["oct"], 0, 1)
    {
        low.setCutoff (180.0, sr);
        low2.setCutoff (180.0, sr);
        follow = smoothingFor (0.004, sr);
        gain.prepare (0.02, sr);
    }
    void reset() override    { period = 0.0f; envelope = 0.0f; }
    void update (const float* v, const int*, const PlayContext&) override    { gain.set (amount.get (v)); divide = octave.get (v) > 0.5f ? 4.0f : 2.0f; }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            const float x = low2.process (low.process (0.5f * (l[i] + r[i])));
            if (before <= 0.0f && x > 0.0f)
            {
                if (since > rate / 400.0 && since < rate / 25.0)
                    period = period <= 0.0f ? (float) since : period * 0.6f + (float) since * 0.4f;
                since = 0;
            }
            ++since;
            before = x;
            envelope += follow * (std::abs (x) - envelope);
            if (period > 0.0f)
                phase += 1.0 / (period * divide);
            phase -= std::floor (phase);
            l[i] = r[i] = (float) std::sin (phase * 2.0 * kPi) * std::min (0.9f, envelope * 3.0f) * gain.next();
        }
    }
    Setting amount, octave;
    Smooth gain;
    OnePole low, low2;
    float follow, before = 0.0f, envelope = 0.0f, period = 0.0f, divide = 2.0f;
    int since = 0;
    double phase = 0.0;
};

struct DoublerStage : Rated
{
    DoublerStage (double sr, const var& params, const var& step) : Rated (sr), detune (params, step["detune"], 0, 1), spread (params, step["spread"], 0.011f, 0.039f)
    {
        for (auto& line : lines)
            line.prepare (0.09, sr);
        base.prepare (0.05, sr);
        swing.prepare (0.05, sr);
    }
    void reset() override    { for (auto& line : lines) line.clear(); }
    void update (const float* v, const int*, const PlayContext&) override
    {
        const float d = detune.get (v);
        base.set (spread.get (v) * (float) rate);
        swing.set (d * 0.004f * (float) rate);
        advance = (0.15 + d * 1.4) / rate;
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            const float mono = 0.5f * (l[i] + r[i]);
            lines[0].write (mixLinear (l[i], mono, 0.5f));
            lines[1].write (mixLinear (r[i], mono, 0.5f));
            phase += advance;
            const float b = base.next(), s = swing.next();
            l[i] = lines[0].read (b + std::sin (phase * 2.0 * kPi) * s);
            r[i] = lines[1].read (b * 1.35 + std::sin (phase * 2.0 * kPi * 0.83 + 1.7) * s);
        }
    }
    Setting detune, spread;
    Smooth base, swing;
    double phase = 0.0, advance = 0.0;
    std::array<Delay, 2> lines;
};

/** Pitch shift by a set interval, or to the nearest note of a scale. */
struct PitchStage : Rated
{
    PitchStage (double sr, const var& params, const var& step) : Rated (sr), tuning (step["op"].toString() == "tune")
    {
        semitones = ranged (params, step, "semi", "range", -12.0f, 12.0f, Setting::Law::linear, 0.0f);
        window = { params, step["window"], 0.02f, 0.12f, Setting::Law::linear, 0.045f };
        speed = { params, step["speed"], 0.0f, 0.25f, Setting::Law::squared };
        root  = { params, step["root"], 0.0f, 11.0f };
        scale = { params, step["scale"], 0.0f, 1.0f };
        amount = { params, step["amt"], 0.0f, 1.0f, Setting::Law::linear, 1.0f };
        tracker.prepare (sr);
        shifter.prepare (sr);
    }
    void reset() override    { tracker.reset(); shifter.reset(); correction = 0.0f; }
    void update (const float* v, const int*, const PlayContext&) override
    {
        fixed = semitones.get (v);
        slice = window.get (v);
        glide = smoothingFor (speed.get (v), rate);
        key = juce::roundToInt (root.get (v));
        minor = scale.get (v) > 0.5f;
        strength = amount.get (v);
    }
    void process (float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            tracker.push (0.5f * (l[i] + r[i]));
            const float hz = tracker.getFrequency();
            float shift = fixed;
            if (tuning)
            {
                const float note = hz > 0.0f ? frequencyToNote (hz) : 0.0f;
                const float target = hz > 0.0f ? (snapToScale (note, key, minor) - note) * strength : 0.0f;
                correction += glide * (target - correction);
                shift = correction;
            }
            if (std::abs (shift - lastShift) > 1.0e-4f)
            {
                lastShift = shift;
                ratio = std::exp2 (shift / 12.0);
            }
            shifter.process (l[i], r[i], ratio, hz, slice);
        }
    }
    bool tuning, minor = false;
    Setting semitones, window, speed, root, scale, amount;
    float fixed = 0.0f, slice = 0.045f, glide = 1.0f, strength = 1.0f, correction = 0.0f, lastShift = 0.0f;
    double ratio = 1.0;
    int key = 0;
    PitchTracker tracker;
    PitchShifter shifter;
};

//==============================================================================
std::unique_ptr<Stage> makeStage (double rate, const var& params, const var& step)
{
    const auto op = step["op"].toString();
    const auto is = [&op] (const char* name) { return op == name; };
    using Bank = FilterBankStage::Kind;

    if (is ("drive"))      return std::make_unique<GainStage> (rate, Setting { params, step["amt"], 1.0f, 1.0f + number (step, "max", 8.0f) });
    if (is ("polarity"))   return std::make_unique<GainStage> (rate, Setting { params, step["on"], 1.0f, -1.0f });
    if (is ("shape"))      return std::make_unique<ShapeStage> (rate, params, step);
    if (is ("clip"))       return std::make_unique<ClipStage> (rate, params, step);
    if (is ("biquad"))     return std::make_unique<FilterStage> (rate, params, step);
    if (is ("lattice"))    return std::make_unique<FilterBankStage> (rate, Bank::lattice, params, step);
    if (is ("formant"))    return std::make_unique<FilterBankStage> (rate, Bank::formant, params, step);
    if (is ("harmonics"))  return std::make_unique<FilterBankStage> (rate, Bank::harmonics, params, step);
    if (is ("tilt"))       return std::make_unique<FilterBankStage> (rate, Bank::tilt, params, step);
    if (is ("delay"))      return std::make_unique<DelayStage> (rate, params, step);
    if (is ("pingpong"))   return std::make_unique<PingPongStage> (rate, params, step);
    if (is ("chorus"))     return std::make_unique<ChorusStage> (rate, params, step);
    if (is ("phaser"))     return std::make_unique<PhaserStage> (rate, params, step);
    if (is ("reverb"))     return std::make_unique<ReverbStage> (rate, params, step);
    if (is ("comp"))       return std::make_unique<CompStage> (rate, params, step);
    if (is ("noise"))      return std::make_unique<NoiseStage> (rate, params, step);
    if (is ("pan"))        return std::make_unique<PanStage> (rate, params, step);
    if (is ("tremolo"))    return std::make_unique<TremoloStage> (rate, params, step);
    if (is ("width"))      return std::make_unique<WidthStage> (rate, params, step, false);
    if (is ("monoLow"))    return std::make_unique<WidthStage> (rate, params, step, true);
    if (is ("crossover"))  return std::make_unique<CrossoverStage> (rate, params, step);
    if (is ("pump"))       return std::make_unique<RhythmStage> (rate, false, params, step);
    if (is ("gate"))       return std::make_unique<RhythmStage> (rate, true, params, step);
    if (is ("crush"))      return std::make_unique<CrushStage> (rate, params, step);
    if (is ("grain"))      return std::make_unique<GrainStage> (rate, params, step);
    if (is ("glitch"))     return std::make_unique<GlitchStage> (rate, params, step);
    if (is ("transient"))  return std::make_unique<TransientStage> (rate, params, step);
    if (is ("sub"))        return std::make_unique<SubStage> (rate, params, step);
    if (is ("doubler"))    return std::make_unique<DoublerStage> (rate, params, step);
    if (is ("shift") || is ("tune"))  return std::make_unique<PitchStage> (rate, params, step);
    jassertfalse;
    return nullptr;
}

class KilnMachine : public DeviceProcessor
{
public:
    KilnMachine (double rate, const var& machine)
        : mixParam (paramIndex (machine["params"], "mix")), trim (juce::Decibels::decibelsToGain (number (machine, "level", 0.0f)))
    {
        for (const auto& step : *machine["chain"].getArray())
        {
            if (auto stage = makeStage (rate, machine["params"], step))
                stages.push_back (std::move (stage));
            // Echoes and tails don't line up with the dry sound, so they blend by power. Everything else blends by level.
            for (const char* op : { "delay", "pingpong", "reverb", "grain", "doubler", "chorus", "shift", "sub" })
                byPower = byPower || step["op"].toString() == op;
        }
        onTop = machine["add"];
        dryGain.prepare (0.01, rate);
        wetGain.prepare (0.01, rate);
    }

    void reset() override    { for (auto& stage : stages) stage->reset(); }

    void process (float* l, float* r, int n, const float* values, const int* steps, const PlayContext& context) noexcept override
    {
        std::array<float, kMaxBlock> dryL, dryR;
        std::copy_n (l, n, dryL.data());
        std::copy_n (r, n, dryR.data());
        float boost = 1.0f;
        for (auto& stage : stages)
        {
            stage->update (values, steps, context);
            stage->process (l, r, n);
            boost *= stage->boost();
        }
        // Take back most of the loudness that drive and compression add, so harder doesn't just mean louder.
        const float level = trim * std::pow (std::max (boost, 0.1f), -0.65f);
        const float mix = mixParam >= 0 ? values[mixParam] : 1.0f, angle = mix * 1.5707963f;
        dryGain.set (onTop ? 1.0f : byPower ? std::cos (angle) : 1.0f - mix);
        wetGain.set ((byPower ? std::sin (angle) : mix) * level);
        for (int i = 0; i < n; ++i)
        {
            const float d = dryGain.next(), w = wetGain.next();
            l[i] = l[i] * w + dryL[(size_t) i] * d;
            r[i] = r[i] * w + dryR[(size_t) i] * d;
        }
    }

private:
    std::vector<std::unique_ptr<Stage>> stages;
    int mixParam;
    float trim;
    bool byPower = false, onTop = false;   // onTop: the effect is added to the full dry sound
    Smooth dryGain, wetGain;
};

//==============================================================================
juce::String percent (float v)    { return juce::String (juce::roundToInt (v * 100.0f)) + "%"; }

juce::String beats (float length)
{
    static const std::pair<float, const char*> names[] = { { 0.125f, "1/32" }, { 1.0f / 6.0f, "1/16 T" }, { 0.25f, "1/16" }, { 1.0f / 3.0f, "1/8 T" }, { 0.375f, "1/16 D" },
                                                           { 0.5f, "1/8" }, { 0.75f, "1/8 D" }, { 1.0f, "1/4" }, { 1.5f, "1/4 D" }, { 2.0f, "1/2" } };
    for (const auto& [value, name] : names)
        if (std::abs (value - length) < 0.01f)
            return name;
    return {};
}

/** Shows real units where a knob has one clear meaning, and a percentage otherwise. */
void describe (DeviceParam& param, const var& params, const var& chain)
{
    using Text = std::function<juce::String (float)>;
    const auto with = [] (Setting s, Text format) { return Text { [s, format] (float v) { return format (s.map (v)); } }; };
    const Text hertz = [] (float hz) { return hz >= 1000.0f ? juce::String (hz / 1000.0f, hz < 10000.0f ? 2 : 1) + " kHz" : juce::String (juce::roundToInt (hz)) + " Hz"; };
    const Text decibels = [] (float db) { return (db > 0.05f ? "+" : "") + juce::String (db, 1) + " dB"; };

    std::vector<Text> meanings;
    for (const auto& step : *chain.getArray())
    {
        const auto op = step["op"].toString();
        for (const auto& property : step.getDynamicObject()->getProperties())
            if (property.value.isString() && property.value.toString() == param.id && property.name != juce::Identifier ("op") && property.name != juce::Identifier ("type"))
            {
                const auto key = property.name.toString();
                Text text;
                if (key == "freq")
                    text = with (ranged (params, step, "freq", "range", 20.0f, 18000.0f, op == "biquad" ? lawFrom (step) : Setting::Law::exponential, 0.0f), hertz);
                else if (key == "gainParam")
                    text = with (ranged (params, step, "gainParam", "gainRange", 0.0f, 8.0f, Setting::Law::linear, 0.0f), decibels);
                else if (key == "thresh")
                    text = with ({ params, step[key.toRawUTF8()], -36.0f, -6.0f }, decibels);
                else if (key == "semi")
                    text = with (ranged (params, step, "semi", "range", -12.0f, 12.0f, Setting::Law::linear, 0.0f),
                                 [] (float s) { return (s > 0.05f ? "+" : "") + juce::String (s, 1) + " st"; });
                else if (key == "pitch")
                    text = with ({ params, step["pitch"], -24.0f, 24.0f }, [] (float s) { return (s > 0.05f ? "+" : "") + juce::String (s, 1) + " st"; });
                else if (key == "time" && op == "pingpong")
                    text = [] (float v) { return beats (pick (kPingBeats, v)); };
                else if (key == "time" && (bool) step["sync"])
                    text = [] (float v) { return beats (pick (kDelayBeats, v)); };
                else if (key == "time")
                    text = with (ranged (params, step, "time", "range", 0.0f, 1.0f, Setting::Law::linear, 0.0f), [] (float ms) { return juce::String (ms, ms < 10.0f ? 1 : 0) + " ms"; });
                else if (key == "div")
                    text = [] (float v) { return beats (pick (kSliceBeats, v)); };
                else if (key == "root" && op == "tune")
                    text = [] (float v) { return juce::MidiMessage::getMidiNoteName (juce::roundToInt (v * 11.0f), true, false, 0); };
                else if (key == "scale")
                    text = [] (float v) { return juce::String (v > 0.5f ? "Minor" : "Major"); };
                else if (key == "bits")
                    text = with ({ params, step["bits"], 2.0f, 14.0f }, [] (float b) { return juce::String (b, 1) + " bit"; });
                else if (key == "freeze" || key == "trig" || (key == "on" && op == "polarity"))
                    text = [] (float v) { return juce::String (v > 0.5f ? "On" : "Off"); };
                else if (key == "flavor")
                    text = [] (float v) { return juce::String (v < 0.16f ? "Stutter" : v < 0.32f ? "Reverse" : v < 0.48f ? "Half" : v < 0.64f ? "Brake" : v < 0.8f ? "Rise" : v < 0.92f ? "Crush" : "Mute"); };
                if (key == "time" || key == "div")
                    param.choices = op == "pingpong" ? (int) kPingBeats.size() : key == "div" ? (int) kSliceBeats.size() : (bool) step["sync"] ? (int) kDelayBeats.size() : 0;
                if (key == "root" && op == "tune")
                    param.choices = 12;
                if (key == "scale" || key == "freeze" || key == "trig" || (key == "on" && op == "polarity"))
                    param.choices = 2;
                meanings.push_back (text);
            }
    }
    param.text = meanings.size() == 1 && meanings.front() != nullptr ? meanings.front() : Text (percent);
    if (meanings.size() != 1 && param.choices > 0 && param.choices != 2)
        param.choices = 0;
}

} // namespace

void addKilnMachines (std::vector<DeviceInfo>& list)
{
    const auto machines = juce::JSON::parse (juce::String::fromUTF8 (RootData::kilneffects_json, RootData::kilneffects_jsonSize));
    jassert (machines.isArray());
    static const std::pair<const char*, const char*> sections[] = { { "lab", "Lab" }, { "rap", "Rap" }, { "house", "House" }, { "pop", "Pop" }, { "vox", "Vocal" } };

    for (const auto& machine : *machines.getArray())
    {
        DeviceInfo info;
        info.id = "kiln." + machine["id"].toString();
        info.name = machine["name"].toString();
        info.module = "kiln";
        info.category = machine["category"].toString();
        info.blurb = machine["blurb"].toString();
        info.number = machine["num"];
        for (const auto& [id, name] : sections)
            if (machine["section"].toString() == id)
                info.section = name;
        for (const auto& p : *machine["params"].getArray())
        {
            DeviceParam param;
            param.id = p["id"].toString();
            param.label = p["label"].toString();
            param.initial = p["def"];
            describe (param, machine["params"], machine["chain"]);
            info.params.push_back (std::move (param));
        }
        if (const auto* steps = machine["steps"].getArray())
            for (const auto& step : *steps)
                info.steps.push_back (step);
        info.cycleSteps = machine["stepMode"].toString() == "cycle";
        if (const auto* pads = machine["pads"].getArray())
            for (const auto& pad : *pads)
                info.pads.push_back ({ pad["label"].toString(), pad["param"].toString(), (float) pad["on"] });
        info.create = [machine] (double rate) { return std::make_unique<KilnMachine> (rate, machine); };
        list.push_back (std::move (info));
    }
}

} // namespace root
