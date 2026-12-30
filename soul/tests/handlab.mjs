// A hand on its own, without a browser: the real skin of any body, bent the way world/hands.js bends it, and how far each part of it is from something held.
// Everything is in the hand's own space, in metres: x along the fingers, y towards the thumb, z out of the palm, from the wrist.
import * as THREE from 'three';
import { load, build } from '../client/characters/build.js'; import { lookFor, STARTS, CHOICES, COLOURS } from '../client/characters/look.js'; import { BONES, BONE } from '../client/characters/rig.js'; import { Hands } from '../client/world/hands.js';
const base = lookFor({}, 'x'), sliders = v => Object.fromEntries(Object.entries(base).map(([k, now]) => [k, k in CHOICES || k in COLOURS ? now : v]));
export const BODIES = { man: { ...base, ...STARTS.man }, woman: { ...base, ...STARTS.woman }, small: { ...base, ...STARTS.woman, height: 0, weight: 0, muscle: 0 }, big: { ...base, ...STARTS.man, height: 100, weight: 100, muscle: 100 }, slim: { ...base, height: 100, weight: 0, muscle: 0 }, wide: { ...base, height: 0, weight: 100, muscle: 60 }, least: sliders(0), most: sliders(100) };
await load(); const made = new Map(), NAMES = ['hand', 'index', 'indexTip', 'grip', 'gripTip', 'thumb', 'thumbTip'];
export function lab(body, level = 0, side = 'R') {
  const key = body + level + side; if (made.has(key)) return made.get(key); const b = build(BODIES[body], level), bones = BONES.map(([n]) => ({ n })), c = { joints: b.joints, bones, bone: n => bones[BONE[n]], scale: b.scale }, hands = new Hands({ character: c, group: null }), z = hands.size(side), w = b.joints[BONE['hand' + side]], verts = [];
  for (let i = 0; i < b.position.length / 3; ++i) { let most = 0; for (let j = 1; j < 4; ++j) if (b.skinWeight[i * 4 + j] > b.skinWeight[i * 4 + most]) most = j; const part = NAMES.findIndex(n => BONE[n + side] === b.skinIndex[i * 4 + most]); if (part < 0) continue; const how = NAMES.map(() => 0); for (let j = 0; j < 4; ++j) { const k = NAMES.findIndex(n => BONE[n + side] === b.skinIndex[i * 4 + j]); how[Math.max(0, k)] += b.skinWeight[i * 4 + j]; } verts.push({ part: NAMES[part], how, at: new THREE.Vector3(b.position[i * 3] - w[0], b.position[i * 3 + 1] - w[1], b.position[i * 3 + 2] - w[2]) }); }
  const out = { hands, z, k: b.scale, size: z.big * b.scale, verts }; made.set(key, out); return out;
}
/** The hand's skin, bent: [part, x, y, z] for each point. */
export function bent(l, { index, grip, thumb }) {
  const { z, k } = l, Q = (a) => new THREE.Quaternion().setFromAxisAngle(z.bend, a), at = { hand: [new THREE.Quaternion(), new THREE.Vector3()] }, rest = { hand: new THREE.Vector3() };
  const chain = (n, q1, q2) => { rest[n] = z[n].clone(); rest[n + 'Tip'] = z[n].clone().add(z[n + 'Tip']); at[n] = [q1, z[n].clone()]; at[n + 'Tip'] = [q1.clone().multiply(q2), z[n + 'Tip'].clone().applyQuaternion(q1).add(z[n])]; };
  chain('index', Q(index[0]), Q(index[1])); chain('grip', Q(grip[0]), Q(grip[1])); chain('thumb', new THREE.Quaternion().setFromUnitVectors(z.thumbTip.clone().normalize(), l.hands.spot(z, thumb.slice(0, 3)).normalize()), Q(thumb[3]));
  const p = new THREE.Vector3(), s = new THREE.Vector3(); return l.verts.map(v => { s.set(0, 0, 0); v.how.forEach((h, i) => { if (!h) return; const n = NAMES[i]; p.copy(v.at).sub(rest[n]).applyQuaternion(at[n][0]).add(at[n][1]); s.addScaledVector(p, h); }); s.multiplyScalar(k); return [v.part, s.dot(z.f), s.dot(z.t), s.dot(z.n)]; });
}
/** Millimetres from each part to something held, and how much of the hand is further than `deep` inside it. */
export function touch(l, pose, far, deep = 2) { const near = {}, worst = {}; let sum = 0; for (const [part, x, y, z] of bent(l, pose)) { const d = far(x, y, z) * 1000; if (!(near[part] <= d)) near[part] = d; if (d < -deep) sum += (d + deep) ** 2; } return { near, sum }; }
export const rod = ([a, t, n], [dx, dy, dz], r) => { const l = Math.hypot(dx, dy, dz); dx /= l; dy /= l; dz /= l; return (x, y, z) => { x -= a; y -= t; z -= n; const k = x * dx + y * dy + z * dz; return Math.hypot(x - dx * k, y - dy * k, z - dz * k) - r; }; };
export const ball = ([a, t, n], r) => (x, y, z) => Math.hypot(x - a, y - t, z - n) - r;
