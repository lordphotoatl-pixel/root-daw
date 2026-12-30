// What making music brings, on a real server: counted once each and not without end, kept by the server, and never taken away.
import test from 'node:test';
import assert from 'node:assert/strict';
import { beat, wav } from './beats.mjs';
import { REWARDS, ITEMS, cleanLayout, rewardFor } from '../server/layout.mjs';
import { DAILY } from '../server/music/rewards.mjs';
import { soul, ok, denied, join, Client } from './sports.help.mjs';

const DAY = 86400000, did = (...a) => soul.music.rewards.did(...a), clock = at => { soul.settings.now = at ? () => at : undefined; };

test('every reward can be earned, and is a thing the world knows', () => {
  for (const r of REWARDS) { assert.ok(DAILY[r.key] > 0, r.id); const [item] = cleanLayout({ items: [{ k: r.k, f: r.f, x: 1, z: 1, r: 0 }] }).items; assert.equal(rewardFor(item)?.id, r.id); }
  assert.equal(new Set(REWARDS.map(r => r.id)).size, REWARDS.length); for (const k of ITEMS) assert.equal(rewardFor({ k }), null, `${k} was everybody’s already`); assert.equal(cleanLayout({ items: [{ k: 'drums', f: 'diamond' }] }).items[0].f, undefined);
});

test('a beat that’s kept brings the first one, and the studio takes it only from then on', async () => {
  const ana = await join('GoldAna'), room = await ok('POST', '/studios', ana, { name: 'Gold room' }), { layout } = await ok('PATCH', `/studios/${room.id}`, ana, {}), lava = { k: 'lava', x: 1, z: 1, r: 0 };
  assert.deepEqual(await ok('GET', '/music/rewards', ana), { counts: {}, have: [] }); assert.match((await denied(403, 'PATCH', `/studios/${room.id}`, ana, { layout: { ...layout, items: [...layout.items, lava] } })).error, /Lava lamp is still locked. Keep a beat you made/); await denied(403, 'POST', '/studios', ana, { name: 'Sneaky', layout: { items: [lava] } });
  const a = await new Client(ana).open('beats'); a.say({ t: 'jam', do: 'sit', key: 'desk:0' }); await a.next(m => m.t === 'jam' && m.seats?.length); a.say({ t: 'jam', do: 'part', kind: 'drums' }); const { parts: [part] } = await a.next(m => m.t === 'jam' && m.parts?.length); a.say({ t: 'jam', do: 'notes', part: part.id, add: [[0, 0, 1, 100]] }); await a.next(m => m.t === 'jam' && m.what === 'notes');
  await ok('POST', '/music/beats', ana, { room: 'beats', name: 'First' }); const got = await a.next(m => m.t === 'rewards'); assert.deepEqual([got.counts, got.have, got.fresh], [{ beats: 1 }, ['lava'], ['lava']]);
  await ok('POST', '/music/beats', ana, { room: 'beats', name: 'First again' }); assert.equal((await ok('GET', '/music/rewards', ana)).counts.beats, 1, 'the same beat once more is no new beat'); a.close();
  const now = await ok('PATCH', `/studios/${room.id}`, ana, { layout: { ...layout, items: [...layout.items, lava, { ...lava, x: 2 }] } }); assert.equal(now.layout.items.filter(i => i.k === 'lava').length, 2);
});

test('nothing piles up by doing it over and over', async () => {
  const ben = await join('GoldBen'), start = Date.now(); for (let i = 0; i < 40; ++i) did(ben.id, 'voted', `round ${i}`); assert.equal((await ok('GET', '/music/rewards', ben)).counts.voted, DAILY.voted);
  clock(start + DAY); for (let i = 0; i < 40; ++i) did(ben.id, 'voted', 'round 1'); assert.equal((await ok('GET', '/music/rewards', ben)).counts.voted, DAILY.voted, 'one round counts once, on any day'); for (let i = 50; i < 90; ++i) did(ben.id, 'voted', `round ${i}`); clock(); assert.ok((await ok('GET', '/music/rewards', ben)).have.includes('disco'));
  did(ben.id, 'constructor', 'x'); did('nobody', 'beats', 'x'); assert.deepEqual(Object.keys((await ok('GET', '/music/rewards', ben)).counts), ['voted']);
});

test('what stands there already stays, a take counts, and a record says whose it is', async () => {
  const [cy, di] = [await join('GoldCy'), await join('GoldDi')], room = await ok('POST', '/studios', cy, { name: 'Old gold' }), { layout } = await ok('PATCH', `/studios/${room.id}`, cy, {}), cup = { k: 'trophy', x: 1, z: 1, r: 0 };
  soul.store.run('UPDATE studios SET layout = ? WHERE id = ?', JSON.stringify({ ...layout, items: [cup] }), room.id); await ok('PATCH', `/studios/${room.id}`, cy, { layout: { ...layout, items: [{ ...cup, x: 2 }] } }); await denied(403, 'PATCH', `/studios/${room.id}`, cy, { layout: { ...layout, items: [cup, cup] } });
  const take = (seconds, tone) => ok('POST', `/studios/${room.id}/files?name=Take.wav&meta=${encodeURIComponent(JSON.stringify({ take: 'one', seconds }))}`, cy, undefined, wav(beat(90, 1, 0, tone))); await take(1, 50); assert.equal((await ok('GET', '/music/rewards', cy)).counts.takes, undefined, 'too short to be one'); await take(9, 60); await take(9, 60); assert.equal((await ok('GET', '/music/rewards', cy)).counts.takes, 1);
  did(cy.id, 'battlewins', 'one'); await denied(404, 'GET', `/music/rewards/${room.id}`, di); await ok('PATCH', `/studios/${room.id}`, cy, { privacy: 'public' }); const d = await new Client(di).open(room.id); assert.deepEqual(await ok('GET', `/music/rewards/${room.id}`, di), { name: 'GoldCy', premieres: 0, battlewins: 1 }); await denied(404, 'GET', '/music/rewards/club', di); d.close();
});
