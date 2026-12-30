// Bowling: the pins, the score sheet, and whole games with every number of players.
import test from 'node:test';
import assert from 'node:assert/strict';
import { LANE, SPOTS, Throw, aimed } from '../client/play/lane.js';
import { Bowling, sheet } from '../server/games/bowling.mjs';
import { table, run, wrong, T } from './party.help.mjs';

const bowl = (shot, pins = [...Array(10).keys()]) => new Throw({ ...aimed({ x: 0, a: 0, power: 0.7, spin: 0, ...shot }), pins }).end();
test('ten pins in a triangle, a foot apart', () => { assert.equal(SPOTS.length, 10); SPOTS.forEach((p, i) => SPOTS.slice(i + 1).forEach(q => assert.ok(Math.hypot(p.x - q.x, p.z - q.z) > 0.304))); assert.ok(SPOTS.every(p => Math.abs(p.x) < LANE.w && p.z >= LANE.l)); });
test('the same ball knocks over the same pins everywhere', () => { const a = bowl({ x: 0.2, spin: 0.5, a: -0.1 }), b = bowl({ x: 0.2, spin: 0.5, a: -0.1 }); assert.deepEqual([a.down, a.time], [b.down, b.time]); assert.ok(a.time < 8); });
test('down the middle takes some, the gutter takes none, and one pin alone can be picked off', () => {
  assert.ok(bowl({}).down.length >= 4); assert.deepEqual(bowl({ a: 1 }).down, []); assert.equal(bowl({ a: 1 }).gutter, true); assert.deepEqual(bowl({ x: 0 }, [0]).down, [0]); assert.deepEqual(bowl({ x: 0 }, [6]).down, []);
  for (let i = 0; i < 10; ++i) { let got = false; for (let x = -1; x <= 1.001 && !got; x += 0.1) for (let a = -0.5; a <= 0.5 && !got; a += 0.05) got = bowl({ x, a }, [i]).down.length === 1; assert.ok(got, `pin ${i + 1} can’t be hit`); }
});
test('some lines are strikes, most are not, and the ball curves the way it’s turned', () => {
  let strikes = 0, all = 0, sum = 0; for (let x = -1; x <= 1; x += 0.1) for (let a = -0.4; a <= 0.4; a += 0.1) for (const spin of [-0.6, 0, 0.6]) { const n = bowl({ x, a, spin }).down.length; ++all; sum += n; strikes += n === 10; } assert.ok(strikes / all > 0.03 && strikes / all < 0.35, `${strikes} strikes in ${all}, ${sum / all} pins`);
  assert.ok(bowl({ spin: 0.8 }, []).x > 0.1 && bowl({ spin: -0.8 }, []).x < -0.1);
});
test('the score sheet, as on any lane', () => {
  const total = (rolls, frames = 10) => sheet(rolls, frames).at(-1).sum; assert.equal(total(Array(12).fill(10)), 300); assert.equal(total(Array(21).fill(5)), 150); assert.equal(total(Array(10).fill([9, 0]).flat()), 90); assert.equal(total(Array(20).fill(0)), 0); assert.equal(total([10, 7, 3, 9, 0, 10, 0, 8, 8, 2, 0, 6, 10, 10, 10, 8, 1]), 167);
  const open = sheet([10, 3], 5); assert.equal(open[0].sum, null, 'a strike waits for two more'); assert.equal(open.length, 5); assert.deepEqual(sheet([10, 3, 4], 5).slice(0, 3).map(f => f.sum), [17, 24, null]); assert.equal(total([10, 10, 10, 10, 10], 3), 90); assert.equal(total([0, 0, 0, 0, 5, 5, 10], 3), 20);
  assert.deepEqual(sheet([10, 5, 5, 0, 10, 3, 0], 5).map(f => f.marks.join('')), ['X', '5/', '-/', '3-', '']);
});
const start = (people, options, more) => table(Bowling, people, { players: people.length, frames: 3, ...options }, more), done = t => { for (let i = 0; i < 4 && t.then; ++i) t.tick(T); };
test('two balls to a frame, or one when they’re all down, and turns go round the two lanes', () => {
  const t = start(['a', 'b', 'c']); assert.equal(t.lane, 0); t.act('a', { move: 'bowl', x: 0, a: 1, power: 0.5, spin: 0 }, T); done(t); assert.equal(t.turn, 0); assert.deepEqual(t.seats[0].rolls, [0]); t.act('a', { move: 'bowl', x: 0, a: 1, power: 0.5, spin: 0 }, T); done(t); assert.equal(t.turn, 1); assert.equal(t.lane, 1); assert.equal(t.pins.length, 10);
  t.judge(1, SPOTS.map((_, i) => i), T); done(t); assert.deepEqual(t.seats[1].rolls, [10]); assert.equal(t.turn, 2);
});
test('the last frame gives the extra balls', () => { const t = start(['a']), all = SPOTS.map((_, i) => i); for (let i = 0; i < 5; ++i) { assert.equal(t.running, true, `after ${i}`); t.judge(0, all, T); done(t); } assert.equal(t.running, false); assert.deepEqual(t.last.scores, [90]); assert.equal(t.chips.games.length, 1); });
test('nonsense is refused', () => { const t = start(['a', 'b'], {}, { pace: 1 }), ok = { x: 0, a: 0, power: 0.5, spin: 0 }; wrong(409, () => t.act('b', { move: 'bowl', ...ok }, T)); for (const m of [{}, { ...ok, x: 3 }, { ...ok, power: -1 }, { ...ok, spin: NaN }, { ...ok, a: '0' }]) wrong(400, () => t.act('a', { move: 'bowl', ...m }, T)); wrong(400, () => t.act('a', { move: 'strike' }, T)); t.act('a', { move: 'bowl', ...ok }, T); wrong(409, () => t.act('a', { move: 'bowl', ...ok }, T + 9)); });
test('whole games with every number of players and frames', () => {
  let sum = 0, games = 0; for (const players of [1, 2, 3, 4, 5, 6]) for (let people = 1; people <= players; ++people) for (const frames of [3, 5, 10]) { const t = table(Bowling, 'abcdef'.slice(0, people).split(''), { players, frames, stake: players > 1 ? 10 : 0 }); run(t, () => !t.running); const best = Math.max(...t.last.scores); assert.ok(t.last.winners.every(i => t.last.scores[i] === best)); if (t.last.change) assert.equal(t.last.change.reduce((n, c) => n + c, 0), 0); if (frames === 10) { sum += t.last.scores.reduce((n, s) => n + s, 0) / players; ++games; } }
  assert.ok(sum / games > 90 && sum / games < 190, `they bowl ${sum / games} on average`);
});
