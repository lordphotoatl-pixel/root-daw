#!/usr/bin/env python3
"""Copies Paul Kellett's mda plugins into third_party/mda: python3 tools/more/import_mda.py <mda-lv2>"""
import pathlib, re, shutil, sys

src = pathlib.Path(sys.argv[1])
out = pathlib.Path(__file__).resolve().parents[2] / "third_party/mda"
shutil.rmtree(out / "src", ignore_errors=True)
(out / "src").mkdir(parents=True)
for f in out.glob("mda_*.cpp"):
    f.unlink()
names = []
for cpp in sorted((src / "src").glob("mda*.cpp")):
    name = cpp.stem[3:]
    if name in ("Splitter", "TestTone", "Looplex", "VocInput", "Dither"):   # tools, not sounds
        continue
    names.append(name)
    for f in (cpp, cpp.with_suffix(".h"), cpp.with_name(cpp.stem + "Data.h")):
        if f.exists():
            (out / "src" / f.name).write_text(re.sub(r'#include [<"]lv2/.*', "", f.read_text(errors="replace")))
    (out / f"mda_{name}.cpp").write_text(f'''#include "mda.h"
namespace mda_{name}
{{
#include "src/mda{name}.cpp"
}}
AudioEffectX* makeMda{name}()    {{ return new mda_{name}::mda{name} (nullptr); }}
''')
(out / "list.inc").write_text("".join(f"MDA ({n})\n" for n in names))
shutil.copy(src / "LICENSES/GPL-2.0-or-later.txt", out / "COPYING")
print(len(names))
