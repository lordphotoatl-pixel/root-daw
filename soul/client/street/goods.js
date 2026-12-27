// The things themselves: soft, chunky play versions of what Tico Rico and the vending machine hand out. The middle of each is where a hand holds it, and up is up.
// A thing that runs out has `left(n)`; one that opens, lights or fills says so below.
import * as THREE from 'three';
import { mergeGeometries } from 'three/examples/jsm/utils/BufferGeometryUtils.js';
import { plain, glow, random } from '../world/textures.js';
import { SODAS, GOODS, canLabel, weedLabel, blowLabel, pillLabel, syrupLabel, paperLabel, wrapLabel, cupLabel } from './brands.js';
const { PI, sin, cos, max, min, hypot } = Math, V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z);

const printed = (map, more = {}) => { const m = map.userData.on ??= new THREE.MeshStandardMaterial({ map, roughness: 0.42, ...more }); m.userData = { metres: 1, shared: true, clear: m.transparent }; return m; };
const gold = () => plain('#e0a83a', 0.24, 1), steel = () => plain('#c9ced3', 0.28, 0.95), foam = () => plain('#f7f5f1', 0.75), leaf = () => plain('#5b3318', 0.8), paper = () => plain('#f3ede0', 0.9, 0, { side: THREE.DoubleSide });
/** A group that things are put in one by one. */
class Thing extends THREE.Group {
  put(geometry, material, x = 0, y = 0, z = 0, rx = 0, ry = 0, rz = 0, to = this) { const m = new THREE.Mesh(geometry, material); m.position.set(x, y, z); m.rotation.set(rx, ry, rz); m.castShadow = m.receiveShadow = !material.transparent; to.add(m); return m; }
  turn(points, material, y = 0, to = this) { return this.put(new THREE.LatheGeometry(points.map(p => new THREE.Vector2(...p)), 36), material, 0, y, 0, 0, 0, 0, to); }
  /** A tube along points, thick at one end and thin at the other if asked. */
  along(points, r, material, to = this) { return this.put(new THREE.TubeGeometry(new THREE.CatmullRomCurve3(points.map(p => V(...p))), 28, r, 10), material, 0, 0, 0, 0, 0, 0, to); }
  drop() { this.removeFromParent(); this.traverse(o => o.geometry?.dispose()); }
}

/** Makes one thing of all the parts in a group that are made of the same stuff, so there's less to draw. Nothing in it can move by itself after this. */
export function melt(group) {
  group.updateMatrixWorld(true); const back = group.matrixWorld.clone().invert(), by = new Map(), old = []; group.traverse(o => { if (!o.isMesh || o.isInstancedMesh || !o.visible) return; old.push(o); const g = o.geometry.index ? o.geometry.toNonIndexed() : o.geometry.clone(); for (const n of Object.keys(g.attributes)) if (!['position', 'normal', 'uv', ...(o.material.vertexColors ? ['color'] : [])].includes(n)) g.deleteAttribute(n); g.applyMatrix4(back.clone().multiply(o.matrixWorld)); if (o.matrixWorld.determinant() < 0) for (const a of Object.values(g.attributes)) for (let i = 0; i < a.count; i += 3) for (let k = 0; k < a.itemSize; ++k) { const v = a.array[(i + 1) * a.itemSize + k]; a.array[(i + 1) * a.itemSize + k] = a.array[(i + 2) * a.itemSize + k]; a.array[(i + 2) * a.itemSize + k] = v; } const l = by.get(o.material) ?? by.set(o.material, { all: [], cast: o.castShadow, order: o.renderOrder }).get(o.material); l.all.push(g); });
  for (const o of old) { o.removeFromParent(); o.geometry.dispose(); } for (const [m, { all, cast, order }] of by) { const one = new THREE.Mesh(mergeGeometries(all), m); one.castShadow = cast; one.receiveShadow = !m.transparent; one.renderOrder = order; group.add(one); all.forEach(g => g.dispose()); } return group;
}

// Nuggets, powder and pills ------------------------------------------------------------------------------------------
const lumps = new Map();
const lump = seed => { if (lumps.has(seed)) return lumps.get(seed); const r = random(seed), g = new THREE.IcosahedronGeometry(1, 5), p = g.attributes.position, tint = new Float32Array(p.count * 3), bumps = Array.from({ length: 34 }, () => { const a = r() * PI * 2, y = r() * 2 - 1, k = Math.sqrt(1 - y * y); return [cos(a) * k, y, sin(a) * k, 0.1 + r() * 0.2, r()]; }), c = new THREE.Color(), q = V();
  for (let i = 0; i < p.count; ++i) { q.fromBufferAttribute(p, i).normalize(); let up = 0, tone = 0.3; for (const [x, y, z, big, shade] of bumps) { const near = max(0, 1 - q.distanceTo(V(x, y, z)) / 0.55), h = near * near * (3 - 2 * near) * big; if (h > up) { up = h; tone = shade; } } q.multiplyScalar(0.8 + up * 1.7); p.setXYZ(i, q.x, q.y * 1.18, q.z); c.set(tone > 0.8 ? '#a4d65a' : tone > 0.45 ? '#6fae35' : '#4c8a2b').multiplyScalar(0.45 + up * 2.6); c.toArray(tint, i * 3); }
  g.setAttribute('color', new THREE.BufferAttribute(tint, 3)); g.computeVertexNormals(); lumps.set(seed, g); return g; };
/** One bud, with its little orange hairs. */
export function nugget(size = 0.016, seed = 1) {
  const g = new Thing(), r = random(seed * 91), m = new THREE.Mesh(lump(seed % 6), plain('#ffffff', 0.95, 0, { vertexColors: true })); m.scale.setScalar(size); m.castShadow = true; g.add(m);
  for (let i = 0; i < 7; ++i) { const a = r() * 6.3, y = r() * 1.6 - 0.8, k = Math.sqrt(1 - y * y), d = V(cos(a) * k, y, sin(a) * k); g.along([d.clone().multiplyScalar(size * 0.9).toArray(), d.clone().multiplyScalar(size * 1.18).add(V(0, size * 0.2, 0)).toArray(), d.clone().multiplyScalar(size * 1.2).add(V(size * 0.3 * (r() - 0.5), size * 0.45, size * 0.3)).toArray()], size * 0.035, plain('#e07b25', 0.8)); }
  return g;
}
export function pill(size = 1) { const g = new Thing(); g.turn([[0, -0.0028], [0.0078, -0.0028], [0.009, -0.0014], [0.009, 0.0014], [0.0078, 0.0028], [0, 0.0028]].map(([a, b]) => [a * size, b * size]), plain('#8fd6f2', 0.55)); g.put(new THREE.BoxGeometry(0.0145 * size, 0.0005, 0.0011 * size), plain('#4f9dbd', 0.7), 0, 0.00285 * size); return g; }
/** A soft heap of white, `r` wide. */
const heap = (r, h, seed = 3) => { const g = new THREE.SphereGeometry(1, 28, 14, 0, PI * 2, 0, PI / 2), p = g.attributes.position, q = random(seed), a = [q() * 6, q() * 6]; for (let i = 0; i < p.count; ++i) { const x = p.getX(i), z = p.getZ(i), y = p.getY(i), w = 1 + 0.12 * sin(x * 7 + a[0]) + 0.1 * sin(z * 9 + a[1]); p.setXYZ(i, x * r * w, y * y * h * (0.85 + 0.15 * sin(x * 12 + z * 8)), z * r * w); } g.computeVertexNormals(); return g; };
const snow = () => plain('#fbfcff', 0.92, 0, { emissive: '#8f9bb0', emissiveIntensity: 0.12 });

// Bags -------------------------------------------------------------------------------------------------------------------
/** A flat pouch: `w` by `h`, pinched at the edges and `fat` in the middle low down, open at the top by `mouth`. way 1 is its front, -1 its back. */
const pouch = (w, h, fat, mouth, way) => { const g = new THREE.PlaneGeometry(w, h, 16, 20), p = g.attributes.position; for (let i = 0; i < p.count; ++i) { const x = p.getX(i) / w * 2, y = p.getY(i) / h + 0.5, belly = (1 - x ** 4) * (max(0, sin(min(1, y * 1.25) * PI)) ** 0.7 * fat + mouth * y ** 6); p.setZ(i, way * (0.0012 + belly + 0.0015 * sin(x * 9 + y * 14))); } if (way < 0) { const n = g.index.array; for (let i = 0; i < n.length; i += 3) [n[i], n[i + 1]] = [n[i + 1], n[i]]; } g.computeVertexNormals(); return g; };
/** Ten nuggets in a zip bag with a window. */
export function weedBag(left = 10) {
  const g = new Thing(), w = 0.145, h = 0.182, m = printed(weedLabel(), { transparent: true, side: THREE.DoubleSide, alphaTest: 0.02, roughness: 0.3 }); g.put(pouch(w, h, 0.023, 0.007, 1), m); g.put(pouch(w, h, 0.023, 0.007, -1), plain('#1d6410', 0.35, 0, { side: THREE.DoubleSide })); g.put(pouch(w * 0.76, h * 0.29, 0.0235, 0, 1).translate(0, -h * 0.286, 0.0135), plain('#e8fff0', 0.05, 0, { transparent: true, opacity: 0.14, depthWrite: false }));
  g.buds = Array.from({ length: 10 }, (_, i) => { const n = nugget(0.0118, i + 2), row = i < 4 ? 0 : i < 7 ? 1 : 2, at = row === 0 ? i - 1.5 : row === 1 ? i - 5 : i - 8; n.position.set(at * 0.026 + (row === 1 ? 0.003 : 0), -h * 0.355 + row * 0.0165, 0.0125 - row * 0.003 + (i % 2) * 0.003); n.rotation.set(i, i * 2, i * 3); g.add(n); return n; });
  g.left = n => { g.buds.forEach((b, i) => { b.visible = i < n; }); return g; }; return g.left(left);
}
/** A little clear zip bag with ten hits in it. */
export function blowBag(left = 10) {
  const g = new Thing(), w = 0.088, h = 0.1, clear = plain('#f2f8ff', 0.08, 0, { transparent: true, opacity: 0.27, depthWrite: false, side: THREE.DoubleSide }); g.fill = g.put(pouch(w * 0.93, h * 0.58, 0.0125, 0, 1), snow(), 0, -h * 0.2, 0); g.fillBack = g.put(pouch(w * 0.93, h * 0.58, 0.0125, 0, -1), snow(), 0, -h * 0.2, 0);
  g.put(pouch(w, h, 0.0145, 0.012, 1), clear); g.put(pouch(w, h, 0.0145, 0.012, -1), clear); for (const s of [-1, 1]) g.along(Array.from({ length: 9 }, (_, i) => { const x = i / 4 - 1; return [x * w / 2, h * 0.41, s * (0.002 + 0.0085 * (1 - x ** 4))]; }), 0.0017, plain('#e0405a', 0.4));
  const tag = g.put(new THREE.PlaneGeometry(0.052, 0.052), printed(blowLabel(), { transparent: true, depthWrite: false, polygonOffset: true, polygonOffsetFactor: -4 }), 0, -0.012, 0.0165); tag.renderOrder = 3;
  g.left = n => { const k = n / 10; for (const f of [g.fill, g.fillBack]) { f.visible = n > 0; f.scale.set(0.8 + 0.2 * k, 0.25 + 0.75 * k, 0.45 + 0.55 * k); f.position.y = -h * 0.49 + h * 0.29 * f.scale.y; } return g; }; return g.left(left);
}
/** A small gold spoon. Its handle runs down -y from the pinch, its bowl is up +y with the hollow facing +z. `full` 0 to 1. */
export function spoon() {
  const g = new Thing(), bowl = new THREE.SphereGeometry(1, 26, 12, 0, PI * 2, PI / 2, PI / 2); bowl.rotateX(-PI / 2); g.put(bowl.scale(0.0115, 0.0165, -0.0075), plain('#e0a83a', 0.22, 1, { side: THREE.DoubleSide }), 0, 0.072, 0); g.along([[0, 0.057, -0.003], [0, 0.046, -0.0015], [0, 0.02, 0], [0, -0.05, 0]], 0.0026, gold()); g.put(new THREE.OctahedronGeometry(0.0075), plain('#d93848', 0.12, 0.2), 0, -0.056, 0);
  g.snow = g.put(heap(1, 1, 5).rotateX(PI / 2), snow(), 0, 0.072, -0.001); g.full = k => { g.snow.visible = k > 0.02; g.snow.scale.set(0.0102 * Math.sqrt(max(k, 0.01)), 0.0148 * Math.sqrt(max(k, 0.01)), 0.0105 * k); return g; }; return g.full(1);
}

// Bottles ----------------------------------------------------------------------------------------------------------------
export function pillBottle(left = 10) {
  const g = new Thing(), r = 0.0315, amber = plain('#ef8a1c', 0.08, 0, { transparent: true, opacity: 0.5, side: THREE.DoubleSide, depthWrite: false }); g.turn([[0, -0.05], [r - 0.002, -0.05], [r, -0.047], [r, 0.036], [r - 0.004, 0.041], [r - 0.004, 0.047]], amber); g.pills = Array.from({ length: 10 }, (_, i) => { const p = pill(1.05); p.position.set(cos(i * 2.1) * 0.0165, -0.045 + i * 0.0062, sin(i * 2.1) * 0.0165); p.rotation.set(0.5 + i, i * 1.3, 0.4 * i); g.add(p); return p; });
  g.put(new THREE.CylinderGeometry(r + 0.0006, r + 0.0006, 0.058, 40, 1, true, -PI / 2), printed(pillLabel()), 0, -0.007);
  g.cap = new Thing(); g.cap.turn([[0, 0.02], [0.031, 0.02], [0.0335, 0.0175], [0.0335, 0], [0.0305, 0]], plain('#fbfbf8', 0.45, 0, { side: THREE.DoubleSide })); for (let i = 0; i < 30; ++i) g.put(new THREE.BoxGeometry(0.0022, 0.0155, 0.0022), plain('#fbfbf8', 0.45), cos(i / 30 * PI * 2) * 0.0337, 0.009, sin(i / 30 * PI * 2) * 0.0337, 0, -i / 30 * PI * 2, 0, g.cap); g.cap.position.y = 0.038; g.add(g.cap);
  g.left = n => { g.pills.forEach((p, i) => { p.visible = i < n; }); return g; }; return g.left(left);
}
export function syrupBottle(left = 10) {
  const g = new Thing(), r = 0.0315, wall = plain('#7a3fd6', 0.06, 0, { transparent: true, opacity: 0.45, side: THREE.DoubleSide, depthWrite: false }); g.turn([[0, -0.072], [r - 0.003, -0.072], [r, -0.068], [r, 0.03], [r - 0.004, 0.043], [0.015, 0.058], [0.0135, 0.064], [0.0135, 0.082]], wall); g.fill = g.put(new THREE.CylinderGeometry(r - 0.0022, r - 0.0022, 0.1, 30), plain('#5b1fae', 0.12, 0, { emissive: '#3a0f86', emissiveIntensity: 0.35 }), 0, -0.02);
  g.put(new THREE.CylinderGeometry(r + 0.0006, r + 0.0006, 0.062, 40, 1, true, -PI / 2), printed(syrupLabel()), 0, -0.026); g.cap = g.put(new THREE.CylinderGeometry(0.0165, 0.0165, 0.02, 24), plain('#f5f3fa', 0.4), 0, 0.084); g.mouth = 0.084;
  g.left = n => { const k = n / 10; g.fill.visible = n > 0; g.fill.scale.y = max(0.02, k); g.fill.position.y = -0.07 + 0.05 * k; return g; }; return g.left(left);
}
/** Two foam cups, one in the other, with ice. drink(colour, how full 0 to 1). */
export function doubleCup() {
  const g = new Thing(), wall = (y, s = 1) => [[0, y - 0.066], [0.0325 * s, y - 0.066], [0.0335 * s, y - 0.064], [0.0465 * s, y + 0.064], [0.0485 * s, y + 0.066], [0.0485 * s, y + 0.069], [0.0455 * s, y + 0.069], [0.0445 * s, y + 0.062], [0.0315 * s, y - 0.06], [0, y - 0.06]]; const m = plain('#f7f5f1', 0.75, 0, { side: THREE.DoubleSide }); g.turn(wall(-0.007), m); g.turn(wall(0.006), m);
  const print = new THREE.CylinderGeometry(0.0452, 0.0368, 0.082, 44, 1, true, -PI / 2); g.put(print, printed(cupLabel(), { roughness: 0.75 }), 0, 0.0);
  g.pool = g.put(new THREE.CylinderGeometry(1, 0.96, 0.002, 36), plain('#6b2bd0', 0.08), 0, 0.03); g.ice = Array.from({ length: 6 }, (_, i) => { const a = i * 2.4, k = i ? 0.0215 : 0, c = g.put(new THREE.BoxGeometry(0.0185, 0.0185, 0.0185, 2, 2, 2), plain('#eaf6ff', 0.05, 0, { transparent: true, opacity: 0.62, emissive: '#7fa7c4', emissiveIntensity: 0.12 }), cos(a) * k, 0, sin(a) * k, a, a * 1.7, a * 0.4); c.castShadow = false; return c; });
  g.drink = (colour, k) => { g.pool.visible = k > 0.01; const y = -0.055 + 0.105 * k, r = 0.0318 + (y + 0.055) / 0.12 * 0.012; g.pool.position.y = y; g.pool.scale.set(r, 1, r); if (colour) g.pool.material = plain(colour, 0.08); g.ice.forEach((c, i) => { c.position.y = max(-0.03 + (i > 2 ? 0.016 : 0), y - 0.002) + (i % 3) * 0.0035; }); return g; }; return g.drink('#6b2bd0', 0);
}
/** Lean is made with the drink that's in it, so its colour is somewhere between. */
export const mixed = (soda, much = 0.6) => '#' + new THREE.Color(SODAS[soda]?.drink ?? '#c81e3a').lerp(new THREE.Color('#7a2be0'), much).getHexString();
export function can(id) {
  const g = new Thing(), r = 0.036, h = 0.128; g.put(new THREE.CylinderGeometry(r, r, h - 0.022, 44, 1, true, -PI / 2), printed(canLabel(id), { roughness: 0.28, metalness: 0.45 })); g.turn([[r, h / 2 - 0.011], [r * 0.97, h / 2 - 0.006], [r * 0.84, h / 2 + 0.002], [r * 0.85, h / 2 + 0.005], [r * 0.8, h / 2 + 0.005], [r * 0.78, h / 2], [0, h / 2]], steel()); g.turn([[r, -h / 2 + 0.011], [r * 0.95, -h / 2 + 0.005], [r * 0.78, -h / 2], [r * 0.7, -h / 2 + 0.003], [0, -h / 2 + 0.007]], steel());
  g.hole = g.put(new THREE.CylinderGeometry(0.0085, 0.0085, 0.0006, 20), plain('#050505', 0.6), 0, h / 2 + 0.0004, 0.0135); g.hole.scale.z = 0.8; g.tab = g.put(new THREE.TorusGeometry(0.0055, 0.0016, 8, 18), steel(), 0, h / 2 + 0.0022, -0.005, PI / 2); g.put(new THREE.CylinderGeometry(0.003, 0.003, 0.003, 12), steel(), 0, h / 2 + 0.001, 0.0025); g.mouth = h / 2; return g;
}

// Papers, wraps and what they turn into ------------------------------------------------------------------------------------
export function papers() { const g = new Thing(); g.put(new THREE.BoxGeometry(0.095, 0.04, 0.009), plain('#a01328', 0.6)); g.put(new THREE.PlaneGeometry(0.095, 0.04), printed(paperLabel()), 0, 0, 0.0047); for (let i = 0; i < 3; ++i) g.put(new THREE.PlaneGeometry(0.088, 0.016, 8, 1), paper(), 0, 0.024 + i * 0.002, -0.001 + i * 0.0014, -0.12 * i); return g; }
export function wraps() { const g = new Thing(); g.put(pouch(0.075, 0.118, 0.007, 0, 1), printed(wrapLabel(), { side: THREE.DoubleSide })); g.put(pouch(0.075, 0.118, 0.007, 0, -1), leaf()); for (let i = 0; i < 3; ++i) g.along([[-0.018 + i * 0.018, 0.045, -0.011], [-0.018 + i * 0.018, 0.076 + i * 0.004, -0.011]], 0.0072, leaf()); return g; }
/** What's being rolled, lying along x. roll(0) is a flat paper with the greens on it, roll(1) is shut. light(1) burns; `length` gets shorter as it does. The tip that burns is at -x. */
export function smoke(kind = 'papers') {
  const g = new Thing(), long = 0.112, skin = kind === 'wraps' ? plain('#6a3d1c', 0.85, 0, { side: THREE.DoubleSide }) : paper(), sheet = new THREE.PlaneGeometry(long, 1, 26, 26), rest = sheet.attributes.position.clone(); g.sheet = g.put(sheet, skin); g.greens = Array.from({ length: 9 }, (_, i) => { const n = new THREE.Mesh(lump(i % 6), plain('#ffffff', 0.95, 0, { vertexColors: true })); n.position.set(-0.04 + i * 0.01, 0, 0); n.scale.setScalar(0.0052 + (i % 3) * 0.0008); n.rotation.set(i, i * 2, 0); g.add(n); return n; });
  g.filter = g.put(new THREE.CylinderGeometry(0.0048, 0.0048, 0.014, 16), plain('#e9d9b8', 0.9), long / 2 - 0.005, 0, 0, 0, 0, PI / 2); g.ember = g.put(new THREE.SphereGeometry(0.0068, 16, 12), glow('#ff5a1a', 3.2), -long / 2, 0, 0); g.ash = g.put(new THREE.SphereGeometry(0.0071, 16, 12), plain('#8d8a86', 1), -long / 2 + 0.002, 0, 0); g.twist = g.put(new THREE.ConeGeometry(0.006, 0.014, 12), skin, -long / 2 - 0.006, 0, 0, 0, 0, PI / 2);
  // Paper 38 mm wide goes from a shallow trough to a tube, a little wider at the end that burns.
  g.roll = k => { const p = sheet.attributes.position, w = kind === 'wraps' ? 0.046 : 0.04; for (let i = 0; i < p.count; ++i) { const x = rest.getX(i), v = rest.getY(i), r0 = (kind === 'wraps' ? 0.0078 : 0.0062) * (1 - x / long * 0.36), r = r0 + (0.03 - r0) * (1 - k) ** 1.6, a = v * w / r * (1 + 0.15 * k); p.setXYZ(i, x, r - r0 - cos(a) * r, sin(a) * r); } p.needsUpdate = true; sheet.computeVertexNormals(); const y = (1 - k) * 0.004; g.greens.forEach((n, i) => { n.visible = i / 9 < (g.filled ?? 1) && k < 0.97; n.position.y = y; n.position.z = (i % 2 - 0.5) * 0.006 * (1 - k); }); g.twist.visible = k > 0.97 && !g.lit; return g; };
  g.fillTo = k => { g.filled = k; g.greens.forEach((n, i) => { n.visible = i / 9 < k; }); return g; };
  g.light = on => { g.lit = on; g.ember.visible = g.ash.visible = !!on; g.twist.visible = !on; return g; }; g.mouthAt = long / 2; g.tip = -long / 2; return g.fillTo(1).light(false).roll(1);
}
export function lighter() { const g = new Thing(); g.put(new THREE.CapsuleGeometry(0.0135, 0.045, 8, 20), plain('#d8621c', 0.22)); g.children[0].scale.z = 0.72; g.put(new THREE.CylinderGeometry(0.0125, 0.0135, 0.014, 20), steel(), 0, 0.036).scale.z = 0.75; g.put(new THREE.CylinderGeometry(0.0062, 0.0062, 0.008, 18), plain('#33373b', 0.4, 0.8), 0.004, 0.0445, 0, PI / 2); g.flame = new Thing(); const f = (r, h, m, y) => { const q = g.flame.turn([[0, 0], [r * 0.7, h * 0.12], [r, h * 0.3], [r * 0.62, h * 0.62], [0, h]], m, y); q.castShadow = false; }; f(0.0062, 0.032, plain('#000000', 1, 0, { emissive: '#ff8a1e', emissiveIntensity: 2.6, transparent: true, opacity: 0.75, depthWrite: false }), 0); f(0.0034, 0.02, glow('#fff0b0', 3.5), 0.002); g.flame.position.set(-0.005, 0.045, 0); g.add(g.flame); g.burn = on => { g.flame.visible = on; return g; }; return g.burn(false); }

/** Any of them by name, as it stands on a shelf or lies in Tico Rico's coat. */
export const MAKE = { weed: weedBag, blow: blowBag, percs: pillBottle, lean: syrupBottle, papers, wraps, cup: () => doubleCup(), ...Object.fromEntries(Object.keys(SODAS).map(k => [k, () => can(k)])) };
export const nameOf = id => GOODS[id]?.name ?? `${SODAS[id].name} ${SODAS[id].kind.toLowerCase()}`;
