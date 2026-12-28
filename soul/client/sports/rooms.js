// The Soul Gym and the Soul Court.
import * as THREE from 'three';
import { Kit } from '../world/models.js';
import { Room, shell, door, rows, cityWindow } from '../world/rooms.js';
import { surface, plain, glow, picture, canvasTexture } from '../world/textures.js';
import { barbell, dumbbell, drawMark } from './moves.js';
import { dressGym, dressCourt } from '../world/look/rooms.js';
import { COURT } from '../../server/sports/rules.mjs';

const RED = '#d93848', ICE = '#a9c4d6', WARM = '#ffd9b0', { PI } = Math;
const dark = () => plain('#17181c', 0.5, 0.35), chrome = () => plain('#c9ccd2', 0.2, 1), pad = () => surface('leather', '#b05058');
/** A thing that isn't one of Soul's usual pieces of furniture. */
function stand(room, kind, name, x, z, r, w, d, h, make, solid = true) {
  const kit = new Kit(); make(kit); kit.group.position.set(x, 0, z); kit.group.rotation.y = r; room.group.add(kit.group);
  const turned = Math.abs(Math.sin(r)) > 0.7, hw = (turned ? d : w) / 2, hd = (turned ? w : d) / 2, box = [x - hw, z - hd, x + hw, z + hd];
  room.items.push({ item: { k: kind, name }, group: kit.group, info: { w, d, h, thin: h < 1.4 }, box }); if (solid) room.walls.push(box);
  return kit;
}
/** A bar on its rack. It's gone while somebody's lifting it. */
const rack = (k, bar, y, z) => { bar.position.set(0, y, z); bar.traverse(o => { o.userData.apart = true; }); k.group.add(bar); k.group.userData.bar = bar; };
const MAKE = {
  bench(k) { k.box(0.32, 0.09, 1.25, pad(), 0, 0.41, 0.18, 0.04); for (const z of [-0.3, 0.65]) { k.box(0.06, 0.4, 0.06, dark(), 0, 0, z, 0.01); k.box(0.5, 0.05, 0.07, dark(), 0, 0, z, 0.01); } for (const s of [-1, 1]) { k.box(0.07, 1.12, 0.07, dark(), s * 0.56, 0, -0.5, 0.01); k.box(0.07, 0.05, 0.6, dark(), s * 0.56, 0, -0.4, 0.01); k.box(0.05, 0.05, 0.14, plain(RED, 0.4), s * 0.56, 0.98, -0.44, 0.01); } rack(k, barbell(), 1.05, -0.43); },
  dumbbells(k) { for (const [y, z] of [[0.42, 0.06], [0.8, -0.08]]) { k.box(1.7, 0.04, 0.24, dark(), 0, y, z - 0.7, 0.01, 0.2); for (let i = 0; i < 6; ++i) { const one = dumbbell(); one.rotation.y = PI / 2; one.position.set(-0.7 + i * 0.28, y + 0.11, z - 0.69); k.group.add(one); } } for (const s of [-1, 1]) k.box(0.05, 0.95, 0.4, dark(), s * 0.87, 0, -0.72, 0.01); k.box(1.3, 0.02, 1.0, plain('#1d1f24', 0.95), 0, 0, 0.1, 0.008); },
  squats(k) { k.box(1.9, 0.03, 1.5, plain('#1d1f24', 0.95), 0, 0, 0.1, 0.01); for (const s of [-1, 1]) for (const z of [-0.62, 0.0]) k.box(0.08, 2.25, 0.08, dark(), s * 0.62, 0, z - 0.1, 0.01); for (const z of [-0.72, -0.1]) k.box(1.32, 0.08, 0.08, dark(), 0, 2.2, z, 0.01); for (const s of [-1, 1]) { k.box(0.08, 0.08, 0.7, dark(), s * 0.62, 2.2, -0.41, 0.01); k.box(0.05, 0.05, 0.16, plain(RED, 0.4), s * 0.62, 1.42, 0.0, 0.01); } rack(k, barbell(2.0, 2), 1.49, 0.02); },
  treadmill(k) { k.box(0.78, 0.16, 1.7, dark(), 0, 0, 0.05, 0.05); k.box(0.54, 0.012, 1.55, plain('#26282e', 0.95), 0, 0.165, 0.06, 0); for (const s of [-1, 1]) { k.rod([s * 0.36, 0.14, 0.75], [s * 0.36, 1.18, 0.92], 0.03, chrome()); k.rod([s * 0.36, 1.0, 0.9], [s * 0.36, 0.94, 0.42], 0.022, chrome()); } k.box(0.8, 0.34, 0.06, dark(), 0, 1.12, 0.95, 0.03, -0.35); k.face(0.5, 0.2, screen(), 0, 1.31, 0.9, -0.35, PI, 0); k.box(0.7, 0.01, 0.01, glow(RED, 4), 0, 0.09, 0.91, 0); },
  bike(k) { k.box(0.5, 0.06, 0.09, dark(), 0, 0, -0.42, 0.02); k.box(0.5, 0.06, 0.09, dark(), 0, 0, 0.6, 0.02); k.rod([0, 0.05, -0.4], [0, 0.42, 0.1], 0.035, dark()); k.rod([0, 0.05, 0.58], [0, 0.42, 0.1], 0.035, dark()); k.rod([0, 0.4, 0.1], [0, 0.9, -0.16], 0.03, chrome()); k.box(0.22, 0.07, 0.28, pad(), 0, 0.89, -0.17, 0.03); k.rod([0, 0.42, 0.12], [0, 1.08, 0.5], 0.03, dark()); k.rod([-0.24, 1.12, 0.46], [0.24, 1.12, 0.46], 0.018, chrome()); k.add(new THREE.CylinderGeometry(0.25, 0.25, 0.05, 36), plain('#2a2c33', 0.3, 0.7), 0, 0.34, 0.45, 0, 0, PI / 2); k.add(new THREE.TorusGeometry(0.25, 0.012, 8, 40), glow(RED, 3), 0, 0.34, 0.45, 0, PI / 2, 0); k.add(new THREE.CylinderGeometry(0.1, 0.1, 0.03, 28), chrome(), 0.03, 0.38, 0.1, 0, 0, PI / 2); k.rod([-0.16, 0.38, 0.1], [0.16, 0.38, 0.1], 0.016, chrome()); for (const s of [-1, 1]) k.box(0.1, 0.025, 0.09, dark(), s * 0.14, 0.33, 0.1, 0.01); k.face(0.24, 0.14, screen(), 0, 1.22, 0.52, -0.3, PI, 0); } };
const FOOT = { bench: [0.75, 1.5, 1.1], dumbbells: [1.8, 0.45, 1], squats: [1.4, 0.9, 2.3], treadmill: [0.85, 1.8, 1.4], bike: [0.55, 1.1, 1.2] }, NAMES = { bench: 'Bench press', dumbbells: 'Dumbbells', squats: 'Squats', treadmill: 'Treadmill', bike: 'Exercise bike' };
let shown;
function screen() { if (!shown) { shown = new THREE.MeshStandardMaterial({ color: '#000', emissive: '#fff', emissiveIntensity: 0.9, roughness: 0.3, emissiveMap: picture('gym screen', 256, 128, (g, w, h) => { g.fillStyle = '#0d1116'; g.fillRect(0, 0, w, h); g.strokeStyle = RED; g.lineWidth = 5; g.beginPath(); for (let x = 0; x <= w; x += 4) g.lineTo(x, 76 - 30 * Math.max(0, Math.sin(x / 13)) * Math.sin(x / w * PI)); g.stroke(); g.fillStyle = '#e8eef2'; g.font = '600 24px Inter, system-ui'; g.fillText('SOUL', 12, 30); }) }); shown.userData.metres = 1; } return shown; }
/** One machine, and the spot to use it from. */
function station(room, id, x, z, r) {
  const [w, d, h] = FOOT[id], off = id === 'dumbbells' ? -0.72 : id === 'squats' ? -0.4 : 0, s = Math.sin(r), c = Math.cos(r), kit = stand(room, id, '', x, z, r, w, d, h, MAKE[id], false);
  const { bar } = kit.group.userData; if (bar) room.moving.push((t, level, dt, people) => { bar.visible = ![...people?.values() ?? []].some(p => p.avatar.heldFor === id && Math.hypot(p.x - x, p.z - z) < 0.6); });
  const turned = Math.abs(s) > 0.7, hw = (turned ? d : w) / 2, hd = (turned ? w : d) / 2, cx = x + off * s, cz = z + off * c; room.walls.push([cx - hw, cz - hd, cx + hw, cz + hd]);
  const side = id === 'dumbbells' || id === 'squats' ? [0, 1.0] : [w / 2 + 0.42, 0];
  room.doors.push({ x: x + side[0] * c + side[1] * s, z: z - side[0] * s + side[1] * c, station: id, words: NAMES[id], colour: ICE, reach: 0.75, at: { x, z, a: r } });
  return kit;
}

export function buildGym() {
  const room = new Room('gym'), w = 9, d = 7, h = 4.2, k = room.fixed;
  shell(room, w, d, h, 'brickWall', 'concreteFloor', { gaps: [['front', -6.5, 6.5, 0.7, 3.5]], over: 'walnutFloor', tint: '#a39b98', overTint: '#625952' });
  cityWindow(room, -6.5, 6.5, 0.7, 3.5, -d, 'overcast', 1.1);
  k.box(13.4, 0.016, 0.05, plain(RED, 0.6), 0, 0, -2.06, 0);
  for (const x of [-5, -2.5, 0]) station(room, 'treadmill', x, -4.4, PI);
  for (const x of [3.0, 5.8]) station(room, 'bike', x, -4.4, PI);
  for (const x of [-5.4, -2.6]) station(room, 'bench', x, 1.0, 0);
  for (const x of [0.6, 3.6]) station(room, 'squats', x, 0.6, 0);
  station(room, 'dumbbells', -5.6, 5.3, PI); station(room, 'dumbbells', -2.4, 5.3, PI);
  // A mirror along one side, as gyms have, and the words over it.
  k.box(0.03, 2.2, 7.4, plain('#b9c6cf', 0.04, 1), -w + 0.03, 0.4, 0.4, 0.004); for (const y of [0.38, 2.62]) k.box(0.05, 0.02, 7.4, glow(RED, 3), -w + 0.04, y, 0.4, 0);
  rows(room, [['neon', w - 0.05, -1.6, -PI / 2, { t: 'one more rep', c: RED }], ['plant', 8.3, -6.2], ['plant', -8.3, -6.2], ['coffee', 8.5, 1.4, -PI / 2], ['poster', w - 0.05, 3.2, -PI / 2, { t: 'WARM UP', accent: ICE }]], RED);
  for (const x of [-5, 0, 5]) for (const z of [-4.2, 1.2]) { k.box(2.6, 0.05, 0.12, dark(), x, h - 0.5, z, 0.01); k.box(2.5, 0.012, 0.09, glow('#fff1e0', 7), x, h - 0.512, z, 0); }
  room.spot(WARM, 90, -3, h - 0.3, 3, -3, 0.8, 1.15, true); room.spot(WARM, 90, 3.4, h - 0.3, 3, 2.6, 0.4, 1.15, true); room.light('#cfe0ec', 26, 0, 2.6, -5.6, 12); room.light(RED, 12, -7.8, 2.6, 0.4, 7); room.light(WARM, 14, 0, 3.2, 5, 9);
  room.doors.push(door(room, w - 0.001, 5.2, -PI / 2, 'club', 'Soul Club', RED), door(room, 3.4, d - 0.001, PI, 'court', 'Soul Court', ICE), door(room, 0.4, d - 0.001, PI, 'dojo', 'Training Room', RED));
  dressGym(room); room.mood = { ambient: 0.3, sky: '#dcd6cf', exposure: 1.06 }; room.spawn = { x: 6.4, z: 4.4, a: PI * 1.15 }; room.settle();
  return room;
}

/** The lines, on a canvas where one metre is `s` and 0,0 is the middle of the court. Used by the floor and by the plan. */
export function drawLines(g, s, { fill = true, line = '#f2f5f7' } = {}) {
  const { half, side, hoopX, arc, corner } = COURT, box = (x, z, w, d) => g.strokeRect(x * s, z * s, w * s, d * s);
  g.lineWidth = Math.max(1, 0.05 * s); g.strokeStyle = line; g.lineCap = 'butt';
  for (const m of [-1, 1]) {
    if (fill) { g.fillStyle = 'rgba(176,38,54,.86)'; g.fillRect(m > 0 ? (half - 5.8) * s : -half * s, -2.45 * s, 5.8 * s, 4.9 * s); }
    box(m > 0 ? half - 5.8 : -half, -2.45, 5.8, 4.9);
    g.beginPath(); g.arc(m * (half - 5.8) * s, 0, 1.8 * s, 0, PI * 2); g.stroke();
    // The arc and its two straight ends.
    const a = Math.asin(corner / arc), x = hoopX - Math.cos(a) * arc;
    g.beginPath(); g.moveTo(m * half * s, -corner * s); g.lineTo(m * x * s, -corner * s);
    for (let i = 0; i <= 48; ++i) { const t = -a + 2 * a * i / 48; g.lineTo(m * (hoopX - Math.cos(t) * arc) * s, Math.sin(t) * arc * s); }
    g.lineTo(m * half * s, corner * s); g.stroke();
    g.beginPath(); g.arc(m * hoopX * s, 0, 1.25 * s, m > 0 ? PI / 2 : -PI / 2, m > 0 ? PI * 1.5 : PI / 2); g.stroke();
    g.lineWidth = Math.max(1.5, 0.07 * s); g.strokeStyle = '#ff7a55'; g.beginPath(); g.arc(m * hoopX * s, 0, 0.23 * s, 0, PI * 2); g.stroke(); g.lineWidth = Math.max(1, 0.05 * s); g.strokeStyle = line;
  }
  box(-half, -side, half * 2, side * 2); g.beginPath(); g.moveTo(0, -side * s); g.lineTo(0, side * s); g.stroke(); g.beginPath(); g.arc(0, 0, 1.8 * s, 0, PI * 2); if (fill) { g.fillStyle = 'rgba(176,38,54,.86)'; g.fill(); } g.stroke();
}
function hoop(room, m) {
  const k = room.fixed, x = m * COURT.hoopX, back = m * (COURT.hoopX + 0.38), y = COURT.hoopY;
  k.box(0.03, 1.05, 1.8, plain('#dfe9ef', 0.05, 0, { transparent: true, opacity: 0.32 }), back, 2.9, 0, 0.004);
  for (const [dy, dz, hh, dd] of [[0, 0, 0.05, 1.8], [1.0, 0, 0.05, 1.8], [0, 0.88, 1.05, 0.05], [0, -0.88, 1.05, 0.05]]) k.box(0.045, hh, dd, plain('#c3c9ce', 0.5), back, 2.9 + dy, dz, 0.006);
  for (const [dy, dz, hh, dd] of [[0.2, 0, 0.04, 0.6], [0.62, 0, 0.04, 0.6], [0.2, 0.29, 0.45, 0.04], [0.2, -0.29, 0.45, 0.04]]) k.box(0.05, hh, dd, plain(RED, 0.4), back - m * 0.004, 2.9 + dy, dz, 0.004);
  // The rim hangs from the board on a hinge, so it gives when somebody pulls on it.
  const rim = new THREE.Group(), iron = plain('#ff5a3c', 0.35, 0.4), ring_ = new THREE.Mesh(new THREE.TorusGeometry(0.235, 0.011, 10, 40), iron), arm = new THREE.Mesh(new THREE.BoxGeometry(0.16, 0.03, 0.16), iron); rim.position.set(m * (COURT.hoopX + 0.37), y, 0); ring_.rotation.x = PI / 2; ring_.position.x = -m * 0.37; arm.position.set(-m * 0.07, -0.02, 0); ring_.castShadow = true; for (const o of [ring_, arm]) { o.userData.apart = true; rim.add(o); } room.group.add(rim);
  k.rod([back + m * 0.03, 3.3, 0], [m * 14.7, 3.0, 0], 0.07, dark()); k.rod([back + m * 0.03, 3.0, 0], [m * 14.7, 2.4, 0], 0.045, dark()); k.box(0.26, 3.1, 0.26, dark(), m * 14.8, 0, 0, 0.03); k.box(0.4, 1.7, 0.46, plain(RED, 0.7), m * 14.72, 0.1, 0, 0.08); k.box(1.0, 0.3, 1.2, dark(), m * 15.3, 0, 0, 0.04);
  room.walls.push([Math.min(m * 14.4, m * 15.8), -0.6, Math.max(m * 14.4, m * 15.8), 0.6]);
  // The net swings when something goes through it.
  const points = [], ring = (r, dy, n, turn) => Array.from({ length: n }, (_, i) => new THREE.Vector3(Math.cos((i + turn) / n * PI * 2) * r, dy, Math.sin((i + turn) / n * PI * 2) * r)), levels = [ring(0.23, 0, 12, 0), ring(0.2, -0.14, 12, 0.5), ring(0.16, -0.28, 12, 0), ring(0.14, -0.42, 12, 0.5)];
  for (let l = 0; l < 3; ++l) for (let i = 0; i < 12; ++i) points.push(levels[l][i], levels[l + 1][i], levels[l][i], levels[l + 1][(i + (l % 2 ? 1 : 11)) % 12]);
  const net = new THREE.LineSegments(new THREE.BufferGeometry().setFromPoints(points), new THREE.LineBasicMaterial({ color: '#f4f6f8' })); net.position.set(-m * 0.37, 0, 0); rim.add(net); (room.nets ??= {})[m] = { net, hit: 0, push: 0, held: 0, bend: 0, speed: 0 };
  room.moving.push((t, level, dt = 0.03) => { const one = room.nets[m], pull = performance.now() - one.held < 80 ? 0.13 : 0; if (one.push) { one.speed += one.push * 5; one.push = 0; } for (let i = 0; i < 4; ++i) { const h = Math.min(0.05, dt) / 4; one.speed += ((pull - one.bend) * 900 - one.speed * 9) * h; one.bend += one.speed * h; } one.bend = Math.max(-0.12, Math.min(0.3, one.bend)); rim.rotation.z = m * one.bend; one.hit = Math.max(0, one.hit - dt * 1.6); net.scale.set(1 + Math.sin(one.hit * 22) * 0.16 * one.hit, 1 + Math.sin(one.hit * 17) * 0.3 * one.hit, 1 + Math.sin(one.hit * 22) * 0.16 * one.hit); });
}
export function buildCourt() {
  const room = new Room('court'), w = 17, d = 11, h = 8, k = room.fixed;
  shell(room, w, d, h, 'plasterWall', 'oakFloor', { gaps: [['front', -12, 12, 3.4, 6.8]], over: 'oakWall', tint: '#cbbfb2', overTint: '#8d7560' });
  cityWindow(room, -12, 12, 3.4, 6.8, -d, 'overcast', 1.15);
  const floor = new THREE.MeshStandardMaterial({ map: picture('court lines', 2048, 1152, (g, W, H) => { const s = W / 30; g.translate(W / 2, H / 2); g.fillStyle = 'rgba(28,33,39,.9)'; g.fillRect(-15 * s, -8.44 * s, 30 * s, 16.9 * s); g.globalCompositeOperation = 'destination-out'; g.fillStyle = 'rgba(0,0,0,.86)'; g.fillRect(-14 * s, -7.5 * s, 28 * s, 15 * s); g.globalCompositeOperation = 'source-over'; drawLines(g, s); drawMark(g, 'wave', 0, 0, 2.3 * s, '#fff'); }), transparent: true, roughness: 0.42, depthWrite: false, polygonOffset: true, polygonOffsetFactor: -2 }); floor.userData = { clear: true, metres: 1 };
  const lines = new THREE.Mesh(new THREE.PlaneGeometry(30, 16.875), floor); lines.rotation.x = -PI / 2; lines.position.y = 0.004; lines.receiveShadow = true; lines.renderOrder = 1; lines.userData.apart = true; room.group.add(lines);
  hoop(room, 1); hoop(room, -1);
  // Three steps of seats along one side.
  for (let i = 0; i < 3; ++i) { const z = 9.1 + i * 0.68, y = 0.36 * (i + 1); k.box(20, y, 0.68, surface('oak', '#c4a482'), 0, 0, z, 0.02); k.box(20, 0.012, 0.012, glow(RED, 2.4), 0, y - 0.05, z - 0.345, 0); for (let x = -9; x <= 9; x += 1.5) room.seats.push({ x, y: y + 0.02, z, a: PI, tier: true }); }
  room.walls.push([-10, 8.75, 10, 10.8]); room.items.push({ item: { k: 'seats', name: 'Seats' }, group: { position: { x: 0, z: 9.8 }, rotation: { y: 0 } }, info: { w: 20, d: 2.0, h: 1.1 }, box: [-10, 8.75, 10, 10.8] });
  // The board: a meter bridge with the score on it.
  const canvas = document.createElement('canvas'); canvas.width = 1024; canvas.height = 256; const map = new THREE.CanvasTexture(canvas); map.colorSpace = THREE.SRGBColorSpace;
  const face = new THREE.Mesh(new THREE.PlaneGeometry(5.2, 1.3), new THREE.MeshStandardMaterial({ color: '#000', emissive: '#fff', emissiveMap: map, emissiveIntensity: 1.1, roughness: 0.4 })); face.position.set(0, 2.35, -d + 0.12); face.userData.apart = true; room.group.add(face); k.box(5.5, 1.55, 0.1, dark(), 0, 1.58, -d + 0.05, 0.03);
  let last = ''; room.board = (a = '', b = '', mid = 'SOUL COURT', ca = RED, cb = ICE) => { const now = [a, b, mid, ca, cb].join('|'); if (now === last) return; last = now; const g = canvas.getContext('2d'); g.fillStyle = '#0b0e12'; g.fillRect(0, 0, 1024, 256); g.textAlign = 'center'; g.textBaseline = 'middle'; g.font = '700 190px Inter, system-ui'; g.fillStyle = ca; g.fillText(a, 150, 138); g.fillStyle = cb; g.fillText(b, 874, 138); g.fillStyle = '#f2f5f7'; g.font = `600 ${mid.length > 6 ? 72 : 130}px Inter, system-ui`; g.fillText(mid, 512, 134); map.needsUpdate = true; }; room.board();
  const own = room.dispose.bind(room); room.dispose = () => { map.dispose(); face.material.dispose(); own(); };
  for (const x of [-10, -3.4, 3.4, 10]) { k.box(0.5, 0.14, 3.2, dark(), x, h - 0.6, 0, 0.03); k.box(0.42, 0.012, 3.0, glow('#fff4e6', 7), x, h - 0.612, 0, 0); }
  rows(room, [['neon', -w + 0.05, 5.2, PI / 2, { t: 'run it back', c: RED }], ['plant', -16.3, 10.3], ['plant', 16.3, 10.3]], RED);
  room.spot('#fff0dc', 170, 7.5, h - 0.4, 2.4, 8, 0, 1.15, true); room.spot('#fff0dc', 170, -7.5, h - 0.4, 2.4, -8, 0, 1.15, true); room.light('#dfe9f0', 26, 0, 6.2, -4, 24); room.light('#ffe2c4', 18, 12, 5.6, 4, 18); room.light('#ffe2c4', 18, -12, 5.6, 4, 18);
  for (const l of room.lights) if (l.isSpotLight) l.distance = 24;
  room.doors.push(door(room, w - 0.001, 7.6, -PI / 2, 'club', 'Soul Club', RED), door(room, w - 0.001, -8.6, -PI / 2, 'gym', 'Soul Gym', ICE));
  room.plan = (g, X, Y, s) => { g.save(); g.translate(X(0), Y(0)); drawLines(g, s, { line: 'rgba(242,245,247,.8)' }); g.restore(); };
  dressCourt(room); room.mood = { ambient: 0.28, sky: '#d9d4cc', exposure: 0.92 }; room.spawn = { x: 13.5, z: 8.6, a: PI * 1.3 }; room.settle();
  return room;
}
