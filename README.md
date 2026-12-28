# Root, one of the Wordsmith programs by Shenaniganz

A desktop digital audio workstation for Windows, with a beta for Mac, in C++20 and [JUCE](https://juce.com).

Root is the recording stage: timeline, recording, mixer, projects and export. Three modules dock into it: **Kiln** (instruments and effects), **Echo** (vocals: tuning, takes, harmonies and space) and **Stomp** (pedals, amps and played instruments).

[GUIDE.txt](GUIDE.txt) explains how to use the app and ships with it.

## Build

```
cmake -B build -A x64
cmake --build build --config Release
```

CMake downloads JUCE 8.0.15. To use your own copy, add `-DROOT_JUCE_DIR=<path>`. The **Build** workflow on GitHub Actions builds the Windows app, runs the tests and checks that the app starts. It also makes the installer from `installer/Root.iss`, installs it, opens a song with it and removes it again. It runs on pull requests. Run it by hand with a version such as `v0.1.0` to publish a release too.

`Root.exe song.root` opens a song. `Root.exe --program=kiln` (or `root`, `echo`, `stomp`) goes to that program, also when Root is already running; without an open song it shows the first screen and goes there once one is opened. A song's path can come after it.

Root opens once. Starting it again brings the open window to the front and closes the new copy, and one that's started while another is still opening or closing waits for that first. Settings, Look, "Open only once" turns this off (`openOnce` in `Root.settings`). The Roots after the first don't save settings, don't talk to Soul and can't open a song that's open in another.

### Mac (beta)

On a Mac, `cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64"`, then `cmake --build build` and `installer/mac/package.sh build`, which makes `Root-Mac-Beta.dmg`. To do that on GitHub, run the **Build** workflow by hand with `mac` as the system. It also runs the tests, installs the download and tries it, and keeps the result in the draft release `draft-mac`. It doesn't run on pull requests, because Mac minutes cost six times what Windows ones do. The app isn't signed with an Apple developer account, so people have to allow it in System Settings once. With `soul-mac` as the system, the same workflow makes `Soul-Mac-Beta.dmg` (macOS 13.5 or later) and tries it, in the draft release `draft-soul-mac`.

## How it fits together

| Part | Job |
|---|---|
| `src/engine/Project` | The song as plain data. Editing rules, and the `.root` JSON format. |
| `src/engine/Session` | The open project: undo, importing, recording, saving. Runs on the message thread. |
| `src/engine/Engine` | The audio callback: transport, metronome, recording, playback. |
| `src/engine/AudioGraph` | Works out the order channels are mixed in, how early each has to play and how long each route waits. Refuses circles. |
| `src/engine/Outside`, `Bridge` | The channels that lead out of Root: the interface's, and eight stereo lanes to other DAWs through shared memory. |
| `src/engine/MixRenderer` | Mixes tracks to stereo. Shared by playback and export, so both sound the same. |
| `src/devices` | Every machine: `Device` runs one safely, `KilnMachines` builds Kiln's effects, `Instruments` and `WestFold` its synths, `NoteMachines` its arpeggiators and chord tools, `EchoMachines` the vocal devices, `StompPedals` and `StompInstruments` the rest. `Tubes.h` holds the amp parts: oversampling, tone stack, cabinet. |
| `src/engine/Automation.h` | Lines of points that move a fader, pan or knob along the song. |
| `src/engine/Export`, `Loudness` | Files out: the mix or each track, at a chosen loudness (ITU-R BS.1770). |
| `src/engine/Codecs` | Writes WAV, AIFF, FLAC, ALAC, MP3, AAC, Ogg Vorbis and Opus, reads the ones JUCE can't, and works out how large a file will be. |
| `src/engine/Recovery` | Opens damaged and unusual audio files. It finds the chunks, pages or frames that are still good, decodes those with readers of its own (`third_party/README.txt`), and puts silence where the rest was. Files that are whole never go through it. |
| `src/devices/Mastering`, `src/engine/MixCheck` | The mastering machine on the Mix Bus, and measuring the song or the one it's compared with. |
| `src/engine/Presets` | Saved settings and chains, and the chains that come with Root. |
| `src/devices/Plugins` | Other companies' VST3 plugins: finding them, trying each in a separate process, running them. |
| `src/devices/RemotePlugin`, `SharedMemory` | Runs a plugin in a process of its own, so it can crash without taking Root along. |
| `src/devices/RootMachines` | Hardware inserts and the sidechain ducker. |
| `src/bridge` | The Root Bridge, a VST3 plugin that goes into other DAWs. |
| `src/engine/VoicePitch` | Finds the notes in a recording and re-renders the ones that were moved. |
| `src/more` | Over 1,500 further machines for Kiln and Stomp: `More` turns each into an ordinary device, and one file per collection connects its code. |
| `third_party` | Sound code from other open-source projects, with [where it's from and under which licence](third_party/README.md). |
| `tools/more` | How those machines were brought in, measured, named and evened out. Root's own Faust definitions are in `tools/more/faust`. |
| `assets/data` | Kiln's machines as data: which building blocks, which knobs, which defaults. `more-machines.json` lists the further ones. |
| `src/ui` | The window. |
| `tests` | `RootTests` checks the engine. `RootTests ui` uses every screen with a real mouse and keyboard; add names such as `keys` or `jobs` for parts of it. Leave the mouse alone while it runs. |

A track has one chain of machines. Notes come in at the top, from clips or a keyboard. Note machines rewrite them, instruments turn them into sound, and effects process the sound. The chain runs before the fader, and recordings are always dry. After the chain come its own In, Blend, Width and Out, which every machine has. Tracks play into the Mix Bus or into a group, and can send to other groups.

The audio thread never locks, allocates or touches files. `Session` builds an immutable `RenderState` after every edit and hands it over through an atomic pointer; old states come back through a FIFO and are deleted on the message thread. Faders and switches are atomics that the audio thread reads directly.

## Routing and delay

If you know another engine's names: the graph is `AudioGraph`, a channel node is `RenderTrack` with its `TrackChannel`, an insert rack is a chain of `DeviceNode`, the plugin host is `PluginStore` with `HostedPlugin`, the latency compensator is `compensate()` in `AudioGraph.h`, and the device manager is JUCE's `AudioDeviceManager` with `Outside` for its channels.

- Everything plays into the Mix Bus unless it's sent elsewhere: a group, or straight out of the interface (`DirectOut`). Chains have no fixed number of slots.
- Late machines are made up for on every path. A track plays early by what it and everything after it needs, and a shorter way to the same place waits. Sidechains, sends, direct outputs, the metronome and recordings are lined up the same way, to the sample.
- What's live can't be played early. Low-latency mode (`Session::setLowLatencyMode`) takes slow machines out of the way between armed or monitored tracks and the speakers, and only while they are.
- Channels are 32-bit float and add up in 64-bit. Recordings are 24-bit or 32-bit float. Exports can be dithered, and pulled up or down by 0.1% for video.
- `Session::measureInsert` sends a click through a hardware insert and sets its delay to match. Exports and `Session::print` are made offline, so they leave hardware out. To print it, record the Mix Bus in real time (`Track::kMixInput`).

A plugin in its own process gets each block through shared memory and has half the block's time to answer. If it's late, that block goes by without it and the audio thread doesn't wait for it again until it's done. `DeviceState::separate` turns this off for one plugin, which saves a little time at very small buffers.

The Root Bridge reads and writes rings in shared memory. The two programs may use different buffers and rates. On one clock the samples arrive exactly as they were; on two, the reader plays 0.1% faster or slower now and then to keep up.

## Limits to know about

- Only VST3 plugins can be hosted, and Audio Units on a Mac. AAX is for Avid's own programs. Audio Units of version 3 (from the App Store) are left out.
- The bridge carries sound between programs. It isn't an audio driver that Windows itself lists.
- Audio is decoded into memory instead of streamed from disk. A stereo minute at 48 kHz takes about 23 MB.
- With the loop on, recording goes round and keeps every round as a take.
- Changing tempo moves note clips with the grid. Recorded audio stays where it is, in seconds.
- Recording notes over a note clip replaces that stretch of it, as recording audio does.

## Licence

Root is under the [GNU Affero General Public License, version 3](LICENSE). Whoever gets the app must also be offered its source. It's built with JUCE (AGPLv3) and the Steinberg ASIO headers (used under their GPLv3 option), VST3 SDK (MIT), and [LAME, ALAC and Opus](third_party/README.txt). About 920 machines come from other open-source projects, all under licences that allow this; see [third_party](third_party/README.md). The Inter font is under the [SIL Open Font License](assets/fonts/OFL.txt).
