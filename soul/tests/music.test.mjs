// The DJ booth's rules on a real server, and the sound of a record under a hand.
import test from 'node:test';
import assert from 'node:assert/strict';
import { Deck, stroke } from '../client/sound/deck.js';
import { tempoOf } from '../client/sound/tempo.js';
import { beat, wav, RATE } from './beats.mjs';
import { soul, port, ok, denied, join, Client } from './sports.help.mjs';

const sound = tone => wav(beat(90, 1, 0, tone)), send = (who, name, raw, place = 'crate') => ok('POST', `/music/tracks?place=${place}&name=${encodeURIComponent(name)}`, who, undefined, raw);
const fetched = async (who, track) => (await fetch(`http://127.0.0.1:${port}/api/music/tracks/${track}`, { headers: { authorization: 'Bearer ' + who.token } })).status;
const booth = (c, what, more) => c.say({ t: 'booth', do: what, ...more }), all = c => c.next(m => m.t === 'booth' && m.what === 'all'), wrong = c => c.next(m => m.t === 'error');

test('a crate: only sound, no doubles, limits kept, and it’s its owner’s', async () => {
  const [ana, ben] = [await join('CrateAna'), await join('CrateBen')], one = await send(ana, 'Corner_Store.wav', sound(55));
  assert.equal(one.name, 'Corner Store'); assert.equal((await send(ana, 'Again.wav', sound(55))).id, one.id, 'the same sound twice is one track');
  await denied(415, 'POST', '/music/tracks?place=crate&name=virus.exe', ana, undefined, Buffer.from('MZ')); await denied(400, 'POST', '/music/tracks?place=elsewhere&name=a.wav', ana, undefined, sound(60));
  assert.equal(await fetched(ana, one.id), 200); assert.equal(await fetched(ben, one.id), 404); await denied(404, 'DELETE', `/music/tracks/${one.id}`, ben);
  const { most } = soul.music.tracks, was = { ...most }; most.count = 1; await denied(409, 'POST', '/music/tracks?place=crate&name=b.wav', ana, undefined, sound(70)); Object.assign(most, was, { track: 1000 }); await denied(413, 'POST', '/music/tracks?place=crate&name=b.wav', ana, undefined, sound(70)); Object.assign(most, was);
  assert.equal((await ok('GET', '/music/crate', ben)).tracks.length, 0); await ok('DELETE', `/music/tracks/${one.id}`, ana); assert.equal((await ok('GET', '/music/crate', ana)).tracks.length, 0);
  assert.equal(await fetched(ana, one.id), 404);
});

test('one person on the decks, and everybody in the room follows', async () => {
  const [ana, ben, cy] = [await join('DeckAna'), await join('DeckBen'), await join('DeckCy')], track = await send(ana, 'Brick.wav', sound(65)), a = await new Client(ana).open('club'), b = await new Client(ben).open('club'), c = await new Client(cy).open('beats');
  booth(a, 'load', { deck: 0, track: track.id }); assert.equal((await wrong(a)).error, 'Step up to the decks first.');
  booth(a, 'take'); assert.equal((await all(b)).dj.id, ana.id); booth(b, 'take'); assert.match((await wrong(b)).error, /DeckAna is on the decks/);
  booth(a, 'load', { deck: 0, track: track.id }); assert.equal((await all(b)).decks[0].track.name, 'Brick'); assert.equal(await fetched(ben, track.id), 200, 'heard here'); assert.equal(await fetched(cy, track.id), 404, 'not in another room');
  booth(a, 'know', { track: track.id, seconds: 1, bpm: 90, first: 0 }); const known = await b.next(m => m.t === 'booth' && m.decks?.[0].track?.bpm === 90); assert.equal(known.decks[0].track.seconds, 1);
  booth(a, 'deck', { deck: 0, playing: true, pos: 99, at: Date.now(), rate: 9 }); const line = await b.next(m => m.what === 'deck'); assert.equal(line.pos, 1); assert.equal(line.rate, 2); assert.equal(line.playing, true);
  booth(a, 'spin', { deck: 0, e: [[Date.now(), 0.5], ['x', 1], [Date.now() - 60000, 2], [Date.now(), -90]] }); const spin = await b.next(m => m.what === 'spin'); assert.deepEqual(spin.e.map(p => p[1]), [0.5, -5]);
  booth(a, 'mix', { level: [4, -1], cross: 9, eq: [[-7, 0, 0], [0, 0, 0]] }); const { mix } = await b.next(m => m.what === 'mix'); assert.deepEqual([mix.level, mix.cross, mix.eq[0][0]], [[1, 0], 1, -1]);
  booth(b, 'mix', { cross: 0 }); await wrong(b); booth(b, 'load', { deck: 1, track: track.id }); await wrong(b);
  booth(b, 'ask'); assert.equal((await a.next(m => m.what === 'ask')).from.name, 'DeckBen'); a.got.length = b.got.length = 0; booth(a, 'give', { to: cy.id }); await wrong(a); booth(a, 'give', { to: ben.id }); assert.equal((await all(b)).dj.id, ben.id);
  assert.ok(!c.got.some(m => m.t === 'booth'), 'the next room hears nothing of it');
  // Somebody else's track can stay on, but only their own can be put on. Taking a track out takes it off the deck.
  b.got.length = 0; booth(b, 'load', { deck: 1, track: track.id }); await wrong(b); await ok('DELETE', `/music/tracks/${track.id}`, ana); assert.equal((await all(b)).decks[0].track, null); assert.equal(await fetched(ben, track.id), 404);
  b.close(); assert.equal((await a.next(m => m.what === 'all' && !m.dj)).dj, null); a.close(); c.close();
});

test('an account that goes takes its music along', async () => {
  const ana = await join('GoneAna'), ben = await join('GoneBen'), track = await send(ana, 'Mine.wav', sound(75)), a = await new Client(ana).open('club'), b = await new Client(ben).open('club');
  booth(a, 'take'); booth(a, 'load', { deck: 1, track: track.id }); await b.next(m => m.decks?.[1].track); await ok('DELETE', '/me', ana, { password: 'correct horse' });
  await b.next(m => m.t === 'booth' && m.what === 'all' && !m.decks[1].track); assert.equal(soul.store.get('SELECT COUNT(*) AS n FROM music_tracks WHERE by = ?', ana.id).n, 0); b.close();
});

const played = (deck, frames, from = 0) => { const l = new Float32Array(frames), r = new Float32Array(frames); for (let i = 0; i + 128 <= frames; i += 128) deck.render(l.subarray(i, i + 128), r.subarray(i, i + 128), from + i); return l; };
const sine = (hz, secs) => { const x = new Int16Array(RATE * secs); for (let i = 0; i < x.length; ++i) x[i] = Math.round(Math.sin(2 * Math.PI * hz * i / RATE) * 16000); return [x, x]; };
const steepest = x => { let m = 0; for (let i = 1; i < x.length; ++i) m = Math.max(m, Math.abs(x[i] - x[i - 1])); return m; }, turns = x => { let n = 0; for (let i = 1; i < x.length; ++i) if (x[i - 1] < 0 && x[i] >= 0) ++n; return n; };

test('a deck plays at speed, scratches there and back, and jumps without a click', () => {
  const deck = new Deck(RATE); deck.load(sine(200, 4)); deck.points([[1, 0, 1, true]], true); const x = played(deck, RATE); assert.ok(Math.abs(turns(x) - 200) <= 1); const smooth = steepest(x);
  deck.points([[RATE, 2.00137, 1, true]], true); assert.ok(steepest(played(deck, RATE / 2, RATE)) < smooth * 2.2, 'a jump fades over');
  const fast = new Deck(RATE); fast.load(sine(200, 4)); fast.points([[1, 0, 1.5, true]], true); assert.ok(Math.abs(turns(played(fast, RATE)) - 300) <= 2);
  const hand = new Deck(RATE); hand.load(sine(200, 4)); hand.points([[1, 1, 0, true]], true); assert.equal(turns(played(hand, 12800)), 0, 'a held record is silent');
  hand.points([...stroke(12800, 1, 0.25, 0.12, RATE), ...stroke(12800 + RATE * 0.12, 1.25, -0.25, 0.12, RATE)]); const scratch = played(hand, 25600, 12800); assert.ok(turns(scratch) > 60, 'it sounds while it moves'); assert.ok(Math.abs(hand.p / RATE - 1) < 0.002, 'and it’s back where it was'); assert.ok(Math.abs(scratch.at(-1)) < 1e-3);
});

test('the tempo and the first beat are found, also under a long bass note', () => {
  for (const tone of [41, 55]) for (const bpm of [70, 78.5, 85, 94, 101, 130]) { const got = tempoOf(beat(bpm, 60, 0.2, tone), RATE); assert.ok(Math.abs(got.bpm - bpm) < 0.1, `${bpm} over ${tone} Hz came out as ${got.bpm}`); assert.ok(Math.abs(got.first - 0.2) < 0.012, `${bpm} starts at ${got.first}`); }
  assert.equal(tempoOf(new Float32Array(RATE * 20), RATE), null, 'silence has none');
});
