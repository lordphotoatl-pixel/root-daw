# Machines from open-source projects

Root's own code is in `src`. This folder holds sound code from other open-source projects, as they wrote it, apart from what the scripts in `tools/more` change to make it compile everywhere (each script says what). Changes made by hand since are marked with "Root:" in the code.

Every one of them allows being part of an AGPLv3 program that's given away with its source. Code under "GPL 2 or later" is used here under version 3. Code under GPL 2 **only** can't be combined with Root, which is why Rakarrack, for one, isn't here.

| Folder | What | From | Licence |
| --- | --- | --- | --- |
| `airwindows` | Airwindows by Chris Johnson, as collected in airwin2rack by Paul Walker | github.com/baconpaul/airwin2rack, 3117e4ac | MIT |
| `guitarix` | Guitarix 0.46.0 and GxPlugins.lv2, by Hermann Meyer, Andreas Degert and others | guitarix.org; github.com/brummer10/GxPlugins.lv2, 19df03e | GPL 2 or later |
| `guitarix/zita` | zita-resampler by Fons Adriaensen | with Guitarix | GPL 3 or later |
| `ladspa/swh` | Steve Harris's LADSPA plugins 0.4.17 | plugin.org.uk | GPL ("copyright: GPL", no version named) |
| `ladspa/tap` | TAP plugins 1.0.0 by Tom Szilagyi | tap-plugins.sf.net | GPL 2 or later |
| `ladspa/cmt` | Computer Music Toolkit 1.18 by Richard Furse and others | ladspa.org | GPL 2 or later |
| `ladspa/wah` | Autowah 0.1.0 by Fons Adriaensen | kokkinizita.linuxaudio.org | GPL 2 or later |
| `mda` | mda plugins by Paul Kellett, LV2 port 1.2.10 by David Robillard | drobilla.net | GPL 2 or later, or MIT |
| `plaits_braids` | Sound code of two synthesizer modules, by Emilie Gillet, with her stmlib | github.com/pichenettes/eurorack, f4cfa76; stmlib, d18def8 | MIT |
| `../src/more/faust` | C++ written by the Faust compiler 2.70.3 from `tools/more/faust/*.def`. The definitions in `found_*.def` use whole instruments and effects of the Faust libraries; the others are Root's own, built from the libraries' basic parts | github.com/grame-cncm/faustlibraries, 7ea02eb | each function its own: MIT, STK-4.3, LGPL with an exception for compiled code, BSD, GPL 3 or AGPL 3 |

`zeroed.h` is Root's own.

The machines have names of their own in Root. Circuits modelled on real pedals and amplifiers don't use the names of the companies that made those, and no commercial plugin, sample or picture was used.

`LICENCES.txt` has the licence texts that have to travel with the app. The GPL's is in each folder that uses it; Root itself is under the AGPL, version 3 (`LICENSE`).

## Fixes made by hand (2026-12-24)

Mistakes in the originals, found by running every machine with AddressSanitizer and with memory filled with junk. Most are marked `Root:` in the code. **The import scripts don't know about them, so check `git diff` after running one again.**

- cmt: `delay.cpp` (one port too few), `lofi.cpp` (no new memory on the audio thread), `organ.cpp`, `cmt.h`
- swh: `ringmod_1188.c` and `hermes_filter_1200.c` (sample rate and tables shared by all copies), `chebstortion_1430.c`, `sifter_1210.c`, `util/waveguide_nl.h`, `util/blo.c`, `util/blo.h`
- tap: `tap_utils.h`, `tap_reflector.c`
- mda: `mdaRePsycho.cpp`, `mdaPiano.cpp`, and every buffer starts empty
- guitarix: table lookups that survive a value that isn't a number; arrays of a fixed size
- plaits_braids: `wavetable_engine.cc`, `lpc_speech_synth_*`, `dx_units.*`, `digital_oscillator.cc`, `macro_oscillator.h`, `stmlib/dsp/dsp.h`
- Faust's STK headers: `src/more/faust/stk/instrument.h`

## Adding or changing machines

1. `tools/more/import_*.py` copies a project in. `tools/more/build_faust.py` compiles the Faust definitions.
2. Configure with `-DROOT_BUILD_TOOLS=ON` and build `MoreTool`. `tools/more/measure.sh` listens to every machine.
3. `tools/more/catalogue.py` drops broken, silent and duplicate ones and writes `assets/data/more-machines.json`, which is all Root reads.
4. `ROOT_REPORT=1 RootTests "every effect"` and `RootTests instruments` check them. `tools/more/levels.py` evens out their loudness from those reports.
