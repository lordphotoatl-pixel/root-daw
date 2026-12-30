// What the bars pour: the glasses, the bottles they come out of, and their names. The strong ones are made-up drinks, named after nothing you can buy.
// The middle of a glass is where a hand holds it, and up is up.
import * as THREE from 'three';
import { plain, picture } from '../world/textures.js';
const { PI, sin, cos, sqrt } = Math;

/** name, what it is, and what it does, in the bar's own words. `drop`: what it looks like in the glass. */
export const STRONG = {
  lager: { name: 'Low End Lager', kind: 'Beer', does: 'Hiccups and bubbles', drop: '#e3a02c' }, red: { name: 'Velvet Verse', kind: 'Red wine', does: 'Rosy, with hearts', drop: '#6d1024' }, bubbly: { name: 'Gold Plaque', kind: 'Champagne', does: 'Light feet and gold sparkles', drop: '#f0d58a' },
  rye: { name: 'Reverb Rye', kind: 'Whiskey', does: 'Everything echoes', drop: '#b8661c' }, shot: { name: 'Hot Take', kind: 'Tequila shot', does: 'A jolt of heat', drop: '#ecd9a0' }, blue: { name: 'Blue Note', kind: 'Cocktail', does: 'The room goes under water', drop: '#1f8fe0' } };
/** What a soft drink looks like when it's poured. */
export const SOFT = { cola: '#2a120a', tea: '#a4541a', ginger: '#d9ab4a', juice: '#ef8a1d', water: '#bfdcea', coffee: '#2c1509' };
export const colourOf = what => STRONG[what]?.drop ?? SOFT[what] ?? SOFT.water;

const clear = () => plain('#dceaf2', 0.05, 0, { transparent: true, opacity: 0.24, depthWrite: false }), wet = (c, much = 0.9) => plain(c, 0.06, 0, { transparent: true, opacity: much }), foam = () => plain('#fff8e8', 0.85), ice = () => plain('#eef7fb', 0.06, 0, { transparent: true, opacity: 0.55 }), gold = () => plain('#e0a83a', 0.24, 1);
class Ware extends THREE.Group {
  put(g, m, x = 0, y = 0, z = 0, rx = 0, ry = 0, rz = 0) { const o = new THREE.Mesh(g, m); o.position.set(x, y, z); o.rotation.set(rx, ry, rz); o.castShadow = !m.transparent; this.add(o); return o; }
  turn(points, m) { return this.put(new THREE.LatheGeometry(points.map(p => new THREE.Vector2(...p)), 32), m); }
  drop() { this.removeFromParent(); this.traverse(o => o.geometry?.dispose()); }
}
/** A slice of lime or orange on the rim. */
const slice = (g, colour, x, y) => { g.put(new THREE.CylinderGeometry(0.0165, 0.0165, 0.004, 22), plain(colour, 0.6), x, y, 0, PI / 2, 0, 0.1); g.put(new THREE.CylinderGeometry(0.0138, 0.0138, 0.0046, 22), plain('#f3f2c8', 0.6), x, y, 0, PI / 2, 0, 0.1); };
const GLASS = {
  lager(g) { g.turn([[0, -0.07], [0.036, -0.07], [0.037, 0.06], [0.0345, 0.06], [0.0335, -0.056], [0, -0.056]], clear()); g.put(new THREE.CylinderGeometry(0.0335, 0.033, 0.096, 28), wet(STRONG.lager.drop, 0.93), 0, -0.007); g.put(new THREE.CylinderGeometry(0.0342, 0.0335, 0.02, 28), foam(), 0, 0.051); for (let i = 0; i < 7; ++i) g.put(new THREE.SphereGeometry(0.011 + (i % 3) * 0.002, 12, 8), foam(), cos(i * 0.9) * 0.022, 0.062, sin(i * 0.9) * 0.022); g.put(new THREE.SphereGeometry(0.017, 14, 10), foam(), 0, 0.063); g.put(new THREE.TorusGeometry(0.03, 0.0062, 10, 24, PI), clear(), -0.035, 0, 0, 0, 0, PI / 2); },
  red(g) { stem(g, [[0.004, -0.028], [0.022, -0.022], [0.035, 0], [0.037, 0.02], [0.029, 0.06]]); g.turn([[0, -0.026], [0.02, -0.0205], [0.0335, 0], [0.0352, 0.012], [0, 0.012]], wet(STRONG.red.drop, 0.96)); },
  bubbly(g) { stem(g, [[0.004, -0.04], [0.013, -0.034], [0.021, 0], [0.022, 0.03], [0.0195, 0.075]]); g.turn([[0, -0.038], [0.012, -0.0325], [0.0195, 0], [0.0205, 0.03], [0.0188, 0.056], [0, 0.056]], wet(STRONG.bubbly.drop, 0.8)); for (let i = 0; i < 14; ++i) g.put(new THREE.SphereGeometry(0.0013 + (i % 3) * 0.0004, 8, 6), foam(), cos(i * 2.4) * 0.015, -0.025 + i * 0.006, sin(i * 2.4) * 0.015); },
  rye(g) { g.turn([[0, -0.043], [0.036, -0.043], [0.038, 0.043], [0.0355, 0.043], [0.034, -0.031], [0, -0.031]], clear()); g.put(new THREE.CylinderGeometry(0.0342, 0.0338, 0.03, 28), wet(STRONG.rye.drop, 0.9), 0, -0.016); g.put(new THREE.BoxGeometry(0.031, 0.031, 0.031), ice(), 0.002, -0.004, 0, 0.35, 0.5, 0.2); },
  shot(g) { g.turn([[0, -0.032], [0.019, -0.032], [0.0255, 0.03], [0.0235, 0.03], [0.018, -0.02], [0, -0.02]], clear()); g.put(new THREE.CylinderGeometry(0.0228, 0.0185, 0.038, 26), wet(STRONG.shot.drop, 0.85), 0, 0.001); g.put(new THREE.TorusGeometry(0.0246, 0.0014, 8, 26), foam(), 0, 0.0305, 0, PI / 2); slice(g, '#6fb23a', 0.025, 0.034); },
  blue(g) { stem(g, [[0.004, -0.004], [0.028, 0.022], [0.052, 0.052]], 0.0015); g.turn([[0, 0], [0.024, 0.0215], [0.043, 0.0415], [0, 0.0415]], wet(STRONG.blue.drop, 0.88)); g.put(new THREE.CylinderGeometry(0.0011, 0.0011, 0.1, 8), gold(), 0.008, 0.045, 0, 0, 0, 0.95); g.put(new THREE.SphereGeometry(0.0075, 14, 10), plain('#d93848', 0.25), 0.024, 0.034); slice(g, '#ef8a1d', -0.05, 0.056); },
};
/** A foot, a stem, and a bowl of thin glass that follows these points. */
function stem(g, bowl, thick = 0.0016) { const low = bowl[0][1]; g.turn([[0, -0.105], [0.03, -0.105], [0.0305, -0.103], [0.006, -0.099], [0.0033, -0.09], [0.0033, low - 0.006], ...bowl, ...[...bowl].reverse().map(([r, y]) => [Math.max(0, r - thick), y + thick * 0.4])], clear()); }
/** The strong drink itself, in the glass it belongs in. */
export function glassOf(what) { const g = new Ware(); GLASS[what](g); return g; }

const label = (what, back, ink) => picture('bar label ' + what, 256, 256, (g, w, h) => { g.fillStyle = back; g.fillRect(0, 0, w, h); g.strokeStyle = ink; g.lineWidth = 6; g.strokeRect(12, 12, w - 24, h - 24); g.fillStyle = ink; g.textAlign = 'center'; const words = (STRONG[what]?.name ?? 'Soul Bar').toUpperCase().split(' '); let size = 60; const fit = () => { g.font = `800 ${size}px Inter, "Segoe UI", system-ui, sans-serif`; return Math.max(...words.map(o => g.measureText(o).width)); }; while (fit() > w - 46) size -= 2; words.forEach((o, i) => g.fillText(o, w / 2, h / 2 + (i - (words.length - 1) / 2) * size * 1.04 + size * 0.3)); });
const BOTTLE = { lager: ['#5a2f12', '#f4e6c0', '#7a2a12'], red: ['#1d2a1c', '#efe6d2', '#6d1024'], bubbly: ['#20361f', '#e0b85a', '#2a1a08'], rye: ['#8a4a16', '#17181c', '#e0a83a'], shot: ['#d8e6da', '#d93848', '#fff4dc'], blue: ['#1467b0', '#f1f4f8', '#123a66'] };
/** The bottle it comes out of. Its middle is where a hand goes round it; the mouth is at the top, `mouth` up. */
export function bottleOf(what) {
  const g = new Ware(), [body, back, ink] = BOTTLE[what] ?? [colourOf(what), '#f1f4f8', '#d93848'], r = 0.0335, m = plain(body, 0.08, 0.05, what === 'shot' || !BOTTLE[what] ? { transparent: true, opacity: 0.88 } : {}); g.mouth = 0.215;
  g.turn([[0, -0.095], [r - 0.004, -0.095], [r, -0.09], [r, 0.07], [0.028, 0.1], [0.0145, 0.13], [0.0125, 0.2], [0.0145, 0.203], [0.0145, 0.212], [0.009, 0.215], [0, 0.205]], m); const paper = new THREE.MeshStandardMaterial({ map: label(what, back, ink), roughness: 0.6 }); paper.userData = { metres: 1 };
  g.put(new THREE.CylinderGeometry(r + 0.0006, r + 0.0006, 0.068, 30, 1, true, -1.15, 2.3), paper, 0, -0.05); g.own = paper; return g;
}
/** A steel shaker, and a folded cloth. */
export function shaker() { const g = new Ware(), steel = plain('#cfd4d9', 0.18, 1); g.turn([[0, -0.1], [0.028, -0.1], [0.031, -0.096], [0.0385, 0.045], [0.0385, 0.052], [0.03, 0.082], [0.0165, 0.094], [0.0165, 0.118], [0.013, 0.123], [0, 0.123]], steel); g.put(new THREE.TorusGeometry(0.0387, 0.0014, 8, 34), gold(), 0, 0.049, 0, PI / 2); return g; }
export function cloth(colour = '#e9e4da') { const g = new Ware(), s = new THREE.PlaneGeometry(0.17, 0.13, 20, 16), p = s.attributes.position; for (let i = 0; i < p.count; ++i) { const x = p.getX(i), y = p.getY(i); p.setXYZ(i, x * (1 - 0.12 * sin(y * 40)), 0.006 + 0.005 * sin(x * 55 + y * 21) + 0.004 * sin(y * 60) - 0.03 * sqrt(x * x + y * y), y); } s.computeVertexNormals(); g.put(s, plain(colour, 0.95, 0, { side: THREE.DoubleSide })); return g; }
/** An empty glass, for polishing. */
export function empty() { const g = new Ware(); g.turn([[0, -0.06], [0.029, -0.06], [0.036, 0.068], [0.034, 0.068], [0.0275, -0.052], [0, -0.052]], clear()); return g; }
