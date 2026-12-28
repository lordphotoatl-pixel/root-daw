#!/usr/bin/env python3
"""Evens out how loud the machines are, from what Root's own tests heard.

ROOT_REPORT=1 RootTests instruments > a; ROOT_REPORT=1 RootTests "every effect" > b
tools/more/levels.py a b     adds what's missing to tools/more/levels.json; run catalogue.py again afterwards
"""
import json, math, pathlib, re, sys
here = pathlib.Path(__file__).parent
where = here / "levels.json"
levels = json.load(open(where)) if where.exists() else {}
ours = {m["id"]: m for m in json.load(open(here.parents[1] / "assets/data/more-machines.json"))}
changed = 0
for path in sys.argv[1:]:
    for line in open(path, errors="replace"):
        found = re.match(r"REPORT (\S+) (-?[\d.]+) (-?[\d.]+)(?: peak ([\d.]+))?", line)
        if not found or found[1] not in ours: continue
        id, level = found[1], float(found[2])
        if ours[id].get("plays"):
            if not found[4]: continue
            change = -17.5 - level
            if -20.5 < level < -14.5: continue
            peak = float(found[4])
            change = min(change, 20 * math.log10(1.7 / max(peak, 0.001)))
        else:
            peak = float(found[3])
            if -5 < level < 2.5: continue
            change = -0.5 - level
            if change > 0: change = max(0, min(change, 20 * math.log10(1.0 / max(peak, 0.001))))
        if abs(change) < 1 or level < -80: continue
        levels[id] = round(levels.get(id, 0) + change, 1)
        changed += 1
json.dump(levels, open(where, "w"), indent=0, sort_keys=True)
print(changed, "changed,", len(levels), "in all")
