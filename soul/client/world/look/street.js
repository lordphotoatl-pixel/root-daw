// Street art, made for Soul: made from the real Shenaniganz logo and the programs' own icons, in a plain black frame or on bare canvas. Some hang in the rooms that belong to everyone, and any of them can go up in a studio, as a poster that carries its name.
import * as THREE from 'three';
import { plain } from '../textures.js';
import { photo } from './surfaces.js';
import { at } from './decor.js';

const { PI } = Math, kept = new Map();
/** What a poster's `t` says: [picture, width by height, a colour until it's there, framed or bare canvas]. */
export const STREET = {
  'Gold half art': ['gold-half', 2 / 3, '#69574c', 'canvas'], 'Red slash art': ['red-slash', 2 / 3, '#694a4a', 'framed'], 'Sliced art': ['sliced', 2 / 3, '#65605d', 'canvas'],
  'Big grin art': ['big-grin', 2 / 3, '#605254', 'canvas'], 'Teeth cut art': ['teeth-cut', 2 / 3, '#675d5e', 'framed'], 'Root crowd art': ['root-crowd', 2 / 3, '#438064', 'canvas'],
  'Kiln crowd art': ['kiln-crowd', 2 / 3, '#764c35', 'canvas'], 'Echo crowd art': ['echo-crowd', 2 / 3, '#49677b', 'framed'], 'Stomp crowd art': ['stomp-crowd', 2 / 3, '#524e4e', 'canvas'],
  'Soul crowd art': ['soul-crowd', 2 / 3, '#622c38', 'canvas'], 'Pulse crowd art': ['pulse-crowd', 2 / 3, '#48716f', 'canvas'], 'Wordsmith crowd art': ['wordsmith-crowd', 2 / 3, '#615e6a', 'framed'],
  'Loot crowd art': ['loot-crowd', 2 / 3, '#723c41', 'canvas'], 'Crowbar crowd art': ['crowbar-crowd', 2 / 3, '#5e4e4d', 'canvas'], 'Peek crowd art': ['peek-crowd', 2 / 3, '#6f7186', 'framed'],
  'Sticker art': ['sticker', 2 / 3, '#bbb6ad', 'canvas'], 'Cut out art': ['cut-out', 2 / 3, '#877d7b', 'canvas'], 'Four up art': ['four-up', 2 / 3, '#8c6e52', 'canvas'],
  'Pulled apart art': ['pulled-apart', 2 / 3, '#813337', 'canvas'], 'Name and head art': ['name-and-head', 2 / 3, '#674d51', 'framed'], 'Ball pit art': ['ball-pit', 2 / 3, '#678982', 'canvas'],
  'Heads in heads art': ['heads-in-heads', 2 / 3, '#6b5f5b', 'canvas'], 'Only color art': ['only-color', 2 / 3, '#565250', 'framed'], 'Rainbow art': ['rainbow', 2 / 3, '#68636b', 'canvas'],
  'The crowd art': ['the-crowd', 2 / 3, '#645858', 'canvas'], 'Flaunt crowd art': ['flaunt-crowd', 2 / 3, '#7f6c49', 'canvas'], 'Gloss crowd art': ['gloss-crowd', 2 / 3, '#743f54', 'framed'],
  'Hooligan crowd art': ['hooligan-crowd', 2 / 3, '#4c6a56', 'canvas'], 'Tag crowd art': ['tag-crowd', 2 / 3, '#6e4e51', 'canvas'], 'Banter crowd art': ['banter-crowd', 2 / 3, '#4f657a', 'framed'],
  'Mimic crowd art': ['mimic-crowd', 2 / 3, '#67626f', 'canvas'], 'Booked crowd art': ['booked-crowd', 2 / 3, '#7b5f46', 'canvas'], 'Checkers art': ['checkers', 2 / 3, '#645758', 'framed'],
  'Gold drip art': ['gold-drip', 2 / 3, '#6a5d52', 'canvas'], 'Opening up art': ['opening-up', 2 / 3, '#4e4242', 'framed'], 'Nine up art': ['nine-up', 2 / 3, '#7d6763', 'canvas'],
  'The grin art': ['the-grin', 2 / 3, '#807977', 'canvas'], 'All gold art': ['all-gold', 2 / 3, '#8f7551', 'framed'], 'Color rings art': ['color-rings', 2 / 3, '#705362', 'canvas'],
  'Falling apart art': ['falling-apart', 2 / 3, '#b8afa7', 'canvas'], 'Swirl art': ['swirl', 2 / 3, '#614a4e', 'framed'],
};
/** Where they hang: name, x, z, turn, how wide, how high its middle is. `w` and `d` are the room's. */
const three = (names, at, wide, y) => names.map((name, i) => { const [x, z, turn, dx, dz] = at; return [`${name} art`, x + dx * (i - 1), z + dz * (i - 1), turn, wide, y]; });
const PLACES = {
  beats: (w, d) => [['Red slash art', w, -2.7, -PI / 2, 0.84, 1.98], ...three(['Echo crowd', 'Kiln crowd', 'Root crowd'], [-5.5, d, PI, 0.85, 0], 0.6, 1.95), ['Rainbow art', -w, 4.4, PI / 2, 0.92, 2.05]],
  lounge: (w, d) => [['The crowd art', w, -3.1, -PI / 2, 1.0, 2.15], ...three(['Gold half', 'Big grin', 'Teeth cut'], [-w, -4.55, PI / 2, 0, -0.83], 0.6, 1.98), ['Wordsmith crowd art', 6.2, d, PI, 0.7, 2.0]],
  arcade: (w, d) => [...three(['Loot crowd', 'Peek crowd', 'Crowbar crowd'], [w, 3.05, -PI / 2, 0, 0.83], 0.6, 2.05), ['Ball pit art', -w, -2.52, PI / 2, 0.92, 2.15], ['Four up art', -w, 2.5, PI / 2, 0.92, 2.15], ['Pulse crowd art', -w, -3.6, PI / 2, 0.92, 2.15], ['Cut out art', -w, 3.6, PI / 2, 0.92, 2.15]],
  club: (w, d) => [['Soul crowd art', 10.92, d, PI, 0.66, 2.0], ['Sliced art', 11.88, d, PI, 0.66, 2.0]],
  gym: (w, d) => [['Stomp crowd art', 1.9, d, PI, 0.9, 2.05]],
  lanes: (w, d) => [['Heads in heads art', 6.8, -d, 0, 0.92, 2.1], ['Only color art', 10.1, d, PI, 0.8, 2.1]],
  karts: (w, d) => three(['Pulled apart', 'Name and head', 'Sticker'], [-0.4, d, PI, 1.15, 0], 0.92, 2.15),
  // The court's are as big as its walls: twelve over the seats, and one either side of each basket.
  court: (w, d) => [...['Gloss crowd', 'All gold', 'Hooligan crowd', 'Checkers', 'Banter crowd', 'Falling apart', 'Swirl', 'Flaunt crowd', 'Opening up', 'Mimic crowd', 'Nine up', 'Booked crowd'].map((name, i) => [`${name} art`, (i - 5.5) * -2.62, d, PI, 1.9, 4.2]), ['Gold drip art', w, -7.7, -PI / 2, 1.9, 4.2], ['Tag crowd art', w, 6.5, -PI / 2, 1.9, 4.2], ['The grin art', -w, -7.7, PI / 2, 1.9, 4.2], ['Color rings art', -w, 6.5, PI / 2, 1.9, 4.2]],
};
/** Builds one into a kit, its middle at `y`. */
export function canvas(k, name, wide, y) {
  const [file, shape, first, style] = STREET[name], high = wide / shape, map = photo(`street-${file}`, first, { colour: true });
  if (!kept.has(file)) { const m = new THREE.MeshStandardMaterial({ map, roughness: 0.8, emissive: '#fff', emissiveMap: map, emissiveIntensity: 0.1 }); m.userData = { metres: 1, shared: true }; kept.set(file, m); }
  const m = kept.get(file); if (style === 'framed') {
    const edge = 0.028, paper = 0.05, W = wide + paper * 2, H = high + paper * 2, black = plain('#151517', 0.42, 0.1);
    for (const s of [-1, 1]) { k.box(W + edge * 2, edge, 0.034, black, 0, y + s * (H + edge) / 2 - edge / 2, 0.017, 0.003); k.box(edge, H, 0.034, black, s * (W + edge) / 2, y - H / 2, 0.017, 0.003); }
    k.box(W, H, 0.012, plain('#e9e5dc', 0.9), 0, y - H / 2, 0.008, 0); k.face(wide, high, m, 0, y, 0.0155); return [W + edge * 2, H + edge * 2];
  }
  // Stretched over a wooden frame, so the painting goes on round the sides.
  const deep = 0.038, a = wide / 2, b = high / 2, p = [], uv = [], index = [], u = deep / wide, v = deep / high, quad = (...corners) => { const n = p.length / 3; for (const [x, yy, z, s, t] of corners) { p.push(x, yy, z); uv.push(s, t); } index.push(n, n + 1, n + 2, n, n + 2, n + 3); };
  quad([-a, -b, deep, 0, 0], [a, -b, deep, 1, 0], [a, b, deep, 1, 1], [-a, b, deep, 0, 1]); quad([a, -b, deep, 1, 0], [a, -b, 0, 1 - u, 0], [a, b, 0, 1 - u, 1], [a, b, deep, 1, 1]); quad([-a, -b, 0, u, 0], [-a, -b, deep, 0, 0], [-a, b, deep, 0, 1], [-a, b, 0, u, 1]);
  quad([-a, b, deep, 0, 1], [a, b, deep, 1, 1], [a, b, 0, 1, 1 - v], [-a, b, 0, 0, 1 - v]); quad([-a, -b, 0, 0, v], [a, -b, 0, 1, v], [a, -b, deep, 1, 0], [-a, -b, deep, 0, 0]);
  const g = new THREE.BufferGeometry(); g.setAttribute('position', new THREE.Float32BufferAttribute(p, 3)); g.setAttribute('uv', new THREE.Float32BufferAttribute(uv, 2)); g.setIndex(index); g.computeVertexNormals(); k.add(g.toNonIndexed(), m, 0, y, 0.002, 0, 0, 0, true); return [wide, high];
}
export function hangStreet(room) { const { w, d } = room.size; for (const [name, x, z, turn, wide, y] of PLACES[room.kind]?.(w, d) ?? []) at(room, x, z, turn, k => canvas(k, name, wide, y)); }
