"""Which of the measured machines are good enough, for catalogue.py. Prints what it left out, and why, when run by itself."""
import collections, glob, json, pathlib, sys
import numpy as np

here = pathlib.Path(__file__).resolve().parent
# Work fine but have no place in a list of instruments and effects: dithers, meters, gain and channel tools, and noise that never stops.
NOT_MUSICAL = set("""BitDualPan BitShiftGain BitShiftPan ContentHideD DCVoltage EveryTrim Flipity HermeTrim LRFlipTimer MSFlipTimer LeftoMono RightoMono MidSide MoNoam
Monitoring Monitoring2 Monitoring3 PeaksOnly PurestDualPan PurestFade PurestGain SlewOnly SoftClock SoftClock2 SoftClock3 SubsOnly DarkNoise VoiceOfTheStarship Noise ElectroHat
uLawDecode uLawEncode Balanced EdIsDim HypersonX Hypersonic Ultrasonic UltrasonicLite UltrasonicMed UltrasonX Interstage Console8BussIn Console8ChannelIn Console8SubIn Remap SampleDelay
cmt_amp_mono cmt_amp_stereo cmt_bf2cube cmt_bf2quad cmt_bf2stereo cmt_bf_rotate_z cmt_encode_bformat cmt_encode_fmh cmt_fmh2bf cmt_fmh2oct cmt_fmh_rotate_z cmt_mixer cmt_identity_audio
cmt_noise_source_white cmt_pink_full_frequency cmt_pink_interpolated_audio cmt_pink_sh cmt_sine_faaa cmt_sine_faac cmt_sine_fcaa cmt_sine_fcac cmt_logistic tap_tap_pinknoise swh_analogueOsc swh_fmOsc swh_declip
swh_ringmod_2i1o cmt_delay_0.01s cmt_delay_5s cmt_delay_60s cmt_fbdelay_0.01s cmt_fbdelay_5s cmt_fbdelay_60s swh_delay_c swh_delay_l swh_delay_n swh_comb_c swh_comb_n swh_allpass_c swh_allpass_n swh_sifter
cmt_grain_scatter cmt_organ cmt_analogue cmt_phasemod cmt_syndrum trbuff gx_ampmodul gxfeed biquad selecteq noiser impulseresponse StereoVerb Loudness Tracker""".split())

def problem(r, dry):
    if "knobs" not in r or r.get("missing"): return "missing"
    if not r["finite"] or not np.isfinite(r["peak"]): return "not finite"
    if r["load"] > 0.12: return "heavy"
    if plays(r): return None
    if r["rms"] < 1e-3: return "silent"
    look = np.array(r["look"]) - dry
    look -= np.median(look)
    if np.sqrt((look ** 2).mean()) < 0.5: return "makes no difference"
    if r["peak"] > 60: return "far too loud"
    if r["hum"] > 0.02: return "never silent"

def plays(r):
    return "playsLook" in r and r["rms"] < 1e-3 or r["source"] == "Faust" and "playsLook" in r and r["plays"] > 1e-3 and r["hum"] < 1e-4 and r["rms"] < 1e-3

def choose(measured, tuned):
    dry = np.array(json.load(open(f"{measured}/dry.json")))
    rows = {}
    for folder in (measured, tuned):
        for f in sorted(glob.glob(f"{folder}/*.json")):
            text = open(f).read()
            if f.endswith("dry.json") or not text: continue
            r = json.loads(text)
            rows[r["source"], r["key"]] = r
    good, out = {}, {}
    for k, r in rows.items():
        why = "not musical" if k[1] in NOT_MUSICAL or r["source"] == "Airwindows" and category.get(k[1]) == "Dithers" else problem(r, dry)
        if why: out[k] = why
        else: good[k] = r
    # The same sound twice? The first in this order stays.
    order = sorted(good, key=lambda k: (["Faust", "Modules", "Rakarrack", "Mda", "Guitarix", "Ladspa", "Airwindows"].index(k[0]), k[1]))
    for kind in (False, True):
        ks = [k for k in order if k in good and bool(plays(good[k])) == kind]
        looks = np.array([good[k]["playsLook" if kind else "look"] for k in ks])
        looks = looks - np.median(looks, axis=1, keepdims=True)
        gone = set()
        for i, k in enumerate(ks):
            if i in gone: continue
            for j in np.where(np.sqrt(((looks - looks[i]) ** 2).mean(axis=1)) < 0.35)[0]:
                if j > i and j not in gone:
                    gone.add(j)
                    out[ks[j]] = "same as " + " ".join(k)
        for j in gone: del good[ks[j]]
    return good, out, dry

category = {x["key"]: x["category"] for x in json.load(open(here / "airwindows.json"))}
if __name__ == "__main__":
    good, out, _ = choose(*sys.argv[1:3])
    print(collections.Counter(k[0] for k in good), len(good))
    for why, n in collections.Counter(w.split(" ")[0] for w in out.values()).items():
        print(why, n, " ".join(f"{k[1]}" for k, w in out.items() if w.split(" ")[0] == why)[:1500])
