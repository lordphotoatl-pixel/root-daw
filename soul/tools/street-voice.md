# The voices of the alley

## ElevenLabs
- tone picked both voices from ElevenLabs' own voice library, where their owners offer them for others to use: "David Kehinde" (iQGNkldwy84xUReFcxrA) for Dapper Dayo and "Jose" (7iZ1bFUofSK6GtL04cm0) for Tico Rico. Made with the model `eleven_v4` on tone's own paid plan, which is what lets it be used outside personal projects. Don't make lines for Soul on a free plan.
- Several lines were said in one go, with `[long pause]` between them and a word for the mood in front, such as `[mischievously]`. `cut.py <file.wav> <folder> <ids>` cuts them apart in the quiet between, and checks every word that was heard against `lines.js`. `fxe.sh <from> <to>` only trims and evens out.
- Tico then goes through `tight.sh <from> <to>`: no quiet longer than 0.2 s inside a line, and a tenth faster at the same pitch. tone picked that pace.
- That sounded like a microphone to tone (thin low end, a lot between 600 and 4000 Hz, and the leveling and the stretching on top). So the finished Tico is made again from the untouched cuts: `remake.py` writes down which stretches of each cut were used, and `smooth.sh A <folder>` joins them softly, fills out the low end, takes the phone middle and the hard edge down, and evens it out gently, with every word at the same moment as before, so the lips still fit. `A` is smooth, `B` is smoother still. Pack it with `RATE=32000 KBIT=80k`.
- Dayo's name is written `/ˈdajo/` so it's said right.

## Lips and hands
`align.py LINES|DAYO|ROUGH <folder> <out.json>` finds when every written word is said, and when the lips meet for an m, a b or a p. `pack.py LINES|DAYO|ROUGH <folder> <file.js> '<name>' '<how it was made>' <that json>` puts all lines of one kind in one sound with those moments beside it. `client/street/telling.js` does the rest by itself for any new line: the mouth's shape comes from the sound, and the hands from the words. `node tools/street-talk.mjs` draws a line as a strip of pictures or films it.

Dayo's rude lines and what he says to Tico (`ROUGH`) are a sound of their own, `rough-voice.js`, so nobody who didn't say yes to 18 or older ever fetches them.

## The free way to make either of them
Kokoro-82M (by hexgrad, Apache-2.0), through the npm packages kokoro-js 1.2.1 (Apache-2.0) and phonemizer (Apache-2.0). It's a computer voice and nobody's in particular: no real person was recorded or imitated.

- Tico is a Dominican papi from New York, so his lines run English and Spanish together. `street-voice/tico.mjs` has them with the Spanish parts between `{ }`. `papi.mjs` says the English parts in American English and turns the Spanish into sounds the way it's spoken in Santo Domingo (a soft or silent s at the end of a syllable, an n at the back, a melted d). The voice is a blend of Kokoro's `em_alex` (Spanish, 55%) and `am_fenrir` (American, 45%), a little quicker than usual: `node papi.mjs 'em_alex*0.55+am_fenrir*0.45' 1.1 raw`.
- Dayo used to be Kokoro's `bm_fable` at 1.04, from the words in `client/street/lines.js`: `node dayo.mjs bm_fable 1.04 raw <ids>`. No accent is spelled into his lines.
- `fx.sh` only trims, evens out and warms the sound a little. An earlier Tico had a lowered pitch and short echoes, and that is what made him sound like a robot.
- `pack.py LINES <folder> client/street/voice.js 'Tico Rico'` and `pack.py DAYO <folder> client/street/dayo-voice.js 'Dapper Dayo'` put all lines of one person in one sound with a list of where each starts.
- To use a real person instead: record every line as `<id>.wav`, run the same `pack.py`, and nothing else has to change.

The scripts expect the model and the voices beside them (`models/`, `node_modules/`), and a copy of `lines.js` as `lines.mjs`. They aren't needed to build or run Soul.
