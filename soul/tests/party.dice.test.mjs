// Cee-lo: what three dice are worth, who takes a round, and whole games with every number of players.
import test from 'node:test';
import assert from 'node:assert/strict';
import { Ceelo, worth } from '../server/games/ceelo.mjs';
import { table, at, run, wrong, T } from './party.help.mjs';

/** Dice that fall as written, three to a throw. */
const loaded = text => { const list = text.split(' ').map(t => [...t].map(Number)); return () => list.shift() ?? [4, 5, 6]; };
const play = (people, throws, options = {}) => table(Ceelo, people, { players: people.length, target: 1, ...options }, { dice: loaded(throws) });
const roll = (t, user) => { t.act(user, { move: 'roll' }, T); for (let i = 0; i < 3 && t.then; ++i) t.tick(T); };

test('what three dice are worth', () => {
  const order = [[1, 2, 3], [2, 2, 1], [5, 5, 2], [1, 1, 6], [1, 1, 1], [6, 6, 6], [4, 5, 6]].map(worth);
  assert.deepEqual(order, [...order].sort((a, b) => a - b)); assert.equal(new Set(order).size, order.length);
  assert.equal(worth([6, 4, 5]), worth([4, 5, 6])); assert.equal(worth([3, 1, 2]), worth([1, 2, 3])); assert.equal(worth([3, 6, 3]), 6);
  for (const none of [[1, 2, 4], [2, 4, 6], [1, 5, 6], [2, 3, 4]]) assert.equal(worth(none), null);
});
test('the highest point takes it, after everybody has thrown', () => {
  const t = play(['a', 'b', 'c'], '334 115 662'); assert.equal(t.turn, at(t, 'a')); roll(t, 'a'); assert.equal(t.turn, at(t, 'b')); roll(t, 'b'); roll(t, 'c'); assert.equal(t.running, false); assert.deepEqual(t.last.winners, [at(t, 'b')]);
});
test('dice that make nothing are thrown again by the same person', () => { const t = play(['a', 'b'], '124 235 663 112'); roll(t, 'a'); assert.equal(t.turn, 0); roll(t, 'a'); assert.equal(t.turn, 0); roll(t, 'a'); assert.equal(t.turn, 1); roll(t, 'b'); assert.deepEqual(t.last.winners, [0]); });
test('4-5-6 takes the round at once', () => { const t = play(['a', 'b', 'c'], '665 456'); roll(t, 'a'); roll(t, 'b'); assert.equal(t.running, false); assert.deepEqual(t.last.winners, [1]); });
test('1-2-3 is out, and the last one left has won without throwing', () => { const t = play(['a', 'b'], '123'); roll(t, 'a'); assert.equal(t.running, false); assert.deepEqual(t.last.winners, [1]); });
test('the same score throws again, only those who had it', () => {
  const t = play(['a', 'b', 'c'], '664 114 113 225 221'); for (const u of ['a', 'b', 'c']) roll(t, u); assert.equal(t.running, true); assert.equal(t.turn, 0); roll(t, 'a'); assert.equal(t.turn, 1); roll(t, 'b'); assert.deepEqual(t.last.winners, [0]);
});
test('first to three rounds', () => { const t = play(['a', 'b'], '456 456 456 456 456 456', { target: 3 }); let rounds = 0; run(t, () => !t.running || ++rounds > 99); assert.equal(Math.max(...t.last.scores), 3); assert.equal(t.last.scores[t.last.winners[0]], 3); });
test('nobody throws for somebody else, or twice while dice are rolling', () => {
  const t = table(Ceelo, ['a', 'b'], { players: 2 }, { dice: loaded('124 124'), pace: 1 }); wrong(409, () => t.act('b', { move: 'roll' }, T)); t.act('a', { move: 'roll' }, T); wrong(409, () => t.act('a', { move: 'roll' }, T + 10)); wrong(400, () => { t.tick(T + 9000); t.act('a', { move: 'win' }, T + 9000); });
});
test('whole games with every number of players, for chips, and no chips appear or go missing', () => {
  for (const players of [2, 3, 4, 5, 6]) for (let people = 1; people <= players; ++people) for (const stake of [0, 50]) {
    const names = 'abcdef'.slice(0, people).split(''), t = table(Ceelo, names, { players, stake }); run(t, () => !t.running); const { winners, change } = t.last; assert.equal(winners.length, 1); assert.equal(t.chips.games.length, people);
    if (stake) { assert.equal(change.reduce((n, c) => n + c, 0), 0); names.forEach(u => assert.deepEqual(t.chips.of(u), { balance: 1000 + change[at(t, u)], held: 0 })); }
  }
});
