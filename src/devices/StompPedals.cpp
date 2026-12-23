#include "StompMachines.h"
#include "Ranges.h"
#include "Tubes.h"

namespace root
{

using namespace dsp;

namespace
{

float gainOf (float db)    { return std::pow (10.0f, db * 0.05f); }

/** Turns 0-to-1 knob positions into real units. */
template <size_t Count>
struct Reader
{
    const std::array<ParamRange, Count>& ranges;
    const float* values;
    float operator() (int knob) const    { return ranges[(size_t) knob].get (values[knob]); }
    int choice (int knob) const          { return ranges[(size_t) knob].choice (values[knob]); }
};
template <size_t Count>
Reader (const std::array<ParamRange, Count>&, const float*) -> Reader<Count>;

constexpr const char* kTimeNames = "Free|1/16|1/8T|1/8|1/8 dot|1/4|1/4 dot|1/2";
constexpr std::array<double, 8> kTimeBeats { 0.0, 0.25, 1.0 / 3.0, 0.5, 0.75, 1.0, 1.5, 2.0 };

/** A slow wave, either at its own speed or in time with the song. */
struct Swing
{
    double phase = 0.0;
    void next (double hz, double rate)    { phase += hz / rate; phase -= std::floor (phase); }
    void lock (const PlayContext& context, double beats)
    {
        if (context.playing && beats > 0.0)
            phase = context.beat / beats - std::floor (context.beat / beats);
    }
    float sine (double offset = 0.0) const    { return (float) std::sin ((phase + offset) * 2.0 * kPi); }
};

/** Finds the note of anything from a five-string bass to the top of a guitar. */
class StringTracker
{
public:
    void prepare (double rate)    { normal.prepare (rate); deep.prepare (rate, true); }
    void reset()                  { normal.reset(); deep.reset(); }
    bool push (float x)
    {
        deep.push (x);
        return normal.push (x);
    }
    float getFrequency() const
    {
        const float low = deep.getFrequency();
        return low > 0.0f && low < 75.0f ? low : normal.getFrequency();
    }

private:
    PitchTracker normal, deep;
};

//==============================================================================
/** Only the middle of the sound is driven, and the clean sound runs alongside, so chords stay clear. */
class Overdrive : public DeviceProcessor
{
public:
    enum Knob { drive, tone, level };
    static constexpr std::array<ParamRange, 3> kRanges {{ { "drive", "Drive", 0.0f, 40.0f, 1.0f, 16.0f, "dB" }, { "tone", "Tone", 0.0f, 1.0f, 1.0f, 0.5f, "%" }, { "level", "Level", -30.0f, 12.0f, 1.0f, -6.0f, "dB" } }};
    explicit Overdrive (double r) : rate (r)
    {
        for (auto& o : over) o.prepare();
        for (auto& c : thin) c.set (720.0, rate);
        for (auto& c : dark) c.setCutoff (5200.0, rate * 4.0);
    }
    void reset() override    { for (auto& o : over) o.reset(); for (auto& c : thin) c.state = 0.0f; for (auto& c : dark) c.state = 0.0f; low.reset(); high.reset(); }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        const float gain = gainOf (get (drive) + 6.0f), out = gainOf (get (level)), t = get (tone);
        low.set (FilterType::lowpass, 900.0 * std::pow (9.0, t), 0.6, 0.0, rate);
        high.set (FilterType::highshelf, 1800.0, 0.7, -4.0 + 10.0 * t, rate);
        for (int ch = 0; ch < 2; ++ch)
        {
            float* x = ch == 0 ? left : right;
            for (int i = 0; i < n; ++i)
            {
                const float mids = thin[(size_t) ch].process (x[i]) * gain;
                const float wet = over[(size_t) ch].process (mids, [&] (float s) { return dark[(size_t) ch].process (softClip (s)); });
                x[i] = high.process (low.process (0.55f * wet + 0.7f * x[i], ch), ch) * out * 1.4f;
            }
        }
    }

private:
    const double rate;
    std::array<Oversampler, 2> over;
    std::array<Coupling, 2> thin;
    std::array<OnePole, 2> dark;
    Biquad low, high;
};

/** Two transistors pushed as far as they'll go. Starve cuts their power until notes choke and spit. */
class Fuzz : public DeviceProcessor
{
public:
    enum Knob { fuzz, tone, starve, level };
    static constexpr std::array<ParamRange, 4> kRanges {{ { "fuzz", "Fuzz", 6.0f, 60.0f, 1.0f, 38.0f, "dB" }, { "tone", "Tone", 0.0f, 1.0f, 1.0f, 0.5f, "%" }, { "starve", "Starve", 0.0f, 1.0f, 1.0f, 0.0f, "%" }, { "level", "Level", -30.0f, 12.0f, 1.0f, -10.0f, "dB" } }};
    explicit Fuzz (double r) : rate (r)
    {
        for (auto& o : over) o.prepare();
        for (auto& c : in) c.set (60.0, rate);
        for (auto& c : out) c.set (25.0, rate);
        for (auto* list : { &dull, &dark }) for (auto& c : *list) c.setCutoff (5000.0, rate * 4.0);
    }
    void reset() override
    {
        for (auto& o : over) o.reset();
        for (auto* list : { &in, &out }) for (auto& c : *list) c.state = 0.0f;
        for (auto* list : { &dull, &dark }) for (auto& c : *list) c.state = 0.0f;
        low.reset(); high.reset(); soft.reset();
        envelope = {};
    }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        const float gain = gainOf (get (fuzz)), volume = gainOf (get (level)), t = get (tone), hungry = get (starve);
        low.set (FilterType::lowpass, 480.0, 0.6, 0.0, rate);
        high.set (FilterType::highpass, 1100.0, 0.6, 0.0, rate);
        soft.set (FilterType::lowpass, 7000.0, 0.6, 0.0, rate);
        const float fall = smoothingFor (0.05, rate);
        for (int ch = 0; ch < 2; ++ch)
        {
            float* x = ch == 0 ? left : right;
            auto& follow = envelope[(size_t) ch];
            for (int i = 0; i < n; ++i)
            {
                const float y = in[(size_t) ch].process (x[i]);
                follow += (std::abs (y) > follow ? 0.05f : fall) * (std::abs (y) - follow);
                // The louder it has been, the further off centre it sits: that's where the octave-like rasp comes from.
                const float bias = 0.25f + std::min (0.5f, follow * 2.0f), dead = hungry * 0.09f;
                const float wet = over[(size_t) ch].process (y, [&] (float s)
                {
                    s = s > dead ? s - dead : s < -dead ? s + dead : 0.0f;
                    const float first = softClip (dull[(size_t) ch].process (s) * std::sqrt (gain) * 1.6f + bias) - softClip (bias);
                    return std::clamp (dark[(size_t) ch].process (first) * std::sqrt (gain) * 1.6f, -0.75f, 1.0f);
                });
                const float body = out[(size_t) ch].process (wet);
                x[i] = soft.process (low.process (body, ch) * (1.0f - t) * 1.5f + high.process (body, ch) * t * 1.3f + body * 0.22f, ch) * volume;
            }
        }
    }

private:
    const double rate;
    std::array<Oversampler, 2> over;
    std::array<Coupling, 2> in, out;
    std::array<OnePole, 2> dull, dark;
    std::array<float, 2> envelope {};
    Biquad low, high, soft;
};

/** Hard diodes to ground: tight, loud and even. */
class Distortion : public DeviceProcessor
{
public:
    enum Knob { gain, bass, mids, bite, level };
    static constexpr std::array<ParamRange, 5> kRanges {{ { "gain", "Gain", 6.0f, 60.0f, 1.0f, 32.0f, "dB" }, { "bass", "Bass", -12.0f, 12.0f, 1.0f, 0.0f, "dB" }, { "mids", "Mids", -14.0f, 14.0f, 1.0f, 0.0f, "dB" },
                                                         { "bite", "Bite", 1200.0f, 9000.0f, 0.5f, 4200.0f, "Hz" }, { "level", "Level", -30.0f, 12.0f, 1.0f, -10.0f, "dB" } }};
    explicit Distortion (double r) : rate (r)
    {
        for (auto& o : over) o.prepare();
        for (auto& c : in) c.set (140.0, rate);
        for (auto& c : out) c.set (20.0, rate);
    }
    void reset() override
    {
        for (auto& o : over) o.reset();
        for (auto* list : { &in, &out }) for (auto& c : *list) c.state = 0.0f;
        low.reset(); mid.reset(); top.reset();
    }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        const float push = gainOf (get (gain)), volume = gainOf (get (level));
        low.set (FilterType::lowshelf, 160.0, 0.7, get (bass), rate);
        mid.set (FilterType::peaking, 750.0, 0.8, get (mids), rate);
        top.set (FilterType::lowpass, get (bite), 0.65, 0.0, rate);
        for (int ch = 0; ch < 2; ++ch)
        {
            float* x = ch == 0 ? left : right;
            for (int i = 0; i < n; ++i)
            {
                const float wet = over[(size_t) ch].process (in[(size_t) ch].process (x[i]) * push, [] (float s)
                {
                    const float s2 = s * s;
                    return s / std::sqrt (std::sqrt (1.0f + s2 * s2));   // straight for longer than a tube, then a sharp corner
                });
                x[i] = top.process (mid.process (low.process (out[(size_t) ch].process (wet), ch), ch), ch) * volume * 0.6f;
            }
        }
    }

private:
    const double rate;
    std::array<Oversampler, 2> over;
    std::array<Coupling, 2> in, out;
    Biquad low, mid, top;
};

/** Louder and a little brighter, for pushing an amp. */
class Boost : public DeviceProcessor
{
public:
    enum Knob { boost, bright, warm };
    static constexpr std::array<ParamRange, 3> kRanges {{ { "boost", "Boost", 0.0f, 24.0f, 1.0f, 4.0f, "dB" }, { "bright", "Bright", 0.0f, 10.0f, 1.0f, 2.0f, "dB" }, { "warm", "Warmth", 0.0f, 1.0f, 1.0f, 0.25f, "%" } }};
    explicit Boost (double r) : rate (r)    { for (auto& o : over) o.prepare(); for (auto& c : out) c.set (12.0, rate); }
    void reset() override    { for (auto& o : over) o.reset(); shelf.reset(); for (auto& c : out) c.state = 0.0f; }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        const float push = gainOf (get (boost)), amount = 0.15f + get (warm) * 0.9f;
        shelf.set (FilterType::highshelf, 1600.0, 0.7, get (bright), rate);
        for (int ch = 0; ch < 2; ++ch)
        {
            float* x = ch == 0 ? left : right;
            for (int i = 0; i < n; ++i)
                x[i] = out[(size_t) ch].process (over[(size_t) ch].process (shelf.process (x[i], ch) * push, [amount] (float s) { return tube (s * amount) / amount; }));
        }
    }

private:
    const double rate;
    std::array<Oversampler, 2> over;
    std::array<Coupling, 2> out;
    Biquad shelf;
};

class Squeeze : public DeviceProcessor
{
public:
    enum Knob { sustain, attack, blend, level };
    static constexpr std::array<ParamRange, 4> kRanges {{ { "sustain", "Sustain", 0.0f, 1.0f, 1.0f, 0.5f, "%" }, { "attack", "Attack", 0.001f, 0.06f, 0.5f, 0.012f, "s" }, { "blend", "Blend", 0.0f, 1.0f, 1.0f, 1.0f, "%" }, { "level", "Level", -18.0f, 18.0f, 1.0f, 0.0f, "dB" } }};
    explicit Squeeze (double r) : rate (r) {}
    void reset() override    { compressor.reset(); envelope = 0.0f; for (auto& s : shown) s = 0.0f; }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        const float amount = get (sustain), threshold = -14.0f - 28.0f * amount, ratio = 3.0f + 7.0f * amount;
        const float makeup = gainOf (-0.45f * Compressor::curve (-12.0f, threshold, ratio, 8.0f)), wet = get (blend), out = gainOf (get (level));
        const float rise = smoothingFor (get (attack), rate), fall = smoothingFor (0.18, rate), hold = smoothingFor (0.008, rate);
        for (int i = 0; i < n; ++i)
        {
            const float now = std::max (std::abs (left[i]), std::abs (right[i]));
            envelope = now > envelope ? now : envelope + hold * (now - envelope);
            const float gain = mixLinear (1.0f, compressor.next (envelope, threshold, ratio, 8.0f, rise, fall) * makeup, wet) * out;
            left[i] *= gain;
            right[i] *= gain;
        }
        shown[0].store (compressor.reduction, std::memory_order_relaxed);
    }

private:
    const double rate;
    Compressor compressor;
    float envelope = 0.0f;
};

class Gate : public DeviceProcessor
{
public:
    enum Knob { threshold, release };
    static constexpr std::array<ParamRange, 2> kRanges {{ { "threshold", "Threshold", -80.0f, -20.0f, 1.0f, -44.0f, "dB" }, { "release", "Release", 0.02f, 0.8f, 0.5f, 0.12f, "s" } }};
    explicit Gate (double r) : rate (r) {}
    void reset() override    { gain = 0.0f; envelope = 0.0f; held = 0; }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        const float open = gainOf (get (threshold)), shut = open * 0.6f, fall = smoothingFor (get (release), rate), rise = smoothingFor (0.0008, rate), slow = smoothingFor (0.012, rate);
        for (int i = 0; i < n; ++i)
        {
            const float now = std::max (std::abs (left[i]), std::abs (right[i]));
            envelope = now > envelope ? now : envelope + slow * (now - envelope);
            if (envelope > open)
                held = (int) (0.03 * rate);
            else if (envelope < shut && held > 0)
                --held;
            const float target = held > 0 ? 1.0f : 0.0f;
            gain += (target > gain ? rise : fall) * (target - gain);
            left[i] *= gain;
            right[i] *= gain;
        }
        shown[0].store (gain, std::memory_order_relaxed);
    }

private:
    const double rate;
    float gain = 0.0f, envelope = 0.0f;
    int held = 0;
};

class Wah : public DeviceProcessor
{
public:
    enum Knob { mode, pedal, range, peak, level };
    static constexpr std::array<ParamRange, 5> kRanges {{ choiceRange ("mode", "Mode", 3, 1, "Pedal|Touch|Swing"), { "pedal", "Pedal", 0.0f, 1.0f, 1.0f, 0.3f, "%" }, { "range", "Range", 0.0f, 1.0f, 1.0f, 0.65f, "%" },
                                                         { "peak", "Peak", 1.5f, 10.0f, 0.6f, 4.0f, "" }, { "level", "Level", -18.0f, 12.0f, 1.0f, 0.0f, "dB" } }};
    explicit Wah (double r) : rate (r) {}
    void reset() override    { filter.reset(); envelope = 0.0f; place = 0.3f; }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext& context) noexcept override
    {
        const Reader get { kRanges, v };
        const int how = get.choice (mode);
        const float base = get (pedal), wide = get (range), q = get (peak), out = gainOf (get (level) + 2.0f);
        for (int i = 0; i < n; ++i)
        {
            const float now = std::max (std::abs (left[i]), std::abs (right[i]));
            envelope += (now > envelope ? smoothingFor (0.004, rate) : smoothingFor (0.14, rate)) * (now - envelope);
        }
        swing.lock (context, 1.0);
        swing.next (context.bpm / 60.0 * n, rate);
        const float target = how == 0 ? base : how == 1 ? base + wide * std::min (1.0f, std::sqrt (envelope) * 1.7f) : base + wide * (0.5f - 0.5f * (float) std::cos (swing.phase * 2.0 * kPi));
        place += smoothingFor (0.012, rate / n) * (std::clamp (target, 0.0f, 1.0f) - place);
        filter.set (FilterType::bandpass, 340.0 * std::pow (7.0, place), q, 0.0, rate);
        shown[0].store (place, std::memory_order_relaxed);
        for (int ch = 0; ch < 2; ++ch)
            for (int i = 0; float* x = ch == 0 ? left : right; ++i)
            {
                if (i >= n)
                    break;
                x[i] = (filter.process (x[i], ch) * (1.3f + 0.12f * q) + 0.08f * x[i]) * out;
            }
    }

private:
    const double rate;
    Biquad filter;
    Swing swing;
    float envelope = 0.0f, place = 0.3f;
};

/** Chorus and flanger are the same circuit with different delays. */
template <bool Flanger>
class Moving : public DeviceProcessor
{
public:
    enum Knob { speed, depth, feedback, blend };
    static constexpr std::array<ParamRange, 4> kRanges {{ { "rate", "Rate", 0.05f, 8.0f, 0.4f, Flanger ? 0.25f : 0.8f, "Hz" }, { "depth", "Depth", 0.0f, 1.0f, 1.0f, Flanger ? 0.7f : 0.5f, "%" },
                                                         { "feedback", Flanger ? "Jet" : "Colour", 0.0f, Flanger ? 0.93f : 0.5f, 1.0f, Flanger ? 0.6f : 0.0f, "%" }, { "mix", "Mix", 0.0f, 1.0f, 1.0f, 0.5f, "%" } }};
    explicit Moving (double r) : rate (r)    { for (auto& l : lines) l.prepare (0.05, rate); wide.prepare (0.05, rate); }
    void reset() override    { for (auto& l : lines) l.clear(); back = {}; }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        const double hz = get (speed);
        const float again = get (feedback), wet = get (blend);
        wide.set (get (depth));
        for (int i = 0; i < n; ++i)
        {
            swing.next (hz, rate);
            const float amount = wide.next();
            const auto time = [&] (double offset)
            {
                const double wave = swing.sine (offset);
                return rate * (Flanger ? 0.0004 + 0.0028 * amount * (1.0 + wave) : 0.007 + 0.0045 * amount * (1.0 + wave));
            };
            const float inL = left[i], inR = right[i];
            lines[0].write (inL + again * back[0]);
            lines[1].write (inR + again * back[1]);
            back[0] = softClip (lines[0].read (time (0.0)));
            back[1] = softClip (lines[1].read (time (Flanger ? 0.12 : 0.25)));
            float wetL = back[0], wetR = back[1];
            if constexpr (! Flanger)   // a second voice, so it shimmers instead of wobbling
            {
                wetL = 0.7f * (wetL + lines[0].read (time (0.37) * 1.31));
                wetR = 0.7f * (wetR + lines[1].read (time (0.62) * 1.31));
            }
            left[i]  = inL * (1.0f - 0.5f * wet) + wetL * wet * 0.9f;
            right[i] = inR * (1.0f - 0.5f * wet) + wetR * wet * 0.9f;
        }
        shown[0].store (swing.sine(), std::memory_order_relaxed);
    }

private:
    const double rate;
    std::array<Delay, 2> lines;
    std::array<float, 2> back {};
    Smooth wide;
    Swing swing;
};

class Phaser : public DeviceProcessor
{
public:
    enum Knob { speed, depth, resonance, stages, blend };
    static constexpr std::array<ParamRange, 5> kRanges {{ { "rate", "Rate", 0.04f, 8.0f, 0.4f, 0.4f, "Hz" }, { "depth", "Depth", 0.0f, 1.0f, 1.0f, 0.75f, "%" }, { "resonance", "Swirl", 0.0f, 0.9f, 1.0f, 0.35f, "%" },
                                                         choiceRange ("stages", "Stages", 3, 0, "4|6|8"), { "mix", "Mix", 0.0f, 1.0f, 1.0f, 0.5f, "%" } }};
    explicit Phaser (double r) : rate (r) {}
    void reset() override    { state = {}; back = {}; }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        const int count = 4 + 2 * get.choice (stages);
        const float wide = get (depth), again = get (resonance), wet = get (blend);
        const double hz = get (speed);
        for (int i = 0; i < n; ++i)
        {
            swing.next (hz, rate);
            for (int ch = 0; ch < 2; ++ch)
            {
                float& x = (ch == 0 ? left : right)[i];
                const float centre = 220.0f * std::exp2 (wide * 4.2f * (0.5f + 0.5f * swing.sine (ch * 0.08)));
                const float t = (float) std::tan (kPi * std::min (0.45, centre / rate)), a = (t - 1.0f) / (t + 1.0f);
                float y = x + again * back[(size_t) ch];
                for (int s = 0; s < count; ++s)
                {
                    auto& z = state[(size_t) ch][(size_t) s];
                    const float out = a * y + z;
                    z = y - a * out;
                    y = out;
                }
                back[(size_t) ch] = softClip (y);
                x = x * (1.0f - 0.5f * wet) + y * wet * 0.8f;
            }
        }
        shown[0].store (swing.sine(), std::memory_order_relaxed);
    }

private:
    const double rate;
    std::array<std::array<float, 8>, 2> state {};
    std::array<float, 2> back {};
    Swing swing;
};

class Tremolo : public DeviceProcessor
{
public:
    enum Knob { sync, speed, depth, shape, spread };
    static constexpr std::array<ParamRange, 5> kRanges {{ choiceRange ("sync", "Time", 8, 0, kTimeNames), { "rate", "Rate", 0.5f, 14.0f, 0.6f, 5.0f, "Hz" }, { "depth", "Depth", 0.0f, 1.0f, 1.0f, 0.6f, "%" },
                                                         { "shape", "Chop", 0.0f, 1.0f, 1.0f, 0.15f, "%" }, { "spread", "Spread", 0.0f, 1.0f, 1.0f, 0.0f, "%" } }};
    explicit Tremolo (double r) : rate (r) {}
    void reset() override    { now = { 1.0f, 1.0f }; }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext& context) noexcept override
    {
        const Reader get { kRanges, v };
        const double beats = kTimeBeats[(size_t) get.choice (sync)], hz = beats > 0.0 ? context.bpm / 60.0 / beats : get (speed);
        const float deep = get (depth), chop = 1.0f + get (shape) * get (shape) * 24.0f, apart = get (spread) * 0.5f, quick = smoothingFor (0.0015, rate);
        swing.lock (context, beats);
        for (int i = 0; i < n; ++i)
        {
            const auto wave = [&] (double offset) { return 1.0f - deep * (0.5f - 0.5f * softClip (swing.sine (0.25 + offset) * chop * 1.2f) / softClip (chop * 1.2f)); };
            now[0] += quick * (wave (0.0) - now[0]);
            now[1] += quick * (wave (apart) - now[1]);
            left[i] *= now[0];
            right[i] *= now[1];
            swing.next (hz, rate);
        }
        shown[0].store (now[0], std::memory_order_relaxed);
    }

private:
    const double rate;
    Swing swing;
    std::array<float, 2> now { 1.0f, 1.0f };
};

/** A tape echo: every repeat is a little darker, softer and less steady than the one before. */
class TapeDelay : public DeviceProcessor
{
public:
    enum Knob { sync, time, repeats, tone, wobble, blend };
    static constexpr std::array<ParamRange, 6> kRanges {{ choiceRange ("sync", "Time", 8, 4, kTimeNames), { "time", "Free time", 0.03f, 1.2f, 0.5f, 0.35f, "s" }, { "repeats", "Repeats", 0.0f, 1.0f, 1.0f, 0.4f, "%" },
                                                         { "tone", "Tone", 800.0f, 9000.0f, 0.5f, 3200.0f, "Hz" }, { "wobble", "Wobble", 0.0f, 1.0f, 1.0f, 0.25f, "%" }, { "mix", "Mix", 0.0f, 1.0f, 1.0f, 0.35f, "%" } }};
    explicit TapeDelay (double r) : rate (r)
    {
        for (auto& l : lines) l.prepare (4.2, rate);
        for (auto& c : thin) c.set (110.0, rate);
        distance.prepare (0.12, rate);
    }
    void reset() override    { for (auto& l : lines) l.clear(); for (auto& c : thin) c.state = 0.0f; for (auto& d : dark) d.state = 0.0f; back = {}; distance.fresh = true; }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext& context) noexcept override
    {
        const Reader get { kRanges, v };
        const double beats = kTimeBeats[(size_t) get.choice (sync)];
        distance.set ((float) (std::min (4.0, beats > 0.0 ? beats * 60.0 / context.bpm : (double) get (time)) * rate));
        const float again = get (repeats) * 0.96f, wet = get (blend), shake = get (wobble) * (float) rate * 0.0011f;
        for (auto& d : dark)
            d.setCutoff (get (tone), rate);
        for (int i = 0; i < n; ++i)
        {
            slow.next (0.7, rate);
            fast.next (5.3, rate);
            const double away = distance.next() + shake * (1.2 + slow.sine() + 0.18 * fast.sine());
            for (int ch = 0; ch < 2; ++ch)
            {
                float& x = (ch == 0 ? left : right)[i];
                auto& line = lines[(size_t) ch];
                line.write (softClip (x + again * back[(size_t) ch]));
                const float echo = thin[(size_t) ch].process (dark[(size_t) ch].process (line.read (away - 1.0)));
                back[(size_t) ch] = echo * 1.06f;
                x += echo * wet * 1.2f;
            }
        }
    }

private:
    const double rate;
    std::array<Delay, 2> lines;
    std::array<Coupling, 2> thin;
    std::array<OnePole, 2> dark;
    std::array<float, 2> back {};
    Smooth distance;
    Swing slow, fast;
};

/** Steel springs: high notes take longer to travel along the coil than low ones, which makes the drip. */
class Spring : public DeviceProcessor
{
public:
    enum Knob { dwell, decay, tone, blend };
    static constexpr std::array<ParamRange, 4> kRanges {{ { "dwell", "Dwell", 0.0f, 1.0f, 1.0f, 0.4f, "%" }, { "decay", "Decay", 0.6f, 4.5f, 0.6f, 2.0f, "s" }, { "tone", "Tone", 1200.0f, 5000.0f, 1.0f, 3200.0f, "Hz" }, { "mix", "Mix", 0.0f, 1.0f, 1.0f, 0.3f, "%" } }};
    explicit Spring (double r) : rate (r)
    {
        for (auto& c : coils) c.line.prepare (0.12, rate);
        for (auto& s : stretch) s = std::max (1, (int) std::lround (rate / 48000.0 * 4.0));
    }
    void reset() override
    {
        for (auto& c : coils) { c.line.clear(); c.pipes = {}; c.damp.state = 0.0f; c.thin.state = 0.0f; }
        band.reset(); position = 0;
    }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        const float push = 1.0f + 5.0f * get (dwell), wet = get (blend) * (1.15f - 0.55f * get (dwell));
        static constexpr std::array<double, 3> kLengths { 0.0331, 0.0412, 0.0373 };
        band.set (FilterType::bandpass, 900.0, 0.35, 0.0, rate);
        for (size_t c = 0; c < coils.size(); ++c)
        {
            coils[c].damp.setCutoff (get (tone), rate);
            coils[c].thin.set (130.0, rate);
            coils[c].keep = (float) std::pow (10.0, -3.0 * (kLengths[c] + 0.008) / get (decay));
        }
        for (int i = 0; i < n; ++i)
        {
            const float in = softClip (band.process (0.5f * (left[i] + right[i]), 0) * push) * 0.6f;
            wander.next (0.9, rate);
            std::array<float, 3> out;
            for (size_t c = 0; c < coils.size(); ++c)
            {
                auto& coil = coils[c];
                float x = in - coil.keep * coil.damp.process (coil.line.read (kLengths[c] * rate + 2.0 * wander.sine ((double) c * 0.33)));
                x = coil.thin.process (x);
                const int reach = stretch[c];
                for (auto& pipe : coil.pipes)   // an all-pass over a few samples at a time bends the middle of the range most
                {
                    const auto slot = (size_t) (position % reach);
                    const float y = 0.62f * x + pipe[slot];
                    pipe[slot] = x - 0.62f * y;
                    x = y;
                }
                coil.line.write (x);
                out[c] = x;
            }
            ++position;
            left[i]  += (out[0] + 0.7f * out[2]) * wet;
            right[i] += (out[1] + 0.7f * out[2]) * wet;
        }
    }

private:
    struct Coil
    {
        Delay line;
        std::array<std::array<float, 20>, 22> pipes {};
        OnePole damp;
        Coupling thin;
        float keep = 0.6f;
    };
    const double rate;
    std::array<Coil, 3> coils;
    std::array<int, 3> stretch {};
    Biquad band;
    Swing wander;
    int position = 0;
};

class Octaver : public DeviceProcessor
{
public:
    enum Knob { sub, up, dry, tone };
    static constexpr std::array<ParamRange, 4> kRanges {{ { "sub", "Octave down", 0.0f, 1.0f, 1.0f, 0.6f, "%" }, { "up", "Octave up", 0.0f, 1.0f, 1.0f, 0.0f, "%" }, { "dry", "Dry", 0.0f, 1.0f, 1.0f, 0.8f, "%" }, { "tone", "Tone", 300.0f, 6000.0f, 0.5f, 1800.0f, "Hz" } }};
    explicit Octaver (double r) : rate (r)    { tracker.prepare (rate); for (auto& s : shifters) s.prepare (rate); }
    void reset() override    { tracker.reset(); for (auto& s : shifters) s.reset(); low.reset(); }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        const float down = get (sub), high = get (up), clean = get (dry);
        low.set (FilterType::lowpass, get (tone), 0.6, 0.0, rate);
        for (int i = 0; i < n; ++i)
        {
            tracker.push (0.5f * (left[i] + right[i]));
            const float hz = tracker.getFrequency();
            float dl = left[i], dr = right[i], ul = left[i], ur = right[i];
            shifters[0].process (dl, dr, 0.5, hz, 0.05);
            shifters[1].process (ul, ur, 2.0, hz, 0.05);
            left[i]  = left[i] * clean + low.process (dl, 0) * down * 1.3f + ul * high * 0.8f;
            right[i] = right[i] * clean + low.process (dr, 1) * down * 1.3f + ur * high * 0.8f;
        }
    }

private:
    const double rate;
    StringTracker tracker;
    std::array<PitchShifter, 2> shifters;
    Biquad low;
};

class GraphicEq : public DeviceProcessor
{
public:
    static constexpr std::array<ParamRange, 7> kRanges {{ { "b100", "100", -12.0f, 12.0f, 1.0f, 2.0f, "dB" }, { "b200", "200", -12.0f, 12.0f, 1.0f, 0.0f, "dB" }, { "b400", "400", -12.0f, 12.0f, 1.0f, -3.0f, "dB" }, { "b800", "800", -12.0f, 12.0f, 1.0f, 0.0f, "dB" },
                                                         { "b1600", "1.6k", -12.0f, 12.0f, 1.0f, 2.0f, "dB" }, { "b3200", "3.2k", -12.0f, 12.0f, 1.0f, 3.0f, "dB" }, { "level", "Level", -12.0f, 12.0f, 1.0f, 0.0f, "dB" } }};
    explicit GraphicEq (double r) : rate (r) {}
    void reset() override    { for (auto& b : bands) b.reset(); }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        for (int b = 0; b < 6; ++b)
            bands[(size_t) b].set (FilterType::peaking, 100.0 * (1 << b), 1.1, get (b), rate);
        const float out = gainOf (get (6));
        for (int ch = 0; ch < 2; ++ch)
        {
            float* x = ch == 0 ? left : right;
            for (int i = 0; i < n; ++i)
            {
                float y = x[i];
                for (auto& b : bands)
                    y = b.process (y, ch);
                x[i] = 12.0f * softClip (y * out / 12.0f);   // only ever heard with everything turned right up
            }
        }
    }

private:
    const double rate;
    std::array<Biquad, 6> bands;
};

class Tuner : public DeviceProcessor
{
public:
    enum Knob { mute, reference };
    static constexpr std::array<ParamRange, 2> kRanges {{ choiceRange ("mute", "Mute", 2, 0, "Off|On"), { "reference", "A is", 430.0f, 450.0f, 1.0f, 440.0f, "Hz" } }};
    explicit Tuner (double r) : rate (r)    { tracker.prepare (rate); }
    void reset() override    { tracker.reset(); for (auto& s : shown) s = 0.0f; steady = 0.0f; }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        const float quiet = get.choice (mute) == 1 ? 0.0f : 1.0f, slow = smoothingFor (0.01, rate);
        for (int i = 0; i < n; ++i)
        {
            if (tracker.push (0.5f * (left[i] + right[i])))
            {
                const float hz = tracker.getFrequency(), note = hz > 0.0f ? 69.0f + 12.0f * std::log2 (hz / get (reference)) : 0.0f;
                steady = note > 0.0f && std::abs (note - steady) < 0.6f ? steady + 0.15f * (note - steady) : note;
                shown[0].store (steady, std::memory_order_relaxed);
            }
            gain += slow * (quiet - gain);
            left[i] *= gain;
            right[i] *= gain;
        }
    }

private:
    const double rate;
    StringTracker tracker;
    float steady = 0.0f, gain = 1.0f;
};

//==============================================================================
/** What sets one amp apart from another. */
struct AmpModel
{
    const char *id, *name, *category, *blurb;
    std::uint32_t colour;
    ToneStack::Parts stack;
    float low, high, stages, push, sag, level;   // low, high: the least and most gain in dB
    double tight, dark;                          // cuts before and after the preamp
    float gain, bass, middle, treble, presence, master;
    int cab;
};

constexpr AmpModel kAmps[] = {
    { "amber", "Amber 65", "Clean amp", "Glassy and open, breaking up only when you dig in. Good for clean chords and keys.", 0xffc9a46a,
      { 250.0e3, 250.0e3, 10.0e3, 100.0e3, 120.0e-12, 100.0e-9, 47.0e-9 }, -6.0f, 24.0f, 1.0f, 1.2f, 0.35f, 3.0f, 40.0, 9000.0, 0.4f, 0.5f, 0.55f, 0.6f, 0.45f, 0.4f, 1 },
    { "thicket", "Thicket 45", "Crunch amp", "Warm crunch with a growl in the middle. Turn the gain down for blues, up for rock.", 0xff8a5a32,
      { 220.0e3, 1.0e6, 22.0e3, 33.0e3, 470.0e-12, 22.0e-9, 22.0e-9 }, -4.0f, 42.0f, 2.0f, 0.8f, 0.45f, -7.0f, 90.0, 7500.0, 0.58f, 0.5f, 0.6f, 0.55f, 0.5f, 0.5f, 3 },
    { "timberwolf", "Timberwolf 100", "High gain amp", "Tight, thick and saturated, for heavy riffs and long singing leads.", 0xff5a1f1c,
      { 250.0e3, 250.0e3, 25.0e3, 47.0e3, 500.0e-12, 22.0e-9, 22.0e-9 }, 0.0f, 60.0f, 3.0f, 0.5f, 0.2f, -8.0f, 150.0, 6000.0, 0.65f, 0.55f, 0.45f, 0.55f, 0.5f, 0.45f, 3 },
    { "loam", "Loam 300", "Bass amp", "Deep and round, with grit when you push it. For bass, and for synths that need weight.", 0xff4c5a3a,
      { 250.0e3, 1.0e6, 25.0e3, 56.0e3, 250.0e-12, 47.0e-9, 22.0e-9 }, -6.0f, 32.0f, 1.0f, 1.0f, 0.3f, -5.0f, 25.0, 6000.0, 0.35f, 0.6f, 0.5f, 0.4f, 0.3f, 0.45f, 4 },
};

class Amp : public DeviceProcessor
{
public:
    enum Knob { gain, bass, middle, treble, presence, master, cab, mic };
    Amp (double r, const AmpModel& m) : rate (r), model (m)
    {
        for (auto& side : sides)
        {
            side.pre.prepare();
            side.power.prepare();
            side.input.set (model.tight, rate);
            for (auto& c : side.between) c.set (model.stages > 2.5f ? 60.0 : 25.0, rate * 4.0);
            for (auto& d : side.dark) d.setCutoff (model.dark, rate * 4.0);
            side.after.set (18.0, rate);
            side.cabinet.prepare (rate);
        }
    }
    void reset() override
    {
        for (auto& side : sides)
        {
            side.pre.reset(); side.power.reset();
            side.input.state = side.after.state = side.supply = 0.0f;
            for (auto& c : side.between) c.state = 0.0f;
            for (auto& d : side.dark) d.state = 0.0f;
            side.stack.reset(); side.shelf.reset(); side.bright.reset(); side.cabinet.reset();
        }
        sameFor = 0;
    }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const float push = gainOf (mixLinear (model.low, model.high, v[gain]) + 6.0f), drive = 0.35f + 3.4f * v[master] * v[master] * model.push;
        // Turning the master up is louder, but less so than on a real amp: that's what lets it be turned up at home.
        const float out = gainOf (model.level) * (0.25f + v[master]) / (0.45f + 0.8f * drive) * (1.25f - 0.75f * v[gain]);
        const int stages = (int) model.stages;
        const float restFirst = tube (0.12f), restNext = tube (0.1f);   // so silence stays silent
        for (auto& side : sides)
        {
            side.stack.set (model.stack, v[bass], v[middle], v[treble], rate);
            side.shelf.set (FilterType::highshelf, 2600.0, 0.7, -5.0 + 12.0 * v[presence], rate);
            side.bright.set (FilterType::highshelf, 1700.0, 0.7, 5.0 * (1.0 - v[gain]), rate);
            side.cabinet.set (juce::roundToInt (v[cab] * (Cabinet::kCount - 1)), v[mic]);
        }
        const float charge = smoothingFor (0.07, rate), drain = smoothingFor (0.006, rate);

        // Most guitars are mono. Once both sides have settled on the same sound there's no need to do the work twice.
        const bool same = std::equal (left, left + n, right);
        if (! same && sameFor > kSettled)
            sides[1] = sides[0];
        sameFor = same ? std::min (sameFor + n, kSettled + 1) : 0;
        const bool once = sameFor > kSettled;
        for (int ch = 0; ch < (once ? 1 : 2); ++ch)
        {
            auto& side = sides[(size_t) ch];
            float* x = ch == 0 ? left : right;
            for (int i = 0; i < n; ++i)
            {
                float y = side.pre.process (side.bright.process (side.input.process (x[i]), 0) * push, [&] (float s)
                {
                    s = tube (s + 0.12f) - restFirst;
                    for (int k = 1; k < stages; ++k)
                        s = tube (-side.dark[(size_t) k].process (side.between[(size_t) k].process (s)) * 3.6f + 0.1f) - restNext;
                    return side.dark[0].process (s);
                });
                y = side.stack.process (y, 0) * 3.0f;

                // The power supply dips under a loud note and comes back after it, so the note blooms.
                const float load = std::min (1.0f, std::abs (y) * drive);
                side.supply += (load > side.supply ? drain : charge) * (load - side.supply);
                const float sag = 1.0f - model.sag * 0.5f * side.supply;
                y = side.power.process (y * drive, [sag] (float s) { return sag * softClip (s / sag); });
                x[i] = side.cabinet.process (side.shelf.process (side.after.process (y), 0), 0) * out;
            }
        }
        if (once)
            std::copy_n (left, n, right);
    }

private:
    struct Side
    {
        Oversampler pre, power;
        Coupling input, after;
        std::array<Coupling, 3> between;
        std::array<OnePole, 3> dark;
        ToneStack stack;
        Biquad shelf, bright;
        Cabinet cabinet;
        float supply = 0.0f;
    };
    static constexpr int kSettled = 24000;
    const double rate;
    const AmpModel& model;
    std::array<Side, 2> sides;
    int sameFor = 0;
};

/** A cabinet on its own, for pedals and synths that go without an amp. */
class Cab : public DeviceProcessor
{
public:
    enum Knob { box, mic, room, level };
    static constexpr std::array<ParamRange, 4> kRanges {{ choiceRange ("box", "Cabinet", Cabinet::kCount, 2, Cabinet::kNames), { "mic", "Mic", 0.0f, 1.0f, 1.0f, 0.5f, "%" }, { "room", "Room", 0.0f, 1.0f, 1.0f, 0.12f, "%" }, { "level", "Level", -18.0f, 12.0f, 1.0f, 0.0f, "dB" } }};
    explicit Cab (double r) : rate (r)    { cabinet.prepare (rate); reverb.prepare (rate); }
    void reset() override    { cabinet.reset(); reverb.reset(); }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        cabinet.set (get.choice (box), get (mic));
        reverb.set (0.7f, 0.45f, 4200.0f);
        const float wet = get (room) * 0.8f, out = gainOf (get (level));
        for (int i = 0; i < n; ++i)
        {
            left[i] = cabinet.process (left[i], 0) * out;
            right[i] = cabinet.process (right[i], 1) * out;
            float l = left[i], r = right[i];
            reverb.process (l, r);
            left[i] += l * wet;
            right[i] += r * wet;
        }
    }

private:
    const double rate;
    Cabinet cabinet;
    Reverb reverb;
};

//==============================================================================
template <typename Machine>
DeviceInfo& add (std::vector<DeviceInfo>& list, const char* id, const char* name, const char* category, const char* blurb, std::uint32_t colour, const char* display = "")
{
    DeviceInfo info;
    info.id = juce::String ("stomp.") + id;
    info.name = name;
    info.module = "stomp";
    info.section = "Pedals";
    info.category = category;
    info.blurb = blurb;
    info.look = "pedal";
    info.colour = colour;
    info.display = display;
    addParams (info, Machine::kRanges);
    info.create = [] (double rate) { return std::make_unique<Machine> (rate); };
    list.push_back (std::move (info));
    return list.back();
}

} // namespace

void addStompPedals (std::vector<DeviceInfo>& list)
{
    add<Tuner>          (list, "tuner",      "Compass",        "Tuner",       "Shows the note you're playing and how far off it is. Mute it to tune in silence.", 0xff2f3a34, "tuner");
    add<Gate>           (list, "gate",       "Hush",           "Noise gate",  "Shuts out hum and hiss between notes. Put it before or after a loud pedal.", 0xff55605a);
    add<Squeeze>        (list, "squeeze",    "Pebble",         "Compressor",  "Evens out your picking and lets notes ring on.", 0xff7a8f8a);
    add<Wah>            (list, "wah",        "Fern Wah",       "Wah",         "The talking filter. Move it by hand, by how hard you play, or in time with the song.", 0xff3f6b3a);
    add<Octaver>        (list, "octave",     "Taproot",        "Octaver",     "Adds the same note an octave below, above or both.", 0xff4a3a5a);
    add<Boost>          (list, "boost",      "Cedar Boost",    "Boost",       "More of everything, to push an amp or lift a solo.", 0xffa8683a);
    add<Overdrive>      (list, "overdrive",  "Moss Drive",     "Overdrive",   "Soft, warm grit that follows your touch and keeps chords clear.", 0xff5f7f33);
    add<Distortion>     (list, "distortion", "Ridgeback",      "Distortion",  "Hard, tight distortion with its own bass, middle and bite.", 0xffb5532a);
    add<Fuzz>           (list, "fuzz",       "Bark Fuzz",      "Fuzz",        "Thick, woolly and rude. Starve it and it starts to choke and spit.", 0xff6b4a2b);
    add<GraphicEq>      (list, "eq",         "Grain EQ",       "Equalizer",   "Six bands made for guitar, for taking out mud or cutting through.", 0xff8c8a7a);
    add<Phaser>         (list, "phaser",     "Riverstone",     "Phaser",      "A slow, watery sweep through the sound.", 0xffc08a2e);
    add<Moving<false>>  (list, "chorus",     "Creek Chorus",   "Chorus",      "Two players at once, drifting gently apart.", 0xff3a7a86);
    add<Moving<true>>   (list, "flanger",    "Canyon Flanger", "Flanger",     "A jet passing overhead. Turn the jet knob up for metal pipes.", 0xff3d5c8a);
    add<Tremolo>        (list, "tremolo",    "Willow Tremolo", "Tremolo",     "Swells the volume up and down, softly or in hard chops, in time if you like.", 0xff8a9a5a);
    add<TapeDelay>      (list, "delay",      "Hollow Echo",    "Delay",       "A worn tape echo. Every repeat comes back darker.", 0xff7d5a3c);
    add<Spring>         (list, "spring",     "Copper Spring",  "Reverb",      "The splash and drip of the springs inside an old amp.", 0xffb87340);

    static constexpr std::array<const char*, 6> kAmpKnobs { "gain|Gain", "bass|Bass", "middle|Middle", "treble|Treble", "presence|Presence", "master|Master" };
    for (const auto& model : kAmps)
    {
        DeviceInfo info;
        info.id = juce::String ("stomp.") + model.id;
        info.name = model.name;
        info.module = "stomp";
        info.section = "Amps";
        info.category = model.category;
        info.blurb = model.blurb;
        info.look = "amp";
        info.colour = model.colour;
        const std::array<float, 6> starts { model.gain, model.bass, model.middle, model.treble, model.presence, model.master };
        for (size_t i = 0; i < kAmpKnobs.size(); ++i)
        {
            DeviceParam param;
            param.id = juce::String (kAmpKnobs[i]).upToFirstOccurrenceOf ("|", false, false);
            param.label = juce::String (kAmpKnobs[i]).fromFirstOccurrenceOf ("|", false, false);
            param.initial = starts[i];
            param.text = [] (float t) { return juce::String (t * 10.0f, 1); };
            info.params.push_back (std::move (param));
        }
        const std::array<ParamRange, 2> speaker {{ choiceRange ("cab", "Cabinet", Cabinet::kCount, model.cab, Cabinet::kNames), { "mic", "Mic", 0.0f, 1.0f, 1.0f, 0.5f, "%" } }};
        addParams (info, speaker);
        info.create = [&model] (double rate) { return std::make_unique<Amp> (rate, model); };
        list.push_back (std::move (info));
    }
    auto& cab = add<Cab> (list, "cab", "Barn Door", "Cabinet", "A speaker, a microphone and a little room, for sounds that go in without an amp.", 0xff3b3128);
    cab.section = "Amps";
    cab.look = "amp";
}

} // namespace root
