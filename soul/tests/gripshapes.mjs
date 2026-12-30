// The things held in the party games, in the hand's own space (metres: along the fingers, towards the thumb, out of the palm), and which parts of the hand have to touch them.
import { rod, ball } from './handlab.mjs'; import { HELD, heap, laid } from '../client/world/holding.js';
export const box = ([a, t, n], h, [yaw, tip]) => { const cy = Math.cos(yaw), sy = Math.sin(yaw), cp = Math.cos(tip), sp = Math.sin(tip); return (x, y, z) => { x -= a; y -= t; z -= n; let u = x * cy + y * sy, v = -x * sy + y * cy, w = z; [u, w] = [u * cp + w * sp, -u * sp + w * cp]; const d = [Math.abs(u) - h, Math.abs(v) - h, Math.abs(w) - h]; return Math.hypot(...d.map(q => Math.max(0, q))) + Math.min(0, Math.max(...d)); }; };
export const SHAPES = {
  cue: ([a, n, lean]) => rod([a, 0, n], [lean, 1, 0], 0.0146), 
  // A rim that curves away from the palm.
  wheel: ([a, n, lean]) => { const l = Math.hypot(lean, 1), R = 0.15; return (x, y, z) => { x -= a; const u = (x * lean + y) / l, f = (x - y * lean) / l; return Math.hypot(Math.hypot(u, z - n - R) - R, f) - 0.018; }; },
 
  bowl: ([a, t, n]) => ball([a, t, n], 0.108), side: ([a, t, n]) => ball([a, t, n], 0.108),
  dice: m => { const all = heap(m).map(([a, t, n, y, p]) => box([a, t, n], HELD / 2, [y, p])); return (x, y, z) => Math.min(...all.map(f => f(x, y, z))); },
  // The barrel, and the flight behind it, which has to stay clear of the hand. more: the middle of the barrel, and which way the point is.
  dart: ([a, t, n, da, dt, dn]) => { const l = Math.hypot(da, dt, dn), d = [da / l, dt / l, dn / l], line = rod([a, t, n], d, 0.0036); return (x, y, z) => { const k = (x - a) * d[0] + (y - t) * d[1] + (z - n) * d[2], off = line(x, y, z); if (k > 0.026) return Math.hypot(Math.max(0, off + 0.0025), k - 0.026); if (k > -0.026) return off; if (k > -0.055) return off + 0.0015; return k > -0.09 ? Math.max(-0.006, off - 0.012) : Math.hypot(Math.max(0, off - 0.012), k + 0.09); }; },
  // A cloth under the hand and a cue over it. more: how high the wrist is, how much the fingers point down, how much the hand leans, where the cue is towards the thumb, its way across, its height over the cloth.
  bridge: ([h, dip, lean, t, yaw, up]) => { const { N, D, P } = laid([h, dip, lean, t, yaw, up]), cue = rod(P, D, 0.0068); return (x, y, z) => Math.min(x * N[0] + y * N[1] + z * N[2] + h, cue(x, y, z)); },
};
/** Millimetres from each part of a hand to the cloth alone, without the cue: touching the cue is not lying on the cloth. */
export const onCloth = (l, pose) => { const { N } = laid(pose.more), low = {}; for (const [part, x, y, z] of bentOf(l, pose)) low[part] = Math.min(low[part] ?? 9e9, (x * N[0] + y * N[1] + z * N[2] + pose.more[0]) * 1000); return low; };
const ON = [-1.8, 0.6];
export const WANTS = {
  cue: { shape: 'cue', start: [1.15, 1.1, 1.2, 1.1, 0.6, 0.35, 0.7, 0.5, 0.085, 0.045, 0], near: { hand: ON, indexTip: ON, gripTip: ON, thumbTip: ON } },
  wheel: { shape: 'wheel', start: [1.5, 1.3, 1.5, 1.3, 0.15, 0.2, 0.95, 0.7, 0.062, 0.054, 0], near: { hand: ON, indexTip: ON, gripTip: ON, thumbTip: ON } },
  bowl: { shape: 'bowl', start: [0.3, 0.35, 0.35, 0.4, 0.45, 0.8, 0.35, 0.2, 0.09, 0.01, 0.14], near: { hand: ON, indexTip: ON, gripTip: ON, thumbTip: ON } },
  side: { shape: 'side', start: [0.25, 0.3, 0.3, 0.35, 0.5, 0.8, 0.25, 0.2, 0.09, 0, 0.14], near: { hand: ON, indexTip: ON, gripTip: ON, thumbTip: ON } },
  dice: { shape: 'dice', start: [0.9, 0.8, 0.9, 0.8, 0.5, 0.45, 0.75, 0.4, 0.085, 0, 0.045], near: { hand: ON, indexTip: ON, gripTip: ON, thumbTip: [-1.8, 3] } },
  dart: { shape: 'dart', deep: 1, start: [0.85, 0.7, 0.4, 0.35, 0.75, 0.25, 0.6, 0.2, 0.13, 0.02, 0.06, 0.1, -1, 0.05], keep: [0.6, 0.6, 0.6, 0.6, 0.6, 0.6, 0.6, 0.6, 0.05, 0.05, 0.05, 0.0005, 0.0005, 0.0005], near: { indexTip: [-0.9, 0.3, 4], thumbTip: [-0.9, 0.3, 4], gripTip: [2, 30, 2], grip: [2, 40, 2] } },
  bridge: { shape: 'bridge', deep: 1.2, start: [0.034, 0.15, 0.05, 0.045, 0.05, 0.055].reduce((a, v) => [...a, v], [0.35, 0.35, 0.3, 0.35, 0.75, 0.5, -0.3, 0]), keep: [0.6, 0.6, 0.6, 0.6, 0.6, 0.6, 0.6, 0.6, 0.1, 0.002, 0.002, 0.1, 0.002, 0.25], near: {},
    // Heel and fingertips lie on the cloth itself, and the cue lies between the thumb and the first knuckle, touching both.
    extra: (q, l) => { const { P, D } = laid(q.more), cue = rod(P, D, 0.0068), near = {}; for (const [part, x, y, z] of bentOf(l, q)) { const k = part.startsWith('thumb') ? 'thumb' : part === 'index' || part === 'hand' ? 'hand' : 0; if (k) near[k] = Math.min(near[k] ?? 9e9, cue(x, y, z) * 1000); } const low = onCloth(l, q), lies = ['hand', 'indexTip', 'gripTip'].reduce((s, k) => s + 1.4 * (Math.max(0, low[k] - 0.8) ** 2 + Math.max(0, -1.5 - low[k]) ** 2), 0); return lies + ['thumb', 'hand'].reduce((s, k) => s + 1.4 * (Math.max(0, near[k] - 0.5) ** 2 + Math.max(0, -1.2 - near[k]) ** 2), 0); } },
};
import { bent as bentOf } from './handlab.mjs';
