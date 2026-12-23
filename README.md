# Root, by Dark Tools

A desktop digital audio workstation for Windows, in C++20 and [JUCE](https://juce.com).

Root is the recording stage: timeline, recording, mixer, projects and export. Three modules dock into it: **Kiln** (instruments and effects), **Echo** (vocals: tuning, takes, harmonies and space) and **Stomp** (pedals, amps and played instruments).

[GUIDE.txt](GUIDE.txt) explains how to use the app and ships with it.

## Build

```
cmake -B build -A x64
cmake --build build --config Release
```

CMake downloads JUCE 8.0.15. To use your own copy, add `-DROOT_JUCE_DIR=<path>`. The **Build** workflow on GitHub Actions builds the Windows app, runs the tests and checks that the app starts. It also makes the installer from `installer/Root.iss`, installs it, opens a song with it and removes it again. It runs on pull requests. Run it by hand with a version such as `v0.1.0` to publish a release too.

## How it fits together

| Part | Job |
|---|---|
| `src/engine/Project` | The song as plain data. Editing rules, and the `.root` JSON format. |
| `src/engine/Session` | The open project: undo, importing, recording, saving. Runs on the message thread. |
| `src/engine/Engine` | The audio callback: transport, metronome, recording, playback. |
| `src/engine/MixRenderer` | Mixes tracks to stereo. Shared by playback and export, so both sound the same. |
| `src/devices` | Every machine: `Device` runs one safely, `KilnMachines` builds Kiln's effects, `Instruments` and `WestFold` its synths, `NoteMachines` its arpeggiators and chord tools, `EchoMachines` the vocal devices, `StompPedals` and `StompInstruments` the rest. `Tubes.h` holds the amp parts: oversampling, tone stack, cabinet. |
| `src/engine/Automation.h` | Lines of points that move a fader, pan or knob along the song. |
| `src/engine/Export`, `Loudness` | Files out: the mix or each track, at a chosen loudness (ITU-R BS.1770). |
| `src/engine/Presets` | Saved settings and chains, and the chains that come with Root. |
| `src/devices/Plugins` | Other companies' VST3 plugins: finding them, trying each in a separate process, running them. |
| `src/engine/VoicePitch` | Finds the notes in a recording and re-renders the ones that were moved. |
| `assets/data` | Kiln's machines as data: which building blocks, which knobs, which defaults. |
| `src/ui` | The window. |

A track has one chain of machines. Notes come in at the top, from clips or a keyboard. Note machines rewrite them, instruments turn them into sound, and effects process the sound. The chain runs before the fader, and recordings are always dry. Tracks play into the master or into a group, and can send to other groups.

The audio thread never locks, allocates or touches files. `Session` builds an immutable `RenderState` after every edit and hands it over through an atomic pointer; old states come back through a FIFO and are deleted on the message thread. Faders and switches are atomics that the audio thread reads directly.

## Limits to know about

- Audio is decoded into memory instead of streamed from disk. A stereo minute at 48 kHz takes about 23 MB.
- With the loop on, recording goes round and keeps every round as a take.
- Changing tempo moves note clips with the grid. Recorded audio stays where it is, in seconds.
- Recording notes over a note clip replaces that stretch of it, as recording audio does.

## Licence

Root is under the [GNU Affero General Public License, version 3](LICENSE). Whoever gets the app must also be offered its source. It's built with JUCE (AGPLv3) and the Steinberg ASIO headers (used under their GPLv3 option), VST3 SDK (MIT). The Barlow font is under the [SIL Open Font License](assets/fonts/OFL.txt).
