#pragma once

#include "Dsp.h"

/** What guitar gear is made of: clipping at a higher sample rate, a real amp's tone controls, and speakers. */
namespace root::dsp
{

/** Doubles or halves the sample rate with two chains of all-passes (Valenzuela and Constantinides). Cheap, and next to no delay. */
class Halfband
{
public:
    /** transition: the width of the slope as a part of the higher rate. */
    void design (double transition, double attenuationDb)
    {
        double k = std::tan ((1.0 - transition * 2.0) * kPi / 4.0);
        k *= k;
        const double root = std::pow (1.0 - k * k, 0.25), e = 0.5 * (1.0 - root) / (1.0 + root), e4 = e * e * e * e;
        const double q = e * (1.0 + e4 * (2.0 + e4 * (15.0 + 150.0 * e4)));
        const double power = std::pow (10.0, -attenuationDb / 10.0), a = power / (1.0 - power);
        int order = (int) std::ceil (std::log (a * a / 16.0) / std::log (q));
        order = std::clamp (order | 1, 3, kMost * 2 + 1);
        count = (order - 1) / 2;
        for (int index = 0; index < count; ++index)
        {
            const double c = index + 1;
            double top = 0.0, bottom = 0.5;
            for (int i = 0; i < 12; ++i)
                top += std::pow (q, i * (i + 1)) * std::sin ((2 * i + 1) * c * kPi / order) * (i % 2 == 0 ? 1.0 : -1.0);
            for (int i = 1; i < 12; ++i)
                bottom += std::pow (q, i * i) * std::cos (2 * i * c * kPi / order) * (i % 2 == 0 ? 1.0 : -1.0);
            const double w = top * std::pow (q, 0.25) / bottom, w2 = w * w;
            const double x = std::sqrt ((1.0 - w2 * k) * (1.0 - w2 / k)) / (1.0 + w2);
            amounts[(size_t) index] = (float) ((1.0 - x) / (1.0 + x));
        }
        reset();
    }
    void reset()    { state = {}; }

    void up (float in, float* out)
    {
        out[0] = chain (in, 0);
        out[1] = chain (in, 1);
    }
    float down (const float* in)    { return 0.5f * (chain (in[1], 0) + chain (in[0], 1)); }

private:
    static constexpr int kMost = 12;
    float chain (float x, int first)
    {
        for (int i = first; i < count; i += 2)
        {
            auto& s = state[(size_t) i];
            const float y = (x - s.out) * amounts[(size_t) i] + s.in;
            s.in = x;
            s.out = x = y;
        }
        return x;
    }
    struct Stage { float in = 0.0f, out = 0.0f; };
    std::array<Stage, kMost> state {};
    std::array<float, kMost> amounts {};
    int count = 0;
};

/** Runs something harsh, such as clipping, at four times the sample rate so it doesn't fold back as aliasing. */
class Oversampler
{
public:
    void prepare()
    {
        for (auto* half : { &up1, &down1 })
            half->design (0.045, 90.0);
        for (auto* half : { &up2, &down2 })
            half->design (0.14, 90.0);
    }
    void reset()    { up1.reset(); up2.reset(); down1.reset(); down2.reset(); }

    template <typename Function>
    float process (float x, Function&& function)
    {
        float two[2], four[4];
        up1.up (x, two);
        up2.up (two[0], four);
        up2.up (two[1], four + 2);
        for (auto& sample : four)
            sample = function (sample);
        two[0] = down2.down (four);
        two[1] = down2.down (four + 2);
        return down1.down (two);
    }

private:
    Halfband up1, up2, down1, down2;
};

/** Close to tanh, and a good deal cheaper. */
inline float softClip (float x)
{
    x = std::clamp (x, -3.0f, 3.0f);
    return x * (27.0f + x * x) / (27.0f + 9.0f * x * x);
}

/** A triode: rounds one side early and the other late, which gives even harmonics. */
inline float tube (float x)    { return x > 0.0f ? softClip (x) : 1.4f * softClip (x / 1.4f); }

/** Takes out the very lowest frequencies and any offset. */
struct Coupling
{
    float state = 0.0f, amount = 0.001f;
    void set (double hz, double rate)    { amount = (float) (1.0 - std::exp (-2.0 * kPi * hz / rate)); }
    float process (float x)              { state += amount * (x - state); return x - state; }
};

/** The bass, middle and treble controls of a guitar amp, worked out from the parts in the circuit, so they
    pull on each other the way the real ones do. Formula: David Yeh, "Discretization of the '59 Fender Bassman tone stack". */
class ToneStack
{
public:
    struct Parts { double r1, r2, r3, r4, c1, c2, c3; };

    void set (const Parts& p, double bass, double middle, double treble, double rate)
    {
        const double l = std::pow (std::clamp (bass, 0.0, 1.0), 2.2) * 0.999 + 0.001, m = std::clamp (middle, 0.0, 1.0), t = std::clamp (treble, 0.0, 1.0);
        if (std::abs (l - lastL) + std::abs (m - lastM) + std::abs (t - lastT) < 1.0e-6)
            return;
        lastL = l; lastM = m; lastT = t;
        const auto [r1, r2, r3, r4, c1, c2, c3] = p;
        const double c12 = c1 * c2, c13 = c1 * c3, c23 = c2 * c3, c123 = c12 * c3, r33 = r3 * r3;

        const double b1 = t * c1 * r1 + m * c3 * r3 + l * (c1 * r2 + c2 * r2) + (c1 * r3 + c2 * r3);
        const double b2 = t * (c12 * r1 * r4 + c13 * r1 * r4) - m * m * (c13 * r33 + c23 * r33) + m * (c13 * r1 * r3 + c13 * r33 + c23 * r33)
                           + l * (c12 * r1 * r2 + c12 * r2 * r4 + c13 * r2 * r4) + l * m * (c13 * r2 * r3 + c23 * r2 * r3)
                           + (c12 * r1 * r3 + c12 * r3 * r4 + c13 * r3 * r4);
        const double b3 = l * m * (c123 * r1 * r2 * r3 + c123 * r2 * r3 * r4) - m * m * (c123 * r1 * r33 + c123 * r33 * r4) + m * (c123 * r1 * r33 + c123 * r33 * r4)
                           + t * c123 * r1 * r3 * r4 - t * m * c123 * r1 * r3 * r4 + t * l * c123 * r1 * r2 * r4;
        const double a1 = (c1 * r1 + c1 * r3 + c2 * r3 + c2 * r4 + c3 * r4) + m * c3 * r3 + l * (c1 * r2 + c2 * r2);
        const double a2 = m * (c13 * r1 * r3 - c23 * r3 * r4 + c13 * r33 + c23 * r33) + l * m * (c13 * r2 * r3 + c23 * r2 * r3) - m * m * (c13 * r33 + c23 * r33)
                           + l * (c12 * r2 * r4 + c12 * r1 * r2 + c13 * r2 * r4 + c23 * r2 * r4)
                           + (c12 * r1 * r4 + c13 * r1 * r4 + c12 * r3 * r4 + c12 * r1 * r3 + c13 * r3 * r4 + c23 * r3 * r4);
        const double a3 = l * m * (c123 * r1 * r2 * r3 + c123 * r2 * r3 * r4) - m * m * (c123 * r1 * r33 + c123 * r33 * r4)
                           + m * (c123 * r33 * r4 + c123 * r1 * r33 - c123 * r1 * r3 * r4) + l * c123 * r1 * r2 * r4 + c123 * r1 * r3 * r4;

        const double c = 2.0 * rate, cc = c * c, ccc = cc * c;
        const double n = -1.0 / (1.0 + a1 * c + a2 * cc + a3 * ccc);
        B = { (-b1 * c - b2 * cc - b3 * ccc) * n, (-b1 * c + b2 * cc + 3.0 * b3 * ccc) * n, (b1 * c + b2 * cc - 3.0 * b3 * ccc) * n, (b1 * c - b2 * cc + b3 * ccc) * n };
        A = { (-3.0 - a1 * c + a2 * cc + 3.0 * a3 * ccc) * n, (-3.0 + a1 * c + a2 * cc - 3.0 * a3 * ccc) * n, (-1.0 + a1 * c - a2 * cc + a3 * ccc) * n };
    }
    void reset()    { state = {}; }

    float process (float x, int channel)
    {
        auto& s = state[(size_t) channel];
        const double y = B[0] * x + s[0];
        s[0] = B[1] * x - A[0] * y + s[1];
        s[1] = B[2] * x - A[1] * y + s[2];
        s[2] = B[3] * x - A[2] * y;
        return (float) y;
    }

private:
    std::array<double, 4> B {};
    std::array<double, 3> A {};
    std::array<std::array<double, 3>, 2> state {};
    double lastL = -1.0, lastM = -1.0, lastT = -1.0;
};

/** A speaker in a box with a microphone in front of it. */
class Cabinet
{
public:
    static constexpr const char* kNames = "Off|Open 1x12|Tweed 2x12|Closed 4x12|Bass 8x10";
    static constexpr int kCount = 5;

    void prepare (double newRate)
    {
        rate = newRate;
        for (auto& line : reflections)
            line.prepare (0.006, rate);
        reset();
    }
    void reset()
    {
        for (auto& f : filters)
            f.reset();
        for (auto& line : reflections)
            line.clear();
    }

    /** mic: 0 is the edge of the cone, dark and round. 1 is right at its centre, bright and close. */
    void set (int box, float mic)
    {
        struct Shape { double low, lowQ, thump, thumpDb, box, boxDb, bite, biteDb, top; float edge; };
        static constexpr std::array<Shape, kCount - 1> kShapes {{
            { 85.0, 0.9, 130.0, 3.0, 420.0, -3.0, 2500.0, 5.0, 4800.0, 0.32f },
            { 80.0, 0.8, 110.0, 4.0, 480.0, -4.0, 2900.0, 6.0, 5200.0, 0.26f },
            { 72.0, 1.1, 105.0, 5.0, 400.0, -5.0, 3300.0, 5.5, 4700.0, 0.15f },
            { 42.0, 0.9, 80.0, 3.0, 600.0, -2.5, 1900.0, 3.5, 3600.0, 0.12f } }};
        on = box > 0;
        if (! on)
            return;
        const auto& s = kShapes[(size_t) std::clamp (box - 1, 0, kCount - 2)];
        filters[0].set (FilterType::highpass, s.low, s.lowQ, 0.0, rate);
        filters[1].set (FilterType::peaking, s.thump, 1.2, s.thumpDb + 2.0 * (mic - 0.5), rate);
        filters[2].set (FilterType::peaking, s.box, 0.8, s.boxDb, rate);
        filters[3].set (FilterType::peaking, s.bite * (0.8 + 0.4 * mic), 1.3, s.biteDb + 6.0 * (mic - 0.5), rate);
        filters[4].set (FilterType::lowpass, s.top * (0.62 + 0.76 * mic), 0.9, 0.0, rate);
        filters[5].set (FilterType::lowpass, s.top * (0.8 + 0.9 * mic), 0.6, 0.0, rate);
        filters[6].set (FilterType::notch, s.top * (1.05 + 0.35 * mic), 1.6, 0.0, rate);
        edge = s.edge * (1.2f - 0.7f * mic);
    }

    float process (float x, int channel)
    {
        if (! on)
            return x;
        // Sound from the back and sides of the box arrives a moment later and colours the rest.
        auto& line = reflections[(size_t) channel];
        line.write (x);
        x += edge * (0.6f * line.read (0.00043 * rate) - 0.5f * line.read (0.00108 * rate) + 0.35f * line.read (0.0019 * rate) - 0.22f * line.read (0.0031 * rate));
        for (auto& f : filters)
            x = f.process (x, channel);
        return x;
    }

private:
    double rate = 48000.0;
    std::array<Biquad, 7> filters;
    std::array<Delay, 2> reflections;
    float edge = 0.0f;
    bool on = false;
};

} // namespace root::dsp
