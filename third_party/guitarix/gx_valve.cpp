// Made by tools/more/import_guitarix.py
#include "gx.h"
using std::signbit;
#undef max
#undef min
#define max(x, y) (((x) > (y)) ? (x) : (y))
#define min(x, y) (((x) < (y)) ? (x) : (y))
template <int N> inline float faustpower (float x)    { return std::pow (x, (float) N); }
template <int N> inline double faustpower (double x)  { return std::pow (x, (double) N); }
template <int N> inline int faustpower (int x)        { if constexpr (N <= 0) return 1; else return x * faustpower<N - 1> (x); }
template <class T> inline T mydsp_faustpower2_f (T x) { return x * x; }
template <class T> inline T mydsp_faustpower3_f (T x) { return x * x * x; }
template <class T> inline T mydsp_faustpower4_f (T x) { return x * x * x * x; }
template <class T> inline T mydsp_faustpower5_f (T x) { return x * x * x * x * x; }
template <class T> inline T mydsp_faustpower6_f (T x) { return x * x * x * x * x * x; }
template <class T> inline T mydsp_faustpower7_f (T x) { return x * x * x * x * x * x * x; }
template <class T> inline T mydsp_faustpower8_f (T x) { return x * x * x * x * x * x * x * x; }
template <class T> inline T mydsp_faustpower9_f (T x) { return x * x * x * x * x * x * x * x * x; }
template <class T> inline T mydsp_faustpower10_f (T x) { return x * x * x * x * x * x * x * x * x * x; }
template <class T> inline T mydsp_faustpower11_f (T x) { return x * x * x * x * x * x * x * x * x * x * x; }
template <class T> inline T mydsp_faustpower12_f (T x) { return x * x * x * x * x * x * x * x * x * x * x * x; }
namespace {
#include "tables/valve.h"
#include "dsp/gx_gx_ampmodul.inc"
#include "dsp/gx_gxamp.inc"
#include "dsp/gx_gxamp10.inc"
#include "dsp/gx_gxamp11.inc"
#include "dsp/gx_gxamp12.inc"
#include "dsp/gx_gxamp13.inc"
#include "dsp/gx_gxamp14.inc"
#include "dsp/gx_gxamp15.inc"
#include "dsp/gx_gxamp16.inc"
#include "dsp/gx_gxamp17.inc"
#include "dsp/gx_gxamp18.inc"
#include "dsp/gx_gxamp2.inc"
#include "dsp/gx_gxamp3.inc"
#include "dsp/gx_gxamp4.inc"
#include "dsp/gx_gxamp5.inc"
#include "dsp/gx_gxamp6.inc"
#include "dsp/gx_gxamp7.inc"
#include "dsp/gx_gxamp8.inc"
#include "dsp/gx_gxamp9.inc"
#include "dsp/gx_gxmetal_amp.inc"
#include "dsp/gx_gxmetal_head.inc"
}
std::vector<GxCircuit> gx_valve()
{
    return {
        { "gx_ampmodul", [] () -> PluginDef* { return gx_gx_ampmodul::gx_ampmodul::plugin(); }, nullptr, true, {  } },
        { "gxamp", [] () -> PluginDef* { return gx_gxamp::gxamp::plugin(); }, nullptr, true, {  } },
        { "gxamp10", [] () -> PluginDef* { return gx_gxamp10::gxamp10::plugin(); }, nullptr, true, {  } },
        { "gxamp11", [] () -> PluginDef* { return gx_gxamp11::gxamp11::plugin(); }, nullptr, true, {  } },
        { "gxamp12", [] () -> PluginDef* { return gx_gxamp12::gxamp12::plugin(); }, nullptr, true, {  } },
        { "gxamp13", [] () -> PluginDef* { return gx_gxamp13::gxamp13::plugin(); }, nullptr, true, {  } },
        { "gxamp14", [] () -> PluginDef* { return gx_gxamp14::gxamp14::plugin(); }, nullptr, true, {  } },
        { "gxamp15", [] () -> PluginDef* { return gx_gxamp15::gxamp15::plugin(); }, nullptr, true, {  } },
        { "gxamp16", [] () -> PluginDef* { return gx_gxamp16::gxamp16::plugin(); }, nullptr, true, {  } },
        { "gxamp17", [] () -> PluginDef* { return gx_gxamp17::gxamp17::plugin(); }, nullptr, true, {  } },
        { "gxamp18", [] () -> PluginDef* { return gx_gxamp18::gxamp18::plugin(); }, nullptr, true, {  } },
        { "gxamp2", [] () -> PluginDef* { return gx_gxamp2::gxamp2::plugin(); }, nullptr, true, {  } },
        { "gxamp3", [] () -> PluginDef* { return gx_gxamp3::gxamp3::plugin(); }, nullptr, true, {  } },
        { "gxamp4", [] () -> PluginDef* { return gx_gxamp4::gxamp4::plugin(); }, nullptr, true, {  } },
        { "gxamp5", [] () -> PluginDef* { return gx_gxamp5::gxamp5::plugin(); }, nullptr, true, {  } },
        { "gxamp6", [] () -> PluginDef* { return gx_gxamp6::gxamp6::plugin(); }, nullptr, true, {  } },
        { "gxamp7", [] () -> PluginDef* { return gx_gxamp7::gxamp7::plugin(); }, nullptr, true, {  } },
        { "gxamp8", [] () -> PluginDef* { return gx_gxamp8::gxamp8::plugin(); }, nullptr, true, {  } },
        { "gxamp9", [] () -> PluginDef* { return gx_gxamp9::gxamp9::plugin(); }, nullptr, true, {  } },
        { "gxmetal_amp", nullptr, [] () -> PluginLV2* { return gx_gxmetal_amp::gxmetal_amp::plugin(); }, false, { { "HIGHGAIN", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "DRIVE", (float) 1.0, (float) 1.0, (float) 2e+01, (float) 0.1 }, { "PREGAIN", (float) -6.0, (float) -2e+01, (float) 2e+01, (float) 0.1 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "GAIN1", (float) -6.0, (float) -2e+01, (float) 2e+01, (float) 0.1 } } },
        { "gxmetal_head", nullptr, [] () -> PluginLV2* { return gx_gxmetal_head::gxmetal_head::plugin(); }, false, { { "HIGHGAIN", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "DRIVE", (float) 0.35, (float) 0.0, (float) 1.0, (float) 0.01 }, { "PREGAIN", (float) -6.0, (float) -2e+01, (float) 2e+01, (float) 0.1 }, { "GAIN1", (float) -6.0, (float) -2e+01, (float) 2e+01, (float) 0.1 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
    };
}
