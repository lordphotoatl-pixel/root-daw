# The gym and the basketball court

Two more rooms in Soul: Soul Gym, free for everyone, and Soul Court. The server plays the games; pages only send what's pressed and draw what they're told.

## Installing

1. Install [Node.js 24](https://nodejs.org).
2. In this folder: `npm ci`, then `node build.mjs`.
3. Start it: `node server/main.mjs --data=C:\soul-data`, then open `http://localhost:8787`.

The first start adds the sports tables to the database. Copy the data folder before you do this on a server that already has people on it.

## Settings

Set these in the environment, or as `--court=premium` and so on. The rest are in [SERVER.md](SERVER.md).

| Setting | What it's for | Otherwise |
|---|---|---|
| `SOUL_COURT` | `free` lets everyone on the court; `premium` only people given access | `free` |
| `SOUL_SEASON_DAYS` | How long a ranked season lasts | 90 |
| `SOUL_ADMINS` | Names of the accounts that get the Admin tab, with commas | none |

**Nothing takes money.** `premium` only locks the court; an administrator gives access by hand. A payment would call `grant` in `server/sports/index.mjs` once pricing is agreed. Access changes who may play and nothing about how well: attributes and badges only come from training and playing.

Numbers for shooting, levels, ranks, badges and daily XP limits are in `server/sports/rules.mjs`; workouts are in `server/sports/gym.mjs`.

## Administrator commands

Type them under Gym & court, Admin, or in a terminal: `node tools/sports.mjs --data=C:\soul-data <command>`. Put names with spaces in quotes.

| Command | What it does |
|---|---|
| `access free` or `access premium` | Opens the court to everyone, or only to people given access. This is remembered, and wins over `SOUL_COURT` |
| `grant <name> [days]`, `revoke <name>` | Gives someone the court, for good or for some days, and takes it back |
| `who <name>` | Level, rating, attributes and access |
| `tournament new "<name>" <single or double> <1, 2, 3 or 5> <half or full> <most> <minutes from now>` | Sets up an official tournament |
| `tournament start <id>`, `tournament cancel <id>` | Starts now with whoever has signed up, or calls it off |
| `tournament winner <id> <game> <entrant>` | Decides a game that couldn't be played |
| `tournaments` | What's on, with ids |
| `season`, `season end` | Shows the season, or closes it: trophies for the best three, ratings halfway back to 1000 |
| `flags`, `flags close <number>` | People whose timing looked like a machine's |
| `reset <name>` | Takes someone's rating, XP and attributes back to the start |

## Database

The step is in `server/sports/migrations.mjs`: 17 tables, all beginning `sports_`, added once and all together. Soul's own tables aren't changed. To take it back, stop the server, copy the data folder, and run `node tools/sports.mjs --data=C:\soul-data migrate-back --yes`. **That deletes all sports progress, teams and tournaments.** Starting this version again adds the tables back, empty.

## Controls

Everything can be changed under Gym & court, Controls, and the court's sounds turned off there.

| | Keyboard | Mouse | Xbox | PlayStation |
|---|---|---|---|---|
| Move | W A S D or arrows | | Left stick or D-pad | Left stick or D-pad |
| Sprint | Left Shift | | RT | R2 |
| Shoot: hold, let go in the green | J | Left | X | Square |
| Fake: only tap it | J | Left | X | Square |
| Dunk: sprint at the rim and shoot | Left Shift + J | | RT + X | R2 + Square |
| Pass | K | Right | A | Cross |
| Lob for an alley-oop | L | Middle | Y | Triangle |
| Crossover | U | | Right stick sideways | Right stick sideways |
| Behind the back | I | | LB | L1 |
| Spin | O | | RB | R1 |
| Stepback | M | | Right stick back | Right stick back |
| Hesitation | N | | Right stick forwards | Right stick forwards |
| Jump, block, rebound | J | Left | Y | Triangle |
| Steal | K | Right | X | Square |
| Guard | L | | LT | L2 |
| Lift in the gym | J | Left | A | Cross |
| Left foot, right foot in the gym | A, D | | LB, RB | L1, R1 |
| Leave the game | Esc | | Menu | Options |

## Against cheating and farming

- The server times every shot against its own clock, moves everybody, and decides every result.
- Each kind of XP has a daily limit, and nothing pays twice. Beating computer players pays little.
- Workouts only count when at least a third of the moments are hit. Timing steadier than a person's is flagged for an administrator.
- Leaving a ranked game loses it. A dropped connection gets time to come back.

## Beside a DAW

Game code never touches the plugin or its audio thread. While DAW sound runs or a take is recorded, drawing slows to 30 a second. Plan view needs no graphics card, and the low setting uses simpler people.

## Tests

`npm test` for the server. `npm run test:page` plays on the real page in Edge or Chrome, with real key presses. Run `npm run test:load` by itself, because it measures timing. `SOUL_PICTURES=<folder>` makes the page tests save pictures.

Not tested yet:

- **3D speed on a graphics card.** The computer this was made on has none, so 3D was checked for looks and errors only.
- **A real controller in someone's hands.** Tests use a simulated one, vibration included.
- **Playing while a real DAW sends sound through the plugin.** What was measured is how long the page keeps sound waiting during a 5 on 5, in plan view.
- **People far apart on the internet.** Every test ran on one computer.
- `tests/session.test.mjs` and `tests/native.test.mjs`, which need Playwright and a plugin build.
