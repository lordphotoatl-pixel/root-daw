#include "Mastering.h"
#include "Ranges.h"
#include "engine/PeakLimiter.h"
#include <complex>

namespace root
{

namespace mastering
{

static constexpr std::array<ParamRange, kCount> kRanges {{
    choiceRange ("eqOn", "EQ", 2, 1, "Off|On"),
    { "lowCut", "Low cut", 10.0f, 120.0f, 0.5f, 10.0f, "Hz" },
    { "lowF", "Low freq", 40.0f, 400.0f, 0.5f, 100.0f, "Hz" },          { "lowG", "Low", -12.0f, 12.0f, 1.0f, 0.0f, "dB" },
    { "bodyF", "Body freq", 100.0f, 2000.0f, 0.35f, 350.0f, "Hz" },     { "bodyG", "Body", -12.0f, 12.0f, 1.0f, 0.0f, "dB" },     { "bodyQ", "Body Q", 0.3f, 6.0f, 0.4f, 0.9f, "" },
    { "presF", "Presence freq", 800.0f, 10000.0f, 0.4f, 3200.0f, "Hz" }, { "presG", "Presence", -12.0f, 12.0f, 1.0f, 0.0f, "dB" }, { "presQ", "Presence Q", 0.3f, 6.0f, 0.4f, 0.9f, "" },
    { "airF", "Air freq", 3000.0f, 18000.0f, 0.6f, 10000.0f, "Hz" },    { "airG", "Air", -12.0f, 12.0f, 1.0f, 0.0f, "dB" },
    choiceRange ("evenOn", "Compressor", 2, 1, "Off|On"),
    { "splitLow", "Low up to", 60.0f, 500.0f, 0.5f, 150.0f, "Hz" },     { "splitHigh", "High from", 1000.0f, 12000.0f, 0.5f, 4000.0f, "Hz" },
    { "evenLow", "Low thresh", -48.0f, 0.0f, 1.0f, 0.0f, "dB" },        { "evenMid", "Mid thresh", -48.0f, 0.0f, 1.0f, 0.0f, "dB" }, { "evenHigh", "High thresh", -48.0f, 0.0f, 1.0f, 0.0f, "dB" },
    { "ratio", "Ratio", 1.0f, 8.0f, 0.5f, 2.0f, ":1" },                 { "attack", "Attack", 0.001f, 0.2f, 0.4f, 0.03f, "s" },   { "release", "Release", 0.02f, 1.0f, 0.4f, 0.15f, "s" },
    { "evenGain", "Make-up", 0.0f, 12.0f, 1.0f, 0.0f, "dB" },
    choiceRange ("colourOn", "Width", 2, 1, "Off|On"),
    { "warmth", "Warmth", 0.0f, 1.0f, 1.0f, 0.0f, "%" },
    { "widthLow", "Low width", 0.0f, 2.0f, 1.0f, 1.0f, "%" },           { "widthMid", "Mid width", 0.0f, 2.0f, 1.0f, 1.0f, "%" }, { "widthHigh", "High width", 0.0f, 2.0f, 1.0f, 1.0f, "%" },
    choiceRange ("limitOn", "Limiter", 2, 1, "Off|On"),
    { "level", "Level", -12.0f, 24.0f, 1.0f, 0.0f, "dB" },              { "ceiling", "Ceiling", -6.0f, 0.0f, 1.0f, -1.0f, "dB" }, { "limitRelease", "Let go", 0.01f, 0.5f, 0.4f, 0.08f, "s" } }};

float get (int knob, float value)      { return kRanges[(size_t) knob].get (value); }
float put (int knob, float inUnits)
{
    const auto& r = kRanges[(size_t) knob];
    return std::pow ((juce::jlimit (r.low, r.high, inUnits) - r.low) / (r.high - r.low), r.skew);
}

/** The five tone controls, as filters. */
template <typename Filters, typename Get>
static void setTone (Filters& f, const Get& v, double rate)
{
    using dsp::FilterType;
    const bool on = v (eqOn) > 0.5f;
    const bool cut = on && v (lowCut) > 10.5f;
    f[0].set (cut ? FilterType::highpass : FilterType::peaking, cut ? v (lowCut) : 1000.0f, 0.707, 0.0, rate);
    f[1].set (FilterType::lowshelf, v (lowFrequency), 0.7, on ? v (lowGain) : 0.0f, rate);
    f[2].set (FilterType::peaking, v (bodyFrequency), v (bodyWidth), on ? v (bodyGain) : 0.0f, rate);
    f[3].set (FilterType::peaking, v (presenceFrequency), v (presenceWidth), on ? v (presenceGain) : 0.0f, rate);
    f[4].set (FilterType::highshelf, v (airFrequency), 0.7, on ? v (airGain) : 0.0f, rate);
}

float getToneAt (const std::vector<float>& values, double frequency, double rate)
{
    if (values.size() < kCount)
        return 0.0f;
    std::array<dsp::Biquad, 5> filters;
    setTone (filters, [&] (Setting k) { return get (k, values[k]); }, rate);
    double total = 1.0;
    for (auto& f : filters)
        total *= f.getResponse (frequency, rate);
    return (float) (20.0 * std::log10 (std::max (total, 1.0e-6)));
}

//==============================================================================
/** Splits sound in three that add up to all of it again. */
class Split
{
public:
    void set (double low, double high, double rate)
    {
        using dsp::FilterType;
        for (int i = 0; i < 2; ++i)
        {
            lowPass[(size_t) i].set (FilterType::lowpass, low, 0.70710678, 0.0, rate);
            aboveLow[(size_t) i].set (FilterType::highpass, low, 0.70710678, 0.0, rate);
            midPass[(size_t) i].set (FilterType::lowpass, high, 0.70710678, 0.0, rate);
            highPass[(size_t) i].set (FilterType::highpass, high, 0.70710678, 0.0, rate);
        }
        // The lows don't go through the second crossover, so they're turned as much as it would have.
        level.set (FilterType::allpass, high, 0.70710678, 0.0, rate);
    }
    std::array<float, 3> process (float x, int ch)
    {
        const float low = lowPass[1].process (lowPass[0].process (x, ch), ch), rest = aboveLow[1].process (aboveLow[0].process (x, ch), ch);
        return { level.process (low, ch), midPass[1].process (midPass[0].process (rest, ch), ch), highPass[1].process (highPass[0].process (rest, ch), ch) };
    }
    void reset()
    {
        for (auto* pair : { &lowPass, &aboveLow, &midPass, &highPass })
            for (auto& f : *pair)
                f.reset();
        level.reset();
    }

private:
    std::array<dsp::Biquad, 2> lowPass, aboveLow, midPass, highPass;
    dsp::Biquad level;
};

class MasterMachine : public DeviceProcessor
{
public:
    explicit MasterMachine (double sampleRate) : rate (sampleRate), limiter (sampleRate), quick (dsp::smoothingFor (0.02, sampleRate)), slow (dsp::smoothingFor (0.3, sampleRate)) {}

    int latency() const noexcept override    { return limiter.getDelay(); }
    void reset() override
    {
        for (auto& f : tone)
            f.reset();
        split.reset();
        shaper.reset();
        limiter.reset();
        turned = {};
        heard = {};
        both = leftAlone = rightAlone = 0.0f;
        fresh = true;
    }

    void process (float* left, float* right, int numSamples, const float* v, const int*, const PlayContext&) noexcept override
    {
        const auto at = [v] (Setting k) { return kRanges[k].get (v[k]); };
        setTone (tone, at, rate);
        split.set (at (splitLow), at (splitHigh), rate);
        const bool compress = at (evenOn) > 0.5f, colour = at (colourOn) > 0.5f, limit = at (limitOn) > 0.5f;
        const std::array<float, 3> threshold { at (evenLow), at (evenMid), at (evenHigh) }, width { colour ? at (widthLow) : 1.0f, colour ? at (widthMid) : 1.0f, colour ? at (widthHigh) : 1.0f };
        const float slope = compress ? 1.0f - 1.0f / at (ratio) : 0.0f, up = dsp::smoothingFor (at (attack), rate), down = dsp::smoothingFor (at (release), rate);
        const float makeUp = compress ? dsp10 (at (evenGain)) : 1.0f, warm = colour ? at (warmth) : 0.0f, drive = limit ? dsp10 (at (level)) : 1.0f;
        // With nothing for the three bands to do, the sound goes past them untouched.
        const bool bands = (compress && std::any_of (threshold.begin(), threshold.end(), [] (float t) { return t < -0.05f; })) || std::any_of (width.begin(), width.end(), [] (float w) { return std::abs (w - 1.0f) > 0.004f; });
        if (std::exchange (fresh, false))
        {
            split_ = bands ? 1.0f : 0.0f;
            gain = makeUp * drive;
            shape = warm;
            widths = width;
        }
        limiter.set (limit ? dsp10 (at (ceiling)) * 0.995f : 1000.0f, at (limitRelease));

        for (int n = 0; n < numSamples; ++n)
        {
            float l = left[n], r = right[n];
            for (auto& f : tone)
            {
                l = f.process (l, 0);
                r = f.process (r, 1);
            }

            const auto partsL = split.process (l, 0), partsR = split.process (r, 1);
            split_ += quick * ((bands ? 1.0f : 0.0f) - split_);
            float sumL = 0.0f, sumR = 0.0f;
            for (size_t b = 0; b < 3; ++b)
            {
                widths[b] += quick * (width[b] - widths[b]);
                const float loud = std::max (std::abs (partsL[b]), std::abs (partsR[b]));
                heard[b] = std::max (loud, heard[b] * hold);
                const float over = 20.0f * std::log10 (std::max (heard[b], 1.0e-6f)) - threshold[b];
                // A soft bend, 6 dB wide, into the ratio.
                const float bent = over <= -3.0f ? 0.0f : over >= 3.0f ? over : (over + 3.0f) * (over + 3.0f) / 12.0f;
                const float wanted = threshold[b] < -0.05f ? bent * slope : 0.0f;
                turned[b] += (wanted > turned[b] ? up : down) * (wanted - turned[b]);
                const float g = turned[b] > 0.001f ? dsp10 (-turned[b]) : 1.0f;
                const float mid = 0.5f * (partsL[b] + partsR[b]) * g, side = 0.5f * (partsL[b] - partsR[b]) * g * widths[b];
                sumL += mid + side;
                sumR += mid - side;
            }
            l += split_ * (sumL - l);
            r += split_ * (sumR - r);

            shape += quick * (warm - shape);
            if (shape > 0.0005f)
            {
                // A little of a rounded copy. It's leaned to one side, for the even harmonics that tape and tubes have.
                const float push = 1.0f + 2.0f * shape, lean = 0.18f, amount = shape * 0.5f;
                const auto rounded = [&] (float x, int ch) { return (shaper.process (x * push + lean, ch, 0) - std::tanh (lean)) / push * 1.06f; };
                const float a = rounded (l, 0), b = rounded (r, 1);
                l += amount * (a - l);
                r += amount * (b - r);
            }

            gain += quick * (makeUp * drive - gain);
            l *= gain;
            r *= gain;
            limiter.process (l, r);
            left[n] = l;
            right[n] = r;

            both += slow * (l * r - both);
            leftAlone += slow * (l * l - leftAlone);
            rightAlone += slow * (r * r - rightAlone);
        }
        for (size_t b = 0; b < 3; ++b)
            shown[b].store (turned[b], std::memory_order_relaxed);
        shown[downLimit].store (-20.0f * std::log10 (std::max (limiter.getGain(), 1.0e-4f)), std::memory_order_relaxed);
        const float size = std::sqrt (leftAlone * rightAlone);
        shown[alike].store (size > 1.0e-9f ? juce::jlimit (-1.0f, 1.0f, both / size) : 1.0f, std::memory_order_relaxed);
    }

private:
    static float dsp10 (float db)    { return std::pow (10.0f, db * 0.05f); }

    const double rate;
    std::array<dsp::Biquad, 5> tone;
    Split split;
    dsp::Shaper<dsp::ClipCurve> shaper;
    PeakLimiter limiter;
    const float quick, slow;
    const float hold = (float) std::exp (-1.0 / (0.015 * rate));       // peaks stay in mind long enough to bridge a low note's cycle
    std::array<float, 3> turned {}, heard {}, widths { 1.0f, 1.0f, 1.0f };
    float split_ = 0.0f, gain = 1.0f, shape = 0.0f, both = 0.0f, leftAlone = 0.0f, rightAlone = 0.0f;
    bool fresh = true;
};

//==============================================================================
const std::vector<Style>& getStyles()
{
    static const std::vector<Style> styles {
        { "Clean", "Just louder, with nothing else touched", -14.0f, {} },
        { "Hip hop", "Deep, solid lows and a voice up front", -9.0f,
          { { lowCut, 24.0f }, { lowFrequency, 75.0f }, { lowGain, 2.5f }, { bodyFrequency, 320.0f }, { bodyGain, -1.8f }, { presenceFrequency, 3500.0f }, { presenceGain, 1.2f }, { airGain, 1.8f },
            { evenLow, -18.0f }, { evenMid, -16.0f }, { evenHigh, -22.0f }, { ratio, 2.5f }, { attack, 0.035f }, { release, 0.12f }, { evenGain, 2.0f }, { warmth, 0.35f }, { widthLow, 0.0f }, { widthHigh, 1.2f }, { limitRelease, 0.06f } } },
        { "Trap", "Huge 808s, crisp hats, very loud", -8.0f,
          { { lowCut, 22.0f }, { lowFrequency, 60.0f }, { lowGain, 3.5f }, { bodyFrequency, 280.0f }, { bodyGain, -2.5f }, { presenceFrequency, 5000.0f }, { presenceGain, 1.5f }, { airFrequency, 11000.0f }, { airGain, 2.5f },
            { splitLow, 120.0f }, { evenLow, -16.0f }, { evenMid, -18.0f }, { evenHigh, -24.0f }, { ratio, 3.0f }, { attack, 0.025f }, { release, 0.08f }, { evenGain, 2.0f }, { warmth, 0.45f }, { widthLow, 0.0f }, { widthHigh, 1.35f }, { limitRelease, 0.04f } } },
        { "R&B", "Smooth, warm and wide", -10.0f,
          { { lowCut, 24.0f }, { lowFrequency, 90.0f }, { lowGain, 1.5f }, { bodyFrequency, 400.0f }, { bodyGain, -1.0f }, { presenceFrequency, 2800.0f }, { presenceGain, -0.6f }, { airFrequency, 12000.0f }, { airGain, 2.2f },
            { evenLow, -20.0f }, { evenMid, -20.0f }, { evenHigh, -26.0f }, { ratio, 1.8f }, { attack, 0.045f }, { release, 0.25f }, { evenGain, 1.5f }, { warmth, 0.4f }, { widthLow, 0.2f }, { widthMid, 1.08f }, { widthHigh, 1.25f }, { limitRelease, 0.12f } } },
        { "Pop", "Bright, even and close", -9.0f,
          { { lowCut, 28.0f }, { lowFrequency, 100.0f }, { lowGain, 1.0f }, { bodyFrequency, 300.0f }, { bodyGain, -1.5f }, { presenceFrequency, 3800.0f }, { presenceGain, 1.5f }, { airFrequency, 10000.0f }, { airGain, 2.4f },
            { evenLow, -18.0f }, { evenMid, -20.0f }, { evenHigh, -24.0f }, { ratio, 2.2f }, { attack, 0.02f }, { release, 0.12f }, { evenGain, 2.0f }, { warmth, 0.2f }, { widthLow, 0.1f }, { widthMid, 1.1f }, { widthHigh, 1.3f } } },
        { "Rock", "Thick guitars, drums that hit", -10.0f,
          { { lowCut, 32.0f }, { lowFrequency, 110.0f }, { lowGain, 1.5f }, { bodyFrequency, 450.0f }, { bodyGain, -1.2f }, { presenceFrequency, 2600.0f }, { presenceGain, 1.0f }, { airFrequency, 9000.0f }, { airGain, 1.2f },
            { evenLow, -16.0f }, { evenMid, -16.0f }, { evenHigh, -20.0f }, { ratio, 2.5f }, { attack, 0.04f }, { release, 0.1f }, { evenGain, 1.5f }, { warmth, 0.4f }, { widthLow, 0.3f }, { widthHigh, 1.1f } } },
        { "Electronic", "Tight lows, wide on top, made for a club", -8.0f,
          { { lowCut, 28.0f }, { lowFrequency, 65.0f }, { lowGain, 2.0f }, { bodyFrequency, 250.0f }, { bodyGain, -2.0f }, { presenceFrequency, 4500.0f }, { presenceGain, 1.0f }, { airFrequency, 11000.0f }, { airGain, 2.0f },
            { splitLow, 130.0f }, { evenLow, -20.0f }, { evenMid, -18.0f }, { evenHigh, -22.0f }, { ratio, 2.5f }, { attack, 0.015f }, { release, 0.1f }, { evenGain, 2.0f }, { warmth, 0.25f }, { widthLow, 0.0f }, { widthMid, 1.15f }, { widthHigh, 1.4f }, { limitRelease, 0.05f } } },
        { "Lo-fi", "Soft on top, worn and cosy", -14.0f,
          { { lowCut, 40.0f }, { lowFrequency, 140.0f }, { lowGain, 2.0f }, { bodyFrequency, 600.0f }, { bodyGain, 1.0f }, { presenceFrequency, 4000.0f }, { presenceGain, -2.5f }, { airFrequency, 7000.0f }, { airGain, -6.0f },
            { evenLow, -24.0f }, { evenMid, -24.0f }, { evenHigh, -28.0f }, { ratio, 2.5f }, { attack, 0.03f }, { release, 0.3f }, { evenGain, 2.5f }, { warmth, 0.85f }, { widthLow, 0.5f }, { widthMid, 0.8f }, { widthHigh, 0.7f }, { limitRelease, 0.2f } } },
        { "Acoustic", "Open and natural, hardly touched", -16.0f,
          { { lowCut, 30.0f }, { lowFrequency, 120.0f }, { lowGain, 0.8f }, { bodyFrequency, 280.0f }, { bodyGain, -1.0f }, { presenceFrequency, 3000.0f }, { presenceGain, 0.6f }, { airFrequency, 11000.0f }, { airGain, 1.5f },
            { evenLow, -24.0f }, { evenMid, -22.0f }, { evenHigh, -24.0f }, { ratio, 1.4f }, { attack, 0.05f }, { release, 0.3f }, { evenGain, 1.0f }, { warmth, 0.12f }, { widthLow, 0.6f }, { widthHigh, 1.1f }, { limitRelease, 0.2f } } },
        { "Podcast", "A clear voice at an even level", -16.0f,
          { { lowCut, 80.0f }, { lowFrequency, 160.0f }, { lowGain, 1.0f }, { bodyFrequency, 380.0f }, { bodyGain, -2.0f }, { presenceFrequency, 3500.0f }, { presenceGain, 2.0f }, { airFrequency, 9000.0f }, { airGain, 1.0f },
            { evenLow, -26.0f }, { evenMid, -28.0f }, { evenHigh, -30.0f }, { ratio, 3.0f }, { attack, 0.008f }, { release, 0.2f }, { evenGain, 4.0f }, { warmth, 0.1f }, { widthLow, 0.0f }, { widthMid, 0.9f }, { limitRelease, 0.15f } } } };
    return styles;
}

std::vector<float> getValues (const Style& style)
{
    std::vector<float> values;
    for (int k = 0; k < kCount; ++k)
        values.push_back (put (k, kRanges[(size_t) k].initial));
    for (const auto& [knob, value] : style.settings)
        values[knob] = put (knob, value);
    return values;
}

} // namespace mastering

void addMastering (std::vector<DeviceInfo>& list)
{
    DeviceInfo info;
    info.id = kMastering;
    info.name = "Mastering";
    info.module = "root";
    info.section = "Mastering";
    info.category = "Mastering";
    info.blurb = "Everything for finishing a song: tone, compression in three bands, warmth, width and a limiter. On the Mix Bus it has a screen of its own in Root.";
    info.number = 3;
    addParams (info, mastering::kRanges);
    info.create = [] (double rate) { return std::make_unique<mastering::MasterMachine> (rate); };
    list.push_back (std::move (info));
}

} // namespace root
