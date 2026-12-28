// Made by tools/more/build_faust.py.
#include "faust.h"
dsp* makeFfl_moogvcf();
dsp* makeFfl_moogladder();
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
dsp* makeFfl_aa_tan();
dsp* makeFfl_aa_fold();
dsp* makeFfl_aa_tri();
dsp* makeFfl_aa_hyp();
dsp* makeFfl_aa_asinh();
dsp* makeFfl_mesh();
dsp* makeFfl_blower();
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
dsp* makeFfi_modalbar();
dsp* makeFfi_tuned();
dsp* makeFfi_uniform();
dsp* makeFfi_clar2();
dsp* makeFfi_brass2();
dsp* makeFfi_flute3();
dsp* makeFfi_marimba();
dsp* makeFfi_djembe();
dsp* makeFp_strings();
dsp* makeFp_choirpad();
dsp* makeFp_glass();
dsp* makeFp_pwmpad();
dsp* makeFp_drift();
dsp* makeFp_warmfm();
dsp* makeFp_organum();
dsp* makeFp_noisepad();
dsp* makeFp_reversepad();
dsp* makeFp_phasepad();
dsp* makeFp_bowed();
dsp* makeFp_crystal();
dsp* makeFq_nylon();
dsp* makeFq_harp();
dsp* makeFq_koto();
dsp* makeFq_sitar();
dsp* makeFq_banjo();
dsp* makeFq_pluckfilter();
dsp* makeFq_marimbasyn();
dsp* makeFq_kalimba();
dsp* makeFq_wirepluck();
dsp* makeFq_dulcimer();
dsp* makeFz_tubular();
dsp* makeFz_churchbell();
dsp* makeFz_fmbell();
dsp* makeFz_vibes();
dsp* makeFz_marimba();
dsp* makeFz_xylo();
dsp* makeFz_glock();
dsp* makeFz_bowl();
dsp* makeFz_steelpan();
dsp* makeFz_musicbox();
dsp* makeFx_rain();
dsp* makeFx_wind();
dsp* makeFx_fire();
dsp* makeFx_robotchat();
dsp* makeFx_shepard();
dsp* makeFx_engine();
dsp* makeFx_swarm();
dsp* makeFx_datastream();
dsp* makeFx_whale();
dsp* makeFx_stepseq();
dsp* makeFc_tube3();
dsp* makeFc_transist();
dsp* makeFc_rectify();
dsp* makeFc_cheby();
dsp* makeFc_split();
dsp* makeFc_crossover();
dsp* makeFc_slewer();
dsp* makeFc_foldback();
dsp* makeFc_ampmod();
dsp* makeFc_fmself();
dsp* makeFc_logic();
dsp* makeFc_square();
dsp* makeFc_tapeharm();
dsp* makeFc_speakerrip();
dsp* makeFc_noisemod();
dsp* makeFc_lowdrive();
dsp* makeFc_airburn();
dsp* makeFc_ott_drive();
dsp* makeFl_dialup();
dsp* makeFl_wax();
dsp* makeFl_shortwave();
dsp* makeFl_vhs();
dsp* makeFl_sp12();
dsp* makeFl_fourbit();
dsp* makeFl_dropout();
dsp* makeFl_walkman();
dsp* makeFl_aliaser();
dsp* makeFl_codec();
dsp* makeFg_repeat();
dsp* makeFg_grainspray();
dsp* makeFg_reverser();
dsp* makeFg_halftime();
dsp* makeFg_scratch();
dsp* makeFg_shuffle();
dsp* makeFg_buzzgate();
dsp* makeFg_pitchramp();
dsp* makeFd_kicklong();
dsp* makeFd_kickfm();
dsp* makeFd_kickwarm();
dsp* makeFd_kickhard();
dsp* makeFd_snarewire();
dsp* makeFd_snarebit();
dsp* makeFd_snarebig();
dsp* makeFd_rim();
dsp* makeFd_clapwide();
dsp* makeFd_hatmetal();
dsp* makeFd_hatair();
dsp* makeFd_ride();
dsp* makeFd_crash();
dsp* makeFd_tomsweep();
dsp* makeFd_tomskin();
dsp* makeFd_conga();
dsp* makeFd_tabla();
dsp* makeFd_cow();
dsp* makeFd_clave();
dsp* makeFd_shaker();
dsp* makeFd_tamb();
dsp* makeFd_triangle();
dsp* makeFd_wood();
dsp* makeFd_zap();
dsp* makeFd_glitch();
dsp* makeFd_boom();
dsp* makeFd_stomp2();
dsp* makeFd_snap();
dsp* makeFd_gong();
dsp* makeFy_opto();
dsp* makeFy_varimu();
dsp* makeFy_diodebr();
dsp* makeFy_allin();
dsp* makeFy_upward();
dsp* makeFy_multi3();
dsp* makeFy_deharsh();
dsp* makeFy_transient2();
dsp* makeFy_gatehold();
dsp* makeFy_pumper();
dsp* makeFy_leveler();
dsp* makeFy_clip3();
dsp* makeFy_msc();
dsp* makeFy_keyed();
dsp* makeFy_limit2();
dsp* makeFe_pultec();
dsp* makeFe_induct();
dsp* makeFe_tenband();
dsp* makeFe_dynlow();
dsp* makeFe_match();
dsp* makeFe_resfind();
dsp* makeFe_air2();
dsp* makeFe_bassmono();
dsp* makeFw_phasewide();
dsp* makeFw_bandwide();
dsp* makeFw_ambience();
dsp* makeFw_combst();
dsp* makeFw_rotate();
dsp* makeFw_binaural();
dsp* makeFv_vocode();
dsp* makeFv_resbank();
dsp* makeFv_chordres();
dsp* makeFv_freqshift();
dsp* makeFv_barber();
dsp* makeFv_stereoshift();
dsp* makeFv_bodies();
dsp* makeFv_formshift();
dsp* makeFv_harmon();
dsp* makeFv_detuned();
dsp* makeFv_octaver();
dsp* makeFv_tremfreq();
dsp* makeFv_specgate();
dsp* makeFv_smear();
dsp* makeFv_combvowel();
dsp* makeFm_ensemble();
dsp* makeFm_hydra();
dsp* makeFm_throughzero();
dsp* makeFm_barber();
dsp* makeFm_phase12();
dsp* makeFm_envphase();
dsp* makeFm_tremharm();
dsp* makeFm_rotor();
dsp* makeFm_vibrato();
dsp* makeFm_drift();
dsp* makeFm_ringmod();
dsp* makeFm_ssb();
dsp* makeFm_ssbfb();
dsp* makeFm_autopan2();
dsp* makeFm_stutter();
dsp* makeFm_scatter();
dsp* makeFm_combmove();
dsp* makeFm_tapewow();
dsp* makeFm_univibe();
dsp* makeFm_dopplerfan();
dsp* makeFf_formant();
dsp* makeFf_combo();
dsp* makeFf_stepper();
dsp* makeFf_env();
dsp* makeFf_dj();
dsp* makeFf_modal();
dsp* makeFf_lpg();
dsp* makeFf_phasevocal();
dsp* makeFf_tiltsweep();
dsp* makeFf_brick();
dsp* makeFf_vocalbank();
dsp* makeFvo_double();
dsp* makeFvo_whisper();
dsp* makeFvo_deess2();
dsp* makeFvo_megaphone();
dsp* makeFvo_robot();
dsp* makeFvo_choirize();
dsp* makeFvo_throwecho();
dsp* makeFvo_radio2();
dsp* makeFvo_gender();
dsp* makeFvo_lofiverse();
dsp* makeFvo_air();
dsp* makeFvo_stutterv();
dsp* makeFda_filterhouse();
dsp* makeFda_pump2();
dsp* makeFda_riser();
dsp* makeFda_trance();
dsp* makeFda_talkfilter();
dsp* makeFda_growlizer();
dsp* makeFda_acidbox();
dsp* makeFda_stab();
dsp* makeFda_dubsiren();
dsp* makeFda_tapestopper();
dsp* makeFhh_vinylsamp();
dsp* makeFhh_808ize();
dsp* makeFhh_chop();
dsp* makeFhh_knock();
dsp* makeFhh_screwed();
dsp* makeFhh_radioedit();
dsp* makeFhh_mpcswing();
dsp* makeFmx_glue();
dsp* makeFmx_bassfocus();
dsp* makeFmx_dimension();
dsp* makeFmx_harmonicbal();
dsp* makeFmx_sideshape();
dsp* makeFmx_unmask();
dsp* makeFmx_monoverb();
dsp* makeFmx_vintageeq();
dsp* makeFmx_transbands();
dsp* makeFlb_chaos();
dsp* makeFlb_resfb();
dsp* makeFlb_pmod();
dsp* makeFlb_ampq();
dsp* makeFlb_polymetre();
dsp* makeFlb_wavelets();
dsp* makeFlb_ringsum();
dsp* makeFlb_decimflow();
dsp* makeFlb_gravity();
dsp* makeFlb_reso3();
dsp* makeFds_hoover();
dsp* makeFds_wobble();
dsp* makeFds_pianohouse();
dsp* makeFds_organ909();
dsp* makeFds_pluckdeep();
dsp* makeFds_screech();
dsp* makeFds_stabchord();
dsp* makeFds_tomline();
dsp* makeFhs_whine();
dsp* makeFhs_rhodesy();
dsp* makeFhs_glide808();
dsp* makeFhs_choirstab();
dsp* makeFhs_fluteloop();
dsp* makeFhs_bellloop();
dsp* makeFhs_orchhit();
dsp* makeFls_additive();
dsp* makeFls_scanned();
dsp* makeFls_phasedist();
dsp* makeFls_vosim();
dsp* makeFls_stoch();
dsp* makeFls_xorsynth();
dsp* makeFls_granpulse();
dsp* makeFls_walshy();
dsp* makeFls_twotone();
dsp* makeFls_resnoise();
dsp* makeFpp_brightpoly();
dsp* makeFpp_whistle();
dsp* makeFpp_glassmarimba();
dsp* makeFpp_sidepad();
dsp* makeFpp_voxlead();
dsp* makeFpp_tropical();
dsp* makeFpp_stringstab();
dsp* makeFpp_celestpad();
dsp* makeFr_glasshouse();
dsp* makeFr_cellar();
dsp* makeFr_cathedra();
dsp* makeFr_shimmer();
dsp* makeFr_abyss();
dsp* makeFr_gate();
dsp* makeFr_reversehall();
dsp* makeFr_tiles();
dsp* makeFr_spring2();
dsp* makeFr_plate2();
dsp* makeFr_cloudbank();
dsp* makeFr_stairs();
dsp* makeFr_bloomer();
dsp* makeFr_resroom();
dsp* makeFr_nonlin();
dsp* makeFd_tape();
dsp* makeFd_bucket();
dsp* makeFd_pingpong();
dsp* makeFd_duck();
dsp* makeFd_multi();
dsp* makeFd_diffuse();
dsp* makeFd_pitchup();
dsp* makeFd_freqshift();
dsp* makeFd_filter();
dsp* makeFd_crushed();
dsp* makeFd_swell();
dsp* makeFd_resonator();
dsp* makeFd_slapwide();
dsp* makeFd_gated();
dsp* makeFd_infinite();
dsp* makeFd_dub();
dsp* makeFd_haas();
dsp* makeFd_prime();
dsp* makeFb_reese();
dsp* makeFb_acid();
dsp* makeFb_slapfm();
dsp* makeFb_pluck808();
dsp* makeFb_rubber();
dsp* makeFb_growl();
dsp* makeFb_foldbass();
dsp* makeFb_sync();
dsp* makeFb_upright();
dsp* makeFb_organ();
dsp* makeFb_noisebass();
dsp* makeFk_epiano();
dsp* makeFk_reed();
dsp* makeFk_clav();
dsp* makeFk_dx();
dsp* makeFk_toy();
dsp* makeFk_harpsi();
dsp* makeFk_organ3();
dsp* makeFk_accordion();
dsp* makeFk_melody();
dsp* makeFk_prepared();
dsp* makeFk_celesta();
dsp* makeFn_hyper();
dsp* makeFn_soft();
dsp* makeFn_pwm();
dsp* makeFn_syncrip();
dsp* makeFn_chip();
dsp* makeFn_laserharp();
dsp* makeFn_ringlead();
dsp* makeFn_feedback();
dsp* makeFn_trumpet();
dsp* makeFn_theremin();
dsp* makeFn_talk();
dsp* makeFa_silver();
dsp* makeFa_porch();
dsp* makeFa_tweed();
dsp* makeFa_deville();
dsp* makeFa_blues();
dsp* makeFa_surf();
dsp* makeFa_shake();
dsp* makeFa_jazz2();
dsp* makeFa_piano();
dsp* makeFa_jtm();
dsp* makeFa_plex();
dsp* makeFa_jcm8();
dsp* makeFa_twothou();
dsp* makeFa_m2199();
dsp* makeFa_eastern();
dsp* makeFa_groove();
dsp* makeFa_gib();
dsp* makeFa_crunchbox();
dsp* makeFa_bogman();
dsp* makeFa_countr();
dsp* makeFa_recto();
dsp* makeFa_solo();
dsp* makeFa_block();
dsp* makeFa_thrash();
dsp* makeFa_swed();
dsp* makeFa_modernd();
dsp* makeFa_doomst();
dsp* makeFa_liquid();
dsp* makeFa_nastyac();
dsp* makeFa_fuzzamp();
dsp* makeFa_ac3();
dsp* makeFa_ac1();
dsp* makeFa_matchl();
dsp* makeFa_garage();
dsp* makeFa_velv();
dsp* makeFa_jc();
dsp* makeFa_ssmetal();
dsp* makeFa_practice();
dsp* makeFa_battery();
dsp* makeFa_radioamp();
dsp* makeFa_fridge();
dsp* makeFa_flip();
dsp* makeFa_bassmod();
dsp* makeFa_bassgrind();
dsp* makeFa_bassdub();
dsp* makeFs_green();
dsp* makeFs_moss2();
dsp* makeFs_gold();
dsp* makeFs_blues();
dsp* makeFs_rodent();
dsp* makeFs_orange();
dsp* makeFs_metalone();
dsp* makeFs_swede();
dsp* makeFs_doom();
dsp* makeFs_plexibox();
dsp* makeFs_tweedbox();
dsp* makeFs_foxy();
dsp* makeFs_transp();
dsp* makeFs_twostage();
dsp* makeFs_mosfet();
dsp* makeFs_asym();
dsp* makeFs_dyn();
dsp* makeFs_starve();
dsp* makeFs_bassgrit();
dsp* makeFs_bassdi();
dsp* makeFs_djent();
dsp* makeFs_lofidrive();
dsp* makeFs_boostclean();
dsp* makeFs_treblebooster();
dsp* makeFs_midboost();
dsp* makeFs_harmperc();
dsp* makeFs_fuzzdrive();
dsp* makeFs_tapeecho_pre();
dsp* makeFs_console();
dsp* makeFs_scream();
dsp* makeFu_round();
dsp* makeFu_muff();
dsp* makeFu_muffmid();
dsp* makeFu_octave();
dsp* makeFu_gate();
dsp* makeFu_super();
dsp* makeFu_silicon();
dsp* makeFu_synth();
dsp* makeFu_bassfuzz();
dsp* makeFu_tonebend();
dsp* makeFu_oscfuzz();
dsp* makeFu_bitfuzz();
dsp* makeFu_waveshape();
dsp* makeFu_shimfuzz();
dsp* makeFx_vowels();
dsp* makeFx_seqwah();
dsp* makeFx_tilted();
dsp* makeFx_crybass();
dsp* makeFx_ladderphase();
dsp* makeFx_drunk();
dsp* makeFx_trembroken();
dsp* makeFx_barber();
dsp* makeFx_ringtrem();
dsp* makeFx_split();
dsp* makeFx_wahecho();
dsp* makeFx_spray();
dsp* makeFx_fifthecho();
dsp* makeFx_well();
dsp* makeFx_tiles();
dsp* makeFx_wetdirt();
dsp* makeFx_threeway();
dsp* makeFx_blendlow();
dsp* makeFx_slewbox();
dsp* makeFx_bitfuzz();
dsp* makeFx_pluckmore();
dsp* makeFx_longnote();
dsp* makeFx_powerbox();
dsp* makeFx_subsquare();
dsp* makeFm_ce();
dsp* makeFm_dim();
dsp* makeFm_tri();
dsp* makeFm_basschor();
dsp* makeFm_vib();
dsp* makeFm_vibe();
dsp* makeFm_ph45();
dsp* makeFm_ph90();
dsp* makeFm_ph6();
dsp* makeFm_ph12();
dsp* makeFm_stepph();
dsp* makeFm_fl_jet();
dsp* makeFm_fl_zero();
dsp* makeFm_fl_manual();
dsp* makeFm_trembias();
dsp* makeFm_brownstudy();
dsp* makeFm_tremopto();
dsp* makeFm_tremstutter();
dsp* makeFm_trempan();
dsp* makeFm_rotary();
dsp* makeFm_ringp();
dsp* makeFm_slicer();
dsp* makeFm_autoswell();
dsp* makeFm_warble();
dsp* makeFm_shimchor();
dsp* makeFw_wah();
dsp* makeFw_autowah();
dsp* makeFw_downwah();
dsp* makeFw_lfowah();
dsp* makeFw_cocked();
dsp* makeFw_envlp();
dsp* makeFw_talkbox();
dsp* makeFw_seqfilter();
dsp* makeFw_randfilter();
dsp* makeFw_tilt();
dsp* makeFw_notch();
dsp* makeFw_acoustic();
dsp* makeFw_pickup();
dsp* makeFs_ampinbox();
dsp* makeFs_xover();
dsp* makeFs_bitedrive();
dsp* makeFs_octdrive();
dsp* makeFs_ringdrive();
dsp* makeFs_micdrive();
dsp* makeFm_swirl();
dsp* makeFm_phasewith();
dsp* makeFm_stringbox();
dsp* makeFm_tapeflutter();
dsp* makeFm_gatesynth();
dsp* makeFw_comb();
dsp* makeFw_eq6();
dsp* makeFw_eqbass();
dsp* makeFw_cabsim();
dsp* makeFt_grain();
dsp* makeFt_verbecho();
dsp* makeFo_chordal();
dsp* makeFo_detune();
dsp* makeFy_upright();
dsp* makeFy_harmonium();
dsp* makeFy_transorgan();
dsp* makeFy_electricgrand();
dsp* makeFy_celeste();
dsp* makeFy_cajon();
dsp* makeFy_djembe();
dsp* makeFy_bongo();
dsp* makeFy_frame();
dsp* makeFy_wash();
dsp* makeFy_caxixi();
dsp* makeFy_handpan();
dsp* makeFy_logdrum();
dsp* makeFy_waterphone();
dsp* makeFi_elec();
dsp* makeFi_mute();
dsp* makeFi_twelve();
dsp* makeFi_steelstr();
dsp* makeFi_slide();
dsp* makeFi_ebow();
dsp* makeFi_fback();
dsp* makeFi_reso();
dsp* makeFi_lapsteel();
dsp* makeFi_harmonics();
dsp* makeFi_tremolopick();
dsp* makeFi_nashville();
dsp* makeFj_finger();
dsp* makeFj_pick();
dsp* makeFj_slap();
dsp* makeFj_fretless();
dsp* makeFj_mutebass();
dsp* makeFj_synthbass();
dsp* makeFe_mandolin();
dsp* makeFe_uke();
dsp* makeFe_oud();
dsp* makeFe_pipa();
dsp* makeFe_violin();
dsp* makeFe_cello();
dsp* makeFe_hurdy();
dsp* makeFh_flute();
dsp* makeFh_sax();
dsp* makeFh_clar();
dsp* makeFh_harmonica();
dsp* makeFh_horn();
dsp* makeFh_pan();
dsp* makeFh_bagpipe();
dsp* makeFh_didge();
dsp* makeFt_bbd();
dsp* makeFt_tape();
dsp* makeFt_oil();
dsp* makeFt_digi();
dsp* makeFt_pingp();
dsp* makeFt_dotted();
dsp* makeFt_reverse();
dsp* makeFt_mod();
dsp* makeFt_filterdly();
dsp* makeFt_oct();
dsp* makeFt_dirt();
dsp* makeFt_slap();
dsp* makeFt_infinite();
dsp* makeFt_multitap();
dsp* makeFt_trem();
dsp* makeFt_duck();
dsp* makeFt_lofi8();
dsp* makeFr_springs();
dsp* makeFr_room();
dsp* makeFr_hall();
dsp* makeFr_plate();
dsp* makeFr_shim();
dsp* makeFr_swell();
dsp* makeFr_gated();
dsp* makeFr_dark();
dsp* makeFr_octdown();
dsp* makeFr_tremverb();
dsp* makeFc_squash2();
dsp* makeFc_opto2();
dsp* makeFc_bass();
dsp* makeFc_blend();
dsp* makeFc_gate2();
dsp* makeFc_swellgate();
dsp* makeFc_limit();
dsp* makeFo_down();
dsp* makeFo_twodown();
dsp* makeFo_up();
dsp* makeFo_twelve();
dsp* makeFo_harm3();
dsp* makeFo_whammy();
dsp* makeFo_bassify();
dsp* makeFo_dropd();
dsp* makeFo_organ();
dsp* makeFo_synthg();
const FaustEntry kFaustEntries[] {
    { "fl_moogvcf", makeFfl_moogvcf },
    { "fl_moogladder", makeFfl_moogladder },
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
    { "fl_aa_tan", makeFfl_aa_tan },
    { "fl_aa_fold", makeFfl_aa_fold },
    { "fl_aa_tri", makeFfl_aa_tri },
    { "fl_aa_hyp", makeFfl_aa_hyp },
    { "fl_aa_asinh", makeFfl_aa_asinh },
    { "fl_mesh", makeFfl_mesh },
    { "fl_blower", makeFfl_blower },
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
    { "fi_modalbar", makeFfi_modalbar },
    { "fi_tuned", makeFfi_tuned },
    { "fi_uniform", makeFfi_uniform },
    { "fi_clar2", makeFfi_clar2 },
    { "fi_brass2", makeFfi_brass2 },
    { "fi_flute3", makeFfi_flute3 },
    { "fi_marimba", makeFfi_marimba },
    { "fi_djembe", makeFfi_djembe },
    { "p_strings", makeFp_strings },
    { "p_choirpad", makeFp_choirpad },
    { "p_glass", makeFp_glass },
    { "p_pwmpad", makeFp_pwmpad },
    { "p_drift", makeFp_drift },
    { "p_warmfm", makeFp_warmfm },
    { "p_organum", makeFp_organum },
    { "p_noisepad", makeFp_noisepad },
    { "p_reversepad", makeFp_reversepad },
    { "p_phasepad", makeFp_phasepad },
    { "p_bowed", makeFp_bowed },
    { "p_crystal", makeFp_crystal },
    { "q_nylon", makeFq_nylon },
    { "q_harp", makeFq_harp },
    { "q_koto", makeFq_koto },
    { "q_sitar", makeFq_sitar },
    { "q_banjo", makeFq_banjo },
    { "q_pluckfilter", makeFq_pluckfilter },
    { "q_marimbasyn", makeFq_marimbasyn },
    { "q_kalimba", makeFq_kalimba },
    { "q_wirepluck", makeFq_wirepluck },
    { "q_dulcimer", makeFq_dulcimer },
    { "z_tubular", makeFz_tubular },
    { "z_churchbell", makeFz_churchbell },
    { "z_fmbell", makeFz_fmbell },
    { "z_vibes", makeFz_vibes },
    { "z_marimba", makeFz_marimba },
    { "z_xylo", makeFz_xylo },
    { "z_glock", makeFz_glock },
    { "z_bowl", makeFz_bowl },
    { "z_steelpan", makeFz_steelpan },
    { "z_musicbox", makeFz_musicbox },
    { "x_rain", makeFx_rain },
    { "x_wind", makeFx_wind },
    { "x_fire", makeFx_fire },
    { "x_robotchat", makeFx_robotchat },
    { "x_shepard", makeFx_shepard },
    { "x_engine", makeFx_engine },
    { "x_swarm", makeFx_swarm },
    { "x_datastream", makeFx_datastream },
    { "x_whale", makeFx_whale },
    { "x_stepseq", makeFx_stepseq },
    { "c_tube3", makeFc_tube3 },
    { "c_transist", makeFc_transist },
    { "c_rectify", makeFc_rectify },
    { "c_cheby", makeFc_cheby },
    { "c_split", makeFc_split },
    { "c_crossover", makeFc_crossover },
    { "c_slewer", makeFc_slewer },
    { "c_foldback", makeFc_foldback },
    { "c_ampmod", makeFc_ampmod },
    { "c_fmself", makeFc_fmself },
    { "c_logic", makeFc_logic },
    { "c_square", makeFc_square },
    { "c_tapeharm", makeFc_tapeharm },
    { "c_speakerrip", makeFc_speakerrip },
    { "c_noisemod", makeFc_noisemod },
    { "c_lowdrive", makeFc_lowdrive },
    { "c_airburn", makeFc_airburn },
    { "c_ott_drive", makeFc_ott_drive },
    { "l_dialup", makeFl_dialup },
    { "l_wax", makeFl_wax },
    { "l_shortwave", makeFl_shortwave },
    { "l_vhs", makeFl_vhs },
    { "l_sp12", makeFl_sp12 },
    { "l_fourbit", makeFl_fourbit },
    { "l_dropout", makeFl_dropout },
    { "l_walkman", makeFl_walkman },
    { "l_aliaser", makeFl_aliaser },
    { "l_codec", makeFl_codec },
    { "g_repeat", makeFg_repeat },
    { "g_grainspray", makeFg_grainspray },
    { "g_reverser", makeFg_reverser },
    { "g_halftime", makeFg_halftime },
    { "g_scratch", makeFg_scratch },
    { "g_shuffle", makeFg_shuffle },
    { "g_buzzgate", makeFg_buzzgate },
    { "g_pitchramp", makeFg_pitchramp },
    { "d_kicklong", makeFd_kicklong },
    { "d_kickfm", makeFd_kickfm },
    { "d_kickwarm", makeFd_kickwarm },
    { "d_kickhard", makeFd_kickhard },
    { "d_snarewire", makeFd_snarewire },
    { "d_snarebit", makeFd_snarebit },
    { "d_snarebig", makeFd_snarebig },
    { "d_rim", makeFd_rim },
    { "d_clapwide", makeFd_clapwide },
    { "d_hatmetal", makeFd_hatmetal },
    { "d_hatair", makeFd_hatair },
    { "d_ride", makeFd_ride },
    { "d_crash", makeFd_crash },
    { "d_tomsweep", makeFd_tomsweep },
    { "d_tomskin", makeFd_tomskin },
    { "d_conga", makeFd_conga },
    { "d_tabla", makeFd_tabla },
    { "d_cow", makeFd_cow },
    { "d_clave", makeFd_clave },
    { "d_shaker", makeFd_shaker },
    { "d_tamb", makeFd_tamb },
    { "d_triangle", makeFd_triangle },
    { "d_wood", makeFd_wood },
    { "d_zap", makeFd_zap },
    { "d_glitch", makeFd_glitch },
    { "d_boom", makeFd_boom },
    { "d_stomp2", makeFd_stomp2 },
    { "d_snap", makeFd_snap },
    { "d_gong", makeFd_gong },
    { "y_opto", makeFy_opto },
    { "y_varimu", makeFy_varimu },
    { "y_diodebr", makeFy_diodebr },
    { "y_allin", makeFy_allin },
    { "y_upward", makeFy_upward },
    { "y_multi3", makeFy_multi3 },
    { "y_deharsh", makeFy_deharsh },
    { "y_transient2", makeFy_transient2 },
    { "y_gatehold", makeFy_gatehold },
    { "y_pumper", makeFy_pumper },
    { "y_leveler", makeFy_leveler },
    { "y_clip3", makeFy_clip3 },
    { "y_msc", makeFy_msc },
    { "y_keyed", makeFy_keyed },
    { "y_limit2", makeFy_limit2 },
    { "e_pultec", makeFe_pultec },
    { "e_induct", makeFe_induct },
    { "e_tenband", makeFe_tenband },
    { "e_dynlow", makeFe_dynlow },
    { "e_match", makeFe_match },
    { "e_resfind", makeFe_resfind },
    { "e_air2", makeFe_air2 },
    { "e_bassmono", makeFe_bassmono },
    { "w_phasewide", makeFw_phasewide },
    { "w_bandwide", makeFw_bandwide },
    { "w_ambience", makeFw_ambience },
    { "w_combst", makeFw_combst },
    { "w_rotate", makeFw_rotate },
    { "w_binaural", makeFw_binaural },
    { "v_vocode", makeFv_vocode },
    { "v_resbank", makeFv_resbank },
    { "v_chordres", makeFv_chordres },
    { "v_freqshift", makeFv_freqshift },
    { "v_barber", makeFv_barber },
    { "v_stereoshift", makeFv_stereoshift },
    { "v_bodies", makeFv_bodies },
    { "v_formshift", makeFv_formshift },
    { "v_harmon", makeFv_harmon },
    { "v_detuned", makeFv_detuned },
    { "v_octaver", makeFv_octaver },
    { "v_tremfreq", makeFv_tremfreq },
    { "v_specgate", makeFv_specgate },
    { "v_smear", makeFv_smear },
    { "v_combvowel", makeFv_combvowel },
    { "m_ensemble", makeFm_ensemble },
    { "m_hydra", makeFm_hydra },
    { "m_throughzero", makeFm_throughzero },
    { "m_barber", makeFm_barber },
    { "m_phase12", makeFm_phase12 },
    { "m_envphase", makeFm_envphase },
    { "m_tremharm", makeFm_tremharm },
    { "m_rotor", makeFm_rotor },
    { "m_vibrato", makeFm_vibrato },
    { "m_drift", makeFm_drift },
    { "m_ringmod", makeFm_ringmod },
    { "m_ssb", makeFm_ssb },
    { "m_ssbfb", makeFm_ssbfb },
    { "m_autopan2", makeFm_autopan2 },
    { "m_stutter", makeFm_stutter },
    { "m_scatter", makeFm_scatter },
    { "m_combmove", makeFm_combmove },
    { "m_tapewow", makeFm_tapewow },
    { "m_univibe", makeFm_univibe },
    { "m_dopplerfan", makeFm_dopplerfan },
    { "f_formant", makeFf_formant },
    { "f_combo", makeFf_combo },
    { "f_stepper", makeFf_stepper },
    { "f_env", makeFf_env },
    { "f_dj", makeFf_dj },
    { "f_modal", makeFf_modal },
    { "f_lpg", makeFf_lpg },
    { "f_phasevocal", makeFf_phasevocal },
    { "f_tiltsweep", makeFf_tiltsweep },
    { "f_brick", makeFf_brick },
    { "f_vocalbank", makeFf_vocalbank },
    { "vo_double", makeFvo_double },
    { "vo_whisper", makeFvo_whisper },
    { "vo_deess2", makeFvo_deess2 },
    { "vo_megaphone", makeFvo_megaphone },
    { "vo_robot", makeFvo_robot },
    { "vo_choirize", makeFvo_choirize },
    { "vo_throwecho", makeFvo_throwecho },
    { "vo_radio2", makeFvo_radio2 },
    { "vo_gender", makeFvo_gender },
    { "vo_lofiverse", makeFvo_lofiverse },
    { "vo_air", makeFvo_air },
    { "vo_stutterv", makeFvo_stutterv },
    { "da_filterhouse", makeFda_filterhouse },
    { "da_pump2", makeFda_pump2 },
    { "da_riser", makeFda_riser },
    { "da_trance", makeFda_trance },
    { "da_talkfilter", makeFda_talkfilter },
    { "da_growlizer", makeFda_growlizer },
    { "da_acidbox", makeFda_acidbox },
    { "da_stab", makeFda_stab },
    { "da_dubsiren", makeFda_dubsiren },
    { "da_tapestopper", makeFda_tapestopper },
    { "hh_vinylsamp", makeFhh_vinylsamp },
    { "hh_808ize", makeFhh_808ize },
    { "hh_chop", makeFhh_chop },
    { "hh_knock", makeFhh_knock },
    { "hh_screwed", makeFhh_screwed },
    { "hh_radioedit", makeFhh_radioedit },
    { "hh_mpcswing", makeFhh_mpcswing },
    { "mx_glue", makeFmx_glue },
    { "mx_bassfocus", makeFmx_bassfocus },
    { "mx_dimension", makeFmx_dimension },
    { "mx_harmonicbal", makeFmx_harmonicbal },
    { "mx_sideshape", makeFmx_sideshape },
    { "mx_unmask", makeFmx_unmask },
    { "mx_monoverb", makeFmx_monoverb },
    { "mx_vintageeq", makeFmx_vintageeq },
    { "mx_transbands", makeFmx_transbands },
    { "lb_chaos", makeFlb_chaos },
    { "lb_resfb", makeFlb_resfb },
    { "lb_pmod", makeFlb_pmod },
    { "lb_ampq", makeFlb_ampq },
    { "lb_polymetre", makeFlb_polymetre },
    { "lb_wavelets", makeFlb_wavelets },
    { "lb_ringsum", makeFlb_ringsum },
    { "lb_decimflow", makeFlb_decimflow },
    { "lb_gravity", makeFlb_gravity },
    { "lb_reso3", makeFlb_reso3 },
    { "ds_hoover", makeFds_hoover },
    { "ds_wobble", makeFds_wobble },
    { "ds_pianohouse", makeFds_pianohouse },
    { "ds_organ909", makeFds_organ909 },
    { "ds_pluckdeep", makeFds_pluckdeep },
    { "ds_screech", makeFds_screech },
    { "ds_stabchord", makeFds_stabchord },
    { "ds_tomline", makeFds_tomline },
    { "hs_whine", makeFhs_whine },
    { "hs_rhodesy", makeFhs_rhodesy },
    { "hs_glide808", makeFhs_glide808 },
    { "hs_choirstab", makeFhs_choirstab },
    { "hs_fluteloop", makeFhs_fluteloop },
    { "hs_bellloop", makeFhs_bellloop },
    { "hs_orchhit", makeFhs_orchhit },
    { "ls_additive", makeFls_additive },
    { "ls_scanned", makeFls_scanned },
    { "ls_phasedist", makeFls_phasedist },
    { "ls_vosim", makeFls_vosim },
    { "ls_stoch", makeFls_stoch },
    { "ls_xorsynth", makeFls_xorsynth },
    { "ls_granpulse", makeFls_granpulse },
    { "ls_walshy", makeFls_walshy },
    { "ls_twotone", makeFls_twotone },
    { "ls_resnoise", makeFls_resnoise },
    { "pp_brightpoly", makeFpp_brightpoly },
    { "pp_whistle", makeFpp_whistle },
    { "pp_glassmarimba", makeFpp_glassmarimba },
    { "pp_sidepad", makeFpp_sidepad },
    { "pp_voxlead", makeFpp_voxlead },
    { "pp_tropical", makeFpp_tropical },
    { "pp_stringstab", makeFpp_stringstab },
    { "pp_celestpad", makeFpp_celestpad },
    { "r_glasshouse", makeFr_glasshouse },
    { "r_cellar", makeFr_cellar },
    { "r_cathedra", makeFr_cathedra },
    { "r_shimmer", makeFr_shimmer },
    { "r_abyss", makeFr_abyss },
    { "r_gate", makeFr_gate },
    { "r_reversehall", makeFr_reversehall },
    { "r_tiles", makeFr_tiles },
    { "r_spring2", makeFr_spring2 },
    { "r_plate2", makeFr_plate2 },
    { "r_cloudbank", makeFr_cloudbank },
    { "r_stairs", makeFr_stairs },
    { "r_bloomer", makeFr_bloomer },
    { "r_resroom", makeFr_resroom },
    { "r_nonlin", makeFr_nonlin },
    { "d_tape", makeFd_tape },
    { "d_bucket", makeFd_bucket },
    { "d_pingpong", makeFd_pingpong },
    { "d_duck", makeFd_duck },
    { "d_multi", makeFd_multi },
    { "d_diffuse", makeFd_diffuse },
    { "d_pitchup", makeFd_pitchup },
    { "d_freqshift", makeFd_freqshift },
    { "d_filter", makeFd_filter },
    { "d_crushed", makeFd_crushed },
    { "d_swell", makeFd_swell },
    { "d_resonator", makeFd_resonator },
    { "d_slapwide", makeFd_slapwide },
    { "d_gated", makeFd_gated },
    { "d_infinite", makeFd_infinite },
    { "d_dub", makeFd_dub },
    { "d_haas", makeFd_haas },
    { "d_prime", makeFd_prime },
    { "b_reese", makeFb_reese },
    { "b_acid", makeFb_acid },
    { "b_slapfm", makeFb_slapfm },
    { "b_pluck808", makeFb_pluck808 },
    { "b_rubber", makeFb_rubber },
    { "b_growl", makeFb_growl },
    { "b_foldbass", makeFb_foldbass },
    { "b_sync", makeFb_sync },
    { "b_upright", makeFb_upright },
    { "b_organ", makeFb_organ },
    { "b_noisebass", makeFb_noisebass },
    { "k_epiano", makeFk_epiano },
    { "k_reed", makeFk_reed },
    { "k_clav", makeFk_clav },
    { "k_dx", makeFk_dx },
    { "k_toy", makeFk_toy },
    { "k_harpsi", makeFk_harpsi },
    { "k_organ3", makeFk_organ3 },
    { "k_accordion", makeFk_accordion },
    { "k_melody", makeFk_melody },
    { "k_prepared", makeFk_prepared },
    { "k_celesta", makeFk_celesta },
    { "n_hyper", makeFn_hyper },
    { "n_soft", makeFn_soft },
    { "n_pwm", makeFn_pwm },
    { "n_syncrip", makeFn_syncrip },
    { "n_chip", makeFn_chip },
    { "n_laserharp", makeFn_laserharp },
    { "n_ringlead", makeFn_ringlead },
    { "n_feedback", makeFn_feedback },
    { "n_trumpet", makeFn_trumpet },
    { "n_theremin", makeFn_theremin },
    { "n_talk", makeFn_talk },
    { "a_silver", makeFa_silver },
    { "a_porch", makeFa_porch },
    { "a_tweed", makeFa_tweed },
    { "a_deville", makeFa_deville },
    { "a_blues", makeFa_blues },
    { "a_surf", makeFa_surf },
    { "a_shake", makeFa_shake },
    { "a_jazz2", makeFa_jazz2 },
    { "a_piano", makeFa_piano },
    { "a_jtm", makeFa_jtm },
    { "a_plex", makeFa_plex },
    { "a_jcm8", makeFa_jcm8 },
    { "a_twothou", makeFa_twothou },
    { "a_m2199", makeFa_m2199 },
    { "a_eastern", makeFa_eastern },
    { "a_groove", makeFa_groove },
    { "a_gib", makeFa_gib },
    { "a_crunchbox", makeFa_crunchbox },
    { "a_bogman", makeFa_bogman },
    { "a_countr", makeFa_countr },
    { "a_recto", makeFa_recto },
    { "a_solo", makeFa_solo },
    { "a_block", makeFa_block },
    { "a_thrash", makeFa_thrash },
    { "a_swed", makeFa_swed },
    { "a_modernd", makeFa_modernd },
    { "a_doomst", makeFa_doomst },
    { "a_liquid", makeFa_liquid },
    { "a_nastyac", makeFa_nastyac },
    { "a_fuzzamp", makeFa_fuzzamp },
    { "a_ac3", makeFa_ac3 },
    { "a_ac1", makeFa_ac1 },
    { "a_matchl", makeFa_matchl },
    { "a_garage", makeFa_garage },
    { "a_velv", makeFa_velv },
    { "a_jc", makeFa_jc },
    { "a_ssmetal", makeFa_ssmetal },
    { "a_practice", makeFa_practice },
    { "a_battery", makeFa_battery },
    { "a_radioamp", makeFa_radioamp },
    { "a_fridge", makeFa_fridge },
    { "a_flip", makeFa_flip },
    { "a_bassmod", makeFa_bassmod },
    { "a_bassgrind", makeFa_bassgrind },
    { "a_bassdub", makeFa_bassdub },
    { "s_green", makeFs_green },
    { "s_moss2", makeFs_moss2 },
    { "s_gold", makeFs_gold },
    { "s_blues", makeFs_blues },
    { "s_rodent", makeFs_rodent },
    { "s_orange", makeFs_orange },
    { "s_metalone", makeFs_metalone },
    { "s_swede", makeFs_swede },
    { "s_doom", makeFs_doom },
    { "s_plexibox", makeFs_plexibox },
    { "s_tweedbox", makeFs_tweedbox },
    { "s_foxy", makeFs_foxy },
    { "s_transp", makeFs_transp },
    { "s_twostage", makeFs_twostage },
    { "s_mosfet", makeFs_mosfet },
    { "s_asym", makeFs_asym },
    { "s_dyn", makeFs_dyn },
    { "s_starve", makeFs_starve },
    { "s_bassgrit", makeFs_bassgrit },
    { "s_bassdi", makeFs_bassdi },
    { "s_djent", makeFs_djent },
    { "s_lofidrive", makeFs_lofidrive },
    { "s_boostclean", makeFs_boostclean },
    { "s_treblebooster", makeFs_treblebooster },
    { "s_midboost", makeFs_midboost },
    { "s_harmperc", makeFs_harmperc },
    { "s_fuzzdrive", makeFs_fuzzdrive },
    { "s_tapeecho_pre", makeFs_tapeecho_pre },
    { "s_console", makeFs_console },
    { "s_scream", makeFs_scream },
    { "u_round", makeFu_round },
    { "u_muff", makeFu_muff },
    { "u_muffmid", makeFu_muffmid },
    { "u_octave", makeFu_octave },
    { "u_gate", makeFu_gate },
    { "u_super", makeFu_super },
    { "u_silicon", makeFu_silicon },
    { "u_synth", makeFu_synth },
    { "u_bassfuzz", makeFu_bassfuzz },
    { "u_tonebend", makeFu_tonebend },
    { "u_oscfuzz", makeFu_oscfuzz },
    { "u_bitfuzz", makeFu_bitfuzz },
    { "u_waveshape", makeFu_waveshape },
    { "u_shimfuzz", makeFu_shimfuzz },
    { "x_vowels", makeFx_vowels },
    { "x_seqwah", makeFx_seqwah },
    { "x_tilted", makeFx_tilted },
    { "x_crybass", makeFx_crybass },
    { "x_ladderphase", makeFx_ladderphase },
    { "x_drunk", makeFx_drunk },
    { "x_trembroken", makeFx_trembroken },
    { "x_barber", makeFx_barber },
    { "x_ringtrem", makeFx_ringtrem },
    { "x_split", makeFx_split },
    { "x_wahecho", makeFx_wahecho },
    { "x_spray", makeFx_spray },
    { "x_fifthecho", makeFx_fifthecho },
    { "x_well", makeFx_well },
    { "x_tiles", makeFx_tiles },
    { "x_wetdirt", makeFx_wetdirt },
    { "x_threeway", makeFx_threeway },
    { "x_blendlow", makeFx_blendlow },
    { "x_slewbox", makeFx_slewbox },
    { "x_bitfuzz", makeFx_bitfuzz },
    { "x_pluckmore", makeFx_pluckmore },
    { "x_longnote", makeFx_longnote },
    { "x_powerbox", makeFx_powerbox },
    { "x_subsquare", makeFx_subsquare },
    { "m_ce", makeFm_ce },
    { "m_dim", makeFm_dim },
    { "m_tri", makeFm_tri },
    { "m_basschor", makeFm_basschor },
    { "m_vib", makeFm_vib },
    { "m_vibe", makeFm_vibe },
    { "m_ph45", makeFm_ph45 },
    { "m_ph90", makeFm_ph90 },
    { "m_ph6", makeFm_ph6 },
    { "m_ph12", makeFm_ph12 },
    { "m_stepph", makeFm_stepph },
    { "m_fl_jet", makeFm_fl_jet },
    { "m_fl_zero", makeFm_fl_zero },
    { "m_fl_manual", makeFm_fl_manual },
    { "m_trembias", makeFm_trembias },
    { "m_brownstudy", makeFm_brownstudy },
    { "m_tremopto", makeFm_tremopto },
    { "m_tremstutter", makeFm_tremstutter },
    { "m_trempan", makeFm_trempan },
    { "m_rotary", makeFm_rotary },
    { "m_ringp", makeFm_ringp },
    { "m_slicer", makeFm_slicer },
    { "m_autoswell", makeFm_autoswell },
    { "m_warble", makeFm_warble },
    { "m_shimchor", makeFm_shimchor },
    { "w_wah", makeFw_wah },
    { "w_autowah", makeFw_autowah },
    { "w_downwah", makeFw_downwah },
    { "w_lfowah", makeFw_lfowah },
    { "w_cocked", makeFw_cocked },
    { "w_envlp", makeFw_envlp },
    { "w_talkbox", makeFw_talkbox },
    { "w_seqfilter", makeFw_seqfilter },
    { "w_randfilter", makeFw_randfilter },
    { "w_tilt", makeFw_tilt },
    { "w_notch", makeFw_notch },
    { "w_acoustic", makeFw_acoustic },
    { "w_pickup", makeFw_pickup },
    { "s_ampinbox", makeFs_ampinbox },
    { "s_xover", makeFs_xover },
    { "s_bitedrive", makeFs_bitedrive },
    { "s_octdrive", makeFs_octdrive },
    { "s_ringdrive", makeFs_ringdrive },
    { "s_micdrive", makeFs_micdrive },
    { "m_swirl", makeFm_swirl },
    { "m_phasewith", makeFm_phasewith },
    { "m_stringbox", makeFm_stringbox },
    { "m_tapeflutter", makeFm_tapeflutter },
    { "m_gatesynth", makeFm_gatesynth },
    { "w_comb", makeFw_comb },
    { "w_eq6", makeFw_eq6 },
    { "w_eqbass", makeFw_eqbass },
    { "w_cabsim", makeFw_cabsim },
    { "t_grain", makeFt_grain },
    { "t_verbecho", makeFt_verbecho },
    { "o_chordal", makeFo_chordal },
    { "o_detune", makeFo_detune },
    { "y_upright", makeFy_upright },
    { "y_harmonium", makeFy_harmonium },
    { "y_transorgan", makeFy_transorgan },
    { "y_electricgrand", makeFy_electricgrand },
    { "y_celeste", makeFy_celeste },
    { "y_cajon", makeFy_cajon },
    { "y_djembe", makeFy_djembe },
    { "y_bongo", makeFy_bongo },
    { "y_frame", makeFy_frame },
    { "y_wash", makeFy_wash },
    { "y_caxixi", makeFy_caxixi },
    { "y_handpan", makeFy_handpan },
    { "y_logdrum", makeFy_logdrum },
    { "y_waterphone", makeFy_waterphone },
    { "i_elec", makeFi_elec },
    { "i_mute", makeFi_mute },
    { "i_twelve", makeFi_twelve },
    { "i_steelstr", makeFi_steelstr },
    { "i_slide", makeFi_slide },
    { "i_ebow", makeFi_ebow },
    { "i_fback", makeFi_fback },
    { "i_reso", makeFi_reso },
    { "i_lapsteel", makeFi_lapsteel },
    { "i_harmonics", makeFi_harmonics },
    { "i_tremolopick", makeFi_tremolopick },
    { "i_nashville", makeFi_nashville },
    { "j_finger", makeFj_finger },
    { "j_pick", makeFj_pick },
    { "j_slap", makeFj_slap },
    { "j_fretless", makeFj_fretless },
    { "j_mutebass", makeFj_mutebass },
    { "j_synthbass", makeFj_synthbass },
    { "e_mandolin", makeFe_mandolin },
    { "e_uke", makeFe_uke },
    { "e_oud", makeFe_oud },
    { "e_pipa", makeFe_pipa },
    { "e_violin", makeFe_violin },
    { "e_cello", makeFe_cello },
    { "e_hurdy", makeFe_hurdy },
    { "h_flute", makeFh_flute },
    { "h_sax", makeFh_sax },
    { "h_clar", makeFh_clar },
    { "h_harmonica", makeFh_harmonica },
    { "h_horn", makeFh_horn },
    { "h_pan", makeFh_pan },
    { "h_bagpipe", makeFh_bagpipe },
    { "h_didge", makeFh_didge },
    { "t_bbd", makeFt_bbd },
    { "t_tape", makeFt_tape },
    { "t_oil", makeFt_oil },
    { "t_digi", makeFt_digi },
    { "t_pingp", makeFt_pingp },
    { "t_dotted", makeFt_dotted },
    { "t_reverse", makeFt_reverse },
    { "t_mod", makeFt_mod },
    { "t_filterdly", makeFt_filterdly },
    { "t_oct", makeFt_oct },
    { "t_dirt", makeFt_dirt },
    { "t_slap", makeFt_slap },
    { "t_infinite", makeFt_infinite },
    { "t_multitap", makeFt_multitap },
    { "t_trem", makeFt_trem },
    { "t_duck", makeFt_duck },
    { "t_lofi8", makeFt_lofi8 },
    { "r_springs", makeFr_springs },
    { "r_room", makeFr_room },
    { "r_hall", makeFr_hall },
    { "r_plate", makeFr_plate },
    { "r_shim", makeFr_shim },
    { "r_swell", makeFr_swell },
    { "r_gated", makeFr_gated },
    { "r_dark", makeFr_dark },
    { "r_octdown", makeFr_octdown },
    { "r_tremverb", makeFr_tremverb },
    { "c_squash2", makeFc_squash2 },
    { "c_opto2", makeFc_opto2 },
    { "c_bass", makeFc_bass },
    { "c_blend", makeFc_blend },
    { "c_gate2", makeFc_gate2 },
    { "c_swellgate", makeFc_swellgate },
    { "c_limit", makeFc_limit },
    { "o_down", makeFo_down },
    { "o_twodown", makeFo_twodown },
    { "o_up", makeFo_up },
    { "o_twelve", makeFo_twelve },
    { "o_harm3", makeFo_harm3 },
    { "o_whammy", makeFo_whammy },
    { "o_bassify", makeFo_bassify },
    { "o_dropd", makeFo_dropd },
    { "o_organ", makeFo_organ },
    { "o_synthg", makeFo_synthg },
};
const int kNumFaustEntries = 683;
