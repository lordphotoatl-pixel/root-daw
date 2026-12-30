// The training room: a mat to fight on, heavy bags on their chains, padded walls and a long window. What's taught here is up to the server.
import { dressDojo } from '../world/look/rooms.js';
import * as THREE from 'three';
import { Room, shell, door, rows, cityWindow } from '../world/rooms.js';
import { surface, plain, glow, canvasTexture } from '../world/textures.js';
import { RING } from '../../server/fights/rules.mjs';

const RED = '#d93848', ICE = '#a9c4d6', WARM = '#ffd9b0', { PI, sin } = Math;
const dark = () => plain('#17181c', 0.5, 0.35), chrome = () => plain('#c9ccd2', 0.2, 1), pad = c => plain(c, 0.5);
/** Something people walk round, named on the plan. */
const solid = (room, name, x, z, w, d, h) => { const box = [x - w / 2, z - d / 2, x + w / 2, z + d / 2]; room.walls.push(box); room.items.push({ item: { k: 'dojo', name }, group: { position: { x, z }, rotation: { y: 0 } }, info: { w, d, h }, box }); };

/** The mat's lines, for the floor and for the plan. `s` is pixels to a metre and 0, 0 the middle of the ring. */
function matLines(g, s, line = '#dfe5ea') {
  g.save(); g.scale(s, s); g.strokeStyle = RED; g.lineWidth = 0.16; g.strokeRect(-RING.x - 0.12, -RING.z - 0.12, RING.x * 2 + 0.24, RING.z * 2 + 0.24);
  g.strokeStyle = line; g.lineWidth = 0.045; g.beginPath(); g.arc(0, 0, 1.0, 0, PI * 2); g.stroke(); for (const m of [-1, 1]) { g.beginPath(); g.moveTo(m * 1.5, -0.4); g.lineTo(m * 1.5, 0.4); g.stroke(); } g.restore();
}
/** A heavy bag on its chains. It swings a little, always. */
function bag(room, x, z, h, colour, i) {
  const swing = new THREE.Group(), k = room.fixed, own = k.group, top = h - 0.32; swing.position.set(x, top, z); swing.userData.apart = true; k.group = swing;
  k.tube(0.19, 1.15, pad(colour), 0, -1.75, 0, 0.19, 28); for (const y of [-1.75, -0.62]) k.tube(0.196, 0.05, dark(), 0, y, 0, 0.196, 28); k.tube(0.194, 0.12, plain('#e4e8eb', 0.7), 0, -1.24, 0, 0.194, 28);
  for (let n = 0; n < 4; ++n) { const a = n * PI / 2 + 0.4; k.rod([sin(a) * 0.17, -0.58, Math.cos(a) * 0.17], [0, -0.14, 0], 0.008, chrome(), 6); } k.rod([0, -0.14, 0], [0, 0, 0], 0.014, chrome(), 8); k.group = own; room.group.add(swing);
  k.box(0.5, 0.06, 0.5, dark(), x, h - 0.32, z, 0.01); k.rod([x, h - 0.3, z], [x, h, z], 0.03, dark(), 10); solid(room, 'Heavy bag', x, z, 0.5, 0.5, 2); room.moving.push(t => { swing.rotation.set(sin(t * 1.5 + i * 2) * 0.018, sin(t * 0.4 + i) * 0.1, sin(t * 1.3 + i) * 0.022); });
}

export function buildDojo() {
  const room = new Room('dojo'), w = 10, d = 5.2, h = 4.2, k = room.fixed; shell(room, w, d, h, 'plasterWall', 'oakFloor', { gaps: [['front', -5.2, 5.2, 1.5, 3.4]], over: 'oakWall', tint: '#c9bdae', overTint: '#8a7058' }); cityWindow(room, -5.2, 5.2, 1.5, 3.4, -d, 'overcast', 1.1);
  // The mat, with its lines printed on it.
  k.box(RING.x * 2 + 1.0, 0.02, RING.z * 2 + 1.0, plain('#2a2e34', 0.92), 0, -0.012, RING.at, 0.004);
  const wide = RING.x * 2 + 0.8, deep = RING.z * 2 + 0.8, printed = canvasTexture(1536, Math.round(1536 * deep / wide), (g, W, H) => { g.translate(W / 2, H / 2); matLines(g, W / wide); });
  const lines = new THREE.MeshStandardMaterial({ map: printed, transparent: true, depthWrite: false, roughness: 0.85, polygonOffset: true, polygonOffsetFactor: -2 }); lines.userData = { clear: true, metres: 1 }; const mat = new THREE.Mesh(new THREE.PlaneGeometry(wide, deep), lines); mat.rotation.x = -PI / 2; mat.position.set(0, 0.0095, RING.at); mat.receiveShadow = true; mat.userData.apart = true; room.group.add(mat);
  // Pads along the wall behind it, one red in every four, and a light over them.
  for (let i = 0; i < 12; ++i) k.box(0.84, 1.24, 0.09, pad(i % 4 === 1 ? '#a12f3c' : '#434a53'), -4.73 + i * 0.86, 0.12, -d + 0.06, 0.03);
  k.box(10.4, 0.02, 0.03, glow(RED, 3), 0, 1.4, -d + 0.05, 0);
  // Bags at both ends, out of the way of the mat and of whoever watches it.
  bag(room, -7.6, -3.1, h, '#a12f3c', 0); bag(room, -7.6, -0.9, h, '#434a53', 1); bag(room, 7.6, -3.1, h, '#434a53', 2); bag(room, 7.6, -0.9, h, '#a12f3c', 3);
  // A mirror, a bench with gloves on it, and what else a gym collects.
  k.box(0.03, 2.2, 5.0, plain('#b9c6cf', 0.04, 1), -w + 0.03, 0.4, -1.6, 0.004); for (const y of [0.38, 2.62]) k.box(0.05, 0.02, 5.0, glow(RED, 3), -w + 0.04, y, -1.6, 0);
  k.box(2.6, 0.07, 0.42, surface('oak'), -7.9, 0.42, 4.75, 0.02); for (const x of [-9.0, -6.8]) k.box(0.07, 0.42, 0.36, dark(), x, 0, 4.75, 0.01); solid(room, 'Bench', -7.9, 4.75, 2.6, 0.45, 0.5);
  for (const [x, c] of [[-8.6, '#a12f3c'], [-8.3, '#a12f3c'], [-7.4, '#434a53'], [-7.1, '#434a53']]) { const one = k.add(new THREE.SphereGeometry(0.11, 20, 16), pad(c), x, 0.59, 4.75); one.scale.set(0.9, 0.85, 1.2); k.tube(0.06, 0.09, pad(c), x, 0.53, 4.9, 0.07, 16); }
  rows(room, [['neon', w - 0.05, -2.0, -PI / 2, { t: 'learn it', c: RED }], ['plant', 9.2, -4.4], ['plant', -9.2, 3.4], ['poster', -2.6, d - 0.04, PI, { t: 'THREE STYLES', accent: ICE }], ['poster', -4.0, d - 0.04, PI, { t: 'KEEP YOUR HANDS UP' }]], RED);
  for (const x of [-4.2, 0, 4.2]) for (const z of [-2.6, 1.4]) { k.box(2.6, 0.05, 0.12, dark(), x, h - 0.5, z, 0.01); k.box(2.5, 0.012, 0.09, glow('#fff1e0', 7), x, h - 0.512, z, 0); }
  room.spot(WARM, 120, 1.6, h - 0.2, 2.4, 0, -0.9, 1.15, true); room.spot(WARM, 60, -7, h - 0.3, 1.6, -7.6, -2, 1.0); room.spot(WARM, 60, 7, h - 0.3, 1.6, 7.6, -2, 1.0); room.light('#cfe0ec', 26, 0, 2.6, -3.9, 12); room.light(RED, 4, -7.6, 2.8, 1.2, 6); room.light(WARM, 14, 3, 3.1, 3.6, 9);
  room.doors.push(door(room, 5.2, d - 0.001, PI, 'alley', 'Back Alley', RED), door(room, w - 0.001, 3.2, -PI / 2, 'gym', 'Soul Gym', ICE));
  room.plan = (g, X, Y, s) => { g.save(); g.translate(X(0), Y(RING.at)); matLines(g, s, 'rgba(242,245,247,.75)'); g.restore(); };
  dressDojo(room); room.mood = { ambient: 0.3, sky: '#ddd3c6', exposure: 1.06 }; room.spawn = { x: 5.6, z: 3.0, a: PI * 1.2 };
  const own = room.dispose.bind(room); room.dispose = () => { lines.map.dispose(); lines.dispose(); own(); }; room.settle(); return room;
}
