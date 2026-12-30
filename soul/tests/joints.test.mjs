// Joints that move by themselves: they add to a pose and never fight it.
import test from 'node:test';
import assert from 'node:assert/strict';
import { BONE, BONES } from '../client/characters/rig.js';
import { Pose, MOVES, HANG, settle } from '../client/characters/moves.js';
import { Joints, LOOSE } from '../client/characters/joints.js';

const DT = 1 / 60, times = (a, b) => [a[3] * b[0] + a[0] * b[3] + a[1] * b[2] - a[2] * b[1], a[3] * b[1] - a[0] * b[2] + a[1] * b[3] + a[2] * b[0], a[3] * b[2] + a[0] * b[1] - a[1] * b[0] + a[2] * b[3], a[3] * b[3] - a[0] * b[0] - a[1] * b[1] - a[2] * b[2]];
/** Runs a move, with and without, and hands both poses to `each`. */
function play(run, seconds, each, more) { const j = new Joints(), p = new Pose(), c = { time: 0, phase: 0, speed: 1.4, seed: 1 }; for (let t = 0; t < seconds; t += DT) { c.phase = t * 6; c.time = t; p.clear(); run(p, t, c); const plain = p.turns.slice(); j.pose(p, DT, more?.(t)); each(plain, p, j, t); } }
const make = p => settle(p, HANG, BONES.map(() => [0, 0, 0, 1]));

test('an arm still points where the pose said, though its shoulder moved', () => {
  let moved = 0; play((p, t) => { p.both('arm', -1.4 - Math.sin(t) * 0.8, 0.2, 0.4); p.both('forearm', -0.8); }, 2, (_, p, j) => {
    const plain = make(p), out = make(p); j.shoulders(out); for (const s of ['L', 'R']) { const a = times(plain[BONE['collar' + s]], plain[BONE['arm' + s]]), b = times(out[BONE['collar' + s]], out[BONE['arm' + s]]); a.forEach((v, i) => assert.ok(Math.abs(v - b[i]) < 1e-5)); moved = Math.max(moved, Math.abs(plain[BONE['collar' + s]][2] - out[BONE['collar' + s]][2])); } });
  assert.ok(moved > 0.05, `${moved}`);
});
test('both shoulders go up and forward, not one of each', () => { play(p => p.both('arm', -1.5), 1, (_, p, j, t) => { if (t < 0.9) return; const out = make(p), was = make(p); j.shoulders(out); const d = s => [1, 2].map(k => out[BONE['collar' + s]][k] - was[BONE['collar' + s]][k]), l = d('L'), r = d('R'); assert.ok(l[1] > 0.01 && r[1] < -0.01, 'up'); assert.ok(l[0] < -0.01 && r[0] > 0.01, 'forward'); }); });
test('nobody who stands still is moved about', () => { play(p => { p.both('arm', 0.03); p.both('forearm', -0.2); }, 2, (plain, p) => { for (const b of ['handL', 'handR', 'chest', 'head', 'neck', 'toesL']) for (let k = 0; k < 3; ++k) assert.ok(Math.abs(p.turns[BONE[b] * 3 + k] - plain[BONE[b] * 3 + k]) < 1e-3, b); }); });
for (const kind of ['walk', 'run', 'dance', 'rock', 'wave']) test(`${kind}: everything stays within what a joint can do`, () => {
  let wrist = 0; play((p, t, c) => MOVES[kind](p, t, c), 4, (plain, p) => { for (let i = 0; i < p.turns.length; ++i) assert.ok(Number.isFinite(p.turns[i])); for (const s of ['L', 'R']) { const h = BONE['hand' + s] * 3, f = BONE['forearm' + s] * 3; wrist = Math.max(wrist, Math.hypot(p.turns[h] - plain[h], p.turns[h + 2] - plain[h + 2])); assert.ok(p.turns[f] <= Math.max(0.021, plain[f] + 1e-6), 'an elbow bends one way'); assert.ok(Math.abs(p.turns[h] - plain[h]) < LOOSE.wristMost * 1.5); } }); assert.ok(wrist > 0.015, `wrists move: ${wrist}`);
});
test('the head is steadier than the chest under it', () => { let with_ = 0, without = 0; const over = t => ['hips', 'spine', 'chest', 'neck', 'head'].reduce((s, b) => s + t[BONE[b] * 3 + 1], 0); play((p, t) => p.turn('chest', 0, Math.sin(t * 9) * 0.3, 0), 3, (plain, p, _, t) => { if (t < 1) return; with_ = Math.max(with_, Math.abs(over(p.turns))); without = Math.max(without, Math.abs(over(plain))); }); assert.ok(with_ < without * 0.75, `${with_} ${without}`); });
test('a hand that holds on to something is left alone', () => { play((p, t) => { p.both('arm', Math.sin(t * 12)); }, 1, (plain, p) => { for (const b of ['handL', 'forearmL']) for (let k = 0; k < 3; ++k) assert.equal(p.turns[BONE[b] * 3 + k], plain[BONE[b] * 3 + k]); assert.ok(true); }, () => ({ busy: { L: {} } })); });
test('a slow computer sees the same thing as a fast one', () => { const end = dt => { const j = new Joints(), p = new Pose(); for (let i = 1; i <= Math.round(0.6 / dt); ++i) { p.clear(); p.turn('armL', -2 * i * dt); j.pose(p, dt); } return p.turns[BONE.handL * 3]; }; assert.ok(Math.abs(end(1 / 120) - end(1 / 15)) < 0.03, `${end(1 / 120)} ${end(1 / 15)}`); });
test('it costs next to nothing', () => { const j = new Joints(), p = new Pose(), t = performance.now(); for (let i = 0; i < 20000; ++i) { p.clear(); MOVES.walk(p, i / 60, { phase: i / 10, speed: 1, seed: 1 }); j.pose(p, DT); } const ms = (performance.now() - t) / 20000; assert.ok(ms < 0.2, `${ms} ms`); });
