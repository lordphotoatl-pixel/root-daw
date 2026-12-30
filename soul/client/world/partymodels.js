// What the party games are played on and with: a pool table, lanes and pins, a dartboard, a wall for dice, karts and a record booth.
// The rooms show the same things that are played on. Built like everything in models.js.
import * as THREE from 'three';
import { surface, plain, glow, picture } from './textures.js';
import { TABLE, POCKETS, HEAD } from '../play/cue.js';
import { LANE, SPOTS } from '../play/lane.js';
import { drawBoard, ballInk, drawDie, PAINT } from '../play/ink.js';

const { PI, sin, cos, abs } = Math, kept = new Map();
export const printed = (key, texture, more = {}) => { if (!kept.has(key)) { const m = new THREE.MeshStandardMaterial({ map: texture, roughness: 0.6, ...more }); m.userData.metres = 1; kept.set(key, m); } return kept.get(key); };
const lit = (key, texture, strength) => { if (!kept.has(key)) { const m = new THREE.MeshStandardMaterial({ color: '#000', emissive: '#fff', emissiveMap: texture, emissiveIntensity: strength, roughness: 0.3 }); m.userData.metres = 1; kept.set(key, m); } return kept.get(key); };
export const lathe = (points, sides = 24) => new THREE.LatheGeometry(points.map(p => new THREE.Vector2(...p)), sides);

// Pool: the cloth is at CLOTH, and balls lie on it as cue.js has them.
export const CLOTH = 0.8;
export function poolTable(kit, { bare = false } = {}) {
  const { L, W, R, corner, side } = TABLE, wood = surface('walnut'), cloth = plain('#8b2333', 0.96), under = plain('#6d1a28', 0.96), y = CLOTH, rail = 0.115, hole = plain('#050607', 0.9), nose = 0.036;
  kit.box(L * 2 + 0.05, 0.05, W * 2 + 0.05, cloth, 0, y - 0.05, 0, 0); kit.box(L * 2 + 0.2, 0.17, W * 2 + 0.2, wood, 0, y - 0.24, 0, 0.02);
  // Cushions with their ends cut back, and the rails outside them.
  const cushion = (x1, z1, x2, z2, nx, nz) => { const dx = x2 - x1, dz = z2 - z1, d = Math.hypot(dx, dz), ux = dx / d, uz = dz / d, s = new THREE.Shape(); s.moveTo(0, 0); s.lineTo(d, 0); s.lineTo(d - 0.04, 0); s.lineTo(d + 0.03, 0.05); s.lineTo(-0.03, 0.05); s.closePath(); const g = new THREE.ExtrudeGeometry(s, { depth: nose, bevelEnabled: false }), m = new THREE.Matrix4().makeBasis(new THREE.Vector3(ux, 0, uz), new THREE.Vector3(nx, 0, nz), new THREE.Vector3(0, 1, 0)); g.applyMatrix4(m); if (m.determinant() < 0) { const p = g.attributes.position; for (let i = 0; i < p.count; i += 3) { const a = [p.getX(i), p.getY(i), p.getZ(i)]; p.setXYZ(i, p.getX(i + 2), p.getY(i + 2), p.getZ(i + 2)); p.setXYZ(i + 2, ...a); } } g.computeVertexNormals(); kit.add(g, under, x1, y + 0.008, z1); };
  for (const s of [-1, 1]) { cushion(s * L, -(W - corner), s * L, W - corner, s, 0); for (const t of [-1, 1]) cushion(t < 0 ? -(L - corner) : side, s * W, t < 0 ? -side : L - corner, s * W, 0, s); }
  for (const s of [-1, 1]) { for (const t of [-1, 1]) kit.box(L - 0.12, 0.075, rail, wood, t * (L / 2 + 0.004), y - 0.03, s * (W + 0.05 + rail / 2), 0.014); kit.box(rail, 0.075, W * 2 - 0.13, wood, s * (L + 0.05 + rail / 2), y - 0.03, 0, 0.014); }
  for (const p of POCKETS) { kit.tube(p.r * 1.02, 0.006, hole, p.x, y - 0.0005, p.z, p.r * 1.02, 28); const o = p.x ? 0.075 : 0.055, sx = Math.sign(p.x), sz = Math.sign(p.z); kit.box(p.x ? 0.15 : 0.15, 0.079, p.x ? 0.15 : 0.09, plain('#23272b', 0.35, 0.8), p.x + sx * o * 1.18, y - 0.03, p.z + sz * o * 1.18, 0.02); kit.tube(p.r * 0.96, 0.05, hole, p.x + sx * 0.012, y + 0.0005, p.z + sz * 0.012, p.r * 0.96, 28); }
  for (let i = -3; i <= 3; ++i) if (i) for (const s of [-1, 1]) kit.tube(0.0075, 0.002, plain('#e9e2d2', 0.3), i * L / 4, y + 0.0447, s * (W + 0.05 + rail / 2), 0.0075, 10); for (const i of [-1, 0, 1]) for (const s of [-1, 1]) kit.tube(0.0075, 0.002, plain('#e9e2d2', 0.3), s * (L + 0.05 + rail / 2), y + 0.0447, i * W / 2, 0.0075, 10);
  const line = kit.box(0.003, 0.0006, W * 2, plain('#d9a0a8', 0.9), HEAD.x, y, 0, 0); line.castShadow = false; kit.tube(0.007, 0.0006, plain('#e8c4c8', 0.9), L / 2, y, 0, 0.007, 14);
  for (const x of [-0.84, 0.84]) for (const z of [-0.42, 0.42]) { kit.tube(0.05, 0.56, wood, x, 0, z, 0.075, 20); kit.tube(0.06, 0.03, plain('#23272b', 0.35, 0.8), x, 0, z, 0.06, 20); }
  kit.box(L * 2 + 0.202, 0.012, W * 2 + 0.202, glow('#d93848', 1.6), 0, y - 0.225, 0, 0);
  if (!bare) { const balls = [[1, 0.2, 0.1], [9, 0.28, -0.12], [3, 0.55, 0.22], [8, 0.62, -0.02], [12, -0.2, -0.3], [6, 0.82, -0.32], [0, -0.45, 0.12]]; for (const [n, x, z] of balls) { const m = kit.add(new THREE.SphereGeometry(R, 20, 14), ballSkin(n), x, y + R, z, n * 0.7, n * 1.3, 0, true); m.castShadow = true; } kit.add(cueStick(), plain('#cfa875', 0.35), 0.1, y + 0.062, 0.62, 0, 0, PI / 2 + 0.02); }
  return { w: L * 2 + 0.4, d: W * 2 + 0.4, h: 0.9 };
}
/** A cue along Y, its tip at the top end, half of it either side. */
export const CUE = 1.45;
export const cueStick = () => lathe([[0.0001, -CUE / 2], [0.0145, -CUE / 2 + 0.004], [0.0142, -0.2], [0.0085, 0.4], [0.0062, CUE / 2 - 0.012], [0.0058, CUE / 2 - 0.002], [0.0001, CUE / 2]], 14);
export const ballSkin = n => printed(`pool ball ${n}`, picture(`pool ball ${n}`, 256, 128, (g, w, h) => { const ink = ballInk(n); g.fillStyle = n > 8 || !n ? '#f6f4ee' : ink; g.fillRect(0, 0, w, h); if (n > 8) { g.fillStyle = ink; g.fillRect(0, h * 0.27, w, h * 0.46); } if (n) for (const x of [w * 0.25, w * 0.75]) { g.fillStyle = '#f8f7f2'; g.beginPath(); g.ellipse(x, h / 2, 19, 19, 0, 0, 7); g.fill(); g.fillStyle = '#14171a'; g.font = '700 25px Inter, system-ui, sans-serif'; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText(n, x, h / 2 + 1); } else { g.fillStyle = '#d93848'; for (const x of [w * 0.25, w * 0.75]) { g.beginPath(); g.arc(x, h / 2, 4, 0, 7); g.fill(); } } }), { roughness: 0.12 });
export function poolLamp(kit, y = 1.95, x = 0, z = 0, top = 3.6) { kit.box(1.5, 0.12, 0.34, plain('#5d1420', 0.4), x, y, z, 0.04); kit.box(1.44, 0.012, 0.3, glow('#ffe6c8', 5), x, y - 0.008, z, 0); for (const s of [-0.6, 0.6]) kit.rod([x + s, y + 0.1, z], [x + s, top, z], 0.007, plain('#15171a', 0.5)); }

// Bowling.
export const PIN = 0.38, pinShape = () => lathe([[0.0001, 0], [0.026, 0], [0.029, 0.006], [0.045, 0.06], [0.0605, 0.114], [0.056, 0.17], [0.036, 0.225], [0.0235, 0.255], [0.0255, 0.285], [0.0322, 0.332], [0.0285, 0.36], [0.015, 0.377], [0.0001, 0.381]], 18);
export const pinSkin = () => printed('bowling pin', picture('bowling pin', 8, 256, (g, w, h) => { g.fillStyle = '#f5f2ea'; g.fillRect(0, 0, w, h); g.fillStyle = '#d02b3b'; for (const y of [0.335, 0.375]) g.fillRect(0, h * y, w, h * 0.024); }), { roughness: 0.25 });
export const ballShape = () => new THREE.SphereGeometry(LANE.ball, 28, 20);
/** Where a ball's three holes are from its middle: under the fingertips and the thumb of a hand whose palm is at +X with its fingers up. */
const HOLES = [[0.81, 0.54, 0.21], [0.78, 0.62, -0.05], [0.77, -0.16, 0.61]];
export const bowlSkin = ink => printed(`bowling ball ${ink}`, picture(`bowling ball ${ink}`, 512, 256, (g, w, h) => { g.fillStyle = ink; g.fillRect(0, 0, w, h); for (let i = 0; i < 60; ++i) { g.strokeStyle = i % 2 ? 'rgba(255,255,255,.14)' : 'rgba(0,0,0,.2)'; g.lineWidth = 6 + i % 5 * 2; g.beginPath(); const y = (i * 74) % h; g.moveTo(-10, y); g.bezierCurveTo(w * 0.3, y + 60, w * 0.6, y - 68, w + 10, y); g.stroke(); } g.fillStyle = '#0b0c0e'; for (const [x, y, z] of HOLES) { const a = Math.acos(y); g.beginPath(); g.ellipse(Math.atan2(z, -x) / PI / 2 * w, a / PI * h, 7.6 / Math.sin(a), 7.6, 0, 0, 7); g.fill(); } }), { roughness: 0.1 });
/** One lane from the foul line (z 0) to behind the pins, with its gutters. `x` is its middle. */
export function lane(kit, x, { long = 19.6, approach = 4.6, y = 0 } = {}) {
  const wood = printed('bowling lane', picture('bowling lane', 512, 1024, (g, w, h) => { for (let i = 0; i < 39; ++i) { const s = 182 + (i * 53) % 34; g.fillStyle = `rgb(${s + 22},${s - 18},${s - 74})`; g.fillRect(i * w / 39, 0, w / 39 + 1, h); g.fillStyle = 'rgba(80,45,15,.35)'; g.fillRect(i * w / 39, 0, 1, h); } for (let i = 0; i < 700; ++i) { g.fillStyle = 'rgba(90,50,20,.08)'; g.fillRect((i * 97) % w, (i * 211) % h, 1.5, 40 + i % 90); } }), { roughness: 0.16, metalness: 0.02 });
  const m = kit.add(new THREE.PlaneGeometry(LANE.w * 2, long), wood, x, y + 0.001, long / 2, -PI / 2, 0, 0, true); m.castShadow = false; kit.box(LANE.w * 2, 0.05, long, plain('#8a6238', 0.6), x, y - 0.051, long / 2, 0);
  for (const s of [-1, 1]) { const g = new THREE.CylinderGeometry(0.125, 0.125, long, 14, 1, true, -PI / 2, PI); g.rotateX(PI / 2); const o = kit.add(g, plain('#2a3036', 0.45, 0.2, { side: THREE.DoubleSide }), x + s * (LANE.w + 0.12), y + 0.012, long / 2, 0, 0, 0); o.castShadow = false; }
  const run = kit.add(new THREE.PlaneGeometry(LANE.w * 2 + 0.5, approach), wood, x, y + 0.002, -approach / 2, -PI / 2, 0, 0, true); run.castShadow = false; kit.box(LANE.w * 2 + 0.5, 0.004, 0.035, glow('#d93848', 1.8), x, y + 0.001, 0, 0);
  for (let i = -3; i <= 3; ++i) { const s = new THREE.Shape(); s.moveTo(-0.022, 0); s.lineTo(0.022, 0); s.lineTo(0, 0.13); const o = kit.add(new THREE.ShapeGeometry(s), plain('#5a2f14', 0.5), x + i * 0.13, y + 0.0028, 4.9 - abs(i) * 0.24, PI / 2, 0, 0); o.material.side = THREE.DoubleSide; o.castShadow = false; } for (const i of [-3, -2, -1, 1, 2, 3]) kit.tube(0.008, 0.001, plain('#5a2f14', 0.5), x + i * 0.13, y + 0.0025, -0.35, 0.008, 10);
}
const laneSign = () => picture('bowling sign', 2048, 256, (g, W, H) => { const l = g.createLinearGradient(0, 0, W, 0); l.addColorStop(0, '#3a0d15'); l.addColorStop(0.5, '#a81f30'); l.addColorStop(1, '#3a0d15'); g.fillStyle = l; g.fillRect(0, 0, W, H); g.fillStyle = 'rgba(255,255,255,.16)'; for (let i = 0; i < 40; ++i) g.fillRect(i * 56, H - 20 - abs(sin(i * 1.7)) * 120, 34, 200); g.fillStyle = '#fff'; g.font = '800 150px Inter, system-ui, sans-serif'; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText('SOUL LANES', W / 2, H / 2 + 6); });
/** Where the pins stand: dark, lit from the front, with a picture above. */
export function pinHouse(kit, x1, x2, z = LANE.l - 0.55) { const w = x2 - x1, x = (x1 + x2) / 2, sign = laneSign(); kit.face(w, 0.95, lit('bowling sign', sign, 1.25), x, 1.15, z, 0, PI); kit.box(w, 1.4, 0.05, plain('#15181b', 0.7), x, 1.63, z + 0.03, 0); kit.box(w, 0.03, 0.05, glow('#ffd9dd', 3), x, 0.66, z + 0.02, 0); kit.box(w, 0.7, 0.05, plain('#0c0e10', 0.9), x, 0, z + 2.1, 0); }
export const standing = () => SPOTS;
/** The rack balls come back to. */
export function ballReturn(kit, x, z) { kit.box(0.36, 0.42, 1.25, plain('#23292e', 0.35), x, 0, z, 0.06); kit.box(0.3, 0.05, 1.15, plain('#0f1214', 0.7), x, 0.41, z, 0.02); kit.box(0.37, 0.02, 1.26, glow('#d93848', 2), x, 0.3, z, 0); ['#b5202f', '#24508f', '#5b2f86', '#1f7a52'].forEach((c, i) => { const m = kit.add(ballShape(), bowlSkin(c), x, 0.54, z - 0.42 + i * 0.26, 0.4 * i, i, 0, true); m.castShadow = true; }); return { w: 0.4, d: 1.3, h: 0.65 }; }

// Darts: the bull is 1.73 up and somebody throws from 2.37 away.
export const BULL = 1.73, OCHE = 2.37;
export function dartWall(kit, x = 0, z = 0, a = 0) {
  const g = new THREE.Group(), sub = Object.create(kit); sub.group = g; g.position.set(x, 0, z); g.rotation.y = a; kit.group.add(g);
  const face = printed('dartboard', picture('dartboard', 1024, 1024, (c, w, h) => { c.fillStyle = '#121518'; c.fillRect(0, 0, w, h); drawBoard(c, w / 2, h / 2, w / 460); }), { roughness: 0.85 });
  sub.box(0.94, 0.94, 0.03, surface('walnut'), 0, BULL - 0.47, 0.016, 0.02); const ring = sub.add(new THREE.CylinderGeometry(0.31, 0.31, 0.05, 56), plain('#0e1012', 0.8), 0, BULL, 0.05, PI / 2); ring.castShadow = true; sub.add(new THREE.CircleGeometry(0.228, 56), face, 0, BULL, 0.0765, 0, 0, 0, true).castShadow = false;
  sub.box(0.06, 0.03, 0.12, plain('#15181b', 0.4), 0, BULL + 0.52, 0.09, 0.01); sub.box(0.5, 0.02, 0.05, glow('#ffe6c8', 4), 0, BULL + 0.5, 0.16, 0); sub.box(1.0, 0.006, 0.05, glow('#d93848', 1.8), 0, 0.001, OCHE, 0);
  return { w: 1, d: 0.2, h: 2.3 };
}
export function dart(ink = '#d93848') {
  const g = new THREE.Group(), add = (geo, m, z) => { const o = new THREE.Mesh(geo, m); o.rotation.x = PI / 2; o.position.z = z; g.add(o); return o; }; // its point at 0, the rest behind it along +Z
  add(new THREE.CylinderGeometry(0.0013, 0.0003, 0.032, 6), plain('#c9ccd2', 0.2, 1), 0.016); add(new THREE.CylinderGeometry(0.0036, 0.0028, 0.05, 10), plain('#8d949b', 0.25, 1), 0.056); add(new THREE.CylinderGeometry(0.0018, 0.0022, 0.045, 8), plain('#17191c', 0.5), 0.103);
  const s = new THREE.Shape(); s.moveTo(0, -0.017); s.lineTo(0.017, -0.009); s.lineTo(0.017, 0.014); s.lineTo(0, 0.018); s.closePath(); for (let i = 0; i < 4; ++i) { const f = new THREE.Mesh(new THREE.ShapeGeometry(s), plain(ink, 0.6, 0, { side: THREE.DoubleSide })); f.rotation.order = 'ZYX'; f.rotation.set(PI / 2, 0, i * PI / 2); f.position.z = 0.127; g.add(f); } g.traverse(o => { if (o.isMesh) o.castShadow = true; }); return g;
}

// Dice. Each face of the cube has its own picture; opposite ones add up to seven.
const FACES = [3, 4, 1, 6, 2, 5];        // +x -x +y -y +z -z
export const dieSkins = () => FACES.map(n => printed(`die ${n}`, picture(`die ${n}`, 128, 128, (g, w) => { g.fillStyle = '#c8202f'; g.fillRect(0, 0, w, w); g.save(); g.translate(w / 2, w / 2); drawDie(g, n, w / 2); g.restore(); }), { roughness: 0.18 }));
/** The turn that puts this number on top. */
export const topOf = n => { const i = FACES.indexOf(n), from = [[1, 0, 0], [-1, 0, 0], [0, 1, 0], [0, -1, 0], [0, 0, 1], [0, 0, -1]][i]; return new THREE.Quaternion().setFromUnitVectors(new THREE.Vector3(...from), new THREE.Vector3(0, 1, 0)); };
export function diceWall(kit, x, z, a = 0, w = 3) {
  const g = new THREE.Group(), sub = Object.create(kit); sub.group = g; g.position.set(x, 0, z); g.rotation.y = a; kit.group.add(g); sub.box(w, 1.5, 0.1, surface('brickWall', '#a8585c'), 0, 0, -0.05, 0.01); sub.box(w + 0.06, 0.05, 0.16, surface('concreteFloor'), 0, 1.5, -0.05, 0.01); sub.box(w, 0.012, 0.03, glow('#d93848', 2.4), 0, 1.49, 0.02, 0);
  for (const [i, n] of [[-1, 4], [0, 5], [1, 6]]) { const m = new THREE.Mesh(new THREE.BoxGeometry(0.07, 0.07, 0.07), dieSkins()); m.position.set(i * 0.16, 0.035, 0.5 + abs(i) * 0.07); m.quaternion.copy(topOf(n)).premultiply(new THREE.Quaternion().setFromAxisAngle(new THREE.Vector3(0, 1, 0), i * 0.5)); m.castShadow = true; g.add(m); } return { w, d: 0.2, h: 1.5 };
}

/** A kart, nose towards +Z, wheels on the ground. Returns its parts that move. */
export function kart(kit, ink = PAINT[0], { wheels = true } = {}) {
  const body = plain(ink, 0.22, 0.15), dark = plain('#15181b', 0.5), steel = plain('#aeb8bf', 0.3, 0.9), black = plain('#0d0e10', 0.9);
  for (const s of [-0.24, 0.24]) kit.rod([s, 0.14, -0.72], [s * 0.8, 0.14, 0.86], 0.022, steel); kit.box(0.6, 0.02, 1.3, dark, 0, 0.12, 0.06, 0); const nose = new THREE.Shape(); nose.moveTo(-0.3, 0); nose.lineTo(0.3, 0); nose.lineTo(0.24, 0.5); nose.quadraticCurveTo(0, 0.68, -0.24, 0.5); nose.closePath(); const n = new THREE.ExtrudeGeometry(nose, { depth: 0.1, bevelEnabled: true, bevelSize: 0.03, bevelThickness: 0.03, bevelSegments: 3 }); n.rotateX(PI / 2); kit.add(n, body, 0, 0.4, 0.56, 0.06);
  for (const s of [-1, 1]) { kit.box(0.2, 0.17, 0.86, body, s * 0.45, 0.12, 0.02, 0.05); kit.box(0.205, 0.025, 0.7, plain('#f2f5f7', 0.3), s * 0.45, 0.2, 0.02, 0.01); } kit.box(1.05, 0.09, 0.1, body, 0, 0.13, 1.08, 0.04); kit.box(1.0, 0.07, 0.07, dark, 0, 0.17, -0.92, 0.03);
  kit.box(0.44, 0.06, 0.42, black, 0, 0.17, -0.22, 0.03); kit.box(0.44, 0.44, 0.07, black, 0, 0.2, -0.46, 0.03, -0.24); kit.box(0.34, 0.24, 0.3, plain('#2b3137', 0.4, 0.6), 0.05, 0.16, -0.7, 0.03); for (const s of [-0.1, 0.12]) kit.rod([s + 0.02, 0.3, -0.75], [s + 0.02, 0.36, -1.0], 0.028, steel); kit.rod([0, 0.2, 0.5], [0, 0.615, 0.125], 0.014, steel);
  if (wheels) for (const [x, z, r] of WHEELS) wheel(kit, x, z, r); return { w: 1.3, d: 2.2, h: 0.7 };
}
export const WHEELS = [[-0.55, 0.68, 0.14], [0.55, 0.68, 0.14], [-0.57, -0.66, 0.16], [0.57, -0.66, 0.16]];
export function wheel(kit, x, z, r, y = r) { const t = kit.add(new THREE.CylinderGeometry(r, r, 0.17, 20), plain('#101214', 0.9), x, y, z, 0, 0, PI / 2); const c = kit.add(new THREE.CylinderGeometry(r * 0.55, r * 0.55, 0.176, 12), plain('#c9ccd2', 0.25, 0.9), x, y, z, 0, 0, PI / 2); return [t, c]; }

/** A listening booth: a screen, a turntable and four pads, for the games played with words and beats. */
export function booth(kit, { c = '#d93848', t = 'sample' }) {
  const words = { sample: ['NAME THAT', 'SAMPLE'], bars: ['FINISH', 'THE BAR'], ghost: ['WHO’S THE', 'GHOSTWRITER'], pads: ['BEAT', 'PADS'], flip: ['FLIP', 'IT'] }[t], pic = picture(`booth ${t}`, 512, 384, (g, w, h) => { g.fillStyle = '#0d1115'; g.fillRect(0, 0, w, h); for (let i = 0; i < 32; ++i) { const v = 20 + abs(sin(i * 0.9 + t.length) * cos(i * 0.37)) * 120; g.fillStyle = i % 4 ? 'rgba(255,255,255,.14)' : c; g.fillRect(16 + i * 15, h - 20 - v, 10, v); } g.fillStyle = '#fff'; g.textAlign = 'center'; g.font = '800 62px Inter, system-ui, sans-serif'; g.fillText(words[0], w / 2, 110); g.fillStyle = c; g.fillText(words[1], w / 2, 182); });
  kit.box(1.1, 0.9, 0.5, plain('#1d2227', 0.45), 0, 0, 0, 0.03); kit.box(1.12, 0.05, 0.62, surface('walnut'), 0, 0.9, 0.04, 0.015); kit.box(1.1, 0.012, 0.02, glow(c, 3), 0, 0.86, 0.26, 0); kit.box(1.0, 0.72, 0.05, plain('#101317', 0.4), 0, 1.12, -0.2, 0.015); kit.face(0.92, 0.64, lit(`booth ${t}`, pic, 1.1), 0, 1.48, -0.172); kit.box(0.34, 0.03, 0.34, plain('#2b3238', 0.35), -0.3, 0.95, 0.08, 0.01); kit.tube(0.145, 0.008, plain('#0b0c0e', 0.25), -0.3, 0.98, 0.08, 0.145, 36); kit.tube(0.05, 0.009, plain(c, 0.4), -0.3, 0.98, 0.08, 0.05, 24);
  kit.box(0.3, 0.035, 0.3, plain('#15181b', 0.4), 0.28, 0.95, 0.08, 0.01); ['#d93848', '#f0b34a', '#63d6a2', '#5aa9e6'].forEach((ink, i) => kit.box(0.11, 0.014, 0.11, glow(ink, 0.9), 0.215 + i % 2 * 0.13, 0.985, 0.015 + (i >> 1) * 0.13, 0.004)); return { w: 1.15, d: 0.7, h: 1.85 };
}
/** Two short lanes for looking at, pins at the far end. */
function bowlingLanes(kit) { const g = new THREE.Group(), sub = Object.create(kit), long = 7; sub.group = g; g.position.z = long / 2; g.rotation.y = PI; kit.group.add(g); for (const x of [-0.85, 0.85]) { lane(sub, x, { long, approach: 0.6 }); for (const s of SPOTS) sub.add(pinShape(), pinSkin(), x + s.x, 0, long - 1.5 + s.z - SPOTS[0].z, 0, 0, 0, true); } const w = 3.5, z = long - 0.2; sub.box(w, 1.5, 0.12, plain('#15181b', 0.7), 0, 0.85, z - 0.3, 0.02); sub.face(w - 0.1, 0.437, lit('bowling sign', laneSign(), 1.25), 0, 1.6, z - 0.37, 0, PI); sub.box(w, 0.03, 0.14, glow('#ffd9dd', 3), 0, 0.84, z - 0.3, 0); sub.box(w, 0.85, 0.04, plain('#0c0e10', 0.9), 0, 0, z + 0.1, 0); for (const s of [-1, 1]) sub.box(0.05, 0.05, long, glow('#d93848', 2), s * 1.72, 0, long / 2, 0); return { w, d: long, h: 2.3 }; }
export const partyModels = { bowlinglanes: bowlingLanes,  pooltable: poolTable, ballreturn: kit => ballReturn(kit, 0, 0), gokart: (kit, { c }) => kart(kit, c), listening: booth, dicewall: kit => diceWall(kit, 0, 0), dartwall: kit => dartWall(kit) };
