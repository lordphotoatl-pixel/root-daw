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
#include "dsp/gx_champ.inc"
#include "dsp/gx_epiphone.inc"
#include "dsp/gx_orangedarkterror.inc"
#include "dsp/gx_plexiel34.inc"
#include "dsp/gx_princeton.inc"
#include "dsp/gx_supersonic.inc"
}
std::vector<GxCircuit> gx_tables()
{
    return {
        { "champ", [] () -> PluginDef* { return gx_champ::champ::plugin(); }, nullptr, true, {  } },
        { "epiphone", [] () -> PluginDef* { return gx_epiphone::epiphone::plugin(); }, nullptr, true, {  } },
        { "orangedarkterror", [] () -> PluginDef* { return gx_orangedarkterror::orangedarkterror::plugin(); }, nullptr, true, {  } },
        { "plexiel34", [] () -> PluginDef* { return gx_plexiel34::plexiel34::plugin(); }, nullptr, true, {  } },
        { "princeton", [] () -> PluginDef* { return gx_princeton::princeton::plugin(); }, nullptr, true, {  } },
        { "supersonic", [] () -> PluginDef* { return gx_supersonic::supersonic::plugin(); }, nullptr, true, {  } },
    };
}
