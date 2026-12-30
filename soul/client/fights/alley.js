// The back alley behind Soul Club: wet asphalt, brick, a fire escape, a wall somebody painted, and a ring sprayed on the ground.
import { dressAlley } from '../world/look/rooms.js';
import * as THREE from 'three';
import { Room, door, rows } from '../world/rooms.js';
import { surface, plain, glow, picture, skyline, clouds, random } from '../world/textures.js';
import { putTico } from '../street/rooms.js';
import { RING } from '../../server/fights/rules.mjs';

const RED = '#d93848', ICE = '#a9c4d6', WARM = '#ffb35c', { PI, sin, cos } = Math;
const iron = () => plain('#1c1f23', 0.55, 0.65), dark = () => plain('#121317', 0.5, 0.3), rust = () => plain('#5a3a2c', 0.85, 0.25), chrome = () => plain('#9aa1a8', 0.35, 0.9);
/** A picture laid on something, with nothing drawn where it's clear. */
const paint = (map, more = {}) => { const m = new THREE.MeshStandardMaterial({ map, transparent: true, depthWrite: false, roughness: 0.85, polygonOffset: true, polygonOffsetFactor: -2, ...more }); m.userData = { clear: true, metres: 1 }; return m; };
const laid = (room, w, d, m, x, y, z, order = 1) => { const one = new THREE.Mesh(new THREE.PlaneGeometry(w, d), m); one.rotation.x = -PI / 2; one.position.set(x, y, z); one.receiveShadow = true; one.renderOrder = order; one.userData.apart = true; room.group.add(one); return one; };

/** The ring as it's sprayed on the ground, and as the plan shows it. `s` is pixels to a metre; the middle is at 0, 0. */
function ringLines(g, s, colour = '#e8edf0') {
  g.save(); g.scale(s, s); g.lineCap = 'round'; g.strokeStyle = colour; g.lineWidth = 0.07; g.beginPath(); g.roundRect(-RING.x, -RING.z, RING.x * 2, RING.z * 2, 0.7); g.stroke();
  g.strokeStyle = RED; g.lineWidth = 0.09; g.beginPath(); g.arc(0, 0, 0.95, 0.12, PI * 2 - 0.05); g.stroke(); for (const m of [-1, 1]) { g.beginPath(); g.moveTo(-0.34 * m, -0.4); g.quadraticCurveTo(0.03, 0.02, 0.36 * m, 0.38); g.stroke(); }
  g.strokeStyle = colour; g.lineWidth = 0.06; for (const m of [-1, 1]) { g.beginPath(); g.moveTo(m * 1.5, -0.45); g.lineTo(m * 1.5, 0.45); g.stroke(); } g.restore();
}
const wornRing = () => picture('alley ring', 1536, 1024, (g, w, h) => {
  g.translate(w / 2, h / 2); g.globalAlpha = 0.86; ringLines(g, w / (RING.x * 2 + 0.6)); g.globalAlpha = 1; g.setTransform(1, 0, 0, 1, 0, 0);
  // Feet have been over it.
  const r = random(8); g.globalCompositeOperation = 'destination-out'; for (let i = 0; i < 2600; ++i) { g.globalAlpha = r() * 0.75; g.beginPath(); g.ellipse(r() * w, r() * h, 1 + r() * 7, 1 + r() * 3, r() * 3, 0, 7); g.fill(); }
});
/** The painted wall. It was drawn ahead of time (tools/graffiti.mjs), so coming in here doesn't hold anything up while it's painted. */
const graffiti = done => { const from = new THREE.TextureLoader(); Promise.all([from.loadAsync('graffiti.jpg'), from.loadAsync('graffiti-shape.jpg')]).then(([map, shape]) => { map.colorSpace = THREE.SRGBColorSpace; map.anisotropy = shape.anisotropy = 8; done(map, shape); }, () => {}); };
/** Part of the painted wall again somewhere else, from `a` to `b` along it. */
const cut = (plane, a, b) => { const uv = plane.attributes.uv; for (let i = 0; i < uv.count; ++i) uv.setX(i, a + (b - a) * uv.getX(i)); return plane; };
const wet = () => picture('alley wet', 1024, 512, (g, w, h) => { const r = random(31); for (let i = 0; i < 16; ++i) { const x = r() * w, y = r() * h, a = 24 + r() * 62; for (let k = 0; k < 7; ++k) { const px = x + (r() - 0.5) * a * 1.5, py = y + (r() - 0.5) * a * 0.5, s = a * (0.35 + r() * 0.5), l = g.createRadialGradient(px, py, s * 0.3, px, py, s); l.addColorStop(0, 'rgba(255,255,255,.95)'); l.addColorStop(1, 'rgba(255,255,255,0)'); g.fillStyle = l; g.fillRect(px - s, py - s, s * 2, s * 2); } } });
const mesh = () => { const m = picture('alley fence', 128, 128, (g, w, h) => { g.strokeStyle = '#c3ccd3'; g.lineWidth = 5; for (const k of [-1, 0, 1]) { g.beginPath(); g.moveTo(k * w, 0); g.lineTo(k * w + w, h); g.moveTo(k * w + w, 0); g.lineTo(k * w, h); g.stroke(); } }); m.wrapS = m.wrapT = THREE.RepeatWrapping; return m; };
const nightSky = () => picture('alley sky', 1024, 512, (g, w, h) => { g.drawImage(clouds(1024, 512, 47), 0, 0); g.globalCompositeOperation = 'multiply'; g.fillStyle = '#3c4854'; g.fillRect(0, 0, w, h); g.globalCompositeOperation = 'lighter'; const l = g.createLinearGradient(0, 0, w, 0); l.addColorStop(0, 'rgba(120,42,40,.5)'); l.addColorStop(0.6, 'rgba(30,20,24,.1)'); g.fillStyle = l; g.fillRect(0, 0, w, h); });
const puff = () => picture('alley steam', 128, 128, (g, w, h) => { const l = g.createRadialGradient(64, 64, 4, 64, 64, 62); l.addColorStop(0, 'rgba(214,226,235,.6)'); l.addColorStop(0.5, 'rgba(214,226,235,.2)'); l.addColorStop(1, 'rgba(214,226,235,0)'); g.fillStyle = l; g.fillRect(0, 0, w, h); });

/** A window in the brick with somebody's light on behind it, or off. */
function pane(k, x, y, z, a, lit) {
  const s = sin(a), c = cos(a), at = (dx, dz) => [x + dx * c + dz * s, z - dx * s + dz * c], put = (w, h, d, m, dx, dy, dz) => { const [px, pz] = at(dx, dz); k.box(w, h, d, m, px, y + dy, pz, 0.004, 0, a); };
  put(1.3, 1.75, 0.05, lit ? glow(lit, 0.85) : plain('#0d1115', 0.12, 0.3), 0, 0, 0.01); for (const dx of [-0.68, 0, 0.68]) put(0.07, 1.8, 0.1, dark(), dx, 0, 0.04); for (const dy of [-0.03, 0.86, 1.74]) put(1.42, 0.07, 0.1, dark(), 0, dy, 0.04); put(1.62, 0.1, 0.24, surface('concreteFloor'), 0, -0.13, 0.1);
  if (lit) for (let i = 0; i < 7; ++i) put(1.26, 0.03, 0.02, plain('#2b2320', 0.8), 0, 1.06 + i * 0.09, 0.045);
}
/** Landings and ladders of black iron up the wall. */
function fireEscape(room, x, z) {
  const k = room.fixed, m = iron(), w = 3.2, out = 1.05;
  for (const y of [3.35, 6.1]) {
    for (let i = 0; i <= 12; ++i) k.box(w, 0.025, 0.05, m, x, y, z + 0.06 + i * out / 12, 0); for (const dx of [-w / 2, w / 2]) k.box(0.06, 0.08, out, m, x + dx, y - 0.05, z + out / 2, 0.004); k.box(w, 0.08, 0.06, m, x, y - 0.05, z + out, 0.004);
    for (let i = 0; i <= 14; ++i) k.rod([x - w / 2 + i * w / 14, y, z + out], [x - w / 2 + i * w / 14, y + 0.95, z + out], 0.011, m, 6); for (const dx of [-w / 2, w / 2]) { for (const dz of [0.05, 0.5]) k.rod([x + dx, y, z + dz], [x + dx, y + 0.95, z + dz], 0.011, m, 6); k.rod([x + dx, y + 0.95, z], [x + dx, y + 0.95, z + out], 0.018, m, 8); k.rod([x + dx, y, z + out], [x + dx, y - 0.95, z + 0.02], 0.022, m, 8); } k.rod([x - w / 2, y + 0.95, z + out], [x + w / 2, y + 0.95, z + out], 0.018, m, 8);
  }
  for (const dz of [0.25, 0.75]) k.rod([x - 1.2, 3.35, z + dz], [x + 0.9, 6.1, z + dz], 0.028, m, 8); for (let i = 1; i < 11; ++i) k.box(0.2, 0.02, 0.5, m, x - 1.2 + i * 2.1 / 11, 3.35 + i * 2.75 / 11, z + 0.5, 0);
  for (const dx of [0.95, 1.35]) k.rod([x + dx, 2.35, z + out + 0.04], [x + dx, 4.2, z + out + 0.04], 0.018, m, 8); for (let i = 0; i < 7; ++i) k.rod([x + 0.95, 2.45 + i * 0.27, z + out + 0.04], [x + 1.35, 2.45 + i * 0.27, z + out + 0.04], 0.013, m, 6);
}
function dumpster(room, x, z, a) {
  const g = new THREE.Group(), k = room.fixed, own = k.group; k.group = g; const green = plain('#26443d', 0.6, 0.35), lid = plain('#15181b', 0.7);
  k.box(1.9, 1.0, 1.05, green, 0, 0.16, 0, 0.03); k.box(1.98, 0.08, 1.12, green, 0, 1.12, 0, 0.02); for (const s of [-1, 1]) { k.box(0.94, 0.05, 1.1, lid, s * 0.48, 1.2, -0.02, 0.02, s * 0.02); k.box(0.12, 0.14, 0.7, iron(), s * 1.0, 0.72, 0, 0.02); for (const dz of [-0.38, 0.38]) k.add(new THREE.CylinderGeometry(0.08, 0.08, 0.06, 16), dark(), s * 0.8, 0.08, dz, PI / 2, 0, PI / 2); }
  for (let i = -3; i <= 3; ++i) k.box(0.05, 0.86, 0.04, green, i * 0.27, 0.22, 0.53, 0.01); k.group = own; g.position.set(x, 0, z); g.rotation.y = a; room.group.add(g);
  const flat = Math.abs(sin(a)) < 0.5, w = flat ? 1.05 : 0.6, d = flat ? 0.6 : 1.05; solid(room, 'Bins', x, z, w * 2, d * 2, 1.3);
}
/** Something people walk round, named on the plan. */
function solid(room, name, x, z, w, d, h) { const box = [x - w / 2, z - d / 2, x + w / 2, z + d / 2]; room.walls.push(box); room.items.push({ item: { k: 'alley', name }, group: { position: { x, z }, rotation: { y: 0 } }, info: { w, d, h }, box }); }
function crate(k, x, y, z, s, a) { const wood = surface('oak'); k.box(s, s, s, plain('#3a2a1c', 0.95), x, y, z, 0.01, 0, a); const c = cos(a), n = sin(a); for (let i = 0; i < 4; ++i) for (const [dx, dz, t] of [[0, 1, 0], [0, -1, 0], [1, 0, 1], [-1, 0, 1]]) { const off = s / 2 + 0.008, px = dx * off, pz = dz * off; k.box(t ? 0.02 : s, s / 4 - 0.02, t ? s : 0.02, wood, x + px * c + pz * n, y + 0.01 + i * s / 4, z - px * n + pz * c, 0.003, 0, a); } }

export function buildAlley() {
  const room = new Room('alley'), w = 11, d = 5, h = 9, k = room.fixed, brick = surface('charcoalWall'), red = surface('brickWall', '#8b8f96'); room.size = { w, d, h };
  // The ground, and the water lying on it.
  k.box(w * 2 + 8, 0.1, d * 2, surface('concreteFloor', '#6a6f76'), -4, -0.1, 0, 0);
  const water = new THREE.MeshStandardMaterial({ color: '#0c1014', roughness: 0.2, metalness: 0.3, alphaMap: wet(), transparent: true, opacity: 0.62, depthWrite: false, polygonOffset: true, polygonOffsetFactor: -1, envMapIntensity: 1.1 }); water.userData = { clear: true, metres: 1 }; laid(room, w * 2, d * 2, water, 0, 0.004, 0, 1);
  laid(room, RING.x * 2 + 0.6, (RING.x * 2 + 0.6) * 2 / 3, paint(wornRing(), { roughness: 0.6 }), 0, 0.007, RING.at, 2);
  // Brick on both sides, a dead end to the right, and the street to the left behind a fence.
  k.box(w * 2 + 8, h, 0.3, brick, -4, 0, -d - 0.15, 0); k.box(w * 2 + 8, h, 0.3, red, -4, 0, d + 0.15, 0); k.box(0.3, h, d * 2, red, w + 0.15, 0, 0, 0);
  for (const z of [-1, 1]) { k.box(w * 2 + 8, 0.34, 0.09, surface('concreteFloor'), -4, 0, z * (d - 0.045), 0.01); k.box(w * 2 + 8, 0.22, 0.42, surface('concreteFloor'), -4, h, z * (d + 0.06), 0.02); }
  for (let i = 0; i <= 5; ++i) k.rod([-w, 0, -d + i * 2], [-w, 3.1, -d + i * 2], 0.035, chrome(), 12); for (const y of [0.12, 3.08]) k.rod([-w, y, -d], [-w, y, d], 0.026, chrome(), 10);
  const wire = mesh().clone(); wire.repeat.set(56, 17); wire.needsUpdate = true; const net = new THREE.MeshStandardMaterial({ map: wire, transparent: true, depthWrite: false, side: THREE.DoubleSide, emissive: '#3a444c', metalness: 0.2, roughness: 0.6 }); net.userData = { clear: true, metres: 1 }; const fence = new THREE.Mesh(new THREE.PlaneGeometry(d * 2, 3.0), net); fence.position.set(-w, 1.58, 0); fence.rotation.y = PI / 2; fence.userData.apart = true; room.group.add(fence);
  const far = new THREE.MeshBasicMaterial({ map: skyline('night') }); far.color.setScalar(1.25); far.userData = { clear: true, metres: 1 }; const street = new THREE.Mesh(new THREE.PlaneGeometry(44, 11), far); street.position.set(-26, 5.2, 0); street.rotation.y = PI / 2; street.userData.apart = true; room.group.add(street);
  const up = new THREE.MeshBasicMaterial({ map: nightSky(), side: THREE.DoubleSide }); up.userData = { clear: true, metres: 1 }; const sky = new THREE.Mesh(new THREE.PlaneGeometry(64, 32), up); sky.position.set(-6, h + 9, 0); sky.rotation.x = PI / 2; sky.userData.apart = true; room.group.add(sky);
  // The wall everybody looks at.
  const wall = paint(null, { color: '#c4c9ce', visible: false }); k.face(15.8, 3.95, wall, -1.55, 2.3, -d + 0.02).userData.apart = true;
  for (const [from, to, wide, x, y, z, turn] of [[0.79, 1, 5.2, w - 0.02, 2.5, -1.9, -PI / 2], [0, 0.218, 5.3, 3.4, 2.05, d - 0.02, PI]]) { const one = new THREE.Mesh(cut(new THREE.PlaneGeometry(wide, wide / (to - from) / 4), from, to), wall); one.position.set(x, y, z); one.rotation.y = turn; one.receiveShadow = true; one.userData.apart = true; room.group.add(one); }
  graffiti((map, shape) => { if (room.gone) { map.dispose(); shape.dispose(); return; } wall.map = map; wall.alphaMap = shape; wall.visible = true; wall.needsUpdate = true; });
  fireEscape(room, -7.2, -d); for (const [x, y, lit] of [[-8.0, 3.6, WARM], [-6.2, 3.6, null], [-8.0, 6.35, null], [-6.2, 6.35, '#8fb6cc'], [-2.4, 5.6, null], [0.2, 5.6, WARM], [2.8, 5.6, null], [5.8, 5.6, '#8fb6cc']]) pane(k, x, y, -d + 0.01, 0, lit);
  for (const [x, y, lit] of [[-7, 4.2, null], [-3.6, 4.2, WARM], [0, 4.2, null], [3.6, 4.2, '#8fb6cc'], [7.4, 4.2, null]]) pane(k, x, y, d - 0.01, PI, lit);
  for (const [x, m] of [[4.15, rust()], [4.38, iron()], [-9.9, iron()], [9.6, rust()]]) { k.tube(0.065, h, m, x, 0, -d + 0.12, 0.065, 14); for (let y = 1.2; y < h; y += 2.1) k.box(0.2, 0.06, 0.16, iron(), x, y, -d + 0.08, 0.006); }
  k.box(1.15, 0.85, 0.6, plain('#8a9198', 0.6, 0.3), 2.8, 4.35, -d + 0.32, 0.03); k.add(new THREE.CylinderGeometry(0.3, 0.3, 0.03, 28), dark(), 2.8, 4.78, -d + 0.63, PI / 2);
  // Neon by the club's back door, and a lamp over it.
  const say = picture('alley neon', 1024, 320, (g, W, H) => { g.textAlign = 'center'; g.textBaseline = 'middle'; g.font = 'italic 700 150px Inter, system-ui'; g.lineWidth = 9; for (const [blur, a] of [[60, 1], [24, 1], [0, 1]]) { g.shadowColor = RED; g.shadowBlur = blur; g.globalAlpha = a; g.strokeStyle = blur ? RED : '#ffd9dd'; g.strokeText('back alley', W / 2, H / 2 - 20); } g.strokeStyle = '#ffd9dd'; g.shadowBlur = 24; g.beginPath(); g.moveTo(190, 250); g.quadraticCurveTo(520, 296, 840, 236); g.stroke(); });
  const tube = new THREE.MeshBasicMaterial({ map: say, transparent: true, depthWrite: false, toneMapped: false }); tube.userData = { clear: true, metres: 1 }; k.face(2.9, 0.9, tube, 7.4, 3.55, -d + 0.1).userData.apart = true; k.box(2.6, 0.03, 0.04, iron(), 7.4, 4.05, -d + 0.05, 0.004);
  // A line of bulbs from wall to wall over the ring.
  for (const [x0, x1] of [[-4.6, -2.6], [0.4, 0.4], [5.2, 3.2]]) { let last = null; for (let i = 0; i <= 16; ++i) { const t = i / 16, p = [x0 + (x1 - x0) * t, 4.5 - sin(t * PI) * 0.75, -d + t * d * 2]; if (last) k.rod(last, p, 0.007, dark(), 5); if (i % 2) { k.tube(0.018, 0.06, dark(), p[0], p[1] - 0.07, p[2], 0.018, 8); k.add(new THREE.SphereGeometry(0.042, 12, 10), glow('#ffd29a', 7), p[0], p[1] - 0.11, p[2]); } last = p; } }
  // What's been left out here.
  dumpster(room, 9.9, 1.4, -PI / 2); crate(k, 10.2, 0, -0.65, 0.72, 0.14); crate(k, 10.25, 0.73, -0.6, 0.6, 0.5); solid(room, '', 10.2, -0.65, 0.85, 0.85, 1.4);
  for (const [x, z, s] of [[9.6, 3.35, 0.34], [10.2, 3.7, 0.4], [10.35, 3.0, 0.3]]) { const bag = k.add(new THREE.SphereGeometry(s, 18, 14), plain('#111316', 0.35, 0.1), x, s * 0.72, z); bag.scale.set(1, 0.82, 1.05); k.add(new THREE.ConeGeometry(s * 0.2, s * 0.35, 8), plain('#111316', 0.35, 0.1), x, s * 1.62, z, PI); } solid(room, '', 10.05, 3.4, 1.4, 1.3, 0.8);
  for (let i = 0; i < 5; ++i) { const y = i * 0.145; for (let j = 0; j < 6; ++j) k.box(1.1, 0.022, 0.13, surface('oak', '#9a8a78'), -9.8, y + 0.1, -4.3 + j * 0.17, 0.003, 0, (i % 2) * 0.05); for (const x of [-10.28, -9.8, -9.32]) k.box(0.09, 0.09, 0.95, surface('oak', '#8a7a68'), x, y + 0.01, -3.87, 0.004); } solid(room, 'Pallets', -9.8, -3.87, 1.2, 1.1, 0.8); room.seats.push({ x: -9.8, y: 0.76, z: -3.75, a: 0.5 });
  // A fire in a drum, for warm hands.
  const bx = -8.6, bz = 3.2; k.tube(0.3, 0.88, rust(), bx, 0, bz, 0.3, 28); for (const y of [0.28, 0.58, 0.86]) k.tube(0.315, 0.03, rust(), bx, y, bz, 0.315, 28); k.tube(0.27, 0.02, glow('#ff6a24', 5), bx, 0.8, bz, 0.27, 20); solid(room, 'Fire', bx, bz, 0.7, 0.7, 1.2);
  const flames = [0, 1, 2, 3, 4].map(i => { const m = new THREE.MeshBasicMaterial({ color: i % 2 ? '#ff7a2a' : '#ffc46a', transparent: true, opacity: 0.75, depthWrite: false, blending: THREE.AdditiveBlending, toneMapped: false }); m.userData.clear = true; const one = new THREE.Mesh(new THREE.ConeGeometry(0.1 + (i % 3) * 0.03, 0.5, 9), m); one.userData.apart = true; one.position.set(bx + sin(i * 2.5) * 0.11, 1.02, bz + cos(i * 2.5) * 0.11); room.group.add(one); return one; }), fire = room.light('#ff8a3c', 16, bx, 1.55, bz, 8);
  // Steam out of the drain.
  k.box(0.72, 0.012, 0.42, iron(), 5.6, 0.002, 2.6, 0); for (let i = 0; i < 7; ++i) k.box(0.05, 0.016, 0.36, plain('#050607', 0.9), 5.32 + i * 0.093, 0.003, 2.6, 0); const steam = Array.from({ length: 7 }, (_, i) => { const s = new THREE.Sprite(new THREE.SpriteMaterial({ map: puff(), transparent: true, depthWrite: false, opacity: 0 })); s.userData.apart = true; room.group.add(s); return s; });
  room.moving.push(t => {
    flames.forEach((f, i) => { const a = t * (7 + i * 1.7) + i * 2; f.scale.set(1, 0.75 + 0.35 * sin(a) + 0.2 * sin(a * 1.7), 1); f.position.y = 0.82 + 0.25 * f.scale.y; f.rotation.set(sin(a * 0.6) * 0.14, 0, cos(a * 0.7) * 0.14); }); fire.intensity = 15 + 3 * sin(t * 11) + 2 * sin(t * 17.3);
    steam.forEach((s, i) => { const u = (t * 0.17 + i / steam.length) % 1; s.position.set(5.6 + sin(i * 4 + t * 0.5) * 0.12 + u * 0.35, 0.1 + u * 2.3, 2.6 - u * 0.3); s.scale.setScalar(0.4 + u * 2.1); s.material.opacity = 0.13 * sin(u * PI); });
  });
  rows(room, [['boombox', 6.0, -4.55, 0], ['poster', 5.35, -4.96, 0, { t: 'FIGHT NIGHT' }], ['poster', -4.6, 4.96, PI, { t: 'HOLD YOUR OWN' }]], RED); room.things = room.things.filter(q => q.thing !== 'boombox');      // only there to look at: what plays in a shared room is up to its host
  room.light(RED, 20, 7.4, 3.2, -d + 0.9, 8); room.light('#8fb6cc', 22, -w + 1.6, 4.2, 0, 13); room.light(WARM, 12, 0.4, 3.5, 2.6, 9); room.light('#ffd9bb', 20, 8.6, 3.4, 1.6, 8);
  room.spot('#ffe3c2', 330, 1.8, 7.2, 3.4, -0.2, -0.8, 0.72, true); room.spot('#b9d3e4', 190, -4.6, 6.8, 1.0, 0, -1.4, 0.7); room.spot('#ffe6d2', 34, -0.4, 5.2, -1.2, -0.4, -5.4, 1.05); for (const l of room.lights) if (l.isSpotLight) l.distance = 22; room.lights.find(l => l.isSpotLight && !l.userData.wantsShadow && l.position.z < 0).target.position.y = 2;
  room.doors.push(door(room, 7.4, -d + 0.001, 0, 'club', 'Soul Club', ICE), door(room, 7.6, d - 0.001, PI, 'dojo', 'Training Room', RED));
  room.plan = (g, X, Y, s) => { g.save(); g.translate(X(0), Y(RING.at)); ringLines(g, s, 'rgba(242,245,247,.75)'); g.restore(); };
  dressAlley(room); room.mood = { ambient: 0.3, sky: '#93a9ba', exposure: 1.12 }; room.spawn = { x: 7.0, z: -2.6, a: -1.2 };
  const own = room.dispose.bind(room); room.dispose = () => { room.gone = true; wall.map?.dispose(); wall.alphaMap?.dispose(); wall.dispose(); wire.dispose(); for (const s of steam) s.material.dispose(); for (const f of flames) f.material.dispose(); for (const m of [water, net, far, up]) m.dispose(); own(); };
  room.settle(); return putTico(room);
}
