# Soul

A studio other people can walk into, with your DAW's sound in it. The fifth program of Wordsmith by Shenaniganz, next to Root, Kiln, Echo and Stomp. It's a program and a plugin of its own: nothing in Root's engine or the other programs changes, and Root loads Soul as it does any VST3.

[GUIDE.txt](GUIDE.txt) is for people using it, [SERVER.md](SERVER.md) for whoever runs a server, [CHECKLIST.md](CHECKLIST.md) says what has and hasn't been tested, and [SPORTS.md](SPORTS.md) is about the gym and the basketball court.

## How it fits together

```
 any DAW                    the Soul app (one per person)                 a Soul server
┌──────────────┐  shared   ┌──────────────┐ WebSocket ┌──────────────┐  HTTPS, WebSocket  ┌───────────────┐
│ Soul.vst3    │◄─memory──►│ Companion    │◄─127.0.0.1►│ the page:    │◄──────────────────►│ accounts,     │
│ (up to 32)   │           │ (native/)    │   + key    │ core, sound, │                    │ studios, files│
└──────────────┘           └──────────────┘            │ world, ui    │◄─── WebRTC ───► other people's pages
                                                       └──────────────┘   voice, DAW sound, screens
```

- **`native/Plugin.cpp`** passes sound through untouched. If the app has asked for it, it also copies it to a ring in shared memory, with marks that say where the song is. The audio thread takes no locks, asks for no memory, opens no files and never touches the network. While the DAW bounces or the plugin is bypassed, nothing is sent. A plugin takes one of 32 places when it's prepared to play, so a scan leaves no trace.
- **`native/Companion.cpp`** is the app without its window. It reads the ring, brings it to 48 kHz, and hands it to the page in pieces of 20 ms. It also keeps settings (encrypted with the Windows account), packs and unpacks Root projects, and starts the server someone hosts. `LocalServer` listens on 127.0.0.1 only, and wants a random key in the address, its own Host, and its own Origin.
- **`client/`** is the studio itself, in WebView2 inside the app, inside the plugin (as a second view of the same session), or in a browser. DAW sound goes over WebRTC data channels in Soul's own packets, as Opus or 24-bit PCM, because WebRTC's own audio path is made for speech and changes timing. Takes are recorded from the microphone before anything is done to it, and stamped with their place in the song.
- **`server/`** decides everything that needs permission. The page hiding a button is only politeness. SQLite, plain files, no other services.

## Games

`server/games/` holds the rules, and everything that matters happens there: it shuffles, deals, counts chips and moves the ball. A page sends only what its player wants to do, and gets only what its player may see, so other people's cards never leave the server before the hand is over. Each room has its own tables. `chips.mjs` keeps play chips in the database: there is no way to buy them, send them or cash them out, and there shouldn't be one. Chips on a table when the server stops go back to their owners. `client/ui/games.js` draws the tables and `client/ui/play.js` Pong and the football pitch from above, on a plain canvas, so they work without a graphics card. `client/ui/tables.js` draws spades, dominoes, Mixdown and Tonk, which share `server/games/company.mjs`: settings, partners, being ready, stakes, turns and computer players. `client/world/pitch.js` draws the same match in 3D with everyone's own character in a team kit; it only shows what the server says, and gives way to the pitch from above when 3D is missing or too slow. The 3D world rests while a game is open.

In the 3D view, card games and dominoes are played sitting at the table. `client/world/tablelay.js` turns what the server sent into cards, tiles and chips with a place on the table, `client/world/tabletop.js` moves them there with the players' hands, and `client/ui/seated.js` puts the names and buttons over it, taken from the same screens the plan view uses. The table knows nothing the plan view doesn't: somebody else's card has no face there until the server sends one. `tablesounds.js` makes the sounds, which play on this computer only, never into a recording. While music or a recording runs, the picture keeps its size, because changing it can hold the page up. All of it was written for Soul. No code was taken from other games.

## Signing in with Google or Discord

A name and password work on one Soul server. Google and Discord work on all of them, through shenaiganz.com, for members of that website. The Soul app opens the browser, gets a login back on 127.0.0.1 and keeps it in one private file (`native/Site.*`): the page, the servers and other players never see it. To get in somewhere, the app asks the website for a **pass**: a signed note with the person's number and name, for that one server, for five minutes, once. The server checks it with the website's public key (`server/passes.mjs`) and works out by itself which address the pass has to be for, never from what a request says. The website also holds who is friends with whom, and gives out where a studio is only when its owner lets somebody in (`client/site.js`, `client/ui/site.js`). The buttons stay away until the website offers this. A server behind a proxy needs its own address in `SOUL_URL`. `tests/site.mjs` stands in for the website.

Ten party games share `server/games/party.mjs` or `company.mjs`: go-karts, pool, bowling, darts, cee-lo, Who's the Ghostwriter, Name That Sample, Finish the Bar, Beat Pads and Flip It. `client/play/` holds what the server and the page both need: how a kart drives, how balls roll and how dice fall. The server works out every result with it, and the page only shows the same thing sooner. A song's name and the ghost's word stay on the server until they're revealed. `client/ui/party.js` is their screens, `client/ui/venues.js` the flat pictures and all the controls, `client/world/venue.js` and `race.js` the 3D. `client/sound/party.js` plays the beats and samples, and stops and lets go of everything when a game ends or somebody leaves. Songs come from the players' own crates, are played only to the people in that game, and aren't kept on their computers. The beats and words in `server/games/made/` were made for Soul.

The Back Alley and the Training Room are in `client/fights/` and `server/fights/`: the server decides every hit, and `client/fights/ground.js` and `flow.js` make the movement. `client/world/look/` is what makes rooms look real: scanned materials, light that bounces, and shadows traced in the background.

Soul Lanes and Soul Speedway (`client/world/halls.js`) are kept as `hall` rooms. The server only tells apps about them that say they know them, so an older app never ends up in a room it can't draw, and an older server on the same data leaves them out. The casino (`client/world/casino.js`, dealers in `dealers.js`) came later still: an app also says how many rooms it knows, and a room added after it takes the next number as `since`. How people sit down and get up is `client/world/seating.js`.

## Making music together

`server/music/` keeps what people make together: `jam` (the desks of the Beat Room and the shelf of beats), `premieres` (the lounge), `club` (open mic and battles) and `rewards` (what was done counts on the server, with a limit a day, so a page can't claim anything). Everybody hears the same moment because each page works from the server's clock and its own copy of the sound, not from a stream. `client/sound/instruments.js` and `deck.js` make the instruments and the decks from the notes and moves that are sent.

**Send to Root** puts files in a folder that Root looks in by itself: `Shenaniganz/Root/Inbox/soul-<id>/` in the person's application data, with `send.json` for what's in it (`native/Inbox.*`, `client/sound/toroot.js`). It's called `.part` until it's complete. Root takes the folder away once it has it, or moves it to `Inbox/Failed` with `error.txt`. It works with Root closed too.

The small panels for Root, Kiln, Echo and Stomp talk to Root on the same computer, through the app, over 127.0.0.1 with Root's own key. A command only ever comes from the click or key of the person sitting there. The server and other players can't send one, and are never sent the key.

## Building

`npm ci && node build.mjs`, then `cmake -S native -B build && cmake --build build --config Release`. The Soul workflow does the same on Windows and makes `Soul-Setup.exe`.

Tests: `npm test` (rules and server of everything, no browser), `tests/games.page.test.mjs` and `tests/games.tables.page.test.mjs` (two pages playing each other in an installed Chrome or Edge, after `node build.mjs`), `npm run test:page` (the gym and the court in Edge or Chrome), `tests/party.page.test.mjs` (two pages play each party game to its end, in 3D with `SOUL_3D=1`), `tests/party.seats.page.test.mjs` (every number of players), `tests/party.pad.page.test.mjs` (a controller), `tests/party.daw.test.mjs` (by itself: DAW sound beside them), `tests/games.sound.test.mjs` (a stand-in DAW playing to a friend during football and at a 3D card table), `tests/games.seated.page.test.mjs` (every card game at the 3D table with every number of players, by clicking the cards; `SOUL_ONLY=spades` runs one game), `tests/screens.page.test.mjs` (every screen, and every 3D table, once each with `SOUL_SIZE` set to full, small and phone), `tests/rooms.page.test.mjs` (every thing in every room does something), `walkup` (everything that opens there fits), `jam`, `premieres`, `club`, `rewards`, `dj`, `band`, `hands`, `pad` and `programs` (`tests/<name>.page.test.mjs`), then by itself `npm run test:load`, `tests/session.test.mjs` (two browsers), `SoulTests` (the plugin in a host), and `tests/native.test.mjs` (the plugin, the app and two people, with `SOUL_BUILD` set to the build folder).

## Installing over an older version, and going back

The installer replaces the app and the plugin and leaves settings alone. To go back, install the older one the same way. The shared memory's name has a number that goes up when its shape changes, so an old plugin and a new app don't find each other rather than misread each other. Root needs nothing: uninstalling Soul leaves a track with a missing plugin, as with any other. For the server, see SERVER.md.
