#!/usr/bin/env python3
"""Copies pedal and amp circuits out of Guitarix and GxPlugins.lv2 (GPL 2 or later) into third_party/guitarix.

Their windows are left out, and variable-length arrays are given a fixed size so every compiler takes them.
Usage: import_guitarix.py <guitarix/src> <GxPlugins.lv2>"""
import pathlib, re, shutil, sys

gx, more = map(pathlib.Path, sys.argv[1:3])
root = pathlib.Path(__file__).resolve().parents[2]
out = root / 'third_party/guitarix'
for name in ('dsp', 'tables', 'zita'):
    shutil.rmtree(out / name, ignore_errors=True)
    (out / name).mkdir(parents=True)

skip = {'cabinet_impulse_former', 'cabinet_impulse_former_st', 'dcblocker', 'drumseq', 'gx_ampout', 'gx_ampout_ladspa', 'gx_outputlevel', 'gx_outputlevel_ladspa',
        'jconv_post', 'jconv_post_mono', 'low_high_cut', 'preamp_impulse_former', 'preamp_impulse_former_st', 'presence_level', 'vibe_lfo_sine', 'vibe_mono_lfo_sine',
        'gxnoamp', 'gain', 'balance', 'hardlim', 'mbc', 'mbchor', 'fizz_remover'}   # helpers, plain volumes, and more knobs than a machine may have
files = [(p, 'def') for d in ('faust-generated', 'plugins/generated') for p in sorted((gx / d).glob('*.cc')) if p.stem not in skip]
lv2 = 'gx_alembic gx_bigchump gx_chump gx_vibrochump gx_studiopre gx_w20 gxmetal_amp gxmetal_head gxechocat gxtape gxtilttone gxtubedelay gxtubetremelo gxtubevibrato switched_tremolo bmfp mbreverb oc_2 noiser'.split()
files += [(gx / 'LV2/faust-generated' / f'{n}.cc', 'lv2') for n in lv2 if (gx / 'LV2/faust-generated' / f'{n}.cc').exists()]
singles = '''AxisFace bajatubedriver blueamp boobtube bottlerocket clubdrive CreamMachine DOP250 epic epicbooster eternity maestro_fz1b maestro_fz1s guvnor Heathkit hotbox
hyperion KnightFuzz liquiddrive luna MicroAmp plexi quack sd1sim sd2lead saturate shakatube sloopyblue slowgear SunFace sfp supersonic vstb timray foxxtonemachine uvox ultracab
voxbass valvecaster valvecasterbuster vfm driver mbr tremolo voodoo ampegsvtp1 ampegsvtp2 ampegsvtp3 ampegsvtp4_1 ampegsvtp4_2 ampegsvtp4_3 ampegsvtp5 cabsim'''.split()
for n in singles:
    hits = sorted(more.glob(f'*/dsp/{n}.cc'))
    if len(hits) != 1:
        print('missing', n, hits)
    else:
        files.append((hits[0], 'lv2'))


def cut_function(text, start):
    """Removes a function, given where its definition begins."""
    depth, i = 0, text.index('{', start)
    quiet = re.sub(r'"(?:[^"\\]|\\.)*"', lambda m: re.sub(r'[^\n]', ' ', m[0]), text)
    while True:
        depth += {'{': 1, '}': -1}.get(quiet[i], 0)
        i += 1
        if depth == 0:
            return text[:start] + text[i:]


groups, entries, taken = {}, [], set()
for path, kind in files:
    text = path.read_text(errors='replace').replace('\r', '')
    if not re.search(r'class Dsp *: *public', text):
        print('not a machine:', path.name)
        continue
    space = re.findall(r'^namespace (\w+) *\{', text, re.M)
    inner = [s for s in space if s != 'pluginlib'][0]
    includes = re.findall(r'^#include *[<"]([^>"]+)[>"]', text, re.M)
    text = re.sub(r'^#include.*\n', '', text, flags=re.M)
    text = re.sub(r'const char *\* *Dsp::glade_def = "(?:[^"\\]|\\.|\\\n)*";\n', '', text)
    for pattern in (r'^(?:inline )?int Dsp::load_ui_f\(', r'^int Dsp::load_ui_f_static\('):
        if m := re.search(pattern, text, re.M):
            text = cut_function(text, m.start())
    text = text.replace('load_ui = load_ui_f_static;', 'load_ui = 0;')
    text = re.sub(r'FAUSTFLOAT buf\[[^\]]+\];', 'FAUSTFLOAT buf[kGxBuffer];', text)
    text = text.replace('void __rt_func', 'void').replace(' __rt_data', '').replace('void always_inline', 'inline void').replace('always_inline ', 'inline ').replace('always_inline', 'inline')
    text = re.sub(r'\bint32_t\((\w)', r'int(\1', text)
    name = f'gx_{inner}'
    if name.lower() in taken:
        name += '_b'
    taken.add(name.lower())
    knobs = []
    if kind == 'lv2':
        text = re.sub(r'^PluginLV2 \*plugin\(\)', 'PluginLV2 *plugin()', text, flags=re.M)
        for port, note in re.findall(r'case (\w+) *:[^\n]*\n[^;]*; *(?://([^\n]*))?', text):
            numbers = re.findall(r'-?\d+\.?\d*(?:e[+-]?\d+)?', note or '')
            knobs.append((port, numbers))
        listed = '\n'.join(f'\t{p},' for p, _ in knobs)
        text = re.sub(r'(^namespace \w+ *\{\n)', lambda m: m[1] + f'\nenum PortIndex {{\n{listed}\n\tkNumPorts\n}};\n', text, count=1, flags=re.M)
        text = re.sub(r'/\*\s*typedef enum.*?\*/', '', text, flags=re.S)
    # Each machine gets a namespace of its own, so tables with the same names don't meet.
    tables = []
    for include in includes:
        if include in ('math.h', 'string.h', 'gx_faust_support.h', 'gx_plugin.h', 'iostream', 'cmath', 'cstring'):
            continue
        if include.endswith('_table.h'):
            base = path.parent
            hits = [p for p in (base / include, gx / 'gx_head/engine/tabels' / include, gx / 'LV2/DSP/circuit_tables' / include, gx / 'LV2/DSP' / include) if p.exists()] or sorted(gx.rglob(include))
            table = re.sub(r'^#(?:ifndef|define) _\w+_H?_?\w*\s*$|^#endif.*$|^#pragma once', '', hits[0].read_text(errors='replace'), flags=re.M)   # each user gets its own
            (out / 'tables' / include).write_text(table)
            tables.append(f'#include "../tables/{include}"')
        elif include in ('valve.h', 'trany.h', 'clipping.h', 'ts9nonlin.h', 'beat.h', 'gx_resampler.h', 'zita-resampler/resampler.h'):
            pass
        else:
            print('odd include', path.name, include)
    group = 'valve' if 'valve.h' in includes else 'trany' if 'trany.h' in includes else 'clipping' if 'clipping.h' in includes else 'plain' if kind == 'def' else 'lv2'
    if tables:
        group = 'tables' + ('' if kind == 'def' else '2')
    if 'valve.h' in includes and kind == 'lv2':
        group = 'valve2'
    (out / 'dsp' / f'{name}.inc').write_text(f'namespace {name} {{\n' + '\n'.join(tables) + '\n' + text + f'\n}} // {name}\n')
    groups.setdefault(group, []).append((name, includes))
    call = f'{name}::' + ('pluginlib::' if 'pluginlib' in space else '') + f'{inner}::plugin()'
    mono = 'mono_audio = 0' not in text
    low = sum(1 for _ in re.finditer(r'\bsmp\b', text)) > 0
    entries.append((name, kind, call, mono, low, knobs))

for file in sorted((more / 'GxVmk2.lv2/dsp/zita-resampler-1.1.0').rglob('*')):
    if file.is_file():
        text = re.sub(r'<zita-resampler/([^>]+)>', r'"\1"', file.read_text(errors='replace'))
        text = text.replace('#include <pthread.h>', '#include <mutex>').replace('{ pthread_mutex_init (&_mutex, 0); }', '{}').replace('{ pthread_mutex_destroy (&_mutex); }', '{}')
        text = text.replace('pthread_mutex_lock (&_mutex)', '_mutex.lock()').replace('pthread_mutex_unlock (&_mutex)', '_mutex.unlock()').replace('pthread_mutex_t  _mutex', 'std::mutex  _mutex')
        (out / 'zita' / file.name).write_text(text)
(out / 'groups.txt').write_text('\n'.join(f'{g}: {len(m)} ' + ' '.join(n for n, _ in m) for g, m in groups.items()) + '\n')
import json
json.dump({'groups': {g: [n for n, _ in m] for g, m in groups.items()}, 'entries': entries}, open('/tmp/gx.json', 'w'), indent=0)
print({g: len(m) for g, m in groups.items()}, len(entries))

# One file to compile for each family of circuits, so big valve tables are only there once.
for name, source in (('valve.h', gx / 'LV2/DSP/valve.h'), ('trany.h', gx / 'plugins/trany.h'), ('clipping.h', gx / 'LV2/faust/clipping.h'), ('ts9nonlin.h', gx / 'plugins/ts9nonlin.h'), ('beat.h', gx / 'gx_head/engine/beat.h')):
    text = source.read_text(errors='replace')
    for include in re.findall(r'#include "([^"]+)"', text):
        shutil.copy(next(p for p in (source.parent / include, gx / 'LV2/DSP/tube_tables' / include) if p.exists()), out / 'tables' / include)
    (out / 'tables' / name).write_text(text)
for file in (out / 'tables').iterdir():
    text = file.read_text(errors='replace')
    file.write_text(text.replace('__rt_data', '').replace('always_inline', 'inline'))
groups['valve'] += groups.pop('valve2', [])
where = {n: g for g, m in groups.items() for n, _ in m}
for old in out.glob('gx_*.cpp'):
    old.unlink()
for group, members in groups.items():
    lines = ['// Made by tools/more/import_guitarix.py', '#include "gx.h"', 'using std::signbit;', '#undef max', '#undef min',
             '#define max(x, y) (((x) > (y)) ? (x) : (y))', '#define min(x, y) (((x) < (y)) ? (x) : (y))',
             'template <int N> inline float faustpower (float x)    { return std::pow (x, (float) N); }',
             'template <int N> inline double faustpower (double x)  { return std::pow (x, (double) N); }',
             'template <int N> inline int faustpower (int x)        { if constexpr (N <= 0) return 1; else return x * faustpower<N - 1> (x); }',
             *(f'template <class T> inline T mydsp_faustpower{n}_f (T x) {{ return {" * ".join("x" * n)}; }}' for n in range(2, 13))]
    lines += ['namespace {'] + {'valve': ['#include "tables/valve.h"'], 'trany': ['#include "tables/trany.h"'], 'clipping': ['#include "tables/clipping.h"']}.get(group, [])
    if any('beat.h' in i for _, i in members):
        lines.append('#include "tables/beat.h"')
    if any('ts9nonlin.h' in i for _, i in members):
        lines.append('namespace ts9 {\n#include "tables/ts9nonlin.h"\n}\nusing ts9::ts9nonlin;')
    lines += [f'#include "dsp/{n}.inc"' for n, _ in members] + ['}', f'std::vector<GxCircuit> gx_{group}()', '{', '    return {']
    for name, kind, call, mono, resamples, knobs in entries:
        if where[name] != group:
            continue
        make = f'[] () -> {"PluginDef" if kind == "def" else "PluginLV2"}* {{ return {call}; }}'
        ports = ', '.join('{ "%s", %s }' % (p, ', '.join(f'(float) {v}' for v in (n + ['0.5', '0.0', '1.0', '0.01'][len(n):])[:4])) for p, n in knobs)
        lines.append(f'        {{ "{name[3:]}", {make if kind == "def" else "nullptr"}, {make if kind != "def" else "nullptr"}, {str(resamples).lower()}, {{ {ports} }} }},')
    lines += ['    };', '}', '']
    (out / f'gx_{group}.cpp').write_text('\n'.join(lines))
(out / 'groups.inc').write_text('// Made by tools/more/import_guitarix.py\n' + ''.join(f'GX_GROUP ({g})\n' for g in groups))
(out / 'groups.txt').unlink()
