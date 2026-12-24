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
#include "tables/beat.h"
namespace ts9 {
#include "tables/ts9nonlin.h"
}
using ts9::ts9nonlin;
#include "dsp/gx_autowah.inc"
#include "dsp/gx_bass_enhancer.inc"
#include "dsp/gx_bassbooster.inc"
#include "dsp/gx_baxandall.inc"
#include "dsp/gx_biquad.inc"
#include "dsp/gx_bitdowner.inc"
#include "dsp/gx_chorus.inc"
#include "dsp/gx_chorus_mono.inc"
#include "dsp/gx_colbwah.inc"
#include "dsp/gx_colwah.inc"
#include "dsp/gx_compressor.inc"
#include "dsp/gx_crybaby.inc"
#include "dsp/gx_dallaswah.inc"
#include "dsp/gx_dattorros_progenitor.inc"
#include "dsp/gx_delay.inc"
#include "dsp/gx_digital_delay.inc"
#include "dsp/gx_digital_delay_st.inc"
#include "dsp/gx_distortion2.inc"
#include "dsp/gx_duck_delay.inc"
#include "dsp/gx_duck_delay_st.inc"
#include "dsp/gx_echo.inc"
#include "dsp/gx_expander.inc"
#include "dsp/gx_flanger.inc"
#include "dsp/gx_flanger_mono.inc"
#include "dsp/gx_foxwah.inc"
#include "dsp/gx_freeverb.inc"
#include "dsp/gx_graphiceq.inc"
#include "dsp/gx_gx_distortion.inc"
#include "dsp/gx_gx_feedback.inc"
#include "dsp/gx_gxfeed.inc"
#include "dsp/gx_highbooster.inc"
#include "dsp/gx_impulseresponse.inc"
#include "dsp/gx_jenbasswah.inc"
#include "dsp/gx_jenwah.inc"
#include "dsp/gx_low_high_pass.inc"
#include "dsp/gx_maestrowah.inc"
#include "dsp/gx_moog.inc"
#include "dsp/gx_noise_shaper.inc"
#include "dsp/gx_overdrive.inc"
#include "dsp/gx_panoram_enhancer.inc"
#include "dsp/gx_peak_eq.inc"
#include "dsp/gx_phaser.inc"
#include "dsp/gx_phaser_mono.inc"
#include "dsp/gx_ring_modulator.inc"
#include "dsp/gx_ring_modulator_st.inc"
#include "dsp/gx_rolwah.inc"
#include "dsp/gx_selecteq.inc"
#include "dsp/gx_selwah.inc"
#include "dsp/gx_softclip.inc"
#include "dsp/gx_stereodelay.inc"
#include "dsp/gx_stereoecho.inc"
#include "dsp/gx_stereoverb.inc"
#include "dsp/gx_thick_distortion.inc"
#include "dsp/gx_tonecontroll.inc"
#include "dsp/gx_tonestack_ac15.inc"
#include "dsp/gx_tonestack_ac30.inc"
#include "dsp/gx_tonestack_ampeg.inc"
#include "dsp/gx_tonestack_ampeg_rev.inc"
#include "dsp/gx_tonestack_bassman.inc"
#include "dsp/gx_tonestack_bogner.inc"
#include "dsp/gx_tonestack_crunch.inc"
#include "dsp/gx_tonestack_default.inc"
#include "dsp/gx_tonestack_engl.inc"
#include "dsp/gx_tonestack_fender_blues.inc"
#include "dsp/gx_tonestack_fender_default.inc"
#include "dsp/gx_tonestack_fender_deville.inc"
#include "dsp/gx_tonestack_gibsen.inc"
#include "dsp/gx_tonestack_groove.inc"
#include "dsp/gx_tonestack_ibanez.inc"
#include "dsp/gx_tonestack_jcm2000.inc"
#include "dsp/gx_tonestack_jcm800.inc"
#include "dsp/gx_tonestack_jtm45.inc"
#include "dsp/gx_tonestack_m2199.inc"
#include "dsp/gx_tonestack_mesa.inc"
#include "dsp/gx_tonestack_mlead.inc"
#include "dsp/gx_tonestack_peavey.inc"
#include "dsp/gx_tonestack_princeton.inc"
#include "dsp/gx_tonestack_roland.inc"
#include "dsp/gx_tonestack_soldano.inc"
#include "dsp/gx_tonestack_sovtek.inc"
#include "dsp/gx_tonestack_twin.inc"
#include "dsp/gx_trbuff.inc"
#include "dsp/gx_tremolo.inc"
#include "dsp/gx_voxwah.inc"
#include "dsp/gx_bassboom.inc"
#include "dsp/gx_buffb.inc"
#include "dsp/gx_coverd.inc"
#include "dsp/gx_ffreak.inc"
#include "dsp/gx_flanger_gx.inc"
#include "dsp/gx_gcb_95.inc"
#include "dsp/gx_hfb.inc"
#include "dsp/gx_hogsfoot.inc"
#include "dsp/gx_hornet.inc"
#include "dsp/gx_lpbboost.inc"
#include "dsp/gx_mbcs.inc"
#include "dsp/gx_mbd.inc"
#include "dsp/gx_mbdel.inc"
#include "dsp/gx_mbe.inc"
#include "dsp/gx_mole.inc"
#include "dsp/gx_rangem.inc"
#include "dsp/gx_scream.inc"
#include "dsp/gx_ts9sim.inc"
#include "dsp/gx_zita_rev1.inc"
}
std::vector<GxCircuit> gx_plain()
{
    return {
        { "autowah", [] () -> PluginDef* { return gx_autowah::autowah::plugin(); }, nullptr, false, {  } },
        { "bass_enhancer", [] () -> PluginDef* { return gx_bass_enhancer::bass_enhancer::plugin(); }, nullptr, false, {  } },
        { "bassbooster", [] () -> PluginDef* { return gx_bassbooster::bassbooster::plugin(); }, nullptr, false, {  } },
        { "baxandall", [] () -> PluginDef* { return gx_baxandall::baxandall::plugin(); }, nullptr, false, {  } },
        { "biquad", [] () -> PluginDef* { return gx_biquad::biquad::plugin(); }, nullptr, false, {  } },
        { "bitdowner", [] () -> PluginDef* { return gx_bitdowner::bitdowner::plugin(); }, nullptr, false, {  } },
        { "chorus", [] () -> PluginDef* { return gx_chorus::chorus::plugin(); }, nullptr, false, {  } },
        { "chorus_mono", [] () -> PluginDef* { return gx_chorus_mono::chorus_mono::plugin(); }, nullptr, false, {  } },
        { "colbwah", [] () -> PluginDef* { return gx_colbwah::colbwah::plugin(); }, nullptr, false, {  } },
        { "colwah", [] () -> PluginDef* { return gx_colwah::colwah::plugin(); }, nullptr, false, {  } },
        { "compressor", [] () -> PluginDef* { return gx_compressor::compressor::plugin(); }, nullptr, false, {  } },
        { "crybaby", [] () -> PluginDef* { return gx_crybaby::crybaby::plugin(); }, nullptr, false, {  } },
        { "dallaswah", [] () -> PluginDef* { return gx_dallaswah::dallaswah::plugin(); }, nullptr, false, {  } },
        { "dattorros_progenitor", [] () -> PluginDef* { return gx_dattorros_progenitor::dattorros_progenitor::plugin(); }, nullptr, false, {  } },
        { "delay", [] () -> PluginDef* { return gx_delay::delay::plugin(); }, nullptr, false, {  } },
        { "digital_delay", [] () -> PluginDef* { return gx_digital_delay::digital_delay::plugin(); }, nullptr, false, {  } },
        { "digital_delay_st", [] () -> PluginDef* { return gx_digital_delay_st::digital_delay_st::plugin(); }, nullptr, false, {  } },
        { "distortion2", [] () -> PluginDef* { return gx_distortion2::distortion2::plugin(); }, nullptr, false, {  } },
        { "duck_delay", [] () -> PluginDef* { return gx_duck_delay::duck_delay::plugin(); }, nullptr, false, {  } },
        { "duck_delay_st", [] () -> PluginDef* { return gx_duck_delay_st::duck_delay_st::plugin(); }, nullptr, false, {  } },
        { "echo", [] () -> PluginDef* { return gx_echo::echo::plugin(); }, nullptr, false, {  } },
        { "expander", [] () -> PluginDef* { return gx_expander::expander::plugin(); }, nullptr, false, {  } },
        { "flanger", [] () -> PluginDef* { return gx_flanger::flanger::plugin(); }, nullptr, false, {  } },
        { "flanger_mono", [] () -> PluginDef* { return gx_flanger_mono::flanger_mono::plugin(); }, nullptr, false, {  } },
        { "foxwah", [] () -> PluginDef* { return gx_foxwah::foxwah::plugin(); }, nullptr, false, {  } },
        { "freeverb", [] () -> PluginDef* { return gx_freeverb::freeverb::plugin(); }, nullptr, false, {  } },
        { "graphiceq", [] () -> PluginDef* { return gx_graphiceq::graphiceq::plugin(); }, nullptr, false, {  } },
        { "gx_distortion", [] () -> PluginDef* { return gx_gx_distortion::gx_distortion::plugin(); }, nullptr, false, {  } },
        { "gx_feedback", [] () -> PluginDef* { return gx_gx_feedback::gx_feedback::plugin(); }, nullptr, false, {  } },
        { "gxfeed", [] () -> PluginDef* { return gx_gxfeed::gxfeed::plugin(); }, nullptr, false, {  } },
        { "highbooster", [] () -> PluginDef* { return gx_highbooster::highbooster::plugin(); }, nullptr, false, {  } },
        { "impulseresponse", [] () -> PluginDef* { return gx_impulseresponse::impulseresponse::plugin(); }, nullptr, false, {  } },
        { "jenbasswah", [] () -> PluginDef* { return gx_jenbasswah::jenbasswah::plugin(); }, nullptr, false, {  } },
        { "jenwah", [] () -> PluginDef* { return gx_jenwah::jenwah::plugin(); }, nullptr, false, {  } },
        { "low_high_pass", [] () -> PluginDef* { return gx_low_high_pass::low_high_pass::plugin(); }, nullptr, false, {  } },
        { "maestrowah", [] () -> PluginDef* { return gx_maestrowah::maestrowah::plugin(); }, nullptr, false, {  } },
        { "moog", [] () -> PluginDef* { return gx_moog::moog::plugin(); }, nullptr, false, {  } },
        { "noise_shaper", [] () -> PluginDef* { return gx_noise_shaper::noise_shaper::plugin(); }, nullptr, false, {  } },
        { "overdrive", [] () -> PluginDef* { return gx_overdrive::overdrive::plugin(); }, nullptr, false, {  } },
        { "panoram_enhancer", [] () -> PluginDef* { return gx_panoram_enhancer::panoram_enhancer::plugin(); }, nullptr, false, {  } },
        { "peak_eq", [] () -> PluginDef* { return gx_peak_eq::peak_eq::plugin(); }, nullptr, false, {  } },
        { "phaser", [] () -> PluginDef* { return gx_phaser::phaser::plugin(); }, nullptr, false, {  } },
        { "phaser_mono", [] () -> PluginDef* { return gx_phaser_mono::phaser_mono::plugin(); }, nullptr, false, {  } },
        { "ring_modulator", [] () -> PluginDef* { return gx_ring_modulator::ring_modulator::plugin(); }, nullptr, false, {  } },
        { "ring_modulator_st", [] () -> PluginDef* { return gx_ring_modulator_st::ring_modulator_st::plugin(); }, nullptr, false, {  } },
        { "rolwah", [] () -> PluginDef* { return gx_rolwah::rolwah::plugin(); }, nullptr, false, {  } },
        { "selecteq", [] () -> PluginDef* { return gx_selecteq::selecteq::plugin(); }, nullptr, false, {  } },
        { "selwah", [] () -> PluginDef* { return gx_selwah::selwah::plugin(); }, nullptr, false, {  } },
        { "softclip", [] () -> PluginDef* { return gx_softclip::softclip::plugin(); }, nullptr, false, {  } },
        { "stereodelay", [] () -> PluginDef* { return gx_stereodelay::stereodelay::plugin(); }, nullptr, false, {  } },
        { "stereoecho", [] () -> PluginDef* { return gx_stereoecho::stereoecho::plugin(); }, nullptr, false, {  } },
        { "stereoverb", [] () -> PluginDef* { return gx_stereoverb::stereoverb::plugin(); }, nullptr, false, {  } },
        { "thick_distortion", [] () -> PluginDef* { return gx_thick_distortion::thick_distortion::plugin(); }, nullptr, false, {  } },
        { "tonecontroll", [] () -> PluginDef* { return gx_tonecontroll::tonecontroll::plugin(); }, nullptr, false, {  } },
        { "tonestack_ac15", [] () -> PluginDef* { return gx_tonestack_ac15::tonestack_ac15::plugin(); }, nullptr, false, {  } },
        { "tonestack_ac30", [] () -> PluginDef* { return gx_tonestack_ac30::tonestack_ac30::plugin(); }, nullptr, false, {  } },
        { "tonestack_ampeg", [] () -> PluginDef* { return gx_tonestack_ampeg::tonestack_ampeg::plugin(); }, nullptr, false, {  } },
        { "tonestack_ampeg_rev", [] () -> PluginDef* { return gx_tonestack_ampeg_rev::tonestack_ampeg_rev::plugin(); }, nullptr, false, {  } },
        { "tonestack_bassman", [] () -> PluginDef* { return gx_tonestack_bassman::tonestack_bassman::plugin(); }, nullptr, false, {  } },
        { "tonestack_bogner", [] () -> PluginDef* { return gx_tonestack_bogner::tonestack_bogner::plugin(); }, nullptr, false, {  } },
        { "tonestack_crunch", [] () -> PluginDef* { return gx_tonestack_crunch::tonestack_crunch::plugin(); }, nullptr, false, {  } },
        { "tonestack_default", [] () -> PluginDef* { return gx_tonestack_default::tonestack_default::plugin(); }, nullptr, false, {  } },
        { "tonestack_engl", [] () -> PluginDef* { return gx_tonestack_engl::tonestack_engl::plugin(); }, nullptr, false, {  } },
        { "tonestack_fender_blues", [] () -> PluginDef* { return gx_tonestack_fender_blues::tonestack_fender_blues::plugin(); }, nullptr, false, {  } },
        { "tonestack_fender_default", [] () -> PluginDef* { return gx_tonestack_fender_default::tonestack_fender_default::plugin(); }, nullptr, false, {  } },
        { "tonestack_fender_deville", [] () -> PluginDef* { return gx_tonestack_fender_deville::tonestack_fender_deville::plugin(); }, nullptr, false, {  } },
        { "tonestack_gibsen", [] () -> PluginDef* { return gx_tonestack_gibsen::tonestack_gibsen::plugin(); }, nullptr, false, {  } },
        { "tonestack_groove", [] () -> PluginDef* { return gx_tonestack_groove::tonestack_groove::plugin(); }, nullptr, false, {  } },
        { "tonestack_ibanez", [] () -> PluginDef* { return gx_tonestack_ibanez::tonestack_ibanez::plugin(); }, nullptr, false, {  } },
        { "tonestack_jcm2000", [] () -> PluginDef* { return gx_tonestack_jcm2000::tonestack_jcm2000::plugin(); }, nullptr, false, {  } },
        { "tonestack_jcm800", [] () -> PluginDef* { return gx_tonestack_jcm800::tonestack_jcm800::plugin(); }, nullptr, false, {  } },
        { "tonestack_jtm45", [] () -> PluginDef* { return gx_tonestack_jtm45::tonestack_jtm45::plugin(); }, nullptr, false, {  } },
        { "tonestack_m2199", [] () -> PluginDef* { return gx_tonestack_m2199::tonestack_m2199::plugin(); }, nullptr, false, {  } },
        { "tonestack_mesa", [] () -> PluginDef* { return gx_tonestack_mesa::tonestack_mesa::plugin(); }, nullptr, false, {  } },
        { "tonestack_mlead", [] () -> PluginDef* { return gx_tonestack_mlead::tonestack_mlead::plugin(); }, nullptr, false, {  } },
        { "tonestack_peavey", [] () -> PluginDef* { return gx_tonestack_peavey::tonestack_peavey::plugin(); }, nullptr, false, {  } },
        { "tonestack_princeton", [] () -> PluginDef* { return gx_tonestack_princeton::tonestack_princeton::plugin(); }, nullptr, false, {  } },
        { "tonestack_roland", [] () -> PluginDef* { return gx_tonestack_roland::tonestack_roland::plugin(); }, nullptr, false, {  } },
        { "tonestack_soldano", [] () -> PluginDef* { return gx_tonestack_soldano::tonestack_soldano::plugin(); }, nullptr, false, {  } },
        { "tonestack_sovtek", [] () -> PluginDef* { return gx_tonestack_sovtek::tonestack_sovtek::plugin(); }, nullptr, false, {  } },
        { "tonestack_twin", [] () -> PluginDef* { return gx_tonestack_twin::tonestack_twin::plugin(); }, nullptr, false, {  } },
        { "trbuff", [] () -> PluginDef* { return gx_trbuff::trbuff::plugin(); }, nullptr, false, {  } },
        { "tremolo", [] () -> PluginDef* { return gx_tremolo::tremolo::plugin(); }, nullptr, false, {  } },
        { "voxwah", [] () -> PluginDef* { return gx_voxwah::voxwah::plugin(); }, nullptr, false, {  } },
        { "bassboom", [] () -> PluginDef* { return gx_bassboom::pluginlib::bassboom::plugin(); }, nullptr, false, {  } },
        { "buffb", [] () -> PluginDef* { return gx_buffb::pluginlib::buffb::plugin(); }, nullptr, false, {  } },
        { "coverd", [] () -> PluginDef* { return gx_coverd::pluginlib::coverd::plugin(); }, nullptr, false, {  } },
        { "ffreak", [] () -> PluginDef* { return gx_ffreak::pluginlib::ffreak::plugin(); }, nullptr, false, {  } },
        { "flanger_gx", [] () -> PluginDef* { return gx_flanger_gx::pluginlib::flanger_gx::plugin(); }, nullptr, false, {  } },
        { "gcb_95", [] () -> PluginDef* { return gx_gcb_95::pluginlib::gcb_95::plugin(); }, nullptr, false, {  } },
        { "hfb", [] () -> PluginDef* { return gx_hfb::pluginlib::hfb::plugin(); }, nullptr, false, {  } },
        { "hogsfoot", [] () -> PluginDef* { return gx_hogsfoot::pluginlib::hogsfoot::plugin(); }, nullptr, false, {  } },
        { "hornet", [] () -> PluginDef* { return gx_hornet::pluginlib::hornet::plugin(); }, nullptr, false, {  } },
        { "lpbboost", [] () -> PluginDef* { return gx_lpbboost::pluginlib::lpbboost::plugin(); }, nullptr, false, {  } },
        { "mbcs", [] () -> PluginDef* { return gx_mbcs::pluginlib::mbcs::plugin(); }, nullptr, false, {  } },
        { "mbd", [] () -> PluginDef* { return gx_mbd::pluginlib::mbd::plugin(); }, nullptr, true, {  } },
        { "mbdel", [] () -> PluginDef* { return gx_mbdel::pluginlib::mbdel::plugin(); }, nullptr, false, {  } },
        { "mbe", [] () -> PluginDef* { return gx_mbe::pluginlib::mbe::plugin(); }, nullptr, false, {  } },
        { "mole", [] () -> PluginDef* { return gx_mole::pluginlib::mole::plugin(); }, nullptr, false, {  } },
        { "rangem", [] () -> PluginDef* { return gx_rangem::pluginlib::rangem::plugin(); }, nullptr, false, {  } },
        { "scream", [] () -> PluginDef* { return gx_scream::pluginlib::scream::plugin(); }, nullptr, true, {  } },
        { "ts9sim", [] () -> PluginDef* { return gx_ts9sim::pluginlib::ts9sim::plugin(); }, nullptr, true, {  } },
        { "zita_rev1", [] () -> PluginDef* { return gx_zita_rev1::pluginlib::zita_rev1::plugin(); }, nullptr, false, {  } },
    };
}
