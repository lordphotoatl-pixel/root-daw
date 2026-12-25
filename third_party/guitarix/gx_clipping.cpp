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
#include "tables/clipping.h"
#include "dsp/gx_fuzzface.inc"
#include "dsp/gx_aclipper.inc"
#include "dsp/gx_bmp.inc"
#include "dsp/gx_bossds1.inc"
#include "dsp/gx_eldist.inc"
#include "dsp/gx_fuzzdrive.inc"
#include "dsp/gx_fuzzfacefm.inc"
#include "dsp/gx_mbclipper.inc"
#include "dsp/gx_mxrdist.inc"
#include "dsp/gx_ruin.inc"
}
std::vector<GxCircuit> gx_clipping()
{
    return {
        { "fuzzface", [] () -> PluginDef* { return gx_fuzzface::fuzzface::plugin(); }, nullptr, false, {  } },
        { "aclipper", [] () -> PluginDef* { return gx_aclipper::pluginlib::aclipper::plugin(); }, nullptr, true, {  } },
        { "bmp", [] () -> PluginDef* { return gx_bmp::pluginlib::bmp::plugin(); }, nullptr, true, {  } },
        { "bossds1", [] () -> PluginDef* { return gx_bossds1::pluginlib::bossds1::plugin(); }, nullptr, true, {  } },
        { "eldist", [] () -> PluginDef* { return gx_eldist::pluginlib::eldist::plugin(); }, nullptr, true, {  } },
        { "fuzzdrive", [] () -> PluginDef* { return gx_fuzzdrive::pluginlib::fuzzdrive::plugin(); }, nullptr, false, {  } },
        { "fuzzfacefm", [] () -> PluginDef* { return gx_fuzzfacefm::pluginlib::fuzzfacefm::plugin(); }, nullptr, false, {  } },
        { "mbclipper", [] () -> PluginDef* { return gx_mbclipper::pluginlib::mbclipper::plugin(); }, nullptr, false, {  } },
        { "mxrdist", [] () -> PluginDef* { return gx_mxrdist::pluginlib::mxrdist::plugin(); }, nullptr, true, {  } },
        { "ruin", [] () -> PluginDef* { return gx_ruin::pluginlib::ruin::plugin(); }, nullptr, true, {  } },
    };
}
