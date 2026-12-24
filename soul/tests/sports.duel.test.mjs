// Games between two people on a real server.
import test from 'node:test';
import assert from 'node:assert/strict';
import { Client, join, ok, pair, soul, start, wait } from './sports.help.mjs';

test('two people play a real 1 on 1 over the network, from invitation to final score', async () => {
  const [a, b] = await pair('Ana', 'Ben');
  a.game('make', { size: 1, target: 7 });
  const { game } = await a.next(m => m.what === 'lobby'); assert.match(game.code, /^[A-Z2-9]{6}$/);
  assert.ok(!(await ok('GET', '/sports', b.who)).games.length, 'a private game isn’t listed');
  b.game('join', { code: 'NOPE22' }); assert.equal((await b.next(m => m.t === 'error')).of, 'game');
  b.game('join', { code: game.code.toLowerCase() }); await b.news('lobby');
  b.game('start'); await b.next(m => m.t === 'error');
  a.auto(); b.auto(); b.team = 1; a.game('start');
  assert.equal((await b.news('start')).players.length, 2);
  const [one, two] = await Promise.all([a.news('over', 80000), b.news('over', 80000)]);
  assert.deepEqual(one.score, two.score); assert.ok(Math.max(...one.score) >= 7);
  assert.equal(one.results[a.who.id].won, one.winner === 0); assert.equal(one.results[a.who.id].line.points, one.score[0]);
  assert.ok(a.events.some(e => e.what === 'score') && a.events.some(e => e.what === 'windup'));
  assert.equal(soul.store.all('SELECT * FROM sports_played WHERE user = ?', a.who.id).length, 1);
  a.close(); b.close();
});
test('nobody can move, score or shoot by just saying so', async () => {
  const [a, b] = await pair('Cheat1', 'Cheat2');
  a.game('make'); b.game('join', { code: (await a.news('lobby')).game.code }); await b.news('lobby'); a.game('start'); await b.news('start'); await wait(3300);
  const g = soul.sports.games.in.get(a.who.id).play, p = g.players.get(a.who.id), x = p.x;
  a.game('input', { x: 1e9, z: NaN, sprint: true, energy: 100 }); await wait(200); assert.ok(Math.abs(p.x - x) < 2.5, 'only as fast as legs go');
  for (const m of [{ do: 'score' }, { do: 'act', act: 'constructor' }, { do: '__proto__' }, { do: 'act', act: 'move', kind: '__proto__' }, { do: 'act', act: 'release', held: 620 }]) a.say({ t: 'game', ...m });
  await wait(150); assert.deepEqual(g.score, [0, 0]); a.close(); b.close();
});
test('leaving a ranked game loses it, and a dropped line gets time to come back', async () => {
  const [a, b] = await pair('Quit1', 'Quit2');
  a.game('look', { ranked: true }); b.game('look', { ranked: true }); await a.news('start'); await b.news('start');
  a.socket.terminate(); await wait(200);
  const again = await new Client(a.who).open(); assert.equal((await again.news('start')).players.length, 2);
  assert.ok(soul.sports.games.in.get(a.who.id));
  again.game('quit'); const over = await b.news('over'); assert.equal(over.results[b.who.id].won, true); assert.ok(over.results[a.who.id].rating < 0); assert.equal(over.results[b.who.id].xp, 0, 'a game that never happened pays nothing');
  again.close(); b.close();
});
test('HORSE over the network, and shooting around', async () => {
  const [a, b] = await pair('Horse1', 'Horse2'); a.game('make', { mode: 'horse', word: 'PIG' }); b.game('join', { code: (await a.news('lobby')).game.code }); await b.news('lobby'); a.game('start'); await b.news('start');
  await wait(200); assert.equal(a.picture.horse.word, 'PIG'); assert.equal(a.picture.horse.turn, a.who.id); b.game('act', { act: 'shoot' }); await wait(100); assert.ok(!b.events.some(e => e.what === 'windup'), 'not their turn');
  a.game('act', { act: 'shoot' }); await wait(150); assert.ok(a.events.some(e => e.what === 'windup')); b.game('quit'); assert.equal((await a.news('over')).winner, a.who.id);
  a.game('shootaround'); await a.news('start'); b.game('shootaround'); await b.news('start'); await wait(150); assert.equal(b.picture.b.length, 2); b.game('quit'); await wait(150); assert.equal(a.picture.b.length, 1); a.close(); b.close();
});
