// Matchmaking, full teams, watching and computer players on a real server.
import test from 'node:test';
import assert from 'node:assert/strict';
import { Client, join, nearly, ok, pair, soul, start, wait } from './sports.help.mjs';

test('ranked matchmaking puts people together, moves ratings, and pays once', async () => {
  const [a, b] = await pair('Rank1', 'Rank2');
  a.game('look', { ranked: true }); await a.news('looking'); b.game('look', { ranked: true });
  assert.equal((await a.news('start')).game.ranked, true); await b.news('start'); await wait(3200);
  nearly(a.who.id); a.auto(); b.auto(); b.team = 1;
  const over = await a.news('over', 50000), [w, l] = over.results[a.who.id].won ? [a, b] : [b, a];
  assert.ok(over.results[w.who.id].rating > 0 && over.results[l.who.id].rating < 0); assert.ok(over.results[w.who.id].xp > over.results[l.who.id].xp || over.results[w.who.id].xp >= 80);
  const page = await ok('GET', '/sports', w.who); assert.equal(page.rank.name, 'Unranked'); assert.equal(page.rank.left, 4); assert.equal(page.stats.wins, 1); assert.ok(page.xp > 0);
  a.close(); b.close();
});
test('a 5 on 5 with ten connections, watched by an eleventh', async () => {
  const people = await Promise.all(Array.from({ length: 11 }, (_, i) => join(`Ten${i}`))), clients = await Promise.all(people.map(p => new Client(p).open())), fan = clients.pop();
  clients[0].game('make', { size: 5, court: 'full', open: true, minutes: 3 }); const { game } = await clients[0].news('lobby');
  for (const c of clients.slice(1)) c.game('join', { id: game.id });
  await clients[0].next(m => m.what === 'lobby' && m.game.people.length === 10);
  const sides = Object.fromEntries((await ok('GET', '/sports', fan.who)).games[0].people.map(p => [p.id, p.team])); assert.equal(Object.values(sides).filter(t => t === 0).length, 5);
  for (const c of clients) { c.auto(); c.team = sides[c.who.id]; }
  clients[0].game('start'); await clients[9].news('start'); fan.game('watch', { id: game.id }); assert.equal((await fan.news('start')).watching, true);
  await wait(3300); let pictures = 0, bytes = 0; const heard = data => { ++pictures; bytes += data.length; }; fan.socket.on('message', heard); await wait(4000); fan.socket.off('message', heard);
  assert.ok(pictures / 4 >= 13 && pictures / 4 <= 31, `${pictures / 4} pictures a second`); assert.ok(bytes / pictures < 1500, `${bytes / pictures} bytes each`); assert.equal(fan.picture.p.length, 10);
  const before = fan.picture.p[0]; fan.game('input', { x: 1, z: 0 }); fan.game('act', { act: 'shoot' }); assert.equal(fan.picture.p.length, 10); assert.ok(before);
  soul.sports.games.in.get(clients[0].who.id).play.clock = 1; soul.sports.games.in.get(clients[0].who.id).play.score = [24, 2];  // more than a three at the buzzer can turn round
  const over = await fan.news('over', 12000); assert.equal(over.winner, 0); assert.equal(Object.keys(over.results).length, 10); clients.concat(fan).forEach(c => c.close());
});
test('computer players fill a game, and beating them is worth little', async () => {
  const a = await new Client(await join('Solo')).open(); a.game('make', { size: 3, bots: true }); await a.news('lobby'); a.game('start');
  assert.equal((await a.news('start')).players.filter(p => p.bot).length, 5); await wait(3200); nearly(a.who.id, 19); a.auto();
  const over = await a.news('over', 55000), r = over.results[a.who.id]; assert.ok(r.xp <= 50, String(r.xp)); assert.equal((await ok('GET', '/sports', a.who)).stats.wins, undefined); a.close();
});
