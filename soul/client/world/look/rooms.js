// How each room that belongs to everyone is made comfortable. Tables, seats, instruments and games stay where rooms.js puts them.
import * as THREE from 'three';
import { cityWindow, Room, rows } from '../rooms.js';
import { plain, surface } from '../textures.js';
import { at, beams, panelling, curtain, sconce, pendant, dome, strings, fireplace, cushion, pouf, carpet, framed, crate, games, free, steels, truss, duct, cans, bell, banner, lockers, kitShelf, workbench, shutter, rubber, cage, spare } from './decor.js';
import { painting } from './gallery.js';

const { PI } = Math, WINE = '#7d2430', RUST = '#a8553a', CREAM = '#cbb698', INK = '#34424c';
/** A window in the left or the right wall, onto the city. */
function sideWindow(room, side, from, to, low, high, light, strength) { const one = new Room('window'); cityWindow(one, side < 0 ? -to : from, side < 0 ? -from : to, low, high, 0, light, strength); one.group.rotation.y = -side * PI / 2; one.group.position.x = side * room.size.w; room.group.add(one.group); }
/** Cushions at the ends of a couch and a blanket over its back. */
const soften = spare(function (room, x, z, turn, [a, b], blanket) {
  at(room, x, z, turn, k => { cushion(k, -0.9, 0.64, -0.08, a, { size: 0.4, rx: -0.34, ry: 0.5 }); cushion(k, 0.92, 0.63, -0.06, b, { size: 0.38, rx: -0.34, ry: -0.55, rz: 0.1 });
    if (blanket) { const g = new THREE.PlaneGeometry(0.62, 1, 14, 28), p = g.attributes.position; for (let i = 0; i < p.count; ++i) { const v = p.getY(i) + 0.5, u = p.getX(i), s = v * 1.12, fold = Math.sin(u * 21 + v * 2) * 0.006; let y, back; if (s < 0.44) { y = 0.36 + s; back = -0.515; } else if (s < 0.68) { const t = (s - 0.44) / 0.24 * PI; y = 0.8 + Math.sin(t) * 0.07; back = -0.43 - Math.cos(t) * 0.085; } else { const t = (s - 0.68) / 0.44; y = 0.8 - t * 0.27; back = -0.345 + t * 0.09; } p.setXYZ(i, u, y + fold, back + (s < 0.44 ? -fold : fold)); } g.computeVertexNormals(); const m = surface('knit', blanket).clone(); m.side = THREE.DoubleSide; k.add(g, m, 0.32, 0, 0); } });
});

export function dressBeats(room) {
  const { w, d, h } = room.size; beams(room, { step: 2.3 }); panelling(room, 1.0, 'oak', { front: [true] }, '#9a7355');
  sideWindow(room, -1, -5.5, -2.95, 1.0, 2.55, 'night', 0.9); for (const z of [-5.78, -2.72]) curtain(room, -w, z, PI / 2, 0.62, 2.85, WINE, { rod: 0.4 }); for (const x of [-w + 0.55, w - 0.55]) curtain(room, x, -d, 0, 0.9, 2.95, WINE);
  carpet(room, 0, 1.9, 6.6, 4.5); fireplace(room, w, 3.75, -PI / 2); pendant(room, 0, 1.75, { y: 2.32, wide: 0.55 });
  rows(room, [['lamp', -1.62, 4.35], ['lamp', 1.62, 4.35], ['lamp', -7.4, 2.75]], '#e0303f');
  for (const x of [-3.72, 0.0, 3.72]) sconce(room, x, -d, 0, { y: x ? 1.72 : 1.45, power: 2.2 }); for (const [x, turn, z] of [[-w, PI / 2, -0.25], [w, -PI / 2, -3.6], [w, -PI / 2, 2.4]]) sconce(room, x, z, turn); for (const x of [-1.85, 1.85, 4.6]) sconce(room, x, d, PI);
  strings(room, [[-w + 0.1, h - 0.28, -d + 0.35], [-4.6, h - 0.25, -d + 0.9], [-1.5, h - 0.25, -d + 0.35], [1.5, h - 0.25, -d + 0.9], [4.6, h - 0.25, -d + 0.35], [w - 0.1, h - 0.28, -d + 0.9]]);
  soften(room, 0, 4.0, PI, [RUST, CREAM], CREAM); pouf(room, 1.55, 3.0, '#8c4a34'); pouf(room, 6.5, 2.3, '#c2ad8c', 0.28); crate(room, -7.65, 0.02, PI / 2, 5); crate(room, 7.7, 2.45, -PI / 2, 9);
  framed(room, -w, 4.4, PI / 2, ['gold', '#b0343f', '#2c5a6b']); room.walls.push([-w, 2.9, -7.25, 5.8]); rows(room, [['plant', -7.45, -2.15], ['plant', -7.5, 5.95]], WINE); free(room, -4.6, 2.2, 4.0, 8); free(room, 5.4, 2.2, -1.5, 7); free(room, -5.4, 2.2, -0.6, 6);
  painting(room, 'starry-root', -w, 1.25, PI / 2, { wide: 1.6, y: 2.08 });
}

export function dressArcade(room) {
  const { w, d, h } = room.size; beams(room, { step: 2.8, size: [0.2, 0.24] }); panelling(room, 1.05, 'oak', { front: [[-3.3, 3.3]] }, '#9a7355');
  for (const s of [-1, 1]) { curtain(room, s * 3.72, -d, 0, 0.72, 3.15, WINE); curtain(room, s * (w - 0.55), -d, 0, 0.9, 3.15, WINE); }
  dome(room, -4.4, 0.6, { colour: '#6b1a26' }); dome(room, 4.4, 0.4, { colour: '#6b1a26' }); dome(room, 0, -3.0, { colour: '#1f3a30' }); for (const x of [-9.7, 9.7]) for (const z of [-2.7, 2.7]) dome(room, x, z, { colour: x < 0 ? '#7a4a1e' : '#1f3a30', wide: 0.36, power: 7 });
  carpet(room, -1.6, 4.35, 5.6, 2.5, { ground: '#5d2a22', dark: '#201a18' }); for (const x of [-9.7, 9.7]) carpet(room, x, 0, 3.3, 8.2, { ground: x < 0 ? '#6d1f28' : '#4a2c22' });
  fireplace(room, w, 0, -PI / 2); for (const x of [-1, 1]) for (const z of [-4.4, -1.7, 1.7, 4.4]) sconce(room, x * w, z, -x * PI / 2); for (const x of [-6.2, -5.0, 1.9, 6.6, 9.6]) sconce(room, x, d, PI); for (const x of [-5.7, 5.9]) sconce(room, x, -d, 0, { y: 2.3 });
  const up = h - 0.27; strings(room, [[-w + 0.1, up, -3.2], [-7, up, 1.8], [-2.8, up, -1.2], [2.8, up, 2.2], [7, up, -1.2], [w - 0.1, up, 3.2]], { sag: 0.34, power: 2 }); strings(room, [[-w + 0.1, up, 4.6], [-7, up, 3.2], [-2.8, up, 5.4], [2.8, up, 4.2], [7, up, 5.4]], { sag: 0.34, power: 2 });
  games(room, 3.15, d, PI, 1.7); soften(room, -3.4, 5.6, PI, [RUST, CREAM], CREAM); soften(room, 0.2, 5.6, PI, [CREAM, WINE], '#8c5a3c'); rows(room, [['lamp', 1.62, 5.7], ['plant', 10.9, -5.9], ['plant', -10.9, -5.9]], WINE); pouf(room, -0.35, 4.25, '#8c4a34'); pouf(room, -2.95, 4.3, '#c2ad8c');
  room.walls.push([-2.2, 4.8, -1.0, d]); framed(room, -8.9, -d, 0, ['#b0343f', 'gold', '#2c5a6b', '#c79a4a'], { y: 1.8 }); framed(room, -w, 3.05, PI / 2, ['gold', '#7d2331'], { y: 2.45 });
  painting(room, 'jatte-stash', -1.6, d, PI, { wide: 2.0, y: 2.12, frame: 0.14 });
}

const danceFloor = spare(room => { const k = room.fixed; k.box(7.4, 0.008, 5.2, surface('herringboneFloor', '#b3a595'), 0, 0, 0.9, 0); for (const s of [-1, 1]) { k.box(7.5, 0.01, 0.05, plain('#b08d4a', 0.32, 0.9), 0, 0, 0.9 + s * 2.62, 0); k.box(0.05, 0.01, 5.2, plain('#b08d4a', 0.32, 0.9), s * 3.72, 0, 0.9, 0); } });
export function dressClub(room) {
  const { w, d, h } = room.size, k = room.fixed; steels(room, { step: 3.3 }); duct(room, [-w, 6.1], [w, 6.1], h - 0.62, 0.24, '#3d3f45'); duct(room, [-10.9, -d], [-10.9, 5.86], h - 0.62, 0.17, '#3d3f45');
  // A girder of lamps over the edge of the stage, and velvet at both ends of it.
  truss(room, [-6.4, -4.3], [6.4, -4.3], h - 0.5); for (const x of [-5.6, 5.6]) for (const s of [-0.1, 0.1]) k.rod([x, h - 0.35, -4.3 + s], [x, h, -4.3 + s], 0.012, plain('#15161a', 0.5, 0.45), 8); cans(room, h - 0.64, [[-5.2, -4.3, -2.6, -7, '#ff5a68'], [-3.6, -4.3, -1.4, -7, '#ffd2a0'], [-2, -4.3, -0.6, -7, '#8fc0ea'], [2, -4.3, 0.6, -7, '#8fc0ea'], [3.6, -4.3, 1.4, -7, '#ffd2a0'], [5.2, -4.3, 2.6, -7, '#ff5a68']]);
  for (const x of [-5.22, 5.22]) curtain(room, x, -d, 0, 1.25, 4.05, '#561620'); for (const x of [-7.35, 7.35]) curtain(room, x, d, PI, 0.95, 3.95, '#561620');
  // A dance floor of oak blocks under the rings, and a carpet for each group of seats.
  danceFloor(room);
  carpet(room, -8.6, 2.9, 5.6, 4.3, { ground: '#27323c', dark: '#191a1f', light: '#b99b70' }); carpet(room, 4.9, 5.2, 5.0, 3.3); pendant(room, -8.6, 2.7, { y: 2.85, wide: 0.6, tall: 0.4, power: 22 }); pendant(room, 4.4, 5.2, { y: 2.85, wide: 0.6, tall: 0.4, power: 20 });
  for (const x of [-8.2, -5.95, 6.05, 8.35, 11.2, -11.2]) sconce(room, x, -d, 0, { y: Math.abs(x) < 7 ? 2.0 : 1.85, power: 6 }); for (const z of [3.4, 6.55]) sconce(room, w, z, -PI / 2, { y: 1.9, power: 6 }); for (const z of [-6.6, -2.3, 3.6, 5.6]) sconce(room, -w, z, PI / 2, { y: 1.9, power: 6 }); for (const x of [-11.4, -9.0, 11.4]) sconce(room, x, d, PI, { y: 1.9, power: 6 });
  strings(room, [[-w + 0.1, 4.0, 8.6], [-8, 4.1, 5.4], [-3.6, 4.1, 8.4], [0.4, 4.1, 5.6], [4.6, 4.1, 8.4], [8.6, 4.1, 5.4], [w - 0.1, 4.0, 8.6]], { sag: 0.4, gap: 0.42, power: 2.4 });
  soften(room, -8.6, 5.0, PI, [RUST, CREAM], CREAM); soften(room, -11.4, 2.6, PI / 2, [CREAM, WINE]); soften(room, 4.4, 6.4, PI, [WINE, CREAM], '#8c5a3c'); framed(room, -w, -1.05, PI / 2, ['gold', '#b0343f', 'gold'], { y: 1.75 }); framed(room, -10.2, d, PI, ['#2c5a6b', 'gold'], { y: 1.9 });
  free(room, w - 3.6, 3.0, -1.2, 16, '#ffc487', 9); for (const x of [-9, 0, 9]) free(room, x, 3.7, x ? -4.5 : 6.8, 12, '#ffcfa6', 11);
  painting(room, 'kiss-gloss', -w, 2.4, PI / 2, { wide: 1.3, y: 2.12, frame: 0.14 });
}

export function dressLounge(room) {
  const { w, d, h } = room.size; beams(room, { along: 'x', step: 2.6, wood: 'walnut' }); for (const x of [-4.15, 4.15]) curtain(room, x, -d, 0, 1.3, h - 0.2, '#5c3a26'); for (const x of [-w + 0.5, w - 0.5]) curtain(room, x, -d, 0, 0.9, h - 0.2, '#5c3a26');
  carpet(room, 0, 1.0, 7.0, 4.4, { ground: '#5a2c1e', dark: '#1d1715', light: '#c9a06a' }); fireplace(room, w, -0.55, -PI / 2, { brick: 'brickWall' });
  for (const z of [1.35, 4.3]) sconce(room, -w, z, PI / 2, { power: 5 }); for (const z of [-4.9, 2.4]) sconce(room, w, z, -PI / 2, { power: 5 }); for (const x of [-5.35, 0, 5.3]) sconce(room, x, d, PI, { power: 5 }); for (const x of [-5.35, 5.35]) sconce(room, x, -d, 0, { power: 5 });
  rows(room, [['lamp', -4.6, -5.0], ['lamp', 6.3, -5.2]], WINE); soften(room, 0, 4.7, PI, [RUST, CREAM], CREAM); pouf(room, -2.3, 3.2, '#8c4a34'); pouf(room, 2.4, 3.15, '#c2ad8c', 0.28); crate(room, -6.65, 0.85, PI / 2, 5); crate(room, -6.65, -3.55, PI / 2, 12);
  framed(room, -w, 3.55, PI / 2, ['gold', '#2c5a6b', '#b0343f'], { y: 1.85 }); free(room, -4.6, 2.3, -1.4, 8); free(room, 4.8, 2.3, -2.6, 8); free(room, 0, 2.4, 3.6, 8); free(room, 0, h - 0.9, -3.4, 9);
  painting(room, 'ear-mimic', 1.7, d, PI, { wide: 0.9, y: 2.02 });
}

const LAMP = '#ffe2c0';
export function dressGym(room) {
  const { w, d, h } = room.size; steels(room, { step: 3 }); duct(room, [-w, 3.6], [w, 3.6], h - 0.6, 0.21); rubber(room, 0, -4.3, 13.4, 4.4, '#5b6a78'); rubber(room, 0, 1.2, 13.4, 4.6);
  lockers(room, 7.0, d, PI, 6); kitShelf(room, -w, 5.55, PI / 2, 1.7); for (const [x, t] of [[-7.75, 'ONE MORE REP'], [7.75, 'PUT IN WORK']]) banner(room, x, -d, 0, t, { y: 1.35, high: 2.1 });
  for (const x of [-7, -2.6, 1.9, 6.9]) bell(room, x, 5.1, { y: 3.05, wide: 0.27, power: 13, reach: 8 }); for (const x of [-5, 0, 5]) for (const z of [-4.2, 1.2]) free(room, x, h - 0.75, z, 13, LAMP, 9); for (const x of [-7.6, 7.6]) free(room, x, 2.4, -3.4, 8, LAMP, 7);
  painting(room, 'vitruvian-trace', w, 0.22, -PI / 2, { wide: 0.9, y: 2.2 });
}

export function dressCourt(room) {
  const { w, d, h } = room.size; for (const x of [-12, -6, 0, 6, 12]) truss(room, [x, -d], [x, d], h - 0.42, { size: 0.62 }); for (const z of [-7.2, 7.2]) duct(room, [-w, z], [w, z], h - 1.25, 0.36, '#9a9ea4');
  panelling(room, 2.5, 'oak', {}, '#b08a62'); for (const x of [-11.2, -3.9, 3.9, 11.2]) for (const z of [-5.4, 5.4]) bell(room, x, z, { y: 5.75, wide: 0.42, power: 32, reach: 17 });
  for (const [x, t] of [[-10.4, 'SOUL COURT'], [-5.2, 'RUN IT BACK'], [0, 'HOME FLOOR'], [5.2, 'NO EASY BUCKETS'], [10.4, 'SOUL COURT']]) banner(room, x, d, PI, t, { y: 3.9, high: 2.9, wide: 1.5, colour: x % 10.4 ? '#2c343c' : '#8d2230' }); for (const s of [-1, 1]) for (const z of [-4.6, 3.4]) banner(room, s * w, z, -s * PI / 2, z < 0 ? 'DEFENCE' : 'HUSTLE', { y: 3.9, high: 2.9, wide: 1.3, colour: z < 0 ? '#8d2230' : '#2c343c' });
  for (const x of [-10, 0, 10]) for (const z of [-8.6, 8.4]) free(room, x, 4.4, z, 26, LAMP, 13); for (const s of [-1, 1]) free(room, s * 14.6, 4.4, 0, 26, LAMP, 13);
  painting(room, 'adam-soul', w - 0.03, -4.6, -PI / 2, { wide: 2.4, y: 2.0, frame: 0.16 });
}

export function dressDojo(room) {
  const { w, d, h } = room.size; beams(room, { step: 2.5, size: [0.18, 0.24], tint: '#a5815e' }); panelling(room, 1.2, 'oak', { front: [[-5.3, 5.3]], left: [[-4.25, 1.05]] }, '#a8825c');
  kitShelf(room, 0.6, d, PI, 1.8); lockers(room, 8.1, d, PI, 5); for (const [x, t] of [[-6.35, 'STAY LOW'], [6.35, 'BREATHE']]) banner(room, x, -d, 0, t, { y: 1.55, high: 2.0, wide: 0.8 });
  for (const [x, z] of [[-6.4, 2.9], [2.2, 3.5], [7.4, 2.4]]) pendant(room, x, z, { y: 2.95, wide: 0.32, tall: 0.27, power: 13 }); for (const z of [-3.9, 0.6]) sconce(room, w, z, -PI / 2, { y: 1.9, power: 5 }); for (const x of [-9.2, -5.4, -1.1, 3.3]) sconce(room, x, d, PI, { y: 1.9, power: 5 }); sconce(room, -w, 2.2, PI / 2, { y: 1.9, power: 5 });
  for (const x of [-4.2, 0, 4.2]) for (const z of [-2.6, 1.4]) free(room, x, h - 0.8, z, 9, LAMP, 8);
  painting(room, 'wave-blip', -w, 3.65, PI / 2, { wide: 1.8, y: 2.35, frame: 0.14 });
}

export function dressLanes(room) {
  const { w, d, h } = room.size; beams(room, { step: 2.9, size: [0.2, 0.22], wood: 'walnut' }); panelling(room, 1.1, 'walnut', { front: [[-10.2, -5.1], [4.1, 6.3]], right: [[-5.3, -1.5], [-0.3, 6.6]], left: [[2.0, 6.4]] }, '#b39a86');
  carpet(room, 0, 3.4, 6.4, 3.7); dome(room, 0, 3.4, { y: 2.0, wide: 0.5, power: 13 }); for (const [x, z, c] of [[-4.9, 3.6, '#1f3a30'], [4.9, 3.6, '#7a4a1e'], [-7.6, 3.6, '#6b1a26'], [7.6, 0.6, '#6b1a26'], [4.9, -1.2, '#1f3a30']]) dome(room, x, z, { y: 2.35, wide: 0.36, colour: c, power: 9 });
  for (const x of [-9.4, -6.5, -2.4, 0, 2.4, 6.1, 9.3]) sconce(room, x, d, PI, { power: 4.5 }); for (const x of [-4.2, 2.6, 7.9, 10.3]) sconce(room, x, -d, 0, { power: 4.5 }); for (const z of [-5.6, -1.6, 1.4]) sconce(room, -w, z, PI / 2, { power: 4.5 }); for (const z of [-6.6, -0.9, 7.1]) sconce(room, w, z, -PI / 2, { power: 4.5 });
  const up = h - 0.26; strings(room, [[-w + 0.1, up, 6.8], [-6, up, 4.6], [-2, up, 6.8], [2, up, 4.8], [6, up, 6.8], [w - 0.1, up, 4.8]], { sag: 0.3, power: 2 }); soften(room, -2.4, 3.4, PI / 2, [RUST, CREAM], CREAM); soften(room, 2.4, 3.4, -PI / 2, [CREAM, WINE]);
  framed(room, -1.2, d, PI, ['gold', '#b0343f'], { y: 1.95 }); framed(room, -w, -3.6, PI / 2, ['#2c5a6b', 'gold', '#c79a4a'], { y: 1.95 }); crate(room, -10.9, 0.6, PI / 2, 4); for (const [x, z] of [[-3.6, -5.6], [3.2, -5.8], [8.4, -5.6]]) free(room, x, 2.7, z, 9, LAMP, 7);
  painting(room, 'delaware-slate', 1.25, d, PI, { wide: 1.6, y: 2.1 });
}

export function dressSpeedway(room) {
  const { w, d, h } = room.size; steels(room, { step: 3.1 }); duct(room, [-w, 2.7], [w, 2.7], h - 0.6, 0.21); shutter(room, -w, -0.65, PI / 2); workbench(room, 6.6, d, PI, 2.6); lockers(room, -6.6, d, PI, 5, '#3a4650');
  for (const [z, t, c] of [[-3.3, 'POLE POSITION', '#2c343c'], [3.2, 'FINAL LAP', '#8d2230']]) banner(room, w, z, -PI / 2, t, { y: 1.5, high: 2.2, wide: 1.0, colour: c }); for (const [x, t] of [[-7.9, 'SOUL SPEEDWAY'], [7.9, 'FULL SEND']]) banner(room, x, -d, 0, t, { y: 1.4, high: 2.2 });
  for (const x of [-6.6, -2.2, 2.2, 6.6]) bell(room, x, 4.0, { y: 3.05, wide: 0.28, power: 14, reach: 8 }); for (const x of [-4, 0, 4]) free(room, x, h - 0.75, -1.5, 14, LAMP, 9); for (const x of [-7.6, 7.6]) free(room, x, 2.4, -2.8, 8, LAMP, 7); carpet(room, -7.75, 2.6, 2.5, 3.3, { ground: '#5a2620' }); soften(room, -w + 0.7, 2.6, PI / 2, [RUST, CREAM], CREAM);
  painting(room, 'alps-crowbar', -w, 2.7, PI / 2, { wide: 1.15, y: 2.3, frame: 0.14 });
}

export function dressAlley(room) {
  const { w, d } = room.size; for (const x of [-9.2, -5.4, -1.8, 1.8, 5.5]) cage(room, x, d, PI, { y: 3.25, power: 11 }); cage(room, 9.1, -d, 0, { y: 2.75, power: 9 }); cage(room, w, 3.6, -PI / 2, { y: 3.0, power: 9 }); cage(room, -4.7, -d, 0, { y: 4.9, power: 10 });
  free(room, -6, 6.4, -2.6, 16, '#a9c4d6', 11); free(room, 4, 6.4, 1.5, 14, '#a9c4d6', 11);
  painting(room, 'scream-stomp', -0.6, d, PI, { wide: 0.96, y: 2.15 });
}
