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
#include "dsp/gx_gx_alembic.inc"
#include "dsp/gx_switched_tremolo.inc"
#include "dsp/gx_bmfp.inc"
#include "dsp/gx_mbreverb.inc"
#include "dsp/gx_noiser.inc"
#include "dsp/gx_AxisFace.inc"
#include "dsp/gx_bottlerocket.inc"
#include "dsp/gx_epicbooster.inc"
#include "dsp/gx_maestro_fz1b.inc"
#include "dsp/gx_maestro_fz1s.inc"
#include "dsp/gx_guvnor.inc"
#include "dsp/gx_Heathkit.inc"
#include "dsp/gx_hotbox.inc"
#include "dsp/gx_hyperion.inc"
#include "dsp/gx_KnightFuzz.inc"
#include "dsp/gx_liquiddrive.inc"
#include "dsp/gx_MicroAmp.inc"
#include "dsp/gx_quack.inc"
#include "dsp/gx_sd1sim.inc"
#include "dsp/gx_sd2lead.inc"
#include "dsp/gx_saturate.inc"
#include "dsp/gx_slowgear.inc"
#include "dsp/gx_SunFace.inc"
#include "dsp/gx_sfp.inc"
#include "dsp/gx_vstb.inc"
#include "dsp/gx_foxxtonemachine.inc"
#include "dsp/gx_uvox.inc"
#include "dsp/gx_voxbass.inc"
#include "dsp/gx_valvecasterbuster.inc"
#include "dsp/gx_vfm.inc"
#include "dsp/gx_driver.inc"
#include "dsp/gx_mbr.inc"
#include "dsp/gx_tremolo_b.inc"
#include "dsp/gx_voodoo.inc"
#include "dsp/gx_ampegsvtp1.inc"
#include "dsp/gx_ampegsvtp2.inc"
#include "dsp/gx_ampegsvtp3.inc"
#include "dsp/gx_ampegsvtp4_1.inc"
#include "dsp/gx_ampegsvtp4_2.inc"
#include "dsp/gx_ampegsvtp4_3.inc"
#include "dsp/gx_ampegsvtp5.inc"
#include "dsp/gx_cabsim.inc"
}
std::vector<GxCircuit> gx_lv2()
{
    return {
        { "gx_alembic", nullptr, [] () -> PluginLV2* { return gx_gx_alembic::gx_alembic::plugin(); }, false, { { "AUDIO_IN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "BASS", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "MIDDLE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TREBLE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "switched_tremolo", nullptr, [] () -> PluginLV2* { return gx_switched_tremolo::switched_tremolo::plugin(); }, false, { { "DEPTH", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.05 }, { "FREQ0", (float) 1.0, (float) 0.25, (float) 15.0, (float) 0.5 }, { "FREQ1", (float) 1.0, (float) 0.25, (float) 15.0, (float) 0.5 }, { "FREQ2", (float) 1.0, (float) 0.25, (float) 15.0, (float) 0.5 }, { "FREQ3", (float) 1.0, (float) 0.25, (float) 15.0, (float) 0.5 }, { "STEPS", (float) 4.0, (float) 1.0, (float) 4.0, (float) 1.0 }, { "SWITCHFREQ", (float) 1.0, (float) 0.25, (float) 5.0, (float) 0.25 }, { "WET_DRY", (float) 1e+02, (float) 0.0, (float) 1e+02, (float) 1.0 } } },
        { "bmfp", nullptr, [] () -> PluginLV2* { return gx_bmfp::bmfp::plugin(); }, false, { { "AUDIO_IN", (float) 0.0, (float) -24.0, (float) 2e+01, (float) 0.1 }, { "OUTPUT", (float) 1e+02, (float) 5e+01, (float) 1e+02, (float) 1.0 }, { "DRIVE", (float) 1.0, (float) -3.0, (float) 1e+02, (float) 1.0 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "mbreverb", nullptr, [] () -> PluginLV2* { return gx_mbreverb::mbreverb::plugin(); }, false, { { "ROOMSIZE1", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.025 }, { "ROOMSIZE2", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.025 }, { "ROOMSIZE3", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.025 }, { "ROOMSIZE4", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.025 }, { "ROOMSIZE5", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.025 }, { "CROSSOVER_B1_B2", (float) 8e+01, (float) 2e+01, (float) 2e+04, (float) 1.08 }, { "CROSSOVER_B2_B3", (float) 2.1e+02, (float) 2e+01, (float) 2e+04, (float) 1.08 }, { "CROSSOVER_B3_B4", (float) 1.7e+03, (float) 2e+01, (float) 2e+04, (float) 1.08 }, { "CROSSOVER_B4_B5", (float) 5e+03, (float) 2e+01, (float) 2e+04, (float) 1.08 }, { "DAMP1", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.025 }, { "DAMP2", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.025 }, { "DAMP3", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.025 }, { "DAMP4", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.025 }, { "DAMP5", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.025 }, { "WET_DRY1", (float) 5e+01, (float) 0.0, (float) 1e+02, (float) 1.0 }, { "WET_DRY2", (float) 5e+01, (float) 0.0, (float) 1e+02, (float) 1.0 }, { "WET_DRY3", (float) 5e+01, (float) 0.0, (float) 1e+02, (float) 1.0 }, { "WET_DRY4", (float) 5e+01, (float) 0.0, (float) 1e+02, (float) 1.0 }, { "WET_DRY5", (float) 5e+01, (float) 0.0, (float) 1e+02, (float) 1.0 }, { "V1", (float) 0, (float) -7e+01, (float) 5.0, (float) 0 }, { "V2", (float) 0, (float) -7e+01, (float) 5.0, (float) 0 }, { "V3", (float) 0, (float) -7e+01, (float) 5.0, (float) 0 }, { "V4", (float) 0, (float) -7e+01, (float) 5.0, (float) 0 }, { "V5", (float) 0, (float) -7e+01, (float) 5.0, (float) 0 } } },
        { "noiser", nullptr, [] () -> PluginLV2* { return gx_noiser::noiser::plugin(); }, false, {  } },
        { "AxisFace", nullptr, [] () -> PluginLV2* { return gx_AxisFace::AxisFace::plugin(); }, false, { { "ATTACK", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "SMOOTH", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "bottlerocket", nullptr, [] () -> PluginLV2* { return gx_bottlerocket::bottlerocket::plugin(); }, false, { { "BASS", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TREBLE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "epicbooster", nullptr, [] () -> PluginLV2* { return gx_epicbooster::epicbooster::plugin(); }, false, { { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "maestro_fz1b", nullptr, [] () -> PluginLV2* { return gx_maestro_fz1b::maestro_fz1b::plugin(); }, false, { { "BALANCE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "maestro_fz1s", nullptr, [] () -> PluginLV2* { return gx_maestro_fz1s::maestro_fz1s::plugin(); }, false, { { "BALANCE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "FILTER", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "SUSTAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "guvnor", nullptr, [] () -> PluginLV2* { return gx_guvnor::guvnor::plugin(); }, false, { { "BASS", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "LEVEL", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "MID", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TREBLE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "Heathkit", nullptr, [] () -> PluginLV2* { return gx_Heathkit::Heathkit::plugin(); }, false, { { "LEVEL", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "hotbox", nullptr, [] () -> PluginLV2* { return gx_hotbox::hotbox::plugin(); }, false, { { "BASS", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TREBLE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.25, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "hyperion", nullptr, [] () -> PluginLV2* { return gx_hyperion::hyperion::plugin(); }, false, { { "INTENSITY", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "KnightFuzz", nullptr, [] () -> PluginLV2* { return gx_KnightFuzz::KnightFuzz::plugin(); }, false, { { "INPUT_", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "liquiddrive", nullptr, [] () -> PluginLV2* { return gx_liquiddrive::liquiddrive::plugin(); }, false, { { "DRIVE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "LEVEL", (float) -16.0, (float) -2e+01, (float) 4.0, (float) 0.1 } } },
        { "MicroAmp", nullptr, [] () -> PluginLV2* { return gx_MicroAmp::MicroAmp::plugin(); }, false, { { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "quack", nullptr, [] () -> PluginLV2* { return gx_quack::quack::plugin(); }, false, { { "DEPTH", (float) 1.0, (float) 0.0, (float) 1.0, (float) 0.01 }, { "DRIVE", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "GAIN", (float) 0.0, (float) -12.0, (float) 6.0, (float) 0.01 }, { "MODE", (float) 0.0, (float) 0.0, (float) 2.0, (float) 1.0 }, { "PEAK", (float) 5.0, (float) -6.0, (float) 2e+01, (float) 0.1 }, { "RANGE", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "TONE", (float) 0.0, (float) 0.0, (float) 2.0, (float) 1.0 } } },
        { "sd1sim", nullptr, [] () -> PluginLV2* { return gx_sd1sim::sd1sim::plugin(); }, false, { { "DRIVE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "LEVEL", (float) -16.0, (float) -2e+01, (float) 4.0, (float) 0.1 }, { "TONE", (float) 4e+02, (float) 1e+02, (float) 1e+03, (float) 1.03 } } },
        { "sd2lead", nullptr, [] () -> PluginLV2* { return gx_sd2lead::sd2lead::plugin(); }, false, { { "DRIVE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "LEVEL", (float) -16.0, (float) -2e+01, (float) 4.0, (float) 0.1 }, { "TONE", (float) 4e+02, (float) 1e+02, (float) 1e+03, (float) 1.03 } } },
        { "saturate", nullptr, [] () -> PluginLV2* { return gx_saturate::saturate::plugin(); }, false, { { "INTENSITY", (float) 6.0, (float) 1.0, (float) 1e+01, (float) 0.01 }, { "SATURATE", (float) 6e+01, (float) 0.0, (float) 1e+02, (float) 1.0 } } },
        { "slowgear", nullptr, [] () -> PluginLV2* { return gx_slowgear::slowgear::plugin(); }, false, { { "DOWNTIME", (float) 5.0, (float) 0.0, (float) 1e+03, (float) 0.01 }, { "TRESHOLD", (float) 1.0, (float) 0.0, (float) 1e+01, (float) 0.01 }, { "UPTIME", (float) 1e+02, (float) 0.0, (float) 1e+03, (float) 0.01 } } },
        { "SunFace", nullptr, [] () -> PluginLV2* { return gx_SunFace::SunFace::plugin(); }, false, { { "DRIVE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "INPUT_", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "sfp", nullptr, [] () -> PluginLV2* { return gx_sfp::sfp::plugin(); }, false, { { "BALANCE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "EXPANDER", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TONE", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "TRIM", (float) 0.25, (float) 0.0, (float) 0.49, (float) 0.01 } } },
        { "vstb", nullptr, [] () -> PluginLV2* { return gx_vstb::vstb::plugin(); }, false, { { "FUZZ", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "foxxtonemachine", nullptr, [] () -> PluginLV2* { return gx_foxxtonemachine::foxxtonemachine::plugin(); }, false, { { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "uvox", nullptr, [] () -> PluginLV2* { return gx_uvox::uvox::plugin(); }, false, { { "BASS", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "CLIPPING", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "REVERBLEVEL", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "REVERB", (float) 2.0, (float) 0.0, (float) 2.0, (float) 1.0 }, { "TREBLE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.25, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "voxbass", nullptr, [] () -> PluginLV2* { return gx_voxbass::voxbass::plugin(); }, true, { { "BASS", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "CAB", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "MID", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TREBLE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "valvecasterbuster", nullptr, [] () -> PluginLV2* { return gx_valvecasterbuster::valvecasterbuster::plugin(); }, false, { { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "vfm", nullptr, [] () -> PluginLV2* { return gx_vfm::vfm::plugin(); }, false, { { "INTENSITY", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "MODE", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "driver", nullptr, [] () -> PluginLV2* { return gx_driver::driver::plugin(); }, false, {  } },
        { "mbr", nullptr, [] () -> PluginLV2* { return gx_mbr::mbr::plugin(); }, false, { { "BASS", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TREBLE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "tremolo_b", nullptr, [] () -> PluginLV2* { return gx_tremolo_b::tremolo::plugin(); }, false, { { "DEPTH", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "SPEED", (float) 0.5, (float) 0.01, (float) 1.0, (float) 0.01 } } },
        { "voodoo", nullptr, [] () -> PluginLV2* { return gx_voodoo::voodoo::plugin(); }, false, { { "ATTACK", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "RESONANCE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1, (float) 0.01 } } },
        { "ampegsvtp1", nullptr, [] () -> PluginLV2* { return gx_ampegsvtp1::ampegsvtp1::plugin(); }, false, {  } },
        { "ampegsvtp2", nullptr, [] () -> PluginLV2* { return gx_ampegsvtp2::ampegsvtp2::plugin(); }, false, { { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "ampegsvtp3", nullptr, [] () -> PluginLV2* { return gx_ampegsvtp3::ampegsvtp3::plugin(); }, false, { { "BASS", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TREBLE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "ampegsvtp4_1", nullptr, [] () -> PluginLV2* { return gx_ampegsvtp4_1::ampegsvtp4_1::plugin(); }, false, { { "MIDDLE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "ampegsvtp4_2", nullptr, [] () -> PluginLV2* { return gx_ampegsvtp4_2::ampegsvtp4_2::plugin(); }, false, { { "MIDDLE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "ampegsvtp4_3", nullptr, [] () -> PluginLV2* { return gx_ampegsvtp4_3::ampegsvtp4_3::plugin(); }, false, { { "MIDDLE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "ampegsvtp5", nullptr, [] () -> PluginLV2* { return gx_ampegsvtp5::ampegsvtp5::plugin(); }, false, {  } },
        { "cabsim", nullptr, [] () -> PluginLV2* { return gx_cabsim::cabsim::plugin(); }, false, {  } },
    };
}
