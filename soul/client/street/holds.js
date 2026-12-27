// Hands on the things of the back alley: round something upright, a pinch, and a thing that hangs from the hand that holds it.
// Everything is in the person's own space, in metres, with +z in front of them and +x on their left.
import * as THREE from 'three';
import { GRIPS } from '../world/grips.js'; import { gripOf, sizeOf } from '../world/holding.js'; import { HOLDS } from './grips.js';
Object.assign(GRIPS, HOLDS, { thin: GRIPS.cue.map(g => ({ ...g, more: [g.more[0], 0, g.more[1]] })) });
const V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z), way = a => a.isVector3 ? a.clone() : V(...a);
/** Closes a hand round something upright. at: its middle, up: its top, out: from the palm through its middle. These three give what hands.put() asks for. */
export function roundOf(p, side, name, { at, up = [0, 1, 0], out, elbow = null }) {
  const size = sizeOf(p, side), g = gripOf(name, size), t = way(up).normalize(), n = way(out).addScaledVector(t, -way(out).dot(t)).normalize(), f = n.clone().cross(t).multiplyScalar(side === 'R' ? 1 : -1);
  return { at: way(at), fingers: f, palm: n, part: g.more.slice(0, 3).map(v => v / size), index: g.index, grip: g.grip, thumb: g.thumb, elbow: elbow && way(elbow) };
}
/** Finger and thumb on something thin. at: the spot between them; fingers, palm: which way the hand is. name: 'dart' (across the hand) or 'roll' (along it). */
export function pinchOf(p, side, { at, fingers, palm, name = 'dart', elbow = null }) { const size = sizeOf(p, side), g = gripOf(name, size); return { at: way(at), fingers: way(fingers).normalize(), palm: way(palm).normalize(), part: g.more.slice(0, 3).map(v => v / size), index: g.index, grip: g.grip, thumb: g.thumb, elbow: elbow && way(elbow) }; }
/** An open or loose hand. spot: which part of it goes to `at`. */
export function looseOf(p, side, { at, fingers, palm, spot = [0.07, 0, 0.02], bend = 0.35, thumb = [0.75, 0.6, 0.1, 0.2], elbow = null }) { return { at: way(at), fingers: way(fingers).normalize(), palm: way(palm).normalize(), part: spot, index: [bend, bend * 1.1], grip: [bend * 1.15, bend * 1.2], thumb, elbow: elbow && way(elbow) }; }
export const round = (p, side, name, how, dt, quick = 18) => p.hands.put(side, roundOf(p, side, name, how), dt, quick), pinch = (p, side, how, dt, quick = 18) => p.hands.put(side, pinchOf(p, side, how), dt, quick), loose = (p, side, how, dt, quick = 14) => p.hands.put(side, looseOf(p, side, how), dt, quick);
const X = V(), Y = V(), Z = V(), M = new THREE.Matrix4();
/** Puts a thing where a hand really is. name: how it's held. up, front: which way the thing's own top and front point, in the hand: along the fingers, towards the thumb, out of the palm. Call after hands.after(). */
export function carry(p, side, thing, name, { up = [0, 1, 0], front = [0, 0, -1], shift = null } = {}) {
  const m = p.hands.now[side]; if (!m?.turn) return; const size = sizeOf(p, side), s = side === 'R' ? 1 : -1, spot = name ? gripOf(name, size).more.slice(0, 3).map(v => v / size) : [0.07, 0, 0.03], turn = (a, v) => v.set(a[0], a[2], a[1] * s).applyQuaternion(m.q);
  turn(up, Y).normalize(); turn(front, Z).addScaledVector(Y, -Z.dot(Y)).normalize(); X.crossVectors(Y, Z); thing.quaternion.setFromRotationMatrix(M.makeBasis(X, Y, Z)); thing.position.copy(p.hands.where(side, spot)); if (shift) thing.position.addScaledVector(X, shift[0]).addScaledVector(Y, shift[1]).addScaledVector(Z, shift[2]);
}
