// What a fight leaves on people: red cheeks, a black eye, a bloody nose, a cut brow and a split lip, and spots on the ground.
// It's paint and nothing else: it changes nobody's saved look and nothing in the fight. Only shown to people who've said they're 18 or older.
import * as THREE from 'three';
import { load } from '../characters/build.js';
import { BONE } from '../characters/rig.js';

const { PI, min, max, abs, sin, cos, random } = Math, clamp = (v, a = 0, b = 1) => min(b, max(a, v)), SIZE = 256, W = 34, H = 40, HEAD = new Set(['head', 'jaw', 'lipL', 'lipR'].map(n => BONE[n]));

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
    const at = (x, y) => [(x + wide) / (2 * wide) * SIZE, (1 - (y - y0) / (y1 - y0)) * SIZE]; this.spots = { eyeL: at(eye[0], eye[1]), eyeR: at(-eye[0], eye[1]), nose: at(tip[0], tip[1]), lipL: at(lip[0], lip[1]), lipR: at(-lip[0], lip[1]), mouth: at(0, lip[1]) }; this.unit = this.spots.eyeL[0] - this.spots.eyeR[0]; this.set(this.hurt);
  }
  /** How badly they've been hurt so far, 0 to 1. It doesn't get better before the fight is over. */
  set(much) { this.hurt = max(this.hurt, clamp(much)); const step = Math.round(this.hurt * 14); if (!this.mesh || step === this.drawn) return; this.drawn = step; this.paint(step / 14); this.mesh.visible = step > 1; this.map.needsUpdate = true; }
  paint(h) {
    let s = this.seed * 7919 + 17; const r = () => (s = (s * 16807) % 2147483647) / 2147483647, g = this.canvas.getContext('2d'), u = this.unit, { spots: q } = this, side = this.seed % 2 ? 'L' : 'R', way = side === 'L' ? 1 : -1, [ex, ey] = q['eye' + side], [ox, oy] = q['eye' + (side === 'L' ? 'R' : 'L')], [nx, ny] = q.nose, [lx, ly] = q['lip' + side], from = (a, b) => clamp((h - a) / (b - a));
    g.clearRect(0, 0, SIZE, SIZE); g.lineCap = g.lineJoin = 'round';
    const mark = (x, y, a, b, rgb, m) => { if (m <= 0) return; g.save(); g.translate(x, y); g.scale(a, b); const l = g.createRadialGradient(0, 0, 0, 0, 0, 1); l.addColorStop(0, `rgba(${rgb},${m})`); l.addColorStop(0.5, `rgba(${rgb},${m * 0.62})`); l.addColorStop(1, `rgba(${rgb},0)`); g.fillStyle = l; g.beginPath(); g.arc(0, 0, 1, 0, 7); g.fill(); g.restore(); };
    /** Blood that's run down: thin where it began, a bead where it stopped. */
    const run = (x, y, long, w, lean = 0) => { if (long < 2) return; const pts = []; for (let i = 0; i <= 10; ++i) pts.push([x + lean * long * (i / 10) ** 1.4 + sin(i * 1.3 + x) * w * 0.35, y + long * i / 10]); for (const [c, k, dx] of [['#4d060b', 1.35, 0], ['#8c0d16', 1, 0], ['rgba(255,150,150,.4)', 0.22, -w * 0.22]]) { g.strokeStyle = c; for (let i = 0; i < 10; ++i) { g.lineWidth = w * k * (0.75 + i * 0.03); g.beginPath(); g.moveTo(pts[i][0] + dx, pts[i][1]); g.lineTo(pts[i + 1][0] + dx, pts[i + 1][1]); g.stroke(); } } g.fillStyle = '#8c0d16'; g.beginPath(); g.ellipse(pts[10][0], pts[10][1], w * 0.72, w * 0.95, 0, 0, 7); g.fill(); };
    // Red first, then dark, as a real one goes.
    mark(ex + way * u * 0.12, ey + u * 0.42, u * 0.42, u * 0.34, '168,34,40', from(0.1, 0.4) * 0.55); mark(ox - way * u * 0.1, oy + u * 0.5, u * 0.36, u * 0.3, '168,34,40', from(0.25, 0.7) * 0.5);
    const black = from(0.3, 0.75); mark(ex, ey + u * 0.16, u * 0.5, u * 0.36, '66,22,74', black * 0.85); mark(ex + way * u * 0.05, ey + u * 0.27, u * 0.36, u * 0.17, '34,14,52', black * 0.8); mark(ex + way * u * 0.22, ey + u * 0.36, u * 0.26, u * 0.16, '112,84,30', black * 0.35); mark(ox, oy + u * 0.2, u * 0.36, u * 0.18, '70,24,70', from(0.65, 1) * 0.65); mark(lx + way * u * 0.2, ly + u * 0.26, u * 0.3, u * 0.24, '74,24,66', from(0.45, 0.9) * 0.55);
    if (h > 0.42) { g.strokeStyle = `rgba(120,16,24,${from(0.42, 0.7) * 0.8})`; for (let i = 0; i < 7; ++i) { g.lineWidth = 1 + r() * 1.6; const x = ox - way * u * (0.1 + r() * 0.35), y = oy + u * (0.42 + r() * 0.34); g.beginPath(); g.moveTo(x, y); g.lineTo(x - way * u * 0.2, y + u * 0.08); g.stroke(); } }
    // The nose.
    const nose = from(0.22, 0.85); if (nose > 0) { mark(nx, ny + u * 0.1, u * 0.2, u * 0.14, '140,16,24', nose * 0.8); run(nx + way * u * 0.085, ny + u * 0.12, u * (0.1 + nose * 0.62), u * 0.075, way * 0.1); if (nose > 0.45) run(nx - way * u * 0.085, ny + u * 0.12, u * (nose - 0.3) * 0.8, u * 0.06, -way * 0.06); }
    // A cut over the other eye, and what runs out of it down the outside.
    const cut = from(0.5, 0.95); if (cut > 0) { const cx = ox - way * u * 0.16, cy = oy - u * 0.3; mark(cx, cy, u * 0.24, u * 0.14, '120,14,24', 0.6); g.strokeStyle = '#3a0408'; g.lineWidth = u * 0.045; g.beginPath(); g.moveTo(cx - u * 0.12, cy + u * 0.03); g.quadraticCurveTo(cx, cy - u * 0.05, cx + u * 0.13, cy + u * 0.01); g.stroke(); run(cx - way * u * 0.13, cy + u * 0.02, u * (0.25 + cut * 0.95), u * 0.07, -way * 0.1); if (cut > 0.6) run(cx + way * u * 0.02, cy + u * 0.02, u * 0.22 * cut, u * 0.045, 0); }
    // The lip.
    const lip = from(0.36, 0.7); if (lip > 0) { mark(lx, ly, u * 0.15, u * 0.09, '110,10,18', lip); g.strokeStyle = '#4d060b'; g.lineWidth = u * 0.035; g.beginPath(); g.moveTo(lx - u * 0.03, ly - u * 0.05); g.lineTo(lx + u * 0.02, ly + u * 0.06); g.stroke(); run(lx + way * u * 0.02, ly + u * 0.03, u * lip * 0.45, u * 0.055, way * 0.08); }
    // Nothing on the eyes themselves, and it fades out before the edge of the sheet there.
    g.globalCompositeOperation = 'destination-out'; for (const [x, y] of [q.eyeL, q.eyeR]) mark(x, y + u * 0.02, u * 0.33, u * 0.23, '0,0,0', 1); g.globalCompositeOperation = 'source-over';
    for (let i = 0; i < h * 26 - 5; ++i) { g.fillStyle = 'rgba(122,10,18,.8)'; g.beginPath(); g.arc(nx + (r() - 0.5) * u * 1.7, ny + (r() - 0.35) * u * 1.3, 0.7 + r() * 1.8, 0, 7); g.fill(); }
  }
  dispose() { this.gone = true; if (!this.mesh) return; this.mesh.removeFromParent(); this.mesh.geometry.dispose(); this.mesh.material.dispose(); this.map.dispose(); this.mesh = null; }
}

const DROPS = 48, SPOTS = 160, M = new THREE.Matrix4(), Q = new THREE.Quaternion(), S = new THREE.Vector3(), V = new THREE.Vector3(), FLAT = new THREE.Quaternion().setFromAxisAngle(new THREE.Vector3(1, 0, 0), -PI / 2), UP = new THREE.Vector3(0, 1, 0);
/** Drops in the air and the spots they leave. One drawing for all of each, and the oldest spots make way for new ones. */
export class Drops {
  constructor(scene) {
    this.air = new THREE.InstancedMesh(new THREE.SphereGeometry(1, 7, 5), new THREE.MeshStandardMaterial({ color: '#7d0a13', roughness: 0.2 }), DROPS); this.floor = new THREE.InstancedMesh(new THREE.CircleGeometry(1, 11), new THREE.MeshStandardMaterial({ color: '#4e070d', roughness: 0.25, transparent: true, opacity: 0.86, depthWrite: false, polygonOffset: true, polygonOffsetFactor: -4 }), SPOTS);
    this.list = []; this.next = 0; M.makeScale(0, 0, 0); for (const [m, n] of [[this.air, DROPS], [this.floor, SPOTS]]) { m.frustumCulled = false; m.raycast = () => {}; for (let i = 0; i < n; ++i) m.setMatrixAt(i, M); scene.add(m); } this.floor.renderOrder = 3; this.floor.receiveShadow = true;
  }
  /** From somebody's face, on the way the hit was going. */
  burst(at, dx, dz, n, hard = 1) { for (let i = 0; i < n && this.list.length < DROPS; ++i) { const v = (0.5 + random() * 1.9) * hard; this.list.push({ x: at.x, y: at.y, z: at.z, vx: dx * v + (random() - 0.5) * 1.3, vy: 0.4 + random() * 1.7, vz: dz * v + (random() - 0.5) * 1.3, s: 0.006 + random() * 0.011 }); } }
  step(dt) {
    if (!this.list.length && !this.busy) return; this.busy = this.list.length > 0;
    this.list = this.list.filter(d => { d.vy -= 9.8 * dt; d.x += d.vx * dt; d.y += d.vy * dt; d.z += d.vz * dt; if (d.y > 0.012) return true; const long = 1 + min(1.6, Math.hypot(d.vx, d.vz) * 0.45), s = d.s * (1.5 + random() * 1.7); Q.setFromAxisAngle(UP, Math.atan2(d.vx, d.vz)).multiply(FLAT); M.compose(V.set(d.x, 0.011 + (this.next % 9) * 0.0002, d.z), Q, S.set(s, s * long, 1)); this.floor.setMatrixAt(this.next, M); this.next = (this.next + 1) % SPOTS; this.floor.instanceMatrix.needsUpdate = true; return false; });
    for (let i = 0; i < DROPS; ++i) { const d = this.list[i]; if (d) M.makeScale(d.s, d.s * (1 + min(1, abs(d.vy) * 0.2)), d.s).setPosition(d.x, d.y, d.z); else M.makeScale(0, 0, 0); this.air.setMatrixAt(i, M); } this.air.instanceMatrix.needsUpdate = true;
  }
  dispose() { for (const m of [this.air, this.floor]) { m.removeFromParent(); m.geometry.dispose(); m.material.dispose(); m.dispose(); } }
}
