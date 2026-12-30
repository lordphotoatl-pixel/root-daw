// Soul's characters at play: the angles worked out in moves.js, put on the skeleton from client/characters, and the shirts they wear.
import * as THREE from 'three';
import { Character, addMove, load, lookFor } from '../characters/character.js';
import { forSport } from '../characters/look.js';
export { load, lookFor };

const E = new THREE.Euler(), Q = new THREE.Quaternion(), SIDE = { L: 1, R: -1 };
/** Lifts sideways first and swings after, which is how the angles in moves.js are meant; characters count the other way round. */
const turn = (p, bone, x, y, z) => { E.setFromQuaternion(Q.setFromEuler(E.set(x, y, z, 'XYZ')), 'ZYX'); p.turn(bone, E.x, E.y, E.z); };
// Every game's moves share one list of names, so this one starts with whose it is.
addMove('ballAndGym', (p, t, s) => {
  const n = s.sport; if (!n) return;
  p.shift(0, n.hy, 0); turn(p, 'hips', n.hx, n.hr, n.hz); for (const b of ['spine', 'chest']) turn(p, b, n.tx / 2, n.ty / 2, n.tz / 2); for (const b of ['neck', 'head']) p.turn(b, n.nx / 2, n.ny / 2);
  for (const [g, x, y, o, e, hip, out, knee, tip] of [['R', n.rx, n.ry, n.ro, n.re, n.px, n.po, n.pk, n.pf], ['L', n.lx, n.ly, n.lo, n.le, n.qx, n.qo, n.qk, n.qf]]) {
    const w = SIDE[g], f = -w * n.grip; turn(p, `arm${g}`, -x, y * w, o * w); p.turn(`forearm${g}`, -e); turn(p, `thigh${g}`, -hip, 0, out * w); p.turn(`shin${g}`, knee); p.turn(`foot${g}`, (hip - knee) * n.ft + (1 - n.ft) * 0.5 + tip);
    p.turn(`index${g}`, 0, 0, f * 1.35); p.turn(`indexTip${g}`, 0, 0, f * 1.2); p.turn(`grip${g}`, 0, 0, f * 1.45); p.turn(`gripTip${g}`, 0, 0, f * 1.25); p.turn(`thumb${g}`, -0.25 * n.grip + n.fist * 1.5, w * n.fist * 0.9, f * (0.6 - n.fist * 0.8)); if (n.fist) p.turn(`thumbTip${g}`, n.fist * 0.4, w * n.fist * 0.9, f * n.fist * -0.4); } });

/** Somebody to play with. Their body is theirs; how well they play has nothing to do with it. */
export function player(look, name = '') { const c = new Character(look, { alive: false }); c.change('ballAndGym', { fade: 0.01 }); if (name) { c.tag = nameTag(name); c.group.add(c.tag); } return c; }
/** How high somebody's hips are when they stand, in metres. */
export const hipsOf = c => (c.joints?.[0]?.[1] ?? 0.9) * (c.scale ?? 1);
export const handAt = (c, which, out = new THREE.Vector3()) => c.palm(which ? 'L' : 'R').getWorldPosition(out);
export function gone(c) { for (const m of c.shirt ?? []) { m.removeFromParent(); m.geometry.dispose(); m.material.map.dispose(); m.material.dispose(); } if (c.tag) { c.tag.material.map.dispose(); c.tag.material.dispose(); } c.dispose(); }
function nameTag(name) {
  const canvas = document.createElement('canvas'), g = canvas.getContext('2d'), font = '600 40px Inter, "Segoe UI", system-ui, sans-serif'; g.font = font; const w = canvas.width = Math.ceil(g.measureText(name).width) + 48; canvas.height = 64;
  g.font = font; g.textBaseline = 'middle'; g.fillStyle = 'rgba(16,22,27,.66)'; g.beginPath(); g.roundRect(1, 1, w - 2, 62, 30); g.fill(); g.fillStyle = '#fff'; g.fillText(name, 24, 34);
  const map = new THREE.CanvasTexture(canvas); map.colorSpace = THREE.SRGBColorSpace; const s = new THREE.Sprite(new THREE.SpriteMaterial({ map, transparent: true, depthWrite: false, toneMapped: false })); s.scale.set(w / 64 * 0.15, 0.15, 1); s.position.y = 2.15; return s;
}

/** A look in a team's colours. */
export const kitted = (look, kit) => ({ ...forSport(look), wear: 5, bottom: 4, shoe: 1, top: kit.main, legs: kit.main, extra: kit.trim });
/** Prints a shirt on somebody: a sheet laid over their own chest and back, that bends with them. `draw(g, back)` fills a 256 square. */
export async function printShirt(c, draw) {
  await load(); if (c.gone) return;
  const from = c.level(1).geometry, P = from.attributes.position, N = from.attributes.normal, SI = from.attributes.skinIndex, SW = from.attributes.skinWeight, I = from.index, cloth = from.groups.find(g => g.materialIndex === 1), at = name => c.joints[c.bones.indexOf(c.bone(name))]; if (!cloth) return;
  const y0 = at('hips')[1] + 0.05, y1 = at('armR')[1] + 0.03, half = Math.abs(at('armR')[0]) * 0.98, W = 24, H = 28, made = [];
  for (const f of [1, -1]) {
    const best = new Float32Array(W * H).fill(-Infinity), hit = new Array(W * H), X = i => (P.getX(i) + half) / (2 * half) * (W - 1), Y = i => (P.getY(i) - y0) / (y1 - y0) * (H - 1);
    for (let t = cloth.start; t < cloth.start + cloth.count; t += 3) {
      const a = I.getX(t), b = I.getX(t + 1), d = I.getX(t + 2), ax = X(a), ay = Y(a), bx = X(b), by = Y(b), dx = X(d), dy = Y(d), area = (bx - ax) * (dy - ay) - (dx - ax) * (by - ay); if (area * f <= 1e-9) continue;
      for (let y = Math.max(0, Math.ceil(Math.min(ay, by, dy))); y <= Math.min(H - 1, Math.max(ay, by, dy)); ++y) for (let x = Math.max(0, Math.ceil(Math.min(ax, bx, dx))); x <= Math.min(W - 1, Math.max(ax, bx, dx)); ++x) {
        const v = ((x - ax) * (dy - ay) - (dx - ax) * (y - ay)) / area, w = ((bx - ax) * (y - ay) - (x - ax) * (by - ay)) / area, u = 1 - v - w; if (u < -0.001 || v < -0.001 || w < -0.001) continue;
        const z = (P.getZ(a) * u + P.getZ(b) * v + P.getZ(d) * w) * f, k = y * W + x; if (z > best[k]) { best[k] = z; hit[k] = [[a, u], [b, v], [d, w]]; } } }
    const pos = [], nor = [], uv = [], si = [], sw = [], idx = [], id = new Int32Array(W * H).fill(-1);
    hit.forEach((h, k) => {
      const mix = (A, get) => h.reduce((s, [i, m]) => s + A[get](i) * m, 0), n = [mix(N, 'getX'), mix(N, 'getY'), mix(N, 'getZ')], x = k % W, y = (k - x) / W, bones = new Map(); id[k] = pos.length / 3;
      pos.push(mix(P, 'getX') + n[0] * 0.006, mix(P, 'getY') + n[1] * 0.006, mix(P, 'getZ') + n[2] * 0.006); nor.push(...n); uv.push(f > 0 ? x / (W - 1) : 1 - x / (W - 1), y / (H - 1));
      for (const [i, m] of h) for (let j = 0; j < 4; ++j) { const w = SW.getComponent(i, j) * m; if (w > 0) bones.set(SI.getComponent(i, j), (bones.get(SI.getComponent(i, j)) ?? 0) + w); }
      const four = [...bones].sort((p, q) => q[1] - p[1]).slice(0, 4), sum = four.reduce((s, q) => s + q[1], 0) || 1; for (let j = 0; j < 4; ++j) { si.push(four[j]?.[0] ?? 0); sw.push((four[j]?.[1] ?? 0) / sum); } });
    for (let y = 0; y < H - 1; ++y) for (let x = 0; x < W - 1; ++x) { const k = y * W + x, q = [id[k], id[k + 1], id[k + W], id[k + W + 1]], z = [best[k], best[k + 1], best[k + W], best[k + W + 1]]; if (q.some(i => i < 0) || Math.max(...z) - Math.min(...z) > 0.07) continue; if (f > 0) idx.push(q[0], q[1], q[3], q[0], q[3], q[2]); else idx.push(q[0], q[3], q[1], q[0], q[2], q[3]); }
    if (!idx.length) continue;
    const canvas = document.createElement('canvas'); canvas.width = canvas.height = 256; draw(canvas.getContext('2d'), f < 0); const map = new THREE.CanvasTexture(canvas); map.colorSpace = THREE.SRGBColorSpace; map.anisotropy = 4;
    const g = new THREE.BufferGeometry(), put = (n, a, s, T = Float32Array) => g.setAttribute(n, new THREE.BufferAttribute(new T(a), s)); put('position', pos, 3); put('normal', nor, 3); put('uv', uv, 2); put('skinIndex', si, 4, Uint8Array); put('skinWeight', sw, 4); g.setIndex(idx);
    const m = new THREE.SkinnedMesh(g, new THREE.MeshStandardMaterial({ map, roughness: 0.85, polygonOffset: true, polygonOffsetFactor: -2, polygonOffsetUnits: -2 })); m.receiveShadow = true; m.raycast = () => {}; m.bind(c.skeleton, new THREE.Matrix4()); m.boundingSphere = new THREE.Sphere(new THREE.Vector3(0, 0.9, 0), 1.5); c.body.add(m); made.push(m);
  }
  c.shirt = made;
}
