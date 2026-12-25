// Lamps, televisions, drinks and pinball on a real server.
import test from 'node:test';
import assert from 'node:assert/strict';
import { Pinball, PIVOT, CODE } from '../client/play/pinball.js';
import { soul, ok, join, wait, Client } from './sports.help.mjs';

const props = c => c.next(m => m.t === 'props'), wrong = c => c.next(m => m.t === 'error'), pin = (c, what) => c.next(m => m.t === 'pin' && m.do === what);
/** Plays a whole table by itself: every button at its moment. */
function robot(seed, most = 480 * 240) {
  const g = new Pinball(seed), e = [], until = [0, 0]; let pull = 0; const press = code => { e.push([g.tick, code]); g.input(code); };
  while (!g.over && g.tick < most) {
    if (g.ready && !pull) { press(CODE.pull); pull = g.tick + 150 + g.ball * 60; } if (pull && g.tick >= pull) { press(CODE.launch); pull = 0; }
    for (const s of [0, 1]) { const px = PIVOT[s][0], near = g.y > 82 && g.y < 89 && g.vy > -20 && (s ? g.x < px - 3 && g.x > 23.5 : g.x > px + 3 && g.x < 21.5); if (near && !until[s]) { until[s] = g.tick + 90; press(s ? 3 : 1); } else if (until[s] && g.tick > until[s]) { until[s] = 0; press(s ? 4 : 2); } }
    g.step(); assert.ok(g.x > -1 && g.x < 51 && g.y > -1 && g.y < 104, `the ball stays on the table: ${g.x} ${g.y}`);
  } return { g, e };
}

test('the same buttons at the same moments give the same game, and every game ends', () => {
  let points = 0; const seen = new Set(); for (let seed = 1; seed <= 40; ++seed) { const { g, e } = robot(seed); assert.ok(g.over, `game ${seed} ends`); points += g.score; for (const [what] of g.events) seen.add(what); const again = new Pinball(seed); let used = 0; for (let t = 37; !again.over && t < g.tick + 100; t += 37) used = again.run(e, t, used); assert.equal(again.score, g.score); assert.equal(again.tick, g.tick); }
  assert.ok(points > 40000); for (const what of ['launch', 'bumper', 'sling', 'drop', 'soul', 'lane', 'hole', 'drain', 'saved', 'over', 'jackpot', 'times']) assert.ok(seen.has(what), `${what} happens`);
});

test('lamps, signs and televisions: everybody sees it, nonsense is refused, and an empty room forgets', async () => {
  const [ana, ben] = [await join('LampAna'), await join('LampBen')], a = await new Client(ana).open('club'), b = await new Client(ben).open('club');
  a.say({ t: 'prop', do: 'switch', key: 'neon:0', on: false }); assert.deepEqual((await props(b)).off, ['neon:0']); a.say({ t: 'prop', do: 'tv', key: 'tv:0', show: 'waves' }); assert.deepEqual((await props(b)).tv, { 'tv:0': 'waves' });
  for (const bad of [{ do: 'switch', key: 'door:0' }, { do: 'switch', key: 'lamp:0; drop' }, { do: 'tv', key: 'tv:0', show: 'http://x' }, { do: 'constructor' }, {}]) { a.say({ t: 'prop', ...bad }); await wrong(a); }
  const cy = await new Client(await join('LampCy')).open('club'); assert.deepEqual((await props(cy)).off, ['neon:0'], 'who comes later sees it too'); b.say({ t: 'prop', do: 'switch', key: 'neon:0', on: true }); assert.deepEqual((await a.next(m => m.t === 'props' && !m.off.length)).off, []);
  a.say({ t: 'prop', do: 'hold', what: 'tea' }); assert.equal((await b.next(m => m.t === 'person' && m.person.id === ana.id)).person.hold, 'tea'); a.say({ t: 'prop', do: 'hold', what: 'gold' }); assert.equal((await b.next(m => m.t === 'person' && m.person.id === ana.id)).person.hold, null);
  for (const c of [a, b, cy]) c.close(); await wait(200); const d = await new Client(ana).open('club'); await wait(150); assert.ok(!d.got.some(m => m.t === 'props')); d.close();
});

test('in somebody’s studio, listeners look but don’t touch, and moving the furniture starts afresh', async () => {
  const [ana, ben] = [await join('RoomAna'), await join('RoomBen')], home = ana.home ?? (await ok('GET', '/me', ana)).studios[0].id, s = await ok('GET', `/studios/${home}`, ana); await ok('PATCH', `/studios/${home}`, ana, { privacy: 'public' });
  const a = await new Client(ana).open(home), b = await new Client(ben).open(home); b.say({ t: 'prop', do: 'switch', key: 'lamp:0', on: false }); assert.match((await wrong(b)).error, /not touch/); b.say({ t: 'prop', do: 'hold', what: 'coffee' }); assert.equal((await a.next(m => m.t === 'person' && m.person.id === ben.id)).person.hold, 'coffee');
  a.say({ t: 'prop', do: 'switch', key: 'lamp:0', on: false }); assert.equal((await props(b)).off.length, 1); const layout = (s.studio ?? s).layout; await ok('PATCH', `/studios/${home}`, ana, { layout: { ...layout, items: layout.items.slice(1) } }); assert.equal((await props(b)).off.length, 0); a.close(); b.close();
});

test('pinball: one player to a machine, others follow it live, and the score is the server’s own', async () => {
  const [ana, ben] = [await join('PinAna'), await join('PinBen')], a = await new Client(ana).open('arcade'), b = await new Client(ben).open('arcade'); a.say({ t: 'pin', do: 'start', key: 'tv:0' }); await wrong(a);
  a.say({ t: 'pin', do: 'start', key: 'pinball:0' }); const { seed } = await pin(a, 'on'); assert.equal((await pin(b, 'on')).by.name, 'PinAna'); b.say({ t: 'pin', do: 'start', key: 'pinball:0' }); assert.match((await wrong(b)).error, /PinAna is playing/);
  // The clock is turned back, so a whole game fits in a moment.
  const g = soul.pinball.at(a.who.home ? 'arcade' : 'arcade', 'pinball:0'); g.began -= 3600000; const { g: game, e } = robot(seed); const watching = new Pinball(seed); let used = 0; const list = [];
  for (let t = 0, i = 0; t < game.tick;) { t = Math.min(game.tick, t + 4000); const part = []; while (i < e.length && e[i][0] <= t) part.push(e[i++]); a.say({ t: 'pin', do: 'e', key: 'pinball:0', tick: t, e: part }); const m = await b.next(o => o.t === 'pin' && o.do === 'e'); list.push(...m.e); used = watching.run(list, m.tick, used); }
  const over = await pin(b, 'over'); assert.equal(over.score, game.score); assert.equal(watching.score, game.score); assert.equal(over.top[0].name, 'PinAna'); assert.equal(over.top[0].score, game.score);
  // Making things up ends the game without a score.
  a.say({ t: 'pin', do: 'start', key: 'pinball:1' }); await pin(b, 'off'); await b.next(m => m.do === 'on' && m.key === 'pinball:1'); a.say({ t: 'pin', do: 'e', key: 'pinball:1', tick: 480 * 60, e: [] }); assert.equal((await b.next(m => m.do === 'off' && m.key === 'pinball:1')).key, 'pinball:1', 'nobody is ahead of the clock');
  for (const bad of [[[5, 1], [2, 1]], [[1, 99]], [['1', 1]], [[900, 1]], ['x']]) { a.say({ t: 'pin', do: 'start', key: 'pinball:1' }); await b.next(m => m.do === 'on' && m.key === 'pinball:1'); a.say({ t: 'pin', do: 'e', key: 'pinball:1', tick: 400, e: bad }); await b.next(m => m.do === 'off' && m.key === 'pinball:1'); }
  a.say({ t: 'pin', do: 'start', key: 'pinball:1' }); await b.next(m => m.do === 'on' && m.key === 'pinball:1'); a.say({ t: 'pin', do: 'e', key: 'pinball:1', tick: 100, e: [[3, 5]] }); const c = await new Client(await join('PinCy')).open('arcade'), late = await pin(c, 'on'); assert.deepEqual([late.tick, late.e], [100, [[3, 5]]], 'who comes later catches up'); a.close(); await b.next(m => m.do === 'off' && m.key === 'pinball:1'); b.close(); c.close();
  assert.equal(soul.store.get('SELECT COUNT(*) AS n FROM pinball').n, 1); await ok('POST', '/me/delete', ana, { password: 'correct horse' }).catch(() => ok('DELETE', '/me', ana, { password: 'correct horse' })); assert.equal(soul.store.get('SELECT COUNT(*) AS n FROM pinball').n, 0);
});
