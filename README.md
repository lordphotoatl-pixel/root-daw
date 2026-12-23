# Root

A desktop digital audio workstation for Windows, in C++20 and [JUCE](https://juce.com).

Root is the recording stage: timeline, recording, mixer, projects and export. Three modules dock into it: **Kiln** (instruments and effects, built), **Echo** (vocals) and **Stomp** (guitar, amps and pedals), which come next.

[GUIDE.txt](GUIDE.txt) explains how to use the app and ships with it.

## Build

```
cmake -B build -A x64
cmake --build build --config Release
```

CMake downloads JUCE 8.0.15. To use your own copy, add `-DROOT_JUCE_DIR=<path>`. The **Build** workflow on GitHub Actions builds the Windows app, runs the tests and checks that the app starts. It runs on pull requests. Run it by hand with a version such as `v0.1.0` to publish a release too.

## How it fits together

| Part | Job |
|---|---|
| `src/engine/Project` | The song as plain data. Editing rules, and the `.root` JSON format. |
| `src/engine/Session` | The open project: undo, importing, recording, saving. Runs on the message thread. |
| `src/engine/Engine` | The audio callback: transport, metronome, recording, playback. |
| `src/engine/MixRenderer` | Mixes tracks to stereo. Shared by playback and export, so both sound the same. |
| `src/devices` | Every machine: `Device` runs one safely, `KilnMachines` builds Kiln's effects, `Instruments` and `WestFold` its synths, `NoteMachines` its arpeggiators and chord tools. |
| `assets/data` | Kiln's machines as data: which building blocks, which knobs, which defaults. |
| `src/ui` | The window. |

A track has one chain of machines. Notes come in at the top, from clips or a keyboard. Note machines rewrite them, instruments turn them into sound, and effects process the sound. The chain runs before the fader, and recordings are always dry.

The audio thread never locks, allocates or touches files. `Session` builds an immutable `RenderState` after every edit and hands it over through an atomic pointer; old states come back through a FIFO and are deleted on the message thread. Faders and switches are atomics that the audio thread reads directly.

## Limits to know about

- Audio is decoded into memory instead of streamed from disk. A stereo minute at 48 kHz takes about 23 MB.
- Looping is off while recording.
- Changing tempo moves note clips with the grid. Recorded audio stays where it is, in seconds.
- Recording notes over a note clip replaces that stretch of it, as recording audio does.

## Licences

JUCE is available under the AGPLv3 or a commercial licence, and the bundled ASIO headers carry Steinberg's own terms. Settle both before distributing Root. The Barlow font is under the [SIL Open Font License](assets/fonts/OFL.txt).
