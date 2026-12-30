# Release checklist for Soul 0.4.4

As of 2026-12-30. **Good for trying out, not ready to release.** Everything that can be tested without a real sound card and microphone passes. In 0.4.0 the club went black on a real graphics card after going to low detail and back; that is fixed here, checked without a graphics card. What hasn't been tried is marked NOT TESTED.

PASS means a test ran and its result was read. No label means both Windows and Linux, unless the last column says otherwise. "Linux" means it was run on a Linux computer with no sound card, microphone or graphics card, using simulated sound. The tests are in `tests/` and `native/tests/`, and the Soul workflow runs them.

## Building and installing

| What | Result | How |
|---|---|---|
| Plugin and app build on Linux | PASS | `cmake --build` |
| Plugin and app build on Windows | PASS | the Soul workflow |
| Install and uninstall on Windows | PASS | the Soul workflow |
| Soul's own window on Windows | PASS | the Soul workflow waits for its first page, and keeps a picture. Right after installing that can take well over ten seconds; until then the window should say that Soul is starting, which no picture has caught yet |
| The first start: no server yet, so Soul asks, and runs one on this computer | PASS | `native.test.mjs`, by its buttons |
| From 0.1.0, which had another maker's name (0.1.1 already has the new one): settings, sign-in and accounts move along, and the old folder and registry entry go | PASS | `SoulTests`, and the Soul workflow on Windows |
| Songs saved with 0.1 still find the plugin | PASS | `SoulTests`: the plugin's id is the same |
| A signed installer | FAIL | there's no certificate, so Windows will warn about an unknown publisher |
| Mac | see the Mac beta | built and tested apart, on GitHub's Macs only |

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
| Inside REAPER: the sound's exact place in the song | PASS | 401 of 401 pieces, 0 samples off, 44.1 kHz. An earlier FAIL (132 samples) came from the test's own song, which repeated itself |
| Inside any other DAW | NOT TESTED | |
| Processor use of one plugin while sending | PASS | about 0.02% of one core at 48 kHz, blocks of 512 |

## Working together

Two people were two browsers, or the real app and a browser, on one computer.

| What | Result | How |
|---|---|---|
| Joining by invite, voice, DAW sound | PASS | `session.test.mjs`, `native.test.mjs` |
| Shared screen | PASS (Linux) | `session.test.mjs` |
| DAW sound without gaps | PASS | 0 gaps, from the first second on, 165 to 260 ms behind on two busy processors. Until 2026-12-24 there were often 1 or 2 just after starting; now Soul waits about a second, until the sound arrives steadily. `native.test.mjs` |
| A remote take lands on its place in the song | PASS (Linux) | 0 samples off with simulated sound. The delay was measured first and the same input stream kept open |
| The same with a real microphone and sound card | NOT TESTED | see the gaps below |
| Server restarts, everyone finds each other again | PASS (Linux) | 41 restarts in a row |
| A Root project opened, changed and saved as a new version; clashes caught | PASS | `native.test.mjs` |
| The app is closed while the DAW plays | PASS | the DAW plays on |
| Two separate computers over the internet: the installed Windows app hosts, a friend opens the link in a browser on another computer, both talk, music for 15 seconds without a gap, a 120 MB file | PASS, simulated voices | the Soul workflow, `faraway.net.mjs`, on two of GitHub's computers. The link takes about ten seconds to make |
| Voices and music through the server when two computers can't reach each other | PASS | `faraway.test.mjs`, and the test above: in the earlier runs GitHub's network gave no direct line, so everything went this way; in the last run both ways were heard |
| A direct line between two homes | NOT TESTED | a direct line opened between two of GitHub's computers over the internet, 23 ms there and back; two homes' own routers are untried |
| Hosting, inviting, pasting a link into the Soul app, going to a friend's server and back | PASS | `faraway.test.mjs` |
| A shared screen when there's no direct line | FAIL | it needs a direct line or TURN; Soul says so |
| Through a TURN relay | NOT TESTED | there's no relay |

## New in 0.4.4

| What | Result | How |
|---|---|---|
| 41 pictures on the walls, 16 of them in the basketball court; nothing hangs in front of them | PASS | the page tests of every room, and each room looked at on Low and High |
| `soulstudio:` links on a Mac, with Soul open and with Soul closed | PASS | `native.test.mjs` and `installer/mac/soul-check.sh` |
| "Open in the Soul app" is offered on a Mac too, not on an iPad | PASS | `faraway.test.mjs` |
| No F11 on a Mac, where that key belongs to the desktop | built | `pages.js`, and the guide that comes with the Mac version |
| Full screen on a Mac covers all of it, without an edge and from the very top | PASS | `native.test.mjs`, with a picture |
| A link from a Mac to a friend far away, on a day when Cloudflare is slow (2026-12-30) | PASS up to the friend's voice | it worked after 837 s, Soul saw that by itself, and the friend came in and was heard. The DAW's sound to them is NOT TESTED in 0.4.4: the test's own DAW had stopped by then |
| Tico in the alley, in WebKit on a Mac without a graphics card | FAIL | 0.4 frames a second there; he hands it over, but a later step comes too late. Passes in Chromium |

## New in 0.4.3

| What | Result | How |
|---|---|---|
| The character's picture on a slow line: how far it is, tries again by itself, a "Try again" button, and a drawn picture when 3D is lost | PASS | `preview.page.test.mjs`, at 10 Mbit and with downloads cut off. Before, it stayed empty 17 to 21 s, and for good after one cut-off download |
| An invite with a four-number PIN; the tenth wrong try ends it | PASS | `far.test.mjs`, `faraway.test.mjs` |
| A clicked invite opens Soul with it filled in, and Soul asks before it connects | PASS | the Soul workflow opens a real `soulstudio:` link on Windows after installing, and keeps a picture |
| On a day when Cloudflare is slow to switch new addresses on, Soul keeps watching until the link works, and says so | PASS | `far.test.mjs`, with stand-ins for the name servers; NOT TESTED against Cloudflare's own. Comes after 0.4.3 |
| Two computers over the internet, with link and PIN: voices, and a 120 MB file | PASS | `faraway.net.mjs`: Soul installed on Windows, the friend in a browser on Linux |
| Without Soul: in by browser, or "Get Soul" | PASS | `faraway.test.mjs`, in Chromium and Edge |
| The browser's own question before it opens Soul | NOT TESTED | it can't be pressed by a test |
| Changing Detail keeps the old picture on until the other setting is ready | PASS | `rooms3d.page.test.mjs`, on a software renderer; not yet on a real graphics card |
| Low detail is no longer held at 24 frames a second, except beside sound from a DAW or a take | PASS | `pace.test.mjs`; the frame rate on a real graphics card is NOT TESTED |
| Setup panels leave the dealer in view, and nothing lies over their buttons | PASS | `casino.page.test.mjs`, `screens.page.test.mjs` at three sizes |
| Dealers' names over their heads, off their hands | PASS | looked at, blackjack and poker |
| The Back Alley's panel folds near Tico and Dayo | PASS | `street.page.test.mjs`, looked at |
| Mute, Solo, a machine or a pedal pressed twice before the panel is redrawn | PASS | `programs.page.test.mjs`, and the real Root on Windows |
| A gym level or a room's button pressed again before the panel is redrawn | PASS | `screens.page.test.mjs`, 1,600 presses |

## New in 0.4.2

| What | Result | How |
|---|---|---|
| Full window (F), full screen (F11), buttons hidden (H), back with Esc | PASS | `fullview.page.test.mjs`, and `native.test.mjs` on Windows |
| Full screen in 3D on a real graphics card | NOT TESTED | |

## New in 0.4.1

| What | Result | How |
|---|---|---|
| A room looks the same after going to low detail and back; without the fix this test shows 90% black | PASS, drawn without a graphics card | `rooms3d.page` |
| Refresh, beside 3D and Plan, draws everything again; you stay where you were | PASS, drawn without a graphics card | `rooms3d.page` |
| All twelve rooms on high, on low, back on high and after Refresh, and both bars | looked at by eye, all lit | `realpc.mjs`, which now also fails when most of the picture is black |

## New in 0.4.0

| What | Result | How |
|---|---|---|
| Every room furnished; the low setting leaves it out | PASS, pictures only | `rooms.page`, drawn without a graphics card |
| The casino: six tables, each with a dealer, every number of players | PASS | `casino.page`, `party.server` |
| Walking to a seat, sitting down and getting up | PASS | `games.seated.page`, `walkup.page` |
| New clothes, hair in any colour, curvy women, full detail nearby | PASS | `characters`, `characters.page`, `hands.page` |
| The dealer in the alley: only for accounts that said they're 18 or older; everybody else is never sent anything about him | PASS | `street`, `street.page` |
| The 18+ question on the sign-in page: nothing picked beforehand, skipping leaves it off, and an earlier no or off stays | PASS | `street.page` |
| Dapper Dayo and the vending machine, for everybody | PASS | `street`, `street.page`, `telling` |
| The bartenders, six strong drinks and what they do to your own screen: only after an 18-or-older yes; everybody else sees ordinary drinks | PASS | `bar`, `bar.page` |
| Soul opens once: a second start brings the window forward, one started while Soul closes waits | PASS | `native`, on Windows with the real window |
| The frames switch: 30, 60 or as many as the screen can, on screens of 60 to 240; games stay at 30 beside a DAW's sound or a take | PASS | `pace`, `frames.page` |
| Rooms get ready before they are shown, in 1 to 12 seconds the first time (club slowest), with no freeze over 1.2 s | PASS, Windows without a graphics card | `rooms3d.page`, `timing.mjs`, against the build before it |
| Soul's page comes back by itself after its browser part is ended from outside | PASS | `native` |
| How it runs on a real graphics card | PASS on High, on one Windows computer (RTX 4060) | `realpc.mjs`: the studio after 13.3 s at the first start, the other eleven rooms after 0.2 to 5.0 s, 40 to 53 frames a second |
| Low detail on a real graphics card | NOT TESTED in 0.4.1 | in 0.4.0 nothing was drawn in the 8 s after the first switch, and back on high the club's walls and floor were black. Fixed in 0.4.1, see below; the first switch still takes long |

## New in 0.3.0

| What | Result | How |
|---|---|---|
| Hands stay on the cue, the table and the kart's wheel | PASS | `party.grip.page`, `party.grips` |
| Fighting: rules, two people and one who watches, ten styles, the training room, cotton stuffing | PASS | `fights.rules`, `fights.server`, `fights.feet`, `fights.learning`, `fights.page` |
| Somebody drawn before their parts have loaded is seen once they have. In 0.2.1 to 0.2.4 they could stay invisible | PASS | `early` |
| Realistic light and materials, on every setting | PASS, pictures only | drawn without a graphics card |
| How smoothly that runs on a real graphics card | NOT TESTED | |
| Fighting between two computers, and the sounds of a hit heard by a person | NOT TESTED | |

## Security

| What | Result | How |
|---|---|---|
| Sign in, guessing slowed down, sessions that end | PASS | `server.test.mjs` |
| Invites taken back, used up or run out | PASS | `server.test.mjs` |
| The link that works everywhere: opened only by the person at that computer, no accounts without an invite, closed when Soul closes or crashes | PASS | `far.test.mjs` |
| Each role does only what it may; nothing crosses between studios | PASS | `server.test.mjs` |
| Files that aren't what they say, hostile messages | PASS | `server.test.mjs` |
| The app answers only its own page | PASS | `native.test.mjs` |
| A look by an outside security tester | NOT TESTED | |

## Speed

| What | Result | How |
|---|---|---|
| No graphics card: opens in plan view, and the sound keeps up | PASS | two processors on Linux and Windows. Soul's window takes about 13% of one, seen from above |
| Frame rate on a real graphics card, window open | PASS on High | 40 to 53 frames a second on an RTX 4060 |
| How much of the graphics card it uses, open and minimized | NOT TESTED | needs a real computer |
| Sound dropouts against Root without Soul | NOT TESTED | needs a real sound card |

## Characters, games, gym and basketball

Everything here was run in one or more real pages on one computer, on Linux and in Edge on Windows, with 3D drawn by the processor.

| What | Result | How |
|---|---|---|
| Every page, tab, room, game and small window opens, at three window sizes: nothing cut off, covered, nameless or out of reach | PASS | `screens.page.test.mjs`: 86 things, and the six 3D tables |
| Everything that opens when somebody walks up to something, at the same three sizes | PASS | `walkup.page.test.mjs`: 74 things. In small windows the instruments, the decks and the jam used to grow over the bars above; now they take the dock's place and scroll |
| Every thing in all nine rooms, and everything a studio can have, says what it does and does it | PASS | `rooms.page.test.mjs` |
| Pressing things in any order breaks nothing | PASS | `screens.page.test.mjs`, 400 presses, and thousands more with other seeds |
| Every choice in the character creator works, is kept, and is what others see | PASS | `characters.page.test.mjs`: 178 choices, 22 sliders |
| Rules and server of every game, the gym and the court | PASS | `npm test` |
| Poker, blackjack, football, Pong, Codebreaker, Minefield between two pages | PASS | `games.page.test.mjs` |
| Spades, dominoes, Mixdown, Tonk between two pages | PASS | `games.tables.page.test.mjs` |
| Spades, dominoes, Mixdown, Tonk, poker, blackjack at the 3D table, with every number of players each allows | PASS | `games.seated.page.test.mjs`, by clicking the cards on the table |
| Nobody's page is sent or shows a hidden card at the 3D table | PASS | `games.seated.test.mjs`, whole games of all six, and poker with somebody all in |
| Watching, switching views, looking around, keyboard only, getting up, small windows, a studio with no card table | PASS | `games.seated.page.test.mjs` |
| DAW sound while people play spades, one of them at the 3D table | PASS | no gaps while playing. Without a graphics card, 3D isn't started while sound is running: on one such Windows computer it had held Soul's window up for over 45 seconds. A computer that is only too slow goes to the plan by itself after about five seconds. `games.sound.test.mjs`, with the stand-in DAW, and `native.test.mjs` |
| The 3D table at full speed on a real graphics card, and how the slams sound on real speakers | NOT TESTED | |
| Karts, pool, bowling, darts, cee-lo, Who's the Ghostwriter, Name That Sample, Finish the Bar, Beat Pads, Flip It between two pages, to the end | PASS | `party.page.test.mjs`; the first five again in 3D with `SOUL_3D=1` |
| The same ten with every number of players each allows, the rest computer players | PASS | `party.seats.page.test.mjs` |
| No page is sent a song's name, the ghost's word or who wrote a line before it's time | PASS | `party.server.test.mjs`, `party.music.test.mjs` |
| The ten games with a controller | PASS, simulated | `party.pad.page.test.mjs` |
| DAW sound while people play the party games | PASS | no gaps beside karts, pool, bowling, darts, cee-lo, Name That Sample, Finish the Bar and Beat Pads, `party.daw.test.mjs` with the stand-in DAW. Who's the Ghostwriter and Flip It weren't measured |
| Older apps and servers with the two new rooms | PASS | older apps never see Soul Lanes or Soul Speedway, and a new app on an older server only offers the games it has. `party.server.test.mjs`, `party.page.test.mjs` |
| The party games at full speed on a real graphics card, and their music on real speakers | NOT TESTED | |
| Basketball between two pages to the final score, HORSE, watching, tournaments, a dropped line | PASS | `npm run test:page` |
| Workouts, and that machines and mashing don't earn anything | PASS | `npm run test:page` |
| A whole match each of football and 3 on 3 basketball in 3D with clay characters | PASS | played through once and looked at |
| Dunks, fakes, football's height, lobs, headers and slides | PASS | `sports.*.test.mjs` |
| Mouths that move with the voice, for everyone who sees them | PASS, simulated voices | `mouth.test.mjs`; a real microphone is NOT TESTED |
| Controllers | PASS, simulated | a real Xbox or PlayStation controller is NOT TESTED |
| DAW sound while people play football | PASS | no gaps while playing. Without a graphics card it's the pitch from above while sound is running; a computer that is only too slow goes there by itself |
| Every room, every game, the creator and a 3D table in Soul's own window, with DAW sound running | PASS | `native.test.mjs` |
| How smooth the 3D is on a real graphics card | NOT TESTED | |

## Making music together

All between two or three real pages on one computer.

| What | Result | How |
|---|---|---|
| Piano, synth, guitar, bass and drums: in tune, played with keys, mouse, a simulated controller and simulated MIDI, heard by everybody in the room, recorded into the studio's files | PASS | `instruments.test.mjs`, `band.page.test.mjs` |
| Hands reach the keys, strings, sticks, decks and flippers on four different bodies | PASS | `hands.page.test.mjs`. It can't tell whether hands look right; that was looked at, close up |
| Feet stay where they're put: walking, running, stopping, turning, backing up and guarding, in rooms, on the court and on the football pitch | PASS | `steps.test.mjs`; looked at frame by frame, on slim and wide bodies |
| The DJ booth: own tracks, scratching with two keys, cue, tempo, the mixer, a controller, handing over | PASS | `dj.page.test.mjs` |
| Jams at the desks of the Beat Room, heard at the same moment, kept as WAV and MIDI, handed on and picked up | PASS | `jam.test.mjs`, `jam.page.test.mjs` |
| Premieres: together, with reactions and comments, now or planned, and heard again | PASS | `premieres.test.mjs`, `premieres.page.test.mjs` |
| Open mic and beat battles: the list, five minutes, a track underneath, votes without names, a draw | PASS | `club.test.mjs`, `club.page.test.mjs` |
| 13 pieces of gear and decor that only come with making music; nobody can take one without | PASS | `rewards.test.mjs`, `rewards.page.test.mjs` |
| The small panels for Root, Kiln, Echo and Stomp: there only while the program is open, and only the person at that computer can work them | PASS | `programs.page.test.mjs` with a stand-in for Root. Tried once by hand against Root 0.8.3, without a sound card |
| Send to Root: takes, instrument recordings and beats arrive whole and lined up, by a click or, with the switch on, by themselves; only the person at that computer can send, and only their own recordings go by themselves | PASS | `native.test.mjs`. With the real Root: needs 0.8.5 |
| A real MIDI keyboard, and how the instruments and the scratching feel through a real sound card | NOT TESTED | |

## Known gaps

- **Small things in 3D.** On a dunk, a forearm can pass through very big hair. In the plan view of the gym, some machine names overlap.
- **Take timing on real hardware.** Browsers can open a microphone with a slightly different delay each time; in tests it moved by up to 9 ms. Soul warns when a take came in unevenly, but a take could still land a few milliseconds off.
- **No control of the DAW's transport.** A VST3 plugin can't start or stop its DAW. "Ask to play" is only a message.
- **A studio on your own computer is open only while Soul is.** Its link changes each time Soul starts, and it goes through a free service that Cloudflare means for trying things out, without any promise. A studio that's always there needs a server of its own. See [SERVER.md](SERVER.md).
- **Root doesn't tell plugins the track's name,** so Soul shows "Soul plugin 1", "Soul plugin 2" there.
- **Windows and VST3 only.** No AAX, so no Pro Tools, and no AU.
- **No payments of any kind.**
