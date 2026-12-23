#!/usr/bin/env python3
"""Copies the LADSPA effects that Root uses into third_party/ladspa.

    python3 tools/more/import_ladspa.py <folder with swh-plugins, tap-plugins, cmt, wah-plugins>

swh-plugins is written in XML, which its own makestub.pl turns into C (needs perl's XML::Parser).
"""
import pathlib, re, shutil, subprocess, sys

src = pathlib.Path(sys.argv[1])
out = pathlib.Path(__file__).resolve().parents[2] / "third_party/ladspa"
for name in ("swh", "tap", "cmt", "wah"):
    shutil.rmtree(out / name, ignore_errors=True)
    (out / name).mkdir(parents=True)

# Need fftw, are only for wiring things up inside a LADSPA host, or work on control signals.
SKIP = {"imp_1199", "mbeq_1197", "pitch_scale_1193", "pitch_scale_1194", "alias_1407", "comb_splitter_1411", "const_1909",
        "debug_1184", "latency_1914", "pointer_cast_1910", "split_1406", "step_muxer_1212", "xfade_1915", "inv_1429", "impulse_1885",
        "sin_cos_1881", "zm1_1428", "amp_1181", "matrix_ms_st_1421", "matrix_st_ms_1420", "surround_encoder_1401", "hilbert_1440", "gong_beater_1439",
        "bode_shifter_cv_1432", "matrix_spatialiser_1422", "lookahead_limiter_const_1906", "freq_tracker_1418", "dc_remove_1207", "vocoder_1337"}

def plain(text):
    """No start-up code that runs by itself: the descriptor sets the plugin up when it's first asked for."""
    text = re.sub(r"(static\s+)?(void\s+)?__attribute__\s*\(\(constructor\)\)\s*(swh_init|tap_init)\s*\(\s*\);[^\n]*", "", text)
    text = re.sub(r"(static\s+)?(void\s+)?__attribute__\s*\(\((?:con|de)structor\)\)\s*(\w+)\s*\(\s*\)", r"static void \3(void)", text)
    text = re.sub(r'#ifndef WIN32\s*#include "config.h"\s*#endif', "", text)
    text = re.sub(r"#ifdef WIN32\n#define _WINDOWS_DLL_EXPORT_.*?#endif", "#define _WINDOWS_DLL_EXPORT_", text, flags=re.S)
    text = re.sub(r"#ifdef WIN32\s*\n\s*if \(bIsFirstTime\).*?#endif", "", text, flags=re.S)
    return re.sub(r"^#line.*\n", "", text, flags=re.M)

# Names that more than one file gives to the world, which was fine when each was a library of its own.
SHARED = ("cleanup_Dynamics connect_port_Dynamics cos_table delete_descriptor dyn_data fractal instantiate_Dynamics mono_descriptor rms_env_new "
          "rms_env_reset run_Dynamics run_adding_Dynamics set_run_adding_gain set_run_adding_gain_Dynamics stereo_descriptor waveguide_nl_new chebpc sample_rate saw_tbl sin_tbl squ_tbl tri_tbl").split()

def with_init(text, name, init):
    text = "".join(f"#define {word} {word}_{name}\n" for word in SHARED if (name.startswith("tap") or "_new" not in word and "_env_" not in word) and re.search(rf"\b{word}\b", text)) + text
    text = re.sub(r"(const\s+LADSPA_Descriptor\s*\*\s*)ladspa_descriptor\s*\(\s*unsigned long (\w+)\s*\)\s*\{",
                  rf"\1{name}(unsigned long \2) {{\n\tstatic int ready = 0;\n\tif (!ready) {{ ready = 1; {init}(); }}\n", text)
    assert name in text, name
    return re.sub(r"(/\*[^\n]*\*/\s*)?(?=const\s+LADSPA_Descriptor\s*\*\s*" + name + ")", f"static void {init}(void);\n", text, count=1)

entries = []
swh = src / "swh-plugins"
for xml in sorted(swh.glob("*.xml")):
    if xml.stem in SKIP:
        continue
    c = subprocess.run(["perl", str(swh / "makestub.pl"), str(xml)], capture_output=True, text=True, check=True, cwd=swh).stdout
    name = "swh_" + xml.stem.rsplit("_", 1)[1]
    (out / "swh" / (xml.stem + ".c")).write_text(with_init(plain(c), name, "swh_init"))
    entries.append(name)
for f in ["ladspa-util.h"]:
    shutil.copy(swh / f, out / "swh" / f)
(out / "swh/config.h").write_text("/* Root sets everything itself. */\n")
for d in ("util", "gsm", "gverb"):
    (out / "swh" / d).mkdir()
    for f in list((swh / d).glob("*.[ch]")):
        if "pitchscale" not in f.name and "test" not in f.name:
            shutil.copy(f, out / "swh" / d / f.name)
shutil.copy(swh / "COPYING", out / "swh/COPYING")

tap = src / "tap-plugins"
for c in sorted(tap.glob("*.c")):
    name = c.stem
    (out / "tap" / c.name).write_text(with_init(plain(c.read_text(errors="replace")), name, "tap_init"))
    entries.append(name)
for f in list(tap.glob("*.h")) + [tap / "COPYING"]:
    if f.name != "ladspa.h":
        shutil.copy(f, out / "tap" / f.name)

cmt = src / "cmt/src"
for f in sorted(cmt.glob("*.cpp")) + sorted(cmt.glob("*.h")):
    text = f.read_text(errors="replace")
    if f.name == "init.cpp":
        text = text.replace("static StartupShutdownHandler g_oStartupShutdownHandler;", "")
        text = re.sub(r"const LADSPA_Descriptor \*\s*ladspa_descriptor\(unsigned long Index\) \{", "extern \"C\" const LADSPA_Descriptor *\ncmt_all(unsigned long Index) {\n  static StartupShutdownHandler handler;", text)
    (out / "cmt" / f.name).write_text(text)
shutil.copytree(cmt / "freeverb", out / "cmt/freeverb")
for extra in ("doc/COPYING", "../doc/COPYING", "../COPYING"):
    if (cmt / extra).exists():
        shutil.copy(cmt / extra, out / "cmt/COPYING"); break
entries.append("cmt_all")

wah = src / "wah-plugins"
for f in ("autowah.cc", "autowah.h", "ladspaplugin.h", "COPYING"):
    shutil.copy(wah / f, out / "wah" / f)
text = (wah / "wahplugins.cc").read_text().replace('*ladspa_descriptor (', '*wah_all (')
(out / "wah/wahplugins.cc").write_text(text)
entries.append("wah_all")

shutil.copy(tap / "ladspa.h", out / "ladspa.h")
(out / "list.inc").write_text("".join(f"LADSPA_FILE ({e})\n" for e in entries))
print(len(entries), "files")
