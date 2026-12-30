// What a fight leaves on people: red cheeks, a black eye, and seams that split so the cotton they're stuffed with comes out, and floats down.
// It's only for looks: it changes nobody's saved look and nothing in the fight. Only shown to people who've said they're 18 or older.
import * as THREE from 'three';
import { load } from '../characters/build.js';
import { BONE } from '../characters/rig.js';

const { PI, min, max, abs, sin, cos, random, exp, hypot } = Math, clamp = (v, a = 0, b = 1) => min(b, max(a, v)), SIZE = 256, W = 34, H = 40, HEAD = new Set(['head', 'jaw', 'lipL', 'lipR'].map(n => BONE[n]));

/** Cotton: soft lumps with fine hairs standing out of them, about one across. `fine` for what's looked at up close. */
const PUFFS = {}; function puff(fine) {
  if (PUFFS[fine]) return PUFFS[fine]; let s = 4242; const r = () => (s = (s * 16807) % 2147483647) / 2147483647, pos = [], nor = [], col = [], v = new THREE.Vector3(), n = new THREE.Vector3(), t = new THREE.Vector3();
  const lumps = Array.from({ length: fine ? 9 : 5 }, (_, i) => i ? { x: (r() - 0.5) * 0.56, y: (r() - 0.5) * 0.56, z: (r() - 0.5) * 0.5, r: 0.17 + r() * 0.13 } : { x: 0, y: 0, z: 0, r: 0.31 }), put = (p, q, shade) => { pos.push(p.x, p.y, p.z); nor.push(q.x, q.y, q.z); col.push(shade, shade * 0.985, shade * 0.95); };
  for (const l of lumps) { const g = new THREE.IcosahedronGeometry(1, fine ? 8 : 1), P = g.attributes.position; for (let i = 0; i < P.count; ++i) { n.fromBufferAttribute(P, i).normalize(); const b = sin(n.x * 9 + l.x * 40) * sin(n.y * 8 + l.y * 30) * sin(n.z * 9 + l.r * 50) + (fine ? sin(n.x * 31 + n.y * 17) * sin(n.y * 29 + n.z * 23) * 0.4 : 0), k = l.r * (1 + b * 0.13); v.copy(n).multiplyScalar(k).add(l); let deep = 0; for (const o of lumps) if (o !== l) deep = max(deep, 1 - v.distanceTo(o) / o.r + 0.32); put(v, n, clamp(0.95 + b * 0.1 - max(0, deep) * 0.75, 0.5, 1)); } g.dispose(); }
  for (let i = 0; i < (fine ? 1500 : 60); ++i) { const l = lumps[Math.floor(r() * lumps.length)], w = fine ? 0.0028 : 0.012, long = 0.05 + r() * r() * 0.26; n.set(r() - 0.5, r() - 0.5, r() - 0.5).normalize(); t.set(r() - 0.5, r() - 0.5, r() - 0.5).cross(n).normalize(); const at = k => v.copy(n).multiplyScalar(l.r * 0.96 + long * k).add(l).addScaledVector(t, k * k * long * 1.2); let last = at(0).clone(); for (const k of [0.5, 1]) { const a = last.clone(), b = at(k).clone(), side = b.clone().sub(a).cross(t).normalize().multiplyScalar(w * (1.4 - k)); put(a.clone().add(side), n, 1); put(a.clone().sub(side), n, 1); put(b, n, 1); last = b.clone(); } }
  const g = new THREE.BufferGeometry(); for (const [name, a] of [['position', pos], ['normal', nor], ['color', col]]) g.setAttribute(name, new THREE.Float32BufferAttribute(a, 3)); return PUFFS[fine] = g;
}
let COTTON = null; const cotton = () => COTTON ??= new THREE.MeshStandardMaterial({ color: '#fbf6ea', vertexColors: true, roughness: 1, side: THREE.DoubleSide, emissive: '#fff4e0', emissiveIntensity: 0.06 });
/** Where seams split, how badly hurt somebody is when each does, how it lies, and how big the tuft in it gets. */
const SEAMS = [{ on: 'lip', from: 0.14, tilt: 1.2, long: 0.13, big: 0.3 }, { on: 'brow', from: 0.3, tilt: -0.12, long: 0.2, big: 0.42 }, { on: 'cheek', from: 0.48, tilt: 0.6, long: 0.2, big: 0.46 }, { on: 'chin', from: 0.68, tilt: 0.25, long: 0.16, big: 0.36 }];

/** A clear sheet that lies on somebody's own face and moves with it, to paint on. */
export class Wounds {
  constructor(c, seed = 1) { this.c = c; this.seed = seed; this.hurt = 0; this.drawn = -1; this.mesh = null; load().then(() => { if (!this.gone && !c.gone && !c.look.who) this.lay(); }); }
  lay() {
    const { c } = this, from = c.level(1).geometry, P = from.attributes.position, N = from.attributes.normal, SI = from.attributes.skinIndex, SW = from.attributes.skinWeight, I = from.index, skin = from.groups.find(g => g.materialIndex === 0); if (!skin) return;
    const onHead = i => { let w = 0; for (let k = 0; k < 4; ++k) if (HEAD.has(SI.getComponent(i, k))) w += SW.getComponent(i, k); return w > 0.5; }, J = n => c.joints[BONE[n]], eye = J('eyeL'), lip = J('lipL'), wide = abs(eye[0]) * 2.35, y0 = lip[1] - abs(eye[0]) * 1.25, y1 = eye[1] + abs(eye[0]) * 1.5, z0 = J('head')[2] - 0.01;
    const best = new Float32Array(W * H).fill(-Infinity), hit = new Array(W * H), X = i => (P.getX(i) + wide) / (2 * wide) * (W - 1), Y = i => (P.getY(i) - y0) / (y1 - y0) * (H - 1); let tip = [0, (eye[1] + lip[1]) / 2, -1];
    for (let t = skin.start; t < skin.start + skin.count; t += 3) {
      const a = I.getX(t), b = I.getX(t + 1), d = I.getX(t + 2); if (P.getZ(a) < z0 || !onHead(a) || !onHead(b) || !onHead(d)) continue; if (abs(P.getX(a)) < abs(eye[0]) * 0.4 && P.getY(a) < eye[1] && P.getY(a) > lip[1] && P.getZ(a) > tip[2]) tip = [P.getX(a), P.getY(a), P.getZ(a)];
      const ax = X(a), ay = Y(a), bx = X(b), by = Y(b), dx = X(d), dy = Y(d), area = (bx - ax) * (dy - ay) - (dx - ax) * (by - ay); if (area <= 1e-9) continue;
      for (let y = max(0, Math.ceil(min(ay, by, dy))); y <= min(H - 1, max(ay, by, dy)); ++y) for (let x = max(0, Math.ceil(min(ax, bx, dx))); x <= min(W - 1, max(ax, bx, dx)); ++x) {
        const v = ((x - ax) * (dy - ay) - (dx - ax) * (y - ay)) / area, w = ((bx - ax) * (y - ay) - (x - ax) * (by - ay)) / area, u = 1 - v - w; if (u < -0.001 || v < -0.001 || w < -0.001) continue; const z = P.getZ(a) * u + P.getZ(b) * v + P.getZ(d) * w, k = y * W + x; if (z > best[k]) { best[k] = z; hit[k] = [[a, u], [b, v], [d, w]]; } } }
    const pos = [], nor = [], uv = [], si = [], sw = [], idx = [], id = new Int32Array(W * H).fill(-1);
    hit.forEach((h, k) => {
      const mix = (A, get) => h.reduce((s, [i, m]) => s + A[get](i) * m, 0), n = [mix(N, 'getX'), mix(N, 'getY'), mix(N, 'getZ')], x = k % W, y = (k - x) / W, bones = new Map(); id[k] = pos.length / 3; pos.push(mix(P, 'getX') + n[0] * 0.0022, mix(P, 'getY') + n[1] * 0.0022, mix(P, 'getZ') + n[2] * 0.0022); nor.push(...n); uv.push(x / (W - 1), y / (H - 1));
      for (const [i, m] of h) for (let j = 0; j < 4; ++j) { const w = SW.getComponent(i, j) * m; if (w > 0) bones.set(SI.getComponent(i, j), (bones.get(SI.getComponent(i, j)) ?? 0) + w); } const four = [...bones].sort((p, q) => q[1] - p[1]).slice(0, 4), sum = four.reduce((s, q) => s + q[1], 0) || 1; for (let j = 0; j < 4; ++j) { si.push(four[j]?.[0] ?? 0); sw.push((four[j]?.[1] ?? 0) / sum); } });
    for (let y = 0; y < H - 1; ++y) for (let x = 0; x < W - 1; ++x) { const k = y * W + x, q = [id[k], id[k + 1], id[k + W], id[k + W + 1]], z = [best[k], best[k + 1], best[k + W], best[k + W + 1]]; if (q.some(i => i < 0) || max(...z) - min(...z) > 0.03) continue; idx.push(q[0], q[1], q[3], q[0], q[3], q[2]); } if (!idx.length) return;
    this.canvas = document.createElement('canvas'); this.canvas.width = this.canvas.height = SIZE; const map = this.map = new THREE.CanvasTexture(this.canvas); map.colorSpace = THREE.SRGBColorSpace; map.anisotropy = 4;
    const g = new THREE.BufferGeometry(), put = (n, a, s, T = Float32Array) => g.setAttribute(n, new THREE.BufferAttribute(new T(a), s)); put('position', pos, 3); put('normal', nor, 3); put('uv', uv, 2); put('skinIndex', si, 4, Uint8Array); put('skinWeight', sw, 4); g.setIndex(idx);
    const m = this.mesh = new THREE.SkinnedMesh(g, new THREE.MeshStandardMaterial({ map, transparent: true, depthWrite: false, roughness: 0.34, polygonOffset: true, polygonOffsetFactor: -3, polygonOffsetUnits: -3 })); m.receiveShadow = true; m.raycast = () => {}; m.bind(c.skeleton, new THREE.Matrix4()); m.boundingSphere = new THREE.Sphere(new THREE.Vector3(0, 0.9, 0), 1.5); m.renderOrder = 2; m.visible = false; c.body.add(m);
    const at = (x, y) => [(x + wide) / (2 * wide) * SIZE, (1 - (y - y0) / (y1 - y0)) * SIZE]; this.spots = { eyeL: at(eye[0], eye[1]), eyeR: at(-eye[0], eye[1]), nose: at(tip[0], tip[1]), lipL: at(lip[0], lip[1]), lipR: at(-lip[0], lip[1]), mouth: at(0, lip[1]) }; this.unit = this.spots.eyeL[0] - this.spots.eyeR[0]; this.sew(id, pos, nor, si, sw, abs(eye[0]) * 2); this.set(this.hurt);
  }
  /** Works out where the seams are on this face, and puts a tuft in each, fixed to the bone that moves it there. */
  sew(id, pos, nor, si, sw, apart) {
    const q = this.spots, u = this.unit, side = this.seed % 2 ? 'L' : 'R', way = side === 'L' ? 1 : -1, other = q['eye' + (side === 'L' ? 'R' : 'L')], eye = q['eye' + side], lip = q['lip' + side], where = { lip: [lip[0] + way * u * 0.03, lip[1] + u * 0.17], brow: [other[0] - way * u * 0.12, other[1] - u * 0.36], cheek: [eye[0] + way * u * 0.1, eye[1] + u * 0.62], chin: [q.mouth[0] - way * u * 0.3, q.mouth[1] + u * 0.3] }, up = new THREE.Vector3(0, 0, 1), spin = new THREE.Quaternion();
    this.seams = SEAMS.map(m => {
      const [x, y] = where[m.on], cx = x / SIZE * (W - 1), cy = (1 - y / SIZE) * (H - 1); let k = -1, near = 9; for (let b = 0; b < H; ++b) for (let a = 0; a < W; ++a) { const d = hypot(a - cx, b - cy); if (id[b * W + a] >= 0 && d < near) { near = d; k = id[b * W + a]; } } if (k < 0) return null;
      const bone = si[k * 4], j = this.c.joints[bone], out = new THREE.Vector3(nor[k * 3], nor[k * 3 + 1], nor[k * 3 + 2]).normalize(), t = new THREE.Mesh(puff(true), cotton()); t.position.set(pos[k * 3] - j[0], pos[k * 3 + 1] - j[1], pos[k * 3 + 2] - j[2]); t.quaternion.setFromUnitVectors(up, out).multiply(spin.setFromAxisAngle(up, -m.tilt * way)); t.visible = false; t.raycast = () => {}; t.castShadow = true; this.c.bones[bone].add(t); return { ...m, x, y, way, t, size: apart * m.big, home: t.position.clone(), out };
    }).filter(Boolean);
  }
  /** Fills the split seams: more of it comes out the worse it gets. */
  fill(h) { for (const m of this.seams ?? []) { const k = clamp((h - m.from) / 0.4); m.t.visible = h >= m.from; const a = m.size * (0.7 + 0.55 * k); m.t.scale.set(a * 1.15, a * 0.85, a * (0.8 + 0.25 * k)); m.t.position.copy(m.home).addScaledVector(m.out, a * 0.12); } }
  /** Somewhere cotton can come out of just now, in the world, or null when nothing has split yet. */
  open(to) { const list = (this.seams ?? []).filter(m => m.t.visible); if (!list.length) return null; return list[random() < 0.5 ? list.length - 1 : Math.floor(random() * list.length)].t.getWorldPosition(to); }
  /** How badly they've been hurt so far, 0 to 1. It doesn't get better before the fight is over. */
  set(much) { this.hurt = max(this.hurt, clamp(much)); const step = Math.round(this.hurt * 14); if (!this.mesh || step === this.drawn) return; this.drawn = step; this.paint(step / 14); this.fill(step / 14); this.mesh.visible = step > 1; this.map.needsUpdate = true; }
  paint(h) {
    let s = this.seed * 7919 + 17; const r = () => (s = (s * 16807) % 2147483647) / 2147483647, g = this.canvas.getContext('2d'), u = this.unit, { spots: q } = this, side = this.seed % 2 ? 'L' : 'R', way = side === 'L' ? 1 : -1, [ex, ey] = q['eye' + side], [ox, oy] = q['eye' + (side === 'L' ? 'R' : 'L')], [lx, ly] = q['lip' + side], from = (a, b) => clamp((h - a) / (b - a));
    g.clearRect(0, 0, SIZE, SIZE); g.lineCap = g.lineJoin = 'round';
    const mark = (x, y, a, b, rgb, m) => { if (m <= 0) return; g.save(); g.translate(x, y); g.scale(a, b); const l = g.createRadialGradient(0, 0, 0, 0, 0, 1); l.addColorStop(0, `rgba(${rgb},${m})`); l.addColorStop(0.5, `rgba(${rgb},${m * 0.62})`); l.addColorStop(1, `rgba(${rgb},0)`); g.fillStyle = l; g.beginPath(); g.arc(0, 0, 1, 0, 7); g.fill(); g.restore(); };
    // Red first, then dark, as a real one goes.
    mark(ex + way * u * 0.12, ey + u * 0.42, u * 0.42, u * 0.34, '168,34,40', from(0.1, 0.4) * 0.55); mark(ox - way * u * 0.1, oy + u * 0.5, u * 0.36, u * 0.3, '168,34,40', from(0.25, 0.7) * 0.5);
    const black = from(0.3, 0.75); mark(ex, ey + u * 0.16, u * 0.5, u * 0.36, '66,22,74', black * 0.85); mark(ex + way * u * 0.05, ey + u * 0.27, u * 0.36, u * 0.17, '34,14,52', black * 0.8); mark(ex + way * u * 0.22, ey + u * 0.36, u * 0.26, u * 0.16, '112,84,30', black * 0.35); mark(ox, oy + u * 0.2, u * 0.36, u * 0.18, '70,24,70', from(0.65, 1) * 0.65); mark(lx + way * u * 0.2, ly + u * 0.26, u * 0.3, u * 0.24, '74,24,66', from(0.45, 0.9) * 0.55);
    // Seams that have split: a dark slit with the ends of the thread still in its edges. The cotton in it isn't paint.
    for (const m of this.seams ?? []) { if (h < m.from) continue; const k = 0.75 + 0.25 * from(m.from, m.from + 0.4), l = u * m.long * k; g.save(); g.translate(m.x, m.y); g.rotate(m.tilt * m.way); g.fillStyle = 'rgba(48,30,24,.92)'; g.beginPath(); g.ellipse(0, 0, l, l * 0.42, 0, 0, 7); g.fill(); g.strokeStyle = 'rgba(244,234,212,.95)'; g.lineWidth = max(1, u * 0.016); for (const i of [-1.7, 0.2, 1.8]) for (const e of [-1, 1]) { const x = i * l * 0.4, y = e * l * 0.42 * Math.sqrt(1 - (i * 0.4) ** 2); g.beginPath(); g.moveTo(x + (r() - 0.5) * 2, y * 0.75); g.lineTo(x + (r() - 0.5) * u * 0.06, y + e * u * (0.09 + r() * 0.07)); g.stroke(); } g.restore(); }
    // Nothing on the eyes themselves, and it fades out before the edge of the sheet there.
    g.globalCompositeOperation = 'destination-out'; for (const [x, y] of [q.eyeL, q.eyeR]) mark(x, y + u * 0.02, u * 0.33, u * 0.23, '0,0,0', 1); g.globalCompositeOperation = 'source-over';
  }
  dispose() { this.gone = true; for (const m of this.seams ?? []) m.t.removeFromParent(); this.seams = null; if (!this.mesh) return; this.mesh.removeFromParent(); this.mesh.geometry.dispose(); this.mesh.material.dispose(); this.map.dispose(); this.mesh = null; }
}

const AIR = 56, FLOOR = 110, M = new THREE.Matrix4(), Q = new THREE.Quaternion(), S = new THREE.Vector3(), V = new THREE.Vector3(), E = new THREE.Euler();
/** Tufts in the air and the ones that have come down. One drawing for all of each, and the oldest on the floor make way for new ones. */
export class Fluff {
  constructor(scene) { this.air = new THREE.InstancedMesh(puff(false), cotton(), AIR); this.floor = new THREE.InstancedMesh(puff(false), cotton(), FLOOR); this.list = []; this.next = 0; this.down = 0; for (const m of [this.air, this.floor]) { m.frustumCulled = false; m.raycast = () => {}; m.count = 0; m.receiveShadow = true; scene.add(m); } }
  /** Out of somebody, on the way the hit was going: fast at first, and then the air has it. */
  burst(at, dx, dz, n, hard = 1) { for (let i = 0; i < n && this.list.length < AIR; ++i) { const v = (0.6 + random() * 3.4) * hard; this.list.push({ x: at.x + (random() - 0.5) * 0.05, y: at.y + (random() - 0.5) * 0.05, z: at.z + (random() - 0.5) * 0.05, vx: dx * v + (random() - 0.5) * 2.2, vy: 0.5 + random() * 2.4, vz: dz * v + (random() - 0.5) * 2.2, s: 0.045 + random() ** 1.6 * 0.085, a: random() * 6, b: random() * 6, spin: (random() - 0.5) * 7, t: random() * 6 }); } }
  step(dt) {
    if (!this.list.length && !this.busy) return; this.busy = this.list.length > 0; const drag = exp(-dt * 3.4);
    this.list = this.list.filter(d => { d.t += dt; d.vx = d.vx * drag + sin(d.t * 2.3 + d.a) * 0.5 * dt; d.vz = d.vz * drag + cos(d.t * 1.9 + d.b) * 0.5 * dt; d.vy = d.vy * drag - 2.1 * dt; d.x += d.vx * dt; d.y += d.vy * dt; d.z += d.vz * dt; d.spin *= exp(-dt * 0.8); d.a += d.spin * dt; d.b += d.spin * 0.7 * dt; if (d.y > d.s * 0.3) return true;
      M.compose(V.set(d.x, d.s * 0.3, d.z), Q.setFromEuler(E.set(0, d.a, 0)), S.set(d.s * 1.15, d.s * 0.8, d.s * 1.15)); this.floor.setMatrixAt(this.next, M); this.next = (this.next + 1) % FLOOR; this.down = min(FLOOR, this.down + 1); this.floor.count = this.down; this.floor.instanceMatrix.needsUpdate = true; return false; });
    this.air.count = this.list.length; this.list.forEach((d, i) => this.air.setMatrixAt(i, M.compose(V.set(d.x, d.y, d.z), Q.setFromEuler(E.set(d.a, d.b, 0)), S.setScalar(d.s)))); this.air.instanceMatrix.needsUpdate = true;
  }
  dispose() { for (const m of [this.air, this.floor]) { m.removeFromParent(); m.dispose(); } }
}
