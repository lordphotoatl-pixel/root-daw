// The paintings on the walls: twenty old masterpieces, painted over again with tone's own programs in them, in carved gold frames.
import * as THREE from 'three';
import { mergeAll } from '../models.js';
import { plain, glow, picture } from '../textures.js';
import { photo } from './surfaces.js';
import { at, spare } from './decor.js';

const { PI, sin, cos } = Math, kept = new Map(), once = (key, make) => { if (!kept.has(key)) { const m = make(); m.userData = { metres: 1, shared: true }; kept.set(key, m); } return kept.get(key); };
const gold = () => plain('#a87a34', 0.4, 0.82), bright = () => plain('#d9ac58', 0.27, 0.9), dark = () => plain('#5a3a17', 0.6, 0.5);
/** File: [width by height, a colour until it's there, what the plate says]. */
export const PAINTINGS = {
  'mona-echo': [2 / 3, '#4a4a35', 'Mona Echo'], 'starry-root': [3 / 2, '#1f3a4a', 'The Starry Root'], 'scream-stomp': [2 / 3, '#7a4a2c', 'The Stomp'], 'pearl-flaunt': [2 / 3, '#2a2a30', 'Girl with a Gold Diamond'],
  'adam-soul': [3 / 2, '#a08e78', 'The Creation of Soul'], 'venus-kiln': [3 / 2, '#8a6a4a', 'The Birth of Kiln'], 'dogs-loot': [3 / 2, '#4a3222', 'Dogs Playing for Loot'], 'wave-blip': [3 / 2, '#8a9a9a', 'The Great Blip'],
  'nightwatch-hooligan': [3 / 2, '#3a2a1a', 'The Hooligan Watch'], 'alps-crowbar': [2 / 3, '#6a5a4a', 'Crossing the Alps'], 'vertumnus-morph': [2 / 3, '#3a2c22', 'The Face of Morph'], 'ear-mimic': [2 / 3, '#6a7a5a', 'One Good Ear'],
  'kiss-gloss': [1, '#b08a3a', 'The Gloss'], 'liberty-troublemakers': [3 / 2, '#5a4a3a', 'Leading the Troublemakers'], 'delaware-slate': [3 / 2, '#6a7078', 'Slate Crossing the Delaware'], 'swing-splice': [2 / 3, '#3f5040', 'The Splice'],
  'jatte-stash': [3 / 2, '#6a7a4a', 'A Sunday with the Stash'], 'vitruvian-trace': [2 / 3, '#b09a70', 'The Traced Man'], 'athens-wordsmith': [3 / 2, '#8a7a64', 'The School of Wordsmith'], 'henry-booked': [2 / 3, '#5a3a24', 'Henry, Fully Booked'],
};
// How the moulding goes from the painting outwards: [out, away from the wall], as parts of its width.
const MOULD = [[0, 0.14], [0.05, 0.3], [0.11, 0.33], [0.17, 0.26], [0.26, 0.24], [0.38, 0.33], [0.5, 0.52], [0.6, 0.7], [0.68, 0.76], [0.78, 0.74], [0.86, 0.6], [0.91, 0.42], [0.95, 0.38], [1, 0.3], [1, 0]];
/** Four lengths of moulding, cut at an angle where they meet. */
function moulding(wide, high, m) {
  const sides = []; for (let s = 0; s < 4; ++s) { const long = (s % 2 ? high : wide) / 2, off = (s % 2 ? wide : high) / 2, p = [], index = []; for (const [o, z] of MOULD) for (const e of [-1, 1]) p.push(e * (long + o * m), off + o * m, z * m); for (let i = 0; i + 1 < MOULD.length; ++i) { const a = i * 2; index.push(a, a + 1, a + 2, a + 1, a + 3, a + 2); }
    const g = new THREE.BufferGeometry(); g.setAttribute('position', new THREE.Float32BufferAttribute(p, 3)); g.setAttribute('uv', new THREE.Float32BufferAttribute(new Array(MOULD.length * 4).fill(0), 2)); g.setIndex(index); g.computeVertexNormals(); g.rotateZ(-s * PI / 2); sides.push(g.toNonIndexed()); }
  return mergeAll(sides);
}
/** What the carver did: pearls along the inside, leaves along the hollow, and a shell on every corner and in the middle of every side. */
const carved = spare((room, x, z, turn, wide, high, m, y, title) => at(room, x, z, turn, k => {
  const beads = [], leaves = [], put = (list, g, s, a, b, z, spin = 0) => list.push(g.rotateZ(spin).translate(a, b, z).rotateZ(-s * PI / 2)), leaf = (l, w, t) => new THREE.SphereGeometry(1, 8, 5).toNonIndexed().scale(w, l, t);
  const shell = (s, a, size, corner) => { const b = (s % 2 ? wide : high) / 2 + m * (corner ? 0.55 : 0.6), n = 7, spread = corner ? 2.5 : 2.2, mid = corner ? -PI / 4 : 0; for (let i = 0; i < n; ++i) { const t = mid + (i / (n - 1) - 0.5) * spread, l = size * (1 - 0.22 * Math.abs(i / (n - 1) - 0.5) * 2); put(leaves, leaf(l * 0.5, size * 0.15, size * 0.13), s, a + sin(t) * l * 0.5, b + cos(t) * l * 0.5, m * 0.74, -t); } put(leaves, new THREE.SphereGeometry(size * 0.2, 10, 8).toNonIndexed().scale(1, 1, 0.8), s, a, b, m * 0.82);
    if (!corner) for (const e of [-1, 1]) for (let i = 0; i < 4; ++i) put(leaves, leaf(size * (0.42 - i * 0.06), size * 0.11, size * 0.1), s, a + e * size * (0.55 + i * 0.42), b + size * 0.1 * sin(i * 2.2), m * 0.76, e * (-PI / 2 + 0.5 * cos(i * 2.2))); };
  for (let s = 0; s < 4; ++s) { const long = (s % 2 ? high : wide) / 2, off = (s % 2 ? wide : high) / 2, gap = 0.021, n = Math.round(long * 2 / gap); for (let i = 0; i <= n; ++i) put(beads, new THREE.OctahedronGeometry(0.0085, 1), s, -long + i * long * 2 / n, off + m * 0.115, m * 0.34);
    const c = Math.round((long * 2 + m) / 0.052); for (let i = 0; i < c; ++i) { const a = -long - m * 0.3 + (i + 0.5) * (long * 2 + m * 0.6) / c, e = a < 0 ? 1 : -1; for (const v of [-1, 1]) put(leaves, leaf(0.026, 0.0085, 0.007), s, a, off + m * (0.33 + v * 0.055), m * 0.32, e * (PI / 2 - v * 0.55)); }
    shell(s, long + m * 0.55, m * 0.78, true); shell(s, 0, m * 0.62, false); }
  for (const list of [beads, leaves]) k.add(mergeAll(list), bright(), 0, 0, 0, 0, 0, 0, true).castShadow = false;
  // A lamp on an arm over it, and a small plate under it.
  const top = high / 2 + m, w = Math.min(0.62, wide * 0.42); for (const e of [-0.09, 0.09]) k.rod([e, top - 0.02, 0.03], [e, top + 0.1, 0.2], 0.005, bright(), 8); k.add(new THREE.CylinderGeometry(0.022, 0.022, w, 18), bright(), 0, top + 0.1, 0.2, 0, 0, PI / 2); k.box(w * 0.92, 0.004, 0.02, glow('#ffe0ae', 6), 0, top + 0.076, 0.196, 0);
  const plate = once(`plate ${title}`, () => new THREE.MeshStandardMaterial({ map: picture(`plate ${title}`, 512, 80, (g, a, b) => { g.fillStyle = '#c39a4e'; g.fillRect(0, 0, a, b); g.strokeStyle = '#6a4718'; g.lineWidth = 3; g.strokeRect(6, 6, a - 12, b - 12); g.fillStyle = '#2c1b08'; g.font = '600 36px Georgia, serif'; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText(title, a / 2, b / 2 + 2, a - 40); }), roughness: 0.38, metalness: 0.45 }));
  k.box(0.33, 0.056, 0.008, bright(), 0, -top - 0.075, 0.006, 0.002); k.face(0.32, 0.05, plate, 0, -top - 0.047, 0.0112);
}, y));
/** Hangs one with its middle at `y`. `wide` is the painting without its frame. The weakest computers get the painting and a plain moulding. */
export function painting(room, name, x, z, turn, { wide = 1.5, y = 2.1, frame = 0.12 } = {}) {
  const [shape, first, title] = PAINTINGS[name], high = wide / shape, m = frame;
  at(room, x, z, turn, k => {
    const map = photo(`art-${name}`, first, { colour: true }), canvas = once(`painting ${name}`, () => new THREE.MeshStandardMaterial({ map, roughness: 0.62, emissive: '#fff', emissiveMap: map, emissiveIntensity: 0.12 }));
    k.face(wide + 0.004, high + 0.004, canvas, 0, 0, m * 0.15); k.box(wide + m * 1.6, high + m * 1.6, 0.008, dark(), 0, -high / 2 - m * 0.8, 0.005, 0).castShadow = false; k.add(moulding(wide, high, m), gold(), 0, 0, 0.002, 0, 0, 0, true);
  }, y);
  carved(room, x, z, turn, wide, high, m, y, title);
}
