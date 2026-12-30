// Darts: where on the board a dart is, counting down to nothing, and whole games with every number of players.
import test from 'node:test';
import assert from 'node:assert/strict';
import { Darts } from '../server/games/darts.mjs';
import { at as spot, middle, spread } from '../client/play/board.js';
import { table, at, run, wrong, T } from './party.help.mjs';

/** Throws that land exactly where they're aimed. */
const straight = { luck: () => [0, 0] };
const start = (people, options = {}, more = straight) => table(Darts, people, { players: Math.max(2, people.length), finish: 'any', ...options }, more);
const hit = (t, user, n, times = 1) => { const [x, y] = middle(n, times); t.act(user, { move: 'throw', x, y }, T); for (let i = 0; i < 3 && t.then; ++i) t.tick(T); };

test('every part of the board is worth what it says', () => {
  for (let n = 1; n <= 20; ++n) for (const times of [1, 2, 3]) { const s = spot(...middle(n, times)); assert.deepEqual([s.n, s.times, s.points], [n, times, n * times]); }
  assert.equal(spot(0, 0).points, 50); assert.equal(spot(0, 0).times, 2); assert.equal(spot(0, 12).points, 25); assert.equal(spot(0, 171).points, 0); assert.equal(spot(0, 165).points, 40);
  assert.equal(spot(0, 103).points, 60); assert.equal(spot(103, 0).points, 18); assert.equal(spot(0, -103).points, 9); assert.equal(spot(-103, 0).points, 33); assert.equal(spot(40, 118).points, 1); assert.equal(spot(-40, 118).points, 5);
});
test('three darts each, taken off what’s left', () => { const t = start(['a', 'b'], { target: 301 }); for (let i = 0; i < 3; ++i) { assert.equal(t.turn, 0); hit(t, 'a', 20, 3); } assert.equal(t.seats[0].left, 121); assert.equal(t.turn, 1); assert.equal(t.seats[1].left, 301); });
test('going too far gives the whole turn back', () => { const t = start(['a', 'b'], { target: 301 }); t.seats[0].left = 50; t.seats[0].before = 50; hit(t, 'a', 20); hit(t, 'a', 20, 3); assert.equal(t.seats[0].left, 50); assert.equal(t.turn, 1); });
test('exactly nothing left wins', () => { const t = start(['a', 'b'], { target: 301 }); t.seats[0].left = t.seats[0].before = 40; hit(t, 'a', 20); hit(t, 'a', 20); assert.equal(t.running, false); assert.deepEqual(t.last.winners, [0]); });
test('finishing on a double: anything else at the end is too far, and so is leaving one', () => {
  const t = start(['a', 'b'], { target: 301, finish: 'double' }); t.seats[0].left = t.seats[0].before = 40; hit(t, 'a', 20); hit(t, 'a', 20); assert.equal(t.running, true); assert.equal(t.seats[0].left, 40); assert.equal(t.turn, 1);
  t.seats[1].left = t.seats[1].before = 21; hit(t, 'b', 20); assert.equal(t.seats[1].left, 21); assert.equal(t.turn, 0); hit(t, 'a', 20, 2); assert.deepEqual(t.last.winners, [0]);
});
test('a steady hand is worth something, but not for ever', () => { assert.ok(spread(1.1) < spread(0) / 2.5); assert.ok(spread(4) > spread(1.1) * 2); assert.ok(spread(99) <= spread(0)); });
test('how long somebody held it is measured here, not said by their page', () => {
  const far = held => { let seen; const t = start(['a', 'b'], { target: 301 }, { luck: r => { seen = r; return [0, 0]; } }); t.act('a', { move: 'steady' }, T); t.act('a', { move: 'throw', x: 0, y: 0, held: 1.1 }, T + held); return seen; }; assert.equal(far(1100), spread(1.1)); assert.equal(far(5), spread(0.005));
});
test('nonsense is refused, and only whoever’s turn it is throws', () => { const t = start(['a', 'b']); wrong(409, () => t.act('b', { move: 'throw', x: 0, y: 0 }, T)); for (const m of [{ move: 'throw' }, { move: 'throw', x: NaN, y: 0 }, { move: 'throw', x: 9999, y: 0 }, { move: 'throw', x: '1', y: {} }, { move: 'aim' }]) wrong(400, () => t.act('a', m, T)); });
test('whole games with every number of players and both ways to finish', () => {
  for (const players of [2, 3, 4, 5, 6]) for (let people = 1; people <= players; ++people) for (const finish of ['any', 'double']) { const names = 'abcdef'.slice(0, people).split(''), t = table(Darts, names, { players, finish, stake: 10 }); run(t, () => !t.running); assert.equal(t.last.winners.length, 1); assert.equal(t.last.scores[t.last.winners[0]], 0); assert.equal(t.last.change.reduce((n, c) => n + c, 0), 0); assert.ok(names.every(u => t.chips.of(u).held === 0 && at(t, u) >= 0)); }
});
