// Written for Root.
#include "all.h"
#include <array>
#include <iterator>
#include <type_traits>
#include "rakarrack.h"

thread_local unsigned int SAMPLE_RATE = 48000;
thread_local float fSAMPLE_RATE = 48000.0f, cSAMPLE_RATE = 1.0f / 48000.0f;
int error_num = 0, pdata[50] {};

void setRakRate (double rate)
{
    SAMPLE_RATE = (unsigned int) rate;
    fSAMPLE_RATE = (float) rate;
    cSAMPLE_RATE = 1.0f / fSAMPLE_RATE;
}

//==============================================================================
// Twice the rate and back, with a short filter.
namespace
{
constexpr int kTaps = 31;
const std::array<float, kTaps>& halfband()
{
    static const auto taps = []
    {
        std::array<float, kTaps> t {};
        float sum = 0.0f;
        for (int i = 0; i < kTaps; ++i)
        {
            const double x = i - kTaps / 2, pi = 3.14159265358979;
            const double sinc = x == 0.0 ? 0.5 : std::sin (pi * x * 0.5) / (pi * x);
            t[(size_t) i] = (float) (sinc * (0.42 + 0.5 * std::cos (2.0 * pi * x / (kTaps + 1)) + 0.08 * std::cos (4.0 * pi * x / (kTaps + 1))));
            sum += t[(size_t) i];
        }
        for (auto& v : t) v /= sum;
        return t;
    }();
    return taps;
}
}
Resample::Resample (int)                    { cleanup(); }
Resample::~Resample()                       {}
void Resample::cleanup()                    { std::fill (std::begin (line), std::end (line), 0.0f); }
void Resample::out (float*, float*, float*, float*, int, double) {}
void Resample::mono_out (float* in, float* result, int frames, double ratio, int)
{
    const auto& taps = halfband();
    const auto push = [&] (float v) { std::memmove (line, line + 1, sizeof (float) * (kTaps - 1)); line[kTaps - 1] = v; };
    const auto get = [&] { float s = 0.0f; for (int t = 0; t < kTaps; ++t) s += line[t] * taps[(size_t) t]; return s; };
    if (ratio > 1.0)
        for (int i = 0; i < frames; ++i)
        {
            push (in[i] * 2.0f);
            result[2 * i] = get();
            push (0.0f);
            result[2 * i + 1] = get();
        }
    else
        for (int i = 0; i < frames / 2; ++i)
        {
            push (in[2 * i]);
            result[i] = get();
            push (in[2 * i + 1]);
        }
}

//==============================================================================
namespace
{
template <typename T> struct Held : RakEffect
{
    Held() : fx (left, right)               {}
    void change (int what, int v) override
    {
        if constexpr (requires { fx.Gate_Change (what, v); })             fx.Gate_Change (what, v);
        else if constexpr (requires { fx.Expander_Change (what, v); })    fx.Expander_Change (what, v);
        else if constexpr (requires { fx.Compressor_Change (what, v); })  fx.Compressor_Change (what, v);
        else                                                              fx.changepar (what, v);
    }
    int value (int what) override           { return fx.getpar (what); }
    void preset (int n) override
    {
        if constexpr (requires { fx.Gate_Change_Preset (n); })                fx.Gate_Change_Preset (n);
        else if constexpr (requires { fx.Expander_Change_Preset (n); })       fx.Expander_Change_Preset (n);
        else if constexpr (requires { fx.Compressor_Change_Preset (0, n); })  fx.Compressor_Change_Preset (0, n);
        else if constexpr (requires { fx.setpreset (0, n); })                 fx.setpreset (0, n);
        else                                                                  fx.setpreset (n);
    }
    void clear() override                   { if constexpr (requires { fx.cleanup(); }) fx.cleanup(); }
    float dryness() override
    {
        if constexpr (std::is_same_v<T, Dflange> || std::is_same_v<T, EQ>)    return -1.0f;
        else if constexpr (requires { fx.outvolume; })                       return fx.outvolume;
        else                                                                 return -1.0f;
    }
    void out (float* l, float* r) override
    {
        std::copy_n (l, PERIOD, left);
        std::copy_n (r, PERIOD, right);
        fx.out (left, right);
        std::copy_n (left, PERIOD, l);
        std::copy_n (right, PERIOD, r);
    }
    float left[PERIOD * 2] {}, right[PERIOD * 2] {};
    T fx;
};

#define KNOBS(...) { __VA_ARGS__ }
#define RAKARRACK(name, type, list) const RakKnob k##name[] KNOBS list;
#include "list.inc"
#undef RAKARRACK
}

const RakEntry kRakEffects[] {
#define RAKARRACK(name, type, list) { #name, [] () -> RakEffect* { return new Held<type>(); }, (int) std::size (k##name), k##name },
#include "list.inc"
#undef RAKARRACK
};
const int kNumRakEffects = (int) std::size (kRakEffects);
