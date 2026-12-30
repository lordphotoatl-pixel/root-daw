// How bodies move on the court and in the gym. Every animation is worked out here from angles; none is recorded or borrowed.
// A pose is a handful of numbers. r and l are the right and left arm, p and q the right and left leg: x forward, o outward, e and k the bend.
import * as THREE from 'three';
import { legs, pace, stridesAt } from '../characters/moves.js';
import { plain, surface } from '../world/textures.js';
import { forSport } from '../characters/look.js';
import { gone, handAt, hipsOf, lookFor, player, printShirt } from './people.js';

const REST = { hy: 0, hx: 0, hr: 0, hz: 0, tx: 0.03, ty: 0, tz: 0, nx: 0, ny: 0, rx: 0, ry: 0, ro: 0.1, re: 0.22, lx: 0, ly: 0, lo: 0.1, le: 0.22, px: 0, po: 0.05, pk: 0, qx: 0, qo: 0.05, qk: 0, pf: 0, qf: 0, ft: 1, by: 0, bz: 0, bx: 0, turn: 0, grip: 0.25, fist: 0 }, KEYS = Object.keys(REST), LEGS = new Set(['hy', 'px', 'po', 'pk', 'pf', 'qx', 'qo', 'qk', 'qf', 'ft']);
const { PI, sin, cos, min, max, abs } = Math, clamp = (v, a = 0, b = 1) => min(b, max(a, v)), mix = (a, b, t) => a + (b - a) * t, soft = t => { const c = clamp(t); return c * c * (3 - 2 * c); };
/** Knees bent by `a`, feet still under the hips. */
const sink = a => ({ px: a, pk: 2 * a, qx: a, qk: 2 * a, hy: -0.785 * (1 - cos(a)) });
const blend = (a, b, t) => { const out = {}; for (const k of KEYS) out[k] = mix(a[k] ?? REST[k], b[k] ?? REST[k], t); return out; };

/** Puts a character into a pose, easing over from the one they're in. `quick` is how fast; `distance` is from the camera. */
export function take(c, pose, dt, quick = 14, distance = 0) {
  const now = c.posed ??= { ...REST }, e = 1 - Math.exp(-dt * quick);
  for (const k of ['rx', 'lx']) { const d = now[k] - (pose[k] ?? REST[k]); if (abs(d) > PI) now[k] -= Math.sign(d) * PI * 2; }      // an arm that went right round goes on from there
  // Legs that are stepping keep time with the ground, so they don't trail behind the pose the way arms may.
  c.keen = pose.stepping ? min(1, (c.keen ?? 0) + dt * 5) : 0; const legs = max(e, c.keen * c.keen);
  // A fluid pose is followed the way something with weight follows: it takes a moment to set off and a moment to stop.
  if (pose.fluid) { const v = c.speeds ??= {}, w = quick * 2, f = Math.exp(-w * dt); for (const k of KEYS) { const to = pose[k] ?? REST[k]; if (k === 'turn') { now[k] = pose.turn ?? 0; continue; } const x = now[k] - to, g = ((v[k] ?? 0) + w * x) * dt; v[k] = ((v[k] ?? 0) - w * g) * f; now[k] = to + (x + g) * f; if (LEGS.has(k) && c.keen) now[k] += (to - now[k]) * c.keen * c.keen; } }
  else { c.speeds = null; for (const k of KEYS) now[k] = k === 'turn' ? pose.turn ?? 0 : now[k] + ((pose[k] ?? REST[k]) - now[k]) * (LEGS.has(k) ? legs : e); }
  c.state.sport = now; c.body.position.set(0, now.by, now.bz); c.body.rotation.set(now.bx, now.turn, 0); c.update(dt, distance);
}
/** Off the machine, and back to how the rest of Soul moves people. */
export function letGo(avatar) { drop(avatar); if (avatar.double) { gone(avatar.double); avatar.double = null; avatar.body.visible = true; } }

const running = (phase, much, lean = 0.16) => {
  const s = sin(phase), c = cos(phase), up = (v) => max(0, v) * much;
  return { hy: -0.03 * much + abs(c) * 0.045 * much, hr: s * 0.12 * much, tx: 0.04 + lean * much, ty: -s * 0.2 * much, nx: -lean * 0.6 * much, px: s * 0.78 * much + 0.08 * much, pk: up(-c) * 1.5 + 0.18 * much, qx: -s * 0.78 * much + 0.08 * much, qk: up(c) * 1.5 + 0.18 * much, ft: 1 - 0.7 * much,
    rx: -s * 0.85 * much, lx: s * 0.85 * much, re: 0.25 + 1.15 * much, le: 0.25 + 1.15 * much, ro: 0.13, lo: 0.13 };
};

/** How a court player's legs go at a speed: metres a second, how much of it is forwards (-1 to 1), and how far into a run from a walk. Phase is radians for every metre. */
const SHUFFLE = 0.2;
export function stepping(speed, along, runs, size = 1) {
  const v = speed / size, w = soft((along - 0.4) / 0.15), walk = stridesAt('walk', v), run = stridesAt('run', v), ahead = mix(pace('walk', walk), pace('run', run), runs);
  return { walk, run, runs, ahead: w, rate: mix(PI / (2 * SHUFFLE), ahead, w) / size };
}
/** The legs alone. Forwards they walk or run; any other way they shuffle, each foot standing for half of every step. */
function footwork(phase, g, along, across, low = 0.3, wide = 0.12) {
  const out = { stepping: true, ft: 1 }, both = (l, r, dip) => ({ qx: l.hip, qk: l.knee, qf: -l.pitch, px: r.hip, pk: r.knee, pf: -r.pitch, qo: 0.05, po: 0.05, hy: dip });
  const a = legs('walk', phase, g.walk), b = legs('run', phase, g.run), ahead = blend(both(a.L, a.R, a.dip), both(b.L, b.R, b.dip), g.runs); if (g.ahead >= 1) return { ...out, ...pick(ahead) };
  const tall = 0.815 * cos(low), one = (u, side) => { u -= Math.floor(u); const stands = u < 0.5, at = SHUFFLE * (stands ? 1 - u * 4 : -cos((u - 0.5) * PI * 2)), up = stands ? 0 : 0.085 * max(0, sin((u - 0.5) * PI * 2)) ** 0.6, f = at * along, s = at * across * side + wide, h = tall - up, o = Math.atan2(s, h), l = min(0.812, hypot(h, s, f)), bend = Math.acos(clamp(l / 0.815, 0, 1)); return { x: Math.asin(clamp(f / l, -1, 1)) + bend, k: bend * 2, o }; };
  const L = one(phase / (PI * 2), 1), R = one(phase / (PI * 2) + 0.5, -1), shuffle = { ...REST, qx: L.x, qk: L.k, qo: L.o, px: R.x, pk: R.k, po: R.o, hy: tall - 0.815 }; return { ...out, ...pick(blend(shuffle, ahead, g.ahead)) };
}
const pick = p => { const out = {}; for (const k of LEGS) out[k] = p[k] ?? REST[k]; return out; }, { hypot } = Math;

/** The same pose with left and right changed over, for the other hand. */
export function mirrored(p) {
  const out = { ...p }; for (const [a, b] of [['rx', 'lx'], ['ry', 'ly'], ['ro', 'lo'], ['re', 'le'], ['px', 'qx'], ['po', 'qo'], ['pk', 'qk'], ['pf', 'qf']]) { out[a] = p[b] ?? REST[b]; out[b] = p[a] ?? REST[a]; }
  for (const k of ['ty', 'tz', 'hr', 'hz', 'ny', 'turn']) if (p[k]) out[k] = -p[k];
  return out;
}
/** A body that goes the way somebody's moving, whichever way they face. along: -1 to 1, forwards. across: -1 to 1, to their left. */
function steps(phase, much, along, across, lean, g) {
  const m = running(phase - PI / 2, much, lean * along), way = Math.atan2(across, max(0.3, along)) * g.ahead;      // hips turn to where the legs are going, and shoulders stay where they were
  return { ...m, ...footwork(phase, g, along, across), hr: m.hr * g.ahead + way, ty: m.ty - way * 0.85, tz: -across * 0.08 * much };
}
const between = (u, list) => { let i = 0; while (i < list.length - 2 && u > list[i + 1][0]) ++i; const [a, p] = list[i], [b, q] = list[i + 1]; return blend(p, q, soft((u - a) / (b - a))); };

/** Dunks, from the last dribble to the hand on the rim. u runs from 0 to 1 at the rim; feet leave the floor a little after a third of the way. Written for the right hand. */
const PLANT = { ...sink(0.74), tx: 0.42, nx: -0.25, rx: 0.55, re: 1.35, lx: 0.5, le: 1.35, ro: 0.12, lo: 0.12, ft: 0.7 };
const DUNKS = {
  one: [{ tx: 0.02, nx: -0.3, ty: 0.15, rx: 1.75, re: 1.5, ro: 0.2, lx: 1.1, lo: 0.6, le: 0.9, px: 1.25, pk: 1.7, qx: -0.25, qk: 0.5, ft: 0.2 }, { tx: -0.2, ty: 0.38, nx: -0.2, rx: 3.0, re: 0.95, ro: 0.28, lx: 0.9, lo: 1.05, le: 0.5, px: 1.15, pk: 1.85, qx: -0.4, qk: 1.0, ft: 0.15 }],
  two: [{ tx: 0.05, nx: -0.3, rx: 1.7, re: 1.5, ro: 0.05, lx: 1.7, le: 1.5, lo: 0.05, px: 0.7, pk: 1.5, qx: 0.5, qk: 1.4, ft: 0.2 }, { tx: -0.34, nx: -0.05, rx: 3.15, re: 1.3, ro: 0.12, lx: 3.15, le: 1.3, lo: 0.12, px: 0.35, pk: 1.75, qx: 0.25, qk: 1.75, ft: 0.1 }],
  tomahawk: [{ tx: -0.1, nx: -0.2, ty: 0.3, rx: 2.3, re: 1.6, ro: 0.35, lx: 1.5, lo: 0.4, le: 0.4, px: 1.3, pk: 1.6, qx: -0.3, qk: 0.4, ft: 0.2 }, { tx: -0.42, ty: 0.55, nx: 0.05, rx: 3.55, re: 1.75, ro: 0.4, lx: 1.75, lo: 0.7, le: 0.15, px: 1.35, pk: 1.9, qx: -0.55, qk: 1.25, ft: 0.1 }],
  reverse: [{ tx: 0, nx: -0.3, rx: 1.6, re: 1.2, lx: 1.5, le: 1.2, px: 1.0, pk: 1.5, qx: 0.1, qk: 0.7, ft: 0.2 }, { tx: -0.36, nx: -0.45, rx: 3.0, re: 0.6, ro: 0.15, lx: 2.9, le: 0.7, lo: 0.2, px: 0.6, pk: 1.6, qx: 0.35, qk: 1.5, ft: 0.1 }] };
DUNKS.spin = DUNKS.one;
export function dunking(style, u, phase) {
  const run = { ...running(phase, 1), rx: 0.75, re: 1.35, lx: 0.65, le: 1.35, ro: 0.1, lo: 0.1 }, reach = { tx: -0.02, ty: 0.12, nx: -0.32, rx: 2.95, re: 0.12, ro: 0.1, lx: style === 'two' || style === 'reverse' || style === 'oop' ? 2.95 : 0.7, le: style === 'two' || style === 'reverse' || style === 'oop' ? 0.12 : 0.6, lo: style === 'two' || style === 'oop' ? 0.1 : 0.9, px: 0.6, pk: 1.3, qx: 0.1, qk: 1.1, ft: 0.2 };
  if (style === 'windmill') {      // the whole arm goes round: down past the hip, behind, and over the top
    const w = clamp((u - 0.36) / 0.56), arm = w < 0.18 ? mix(1.2, 0.5, w / 0.18) : mix(0.5, -3.3, soft((w - 0.18) / 0.82));
    const air = { tx: mix(0.2, -0.25, w), ty: 0.45 * sin(w * PI), nx: -0.22, rx: arm, re: 0.25, ro: 0.35 * sin(w * PI) + 0.1, lx: 1.4, lo: 0.75, le: 0.35, px: 1.25, pk: 1.7, qx: -0.35, qk: 1.1, ft: 0.15 };
    return u < 0.36 ? between(u, [[0, run], [0.2, run], [0.34, PLANT], [0.4, PLANT]]) : u > 0.93 ? blend(air, { ...reach, rx: -3.33 }, soft((u - 0.93) / 0.07)) : blend(PLANT, air, soft(w / 0.14));
  }
  const [rise, back] = DUNKS[style] ?? DUNKS[style === 'oop' ? 'two' : 'one'], pose = between(u, [[0, run], [0.2, run], [0.35, PLANT], [0.58, rise], [0.83, back], [1, reach]]);
  if (style === 'oop') Object.assign(pose, u > 0.45 && { rx: mix(pose.rx, 2.9, soft((u - 0.45) / 0.3)), re: 0.35, lx: mix(pose.lx, 2.9, soft((u - 0.45) / 0.3)), le: 0.35 });      // both hands up to meet it
  if (style === 'reverse') pose.turn = PI * soft((u - 0.34) / 0.6); if (style === 'spin') pose.turn = -PI * 2 * soft((u - 0.36) / 0.62);
  return pose;
}
/** On the rim: arms long, legs swinging through and back. */
export function hanging(style, t) { const s = sin(t * 7.2) * Math.exp(-t * 0.9), two = style !== 'one' && style !== 'tomahawk' && style !== 'windmill' && style !== 'spin'; return { tx: -0.12 - s * 0.16, bx: -s * 0.24, nx: -0.25, rx: 3.0, re: 0.12, ro: 0.1, lx: two ? 3.0 : 0.5, le: two ? 0.12 : 0.9, lo: two ? 0.1 : 0.85, px: 0.5 + s * 0.55, pk: 1.25, qx: 0.35 + s * 0.6, qk: 1.35, ft: 0.15, grip: 0.9, turn: style === 'reverse' ? PI : 0 }; }
/** Down from up there: legs reach for the floor, take the weight, and stand up. y is how high feet still are. */
export function landing(t, y, turn = 0) {
  if (y > 0.05) return { tx: 0.12, nx: 0.16, rx: 0.25 + 0.75 * clamp(y * 1.2 - 0.2), re: 0.75, ro: 0.95, lx: 0.2 + 0.4 * clamp(y * 1.2 - 0.2), le: 0.8, lo: 1.0, px: 0.4, pk: 0.6, qx: 0.25, qk: 0.55, ft: 0.4, turn };
  const d = clamp((t - 0.42) / 0.3), low = sin(PI * mix(0.35, 1, d)); return { ...sink(0.12 + 0.72 * low), tx: 0.1 + 0.5 * low, nx: -0.1 - 0.2 * low, rx: 0.3 - 0.6 * low, ro: 0.55 * low + 0.12, re: 0.5, lx: 0.3 - 0.6 * low, lo: 0.55 * low + 0.12, le: 0.5, turn };
}
/** What somebody does after putting one down. */
export const CHEERS = ['flex', 'roar', 'shrug', 'point', 'stare'];
const cheering = (what, t) => { const b = sin(t * 9), s = sin(t * 5);
  return { flex: { ...sink(0.3), tx: -0.06 + b * 0.03, nx: -0.15, rx: 0.15, ro: 1.5, re: 2.0 + b * 0.12, lx: 0.15, lo: 1.5, le: 2.0 + b * 0.12, grip: 1, po: 0.24, qo: 0.24 }, roar: { ...sink(0.42), tx: 0.34 + b * 0.05, nx: -0.4, rx: -0.3, ro: 0.6, re: 1.0, lx: -0.3, lo: 0.6, le: 1.0, grip: 1, po: 0.26, qo: 0.26 }, shrug: { ...sink(0.1), tx: -0.08, nx: -0.05, tz: s * 0.05, rx: 0.55, ro: 0.75, re: 1.5, ry: -0.7, lx: 0.55, lo: 0.75, le: 1.5, ly: -0.7, grip: 0.05 },
    point: { ...sink(0.08), tx: -0.1, nx: -0.45, rx: 2.9, ro: 0.12, re: 0.05, lx: 0.5, lo: 0.5, le: 1.9, grip: 0.7, po: 0.12, qo: 0.12 }, stare: { ...sink(0.06), tx: -0.02, ny: s * 0.3, rx: 0.25, ro: 0.95, re: 1.9, lx: 0.25, lo: 0.95, le: 1.9, grip: 0.4, po: 0.2, qo: 0.2 } }[what]; };
/** Dunked on: off their feet, sitting there a moment, and up again. */
export function floored(t) {
  const sat = { hy: -0.62, by: 0.02, tx: -0.3 + 0.3 * sin(clamp((t - 0.5) / 0.4) * PI), nx: 0.15, rx: -0.85, ro: 0.5, re: 0.1, lx: -0.85, lo: 0.5, le: 0.1, px: 1.42, pk: 0.75, qx: 1.3, qk: 0.4, po: 0.3, qo: 0.26, ft: 0.35 }, back = { hy: -0.14, tx: -0.55, nx: 0.3, rx: 1.2, ro: 1.1, re: 0.3, lx: 1.0, lo: 1.25, le: 0.3, px: 0.95, pk: 0.5, qx: 0.3, qk: 0.3, ft: 0.2 };
  return between(t, [[0, { ...REST }], [0.14, back], [0.36, sat], [0.82, sat], [1.0, { ...sink(0.85), tx: 0.6, rx: 0.3, lx: 0.9, le: 0.5 }], [1.2, sink(0.16)]]);
}
const LAYUPS = {
  finger: { hy: 0.02, tx: -0.02, ty: 0.22, nx: -0.4, rx: 2.85, re: 0.22, ro: 0.08, lx: 0.9, lo: 0.7, le: 1.0, px: 1.3, pk: 1.6, qx: -0.24, qk: 0.18, ft: 0.35 }, scoop: { hy: 0, tx: -0.12, ty: 0.42, tz: 0.12, nx: -0.36, rx: 2.15, re: 0.1, ro: 0.55, ry: -0.6, lx: 0.95, lo: 0.95, le: 1.25, px: 1.35, pk: 1.75, qx: -0.3, qk: 0.35, ft: 0.3 },
  reverse: { hy: 0.02, tx: -0.34, ty: -0.35, nx: -0.6, rx: 3.35, re: 0.18, ro: 0.3, lx: 0.7, lo: 0.9, le: 0.9, px: 1.1, pk: 1.5, qx: -0.1, qk: 0.5, ft: 0.3 }, power: { hy: 0, tx: -0.05, nx: -0.4, rx: 2.8, re: 0.35, ro: 0.05, lx: 2.6, le: 0.6, lo: 0.1, px: 0.35, pk: 0.7, qx: 0.3, qk: 0.75, ft: 0.3 } };

/** What a player looks like at one moment.
 *  s: { doing, t: seconds into it, ideal: seconds a shot takes, speed, back: walking backwards, ball, y, guard, side, phase, clock, after: { what, t } } */
export function playing(s) {
  const g = s.gait ?? stepping(s.speed, s.along ?? 1, s.speed > 2.7 ? 1 : 0);
  const pace = clamp(s.speed / 5.2), move = s.speed > 0.35 ? steps(s.phase, max(0.3, pace), s.along ?? 1, s.across ?? 0, 0.16, g) : {}, beat = s.clock * 9.5, bob = max(0, sin(beat));
  let pose = { ...sink(s.ball ? 0.36 : 0.16), tx: s.ball ? 0.24 : 0.08, nx: s.ball ? -0.16 : 0, ...move };
  if (s.speed <= 0.35 && !s.ball) { pose.hy += sin(s.clock * 2) * 0.006; pose.rx = 0.12; pose.lx = 0.12; pose.re = 0.5; pose.le = 0.5; }
  if (s.ball) Object.assign(pose, { rx: 0.42 + 0.28 * bob, ro: 0.2, re: 0.62 - 0.3 * (1 - bob), lx: 0.55, lo: 0.5, le: 1.15 });      // one hand on the ball, the other keeping people off it
  if (s.guard && !s.ball) {      // low and wide, one hand up and one in the lane
    pose = { ...sink(0.62), po: 0.34, qo: 0.34, ...(s.speed > 0.35 && footwork(s.phase, { ...g, ahead: 0 }, s.along ?? 1, s.across ?? 0, 0.62, 0.17)), tx: 0.34, nx: -0.26, rx: 1.75 + sin(s.clock * 5) * 0.12, ro: 0.42, re: 0.75, lx: 0.75, lo: 1.05 + sin(s.clock * 4) * 0.12, le: 0.35 };
  }
  const { doing, t = 0, ideal = 0.62 } = s, u = t / ideal;
  if (doing === 'jump') {      // down, up through the legs, and the ball over the forehead
    const low = { ...sink(0.62), tx: 0.2, rx: 0.9, re: 1.7, ro: 0.05, lx: 0.95, le: 1.65, lo: 0.05, nx: -0.1 }, high = { ...sink(0.05), tx: -0.03, nx: -0.24, rx: 2.35, re: 1.35, ro: 0.02, lx: 2.2, le: 1.2, lo: 0.12, ft: 0.4 };
    return blend(low, high, soft((u - 0.32) / 0.55));
  }
  if (doing === 'layup') {      // off one foot with the other knee driving
    const gather = { ...running(s.phase, 0.9), rx: 0.95, re: 1.3, lx: 0.95, le: 1.3 }, reach = { hy: 0.02, tx: -0.02, ty: 0.22, nx: -0.4, rx: 2.85, re: 0.25, ro: 0.08, lx: 0.9, lo: 0.7, le: 1.0, px: 1.25, pk: 1.5, qx: -0.22, qk: 0.18, ft: 0.35 };
    // Carried low across to the other hip first, then up.
    const low = { ...PLANT, ty: -0.3, rx: 0.7, re: 1.2, lx: 0.9, le: 1.3 }, full = LAYUPS[s.style] ?? reach, pose = between(u, [[0, gather], [0.22, gather], [0.42, low], [0.86, full], [1, full]]); return s.hand < 0 ? mirrored(pose) : pose;
  }
  if (doing === 'dunk' || doing === 'oop') { const pose = dunking(doing === 'oop' ? 'oop' : s.style, min(1, u), s.phase); return s.hand < 0 ? mirrored(pose) : pose; }
  if (doing === 'hang') { const pose = hanging(s.style, t); return s.hand < 0 ? mirrored(pose) : pose; }
  if (doing === 'land') return landing(t, s.y, s.style === 'reverse' ? PI + PI * soft(t / 0.5) : 0);
  if (doing === 'down') return floored(t);
  if (s.after && CHEERS.includes(s.after.what)) { const { what, t: a } = s.after, much = soft(a / 0.22) * (1 - soft((a - 1.45) / 0.25)), on = cheering(what, a); if (s.speed > 0.35) for (const k of ['hy', 'px', 'pk', 'po', 'qx', 'qk', 'qo', 'ft']) on[k] = pose[k]; return blend(pose, on, much); }
  if (s.after && s.after.t < 0.55) {
    const { what, t: a } = s.after, out = 1 - soft((a - 0.38) / 0.17);
    const end = what === 'jump' ? { ...sink(0.06), tx: 0.02, nx: -0.22, rx: 2.72, re: 0.04, ro: 0.03, lx: 2.1, le: 0.7, lo: 0.2, ft: 0.4 } : what === 'layup' ? { tx: 0, nx: -0.35, rx: 2.95, re: 0.08, lx: 0.6, lo: 0.7, le: 0.8, px: 0.7, pk: 0.9, qx: -0.1, qk: 0.2, ft: 0.4 } : what === 'pass' ? { ...pose, tx: 0.3, rx: 1.5, re: 0.08, ro: 0.05, lx: 1.5, le: 0.08, lo: 0.05, ry: -0.2, ly: -0.2 }
        : what === 'lob' ? { ...pose, tx: -0.1, nx: -0.3, rx: 2.5, re: 0.15, lx: 2.5, le: 0.15 } : what === 'reach' ? { ...pose, tx: 0.55, ty: 0.42, rx: 1.35, re: 0.08, ro: 0.05, lx: -0.4, lo: 0.6 } : what === 'score' ? { ...pose, rx: 1.0, re: 1.9, ro: 0.5, tx: -0.08, nx: -0.12 } : pose;
    return blend(pose, end, out);
  }
  if (s.y > 0.06) return { hy: 0, tx: -0.04, nx: -0.3, rx: 2.95, re: 0.1, ro: 0.16, lx: 2.2, le: 0.45, lo: 0.3, px: 0.22, pk: 0.55, qx: -0.06, qk: 0.5, ft: 0.25 };
  const { side = 1 } = s;
  if (doing === 'crossover') { const w = soft(t / 0.2), way = mix(-side, side, w); return { ...pose, ...sink(0.6), tx: 0.42, tz: -way * 0.26, hz: way * 0.1, rx: 0.75, ro: way > 0 ? -0.12 : 0.42, re: 0.35, lx: 0.75, lo: way > 0 ? 0.42 : -0.12, le: 0.4, po: 0.3, qo: 0.3 }; }
  if (doing === 'behind') { const w = sin(clamp(t / 0.36) * PI); return { ...pose, ...sink(0.48), tx: 0.2 + 0.1 * w, tz: -side * 0.16, ty: side * 0.5 * w, rx: -0.75 * w + 0.4, ro: 0.2, re: 0.7, lx: -0.7 * w + 0.4, lo: 0.2, le: 0.75 }; }
  if (doing === 'spin') return { ...pose, ...sink(0.5), tx: 0.26, rx: 0.5, ro: 0.05, re: 1.0, lx: 0.3, lo: 0.95, le: 0.6, turn: -side * soft(t / 0.48) * PI * 2 };
  if (doing === 'fake') { const w = sin(clamp(t / 0.3) * PI); return { ...sink(0.5 - 0.42 * w), tx: 0.16 - 0.16 * w, nx: -0.1 - 0.16 * w, rx: 0.95 + 1.15 * w, re: 1.6 - 0.2 * w, ro: 0.05, lx: 0.95 + 1.05 * w, le: 1.6 - 0.3 * w, lo: 0.08 }; }
  if (doing === 'stepback') { const w = sin(clamp(t / 0.38) * PI); return { ...pose, ...sink(0.3), tx: 0.12 - 0.26 * w, px: 0.75 * w + 0.25, pk: 0.5, qx: -0.3 * w + 0.25, qk: 0.65, rx: 0.7, re: 1.0, lx: 0.8, le: 1.0 }; }
  if (doing === 'hesitation') { const w = sin(clamp(t / 0.34) * PI); return { ...pose, hy: -0.03 + 0.05 * w, tx: 0.22 - 0.24 * w, nx: -0.2 * w, rx: 0.55 + 0.5 * w, re: 0.8, lx: 0.8, lo: 0.3, le: 1.2, px: 0.25, pk: 0.4, qx: 0.05, qk: 0.2 }; }
  if (doing === 'stun') { const w = sin(clamp(t / 0.5) * PI); return { ...sink(0.4), tx: -0.3 * w, tz: 0.32 * w, hz: -0.12 * w, rx: 0.6, ro: 1.15 * w + 0.1, re: 0.5, lx: 0.2, lo: 1.3 * w + 0.1, le: 0.4, px: 0.5 * w + 0.2, pk: 0.9, qx: -0.3 * w, qk: 0.5 }; }
  return pose;
}

// The gym ----------------------------------------------------------------------------------------------------------
export const STATIONPOSE = { bench: 6, dumbbells: 7, squats: 8, treadmill: 9, bike: 10 }, ATPOSE = Object.fromEntries(Object.entries(STATIONPOSE).map(([k, v]) => [v, k]));
/** down: how far into the rep, 0 to 1. phase: for running and pedalling. tired: 0 to 1, which shows. */
export function training(station, { down = 0, phase = 0, tired = 0, clock = 0 }) {
  const shake = sin(clock * 37) * 0.012 * tired * down;
  if (station === 'bench') return { by: 0.62, bz: 0.95, bx: -PI / 2, tx: 0, nx: 0.1, ro: mix(0.32, 1.22, down) + shake, lo: mix(0.32, 1.22, down) - shake, rx: mix(1.52, 0.06, down), lx: mix(1.52, 0.06, down), re: mix(0.03, 1.56, down), le: mix(0.03, 1.56, down), px: 0.14, qx: 0.14, pk: 1.5, qk: 1.5, po: 0.3, qo: 0.3, ft: 0.2 };
  if (station === 'dumbbells') return { ...sink(0.1), tx: -0.04 * (1 - down) + shake, rx: 0.08 + 0.12 * (1 - down), lx: 0.08 + 0.12 * (1 - down), ro: 0.12, lo: 0.12, re: mix(2.25, 0.18, down) + shake, le: mix(2.25, 0.18, down) - shake, po: 0.12, qo: 0.12 };
  if (station === 'squats') { const a = mix(0.05, 1.12, down); return { ...sink(a), tx: 0.06 + 0.46 * down + shake, nx: -0.36 * down, rx: -0.35, lx: -0.35, ro: 0.85, lo: 0.85, re: 2.25, le: 2.25, po: 0.2, qo: 0.2, bz: -0.06 * down }; }
  if (station === 'treadmill') return { ...running(phase, 0.95, 0.12 + 0.1 * tired), by: 0.2 };
  const s = sin(phase), c = cos(phase);
  return { by: 0.12, bz: -0.17, tx: 0.52 + 0.1 * tired, nx: -0.36, tz: s * 0.04, rx: 1.34, lx: 1.34, re: 0.36, le: 0.36, ro: 0.1, lo: 0.1, px: 0.95 + s * 0.42, pk: 1.12 - c * 0.42, qx: 0.95 - s * 0.42, qk: 1.12 + c * 0.42, po: 0.04, qo: 0.04 };
}
const iron = () => plain('#17181c', 0.5, 0.6), steel = () => plain('#c9ccd2', 0.2, 1), red = () => plain('#d93848', 0.45, 0.1);
/** A bar with plates on it, lying along x. */
export function barbell(long = 1.9, plates = 2) {
  const g = new THREE.Group(), rod = (r, w, m, x = 0) => { const one = new THREE.Mesh(new THREE.CylinderGeometry(r, r, w, 24), m); one.rotation.z = PI / 2; one.position.x = x; one.castShadow = true; g.add(one); };
  rod(0.014, long, steel());
  for (const s of [-1, 1]) for (let i = 0; i < plates; ++i) rod(i ? 0.17 : 0.21, 0.035, i ? red() : iron(), s * (long / 2 - 0.2 + i * 0.045));
  return g;
}
export const dumbbell = () => { const g = barbell(0.3, 0); for (const s of [-1, 1]) { const one = new THREE.Mesh(new THREE.CylinderGeometry(0.06, 0.06, 0.08, 6), iron()); one.rotation.z = PI / 2; one.position.x = s * 0.1; g.add(one); } return g; };
function drop(avatar) { for (const g of avatar.held ?? []) { g.removeFromParent(); g.traverse(o => o.geometry?.dispose()); } avatar.held = null; avatar.heldFor = null; }

const V = () => new THREE.Vector3(), grips = [V(), V()];
/** Someone working out, moved by their own timing if it's known and by an even pace if they're somebody else. */
export function work(avatar, dt, distance = 0) {
  const station = ATPOSE[avatar.pose]; if (!station) return;
  if (!avatar.double) { avatar.double = player(forSport(lookFor(avatar.look, ''))); avatar.group.add(avatar.double.group); avatar.body.visible = false; }
  avatar.clock = (avatar.clock ?? 0) + dt;
  const c = avatar.double, t = avatar.clock, own = avatar.drive, down = own ? own.down : (1 - cos(t * 3.1)) / 2, phase = own ? own.phase : t * (station === 'bike' ? 8 : 9.5), pose = training(station, { down, phase, tired: own?.tired ?? 0.3, clock: t }), hips = hipsOf(c);
  // Machines are one size and people aren't: hips go to the saddle, and shoulders to the head of the bench.
  if (station === 'bench') pose.bz *= hips / 0.9; if (station === 'bike') pose.by = 1.03 - hips;
  if (avatar.heldFor !== station) { drop(avatar); avatar.heldFor = station; avatar.held = station === 'dumbbells' ? [dumbbell(), dumbbell()] : station === 'bench' || station === 'squats' ? [barbell()] : []; for (const g of avatar.held) avatar.group.add(g); }
  avatar.group.updateWorldMatrix(true, false);
  if (station === 'bike' || station === 'squats') { const bar = avatar.held[0]; grips.forEach((g, i) => { const x = i ? 1 : -1; c.reach(i ? 'L' : 'R', avatar.group.localToWorld(station === 'bike' ? g.set(x * 0.2, 1.13, 0.45) : g.copy(bar.position).add(V().set(x * 0.42, 0, 0.02))), station === 'bike' || bar.position.y ? 1 : 0); }); } else for (const side of ['L', 'R']) c.reach(side, null, 0);
  take(c, { ...pose, grip: station === 'treadmill' ? 0.6 : 0.95 }, dt, station === 'treadmill' || station === 'bike' ? 26 : 16, distance);
  const at = i => avatar.group.worldToLocal(handAt(c, i));
  if (station === 'dumbbells') avatar.held.forEach((g, i) => g.position.copy(at(i)));
  else if (station === 'bench') avatar.held[0].position.copy(at(0).add(at(1)).multiplyScalar(0.5));
  else if (station === 'squats') { const chest = c.bone('chest'), neck = c.bone('neck'); avatar.held[0].position.copy(avatar.group.worldToLocal(chest.localToWorld(neck.position.clone().add(V().set(0, -0.03, -0.1))))); }
}

// The ball and the shirts ------------------------------------------------------------------------------------------
export const BALL = 0.121;
/** Soul's own ball: charcoal leather, with crimson seams laid like the groove of a record. */
export function makeBall() {
  const g = new THREE.Group(), body = new THREE.Mesh(new THREE.SphereGeometry(BALL, 28, 20), surface('leather', '#e08a5a')), seam = plain('#1b1c20', 0.7);
  body.castShadow = true; g.add(body);
  for (const [x, y, r, z] of [[0, 0, BALL, 0], [PI / 2, 0, BALL, 0], [0, PI / 2, BALL * 0.86, 0.06], [0, PI / 2, BALL * 0.86, -0.06]]) { const ring = new THREE.Mesh(new THREE.TorusGeometry(r, 0.0032, 6, 40), seam); ring.rotation.set(x, y, 0); if (z) ring.position.x = z; g.add(ring); }
  return g;
}
const MARK = {
  wave: g => { for (let i = 0; i < 7; ++i) { const h = [18, 44, 74, 100, 66, 40, 20][i]; g.fillRect(-44 + i * 13, -h / 2, 8, h); } }, bolt: g => { g.beginPath(); g.moveTo(10, -50); g.lineTo(-30, 8); g.lineTo(-4, 8); g.lineTo(-12, 50); g.lineTo(30, -12); g.lineTo(4, -12); g.fill(); },
  crown: g => { g.beginPath(); g.moveTo(-46, 32); g.lineTo(-46, -28); g.lineTo(-20, 0); g.lineTo(0, -40); g.lineTo(20, 0); g.lineTo(46, -28); g.lineTo(46, 32); g.fill(); }, disc: g => { g.beginPath(); g.arc(0, 0, 48, 0, 7); g.arc(0, 0, 14, 0, 7, true); g.fill(); g.lineWidth = 3; g.globalAlpha = 0.6; g.beginPath(); g.arc(0, 0, 58, 0, 7); g.stroke(); g.globalAlpha = 1; },
  flame: g => { g.beginPath(); g.moveTo(0, -52); g.bezierCurveTo(44, -10, 34, 48, 0, 50); g.bezierCurveTo(-38, 48, -40, 8, -16, -14); g.bezierCurveTo(-12, 2, -4, 0, 0, -52); g.fill(); }, star: g => { g.beginPath(); for (let i = 0; i < 10; ++i) { const r = i % 2 ? 20 : 50, a = i * PI / 5 - PI / 2; g.lineTo(cos(a) * r, sin(a) * r); } g.fill(); },
  wing: g => { for (let i = 0; i < 4; ++i) { g.beginPath(); g.ellipse(-8 + i * 7, -26 + i * 18, 46 - i * 9, 9, -0.35, 0, 7); g.fill(); } }, key: g => { g.beginPath(); g.arc(0, -26, 22, 0, 7); g.arc(0, -26, 9, 0, 7, true); g.fill(); g.fillRect(-6, -6, 12, 56); g.fillRect(4, 22, 20, 9); g.fillRect(4, 40, 14, 9); } };
export function drawMark(g, mark, x, y, size, colour) { g.save(); g.translate(x, y); g.scale(size / 110, size / 110); g.fillStyle = g.strokeStyle = colour; (MARK[mark] ?? MARK.wave)(g); g.restore(); }
/** The front or back of a shirt, drawn on a 256 square. Used on players and in the team pages alike. */
export function drawShirt(g, { main, trim, mark, pattern }, { number, back = false } = {}) {
  g.fillStyle = main; g.fillRect(0, 0, 256, 256); g.fillStyle = trim;
  if (pattern === 'stripes') for (let x = 14; x < 256; x += 48) g.fillRect(x, 0, 18, 256);
  if (pattern === 'pinstripe') { g.globalAlpha = 0.75; for (let x = 8; x < 256; x += 20) g.fillRect(x, 0, 2.5, 256); g.globalAlpha = 1; }
  if (pattern === 'halves') g.fillRect(128, 0, 128, 256);
  if (pattern === 'sash') { g.beginPath(); g.moveTo(0, 190); g.lineTo(190, 0); g.lineTo(256, 0); g.lineTo(256, 12); g.lineTo(14, 256); g.lineTo(0, 256); g.fill(); }
  g.fillRect(0, 0, 256, 9); g.fillRect(0, 247, 256, 9);
  const words = (text, y, size) => { g.font = `700 ${size}px Inter, "Segoe UI", system-ui, sans-serif`; g.textAlign = 'center'; g.textBaseline = 'middle'; g.lineWidth = 12; g.lineJoin = 'round'; g.strokeStyle = main; g.strokeText(text, 128, y); g.fillStyle = light(main) ? '#15181c' : '#fff'; g.fillText(text, 128, y); };
  if (!back && mark) { g.fillStyle = main; g.beginPath(); g.arc(128, 78, 46, 0, 7); g.fill(); drawMark(g, mark, 128, 78, 64, trim); }
  if (number !== undefined) words(String(number), back || !mark ? 132 : 180, back || !mark ? 130 : 84);
}
const light = c => { const n = parseInt(c.slice(1), 16); return ((n >> 16) * 299 + ((n >> 8) & 255) * 587 + (n & 255) * 114) / 1000 > 150; };
/** Puts a team's shirt on somebody. */
export const wearShirt = (c, kit, number) => printShirt(c, (g, back) => drawShirt(g, kit, { number, back }));
