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
#include "tables/trany.h"
#include "dsp/gx_astrofuzz.inc"
#include "dsp/gx_axface.inc"
#include "dsp/gx_bfuzz.inc"
#include "dsp/gx_buzz.inc"
#include "dsp/gx_cstb.inc"
#include "dsp/gx_foxeylady.inc"
#include "dsp/gx_fumaster.inc"
#include "dsp/gx_fuzzfacerm.inc"
#include "dsp/gx_muff.inc"
#include "dsp/gx_rolandwah.inc"
#include "dsp/gx_susta.inc"
}
std::vector<GxCircuit> gx_trany()
{
    return {
        { "astrofuzz", [] () -> PluginDef* { return gx_astrofuzz::pluginlib::astrofuzz::plugin(); }, nullptr, false, {  } },
        { "axface", [] () -> PluginDef* { return gx_axface::pluginlib::axface::plugin(); }, nullptr, false, {  } },
        { "bfuzz", [] () -> PluginDef* { return gx_bfuzz::pluginlib::bfuzz::plugin(); }, nullptr, false, {  } },
        { "buzz", [] () -> PluginDef* { return gx_buzz::pluginlib::buzz::plugin(); }, nullptr, false, {  } },
        { "cstb", [] () -> PluginDef* { return gx_cstb::pluginlib::cstb::plugin(); }, nullptr, false, {  } },
        { "foxeylady", [] () -> PluginDef* { return gx_foxeylady::pluginlib::foxeylady::plugin(); }, nullptr, false, {  } },
        { "fumaster", [] () -> PluginDef* { return gx_fumaster::pluginlib::fumaster::plugin(); }, nullptr, false, {  } },
        { "fuzzfacerm", [] () -> PluginDef* { return gx_fuzzfacerm::pluginlib::fuzzfacerm::plugin(); }, nullptr, false, {  } },
        { "muff", [] () -> PluginDef* { return gx_muff::pluginlib::muff::plugin(); }, nullptr, false, {  } },
        { "rolandwah", [] () -> PluginDef* { return gx_rolandwah::pluginlib::rolandwah::plugin(); }, nullptr, false, {  } },
        { "susta", [] () -> PluginDef* { return gx_susta::pluginlib::susta::plugin(); }, nullptr, false, {  } },
    };
}
