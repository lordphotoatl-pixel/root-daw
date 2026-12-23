#!/usr/bin/env python3
"""Copies Rakarrack's effects into third_party/rakarrack, and reads the names and ranges of their knobs from its window.

    python3 tools/more/import_rakarrack.py <rakarrack/src>
"""
import pathlib, re, shutil, sys

src = pathlib.Path(sys.argv[1])
out = pathlib.Path(__file__).resolve().parents[2] / "third_party/rakarrack"
shutil.rmtree(out / "src", ignore_errors=True)
(out / "src").mkdir(parents=True)

# Object in the original, class, file, number of presets of its own
EFFECTS = [("Chorus", "Chorus"), ("Flanger", "Chorus"), ("Rev", "Reverb"), ("Echo", "Echo"), ("Phaser", "Phaser"), ("APhaser", "Analog_Phaser"),
           ("Distorsion", "Distorsion"), ("Overdrive", "Distorsion"), ("EQ1", "EQ"), ("Compressor", "Compressor"), ("WhaWha", "DynamicFilter"),
           ("Alienwah", "Alienwah"), ("Pan", "Pan"), ("MusDelay", "MusicDelay"), ("Gate", "Gate"), ("NewDist", "NewDist"), ("Valve", "Valve"),
           ("DFlange", "Dflange"), ("Ring", "Ring"), ("Exciter", "Exciter"), ("MBDist", "MBDist"), ("Arpie", "Arpie"), ("Expander", "Expander"),
           ("Shuffle", "Shuffle"), ("Synthfilter", "Synthfilter"), ("MBVvol", "MBVvol"), ("RyanWah", "RyanWah"), ("RBEcho", "RBEcho"),
           ("CoilCrafter", "CoilCrafter"), ("ShelfBoost", "ShelfBoost"), ("Sustainer", "Sustainer"), ("StompBox", "StompBox"), ("Echotron", "Echotron"),
           ("CompBand", "CompBand"), ("Opticaltrem", "Opticaltrem"), ("Vibe", "Vibe")]
FILES = ["APhaser", "Alienwah", "AnalogFilter", "Arpie", "Chorus", "CoilCrafter", "CompBand", "Compressor", "Distorsion", "Dual_Flange", "DynamicFilter",
         "EQ", "Echo", "Echotron", "EffectLFO", "Exciter", "Expander", "Filter", "FilterParams", "FormantFilter", "Gate", "HarmonicEnhancer", "MBDist",
         "MBVvol", "MusicDelay", "NewDist", "Opticaltrem", "Pan", "Phaser", "RBEcho", "RBFilter", "Reverb", "Ring", "RyanWah", "SVFilter", "ShelfBoost",
         "Shuffle", "StompBox", "Sustainer", "Synthfilter", "Valve", "Vibe", "Waveshaper", "Resample", "delayline"]
for name in FILES:  # Resample is replaced by rakarrack.cpp's, which needs no other library
    for ext in (".C", ".h"):
        f = src / (name + ext)
        if f.exists() and not (name == "Resample" and ext == ".C"):
            code = f.read_text(errors="replace")
            code = re.sub(r"#include <(samplerate|alsa/asoundlib|jack/\w+)\.h>\n|#include \"FPreset.h\"\n", "", code)
            code = code.replace('#include "global.h"', '#include "../global.h"')
            if ext == ".C":
                code = '#include "../all.h"\n' + code
            if name == "Resample":
                code = re.sub(r"SRC_\w+ \*?\w+;", "", code).replace("private:", "private:\nfloat line[64];")
            (out / "src" / (name + (".cpp" if ext == ".C" else ".h"))).write_text(code)
(out / "src/Filter_.h").write_text((src / "Filter_.h").read_text().replace('"global.h"', '"../global.h"'))
shutil.copy(src.parent / "COPYING", out / "COPYING")
text = (src / "global.h").read_text(errors="replace")
defines = "\n".join(l for l in text.splitlines() if l.startswith("#define") and "DXEMU_H" not in l)
(out / "src/constants.h").write_text("#pragma once\n" + defines + "\n")

gui = (src / "rakarrack.cxx").read_text(errors="replace")
sliders = {}
for m in re.finditer(r"\{ (\w+) = new (SliderW|Fl_Check_Button|Fl_Choice|Fl_Light_Button|Fl_Counter|Fl_Button)\([^\"]*?(?:\"([^\"]*)\")?\);(.*?)\n      \} //", gui, re.S):
    name, kind, label, body = m.groups()
    number = lambda what, other: float((re.search(what + r"\(([-\d.]+)\)", body) or [0, other])[1])
    sliders[name] = (kind, label or "", number("minimum", 0), number("maximum", 1), number("step", 1))
lines = []
for obj, cls in EFFECTS:
    knobs = []
    seen = set()
    for m in re.finditer(r"void RKRGUI::cb_(\w+)_i\((\w+)\* o, void\*[^)]*\) \{(.*?)\n\}\n(?=void RKRGUI|Fl_Menu)", gui, re.S):
        name, _, body = m.groups()
        call = re.search(rf"efx_{obj}->(?:changepar|\w+_Change) ?\((\d+),\s*(.*?)\);", body)
        if name not in sliders or not call or int(call[1]) in seen:
            continue
        kind, label, low, high, step = sliders[name]
        expr = call[2]
        shift = re.search(r"o->value\(\)\s*([+-]\s*\d+)|\+\s*(\d+)\)?$", expr)
        add = int((shift[1] or shift[2]).replace(" ", "")) if shift else 0
        choices = ""
        if kind == "Fl_Choice":
            menu = re.search(rf"menu_{name}\[\] = \{{(.*?)\n\}};", gui, re.S)
            items = re.findall(r'^ *\{"([^"]*)"', menu[1], re.M) if menu else []
            if len(items) < 2:
                continue
            low, high, step, choices = 0, len(items) - 1, 1, "|".join(items)
        elif kind != "SliderW" and kind != "Fl_Counter":
            low, high, step, choices = 0, 1, 1, "Off|On"
        seen.add(int(call[1]))
        knobs.append(f'{{ {call[1]}, "{label or name.split("_")[-1]}", {low:g}, {high:g}, {add}, "{choices}" }}')
    lines.append(f"RAKARRACK ({obj}, {cls}, ({', '.join(knobs)}))")
    print(obj, len(knobs), end="; ")
(out / "list.inc").write_text("\n".join(lines) + "\n")
first = ["EffectLFO", "Filter_", "AnalogFilter", "SVFilter", "FilterParams", "FormantFilter", "Filter", "RBFilter", "Resample", "Waveshaper", "Compressor", "HarmonicEnhancer", "delayline"]
rest = [n for n in FILES if n not in first]
(out / "all.h").write_text('#pragma once\n#include "global.h"\n' + "".join(f'#include "src/{n}.h"\n' for n in first + rest if (out / "src" / (n + ".h")).exists()))
