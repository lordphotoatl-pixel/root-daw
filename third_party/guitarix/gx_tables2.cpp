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
#include "dsp/gx_gx_bigchump.inc"
#include "dsp/gx_gx_chump.inc"
#include "dsp/gx_gx_vibrochump.inc"
#include "dsp/gx_gx_studiopre.inc"
#include "dsp/gx_gx_w20.inc"
#include "dsp/gx_gxechocat.inc"
#include "dsp/gx_gxtape.inc"
#include "dsp/gx_gxtilttone.inc"
#include "dsp/gx_gxtubedelay.inc"
#include "dsp/gx_gxtubetremelo.inc"
#include "dsp/gx_gxtubevibrato.inc"
#include "dsp/gx_bajatubedriver.inc"
#include "dsp/gx_blueamp.inc"
#include "dsp/gx_boobtube.inc"
#include "dsp/gx_clubdrive.inc"
#include "dsp/gx_CreamMachine.inc"
#include "dsp/gx_DOP250.inc"
#include "dsp/gx_epic.inc"
#include "dsp/gx_eternity.inc"
#include "dsp/gx_luna.inc"
#include "dsp/gx_plexi.inc"
#include "dsp/gx_shakatube.inc"
#include "dsp/gx_sloopyblue.inc"
#include "dsp/gx_supersonic_b.inc"
#include "dsp/gx_timray.inc"
#include "dsp/gx_ultracab.inc"
#include "dsp/gx_valvecaster.inc"
}
std::vector<GxCircuit> gx_tables2()
{
    return {
        { "gx_bigchump", nullptr, [] () -> PluginLV2* { return gx_gx_bigchump::gx_bigchump::plugin(); }, false, { { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "gx_chump", nullptr, [] () -> PluginLV2* { return gx_gx_chump::gx_chump::plugin(); }, false, { { "FEEDBACK", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 2.0, (float) 0.0, (float) 4.0, (float) 0.01 } } },
        { "gx_vibrochump", nullptr, [] () -> PluginLV2* { return gx_gx_vibrochump::gx_vibrochump::plugin(); }, false, { { "SINEWAVE", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "VIBE", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "INTENSITY", (float) 5.0, (float) 0.0, (float) 1e+01, (float) 0.1 }, { "SPEED", (float) 5.0, (float) 0.1, (float) 1e+01, (float) 0.1 } } },
        { "gx_studiopre", nullptr, [] () -> PluginLV2* { return gx_gx_studiopre::gx_studiopre::plugin(); }, false, { { "BRIGHT_L", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "BASS_L", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "MASTER_L", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "MIDDLE_L", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TREBLE_L", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME_L", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "gx_w20", nullptr, [] () -> PluginLV2* { return gx_gx_w20::gx_w20::plugin(); }, false, { { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "LEVEL", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "gxechocat", nullptr, [] () -> PluginLV2* { return gx_gxechocat::gxechocat::plugin(); }, false, { { "HEAD1", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "HEAD2", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "HEAD3", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "AUDIO_IN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "SUSTAIN", (float) 0.0, (float) 0.0, (float) 1.0, (float) 0.01 }, { "SWELL", (float) 0.0, (float) 0.0, (float) 1.0, (float) 0.01 }, { "OUTPUT", (float) 1.0, (float) 0.0, (float) 2.0, (float) 0.01 }, { "BPM", (float) 1.2e+02, (float) 24.0, (float) 3.6e+02, (float) 0.1 } } },
        { "gxtape", nullptr, [] () -> PluginLV2* { return gx_gxtape::gxtape::plugin(); }, false, { { "ON", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "SPEED", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "DRIVE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "FLUTTERDEPTH", (float) 0.0, (float) 0.0, (float) 0.03, (float) 0.001 }, { "FLUTTERFREQ", (float) 4.0, (float) 4.0, (float) 6e+01, (float) 0.1 }, { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "WOWDEPTH", (float) 0.0, (float) 0.0, (float) 0.03, (float) 0.001 }, { "WOWFREQ", (float) 0.0, (float) 0.0, (float) 4.0, (float) 0.1 }, { "TAPEHISS", (float) 0.0, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TAPETYPE", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 } } },
        { "gxtilttone", nullptr, [] () -> PluginLV2* { return gx_gxtilttone::gxtilttone::plugin(); }, false, { { "BODY", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "DRIVE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "LEVEL", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "gxtubedelay", nullptr, [] () -> PluginLV2* { return gx_gxtubedelay::gxtubedelay::plugin(); }, false, { { "DRIVE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "DELAY", (float) 0.1, (float) 0.1, (float) 2.5e+03, (float) 0.1 }, { "FEEDBACK", (float) 0.0, (float) 0.0, (float) 0.7, (float) 0.01 }, { "LEVEL", (float) 0.0, (float) 0.0, (float) 1.0, (float) 0.1 }, { "OUTPUT", (float) 0.0, (float) -2e+01, (float) 2e+01, (float) 0.1 } } },
        { "gxtubetremelo", nullptr, [] () -> PluginLV2* { return gx_gxtubetremelo::gxtubetremelo::plugin(); }, false, { { "SINEWAVE", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "DRIVE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "DEPTH", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "OUTPUT", (float) 0.0, (float) -2e+01, (float) 2e+01, (float) 0.1 }, { "SPEED", (float) 5.0, (float) 0.1, (float) 14.0, (float) 0.1 } } },
        { "gxtubevibrato", nullptr, [] () -> PluginLV2* { return gx_gxtubevibrato::gxtubevibrato::plugin(); }, false, { { "SINEWAVE", (float) 0.0, (float) 0.0, (float) 1.0, (float) 1.0 }, { "DRIVE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "DEPTH", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "OUTPUT", (float) 0.0, (float) -2e+01, (float) 2e+01, (float) 0.1 }, { "SPEED", (float) 5.0, (float) 0.0, (float) 14.0, (float) 0.1 } } },
        { "bajatubedriver", nullptr, [] () -> PluginLV2* { return gx_bajatubedriver::bajatubedriver::plugin(); }, false, { { "DRIVE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "blueamp", nullptr, [] () -> PluginLV2* { return gx_blueamp::blueamp::plugin(); }, false, { { "MASTER", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "boobtube", nullptr, [] () -> PluginLV2* { return gx_boobtube::boobtube::plugin(); }, false, { { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1, (float) 0.01 } } },
        { "clubdrive", nullptr, [] () -> PluginLV2* { return gx_clubdrive::clubdrive::plugin(); }, true, { { "DRIVE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "V1", (float) -70.0, (float) -70.0, (float) 4.0, (float) 0.00001 } } },
        { "CreamMachine", nullptr, [] () -> PluginLV2* { return gx_CreamMachine::CreamMachine::plugin(); }, false, { { "BASS", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "LEVEL", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TREBLE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "DOP250", nullptr, [] () -> PluginLV2* { return gx_DOP250::DOP250::plugin(); }, false, { { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "LEVEL", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "epic", nullptr, [] () -> PluginLV2* { return gx_epic::epic::plugin(); }, false, { { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "eternity", nullptr, [] () -> PluginLV2* { return gx_eternity::eternity::plugin(); }, true, { { "DRIVE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "GLASS", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "LEVEL", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "luna", nullptr, [] () -> PluginLV2* { return gx_luna::luna::plugin(); }, false, { { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "plexi", nullptr, [] () -> PluginLV2* { return gx_plexi::plexi::plugin(); }, false, { { "BASS", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "MASTER", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "MID", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "PRESENSE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TREBLE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "shakatube", nullptr, [] () -> PluginLV2* { return gx_shakatube::shakatube::plugin(); }, false, { { "DRIVE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "sloopyblue", nullptr, [] () -> PluginLV2* { return gx_sloopyblue::sloopyblue::plugin(); }, false, { { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "supersonic_b", nullptr, [] () -> PluginLV2* { return gx_supersonic_b::supersonic::plugin(); }, false, { { "BASS", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TREBLE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "timray", nullptr, [] () -> PluginLV2* { return gx_timray::timray::plugin(); }, false, { { "BASS", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TREBLE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TRIM", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "ultracab", nullptr, [] () -> PluginLV2* { return gx_ultracab::ultracab::plugin(); }, false, { { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "MIDS", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "PUNCH", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "RESONANCE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "SIZE_", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TOP", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 } } },
        { "valvecaster", nullptr, [] () -> PluginLV2* { return gx_valvecaster::valvecaster::plugin(); }, false, { { "GAIN", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "TONE", (float) 0.5, (float) 0.0, (float) 1.0, (float) 0.01 }, { "VOLUME", (float) 0.5, (float) 0.0, (float) 1, (float) 0.01 } } },
    };
}
