#!/usr/bin/env python3
"""Copies the sound engines of two open-source synthesizer modules into third_party/plaits_braids.

    python3 tools/more/import_plaits_braids.py <eurorack> <stmlib>
"""
import pathlib, re, shutil, sys

rack, lib = map(pathlib.Path, sys.argv[1:3])
out = pathlib.Path(__file__).resolve().parents[2] / "third_party/plaits_braids"
for d in ("plaits", "braids", "stmlib"):
    shutil.rmtree(out / d, ignore_errors=True)

def copy(root, top, files):
    for f in files:
        to = out / top / f.relative_to(root)
        to.parent.mkdir(parents=True, exist_ok=True)
        text = f.read_text(errors="replace")
        text = re.sub(r"\)\s*__attribute__\(\(always_inline\)\);", ");", text)
        if f.name == "user_data.h":
            text = text.replace("#include \"stmlib/stmlib.h\"", "#include \"stmlib/stmlib.h\"\n#include <cstdio>", 1)
        to.write_text(text)

p = rack / "plaits"
copy(p, "plaits", [f for f in (p / "dsp").rglob("*") if f.suffix in (".h", ".cc")] + [p / n for n in ("resources.h", "resources.cc", "user_data.h")])
b = rack / "braids"
copy(b, "braids", [b / n for n in ("analog_oscillator.h", "analog_oscillator.cc", "digital_oscillator.h", "digital_oscillator.cc", "macro_oscillator.h",
                                   "macro_oscillator.cc", "excitation.h", "svf.h", "parameter_interpolation.h", "resources.h", "resources.cc", "settings.h")])
wanted = ["stmlib.h", "utils/dsp.h", "utils/random.h", "utils/random.cc", "utils/buffer_allocator.h"] + ["dsp/" + n for n in
          ("cosine_oscillator.h", "dsp.h", "filter.h", "hysteresis_quantizer.h", "limiter.h", "parameter_interpolator.h", "polyblep.h", "rsqrt.h", "units.h", "units.cc")]
copy(lib, "stmlib", [lib / n for n in wanted])
