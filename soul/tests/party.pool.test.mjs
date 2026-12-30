// Pool: balls that roll the same on every computer, eight-ball's rules, and whole games for one on one and teams.
import test from 'node:test';
import assert from 'node:assert/strict';
import { TABLE, Roll, rack, free } from '../client/play/cue.js';
import { Pool } from '../server/games/pool.mjs';
import { table, run, wrong, T } from './party.help.mjs';

const { L, W, R } = TABLE, go = (balls, shot) => { const r = new Roll(balls, { top: 0, side: 0, ...shot }); r.end(); return r; };
const where = (r, n) => r.balls.find(b => b.n === n);

test('fifteen balls and the cue ball, none of them inside another, the eight in the middle', () => {
  const all = rack(() => 0.4); assert.deepEqual(all.map(b => b.n).sort((a, b) => a - b), [...Array(16).keys()]); all.forEach((a, i) => { assert.ok(Math.abs(a.x) < L - R && Math.abs(a.z) < W - R); all.slice(i + 1).forEach(b => assert.ok(Math.hypot(a.x - b.x, a.z - b.z) >= R * 2 - 1e-9, `${a.n} and ${b.n}`)); });
  const eight = all.find(b => b.n === 8); assert.equal(eight.z, 0); const back = all.filter(b => b.n).sort((a, b) => b.x - a.x).slice(0, 5).sort((a, b) => a.z - b.z); assert.notEqual(back[0].n > 8, back[4].n > 8, 'one of each at the back corners');
});
test('the same shot ends the same, to the last digit, also when it came as text', () => {
  const balls = rack(() => 0.7), shot = { dx: Math.cos(0.01), dz: Math.sin(0.01), power: 1, top: 0.2, side: -0.4 }, a = go(balls, shot), b = go(JSON.parse(JSON.stringify(balls)), JSON.parse(JSON.stringify(shot))); assert.deepEqual(a.balls, b.balls); assert.deepEqual(a.potted, b.potted); assert.equal(a.time, b.time); assert.ok(a.time > 1 && a.time < 20, `${a.time} s`);
});
test('a ball straight in front of a pocket goes in, and the cue ball stops where it was hit low', () => {
  const balls = [{ n: 0, x: 0.3, z: 0 }, { n: 3, x: 0.3, z: 0.3 }], shot = { dx: 0, dz: 1, power: 0.35 }, follow = go(balls, { ...shot, top: 0.8 }), draw = go(balls, { ...shot, top: -0.9 }); assert.deepEqual([follow.first, draw.first], [3, 3]); assert.ok(where(draw, 0).z < 0.2 && where(follow, 0).z > where(draw, 0).z, `${where(draw, 0).z} ${where(follow, 0).z}`);
  const side = go([{ n: 0, x: 0, z: -0.2 }, { n: 5, x: 0, z: 0.2 }], { dx: 0, dz: 1, power: 0.3, top: -0.6 }); assert.deepEqual(side.potted.map(p => p.n), [5]); assert.equal(where(side, 5), undefined); assert.ok(where(side, 0));
  const d = Math.SQRT1_2, corner = go([{ n: 0, x: L - 0.6, z: W - 0.6 + 0.012 }, { n: 9, x: L - 0.25, z: W - 0.25 + 0.012 }], { dx: d, dz: d, power: 0.35, top: -0.7 }); assert.deepEqual(corner.potted.map(p => p.n), [9]);
});
test('nothing ever leaves the table, ends inside another ball, or rolls for ever', () => {
  let seed = 7; const r = () => (seed = seed * 16807 % 2147483647) / 2147483647;
  for (let i = 0; i < 60; ++i) { const a = r() * 7, out = go(rack(r), { dx: Math.cos(a), dz: Math.sin(a), power: r(), top: r() * 2 - 1, side: r() * 2 - 1 }); assert.ok(out.time < 25); assert.equal(out.balls.length + out.potted.length, 16); for (const b of out.balls) { assert.ok(Math.abs(b.x) <= L && Math.abs(b.z) <= W, JSON.stringify(b)); for (const o of out.balls) if (o !== b) assert.ok(Math.hypot(b.x - o.x, b.z - o.z) > R * 2 - 0.004); } }
});
test('side spin changes the way it comes off a cushion', () => { const off = side => where(go([{ n: 0, x: 0.55, z: 0 }], { dx: 0, dz: 1, power: 0.12, side }), 0).x; assert.ok(off(0.9) > off(0) + 0.05 && off(-0.9) < off(0) - 0.05, `${off(-0.9)} ${off(0)} ${off(0.9)}`); });
test('a big break takes the server only a moment', () => { const t = performance.now(); for (let i = 0; i < 5; ++i) go(rack(Math.random), { dx: 1, dz: 0, power: 1 }); const each = (performance.now() - t) / 5; assert.ok(each < 60, `${each} ms`); });

/** A frame where these balls lie like this, and it's the first player's shot. */
const frame = (people, balls, more = {}) => { const t = table(Pool, people, { players: people.length }); Object.assign(t, { balls: balls.map(([n, x, z]) => ({ n, x, z })), broke: true, hand: false, groups: [null, null], ...more }); return t; };
const shoot = (t, user, a, power = 0.35, top = -0.6) => { t.act(user, { move: 'shoot', a, power, top, side: 0 }, T); for (let i = 0; i < 3 && t.then; ++i) t.tick(T); };
const DOWN = Math.PI / 2, IN = [[0, 0, -0.2], [3, 0, 0.2]];
test('the first ball in decides who has which', () => { const t = frame(['a', 'b'], [...IN, [12, 0.8, 0], [8, -0.8, 0]]); shoot(t, 'a', DOWN); assert.deepEqual(t.groups, ['solid', 'stripe']); assert.equal(t.turn, 0, 'and they go on'); });
test('missing gives the table to the other side, with the ball where it lies', () => { const t = frame(['a', 'b'], [[0, 0.3, 0], [3, 0.8, 0], [8, -0.8, 0]]); shoot(t, 'a', 0, 0.3); assert.equal(t.turn, 1); assert.equal(t.hand, false); });
test('fouls give ball in hand: nothing hit, the wrong ball first, the white one in, no cushion', () => {
  let t = frame(['a', 'b'], [[0, 0.3, 0], [3, 0.8, 0.4], [8, -0.8, 0]]); shoot(t, 'a', DOWN, 0.1); assert.equal(t.foul, 'missed'); assert.equal(t.hand, true); assert.equal(t.turn, 1);
  t = frame(['a', 'b'], [[0, 0.3, 0], [12, 0.8, 0], [3, 0.8, 0.4], [8, -0.8, 0]], { groups: ['solid', 'stripe'] }); shoot(t, 'a', 0); assert.equal(t.foul, 'wrong');
  t = frame(['a', 'b'], [[0, 0, 0.2], [3, 0.8, 0.4], [8, -0.8, 0]]); shoot(t, 'a', DOWN, 0.3); assert.equal(t.foul, 'white'); assert.ok(t.balls.some(b => b.n === 0));
  t = frame(['a', 'b'], [[0, 0.3, 0], [3, 0.4, 0], [8, -0.8, 0]]); shoot(t, 'a', 0, 0.03); assert.equal(t.foul, 'cushion');
});
test('the eight: last it wins, early it loses, and with a foul it loses', () => {
  const eight = [[0, 0, -0.2], [8, 0, 0.2]], set = { groups: ['solid', 'stripe'] }; let t = frame(['a', 'b'], [...eight, [12, 0.8, 0]], set); shoot(t, 'a', DOWN); assert.deepEqual(t.last.winners, [0]);
  t = frame(['a', 'b'], [...eight, [3, 0.8, 0]], set); shoot(t, 'a', DOWN); assert.deepEqual(t.last.winners, [1]);
  t = frame(['a', 'b'], [...eight, [12, 0.8, 0]], set); shoot(t, 'a', DOWN, 0.7, 1); assert.deepEqual(t.last.winners, [1], 'the white one went in after it');
});
test('the eight on the break comes back up', () => { const t = frame(['a', 'b'], [[0, 0, -0.2], [8, 0, 0.2], [3, 0.8, 0]], { broke: false }); shoot(t, 'a', DOWN); assert.equal(t.running, true); assert.ok(t.balls.some(b => b.n === 8)); assert.deepEqual(t.groups, [null, null]); });
test('teams take turns, and win together', () => {
  const t = frame(['a', 'b', 'c', 'd'], [[0, 0.3, 0], [3, 0.8, 0.4], [8, -0.8, 0]]), order = []; for (let i = 0; i < 5; ++i) { order.push(t.turn); shoot(t, 'abcd'[t.turn], DOWN, 0.1); t.hand = false; t.balls[0] = { n: 0, x: 0.3, z: 0 }; } assert.deepEqual(order, [0, 1, 2, 3, 0]);
  Object.assign(t, { groups: ['solid', 'stripe'], turn: 2, hand: false, balls: [[0, 0, -0.2], [8, 0, 0.2], [12, 0.8, 0]].map(([n, x, z]) => ({ n, x, z })) }); shoot(t, 'c', DOWN); assert.deepEqual(t.last.winners, [0, 2]);
});
test('ball in hand goes only where there’s room', () => {
  const t = frame(['a', 'b'], [[0, 0, 0], [3, 0.5, 0], [8, -0.8, 0]], { hand: true }); t.act('a', { move: 'place', x: 0.2, z: 0.1 }, T); assert.deepEqual([t.balls[0].x, t.balls[0].z], [0.2, 0.1]); for (const [x, z] of [[0.5, 0.01], [5, 0], [NaN, 0], ['0', 0], [L, W]]) wrong(400, () => t.act('a', { move: 'place', x, z }, T)); t.hand = false; wrong(409, () => t.act('a', { move: 'place', x: 0, z: 0 }, T)); assert.equal(free(t.balls, 0.5, 0.01), false);
});
test('nonsense is refused', () => { const t = table(Pool, ['a', 'b'], { players: 2 }, { pace: 1 }); wrong(409, () => t.act('b', { move: 'shoot', a: 0, power: 1 }, T)); for (const m of [{ a: NaN, power: 1 }, { a: 0 }, { a: 0, power: 'x' }, { a: 0, power: 0.5, top: 9, side: 9 }, { a: 1e9, power: 0.5 }]) wrong(400, () => t.act('a', { move: 'shoot', ...m }, T)); t.act('a', { move: 'shoot', a: 0, power: 0.6 }, T); wrong(409, () => t.act('a', { move: 'shoot', a: 0, power: 0.6 }, T + 5)); });
test('whole games, one on one and in teams, with every number of people, and they end', () => {
  for (const players of [2, 4]) for (let people = 1; people <= players; ++people) for (let i = 0; i < 3; ++i) { const t = table(Pool, 'abcd'.slice(0, people).split(''), { players, stake: 50 }); run(t, () => !t.running, { most: 900 }); assert.equal(t.last.winners.length, players / 2); assert.equal(t.last.change.reduce((n, c) => n + c, 0), 0); }
});
