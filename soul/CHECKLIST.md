# Release checklist for Soul 0.1.0

As of 2026-12-23. **Not ready to release.** The second Windows run (commit 4d824cd) built everything, and the plugin passed its tests, but Soul's own window stayed empty: big files broke off on the way to the page. That's corrected and has a test of its own, and has to be confirmed on Windows.

PASS means a test ran and its result was read. No label means both Windows and Linux, unless the last column says otherwise. "Linux" means it was run on a Linux computer with no sound card, microphone or graphics card, using simulated sound. The tests are in `tests/` and `native/tests/`, and the Soul workflow runs them.

## Building and installing

| What | Result | How |
|---|---|---|
| Plugin and app build on Linux | PASS | `cmake --build` |
| Plugin and app build on Windows | PASS | the Soul workflow |
| Install and uninstall on Windows | PASS | the Soul workflow |
| Soul's own window on Windows | FAIL | it stayed empty. Corrected, not confirmed yet |
| A signed installer | FAIL | there's no certificate, so Windows will warn about an unknown publisher |
| Mac | NOT TESTED | the code allows for it, nobody has built it |

## The plugin

| What | Result | How |
|---|---|---|
| Sound passes through bit for bit, blocks of 32 to 2048, 44.1/48/96 kHz | PASS | `SoulTests` |
| Bypass and offline bounce send nothing | PASS | `SoulTests` |
| 33 plugins at once; opening and closing the window 8 times | PASS | `SoulTests` |
| pluginval, strictness 10 | PASS | pluginval 1.0.4 |
| Inside Root, in a process of its own: found, loaded, sends the exact sound at its exact place, taken off again | PASS | `SoulInRoot` |
| A Root export with Soul on the master is the same file as without | PASS | `SoulInRoot` |
| Inside REAPER 7.86 on Windows: found, opened, the right sound, taken off again | PASS | `tests/reaper.ps1`, with REAPER's Dummy Audio |
| Inside REAPER: the sound's exact place in the song | FAIL | up to 132 samples (3 ms) off at 44.1 kHz. Being looked into |
| Inside any other DAW | NOT TESTED | |
| Processor use of one plugin while sending | PASS | about 0.02% of one core at 48 kHz, blocks of 512 |

## Working together

Two people were two browsers, or the real app and a browser, on one computer.

| What | Result | How |
|---|---|---|
| Joining by invite, voice, DAW sound, shared screen | PASS (Linux) | `session.test.mjs`, `native.test.mjs` |
| DAW sound without gaps | PASS (Linux) | 0 gaps, 103 to 123 ms behind |
| A remote take lands on its place in the song | PASS (Linux) | 0 samples off with simulated sound. The delay was measured first and the same input stream kept open |
| The same with a real microphone and sound card | NOT TESTED | see the gaps below |
| Server restarts, everyone finds each other again | PASS (Linux) | 41 restarts in a row |
| A Root project opened, changed and saved as a new version; clashes caught | PASS (Linux) | `native.test.mjs` |
| The app is closed while the DAW plays | PASS (Linux) | the DAW plays on |
| Two separate computers | NOT TESTED | |
| Over the internet, through a TURN relay | NOT TESTED | there's no hosted server or relay |

## Security

| What | Result | How |
|---|---|---|
| Sign in, guessing slowed down, sessions that end | PASS | `server.test.mjs` |
| Invites taken back, used up or run out | PASS | `server.test.mjs` |
| Each role does only what it may; nothing crosses between studios | PASS | `server.test.mjs` |
| Files that aren't what they say, hostile messages | PASS | `server.test.mjs` |
| The app answers only its own page | PASS (Linux) | `native.test.mjs` |
| A look by an outside security tester | NOT TESTED | |

## Speed

| What | Result | How |
|---|---|---|
| No graphics card: opens in plan view, and the sound keeps up | PASS (Linux) | `session.test.mjs` on two processors |
| Graphics card use and frame rate, open and minimized | NOT TESTED | needs a real computer |
| Sound dropouts against Root without Soul | NOT TESTED | needs a real sound card |

## Known gaps

- **Take timing on real hardware.** Browsers can open a microphone with a slightly different delay each time; in tests it moved by up to 9 ms. Soul warns when a take came in unevenly, but a take could still land a few milliseconds off.
- **No control of the DAW's transport.** A VST3 plugin can't start or stop its DAW. "Ask to play" is only a message.
- **The internet needs a server and a TURN relay.** Until one is hosted, people have to be on one network or host it themselves. See [SERVER.md](SERVER.md).
- **Root doesn't tell plugins the track's name,** so Soul shows "Soul plugin 1", "Soul plugin 2" there.
- **Windows and VST3 only.** No AAX, so no Pro Tools, and no AU.
- **No payments of any kind.**
