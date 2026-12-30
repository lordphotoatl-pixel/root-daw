// Hangs chains on somebody the way real ones hang, and writes down where they came to rest: client/street/hung.js is made with this (tools/street-chains.mjs).
import * as THREE from 'three';
import { BONE } from '../client/characters/rig.js';
const { PI, sin, cos, max, min } = Math, V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z);
/** How far out somebody's clothes go, whichever way you look from the middle of their chest: what a chain has to lie on. `c` is as sculpted, before any bone moves. */
export function around(c) {
  const g = c.levels[c.shown ?? 1].geometry, p = g.attributes.rest ?? g.attributes.position, who = g.attributes.skinIndex, how = g.attributes.skinWeight, mine = new Set(['hips', 'spine', 'chest', 'collarL', 'collarR', 'neck', 'armL', 'armR'].map(n => c.bones.indexOf(c.bone(n)))), throat = c.joints[BONE.neck][1] + 0.05, headbone = c.bones.indexOf(c.bone('head')), k = c.scale, S = c.joints[BONE.armL], C = V(0, S[1] - 0.09, -0.01), NA = 96, NE = 64;
  const ok = i => { let b = 0; for (let j = 1; j < 4; ++j) if (how.getComponent(i, j) > how.getComponent(i, b)) b = j; const w = who.getComponent(i, b); return mine.has(w) || w === headbone && p.getY(i) < throat && Math.abs(p.getX(i)) < 0.09; }, far = new Float32Array(NA * NE), q = V(), t = g.index, at = [V(), V(), V()], n = t ? t.count : p.count;
  const put = v => { q.copy(v).sub(C); const r = q.length(), e = min(NE - 1, ((Math.asin(q.y / r) / PI + 0.5) * NE) | 0), a = ((Math.atan2(q.x, q.z) / (2 * PI) + 1.5) * NA | 0) % NA; if (r > far[e * NA + a]) far[e * NA + a] = r; };
  for (let i = 0; i < n; i += 3) { const id = [0, 1, 2].map(j => t ? t.getX(i + j) : i + j); if (!id.every(ok)) continue; id.forEach((v, j) => at[j].fromBufferAttribute(p, v)); for (let u = 0; u <= 3; ++u) for (let v = 0; v <= 3 - u; ++v) put(new THREE.Vector3().addScaledVector(at[0], u / 3).addScaledVector(at[1], v / 3).addScaledVector(at[2], (3 - u - v) / 3)); }
  // Gaps between points take what's next to them, and tufts are pressed flat a little.
  for (let pass = 0; pass < 6; ++pass) { const was = far.slice(); for (let e = 0; e < NE; ++e) for (let a = 0; a < NA; ++a) if (!was[e * NA + a]) { let s = 0, m = 0; for (const [de, da] of [[-1, 0], [1, 0], [0, -1], [0, 1]]) { const v = was[min(NE - 1, max(0, e + de)) * NA + (a + da + NA) % NA]; if (v) { s += v; ++m; } } if (m) far[e * NA + a] = s / m; } }
  const soft = far.slice(); for (let e = 1; e < NE - 1; ++e) for (let a = 0; a < NA; ++a) { let s = 0; for (let i = -1; i < 2; ++i) for (let j = -1; j < 2; ++j) s += far[(e + i) * NA + (a + j + NA) % NA]; soft[e * NA + a] = max(far[e * NA + a] * 0.55 + s / 9 * 0.45, s / 9); }
  const out = v => { q.copy(v).sub(C); const r = q.length() || 1, e = max(0, min(NE - 1.001, (Math.asin(q.y / r) / PI + 0.5) * NE - 0.5)), a = (Math.atan2(q.x, q.z) / (2 * PI) + 1.5) * NA - 0.5, e0 = e | 0, a0 = Math.floor(a), fe = e - e0, fa = a - a0, g = (i, j) => soft[i * NA + (j + NA) % NA]; return (g(e0, a0) * (1 - fa) + g(e0, a0 + 1) * fa) * (1 - fe) + (g(e0 + 1, a0) * (1 - fa) + g(e0 + 1, a0 + 1) * fa) * fe; };
  /** Moves a point out of the clothes, `off` clear of them. Says whether it was in them. */
  // The neck, with whatever collar stands round it, is a post that a chain can't slip over: how thick it is, by direction.
  const T = 48, post = new Float32Array(T).fill(0.05), low = (c.joints[BONE.neck] ?? S)[1] - 0.005, axis = (c.joints[BONE.neck] ?? S)[2]; for (let i = 0; i < p.count; ++i) if (ok(i)) { q.fromBufferAttribute(p, i); if (q.y < low || q.y > low + 0.075) continue; const r = Math.hypot(q.x, q.z - axis), a = ((Math.atan2(q.x, q.z - axis) / (2 * PI) + 1.5) * T | 0) % T; if (r > post[a] && r < 0.17) post[a] = r; } for (let pass = 0; pass < 3; ++pass) { const w = post.slice(); for (let a = 0; a < T; ++a) post[a] = max(w[a] * 0.6 + (w[(a + 1) % T] + w[(a + T - 1) % T]) * 0.2, (w[(a + 1) % T] + w[(a + T - 1) % T]) / 2); }
  const thick = (x, z) => { const a = (Math.atan2(x, z - axis) / (2 * PI) + 1.5) * T - 0.5, i = Math.floor(a), f = a - i; return post[(i + T) % T] * (1 - f) + post[(i + 1) % T] * f; };
  const clear = (v, off) => { if (v.y > low - 0.03) { const h = Math.hypot(v.x, v.z - axis) || 1e-4, r = (thick(v.x, v.z) + off) * min(1, (v.y - low + 0.03) / 0.03); if (h < r) { v.x *= r / h; v.z = axis + (v.z - axis) * r / h; } } const r = out(v) + off; q.copy(v).sub(C); const l = q.length(); if (l >= r) return false; v.copy(C).addScaledVector(q, r / l); return true; };
  /** Which way is out, straight from the cloth. */
  const normal = v => { const d = 0.012, up = V(0, 1, 0), w = v.clone().sub(C).normalize(), s = up.clone().cross(w).normalize(), u = w.clone().cross(s), on = (i, j) => { const o = v.clone().addScaledVector(s, i * d).addScaledVector(u, j * d); q.copy(o).sub(C).normalize(); const way = q.clone(); return way.multiplyScalar(out(o)).add(C); }; return on(1, 0).sub(on(-1, 0)).cross(on(0, 1).sub(on(0, -1))).normalize(); };
  return { C, thick, axis, low, out, clear, normal, top: S[1] };
}
/** A chain round the neck (snug: how far out on the shoulders it can slide before the cloth holds it): `long` metres of it dropped over somebody's head and left to settle on what they wear, never in it. Gives its points, which way is out at each, and where the plate goes. */
export function hang(c, on, { long, link, slim = false, plate = null, snug = 0.2 }) {
  const N = 72, seg = long / N, off = link * (slim ? 0.7 : 0.95), neck = c.joints[BONE.neck] ?? c.joints[BONE.head], P = [], top = neck[1] + 0.02;
  // It starts as a loop that's behind the neck, over both shoulders and down the front.
  for (let i = 0; i < N; ++i) { const a = i / N * PI * 2, d = (1 - cos(a)) / 2; const x = -sin(a), z = -cos(a), r = on.thick(x * 0.1, on.axis + z * 0.1) + off; P.push(V(x * r, top - max(0, d - 0.35) * long * 0.4, on.axis + z * r)); on.clear(P[i], off); }
  const was = P.map(v => v.clone()), d = V(); for (let step = 0; step < 420; ++step) {
    P.forEach(v => { v.x = max(-snug, min(snug, v.x)); });
    P.forEach((v, i) => { const go = v.clone().sub(was[i]).multiplyScalar(0.86); was[i].copy(v); v.add(go); v.y -= 0.00022; });
    for (let k = 0; k < 14; ++k) { for (let i = 0; i < N; ++i) { const a = P[i], b = P[(i + 1) % N]; d.copy(b).sub(a); const l = d.length() || 1; d.multiplyScalar((l - seg) / l / 2); a.add(d); b.sub(d); } if (k % 3 === 2) P.forEach(v => on.clear(v, off)); }
    // Both sides the same, and cloth holds on to what lies on it.
    for (let i = 0; i <= N / 2; ++i) { const a = P[i], b = P[(N - i) % N], x = (a.x - b.x) / 2, y = (a.y + b.y) / 2, z = (a.z + b.z) / 2; a.set(i % (N / 2) ? x : 0, y, z); b.set(i % (N / 2) ? -x : 0, y, z); } P.forEach((v, i) => { if (on.clear(v, off)) was[i].lerp(v, 0.5); });
  }
  const say = v => v.toArray().map(x => +x.toFixed(4)), hung = { points: P.map(say), out: P.map(v => say(on.normal(v))) };
  if (plate) { const low = P[N / 2].clone(), { w, h, deep = 0.008 } = plate, mid = low.clone().add(V(0, -h / 2 - link * 0.8, 0)), n = on.normal(mid); n.x = 0; n.y = max(-0.25, min(0.45, n.y)); n.z = max(0.4, n.z); n.normalize(); const u = V(0, 1, 0).addScaledVector(n, -n.y).normalize(), x = u.clone().cross(n); mid.copy(low).addScaledVector(u, -h / 2 - link * 0.8); let more = 0; for (const i of [-1, 0, 1]) for (const j of [-1, 0, 1]) { const v = mid.clone().addScaledVector(x, i * w / 2).addScaledVector(u, j * h / 2); more = max(more, on.out(v) - v.sub(on.C).length()); } mid.addScaledVector(n, max(0, more) + deep); hung.plate = { at: say(mid), out: say(n) }; }
  return hung;
}
