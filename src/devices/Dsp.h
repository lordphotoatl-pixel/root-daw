#pragma once

#include <juce_core/juce_core.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

/** Small building blocks shared by every device. Nothing here allocates after prepare(). */
namespace root::dsp
{

constexpr double kPi = 3.14159265358979323846;

inline float mixLinear (float a, float b, float t)     { return a + (b - a) * t; }
inline float mapExp (float t, float low, float high)   { return low * std::pow (high / low, t); }
/** One-pole coefficient that covers 63% of a change in the given time. */
inline float smoothingFor (double seconds, double rate) { return seconds <= 0.0 ? 1.0f : (float) (1.0 - std::exp (-1.0 / (seconds * rate))); }

struct Random
{
    std::uint32_t seed = 0x2545f491;
    float next()       { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return (float) seed * 2.3283064e-10f; }   // 0..1
    float bipolar()    { return next() * 2.0f - 1.0f; }
};

/** A smoothed value, stepped once per sample. */
struct Smooth
{
    float value = 0.0f, target = 0.0f, amount = 1.0f;
    bool fresh = true;

    void prepare (double seconds, double rate)    { amount = smoothingFor (seconds, rate); fresh = true; }
    void set (float t)                            { target = t; if (std::exchange (fresh, false)) value = t; }
    float next()                                  { return value += amount * (target - value); }
};

enum class FilterType { lowpass, highpass, bandpass, notch, allpass, peaking, lowshelf, highshelf };

/** Stereo biquad, cookbook formulas. */
class Biquad
{
public:
    void set (FilterType type, double frequency, double q, double gainDb, double rate)
    {
        frequency = std::clamp (frequency, 10.0, rate * 0.47);
        if (type == lastType && std::abs (frequency - lastF) < 1.0e-3 && std::abs (q - lastQ) < 1.0e-5 && std::abs (gainDb - lastG) < 1.0e-4)
            return;
        lastType = type; lastF = frequency; lastQ = q; lastG = gainDb;

        const double w = 2.0 * kPi * frequency / rate, c = std::cos (w), s = std::sin (w);
        const double alpha = s / (2.0 * std::max (0.01, q));
        const double A = std::pow (10.0, gainDb / 40.0), beta = 2.0 * std::sqrt (A) * (s * 0.5 * std::sqrt (2.0));   // shelf slope 1
        double a0 = 1.0 + alpha;
        a1 = -2.0 * c;
        a2 = 1.0 - alpha;
        switch (type)
        {
            case FilterType::lowpass:   b0 = b2 = (1.0 - c) * 0.5; b1 = 1.0 - c; break;
            case FilterType::highpass:  b0 = b2 = (1.0 + c) * 0.5; b1 = -(1.0 + c); break;
            case FilterType::bandpass:  b0 = alpha; b1 = 0.0; b2 = -alpha; break;
            case FilterType::notch:     b0 = b2 = 1.0; b1 = -2.0 * c; break;
            case FilterType::allpass:   b0 = 1.0 - alpha; b1 = -2.0 * c; b2 = 1.0 + alpha; break;
            case FilterType::peaking:
                b0 = 1.0 + alpha * A; b1 = -2.0 * c; b2 = 1.0 - alpha * A;
                a0 = 1.0 + alpha / A; a2 = 1.0 - alpha / A;
                break;
            case FilterType::lowshelf:
                b0 = A * ((A + 1) - (A - 1) * c + beta); b1 = 2 * A * ((A - 1) - (A + 1) * c); b2 = A * ((A + 1) - (A - 1) * c - beta);
                a0 = (A + 1) + (A - 1) * c + beta; a1 = -2 * ((A - 1) + (A + 1) * c); a2 = (A + 1) + (A - 1) * c - beta;
                break;
            case FilterType::highshelf:
                b0 = A * ((A + 1) + (A - 1) * c + beta); b1 = -2 * A * ((A - 1) + (A + 1) * c); b2 = A * ((A + 1) + (A - 1) * c - beta);
                a0 = (A + 1) - (A - 1) * c + beta; a1 = 2 * ((A - 1) - (A + 1) * c); a2 = (A + 1) - (A - 1) * c - beta;
                break;
        }
        const double n = 1.0 / a0;
        b0 *= n; b1 *= n; b2 *= n; a1 *= n; a2 *= n;
    }

    float process (float x, int channel)
    {
        auto& s = state[(size_t) channel];
        const double y = b0 * x + s[0];
        s[0] = b1 * x - a1 * y + s[1];
        s[1] = b2 * x - a2 * y;
        return (float) y;
    }

    void reset()    { state = {}; }

    /** How much it lets through at a frequency, as a gain. */
    double getResponse (double frequency, double rate) const
    {
        const double w = 2.0 * kPi * frequency / rate, c1 = std::cos (w), s1 = std::sin (w), c2 = std::cos (2.0 * w), s2 = std::sin (2.0 * w);
        const double top = std::hypot (b0 + b1 * c1 + b2 * c2, b1 * s1 + b2 * s2), bottom = std::hypot (1.0 + a1 * c1 + a2 * c2, a1 * s1 + a2 * s2);
        return top / std::max (1.0e-12, bottom);
    }

private:
    double b0 = 1.0, b1 = 0.0, b2 = 0.0, a1 = 0.0, a2 = 0.0;
    std::array<std::array<double, 2>, 2> state {};
    FilterType lastType = FilterType::lowpass;
    double lastF = -1.0, lastQ = -1.0, lastG = -999.0;
};

/** One-pole lowpass. */
struct OnePole
{
    float state = 0.0f, amount = 1.0f;
    void setCutoff (double hz, double rate)    { amount = (float) (1.0 - std::exp (-2.0 * kPi * std::min (hz, rate * 0.49) / rate)); }
    float process (float x)                    { return state += amount * (x - state); }
};

/** Ring buffer read at fractional distances behind the newest sample. */
class Delay
{
public:
    void prepare (double seconds, double rate)
    {
        data.assign ((size_t) juce::nextPowerOfTwo ((int) (seconds * rate) + 8), 0.0f);
        mask = (int) data.size() - 1;
        head = 0;
    }
    void clear()                  { std::fill (data.begin(), data.end(), 0.0f); }
    void write (float x)          { head = (head + 1) & mask; data[(size_t) head] = x; }
    void replace (float x)        { data[(size_t) head] = x; }
    int  size() const             { return mask + 1; }
    int  getHead() const          { return head; }

    /** 0 is the sample just written. */
    float read (double delay) const
    {
        delay = std::clamp (delay, 0.0, (double) mask - 4.0);
        return at ((double) head - delay);
    }

    /** Reads at an absolute buffer position, with 4-point interpolation. */
    float at (double position) const
    {
        const double floor = std::floor (position);
        const auto i = (std::int64_t) floor;
        const float t = (float) (position - floor);
        const float x0 = get (i - 1), x1 = get (i), x2 = get (i + 1), x3 = get (i + 2);
        if (i + 2 > head && i <= head)   // don't interpolate past the newest sample into the oldest one
            return i + 1 > head ? x1 : x1 + t * (x2 - x1);
        const float c1 = 0.5f * (x2 - x0), c2 = x0 - 2.5f * x1 + 2.0f * x2 - 0.5f * x3, c3 = 0.5f * (x3 - x0) + 1.5f * (x1 - x2);
        return ((c3 * t + c2) * t + c1) * t + x1;
    }

private:
    float get (std::int64_t i) const    { return data[(size_t) (i & mask)]; }
    std::vector<float> data;
    int mask = 0, head = 0;
};

/** Anti-aliased waveshaping: averages the curve between samples using its integral, instead of oversampling. */
template <typename Curve>
struct Shaper
{
    double last[2] {}, lastIntegral[2] {};
    int lastCurve = -1;
    bool fresh[2] { true, true };

    float process (double x, int channel, int curve)
    {
        if (fresh[channel])
        {
            last[channel] = x;
            lastIntegral[channel] = Curve::integral (x, curve);
            fresh[channel] = false;
        }
        if (curve != lastCurve && channel == 0)
        {
            lastCurve = curve;
            for (int ch = 0; ch < 2; ++ch)
                lastIntegral[ch] = Curve::integral (last[ch], curve);
        }
        const double integral = Curve::integral (x, curve), step = x - last[channel];
        const double y = std::abs (step) > 1.0e-4 ? (integral - lastIntegral[channel]) / step
                                                  : Curve::value (0.5 * (x + last[channel]), curve);
        last[channel] = x;
        lastIntegral[channel] = integral;
        return (float) y;
    }
    void reset()    { fresh[0] = fresh[1] = true; }
};

/** Three ways to round off a peak: 0 smooth, 1 gentle, 2 folding. */
struct ClipCurve
{
    static double value (double x, int c)      { return c == 0 ? std::tanh (x) : c == 1 ? x / (1.0 + std::abs (x)) : std::sin (x * 1.15); }
    static double integral (double x, int c)
    {
        const double a = std::abs (x);
        return c == 0 ? a + std::log1p (std::exp (-2.0 * a)) : c == 1 ? a - std::log1p (a) : -std::cos (x * 1.15) / 1.15;
    }
};

/** Follows the pitch of a single voice or instrument (YIN on a 12 kHz copy of the signal). */
class PitchTracker
{
public:
    /** Hears from 65 Hz up. deep: from 26 Hz to about 300 Hz instead, for basses. */
    void prepare (double newRate, bool deep = false)
    {
        rate = newRate;
        factor = std::max (1, (int) std::lround (rate / (deep ? 4800.0 : 12000.0)));
        lowRate = rate / factor;
        filter[0].set (FilterType::lowpass, deep ? 880.0 : 2200.0, 0.54, 0.0, rate);
        filter[1].set (FilterType::lowpass, deep ? 880.0 : 2200.0, 1.31, 0.0, rate);
        reset();
    }

    void reset()
    {
        ring = {};
        filter[0].reset(); filter[1].reset();
        index = phase = sinceLast = 0;
        frequency = 0.0f;
    }

    /** True when a new estimate was made. */
    bool push (float x)
    {
        x = filter[1].process (filter[0].process (x, 0), 0);
        if (++phase < factor)
            return false;
        phase = 0;
        ring[(size_t) index] = x;
        index = (index + 1) % kRing;
        if (++sinceLast < 60)
            return false;
        sinceLast = 0;
        estimate();
        return true;
    }

    /** How long before the latest sample the last estimate was true, in seconds. */
    double getDelay() const    { return (kRing - 0.5 * (kWindow + 50)) / lowRate; }
    /** 0 while there is no clear pitch. */
    float getFrequency() const    { return frequency; }

private:
    static constexpr int kWindow = 256, kMaxLag = 190, kRing = kWindow + kMaxLag;

    void estimate()
    {
        std::array<float, kRing> x;
        float energy = 0.0f;
        for (int i = 0; i < kRing; ++i)
        {
            x[(size_t) i] = ring[(size_t) ((index + i) % kRing)];
            energy += x[(size_t) i] * x[(size_t) i];
        }
        if (energy < kRing * 1.0e-6f)   // quieter than about -60 dB
        {
            frequency = 0.0f;
            return;
        }

        std::array<float, kMaxLag> d, raw;
        d[0] = 1.0f;
        raw[0] = 0.0f;
        float running = 0.0f;
        for (int lag = 1; lag < kMaxLag; ++lag)
        {
            float sum = 0.0f;
            const float *a = x.data(), *b = x.data() + lag;
            for (int i = 0; i < kWindow; ++i)
            {
                const float diff = a[i] - b[i];
                sum += diff * diff;
            }
            running += sum;
            raw[(size_t) lag] = sum;
            d[(size_t) lag] = running > 0.0f ? sum * (float) lag / running : 1.0f;
        }

        const int shortest = std::max (3, (int) (lowRate / 1100.0));
        const auto dip = [] (const std::array<float, kMaxLag>& of, int lag)    // where between the samples the bottom is, and how deep
        {
            const float left = of[(size_t) lag - 1], mid = of[(size_t) lag], right = of[(size_t) lag + 1], curve = left - 2.0f * mid + right;
            const float shift = curve > 1.0e-9f ? std::clamp (0.5f * (left - right) / curve, -0.5f, 0.5f) : 0.0f;
            return std::pair (shift, mid - 0.25f * (left - right) * shift);
        };
        double cycle = 0.0;
        for (int lag = shortest; lag < kMaxLag - 1 && cycle <= 0.0; ++lag)
            // Between two samples a short cycle can look shallow, so for those go by the curve, if two cycles agree.
            if (d[(size_t) lag] <= d[(size_t) lag - 1] && d[(size_t) lag] <= d[(size_t) lag + 1]
                 && (d[(size_t) lag] < 0.15f || (lag < 32 && dip (d, lag).second < 0.15f && std::min ({ d[(size_t) lag * 2 - 1], d[(size_t) lag * 2], d[(size_t) lag * 2 + 1] }) < 0.15f)))
                cycle = lag + dip (raw, lag).first;
        if (cycle <= 0.0)
        {
            frequency = 0.0f;
            return;
        }
        // Look again between the samples, then across several cycles, which is that many times finer.
        const auto refine = [&x] (double around, double step)
        {
            std::array<float, 7> depth;
            int lowest = 1;
            for (int k = 0; k < 7; ++k)
            {
                const double lag = around + (k - 3) * step;
                const int whole = (int) lag;
                const float t = (float) (lag - whole);
                float sum = 0.0f;
                for (int i = 1; i < kWindow - 2; ++i)
                {
                    const float x0 = x[(size_t) (i + whole - 1)], x1 = x[(size_t) (i + whole)], x2 = x[(size_t) (i + whole + 1)], x3 = x[(size_t) (i + whole + 2)];
                    const float c1 = 0.5f * (x2 - x0), c2 = x0 - 2.5f * x1 + 2.0f * x2 - 0.5f * x3, c3 = 0.5f * (x3 - x0) + 1.5f * (x1 - x2);
                    const float diff = x[(size_t) i] - (((c3 * t + c2) * t + c1) * t + x1);
                    sum += diff * diff;
                }
                depth[(size_t) k] = sum;
                if (k > 0 && k < 6 && sum < depth[(size_t) lowest])
                    lowest = k;
            }
            const float left = depth[(size_t) lowest - 1], mid = depth[(size_t) lowest], right = depth[(size_t) lowest + 1], curve = left - 2.0f * mid + right;
            return around + (lowest - 3 + (curve > 1.0e-12f ? std::clamp (0.5f * (left - right) / curve, -0.5f, 0.5f) : 0.0f)) * step;
        };
        cycle = refine (cycle, 0.25);
        if (const int cycles = std::min (4, (int) ((kMaxLag - 5) / cycle)); cycles > 1)
            cycle = refine (cycle * cycles, 0.25) / cycles;
        frequency = (float) (lowRate / cycle);
    }

    double rate = 48000.0, lowRate = 12000.0;
    int factor = 4, index = 0, phase = 0, sinceLast = 0;
    std::array<Biquad, 2> filter;
    std::array<float, kRing> ring {};
    float frequency = 0.0f;
};

/** Changes pitch without changing speed. Skips or repeats whole cycles when it knows the pitch, so
    single voices stay smooth. Falls back to short overlapping slices for chords and noise. */
class PitchShifter
{
public:
    void prepare (double newRate)
    {
        rate = newRate;
        for (auto& line : lines)
            line.prepare (0.4, rate);
        reset();
    }

    void reset()
    {
        for (auto& line : lines)
            line.clear();
        delay = 4.0;
        fadeLeft = 0;
    }

    /** slice: the fallback length in seconds. */
    void process (float& left, float& right, double ratio, float frequency, double slice)
    {
        lines[0].write (left);
        lines[1].write (right);
        ratio = std::clamp (ratio, 0.25, 4.0);
        delay += 1.0 - ratio;
        oldDelay += 1.0 - ratio;

        if (fadeLeft == 0)
        {
            double jump = slice * rate;
            pitched = frequency > 0.0f;
            if (pitched)
            {
                const double period = rate / frequency;
                jump = period * std::ceil (0.006 * rate / period);
            }
            const int fade = (int) std::min (jump * 0.9, (pitched ? 0.005 : slice * 0.5) * rate);
            const double nearest = 4.0 + std::max (0.0, ratio - 1.0) * fade;

            double next = delay;
            if (delay < nearest)
                next = delay + jump * std::ceil ((nearest - delay) / jump);
            else if (delay > nearest + jump * 1.5)
                next = delay - jump * std::floor ((delay - nearest) / jump);
            if (std::abs (next - delay) > 1.0e-6)
            {
                oldDelay = delay;
                delay = next;
                fadeLeft = fadeLength = std::max (8, fade);
            }
        }

        float gainNew = 1.0f, gainOld = 0.0f;
        if (fadeLeft > 0)
        {
            const float t = 1.0f - (float) fadeLeft / (float) fadeLength;
            gainNew = pitched ? t : std::sin (t * 1.5707963f);
            gainOld = pitched ? 1.0f - t : std::cos (t * 1.5707963f);
            --fadeLeft;
        }
        left  = lines[0].read (delay) * gainNew;
        right = lines[1].read (delay) * gainNew;
        if (gainOld > 0.0f)
        {
            left  += lines[0].read (oldDelay) * gainOld;
            right += lines[1].read (oldDelay) * gainOld;
        }
    }

private:
    double rate = 48000.0, delay = 4.0, oldDelay = 4.0;
    int fadeLeft = 0, fadeLength = 1;
    bool pitched = false;
    std::array<Delay, 2> lines;
};

/** Changes the pitch of a single voice while leaving the shape of the mouth alone, or the other way round.
    Cuts the sound into grains two cycles long and lays them down closer together or further apart.
    Everything comes out latency() samples late, whether it's being shifted or not. */
class VoiceShifter
{
public:
    void prepare (double newRate)
    {
        rate = newRate;
        lag = (int) (0.014 * rate);
        for (auto& line : lines)
            line.prepare (0.12, rate);
        reset();
    }
    void reset()
    {
        for (auto& line : lines)
            line.clear();
        for (auto& g : grains)
            g.active = false;
        now = 0;
        next = 0.0;
        lastPeriod = 0.0;
    }
    int latency() const    { return lag; }

    /** frequency: the voice's pitch now, or 0 for breath and consonants, which pass through as they are. */
    void process (float& left, float& right, double pitchRatio, double formantRatio, float frequency)
    {
        lines[0].write (left);
        lines[1].write (right);
        const double out = (double) (now - lag);

        const double period = frequency > 0.0f ? std::clamp (rate / (double) frequency, rate / 1200.0, rate / 66.0) : 0.0;
        const double reach = period > 0.0 ? period / std::clamp (formantRatio, 0.5, 2.0) : 0.006 * rate;
        if (out >= next - reach)
            launch (out, period, reach, std::clamp (pitchRatio, 0.25, 4.0), std::clamp (formantRatio, 0.5, 2.0));

        left = right = 0.0f;
        float weight = 0.0f;
        for (auto& g : grains)
        {
            if (! g.active)
                continue;
            const double u = out - g.centre;
            if (u >= g.reach)
            {
                g.active = false;
                continue;
            }
            const float window = u <= -g.reach ? 0.0f : 0.5f + 0.5f * (float) std::cos (kPi * u / g.reach);
            const double behind = (double) now - (g.source + u * g.speed);
            left  += lines[0].read (behind) * window * g.gain;
            right += lines[1].read (behind) * window * g.gain;
            weight += window;
        }
        // Where grains lie far apart the gaps are part of the sound. Where they pile up, keep the level.
        if (weight > 1.2f)
        {
            const float level = 1.0f / std::sqrt (weight / 1.2f);
            left *= level;
            right *= level;
        }
        ++now;
    }

private:
    struct Grain { bool active = false; double centre = 0.0, source = 0.0, reach = 1.0, speed = 1.0; float gain = 1.0f; };

    void launch (double out, double period, double reach, double pitchRatio, double formantRatio)
    {
        const double centre = std::max (next, out - reach);
        double source = centre, speed = 1.0, step = 0.006 * rate;
        if (period > 0.0)
        {
            speed = formantRatio;
            step = period / pitchRatio;
            if (lastPeriod > 0.0)
            {
                // Stay a whole number of cycles from the last grain, then line up exactly.
                source = lastSource + std::round ((centre - lastSource) / period) * period;
                source = align (source, period, period * 0.12);
            }
            else
            {
                lastSource = source;
                source = align (source, period, period * 0.5);
            }
        }
        lastSource = source;
        lastPeriod = period;
        next = centre + step;
        for (auto& g : grains)
            if (! g.active)
            {
                g = { true, centre, source, reach, speed, period > 0.0 && pitchRatio < 1.0 ? (float) std::sqrt (1.0 / std::max (0.4, pitchRatio)) : 1.0f };
                return;
            }
    }

    /** Finds the spot near a guess that matches the last grain best and has the loudest part of the cycle in the middle.
        Grains overlap where they're quiet then, so moving them apart doesn't cancel anything. */
    double align (double guess, double period, double search) const
    {
        const int width = (int) (period * 0.5), hop = std::max (1, width / 40);
        const bool first = lastPeriod <= 0.0;
        constexpr int kSide = 16;
        const double stride = search / kSide;
        std::array<double, 2 * kSide + 1> scores;
        int best = 0;
        for (int k = 0; k <= 2 * kSide; ++k)
        {
            const double shift = (k - kSide) * stride;
            float both = 0.0f, power = 1.0e-9f, reference = 1.0e-9f, middle = 0.0f;
            for (int i = -width; i <= width; i += hop)
            {
                const float a = lines[0].read ((double) now - lastSource - i), b = lines[0].read ((double) now - guess - shift - i);
                both += a * b;
                power += b * b;
                reference += a * a;
                middle += b * b * std::max (0.0f, 1.0f - 2.0f * (float) std::abs (i) / (float) width);
            }
            scores[(size_t) k] = (first ? 0.0 : both / std::sqrt (power * reference)) + (first ? 1.0 : 0.25) * middle / power - 1.0e-6 * std::abs (shift);
            if (scores[(size_t) k] > scores[(size_t) best])
                best = k;
        }
        double between = 0.0;
        if (best > 0 && best < 2 * kSide)
        {
            const double left = scores[(size_t) best - 1], right = scores[(size_t) best + 1], curve = left - 2.0 * scores[(size_t) best] + right;
            if (curve < -1.0e-12)
                between = std::clamp (0.5 * (left - right) / curve, -0.5, 0.5);
        }
        return guess + (best - kSide + between) * stride;
    }

    double rate = 48000.0, next = 0.0, lastSource = 0.0, lastPeriod = 0.0;
    std::int64_t now = 0;
    int lag = 672;
    std::array<Delay, 2> lines;
    std::array<Grain, 24> grains;
};

/** Six prime-length delays feeding each other, with two all-passes in front to thicken the start. */
class Reverb
{
public:
    void prepare (double newRate)
    {
        rate = newRate;
        for (auto& line : lines)
            line.prepare (0.25, rate);
        for (auto& line : diffusers)
            line.prepare (0.03, rate);
        size.prepare (0.15, rate);
    }
    void reset()
    {
        for (auto& line : lines) line.clear();
        for (auto& line : diffusers) line.clear();
        for (auto& f : filters) f.state = 0.0f;
    }
    /** scale: room size, 0.7 to 1.7. seconds: time to fall 60 dB. */
    void set (float scale, float seconds, float cutoffHz)
    {
        size.set (scale);
        for (size_t i = 0; i < 6; ++i)
        {
            gain[i] = std::pow (10.0f, -3.0f * kPrimes[i] / 48000.0f * size.target / seconds);
            filters[i].setCutoff (cutoffHz, rate);
        }
    }
    void process (float& left, float& right)
    {
        const float scale = size.next() * (float) (rate / 48000.0);
        float in[2] { left, right };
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
        left  = 0.75f * (out[0] - out[2] + out[4] + 0.3f * out[5]);
        right = 0.75f * (out[1] - out[3] + out[5] + 0.3f * out[4]);
    }

private:
    static constexpr std::array<float, 6> kPrimes { 1553, 1861, 2203, 2593, 2903, 3301 };
    double rate = 48000.0, wander = 0.0;
    Smooth size;
    std::array<float, 6> gain {};
    std::array<OnePole, 6> filters;
    std::array<Delay, 6> lines;
    std::array<Delay, 4> diffusers;
};

/** The mouth's resonances for one of six vowels: A E I O U and a dark OO. */
constexpr std::array<std::array<float, 4>, 6> kVowels {{ { 730, 1090, 2440, 3600 }, { 530, 1840, 2480, 3700 }, { 270, 2290, 3010, 3900 },
                                                         { 570, 840, 2410, 3300 }, { 440, 1020, 2240, 3200 }, { 325, 700, 2530, 3500 } }};
/** position runs from 0 to 1 through all six. */
inline float vowelFormant (float position, int index)
{
    const float x = position * 5.0f;
    const auto first = (size_t) std::clamp ((int) x, 0, 4);
    return mixLinear (kVowels[first][(size_t) index], kVowels[first + 1][(size_t) index], x - (float) first);
}

/** Nearest note of a major or minor scale, as a MIDI note number. */
inline float snapToScale (float note, int root, bool minor)
{
    static constexpr std::array<int, 7> kMajor { 0, 2, 4, 5, 7, 9, 11 }, kMinor { 0, 2, 3, 5, 7, 8, 10 };
    float best = note, distance = 100.0f;
    const int octave = (int) std::floor ((note - (float) root) / 12.0f);
    for (int o = octave - 1; o <= octave + 1; ++o)
        for (const int step : minor ? kMinor : kMajor)
        {
            const float candidate = (float) (root + o * 12 + step);
            if (std::abs (candidate - note) < distance)
            {
                distance = std::abs (candidate - note);
                best = candidate;
            }
        }
    return best;
}

inline float noteToFrequency (float note)  { return 440.0f * std::exp2 ((note - 69.0f) / 12.0f); }
inline float frequencyToNote (float hz)    { return 69.0f + 12.0f * std::log2 (hz / 440.0f); }

/** Stereo-linked compressor gain with a soft knee. */
class Compressor
{
public:
    void reset()    { reduction = 0.0f; }

    /** Returns the gain to apply. Times are one-pole amounts. */
    float next (float level, float threshold, float ratio, float knee, float attack, float release)
    {
        const float db = level > 1.0e-6f ? 20.0f * std::log10 (level) : -120.0f;
        const float target = curve (db, threshold, ratio, knee);
        reduction += (target < reduction ? attack : release) * (target - reduction);
        return std::pow (10.0f, reduction * 0.05f);
    }

    static float curve (float db, float threshold, float ratio, float knee)
    {
        const float over = db - threshold, slope = 1.0f / ratio - 1.0f;
        if (over <= -knee * 0.5f)   return 0.0f;
        if (over >= knee * 0.5f)    return over * slope;
        const float x = over + knee * 0.5f;
        return slope * x * x / (2.0f * knee);
    }

    float reduction = 0.0f;   // dB, negative

};

} // namespace root::dsp
