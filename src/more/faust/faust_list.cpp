// Made by tools/more/build_faust.py.
#include "faust.h"
dsp* makeFfl_moogvcf();
dsp* makeFfl_moogladder();
dsp* makeFfl_ladder4();
dsp* makeFfl_halfladder();
dsp* makeFfl_diode();
dsp* makeFfl_k35lp();
dsp* makeFfl_k35hp();
dsp* makeFfl_obnotch();
dsp* makeFfl_obband();
dsp* makeFfl_obhigh();
dsp* makeFfl_oblow();
dsp* makeFfl_skband();
dsp* makeFfl_match_low();
dsp* makeFfl_match_high();
dsp* makeFfl_crybaby();
dsp* makeFfl_wah4();
dsp* makeFfl_autowah();
dsp* makeFfl_vocoder();
dsp* makeFfl_cubic();
dsp* makeFfl_wavefold();
dsp* makeFfl_speakerbp();
dsp* makeFfl_dimension();
dsp* makeFfl_transpose();
dsp* makeFfl_reverse();
dsp* makeFfl_doppler();
dsp* makeFfl_softquad();
dsp* makeFfl_p90();
dsp* makeFfl_flanger();
dsp* makeFfl_phaser2();
dsp* makeFfl_jcrev();
dsp* makeFfl_satrev();
dsp* makeFfl_zita();
dsp* makeFfl_freeverb();
dsp* makeFfl_dattorro();
dsp* makeFfl_jpverb();
dsp* makeFfl_greyhole();
dsp* makeFfl_kbrom();
dsp* makeFfl_spring();
dsp* makeFfl_super();
dsp* makeFfl_comp_ff();
dsp* makeFfl_comp_fb();
dsp* makeFfl_1176();
dsp* makeFfl_expander();
dsp* makeFfl_tapestop();
dsp* makeFfl_exciter();
dsp* makeFfl_quantchords();
dsp* makeFfl_tapiir();
dsp* makeFfl_ja();
dsp* makeFfl_aa_tan();
dsp* makeFfl_aa_fold();
dsp* makeFfl_aa_tri();
dsp* makeFfl_aa_hyp();
dsp* makeFfl_aa_asinh();
dsp* makeFfl_mesh();
dsp* makeFfl_blower();
dsp* makeFfi_logicfm();
dsp* makeFfi_kick();
dsp* makeFfi_clap();
dsp* makeFfi_hat();
dsp* makeFfi_popdrum();
dsp* makeFfi_dub();
dsp* makeFfi_sawbrass();
dsp* makeFfi_comb();
dsp* makeFfi_adddrum();
dsp* makeFfi_church();
dsp* makeFfi_moogsub();
dsp* makeFfi_bubble();
dsp* makeFfi_formant_fof();
dsp* makeFfi_formant_bp();
dsp* makeFfi_turenas();
dsp* makeFfi_risset();
dsp* makeFfi_ks();
dsp* makeFfi_elec();
dsp* makeFfi_steel();
dsp* makeFfi_nylon();
dsp* makeFfi_morph();
dsp* makeFfi_violin();
dsp* makeFfi_nlfm();
dsp* makeFfi_harpsi();
dsp* makeFfi_sitar();
dsp* makeFfi_bass();
dsp* makeFfi_piano();
dsp* makeFfi_flute();
dsp* makeFfi_flute2();
dsp* makeFfi_clar();
dsp* makeFfi_sax();
dsp* makeFfi_brass();
dsp* makeFfi_bottle();
dsp* makeFfi_glass();
dsp* makeFfi_tibet();
dsp* makeFfi_modalbar();
dsp* makeFfi_tuned();
dsp* makeFfi_uniform();
dsp* makeFfi_clar2();
dsp* makeFfi_brass2();
dsp* makeFfi_flute3();
dsp* makeFfi_marimba();
dsp* makeFfi_djembe();
const FaustEntry kFaustEntries[] {
    { "fl_moogvcf", makeFfl_moogvcf },
    { "fl_moogladder", makeFfl_moogladder },
    { "fl_ladder4", makeFfl_ladder4 },
    { "fl_halfladder", makeFfl_halfladder },
    { "fl_diode", makeFfl_diode },
    { "fl_k35lp", makeFfl_k35lp },
    { "fl_k35hp", makeFfl_k35hp },
    { "fl_obnotch", makeFfl_obnotch },
    { "fl_obband", makeFfl_obband },
    { "fl_obhigh", makeFfl_obhigh },
    { "fl_oblow", makeFfl_oblow },
    { "fl_skband", makeFfl_skband },
    { "fl_match_low", makeFfl_match_low },
    { "fl_match_high", makeFfl_match_high },
    { "fl_crybaby", makeFfl_crybaby },
    { "fl_wah4", makeFfl_wah4 },
    { "fl_autowah", makeFfl_autowah },
    { "fl_vocoder", makeFfl_vocoder },
    { "fl_cubic", makeFfl_cubic },
    { "fl_wavefold", makeFfl_wavefold },
    { "fl_speakerbp", makeFfl_speakerbp },
    { "fl_dimension", makeFfl_dimension },
    { "fl_transpose", makeFfl_transpose },
    { "fl_reverse", makeFfl_reverse },
    { "fl_doppler", makeFfl_doppler },
    { "fl_softquad", makeFfl_softquad },
    { "fl_p90", makeFfl_p90 },
    { "fl_flanger", makeFfl_flanger },
    { "fl_phaser2", makeFfl_phaser2 },
    { "fl_jcrev", makeFfl_jcrev },
    { "fl_satrev", makeFfl_satrev },
    { "fl_zita", makeFfl_zita },
    { "fl_freeverb", makeFfl_freeverb },
    { "fl_dattorro", makeFfl_dattorro },
    { "fl_jpverb", makeFfl_jpverb },
    { "fl_greyhole", makeFfl_greyhole },
    { "fl_kbrom", makeFfl_kbrom },
    { "fl_spring", makeFfl_spring },
    { "fl_super", makeFfl_super },
    { "fl_comp_ff", makeFfl_comp_ff },
    { "fl_comp_fb", makeFfl_comp_fb },
    { "fl_1176", makeFfl_1176 },
    { "fl_expander", makeFfl_expander },
    { "fl_tapestop", makeFfl_tapestop },
    { "fl_exciter", makeFfl_exciter },
    { "fl_quantchords", makeFfl_quantchords },
    { "fl_tapiir", makeFfl_tapiir },
    { "fl_ja", makeFfl_ja },
    { "fl_aa_tan", makeFfl_aa_tan },
    { "fl_aa_fold", makeFfl_aa_fold },
    { "fl_aa_tri", makeFfl_aa_tri },
    { "fl_aa_hyp", makeFfl_aa_hyp },
    { "fl_aa_asinh", makeFfl_aa_asinh },
    { "fl_mesh", makeFfl_mesh },
    { "fl_blower", makeFfl_blower },
    { "fi_logicfm", makeFfi_logicfm },
    { "fi_kick", makeFfi_kick },
    { "fi_clap", makeFfi_clap },
    { "fi_hat", makeFfi_hat },
    { "fi_popdrum", makeFfi_popdrum },
    { "fi_dub", makeFfi_dub },
    { "fi_sawbrass", makeFfi_sawbrass },
    { "fi_comb", makeFfi_comb },
    { "fi_adddrum", makeFfi_adddrum },
    { "fi_church", makeFfi_church },
    { "fi_moogsub", makeFfi_moogsub },
    { "fi_bubble", makeFfi_bubble },
    { "fi_formant_fof", makeFfi_formant_fof },
    { "fi_formant_bp", makeFfi_formant_bp },
    { "fi_turenas", makeFfi_turenas },
    { "fi_risset", makeFfi_risset },
    { "fi_ks", makeFfi_ks },
    { "fi_elec", makeFfi_elec },
    { "fi_steel", makeFfi_steel },
    { "fi_nylon", makeFfi_nylon },
    { "fi_morph", makeFfi_morph },
    { "fi_violin", makeFfi_violin },
    { "fi_nlfm", makeFfi_nlfm },
    { "fi_harpsi", makeFfi_harpsi },
    { "fi_sitar", makeFfi_sitar },
    { "fi_bass", makeFfi_bass },
    { "fi_piano", makeFfi_piano },
    { "fi_flute", makeFfi_flute },
    { "fi_flute2", makeFfi_flute2 },
    { "fi_clar", makeFfi_clar },
    { "fi_sax", makeFfi_sax },
    { "fi_brass", makeFfi_brass },
    { "fi_bottle", makeFfi_bottle },
    { "fi_glass", makeFfi_glass },
    { "fi_tibet", makeFfi_tibet },
    { "fi_modalbar", makeFfi_modalbar },
    { "fi_tuned", makeFfi_tuned },
    { "fi_uniform", makeFfi_uniform },
    { "fi_clar2", makeFfi_clar2 },
    { "fi_brass2", makeFfi_brass2 },
    { "fi_flute3", makeFfi_flute3 },
    { "fi_marimba", makeFfi_marimba },
    { "fi_djembe", makeFfi_djembe },
};
const int kNumFaustEntries = 98;
