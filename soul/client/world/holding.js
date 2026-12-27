// Holding things in the party games: how a hand closes round each one, for hands of any size, and where the thing is then.
// A thing says where it is and which way it lies (at, u and w, in the person's own space); this turns the hand to fit it. The other way round,
// what a hand carries hangs from where that hand really is, so the two never come apart.
import * as THREE from 'three';
import { GRIPS } from './grips.js';
const { max, min, sin, cos, hypot } = Math, V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z), unit = a => { const l = hypot(...a); return a.map(v => v / l); }, over = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]];

/** How wide a die is while it's in a hand; it grows to its size on the floor as it flies. */
export const HELD = 0.0273;
/** Where three dice lie in a hand, round a middle: along the fingers, towards the thumb, out of the palm, and two turns. */
export const heap = ([a, t, n]) => [[a - 0.004, t - 0.0155, n, 0.12, 0.1], [a - 0.002, t + 0.0145, n + 0.001, -0.2, 0.05], [a + 0.004, t - 0.001, n + 0.029, 0.5, 0.12]];
/** A hand on a cloth with a cue over it: the cloth's way up, the cue's way forward and a spot on the cue, in the hand. */
export function laid([h, dip, lean, t, yaw, up]) { const N = unit([sin(dip), sin(lean), -cos(dip) * cos(lean)]), k = cos(yaw) * N[0] + sin(yaw) * N[1], D = unit([cos(yaw) - N[0] * k, sin(yaw) - N[1] * k, -N[2] * k]), high = 0.1 * N[0] + t * N[1] + h; return { N, D, P: [0.1, t, 0].map((v, i) => v + N[i] * (up - high)) }; }

/** The grip for a hand of this size, between the two nearest that were worked out. */
export function gripOf(name, size) {
  const list = GRIPS[name]; let i = 1; while (i < list.length - 1 && size > list[i].size) ++i; const a = list[i - 1], b = list[i], k = max(-0.15, min(1.15, (size - a.size) / (b.size - a.size))), mix = n => a[n].map((v, j) => v + (b[n][j] - v) * k); return { index: mix('index'), grip: mix('grip'), thumb: mix('thumb'), more: mix('more') };
}
/** Where a thing is in the hand that holds it (at), which way it lies (u) and which way is up on it (w). A cue: u to its tip, w along the fingers. A ball or dice: u out of the palm, w along the fingers. A dart: u to its point. A bridge: u along the cue, w up from the cloth. */
export function frameOf(name, size) {
  const m = gripOf(name, size).more; if (name === 'cue' || name === 'wheel') return { at: [m[0], 0, m[1]], u: unit([m[2], 1, 0]), w: unit([1, -m[2], 0]) }; if (name === 'bridge') { const { N, D, P } = laid(m); return { at: P, u: D, w: N, up: m[5] }; }
  if (name === 'dart') { const u = unit(m.slice(3)); return { at: m.slice(0, 3), u, w: unit([1 - u[0] * u[0], -u[0] * u[1], -u[0] * u[2]]) }; } return { at: m, u: [0, 0, 1], w: [1, 0, 0] };
}
export const sizeOf = (p, side) => p.hands.size(side).big * p.c.scale;
/** Closes a hand round something. at: where it is, u and w: which way it lies, all in the person's own space. */
export function wear(p, side, name, { at, u, w }, dt, { quick = 24, elbow = null, most } = {}) {
  const size = sizeOf(p, side), g = gripOf(name, size), h = frameOf(name, size), U = u.clone().normalize(), W = w.clone().addScaledVector(U, -w.dot(U)).normalize(), T = U.clone().cross(W).multiplyScalar(side === 'R' ? -1 : 1), t = over(h.u, h.w), way = i => V().addScaledVector(U, h.u[i]).addScaledVector(W, h.w[i]).addScaledVector(T, t[i]);
  (p.loose ??= {})[side] = false; return p.hands.put(side, { at, fingers: way(0), palm: way(2), part: h.at.map(v => v / size), index: g.index, grip: g.grip, thumb: g.thumb, elbow, most }, dt, quick);
}
/** Which way something of the hand points in the world: along the fingers, towards the thumb, out of the palm. */
export function wayOf(p, side, [a, t, n]) { return V(a, n, side === 'R' ? t : -t).applyQuaternion(p.hands.now[side].q).applyQuaternion(p.group.getWorldQuaternion(new THREE.Quaternion())); }
/** Where a spot of the hand (in metres) really is, in the world. */
export function spotOf(p, side, spot) { const size = sizeOf(p, side); return p.group.localToWorld(p.hands.where(side, spot.map(v => v / size))); }
const FOREHAND = ['forearm', 'hand', 'index', 'indexTip', 'grip', 'gripTip', 'thumb', 'thumbTip'];
/** Lets hands take hold and let go over a moment. Call before the character is moved; call what it gives back after that, instead of hands.after(). */
export function easing(p, dt) {
  const { c, hands } = p, some = []; p.much ??= {}; for (const side of ['L', 'R']) { if (!hands.now[side]) { p.much[side] = 0; continue; } const off = p.loose?.[side], had = p.much[side] ?? (p.begun ? 0 : 1), k = p.much[side] = max(0, min(1, had + (off ? -dt / 0.3 : dt / 0.22))); if (!k && off) { c.reach(side, null, 0); hands.now[side] = undefined; continue; } if (c.reaching?.[side]) c.reaching[side].much = k * k * (3 - 2 * k); if (k < 1) some.push(side); }
  p.begun = true; return () => { if (!some.length) return hands.after(); if (c.owed) return; const was = some.map(s => FOREHAND.map(n => c.bone(n + s).quaternion.clone())); hands.after(); some.forEach((s, i) => { const k = c.reaching[s].much; FOREHAND.forEach((n, j) => { const q = c.bone(n + s).quaternion; q.copy(was[i][j].slerp(q.clone(), k)); }); c.bone('forearm' + s).updateMatrixWorld(true); hands.now[s].real = p.group.worldToLocal(c.bone('hand' + s).getWorldPosition(V())); }); };
}
