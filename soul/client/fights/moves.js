// How bodies fight. Every punch, kick, guard and fall is worked out here from angles; none is recorded or borrowed.
// The numbers mean what they mean in client/sports/moves.js. Written for somebody who leads with the left: L in front, R behind.
import { GETUP, lockOf, MOVES } from '../../server/fights/rules.mjs';
import { Vector3 } from 'three';
import { BONE } from '../characters/rig.js';
import { mirrored } from '../sports/moves.js';

import { curve, falls, flow, quick } from './flow.js';
import { fallen, footed } from './ground.js';
const { PI, sin, cos, min, max, hypot, asin, acos, atan2 } = Math, clamp = (v, a = 0, b = 1) => min(b, max(a, v)), mix = (a, b, t) => a + (b - a) * t, soft = t => { const c = clamp(t); return c * c * (3 - 2 * c); };
const NEUTRAL = { ro: 0.1, lo: 0.1, re: 0.22, le: 0.22, po: 0.05, qo: 0.05, tx: 0.03, ft: 1, grip: 1, fist: 1 };
const KEYS = ['hy', 'hx', 'hr', 'hz', 'tx', 'ty', 'tz', 'nx', 'ny', 'rx', 'ry', 'ro', 're', 'lx', 'ly', 'lo', 'le', 'px', 'po', 'pk', 'qx', 'qo', 'qk', 'pf', 'qf', 'ft', 'by', 'bz', 'bx', 'turn', 'near', 'yaw', 'grip', 'fist'];
const blend = (a, b, t) => { const out = {}; for (const k of KEYS) out[k] = mix(a[k] ?? NEUTRAL[k] ?? 0, b[k] ?? NEUTRAL[k] ?? 0, t); return out; };
const between = (u, list, loose = 0) => flow(u, list, KEYS, NEUTRAL, loose);
/** A little further the way a hit was going, with what isn't standing on anything. */
const past = (from, to, much) => { const out = { ...to }; for (const k of ['ty', 'tx', 'tz', 'ny', 'rx', 'ry', 'ro', 'lx', 'ly', 'lo']) out[k] = (to[k] ?? 0) + clamp(((to[k] ?? 0) - (from[k] ?? 0)) * much, -0.22, 0.22); return out; };

const LEG = 0.8155, HIP = 0.085;
/** One leg from where its foot is: `f` ahead of the hip and `s` out to its own side, the hip `h` over it. */
const legTo = (f, s, h) => { const o = atan2(s, h), l = min(LEG - 0.002, hypot(h, s, f)), bend = acos(clamp(l / LEG)); return { x: asin(clamp(f / l, -1, 1)) + bend, k: bend * 2, o }; };
/** Both feet on the ground: the left `lead` ahead and the right as far behind, hips `low` metres down. */
export function stance(low = 0.09, lead = 0.21, wide = 0.11, sway = 0, hr = 0) { return { ...planted(low, [lead, wide], [-lead, wide], sway, hr), ft: 1 }; }
/** Legs for two feet that stay put on the ground, each [ahead, out], while the hips over them drop, sway back and turn. */
function planted(low, l, r, sway, hr, up = [0, 0]) {
  const c = cos(hr), n = sin(hr), leg = ([f, o], side, lift) => { const x = side * (HIP + o) - side * HIP * c, z = f + sway + side * HIP * n; return legTo(x * n + z * c, side * (x * c - z * n), LEG - low - lift); }, L = leg(l, 1, up[0]), R = leg(r, -1, up[1]);
  return { hy: -low, hr, bz: -sway, qx: L.x, qk: L.k, qo: L.o, px: R.x, pk: R.k, po: R.o };
}

const ARMS = { rx: 0.72, ro: 0.2, ry: -0.35, re: 2.02, lx: 0.98, lo: 0.16, ly: -0.3, le: 1.72, grip: 1, fist: 1 };
/** Ready: side on, chin down, hands up. */
export const READY = { ...stance(0.085, 0.21, 0.11, 0, -0.42), ty: -0.12, ny: 0.5, tx: 0.16, nx: 0.12, ...ARMS };
/** How each style stands and waits. */
export const STANCES = { street: READY,
  boxing: { ...READY, ...stance(0.11, 0.23, 0.09, 0, -0.55), ty: -0.16, ny: 0.62, tx: 0.24, nx: 0.1, rx: 0.86, ro: 0.1, re: 2.2, lx: 0.86, lo: 0.06, le: 1.95 },
  kickboxing: { ...READY, ...stance(0.05, 0.16, 0.12, 0, -0.26), ty: -0.06, ny: 0.3, tx: 0.05, nx: 0.14, rx: 0.98, ro: 0.24, re: 2.05, lx: 1.16, lo: 0.22, le: 1.75 },
  wrestling: { ...READY, ...stance(0.22, 0.2, 0.2, 0, -0.2), ty: -0.04, ny: 0.22, tx: 0.52, nx: -0.22, rx: 0.62, ro: 0.42, ry: -0.2, re: 1.15, lx: 0.82, lo: 0.4, ly: -0.2, le: 0.95, grip: 0.4, fist: 0 },
  submissions: { ...READY, ...stance(0.15, 0.22, 0.16, 0, -0.36), ty: -0.08, ny: 0.4, tx: 0.34, nx: -0.06, rx: 0.8, ro: 0.26, re: 1.6, lx: 1.1, lo: 0.24, le: 1.2, grip: 0.25, fist: 0 },
  muaythai: { ...READY, ...stance(0.035, 0.15, 0.13, 0, -0.16), ty: -0.04, ny: 0.2, tx: 0, nx: 0.18, rx: 1.15, ro: 0.32, re: 1.95, lx: 1.4, lo: 0.3, le: 1.5 },
  karate: { ...READY, ...stance(0.2, 0.32, 0.1, 0, -0.5), ty: -0.1, ny: 0.55, tx: 0.02, nx: 0.05, rx: 0.1, ro: 0.16, ry: 0, re: 1.75, lx: 1.15, lo: 0.1, ly: -0.1, le: 0.95 },
  taekwondo: { ...READY, ...stance(0.05, 0.24, 0.05, 0, -0.8), ty: -0.16, ny: 0.85, tx: 0.02, nx: 0.05, rx: 0.62, ro: 0.12, re: 2.0, lx: 0.55, lo: 0.2, le: 1.1 },
  judo: { ...READY, ...stance(0.14, 0.17, 0.18, 0, -0.18), ty: -0.04, ny: 0.2, tx: 0.24, nx: -0.02, rx: 1.0, ro: 0.3, ry: -0.1, re: 0.95, lx: 1.15, lo: 0.3, ly: -0.1, le: 0.75, grip: 0.35, fist: 0 },
  capoeira: { ...READY, ...stance(0.26, 0.27, 0.2, 0, -0.3), ty: -0.2, tz: 0.12, ny: 0.45, tx: 0.42, nx: -0.12, rx: 1.35, ro: 0.45, re: 1.5, lx: 0.35, lo: 0.75, le: 0.9, grip: 0.3, fist: 0 } };
const COVER = { ...stance(0.14, 0.2, 0.13, 0, -0.22), ty: -0.05, ny: 0.24, tx: 0.3, nx: 0.24, rx: 1.12, ro: 0.02, ry: -0.42, re: 2.2, lx: 1.16, lo: 0.02, ly: -0.42, le: 2.2, grip: 1, fist: 1 };

// Each move: how it's wound up, where it lands, and what's left as it comes back.
const HITS = {
  jab: { arm: 'L', wind: { ...READY, le: 1.95 }, land: { ...READY, ...stance(0.1, 0.21, 0.11, -0.12, -0.7), ty: -0.28, ny: 0.92, tx: 0.2, nx: -0.02, lx: 1.86, lo: 0.02, ly: 0, le: 0.04, rx: 0.86, re: 2.15 } },
  cross: { arm: 'R', wind: { ...READY, ...stance(0.12, 0.21, 0.11, 0.05, -0.55), ty: -0.3, ny: 0.75, rx: 0.5, re: 2.2 }, land: { ...READY, ...stance(0.14, 0.21, 0.11, -0.17, 0.42), ty: 0.5, ny: -0.8, tx: 0.24, nx: -0.02, rx: 1.88, ro: 0.02, ry: 0, re: 0.03, lx: 0.95, le: 2.1, pf: 0.45 } },
  hook: { arm: 'L', wind: { ...READY, ...stance(0.14, 0.21, 0.11, 0, -0.75), ty: -0.5, ny: 1.05, lx: 0.9, lo: 0.9, ly: 0, le: 1.4 }, land: { ...READY, ...stance(0.13, 0.21, 0.11, -0.12, 0.2), ty: 0.4, ny: -0.5, tx: 0.12, lx: 1.55, lo: 0.5, ly: -0.6, le: 1.25, rx: 0.9, re: 2.15, qf: 0.3 } },
  upper: { arm: 'R', wind: { ...READY, ...stance(0.27, 0.21, 0.13, 0, -0.62), ty: -0.42, tx: 0.42, tz: 0.12, ny: 0.8, nx: -0.12, rx: -0.12, ro: 0.2, ry: 0, re: 1.55 }, land: { ...READY, ...stance(0.05, 0.21, 0.11, -0.16, 0.36), ty: 0.42, tx: -0.06, ny: -0.6, nx: -0.1, rx: 1.95, ro: 0, ry: -0.2, re: 1.1, lx: 0.9, le: 2.05, pf: 0.5 } },
  front: { wind: { ...READY, ...pick(-0.05), hr: 0.05, tx: 0.08, px: 1.55, pk: 2.0, po: 0.04, ft: 0.4 }, land: { ...READY, ...pick(-0.03), hr: 0.3, ty: -0.2, ny: 0, tx: -0.36, nx: 0.3, px: 1.62, pk: 0.05, po: 0.02, ft: 0.05, rx: 0.35, ro: 0.4, re: 1.6, lx: 0.9, le: 1.9 } },
  round: { wind: { ...READY, ...pick(-0.05), turn: 0.4, hr: 0.15, hz: -0.15, tz: -0.1, ty: -0.2, px: 1.15, pk: 2.0, po: 0.95, qo: 0.18, ft: 0.2 }, land: { ...READY, ...pick(0), turn: 0.98, hr: 0.3, hz: -0.5, tz: -0.3, ty: -0.5, ny: -0.85, tx: 0.06, px: 1.5, pk: 0.06, po: 1.3, qo: 0.52, ft: 0, pf: 0.5, rx: -0.3, ro: 0.55, re: 0.6, lx: 1.05, le: 1.95 } },
  sweep: { wind: { ...READY, ...stance(0.38, 0.18, 0.12, 0, -0.4), tx: 0.5, ny: 0.4 }, land: { ...READY, ...low(), turn: 0.7, hr: 0.25, tx: 0.52, ty: -0.2, ny: -0.6, nx: -0.2, rx: 0.2, ro: 0.75, re: 0.7, lx: 0.95, le: 1.7 } },
  // Boxing: low hooks dig in from bent knees, and the overhand comes over the top.
  body: { arm: 'L', wind: { ...READY, ...stance(0.24, 0.21, 0.13, 0.02, -0.75), ty: -0.4, tx: 0.42, tz: 0.12, ny: 0.8, lx: 0.45, lo: 0.6, ly: 0, le: 1.5 }, land: { ...READY, ...stance(0.26, 0.22, 0.13, -0.14, 0.1), ty: 0.3, tx: 0.46, tz: 0.1, ny: -0.3, nx: -0.2, lx: 1.2, lo: 0.42, ly: -0.5, le: 1.1, rx: 0.95, re: 2.2, qf: 0.3 } },
  overhand: { arm: 'R', wind: { ...READY, ...stance(0.16, 0.21, 0.12, 0.08, -0.7), ty: -0.45, tz: -0.1, ny: 0.9, rx: 1.2, ro: 1.0, ry: 0.2, re: 1.9 }, land: { ...READY, ...stance(0.2, 0.24, 0.13, -0.2, 0.5), ty: 0.6, tx: 0.42, tz: 0.18, ny: -0.8, nx: -0.24, rx: 2.0, ro: 0.3, ry: -0.3, re: 0.5, lx: 0.95, le: 2.1, pf: 0.55 } },
  liver: { arm: 'L', wind: { ...READY, ...stance(0.32, 0.22, 0.15, 0, -0.8), ty: -0.5, tx: 0.5, tz: 0.22, ny: 0.95, nx: -0.1, lx: 0.1, lo: 0.45, ly: 0, le: 1.45 }, land: { ...READY, ...stance(0.16, 0.22, 0.13, -0.18, 0.28), ty: 0.42, tx: 0.24, tz: -0.06, ny: -0.5, lx: 1.15, lo: 0.24, ly: -0.3, le: 1.2, rx: 1.0, re: 2.2, qf: 0.4 } },
  // Kickboxing.
  low: { wind: { ...READY, ...pick(-0.06), turn: 0.3, hr: 0.1, hz: -0.05, ty: -0.2, px: 0.35, pk: 1.3, po: 0.6, qo: 0.14, ft: 0.3 }, land: { ...READY, ...pick(-0.05), turn: 0.85, hr: 0.3, hz: -0.14, tz: -0.1, ty: -0.5, ny: -0.75, tx: 0.12, px: 0.72, pk: 0.14, po: 0.72, qo: 0.24, ft: 0.1, pf: 0.4, rx: -0.2, ro: 0.5, re: 0.7, lx: 1.1, le: 1.9 } },
  knee: { wind: { ...READY, ...stance(0.1, 0.21, 0.11, -0.04, -0.4), tx: 0.1, rx: 1.75, ro: 0.2, re: 0.7, lx: 1.8, lo: 0.2, le: 0.6, grip: 0.7, fist: 0.4 }, land: { ...READY, ...pick(-0.01), hr: 0.4, tx: -0.24, nx: 0.42, ny: 0, ty: -0.1, px: 1.85, pk: 2.1, po: 0.02, ft: 0.1, pf: 0.5, rx: 0.95, ro: 0.3, re: 1.6, lx: 1.0, lo: 0.3, le: 1.6, grip: 0.8, fist: 0.5 } },
  elbow: { wind: { ...READY, ...stance(0.1, 0.21, 0.11, 0, -0.75), ty: -0.5, ny: 1.0, lx: 1.1, lo: 1.0, ly: -0.3, le: 2.3 }, land: { ...READY, ...stance(0.1, 0.22, 0.11, -0.2, 0.35), ty: 0.6, ny: -0.75, tx: 0.14, lx: 1.62, lo: 0.55, ly: -1.0, le: 2.35, rx: 0.95, re: 2.2, qf: 0.3 } },
  spin: { goes: PI * 2, wind: { ...READY, ...pick(-0.12), turn: 2.5, hr: 0, ty: 0.3, ny: 0.7, tx: 0.3, px: 0.95, pk: 1.9, po: 0.08, ft: 0.4, rx: 0.8, lx: 0.8 }, land: { ...READY, ...pick(-0.04), turn: PI, hr: 0, hx: 0.55, tx: 0.62, nx: -0.4, ty: 0.25, ny: 0.8, px: -0.98, pk: 0.05, po: 0.1, ft: 0, pf: -0.5, rx: 0.4, ro: 0.4, re: 1.4, lx: 0.5, lo: 0.4, le: 1.5 } },
  // Wrestling.
  forearm: { arm: 'R', wind: { ...READY, ...stance(0.16, 0.21, 0.14, 0.06, -0.6), ty: -0.55, ny: 0.8, rx: 1.0, ro: 0.95, ry: -0.2, re: 1.9 }, land: { ...READY, ...stance(0.14, 0.24, 0.13, -0.2, 0.5), ty: 0.62, ny: -0.8, tx: 0.24, rx: 1.55, ro: 0.35, ry: -0.9, re: 1.75, lx: 0.7, lo: 0.4, le: 1.3, pf: 0.5 } },
  ram: { wind: { ...READY, ...stance(0.26, 0.24, 0.14, 0.02, -0.5), ty: -0.3, tx: 0.5, nx: -0.3, rx: 0.3, ro: 0.2, re: 1.9, lx: 0.4, le: 1.9 }, land: { ...READY, ...stance(0.3, 0.32, 0.12, -0.16, 0.75), ty: 0.6, tx: 0.85, tz: 0.05, nx: -0.55, ny: -0.8, rx: 0.5, ro: 0.1, ry: -0.9, re: 2.1, lx: 0.3, lo: 0.5, le: 1.4, pf: 0.6 } },
  chop: { arm: 'both', wind: { ...READY, ...stance(0.03, 0.2, 0.13, 0.05, -0.1), ty: 0, ny: 0.1, tx: -0.28, nx: 0.25, rx: 2.75, ro: 0.05, ry: -0.35, re: 0.9, lx: 2.75, lo: 0.05, ly: -0.35, le: 0.9 }, land: { ...READY, ...stance(0.22, 0.24, 0.13, -0.18, 0), ty: 0, ny: 0, tx: 0.55, nx: -0.35, rx: 1.75, ro: 0, ry: -0.45, re: 0.35, lx: 1.75, lo: 0, ly: -0.45, le: 0.35, pf: 0.4 } },
  slam: { wind: { ...READY, ...stance(0.2, 0.24, 0.16, -0.05, -0.1), tx: 0.5, nx: -0.3, ny: 0.1, rx: 0.9, ro: 0.55, re: 0.7, lx: 0.9, lo: 0.55, le: 0.7, grip: 0.2, fist: 0 }, land: null }, press: { wind: null, land: null },
  takedown: { wind: { ...READY, ...stance(0.42, 0.34, 0.14, -0.1, -0.1), tx: 0.95, nx: -0.6, ny: 0.1, rx: 1.0, ro: 0.4, re: 0.5, lx: 1.0, lo: 0.4, le: 0.5, grip: 0.2, fist: 0 }, land: null },
  // Submissions.
  palm: { arm: 'R', wind: { ...READY, ...stance(0.12, 0.21, 0.13, 0.03, -0.5), ty: -0.3, ny: 0.7, rx: 0.7, re: 2.0, grip: 0.1, fist: 0 }, land: { ...READY, ...stance(0.13, 0.22, 0.13, -0.15, 0.35), ty: 0.42, ny: -0.65, tx: 0.2, rx: 1.75, ro: 0.05, ry: 0, re: 0.12, lx: 1.0, le: 1.5, grip: 0.1, fist: 0, pf: 0.4 } },
  trip: { wind: { ...READY, ...stance(0.16, 0.24, 0.13, -0.06, -0.2), tx: 0.28, rx: 1.3, ro: 0.35, re: 0.7, lx: 1.3, lo: 0.35, le: 0.7, grip: 0.3, fist: 0 }, land: null }, choke: { wind: null, land: null }, ankle: { wind: null, land: null },
  // Muay Thai.
  teep: { wind: { ...READY, ...pick(-0.03), hr: -0.05, tx: 0, px: 1.85, pk: 2.2, po: 0.02, ft: 0.4, rx: 1.1, re: 1.9, lx: 1.3, le: 1.6 }, land: { ...READY, ...pick(-0.01), hr: 0.42, ty: -0.3, ny: 0, tx: -0.5, nx: 0.42, px: 1.5, pk: 0.04, po: 0.02, ft: 0.05, pf: -0.2, rx: -0.2, ro: 0.4, re: 0.5, lx: 1.35, le: 1.4 } }, clinch: { wind: null, land: null },
  // Karate. The hand that isn't hitting goes back to the hip.
  reverse: { arm: 'R', wind: { ...READY, ...stance(0.2, 0.32, 0.1, 0.02, -0.6), ty: -0.25, ny: 0.8, tx: 0.02, rx: -0.45, ro: 0.12, ry: 0, re: 1.6, lx: 1.5, lo: 0.05, le: 0.3 }, land: { ...READY, ...stance(0.24, 0.36, 0.1, -0.14, 0.35), ty: 0.4, ny: -0.7, tx: 0.08, nx: 0, rx: 1.55, ro: 0.02, ry: 0, re: 0.03, lx: -0.45, lo: 0.12, ly: 0, le: 1.7, pf: 0.35 } },
  backfist: { arm: 'L', wind: { ...READY, ...stance(0.16, 0.3, 0.1, 0.02, -0.3), ty: 0.2, ny: 0.2, tx: 0.05, lx: 1.45, lo: -0.1, ly: -1.1, le: 2.0, rx: 0.3, re: 1.9 }, land: { ...READY, ...stance(0.18, 0.34, 0.1, -0.14, -0.75), ty: -0.4, ny: 1.05, tx: 0.04, lx: 1.6, lo: 0.42, ly: 0.1, le: 0.12, rx: 0.1, re: 1.8 } },
  knife: { arm: 'R', wind: { ...READY, ...stance(0.18, 0.3, 0.12, 0.05, -0.65), ty: -0.5, ny: 0.95, tx: 0, rx: 1.9, ro: 0.85, ry: 0.1, re: 1.9, lx: 1.4, lo: 0.1, le: 0.5, grip: 0, fist: 0 }, land: { ...READY, ...stance(0.24, 0.34, 0.12, -0.16, 0.45), ty: 0.52, ny: -0.8, tx: 0.16, rx: 1.72, ro: 0.34, ry: -0.2, re: 0.3, lx: -0.35, lo: 0.15, ly: 0, le: 1.7, grip: 0, fist: 0, pf: 0.4 } },
  side: { wind: { ...READY, ...pick(-0.05), turn: 0.9, hr: 0.2, ty: -0.1, ny: -0.6, tx: 0.1, px: 1.5, pk: 2.2, po: 0.6, qo: 0.12, ft: 0.2 }, land: { ...READY, ...pick(-0.02), turn: 1.32, hr: 0.2, hz: -0.52, tz: -0.24, ty: -0.1, ny: -1.0, tx: 0, px: 0.22, pk: 0.04, po: 1.12, qo: 0.46, ft: 0, pf: -0.3, rx: 0.5, ro: 0.4, re: 1.7, lx: 0.9, le: 1.9 } },
  // Taekwondo.
  axe: { wind: { ...READY, ...pick(0), hr: 0.35, ty: -0.3, ny: -0.1, tx: -0.34, nx: 0.35, px: 2.42, pk: 0.08, po: 0.12, ft: 0, pf: -0.2, rx: 0.2, ro: 0.55, re: 0.7, lx: 0.8, lo: 0.5, le: 1.0 }, land: { ...READY, ...pick(-0.03), hr: 0.4, ty: -0.25, ny: -0.1, tx: -0.12, nx: 0.12, px: 1.72, pk: 0.04, po: 0.04, ft: 0, pf: -0.3, rx: -0.2, ro: 0.5, re: 0.5, lx: 0.5, lo: 0.5, le: 0.9 } },
  // Judo.
  hip: { wind: null, land: null }, shoulder: { wind: null, land: null },
  // Capoeira.
  crescent: { goes: PI * 2, wind: { ...READY, ...pick(-0.1), turn: 3.6, hr: 0, ty: 0.4, ny: 0.8, tx: 0.2, px: 0.8, pk: 1.1, po: 0.3, ft: 0.3, rx: 0.9, ro: 0.8, re: 0.6, lx: 0.9, lo: 0.8, le: 0.6, grip: 0.3, fist: 0 }, land: { ...READY, ...pick(-0.02), turn: PI * 2 + 0.25, hr: 0.2, ty: -0.3, ny: -0.2, tx: -0.34, nx: 0.32, px: 1.78, pk: 0.05, po: 0.24, ft: 0, rx: 0.3, ro: 1.1, re: 0.3, lx: 0.5, lo: 1.1, le: 0.4, grip: 0.3, fist: 0 } },
  compass: { goes: PI * 2, wind: { ...READY, ...pick(-0.3), turn: 2.2, hr: 0, hx: 0.7, tx: 0.9, nx: -0.3, ny: 0.5, px: 0.2, pk: 1.0, po: 0.2, ft: 0.4, rx: 1.5, ro: 0.3, re: 0.7, lx: 1.4, lo: 0.4, le: 0.9, grip: 0, fist: 0 }, land: { ...READY, ...pick(-0.24), turn: PI, hr: 0, hx: 1.05, tx: 0.95, nx: -0.5, ny: 0.4, px: -1.15, pk: 0.05, po: 0.12, ft: 0, pf: -0.4, rx: 1.5, ro: 0.35, re: 0.75, lx: 1.35, lo: 0.6, le: 0.95, grip: 0, fist: 0 } } };
HITS.press.wind = HITS.slam.wind; HITS.clinch.wind = HITS.hip.wind = HITS.shoulder.wind = HITS.trip.wind; HITS.choke.wind = HITS.trip.wind; HITS.ankle.wind = HITS.takedown.wind; for (const k of Object.keys(HITS)) HITS[k].land ??= { ...HITS[k].wind, rx: HITS[k].wind.rx + 0.35, lx: HITS[k].wind.lx + 0.35, re: 0.25, le: 0.25 };      // hands go out to take hold
/** Standing on the left leg alone, `h` being how much lower than straight. */
function pick(h) { const L = legTo(0.02, 0.03, LEG + h); return { hy: h, qx: L.x, qk: L.k, qo: L.o }; }
/** Down on a bent left leg with the right one long along the ground. */
function low() { const h = LEG - 0.4, L = legTo(0.1, 0.12, h); return { hy: -0.4, qx: L.x, qk: L.k, qo: L.o, px: 0.42, pk: 0.1, po: 0.98, ft: 0, pf: 0.5 }; }

/** t: seconds into it. `lag` holds the moment it lands a little longer, so eyes can catch it. */
function hitting(kind, t, ready = READY) {
  const m = MOVES[kind], h = HITS[kind], a = m.wind / 1000, b = a + m.live / 1000, c = b + m.back / 1000, big = m.back > 260, goes = h.goes ?? 0, end = goes ? { ...ready, turn: goes } : ready;
  return between(t, [[0, ready, quick], [a * 0.55, h.wind, quick], [a, h.land], [b + (big ? 0.05 : 0.02), past(h.wind, h.land, 0.14)], [mix(b, c, 0.55), blend(h.land, end, 0.62)], [c, end]], 1);
}

// Two bodies as one --------------------------------------------------------------------------------------------
const FLAT = { by: 0.115, bz: -0.78, bx: -PI / 2, tx: 0.02, nx: 0.12, rx: 0.1, ro: 1.05, re: 0.35, lx: 0.12, lo: 0.8, le: 0.75, px: 0.55, pk: 1.1, qx: 0.03, qk: 0.06, po: 0.14, qo: 0.16, ft: 0, pf: 0.1, qf: 0.15, grip: 0.3, fist: 0 };
/** Lying across somebody's arms, `up` high: yaw turns them sideways, and bz brings their hips back over their own spot. */
const across = (up, more = {}) => ({ by: up, bz: 0.93, bx: -PI / 2, yaw: PI / 2, tx: 0.3, nx: 0.25, rx: 1.1, ro: 0.6, re: 0.7, lx: 0.9, lo: 0.7, le: 0.6, px: 1.0, pk: 0.9, qx: 0.7, qk: 0.7, po: 0.1, qo: 0.1, ft: 0, grip: 0.4, fist: 0, ...more });
const OPEN = { grip: 0.35, fist: 0 }, SQUAT = { ...READY, ...stance(0.36, 0.2, 0.18, 0, 0), ...OPEN, ty: 0, ny: 0, tx: 0.8, nx: -0.3, rx: 0.8, ro: 0.3, re: 0.5, lx: 0.8, lo: 0.3, le: 0.5 }, HUG = { ...READY, ...stance(0.08, 0.16, 0.16, 0.06, 0), ...OPEN, ty: 0, ny: 0, tx: -0.2, nx: 0.2, rx: 0.85, ro: 0.25, re: 1.45, lx: 0.85, lo: 0.25, le: 1.45 };
const OVERHEAD = { ...READY, ...stance(0.03, 0.14, 0.18, 0, 0), ...OPEN, ty: 0, ny: 0, tx: -0.1, nx: -0.3, rx: 2.95, ro: 0.2, re: 0.3, lx: 2.95, lo: 0.2, le: 0.3 }, DUMP = { ...READY, ...stance(0.34, 0.28, 0.18, -0.08, 0), ...OPEN, ty: 0, ny: 0, tx: 0.9, nx: -0.2, rx: 0.9, ro: 0.3, re: 0.25, lx: 0.9, lo: 0.3, le: 0.25 };
const FOLD = { ...READY, ...stance(0.16, 0.16, 0.14, 0.05, 0), ...OPEN, ty: 0, ny: 0, tx: 0.55, nx: 0.2, rx: 1.2, ro: 0.4, re: 0.6, lx: 1.2, lo: 0.4, le: 0.6 }, BACK = { by: 0.14, bz: -0.4, bx: -0.95, tx: 0.35, nx: 0.45, rx: 1.4, ro: 0.7, re: 0.5, lx: 1.3, lo: 0.8, le: 0.5, px: 1.0, pk: 0.8, qx: 0.7, qk: 0.5, po: 0.2, qo: 0.2, ft: 0.2, ...OPEN };
const DRIVE = { ...READY, ...stance(0.46, 0.36, 0.13, -0.1, 0), ...OPEN, ty: 0, ny: 0.2, tx: 1.05, nx: -0.75, rx: 0.95, ro: 0.4, re: 0.6, lx: 0.95, lo: 0.4, le: 0.6 };
const CRANK = { ...READY, ...stance(0.3, 0.26, 0.2, 0.08, 0), ...OPEN, near: 1.36, ty: 0.1, ny: -0.1, tx: 0.12, nx: 0.25, rx: 0.95, ro: 0.1, ry: -0.5, re: 1.6, lx: 0.95, lo: 0.1, ly: -0.5, le: 1.6 }, CAUGHT = { ...FLAT, px: 1.05, pk: 0.25, po: 0.05, qx: 0.5, qk: 1.0, tx: 0.3, nx: 0.4, rx: 0.5, ro: 0.9, re: 0.6 };
const SQUEEZE = { ...READY, ...stance(0.14, 0.24, 0.18, 0.08, 0), ...OPEN, near: 0.12, ty: 0.12, ny: -0.2, tx: -0.08, nx: 0.3, rx: 0.75, ro: 0.15, ry: -0.8, re: 1.75, lx: 0.9, lo: 0.15, ly: -0.8, le: 1.7, grip: 0.8 }, BENT = { ...READY, ...stance(0.2, 0.12, 0.17, 0.26, 0), ...OPEN, ty: 0, ny: 0, tx: 1.35, nx: -0.05, rx: 1.75, ro: 0.3, re: 0.9, lx: 1.75, lo: 0.3, le: 0.9 };
/** Hands behind their neck, and a knee up into them: k is how far it's driven. */
const NECK = { ...READY, ...stance(0.05, 0.2, 0.14, 0.02, 0), ...OPEN, near: 0.04, ty: 0, ny: 0, tx: 0.05, nx: 0.1, rx: 1.65, ro: 0.05, ry: -0.35, re: 0.95, lx: 1.65, lo: 0.05, ly: -0.35, le: 0.95 }, KNEE = { ...NECK, ...pick(-0.02), near: 0.06, tx: -0.22, hr: 0.3, px: 1.75, pk: 2.0, po: 0.02, ft: 0.1, pf: 0.4, rx: 1.4, lx: 1.4, re: 1.15, le: 1.15 }, PULLED = { ...FOLD, ...stance(0.14, 0.14, 0.17, 0.16, 0), tx: 0.85, nx: 0.1, rx: 1.35, ro: 0.3, re: 0.9, lx: 1.35, lo: 0.3, le: 0.9 }, JOLT = { ...PULLED, tx: 1.05, nx: -0.15, hy: -0.08 };
/** Turned in under them, their arm over the shoulder, and bowed right down as they go over. */
const UNDER = { ...READY, ...stance(0.28, 0.1, 0.18, 0, 0), ...OPEN, near: 0.16, turn: 2.5, ty: 0.2, ny: 0.4, tx: 0.5, nx: 0.1, rx: 1.5, ro: 0.3, re: 1.2, lx: 1.4, lo: 0.4, le: 1.2 }, BOW = { ...UNDER, ...stance(0.12, 0.1, 0.2, 0, 0), near: 0.1, turn: 2.8, ty: 0.5, tx: 1.15, nx: -0.1, rx: 0.9, ro: 0.2, re: 0.6, lx: 0.9, lo: 0.3, le: 0.6 }, KNEEL = { ...BOW, ...stance(0.36, 0.2, 0.2, 0, 0), turn: 2.9, tx: 1.2 };
/** What each of the two does, second by second. Whoever has it done to them always ends flat on their back, so what comes after starts from there. */
/** Going over backwards, by where the hips are: `z` metres back, `y` up, and how far they're tipped. */
const tipped = (z, y, lean, more) => ({ ...BACK, by: y - cos(lean) * 0.93, bz: -z - sin(lean) * 0.93, bx: lean, ...more }), laid = z => ({ ...FLAT, bz: 0.93 - z });
const PAIRS = {
  slam: { on: r => [[0, r], [0.24, SQUAT, quick], [0.6, HUG], [0.84, { ...HUG, tx: -0.3, hy: -0.03 }], [1.0, DUMP], [1.12, DUMP], [1.35, r]], in: r => [[0, r], [0.2, FOLD], [0.34, across(0.5, { near: 0.12 })], [0.6, across(1.0, { near: 0.24 })], [0.84, across(1.12, { near: 0.24 })], [1.0, across(0.115, { tx: 0.02, px: 0.8, qx: 0.5 }), falls], [1.1, across(0.17)], [1.24, { ...FLAT, bz: 0.93, yaw: PI / 2 }]] },
  press: { on: r => [[0, r], [0.24, SQUAT, quick], [0.55, HUG], [0.9, OVERHEAD], [1.12, { ...OVERHEAD, tx: -0.2 }], [1.3, DUMP], [1.45, DUMP], [1.7, r]], in: r => [[0, r], [0.2, FOLD], [0.34, across(0.5, { near: 0.12 })], [0.55, across(1.0, { near: 0.24 })], [0.9, across(1.98, { near: 0.5, tx: -0.1, rx: 1.6, lx: 1.4 })], [1.12, across(2.02, { near: 0.56, tx: -0.1, px: 0.5, qx: 1.1 })], [1.3, across(0.115, { tx: 0.02 }), falls], [1.4, across(0.2)], [1.56, { ...FLAT, bz: 0.93, yaw: PI / 2 }]] },
  takedown: { on: r => [[0, HITS.takedown.land], [0.2, { ...DRIVE, near: 0.12 }], [0.38, { ...DRIVE, near: 0.6 }], [0.55, { ...DRIVE, near: 0.98 }], [0.72, { ...DRIVE, near: 1.0, tx: 0.8 }], [1.15, { ...r, near: 1.0 }]], in: r => [[0, r], [0.18, FOLD], [0.34, tipped(0.5, 0.74, -0.42)], [0.46, tipped(0.95, 0.42, -0.85, { nx: 0.5 })], [0.55, tipped(1.24, 0.13, -1.3, { px: 1.2, qx: 0.9 })], [0.64, { ...laid(1.3), tx: 0.16, nx: 0.25, px: 0.8, qx: 0.3 }], [0.78, laid(1.3)]] },
  trip: { on: r => [[0, HITS.trip.land], [0.24, { ...READY, ...pick(-0.06), ...OPEN, near: 0.2, ty: 0.3, tx: 0.2, px: 0.85, pk: 0.4, po: 0.05, rx: 1.45, ro: 0.2, re: 0.5, lx: 1.2, lo: 0.4, le: 0.9 }], [0.42, { ...READY, ...stance(0.2, -0.2, 0.14, -0.1, 0.3), ...OPEN, near: 0.2, ty: 0.5, tx: 0.65, rx: 1.35, ro: 0.1, re: 0.2, lx: 0.7, lo: 0.4, le: 0.9 }], [0.6, { ...READY, ...stance(0.16, 0.2, 0.14, -0.05, 0), near: 0.2, tx: 0.45 }], [1.0, { ...r, near: 0.2 }]], in: r => [[0, r], [0.2, { ...FOLD, tx: -0.15, nx: -0.2 }], [0.32, tipped(0.3, 0.76, -0.45, { px: 0.9, pk: 0.5, qx: 0.5 })], [0.42, tipped(0.62, 0.44, -0.9, { px: 1.2, pk: 0.5, qx: 0.9 })], [0.51, tipped(0.86, 0.13, -1.32, { px: 1.4, qx: 1.0 })], [0.6, { ...laid(0.9), tx: 0.16, nx: 0.25, px: 0.85, qx: 0.35 }], [0.74, laid(0.9)]] },
  hip: { on: r => [[0, HITS.trip.land], [0.24, UNDER, quick], [0.52, BOW], [0.82, KNEEL], [0.94, KNEEL], [1.2, r]], in: r => [[0, r], [0.18, FOLD], [0.34, across(0.62, { near: 0.2 })], [0.54, across(0.98, { near: 0.36, tx: 0.6 })], [0.82, across(0.115, { tx: 0.02, px: 0.8, qx: 0.5 }), falls], [0.92, across(0.17)], [1.08, { ...FLAT, bz: 0.93, yaw: PI / 2 }]] },
  shoulder: { on: r => [[0, HITS.trip.land], [0.28, { ...UNDER, ...stance(0.42, 0.1, 0.2, 0, 0) }, quick], [0.58, { ...UNDER, ...stance(0.08, 0.1, 0.18, 0, 0), tx: 0.75 }], [1.02, KNEEL], [1.15, KNEEL], [1.45, r]], in: r => [[0, r], [0.2, FOLD], [0.36, across(0.72, { near: 0.2 })], [0.62, across(1.2, { near: 0.5, tx: 0.7 })], [0.78, across(1.22, { near: 0.46, tx: 0.2, px: 0.5 })], [1.02, across(0.115, { tx: 0.02, px: 0.8, qx: 0.5 }), falls], [1.12, across(0.2)], [1.3, { ...FLAT, bz: 0.93, yaw: PI / 2 }]] },
  clinch: { on: r => [[0, HITS.trip.land], [0.3, NECK], [0.5, KNEE, quick], [0.75, NECK], [1.0, KNEE, quick], [1.25, NECK], [1.5, KNEE, quick], [1.75, NECK], [2.0, KNEE, quick], [2.3, NECK], [9, NECK]], in: r => [[0, r], [0.3, PULLED], [0.52, JOLT, quick], [0.8, PULLED], [1.02, JOLT, quick], [1.3, PULLED], [1.52, JOLT, quick], [1.8, PULLED], [2.02, JOLT, quick], [2.3, PULLED], [9, PULLED]] },
  choke: { on: r => [[0, HITS.trip.land], [0.4, SQUEEZE], [9, SQUEEZE]], in: r => [[0, r], [0.36, BENT], [9, BENT]] },
  ankle: { on: r => [[0, HITS.takedown.land], [0.22, { ...DRIVE, near: 0.2 }], [0.5, { ...DRIVE, near: 0.95 }], [0.85, CRANK], [9, CRANK]], in: r => [[0, r], [0.18, FOLD], [0.34, BACK], [0.5, FLAT, quick], [0.85, CAUGHT], [9, CAUGHT]] } };
function pair({ kind, on }, t, clock, ready) {
  const { grab } = MOVES[kind], p = between(t, PAIRS[kind][on ? 'on' : 'in'](ready)); if (!grab.hold || kind === 'clinch' || t < grab.from * 0.8) return p;
  // Pulling, and trying to get out.
  const u = soft((t - grab.from * 0.8) / 0.3), pull = sin(clock * 5) * u, fight = sin(clock * 13) * u; if (on) { p.tx -= 0.09 * pull; p.hy -= 0.02 * pull; p.re += 0.08 * pull; p.le += 0.08 * pull; }
  else if (kind === 'ankle') { p.tx += 0.14 * pull; p.ty = 0.3 * sin(clock * 6) * u; p.lx = 0.15 + 0.35 * max(0, fight); p.lo = 0.95; p.le = 0.4; p.nx += 0.2 * fight * 0.5; p.qx += 0.25 * pull; p.qk += 0.4 * max(0, pull); } else { p.ty = 0.12 * fight; p.hr = 0.1 * pull; p.hy -= 0.03 * fight; p.re += 0.2 * fight; p.le -= 0.2 * fight; }
  return p;
}
/** What hands take hold of while two are locked together: [this side, the other one's bone], and how firmly. */
const GRIPS = { slam: { on: [['L', 'chest'], ['R', 'thighR'], 0.16, 0.95] }, press: { on: [['L', 'chest'], ['R', 'thighR'], 0.16, 1.24] }, takedown: { on: [['L', 'shinR'], ['R', 'shinL'], 0.1, 0.6] }, trip: { on: [['L', 'forearmR'], ['R', 'chest'], 0.12, 0.42] }, choke: { on: [['L', 'neck'], ['R', 'neck'], 0.34, 9], in: [['L', 'forearmR'], ['R', 'forearmL'], 0.5, 9] }, ankle: { on: [['L', 'footR'], ['R', 'footR'], 0.72, 9] }, clinch: { on: [['L', 'neck'], ['R', 'neck'], 0.26, 9] }, hip: { on: [['L', 'forearmR'], ['R', 'spine'], 0.1, 0.76], in: [['L', 'chest'], ['R', 'chest'], 0.1, 0.66] }, shoulder: { on: [['L', 'handR'], ['R', 'forearmR'], 0.1, 0.94], in: [['R', 'handL'], ['L', 'chest'], 0.1, 0.9] } };
/** Which side of what they hold the hands come from, where it isn't straight from the shoulder: out to their own side, on past it, and up. */
const LIFTS = new Set(['slam', 'press', 'hip', 'shoulder']), FROM = { ankle: [1, -0.35, 0], takedown: [0.75, 0.7, -0.1], press: [0, 0, -1], slam: [0.1, 0.1, -1] };
/** How thick what's held is there, in metres, and how far fingers close round it. */
const THICK = { neck: [0.075, 0.75], forearm: [0.045, 1.15], hand: [0.03, 1.15], shin: [0.065, 0.95], foot: [0.015, 0.95], chest: [0.13, 0.35], spine: [0.13, 0.4], thigh: [0.09, 0.6] };
const HOLD = { L: new Vector3(), R: new Vector3() };
export function gripping(c, o, doing, t) {
  const lock = lockOf(doing), g = lock && GRIPS[lock.kind]?.[lock.on ? 'on' : 'in']; if (!g || !o?.bones) { if (c.held) { c.reach('L', null, 0); c.reach('R', null, 0); c.held = false; } return !!lock; }
  const [l, r, from, to] = g, much = soft((t - from) / 0.14) * (1 - soft((t - to) / 0.12)) * 0.9; c.held = true; for (const [side, bone] of [l, r]) { if (c.holds?.[side]) c.holds[side].much = 0; if (much < 0.01) { c.reach(side, null, 0); continue; } o.bone(bone).getWorldPosition(HOLD[side]); if (lock.kind === 'choke' && lock.on) HOLD[side].y += side === 'L' ? -0.1 : 0.02; const v = (c.grips ??= {})[side] ??= new Vector3(), [thick, round] = THICK[bone.replace(/[LR]$/, '')]; ((c.holds ??= {})[side] ??= { at: new Vector3() }).at.copy(HOLD[side]); c.holds[side].round = round; c.holds[side].much = much;
    const way = lock.on && FROM[lock.kind], a = c.group.rotation.y, m = side === 'L' ? 1 : -1; if (way) v.set(cos(a) * m * way[0] + sin(a) * way[1], way[2], -sin(a) * m * way[0] + cos(a) * way[1]).setLength(thick + 0.035).add(HOLD[side]); else { c.bone('arm' + side).getWorldPosition(v); v.lerp(HOLD[side], 1 - min(0.9, (thick + 0.035) / max(0.01, v.distanceTo(HOLD[side])))); } c.reach(side, v, much); } return true;      // the wrist stops short of what's held, so the palm is on it and not in it
}
/** Where a body stands and which way it's turned, with what a pose adds when two are locked together. */
export function stand(c, pose, x, z, a) { const n = pose.near ?? 0; c.group.position.set(x + sin(a) * n, 0, z + cos(a) * n); c.group.rotation.y = a + (pose.yaw ?? 0); }
/** Taking one: the head goes, then the body. `side` is which way, `hard` 0 to 1. */
function hurt(t, long, high, side, hard, ready = READY) {
  const much = 0.5 + hard * 0.6, at = (a, b, c, d) => curve(t / long, [[0, 0, quick], [a, b], [c, d], [1, 0]]), m = much * at(0.2, 1, 0.62, 0.34), head = much * at(0.13, 1.12, 0.5, 0.12), arms = much * at(0.3, 1, 0.7, 0.4);      // the head goes first, the back follows it and the arms come after
  const to = high ? { ...READY, ...stance(0.12, 0.2, 0.13, 0.13 * m, -0.42), tx: -0.38, nx: -0.42, ty: side * 0.45, ny: side * 0.75 + 0.3, tz: side * 0.12, rx: 0.05, ro: 0.75, re: 1.1, lx: 0.15, lo: 0.8, le: 1.0, fist: 0.4, grip: 0.6 } : { ...READY, ...stance(0.2, 0.18, 0.13, 0.12 * m, -0.42), tx: 0.72, nx: 0.3, ty: side * 0.2, rx: 0.35, ro: 0.15, ry: -0.9, re: 1.75, lx: 0.4, lo: 0.15, ly: -0.9, le: 1.75 };
  const out = blend(ready, to, m), h = blend(ready, to, head), a = blend(ready, to, arms); for (const k of ['nx', 'ny']) out[k] = h[k]; for (const k of ['rx', 'ry', 'ro', 're', 'lx', 'ly', 'lo', 'le', 'grip', 'fist']) out[k] = a[k]; return out;
}
/** What a fighter looks like at one moment.
 *  s: { doing, t: seconds into it, long: how long a stun lasts, high, side, hard, stay, speed, along, across, phase, clock, tired, lifter: how tall whoever lifts them is, 1 for the usual, facing: 1, or -1 for somebody who leads with the right } */
export function fighting(s) { const pose = shape(s); return s.lefty ? mirrored(pose) : pose; }
function shape(s) {
  const { doing = '', t = 0, clock = 0, tired = 0 } = s, ready = STANCES[s.style] ?? READY, lock = lockOf(doing), bob = sin(clock * 4.7) * 0.6 + sin(clock * 3.1 + 1.3) * 0.4, drift = sin(clock * 1.27) * 0.6 + sin(clock * 2.03 + 0.7) * 0.4, breath = sin(clock * (2.2 + tired * 3)) * (0.012 + tired * 0.05);
  // Somebody short doesn't lift anybody as high.
  if (lock) { const p = pair(lock, t, clock, ready); if (!lock.on && s.lifter && p.by > 0.115 && LIFTS.has(lock.kind)) p.by = 0.115 + (p.by - 0.115) * s.lifter; return p; } if (MOVES[doing]) return hitting(doing, t, ready);
  if (doing === 'hit') return hurt(t, s.long ?? 0.32, s.high !== false, s.side ?? 1, s.hard ?? 0.5, ready);
  if (doing === 'down' || doing === 'out') return fallen(t, doing === 'out' ? null : s.stay ?? 1.1, ready, blend, s.size);
  if (doing === 'dazed') { const w = clock * 3.4, out = soft(t / 0.2); return blend(ready, { ...stance(0.13, 0.16, 0.16, 0, -0.2), hz: sin(w) * 0.1, tx: 0.28 + cos(w) * 0.12, tz: sin(w) * 0.22, nx: 0.25 + cos(w) * 0.2, ny: sin(w * 0.8) * 0.4, rx: 0.12, ro: 0.28, re: 0.5, lx: 0.18, lo: 0.3, le: 0.45, grip: 0.3, fist: 0 }, out); }
  if (doing === 'dodge') { const u = clamp(t / 0.36), k = sin(u * PI) ** 0.7, way = s.side ?? 0; return blend(ready, way ? { ...READY, ...stance(0.24, 0.2, 0.18, 0, -0.42), tz: -way * 0.42, hz: -way * 0.1, tx: 0.42, ny: 0.4 } : { ...READY, ...stance(0.14, 0.21, 0.12, 0.17, -0.42), tx: -0.32, nx: 0.2, rx: 0.9, lx: 1.1 }, k); }
  if (doing === 'win') { const u = soft(t / 0.35), b = sin(clock * 7) * 0.08; return blend(ready, { ...stance(0.04, 0.05, 0.12), ny: 0, tx: -0.12, nx: -0.32, rx: 2.85 + b, ro: 0.3, re: 0.28, lx: 2.85 - b, lo: 0.3, le: 0.28, grip: 1 }, u); }
  if (doing === 'lose') return { ...stance(0.05, 0.08, 0.1), tx: 0.36 + breath, nx: 0.42, rx: 0.12, ro: 0.1, re: 0.2, lx: 0.12, lo: 0.1, le: 0.2, grip: 0.4 };
  const guard = doing === 'guard' || doing === 'blocked', base = guard ? COVER : ready, going = (s.speed ?? 0) > 0.12;
  const out = { ...base, tx: base.tx + breath + tired * 0.1, nx: base.nx - breath, ty: base.ty + drift * 0.045, tz: (base.tz ?? 0) + drift * 0.02, ny: base.ny - drift * 0.04, ro: base.ro + drift * 0.03, re: base.re - bob * 0.05, le: base.le + sin(clock * 4.1 + 2) * 0.06, rx: base.rx + bob * 0.035 - tired * (guard ? 0 : 0.14), lx: base.lx - sin(clock * 4.3 + 0.8) * 0.035 - tired * (guard ? 0 : 0.18) };
  if (doing === 'blocked') { const k = max(0, 1 - t / 0.2); out.tx -= 0.24 * k; out.nx += 0.12 * k; out.rx -= 0.15 * k; out.lx -= 0.15 * k; }
  if (going) return { ...out, ...walking(s, out.hr, -ready.hy) };
  return { ...out, ...stance((guard ? 0.14 : -ready.hy) + 0.012 + bob * 0.012, 0.21, guard ? 0.13 : ready === READY ? 0.11 : 0.13, bob * 0.012 + drift * 0.016, base.hr + drift * 0.03) };
}
/** Stepping in a fighter's stance: one foot moves, then the other, and they never cross. Each stands still on the ground for more than half of every step. */
export const STEP = 0.17;
function walking({ phase = 0, along = 1, across = 0, doing }, hr, low = 0) {
  const guard = doing === 'guard' || doing === 'blocked', foot = (u, lead, side) => { u -= Math.floor(u); const stands = u < 0.6, at = STEP * (stands ? 1 - u / 0.3 : -cos((u - 0.6) / 0.4 * PI)); return [[lead + at * along, 0.12 + at * across * side], stands ? 0 : 0.055 * sin((u - 0.6) / 0.4 * PI)]; };
  const [l, a] = foot(phase / (PI * 2), 0.21, 1), [r, b] = foot(phase / (PI * 2) + 0.5, -0.21, -1); return { ...planted(guard ? 0.17 : max(0.13, low), l, r, 0, hr, [a, b]), ft: 1, stepping: true };
}
/** How far the phase goes for a metre of ground, so a standing foot stays where it is. */
export const RATE = PI * 2 * 0.6 / (2 * STEP);
/** Puts the fist where it's meant to go: `to` is what it's thrown at, or null. */
export function aim(c, s, to) {
  const m = MOVES[s.doing], arm = HITS[s.doing]?.arm; if (!m || !arm || !to) { if (c.aimed) { c.reach('L', null, 0); c.reach('R', null, 0); c.aimed = false; } return; }
  if (arm === 'both') { const t = s.t * 1000, much = soft((t - m.wind * 0.6) / (m.wind * 0.4)) * (1 - soft((t - m.wind - m.live * 0.7) / 90)) * 0.85; c.aimed = true; c.reach('L', to, much); c.reach('R', to, much); return; }
  const t = s.t * 1000, much = soft((t - m.wind * 0.55) / (m.wind * 0.45)) * (1 - soft((t - m.wind - m.live * 0.7) / 90)); c.aimed = true; c.reach((arm === 'L') !== !!s.lefty ? 'L' : 'R', to, much * (s.doing === 'upper' ? 0.6 : 0.92)); c.reach((arm === 'L') !== !!s.lefty ? 'R' : 'L', null, 0);
}
/** Kicks that turn on one foot aren't held to the ground step by step, so the lower foot is put on it here, whatever size the legs are. On the floor, feet are only kept from going through it. */
/** Whether feet stay where they're put on the ground. */
export const plants = (doing, t = 0, stay = null) => doing === 'down' ? footed(t, stay) : !TURNS.includes(doing) && !doing.endsWith(':in');
export const TURNS = ['round', 'sweep', 'low', 'spin', 'side', 'axe', 'crescent', 'compass', 'down', 'out'];
const SOLE = new Vector3();
export function settle(c, doing) {
  c.group.updateMatrixWorld(true); let low = 9; for (const g of ['L', 'R']) { const foot = c.bone('foot' + g), a = c.joints[BONE['foot' + g]], b = c.joints[BONE['toes' + g]]; for (const [x, z] of [[0, -0.045], [b[0] - a[0], b[2] - a[2]]]) low = min(low, foot.localToWorld(SOLE.set(x, -a[1], z)).y); }
  low -= c.group.position.y; c.body.position.y -= clamp(low, -0.26, doing === 'down' || doing === 'out' || doing.endsWith(':in') ? 0 : 0.26); c.group.updateMatrixWorld(true);
}
