#!/usr/bin/env python3
"""Turns the machines in tools/more/faust/*.def into C++ in src/more/faust, with the Faust compiler (2.70 or later).

    python3 tools/more/build_faust.py <faustlibraries> <faust>       (its libraries, and its source for the examples)

A .def file is a list of machines. Lines that begin with "@" say things about all that follow. Each machine is a line

    # id | Name | Category | what it does

and then Faust code, which starts out knowing everything in prelude.lib. A knob is written {Name start low high unit}, or {Name: One|Two|Three}
for a list. A single line "file: some/example.dsp" takes a whole example instead. Only what changed is compiled again.
"""
import concurrent.futures, hashlib, json, os, pathlib, re, subprocess, sys

here = pathlib.Path(__file__).resolve().parent
libs, faust = sys.argv[1:3]
out = here.parents[1] / "src/more/faust"
cache = pathlib.Path(os.environ.get("FAUST_CACHE", "/tmp/faust-cache"))
cache.mkdir(exist_ok=True)
prelude = (here / "faust/prelude.lib").read_text()

def knob(n, m):
    label, start, low, high, unit = m[1], *map(float, m.group(2, 3, 4)), (m[5] or "").strip()
    log = "[scale:log]" if unit in ("Hz", "s") and low > 0 and high / low >= 8 else ""
    whole = unit == "#"
    step = 1 if whole else (high - low) / 1000
    unit = "" if whole else f"[unit:{unit}]" if unit else ""
    return f'hslider("[{n}]{label}{unit}{log}",{start:g},{low:g},{high:g},{step:g})'

def menu(n, label, choices):
    names = [c.strip() for c in choices.split("|")]
    start = next((i for i, c in enumerate(names) if c.endswith("*")), 0)
    names = [c.rstrip("*") for c in names]
    return f'nentry("[{n}]{label}[style:menu{{' + ";".join(f"'{c}':{i}" for i, c in enumerate(names)) + f'}}]",{start},0,{len(names) - 1},1)'

def knobs(code):
    """Writes out the knobs. {Name ...} again, or just {Name}, is the same knob."""
    seen = {}
    code = re.sub(r"\bout\((-?[\d.]+)\)", r"*(lin({Volume 0 -30 12 dB}+(\1)))", code)      # a pedal's last knob
    def one(k):
        label = k[1] or k[6] or k[8]
        if label not in seen:
            assert not k[8], f"no knob called {label}"
            seen[label] = knob(len(seen) + 1, k) if k[1] else menu(len(seen) + 1, k[6], k[7])
        return seen[label]
    name = r"([A-Z][\w /+'-]*?)"
    return re.sub(r"\{" + name + r" (-?[\d.]+) (-?[\d.]+) (-?[\d.]+)( [^\s{}]+)?\}|\{" + name + r": ([^{}]*\|[^{}]*)\}|\{" + name + r"\}", one, code)

TAKES = {"two": 1, "ped": 1, "wide": 1, "mix": 2, "mix2": 2, "echo": 3}

def whole(code):
    """In Faust a comma puts things side by side and also parts arguments. The last argument of these gets the rest, commas and all."""
    at = 0
    while m := re.compile(r"\b(two|ped|wide|mix2?|echo)\(").search(code, at):
        at = m.end()
        depth, commas, start, i = 1, 0, m.end(), m.end()
        while depth:
            c = code[i]
            depth += (c in "([") - (c in ")]")
            if c == "," and depth == 1:
                commas += 1
                if commas < TAKES[m[1]]:
                    start = i + 1
            i += 1
        if commas >= TAKES[m[1]] - 1:
            part = "(" + code[start:i - 1] + ")"
            code = code[:start] + f"({part} : si.bus({2 if m[1] in ('mix2', 'wide') else 1}))" + code[i - 1:]
    return code

machines = []
for path in sorted((here / "faust").glob("*.def")):
    common = {}
    for block in re.split(r"^(?=[#@])", path.read_text(), flags=re.M):
        if block.startswith("@"):
            key, _, value = block[1:].strip().partition(" ")
            common[key] = value.strip()
        elif block.startswith("#"):
            head, _, code = block[1:].partition("\n")
            parts = [p.strip() for p in head.split("|")]
            assert len(parts) == 4, head
            machines.append(dict(common, id=parts[0], name=parts[1], category=parts[2], blurb=parts[3], code=code.strip()))
ids = [m["id"] for m in machines]
twice = {i for i in ids if ids.count(i) > 1}
assert not twice, f"twice: {twice}"

def build(m):
    try:
        return compile(m)
    except IndexError:
        return m["id"], None, "a bracket is missing"
    except subprocess.TimeoutExpired:
        return m["id"], None, "took too long"
    except AssertionError as e:
        return m["id"], None, str(e)

def compile(m):
    cls = "F" + re.sub(r"\W", "_", m["id"])
    if m["code"].startswith("file:"):
        source = pathlib.Path(faust) / m["code"][5:].strip()
        code, folder = source.read_text(errors="replace"), str(source.parent)
    else:
        code = knobs(m["code"])
        code, folder = prelude + "\n" + whole(code) + "\n", "."
    kept = cache / (hashlib.sha1((code + cls + folder).encode()).hexdigest() + ".cpp")
    if not kept.exists():
        r = subprocess.run(["faust", "-lang", "cpp", "-single", "-cn", cls, "-scn", "dsp", "-I", folder, "-I", libs, "-I", str(pathlib.Path(faust) / "examples/physicalModeling/faust-stk"),
                            "/dev/stdin"], input=code, capture_output=True, text=True, timeout=40)
        if r.returncode:
            return m["id"], None, r.stderr.strip()[-400:]
        text = r.stdout
        text = re.sub(r"/\* -+.*?-+ \*/", "", text, flags=re.S)
        text = re.sub(r'#include [<"](?!math|cmath|algorithm|cstdint).*\n', "", text)
        text = re.sub(r"\tvoid metadata\(Meta\* m\) \{.*?\n\t\}\n", "", text, flags=re.S)
        text = re.sub(r"^\s*(#(ifndef|define|undef|endif|if|else|include).*(FAUST|__|RESTRICT|_WIN32|math|algorithm|cstdint).*|#(endif|else).*|using namespace std;)$", "", text, flags=re.M)
        text = re.sub(r"\n\s*\n+", "\n", text)
        licences = sorted(set(re.findall(r'm->declare\("[^"]*licen[sc]e", "([^"]*)"', r.stdout)))
        kept.write_text(f"// {json.dumps(licences)}\n" + text)
    return m["id"], kept.read_text(), ""

only = set(sys.argv[3:])  # some machines to try, without writing anything
bad = 0
done = {}
with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
    for i, text, error in pool.map(build, [m for m in machines if not only or m["id"] in only]):
        if text is None:
            bad += 1
            print("==", i, error)
        done[i] = text
print(len(done) - bad, "of", len(done))
if only:
    sys.exit()
stk = out / "stk"      # tables that some of the examples need
stk.mkdir(exist_ok=True)
for name in ("instrument", "bass", "harpsichord", "modalBar", "piano"):
    text = (pathlib.Path(faust) / f"examples/physicalModeling/faust-stk/{name}.h").read_text(errors="replace")
    text = re.sub(r"#(ifndef|define) +_*(LOOKUP_TABLE_H|INSTRUMENT_H|MODALBAR_H)_*.*\n", "", text, flags=re.I)
    if "#ifdef" not in text and "#ifndef" not in text and "#if" not in text:
        text = re.sub(r"^#endif.*$", "", text, flags=re.M)
    (stk / f"{name}.h").write_text("// From the Faust examples, STK-4.3 licence.\n#pragma once\n#include <cmath>\n#include <cstdio>\n#include <cstdlib>\n"
                                    + ("" if name == "instrument" else '#include "instrument.h"\n') + f"namespace stk_{name}\n{{\nnamespace\n{{\n"
                                    + ("" if name == "instrument" else "using namespace stk_instrument;\n") + re.sub(r"#include.*\n", "", text) + "\n}\n}\n")
for f in out.glob("faust*.cpp"):
    f.unlink()
good = [m for m in machines if done[m["id"]]]
for m in good:
    if m["code"].startswith("file:"):
        m["needs"] = " ".join("/" + n for n in re.findall(r"<(\w+\.h)>", (pathlib.Path(faust) / m["code"][5:].strip()).read_text(errors="replace")))
PER = 24
HEAD = '// Made by tools/more/build_faust.py. Change the .def files instead.\n#include "faust.h"\n#include "stk/bass.h"\n#include "stk/harpsichord.h"\n#include "stk/modalBar.h"\n#include "stk/piano.h"\n#define RESTRICT\n'
for n in range(0, len(good), PER):
    body = HEAD
    for m in good[n:n + PER]:
        cls = "F" + re.sub(r"\W", "_", m["id"])
        text = done[m["id"]].split("\n", 1)[1]
        uses = [n for n in ("bass", "harpsichord", "modalBar", "piano") if f"/{n}.h" in (m.get("needs") or "")]
        if uses:
            text = f"namespace in{cls}\n{{\n" + "".join(f"using namespace stk_{n};\n" for n in uses) + text + "}\n"
        body += text + f"dsp* make{cls}()    {{ return new {'in' + cls + '::' if uses else ''}{cls}(); }}\n"
    (out / f"faust{n // PER:02}.cpp").write_text(re.sub(r"\b(?:std::)?exp10(f?)\(", r"std::pow(10.0\1, ", body.replace("__restrict__", "")))
(out / "faust_list.cpp").write_text('// Made by tools/more/build_faust.py.\n#include "faust.h"\n' + "".join(f'dsp* makeF{re.sub(chr(92) + "W", "_", m["id"])}();\n' for m in good)
    + "const FaustEntry kFaustEntries[] {\n" + "".join(f'    {{ "{m["id"]}", makeF{re.sub(chr(92) + "W", "_", m["id"])} }},\n' for m in good) + f"}};\nconst int kNumFaustEntries = {len(good)};\n")
for m in good:
    m["licences"] = json.loads(done[m["id"]].split("\n", 1)[0][3:])
    m.pop("code")
    m.pop("needs", None)
(here / "faust.json").write_text("[\n" + ",\n".join(json.dumps(m) for m in good) + "\n]\n")
