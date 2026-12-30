// How characters move. A move is a function (p, t, c) that says how far each joint turns at time t (seconds since it began).
//   p.turn('armL', x, y, z)   radians, on top of whatever else is playing. All zeros is standing straight, arms hanging, palms in.
//   p.shift(x, y, z)          moves the hips, in metres of a body as sculpted (1.75 m tall)
//   c                         { time, phase, speed, seed } of this character
// x turns forwards and back (an arm or a thigh swings FORWARD with minus x; a knee bends with plus x, an elbow with minus x),
// y turns about the upright, z tips sideways (an arm lifts away from the body with plus z on L, minus z on R).
import { BONE, BONES, PARENT, ARM } from './rig.js';
const { sin, cos, max, abs, PI } = Math;
export class Pose {
  constructor() { this.turns = new Float32Array(BONES.length * 3); this.at = new Float32Array(3); this.much = 1; this.only = null; }
  clear() { this.turns.fill(0); this.at.fill(0); this.much = 1; this.only = null; }
  turn(name, x = 0, y = 0, z = 0) { const b = BONE[name]; if (this.only && !this.only.has(b)) return; const i = b * 3, k = this.much, t = this.turns; t[i] += x * k; t[i + 1] += y * k; t[i + 2] += z * k; }
  /** The same on both sides, mirrored. */
  both(name, x = 0, y = 0, z = 0) { this.turn(name + 'L', x, y, z); this.turn(name + 'R', x, -y, -z); }
  shift(x, y, z) { if (this.only) return; this.at[0] += x * this.much; this.at[1] += y * this.much; this.at[2] += z * this.much; }
}
const from = root => new Set(BONES.map((_, i) => i).filter(i => { for (let b = i; b >= 0; b = PARENT[b]) if (b === BONE[root]) return true; return false; }));
/** For a move that leaves the legs to whatever else is playing. */
export const MASKS = { upper: from('spine'), head: from('head'), armL: from('collarL'), armR: from('collarR'), legs: new Set([...from('thighL'), ...from('thighR'), BONE.hips]) };

/** Closes a hand: 0 flat, 1 a fist. */
export const grip = (p, side, much) => { p.turn('index' + side, 0, 0, (side === 'L' ? -1 : 1) * much * 1.35); p.turn('indexTip' + side, 0, 0, (side === 'L' ? -1 : 1) * much * 1.2); p.turn('grip' + side, 0, 0, (side === 'L' ? -1 : 1) * much * 1.45); p.turn('gripTip' + side, 0, 0, (side === 'L' ? -1 : 1) * much * 1.25); p.turn('thumb' + side, -0.25 * much, 0, (side === 'L' ? -1 : 1) * much * 0.6); };
/** How far each joint of a leg turns through one stride, from one heel touching down to the same heel again, in degrees at every tenth of it. The way people really walk and run. */
const GAIT = {
  walk: { hip: [27, 24, 15, 5, -5, -12, -3, 14, 27, 31], knee: [4, 15, 16, 9, 4, 9, 36, 60, 46, 14], foot: [1, -7, 0, 5, 10, 7, -19, -9, 1, 4], stand: 0.6 },
  run: { hip: [38, 34, 20, 4, -13, -20, -6, 20, 46, 50], knee: [18, 42, 38, 24, 16, 30, 68, 104, 92, 48], foot: [6, 15, 23, 15, -10, -24, -14, 0, 6, 7], stand: 0.36 } };
const at = (list, u) => { const n = list.length, x = (u - Math.floor(u)) * n, i = Math.floor(x), t = x - i, [a, b, c, d] = [-1, 0, 1, 2].map(k => list[(i + k + n) % n]); return (b + 0.5 * t * (c - a + t * (2 * a - 5 * b + 4 * c - d + t * (3 * (b - c) + d - a)))) * PI / 180; };
const THIGH = 0.41, SHIN = 0.405, SOLE = 0.085;
/** One leg somewhere in its stride: angles, how far the sole reaches below the hip, and how far in front of it the foot is. */
const leg = (g, u, big) => { const hip = at(g.hip, u) * big, knee = at(g.knee, u) * (0.35 + 0.65 * big), foot = at(g.foot, u) * big, pitch = hip - knee + foot; return { hip, knee, foot, pitch, reach: THIGH * cos(hip) + SHIN * cos(hip - knee) + SOLE * cos(pitch) + max(0.125 * sin(-pitch), 0.05 * sin(pitch)), ahead: THIGH * sin(hip) + SHIN * sin(hip - knee) }; };
const WHOLE = THIGH + SHIN + SOLE;
/** Both legs of a walk or a run at one moment, for games that pose bodies their own way: { L, R, dip }, in radians, and how far hips move up or down. phase counts the left foot's heel strike as 0. */
export const legs = (kind, phase, big = 1) => { const g = GAIT[kind], u = phase / (PI * 2), L = leg(g, u, big), R = leg(g, u + 0.5, big); return { L, R, dip: max(L.reach, R.reach) - WHOLE + (kind === 'run' ? max(0, -cos(phase * 2 + 0.75)) * 0.055 * big : 0) }; };
/** Radians of c.phase for every metre walked, so that a foot on the ground stays where it is. `big`: how long the steps are, 1 is an ordinary walk.
 *  It's the heel that stands still first and the ball of the foot after, so the ground covered is counted from whichever is down. */
const paces = new Map();
export const pace = (kind, big = 1) => {
  const key = kind + Math.round(big * 100); let v = paces.get(key); if (v) return v; const g = GAIT[kind], N = 60, ends = l => [[-0.045, 0], [0.1, 0]].map(([z]) => ({ y: -SOLE * cos(l.pitch) + z * sin(l.pitch), z: l.ahead + SOLE * sin(l.pitch) + z * cos(l.pitch) })); let far = 0, was = null;
  for (let i = 0; i <= N; ++i) { const now = ends(leg(g, 0.02 + (g.stand - 0.04) * i / N, big)); if (was) { const k = now[0].y < now[1].y ? 0 : 1; far += was[k].z - now[k].z; } was = now; }
  paces.set(key, v = (g.stand - 0.04) * PI * 2 / far); return v; };
/** How long the steps are at a speed (metres a second). */
export const stridesAt = (kind, speed) => kind === 'run' ? max(0.75, min(1.25, 0.55 + speed * 0.13)) : max(0.45, min(1.18, 0.5 + speed * 0.38));
const { min } = Math;
/** Walking and running. c.big: how long the steps are; c.lean: leaning into a bend (-1 to 1); c.push: speeding up (1) or slowing down (-1); c.swagger: 0 to 1.
 *  Everything follows from the feet: hips drop, turn and shift over the foot that stands, the shoulders turn the other way, arms swing late, and the head stays level. */
const stride = (p, c, kind) => {
  const g = GAIT[kind], run = kind === 'run', big = c.big ?? 1, u = c.phase / (PI * 2), L = leg(g, u, big), R = leg(g, u + 0.5, big), s = sin(c.phase + 0.35), k = cos(c.phase), swag = c.swagger ?? 0.5, bend = c.lean ?? 0, push = c.push ?? 0;
  const over = sin(c.phase - (run ? 0.2 : 0.55)), fly = run ? max(0, -cos(c.phase * 2 + 0.75)) * 0.055 * big : 0, dip = max(L.reach, R.reach) - WHOLE;      // over: 1 while the left foot carries
  p.shift(over * (run ? 0.012 : 0.026 + swag * 0.012), dip + fly, 0); p.turn('hips', (run ? 0.12 : 0.02) + push * 0.05, k * -(run ? 0.14 : 0.13) * big, bend * 0.1 + over * (run ? 0.035 : 0.05));
  p.turn('spine', (run ? 0.07 : 0.015) + push * 0.04, k * 0.09 * big, bend * 0.05 - over * 0.045); p.turn('chest', (run ? 0.05 : 0.01) + abs(s) * 0.02 - swag * 0.03, k * (0.17 + (run ? 0.12 : 0.04)) * big, -over * (0.03 + swag * 0.05) + bend * 0.04);
  p.turn('neck', -(run ? 0.08 : 0) + swag * 0.015, -k * 0.06 * big); p.turn('head', -(run ? 0.12 : 0.01) - push * 0.06 + sin(c.phase * 2 - 0.9) * (run ? 0.02 : 0.018 + swag * 0.025), -k * 0.07 * big, over * 0.02 - bend * 0.12);
  for (const [n, l, m, v] of [['L', L, 1, u], ['R', R, -1, u + 0.5]]) {
    p.turn('thigh' + n, -l.hip, m * 0.05, m * (0.015 - (run ? 0.03 : 0)) - over * (run ? 0.035 : 0.05)); p.turn('shin' + n, l.knee); p.turn('foot' + n, -l.foot); p.turn('toes' + n, -max(0, -l.pitch) * ((v % 1 + 1) % 1 < 0.7 ? 0.8 : 0.2));
    const swing = cos(c.phase - 0.28 + (m > 0 ? 0 : PI)), hand = cos(c.phase - 0.75 + (m > 0 ? 0 : PI)), arms = run ? 0.62 : 0.3 + swag * 0.08;      // the arm goes back as this side's leg goes forward
    p.turn('collar' + n, 0, m * -swing * 0.05, m * (over * m > 0 ? -0.03 : 0.03) * (0.5 + swag)); p.turn('arm' + n, (swing * arms + (run ? 0.16 : 0.02)) * (0.4 + 0.6 * big), 0, m * (run ? 0.1 : 0.045 + swag * 0.03)); p.turn('forearm' + n, run ? -1.35 + hand * 0.28 : -(0.26 + swag * 0.08) - (0.5 - 0.5 * hand) * 0.42 * big, m * (run ? 0.35 : 0.12)); p.turn('hand' + n, hand * (run ? 0.05 : 0.14), 0, 0); grip(p, n, run ? 0.75 : 0.3);
  }
};
export const MOVES = {
  idle(p, t, c) { const b = sin(t * 1.7), w = sin(t * 0.36 + c.seed); p.shift(w * 0.012, b * 0.0015 - 0.004, 0); p.turn('hips', 0, 0, w * 0.022); p.turn('thighL', -0.02, 0.09, -w * 0.022 + 0.05); p.turn('thighR', -0.02, -0.09, -w * 0.022 - 0.05); p.both('shin', 0.05); p.both('foot', -0.03, 0, -0.045); p.turn('chest', b * 0.014, w * 0.03, -w * 0.02); p.both('collar', 0, 0, b * 0.012); p.both('arm', 0.03 + b * 0.008, 0, 0.02); p.both('forearm', -0.2 - b * 0.012); p.turn('head', sin(t * 0.7) * 0.025, sin(t * 0.43 + c.seed) * 0.13, sin(t * 0.31) * 0.025); for (const s of ['L', 'R']) grip(p, s, 0.17); },
  walk(p, t, c) { stride(p, c, 'walk'); },
  run(p, t, c) { stride(p, c, 'run'); },
  sit(p, t, c) { const b = sin(t * 1.6); p.shift(0, -0.4, -0.02); p.turn('spine', -0.04); p.turn('chest', b * 0.014 + 0.05); p.both('thigh', -1.5, 0.1, 0.09); p.both('shin', 1.42); p.both('foot', 0.08); p.both('arm', -0.42, -0.1, 0.02); p.both('forearm', -0.72, 0.28); p.turn('head', sin(t * 0.7) * 0.03, sin(t * 0.4 + c.seed) * 0.16); for (const s of ['L', 'R']) grip(p, s, 0.25); },
  desk(p, t, c) { MOVES.sit(p, t, c); p.turn('spine', 0.1); p.turn('chest', 0.1); p.turn('head', -0.1); p.turn('armL', -0.42 + sin(t * 1.1) * 0.02, 0, 0.05); p.turn('armR', -0.46 + sin(t * 1.4) * 0.03, 0, -0.05); p.both('forearm', -0.32); p.both('hand', 0, 0, 0.12); },
  wave(p, t) { p.turn('armL', 0.05, 0, 0.02); p.turn('forearmL', -0.18); p.turn('collarR', 0, 0, -0.18); p.turn('armR', -0.2, 0, -1.3); p.turn('forearmR', -0.15, 0, -1.5 + sin(t * 9) * 0.3); p.turn('handR', 0, 0, sin(t * 9 - 0.6) * 0.22); p.turn('chest', 0, 0, 0.05); p.turn('head', -0.03, 0.05, 0.09); grip(p, 'L', 0.2); },
  /** Changes step every eight beats: the bounce, then rocking from side to side with the arms low. */
  dance(p, t, c) { const b = c?.beat === undefined ? t * 6.6 : c.beat * PI; if (b / PI % 16 >= 8) return MOVES.rock(p, t, c); const s = sin(b / 2), k = sin(b); p.shift(s * 0.045, -0.055 - 0.03 * k, 0); p.turn('hips', 0, s * 0.2, s * 0.13); p.turn('spine', 0.05, 0, -s * 0.1); p.turn('chest', k * 0.06, -s * 0.26, -s * 0.1); p.turn('head', k * 0.13, s * 0.12, s * 0.07); p.both('thigh', -0.32 - 0.14 * k, 0.12, 0.06); p.turn('thighL', 0, 0, -s * 0.13); p.turn('thighR', 0, 0, -s * 0.13); p.both('shin', 0.6 + 0.26 * k); p.both('foot', -0.28 - 0.12 * k); p.turn('armL', -0.75 - 0.35 * s, 0, 0.35); p.turn('armR', -0.75 + 0.35 * s, 0, -0.35); p.turn('forearmL', -1.35 - 0.3 * k, 0.3); p.turn('forearmR', -1.35 + 0.3 * k, -0.3); for (const n of ['L', 'R']) grip(p, n, 0.65); },
  /** Feeling the beat: the head nods, the knees give a little. */
  nod(p, t, c) { MOVES.idle(p, t, c); const b = c.beat === undefined ? t * 9.4 : c.beat * PI * 2, k = max(0, sin(b)); p.shift(0, -0.012 * k, 0); p.turn('head', 0.05 + 0.17 * k); p.turn('neck', 0.05 * k); p.turn('chest', 0.03 * k, sin(b / 4) * 0.05); p.both('thigh', -0.05 * k); p.both('shin', 0.1 * k); p.both('foot', -0.05 * k); p.both('collar', 0, 0, 0.05 * k); p.turn('armR', -0.18, 0, -0.06); p.turn('forearmR', -0.75 - 0.1 * k, 0.2); grip(p, 'R', 0.5); },
  /** Weight back on one leg, chin up, hands low. */
  lean(p, t, c) { const b = sin(t * 1.5); p.shift(-0.035, -0.012, -0.02); p.turn('hips', -0.05, 0.16, 0.07); p.turn('spine', -0.06, 0, -0.06); p.turn('chest', -0.07 + b * 0.014, -0.1, -0.05); p.turn('head', -0.07, 0.06 + sin(t * 0.43 + c.seed) * 0.1, 0.07); p.turn('thighL', -0.12, 0.22, 0.09); p.turn('thighR', 0.05, -0.12, -0.13); p.turn('shinL', 0.16); p.turn('shinR', 0.05); p.turn('footL', -0.02, 0, -0.12); p.turn('footR', -0.02, 0, 0.02); p.both('collar', 0, 0, -0.03); p.both('arm', 0.16, 0, 0.16); p.both('forearm', -0.62, 0.55); for (const s of ['L', 'R']) grip(p, s, 0.55); },
  // Feelings and things to do, for the creator and for games.
  rock(p, t, c) { const b = c?.beat === undefined ? t * 6.6 : c.beat * PI, s = sin(b / 2), k = abs(cos(b / 2)); p.shift(s * 0.085, -0.075 - 0.03 * k, 0); p.turn('hips', 0.06, -s * 0.16, 0); p.turn('spine', 0.12, 0, s * 0.12); p.turn('chest', 0.08, s * 0.3, s * 0.1); p.turn('head', 0.02 + k * 0.14, -s * 0.2, -s * 0.12); p.turn('thighL', -0.42, 0.2, 0.16 - s * 0.1); p.turn('thighR', -0.42, -0.2, -0.16 - s * 0.1); p.both('shin', 0.78); p.both('foot', -0.36, 0, -0.1); p.turn('armL', -0.45 + s * 0.55, 0, 0.3); p.turn('armR', -0.45 - s * 0.55, 0, -0.3); p.turn('forearmL', -0.95, 0.35); p.turn('forearmR', -0.95, -0.35); for (const n of ['L', 'R']) grip(p, n, 0.8); },
  hip(p, t, c) { const b = sin(t * 1.5); p.shift(0.03, -0.006, 0); p.turn('hips', 0, 0.06, -0.07); p.turn('spine', 0, 0, 0.05); p.turn('chest', -0.04 + b * 0.013, 0, 0.03); p.turn('head', -0.03, sin(t * 0.4 + c.seed) * 0.12, 0.03); p.turn('thighL', 0.02, 0.05, 0.05); p.turn('thighR', -0.14, -0.2, 0.0); p.turn('shinR', 0.24); p.turn('footL', 0, 0, 0.02); p.turn('footR', -0.08); p.turn('armL', 0.3, 0, 0.62); p.turn('forearmL', -0.15, 0, -1.5); p.turn('handL', 0, 0, 0.35); p.turn('armR', 0.05, 0, -0.1); p.turn('forearmR', -0.18, 0.1); grip(p, 'L', 0.35); grip(p, 'R', 0.3); },
  crossed(p, t) { const b = sin(t * 1.6) * 0.012; p.turn('chest', -0.03 + b); p.turn('collarL', 0, -0.1); p.turn('collarR', 0, 0.1); p.turn('armL', -0.5, 0, 0.1); p.turn('forearmL', -1.3, -1.25, 0); p.turn('armR', -0.62, 0, -0.1); p.turn('forearmR', -1.36, 1.25, 0); p.turn('head', -0.03, 0.1, 0.04); grip(p, 'L', 0.35); grip(p, 'R', 0.35); },
  hips(p, t) { const b = sin(t * 1.6) * 0.012; p.turn('chest', b, 0, 0.03); p.both('arm', 0.38, 0, 0.78); p.both('forearm', -0.42, 0, -1.72); p.both('hand', 0, 0, 0.5); p.turn('hips', 0, 0, 0.05); p.turn('thighL', 0, 0, -0.05); p.turn('thighR', 0, 0, -0.05); p.turn('head', 0, 0, -0.04); grip(p, 'L', 0.4); grip(p, 'R', 0.4); },
  cheer(p, t) { const b = sin(t * 9); p.shift(0, max(0, b) * 0.07 - 0.02, 0); p.both('arm', -0.25, 0, 2.05 + b * 0.1); p.both('forearm', 0, 0, 0.6 + b * 0.15); p.turn('chest', -0.1); p.turn('head', -0.16); p.both('thigh', -0.12); p.both('shin', 0.22 - b * 0.12); for (const n of ['L', 'R']) grip(p, n, 1); },
  ready(p, t, c) { const b = sin(t * 2.4 + c.seed) * 0.01; p.shift(0, -0.13 + b, -0.03); p.turn('spine', 0.18); p.turn('chest', 0.16); p.turn('head', -0.28); p.both('thigh', -0.72, 0.16, 0.2); p.both('shin', 0.98); p.both('foot', -0.28, 0, -0.18); p.both('arm', -0.42, 0, 0.42); p.both('forearm', -0.95, 0.1); for (const n of ['L', 'R']) grip(p, n, 0.18); },
};
/** Adds a move. Games keep theirs in their own files: addMove('dribble', (p, t, c) => { … }). */
export function addMove(name, run) { if (MOVES[name] && MOVES[name] !== run) throw new Error(`There's already a move called ${name}.`); MOVES[name] = run; }

export const HANG = -(PI / 2 + Math.atan2(ARM.y, ARM.x)), LIMB = BONES.map(([n]) => /^(arm|forearm|hand|index|grip|thumb)/.test(n) ? (n.endsWith('L') ? 1 : -1) : 0), TOP = BONES.map(([n]) => n.startsWith('arm')), COLLAR = BONES.map(([n]) => n === 'collarL' ? 1 : n === 'collarR' ? -1 : 0), SLOPE = 0.13;
const times = (a, b, o) => { const [ax, ay, az, aw] = a, [bx, by, bz, bw] = b; o[0] = aw * bx + ax * bw + ay * bz - az * by; o[1] = aw * by - ax * bz + ay * bw + az * bx; o[2] = aw * bz + ax * by - ay * bx + az * bw; o[3] = aw * bw - ax * bx - ay * by - az * bz; return o; };
const A = [0, 0, 0, 1], B = [0, 0, 0, 1];
/** Turns a pose into one quaternion per bone. The arms are sculpted held out, so they are brought down here. */
/** drop: how far each arm (L, R) was sculpted from hanging down, if it wasn't at the usual angle. */
export function settle(pose, hang, out, drop) {
  const t = pose.turns;
  for (let b = 0; b < BONES.length; ++b) {
    const x = t[b * 3] / 2, y = t[b * 3 + 1] / 2, z = (t[b * 3 + 2] + (TOP[b] ? LIMB[b] * (hang + SLOPE) : -COLLAR[b] * SLOPE)) / 2, cx = cos(x), sx = sin(x), cy = cos(y), sy = sin(y), cz = cos(z), sz = sin(z);
    // z last, so lifting an arm sideways and swinging it stay apart.
    A[0] = sx * cy * cz - cx * sy * sz; A[1] = cx * sy * cz + sx * cy * sz; A[2] = cx * cy * sz - sx * sy * cz; A[3] = cx * cy * cz + sx * sy * sz;
    const l = LIMB[b], q = out[b];
    if (!l) { q[0] = A[0]; q[1] = A[1]; q[2] = A[2]; q[3] = A[3]; continue; }
    const h = (drop ? -drop[l > 0 ? 0 : 1] : HANG) * l / 2, down = [0, 0, sin(h), cos(h)]; times(A, down, B); if (TOP[b]) { q[0] = B[0]; q[1] = B[1]; q[2] = B[2]; q[3] = B[3]; } else times([0, 0, -sin(h), cos(h)], B, q);
  }
  return out;
}
/** What the face does. blink, talk and open 0 to 1; smile -1 to 1.3; brows, worry and side -1 to 1; lid is how sleepy; look is where the eyes point (across, up) in radians. */
export function faceOf({ blink = 0, talk = 0, smile = 0.25, brows = 0, lid = 0, worry = 0, open = 0, side = 0, round = 0, stretch = 0, tilt = 0, look }, pose, shifts) {
  const mouth = Math.min(1, Math.max(talk, open)), up = look?.[1] ?? 0, over = look?.[0] ?? 0, shut = -0.52 + lid * 0.7 - up * 0.5, closed = 0.62;
  for (const [n, s] of [['L', 1], ['R', -1]]) { pose.turn('lid' + n, shut + Math.max(0, -side * s) * 0.16 + blink * (closed - shut), 0, s * (tilt - worry * 0.16)); pose.turn('eye' + n, -up, over); }
  // A hand opens the whole mouth from behind: wide for a loud word, less for a round one.
  pose.turn('jaw', mouth * (0.4 - round * 0.1));
  const wide = Math.max(0, smile), low = Math.max(0, -smile), v = shifts;
  v.jaw[1] = 0.0026 * (1 - mouth); v.jaw[2] = round * 0.006 * mouth;
  for (const [k, s] of [['lipL', 1], ['lipR', -1]]) { const q = 1 + side * s * 0.75, l = v[k]; l[0] = (wide * 0.0044 - low * 0.0004) * q - mouth * 0.0016 - round * 0.0052 + stretch * 0.0042; l[1] = (wide * 0.005 - low * 0.0105) * q - 0.0006 - mouth * 0.0008 * (1 - wide * 0.6); l[2] = -wide * 0.0021 + round * 0.0032 - stretch * 0.0012; }
  for (const [k, s] of [['browL', 1], ['browR', -1]]) { v[k][1] = brows * 0.0098 + talk * 0.0008 + side * s * 0.0075 - Math.max(0, -worry) * 0.0045; v[k][0] = Math.min(0, worry) * 0.0022; v[k][2] = Math.abs(v[k][1]) * 0.55 + Math.abs(worry * 0.4 + side * s * 0.1) * 0.012; pose.turn(k, 0, 0, s * (worry * -0.4 + brows * 0.07 + side * s * 0.1)); }
}
