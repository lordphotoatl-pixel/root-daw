#!/usr/bin/env python3
"""Writes assets/data/more-machines.json: every machine of tools/more that is good enough, with a name, a place, knobs and an even level.

    python3 tools/more/catalogue.py <folder from measure.sh> <folder of tuned ones>
"""
import collections, colorsys, json, math, pathlib, re, sys, zlib
import choose

here = pathlib.Path(__file__).resolve().parent
good, out, dry = choose.choose(*sys.argv[1:3])
same = json.load(open(f"{sys.argv[1]}/Ladspa.cmt_identity_audio.json"))     # what went in
faust = {m["id"]: m for m in json.load(open(here / "faust.json"))}
airwindows = {m["key"]: m for m in json.load(open(here / "airwindows.json"))}
names, source = {}, None
for line in open(here / "names.txt"):
    if line.startswith("["):
        source = line.strip()[1:-1]
    elif line.strip() and not line.startswith("#"):
        key, *rest = [p.strip() for p in line.split("|")]
        names[source, key] = rest

SECTIONS = {
    "kiln": dict(reverb="Reverb", delay="Delay", modulation="Modulation", filter="Filter", eq="EQ", distortion="Distortion", lofi="Lo-fi", dynamics="Dynamics", stereo="Stereo",
                 spectral="Pitch and spectral", glitch="Glitch", vocal="Vocal", dance="House", hiphop="Rap", lab="Lab", pop="Pop", mixing="Mixing", colour="Tone colour", console="Mixing desks",
                 drums="Drums", bass="Bass", keys="Keys", lead="Leads", pads="Pads", plucks="Plucks", bells="Bells", textures="Textures"),
    "stomp": dict(drive="Drive", fuzz="Fuzz", modulation="Modulation", filter="Wah and filter", delay="Delay", reverb="Reverb", dynamics="Dynamics", pitch="Pitch", amp="Amps",
                  guitar="Guitars", bass="Basses", strings="Strings", winds="Winds", keys="Keys", percussion="Percussion"),
}
AIRWINDOWS = {"Clipping": ("dynamics", "Clipper"), "Ambience": ("delay", "Echo and width"), "Brightness": ("eq", "Brightness"), "Filter": ("filter", "Filter"), "Tone Color": ("colour", "Tone colour"),
              "Consoles": ("console", "Mixing desk"), "Effects": ("modulation", "Effect"), "Stereo": ("stereo", "Stereo"), "Utility": ("mixing", "Mixing tool"), "Amp Sims": ("amp", "Amp"),
              "Bass": ("mixing", "Bass tool"), "Dynamics": ("dynamics", "Dynamics"), "Biquads": ("filter", "Filter"), "Lo-Fi": ("lofi", "Lo-fi"), "Reverb": ("reverb", "Reverb"),
              "Subtlety": ("colour", "Gentle colour"), "Saturation": ("distortion", "Saturation"), "Noise": ("lofi", "Texture"), "Distortion": ("distortion", "Distortion"),
              "Tape": ("lofi", "Tape"), "XYZ Filters": ("filter", "Coloured filter"), "Unclassified": ("console", "Mixing desk")}
# Ones whose own description is missing, or names another company.
AIRWINDOWS_WORDS = {
    "ConsoleHBuss": "The mix bus half of Airwindows' ConsoleH desk.", "ConsoleHChannel": "The channel half of the ConsoleH desk, with its full EQ and dynamics.", "ConsoleHPre": "The preamp of the ConsoleH desk by itself.",
    "ConsoleR": "A complete mixing desk channel with EQ.", "ConsoleX2Buss": "The mix bus half of the ConsoleX2 desk.", "ConsoleX2Channel": "The channel half of the ConsoleX2 desk, with EQ and dynamics.",
    "ConsoleX2Pre": "The ConsoleX2 desk's preamp.", "ConsoleX3": "The third ConsoleX desk: EQ, dynamics and colour.", "ConsoleXBuss": "The mix bus half of the ConsoleX desk.",
    "ConsoleXChannel": "The channel half of the ConsoleX desk, with everything on it.", "ConsoleXPre": "The ConsoleX desk's preamp.", "Dynamics4": "Compression and gating from the later Airwindows desks.",
    "FastDistance2": "Moves a sound further away, quickly.", "MidBump": "One broad lift in the middle.", "PointyDeluxe2": "A sharp-edged guitar amp.", "Spiral3": "Smooth saturation, third version.",
    "TapeHack3": "Tape-like softening, third version.", "Ultralight3": "A very light reverb, third version.",
    "Apicolypse": "A punchy transistor desk's colour.", "Channel9": "Desk colour with a choice of five kinds and a high cut.", "Exciter": "Makes new high harmonics, from subtle to extreme.",
    "MackEQ": "An overdriven budget desk with treble and bass.", "Mackity": "The input stage of a small nineties desk, driven.", "Neverland": "A big transformer desk's colour.",
    "kCathedral2": "A giant cathedral in the style of high-end hardware."}
AIRWINDOWS_NAMES = {"Apicolypse": "Punch Desk", "MackEQ": "Budget Desk EQ", "Mackity": "Budget Desk", "Neverland": "Transformer Desk", "kPlate140": "kPlate Large", "kPlate240": "kPlate Gold", "LRConvolve": "", "Logical4": "Logical4"}
AIRWINDOWS_KIND = {"PointyDeluxe2": ("amp", "Amp"), "Dynamics4": ("dynamics", "Dynamics"), "FastDistance2": ("filter", "Distance"), "MidBump": ("eq", "Tone"), "Spiral3": ("distortion", "Saturation"),
                   "TapeHack3": ("lofi", "Tape"), "Ultralight3": ("reverb", "Reverb"), "Pafnuty": ("spectral", "Harmonics"), "Pafnuty2": ("spectral", "Harmonics"), "CStrip": ("mixing", "Channel strip"),
                   "GlitchShifter": ("glitch", "Pitch shifter"), "PitchNasty": ("spectral", "Pitch shifter"), "Fracture": ("distortion", "Wavefolder"), "Fracture2": ("distortion", "Wavefolder"),
                   "PowerSag": ("distortion", "Sag"), "PowerSag2": ("distortion", "Sag"), "Chorus": ("modulation", "Chorus"), "ChorusEnsemble": ("modulation", "Chorus"), "Ensemble": ("modulation", "Ensemble"),
                   "StereoChorus": ("modulation", "Chorus"), "StereoEnsemble": ("modulation", "Ensemble"), "Vibrato": ("modulation", "Vibrato"), "Flutter": ("modulation", "Tape flutter"),
                   "Flutter2": ("modulation", "Tape flutter"), "DeEss": ("vocal", "De-esser"), "DeBess": ("vocal", "De-esser"), "Podcast": ("vocal", "Voice compressor"), "PodcastDeluxe": ("vocal", "Voice compressor"),
                   "Pop": ("dynamics", "Compressor"), "ADT": ("vocal", "Doubler"), "GuitarConditioner": ("colour", "Tone colour")}
LEAVE = {"p.chiptune", "swh_lookaheadLimiter", "LRConvolve", "LRConvolve2", "LRConvolve3", "Infrasonic", "Recurve", "cmt_am", "swh_waveTerrain", "swh_sc3", "ampegsvtp1", "ampegsvtp2", "ampegsvtp4_1", "ampegsvtp4_2", "ampegsvtp4_3", "ampegsvtp5", "cabsim", "driver"}
FAUST_SECTIONS = [("reverb", "reverb|granular"), ("delay", "delay"), ("dynamics", "compress|limiter|expander"), ("modulation", "phaser|flanger|widener|pitch and level"), ("glitch", "tape stop"),
                  ("lofi", "lo-fi"), ("spectral", "vocoder|pitch shift|resonator"), ("eq", "exciter"), ("distortion", "distortion|fold|clip|saturation"), ("filter", "filter"),
                  ("drums", "drum|percussion"), ("bass", "bass"), ("keys", "organ|fm synth"), ("bells", "bell"), ("plucks", "pluck"), ("lead", "brass|voice"), ("textures", "sound effect")]
LABELS = {"vcf": "VCF", "lfo": "LFO", "hf": "HF", "lf": "LF", "eq": "EQ", "fx": "FX", "lpf": "Low-pass", "hpf": "High-pass", "fb": "Feedback", "fb.": "Feedback", "l/r.cr": "Cross", "l/r.cr.": "Cross", "lrdl.": "L/R delay",
          "st.df": "Stereo", "rnd": "Random", "wet_dry": "Dry/wet", "wet/dry": "Dry/wet", "dry/wet": "Dry/wet", "audio_in": "Input", "input_": "Input", "a. time": "Attack", "r. time": "Release", "thrhold": "Threshold",
          "treshold": "Threshold", "q": "Q", "size_": "Size", "presense": "Presence", "neg.": "Invert", "subtr.": "Subtract", "wah": "Wah", "alien freq": "Speed", "freq": "Frequency", "smpl down": "Sample rate", "bit down": "Bits",
          "pregain": "Pre-gain", "speed (bpm)": "Speed", "bpm": "Speed", "damp": "Damping", "a.time": "Attack", "r.time": "Release", "e.sens": "Sensitivity", "e. sens": "Sensitivity", "hf damp": "HF damping", "gain1": "Gain", "highgain": "High gain"}

def label(text, seen):
    t = re.sub(r"\[[^\]]*\]|\([^)]*\)", "", text).strip(" -:_") or text
    if t.lower() in LABELS: t = LABELS[t.lower()]
    else:
        t = t.replace("_", " ")
        if t.isupper() and len(t) > 3: t = t.capitalize()
        t = " ".join(LABELS.get(w.lower(), w) if w.lower() in ("vcf", "lfo", "hf", "lf", "eq", "fx", "lpf", "hpf") else w for w in t.split())
        t = t[:1].upper() + t[1:]
    t = t[:22].strip()
    seen[t] += 1
    return t if seen[t] == 1 else f"{t} {seen[t]}"

def number(v):
    v = round(float(v), 6)
    return int(v) if v == int(v) else v

# Machines whose first settings do nothing: the knobs to change, from 0 to 1.
STARTS = {"ShortBuss": {"ShortBs": 0.5}, "Highpass2": {"Hipass": 0.3}, "Overdrive": {"Drive": 0.5}, "swh_gate": {"Threshold": 0.6, "Output select": 0.5}, "Point": {"Input Trim": 0.5, "Point": 0.8},
          "swh_sc1": {"Threshold level": 0.3, "Ratio": 0.33, "Makeup gain": 0.25}, "swh_sc4": {"Threshold level": 0.3, "Ratio": 0.16, "Makeup gain": 0.25}, "Swell": {"Thresh": 0.5},
          "fl_tapestop": {"Stop": 0}, "bitdowner": {"Bits": 0.45, "Sample rate": 0.05}}
RELABEL = {("wah_autowah", "Mix"): "Blend"}   # it isn't the clean sound that's mixed in
LEVELS = json.load(open(here / "levels.json")) if (here / "levels.json").exists() else {}

def params(r):
    shown, seen, ids, tuned = [], collections.Counter(), collections.Counter(), {int(i): v for i, v in r.get("set", {}).items()}
    knobs = [k for k in r["knobs"] if k["high"] > k["low"]]
    if r["source"] == "Rakarrack": knobs = [k for k in knobs if k["name"] not in ("File", "User", "#")]
    if r["source"] == "Faust": knobs = [k for k in knobs if k["name"].lower() not in ("on/off", "gate", "freq", "gain")] 
    first = [k for k in knobs if k["i"] in tuned] + [k for k in knobs if k["i"] not in tuned]
    keep = {k["i"] for k in first[:16]}
    for k in knobs:
        if k["i"] not in keep: continue
        name, low, high, unit = k["name"], k["low"], k["high"], k["unit"]
        inside = re.search(r"[\[(]([^\])]*)[\])]", name)
        if not unit and inside:
            u = inside[1].strip().lower()
            unit = {"hz": "Hz", "db": "dB", "ms": "ms", "s": "s", "seconds": "s", "%": "pc", "percent": "pc", "octaves": "oct", "semitones": "st"}.get(u, "")
        value = min(high, max(low, tuned.get(k["i"], k["initial"])))
        log = bool(k["log"]) and low > 0 or unit == "Hz" and low > 0 and high / low > 20
        part = math.log(value / low) / math.log(high / low) if log else (value - low) / (high - low)
        text = label(RELABEL.get((r["key"], name), name), seen)
        part = STARTS.get(r["key"], {}).get(text, part)
        pid = re.sub(r"[^a-z0-9]", "", text.lower()) or f"k{k['i']}"
        ids[pid] += 1
        p = {"i": k["i"], "id": pid if ids[pid] == 1 else f"{pid}{ids[pid]}", "label": text, "def": round(part, 4)}
        if low != 0: p["min"] = number(low)
        if high != 1: p["max"] = number(high)
        if k["choices"]: p["choices"] = k["choices"]; p["step"] = 1
        elif k["step"] >= 1: p["step"] = number(k["step"])
        if log: p["log"] = True
        if unit == "pc": p["unit"] = "percent"
        elif unit: p["unit"] = unit
        elif low == 0 and high == 1 and not k["choices"] and not k["text"]: p["unit"] = "%"
        if k["text"] and not k["choices"]: p["asks"] = True
        shown.append(p)
    placed = {p["i"] for p in shown}
    return shown, [[i, number(v)] for i, v in sorted(tuned.items()) if i not in placed]

def level(r, plays):
    if plays:
        gain = 0.5 / max(1e-6, r["playsPeak"])
        most = 30
    else:
        gain = min(same["rms"] / max(1e-6, r["rms"]), 1.4 * same["peak"] / max(1e-6, r["peak"]))
        most = 9
    db = max(-60, min(most, 20 * math.log10(gain)))
    return round(db, 1) if abs(db) > 1 else 0

def colour(key, section):
    spin = zlib.crc32(key.encode())
    hue, saturation, value = (spin % 360) / 360, 0.35 + (spin >> 9) % 40 / 100, 0.42 + (spin >> 17) % 38 / 100
    if section == "amp": saturation, value = saturation * 0.4, 0.16 + (spin >> 17) % 22 / 100
    return "%02x%02x%02x" % tuple(int(255 * c) for c in colorsys.hsv_to_rgb(hue, saturation, value))

machines, used = [], collections.Counter()
taken = set(json.load(open(sys.argv[3]))) if len(sys.argv) > 3 else set()      # names and ids Root has already
for (source, key), r in good.items():
    if key in LEAVE: continue
    plays = bool(choose.plays(r))
    surface = ""
    if source == "Faust":
        m = faust[key]
        module, name, category, blurb, surface = m["module"], m["name"], m["category"], m["blurb"], m.get("surface", "")
        section = m.get("section") or next((s for s, words in FAUST_SECTIONS if re.search(words, category, re.I)), "lab")
        if module == "stomp" and "section" not in m:
            section = "strings" if surface == "strings" else "winds"
            for s, words in (("guitar", "guitar|string$"), ("bass", "bass"), ("percussion", "drum|percuss|mallet|bar|bell|marimba|bowl|chime|glass"), ("keys", "piano|harpsi|organ")):
                if re.search(words, category + " " + name, re.I): section = s
    elif source == "Airwindows":
        m = airwindows[key]
        section, category = AIRWINDOWS_KIND.get(key) or AIRWINDOWS[m["category"]]
        module = "stomp" if section == "amp" else "kiln"
        name = AIRWINDOWS_NAMES.get(key, key)
        blurb = AIRWINDOWS_WORDS.get(key) or re.sub(r"^" + re.escape(key) + r"('s)? (is|are|does|will|has) ", "", m["what"].strip())
        blurb = re.sub(r"^(a|an|the) (?=[a-z])", lambda a: a[0].capitalize(), blurb)
        blurb = blurb[:1].upper() + blurb[1:]
        blurb = blurb.rstrip(" .") + "." if blurb[-1:] not in "!?" else blurb
    else:
        if (source, key) not in names: print("no name:", source, key); continue
        name, section, category, blurb = names[source, key]
        module = "stomp" if source in ("Guitarix", "Rakarrack") else "kiln"
    assert section in SECTIONS[module], (key, module, section)
    shown, fixed = params(r)
    base = name
    if name.lower() in taken: name = base + " II"
    taken.add(name.lower())
    id = module + "." + re.sub(r"[^a-z0-9]", "", {"Airwindows": "aw", "Faust": "", "Guitarix": "gx", "Ladspa": "la", "Mda": "mda", "Modules": "mod", "Rakarrack": "rk"}[source] + key.lower())
    used[id] += 1
    if used[id] > 1 or id in taken: id += "x"
    taken.add(id)
    m = {"id": id, "name": name, "section": SECTIONS[module][section], "category": category, "blurb": blurb, "source": source, "key": key}
    if plays:
        m["plays"] = True
        octave = {"drums": 3, "bass": 3, "percussion": 3, "bells": 5}.get(section, 4)
        if octave != 4: m["octave"] = octave
    if module == "stomp":
        if plays: m["surface"] = {"guitar": "strings", "bass": "bass", "percussion": "pads", "keys": "keys", "winds": "keys"}.get(section, surface or "strings")
        else: m["look"] = "amp" if section == "amp" else "pedal"
        m["colour"] = colour(key, section)
    db = round((0 if key in STARTS else level(r, plays)) + LEVELS.get(id, 0), 1)
    if db: m["level"] = db
    if fixed: m["fixed"] = fixed
    m["params"] = shown
    machines.append(m)

order = {t: i for module in SECTIONS.values() for i, t in enumerate(module.values())}
machines.sort(key=lambda m: (m["id"].split(".")[0], order[m["section"]], m["name"].lower()))
with open(here.parents[1] / "assets/data/more-machines.json", "w") as f:
    f.write("[\n" + ",\n".join(json.dumps(m, ensure_ascii=False, separators=(",", ":")) for m in machines) + "\n]\n")
print(collections.Counter(m["id"].split(".")[0] for m in machines), collections.Counter((m["id"].split(".")[0], m["section"]) for m in machines))
twice = [n for n, c in collections.Counter(m["name"].lower() for m in machines).items() if c > 1]
print("same name:", twice, "II:", [m["name"] for m in machines if m["name"].endswith(" II")])
