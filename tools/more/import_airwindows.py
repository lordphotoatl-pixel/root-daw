#!/usr/bin/env python3
"""Copies Airwindows (MIT) out of a checkout of baconpaul/airwin2rack into third_party/airwindows.

Only the single-precision code is kept, and 16 machines share each file to compile, so it builds quickly.
Usage: import_airwindows.py <airwin2rack checkout>"""
import json, pathlib, re, shutil, sys

source = pathlib.Path(sys.argv[1])
root = pathlib.Path(__file__).resolve().parents[2]
out = root / 'third_party/airwindows'
shutil.rmtree(out, ignore_errors=True)
(out / 'fx').mkdir(parents=True)

table = (source / 'src/ModuleAdd.h').read_text()
found = re.findall(r'registerAirwindow\(\{\s*"([^"]+)",\s*"([^"]+)",\s*(-?\d+),\s*(\w+),\s*"((?:[^"\\]|\\.)*)"', table)
shutil.copy(source / 'LICENSE.md', out / 'LICENSE-consolidated.md')
for name in ('airwin_consolidated_base.h', 'airwin_consolidated_base.cpp'):
    shutil.copy(source / 'src' / name, out / name)


def without_doubles(text, name):
    at = text.find(f'void {name}::processDoubleReplacing')
    if at < 0:
        raise SystemExit(f'no double version in {name}')
    depth, i = 0, text.index('{', at)
    start = i
    clean = re.sub(r'//[^\n]*|/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m[0]), text, flags=re.S)   # braces in comments don't count
    while True:
        depth += {'{': 1, '}': -1}.get(clean[i], 0)
        i += 1
        if depth == 0:
            break
    return text[:start] + '{}' + text[i:]


names = []
listing = []
for name, category, _, _, what in found:
    base = source / 'src/autogen_airwin' / name
    try:
        proc = without_doubles((base.parent / f'{name}Proc.cpp').read_text(errors='replace'), name)
    except SystemExit as e:
        print(e)
        continue
    (out / 'fx' / f'{name}Proc.cpp').write_text(proc)
    (out / 'fx' / f'{name}.cpp').write_text((base.parent / f'{name}.cpp').read_text(errors='replace'))
    header = (base.parent / f'{name}.h').read_text(errors='replace').replace('\r', '')
    header = re.sub(r'#endif\s*\}[^\n]*\s*$', '}\n#endif\n', header)   # the namespace has to close inside the include guard
    (out / 'fx' / f'{name}.h').write_text(header)
    names.append(name)
    listing.append({'key': name, 'category': category, 'what': what.replace('\\"', '"')})

for part in range(0, len(names), 16):
    lines = [f'#include "fx/{n}{s}.cpp"' for n in names[part:part + 16] for s in ('', 'Proc')]
    (out / f'all{part // 16:02}.cpp').write_text('// Made by tools/more/import_airwindows.py\n#include <cstdlib>\n#include <cstdint>\n#include <algorithm>\n' + '\n'.join(lines) + '\n')
(out / 'list.inc').write_text('// Made by tools/more/import_airwindows.py\n' + '\n'.join(f'AIRWINDOW ({n})' for n in sorted(names)) + '\n')
(out / 'includes.inc').write_text('// Made by tools/more/import_airwindows.py\n' + '\n'.join(f'#include "fx/{n}.h"' for n in names) + '\n')
(root / 'tools/more/airwindows.json').write_text(json.dumps(listing, indent=0))
print(len(names), 'machines')
