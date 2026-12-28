// The Soul Casino's tables and stools: walnut, brass, padded leather and printed felt. The room shows the same table people sit down at.
import * as THREE from 'three';
import { surface, plain, picture } from './textures.js';
const { PI, sin, cos, min } = Math, kept = new Map(), once = (key, make) => { if (!kept.has(key)) { const m = make(); m.userData = { metres: 1, shared: true, ...m.userData }; kept.set(key, m); } return kept.get(key); };
export const BRASS = () => plain('#b8924c', 0.26, 0.92), SEAT = 0.52;
/** Each table's felt, what's printed on it, and how wide it is. */
export const FELTS = { poker: ['#164b3c', '#0a251e', 0.92, 'SOUL POKER'], blackjack: ['#6a1420', '#2c070d', 0.92, 'BLACKJACK PAYS 3 TO 2'], spades: ['#23345a', '#0f182c', 0.78, 'SPADES'], tonk: ['#5c1a4a', '#260a1f', 0.78, 'TONK'], dominoes: ['#5a3a16', '#271808', 0.78, 'BONES'], mixdown: ['#26313a', '#0f1519', 0.78, 'MIXDOWN'] };
const lathe = (points, sides = 48) => new THREE.LatheGeometry(points.map(p => new THREE.Vector2(...p)), sides);
/** A pip of a suit, drawn at x, y, as tall as s. */
function pip(g, suit, x, y, s) {
  g.save(); g.translate(x, y); g.scale(s, s); g.beginPath();
  if (suit === 'd') { g.moveTo(0, -0.5); g.quadraticCurveTo(0.14, -0.16, 0.36, 0); g.quadraticCurveTo(0.14, 0.16, 0, 0.5); g.quadraticCurveTo(-0.14, 0.16, -0.36, 0); g.quadraticCurveTo(-0.14, -0.16, 0, -0.5); }
  else if (suit === 'h') { g.moveTo(0, 0.46); g.bezierCurveTo(-0.7, -0.02, -0.42, -0.62, 0, -0.24); g.bezierCurveTo(0.42, -0.62, 0.7, -0.02, 0, 0.46); }
  else if (suit === 's') { g.moveTo(0, -0.5); g.bezierCurveTo(0.68, -0.02, 0.44, 0.44, 0.06, 0.2); g.lineTo(0.16, 0.48); g.lineTo(-0.16, 0.48); g.lineTo(-0.06, 0.2); g.bezierCurveTo(-0.44, 0.44, -0.68, -0.02, 0, -0.5); }
  else { for (const [a, b] of [[0, -0.24], [0.23, 0.08], [-0.23, 0.08]]) { g.moveTo(a + 0.21, b); g.arc(a, b, 0.21, 0, 7); } g.moveTo(0.05, 0); g.lineTo(0.15, 0.48); g.lineTo(-0.15, 0.48); g.lineTo(-0.05, 0); }
  g.fill(); g.restore();
}
export { pip };
const felt = game => once('felt ' + game, () => { const [light, dark, , words] = FELTS[game], map = picture('casino felt ' + game, 1024, 1024, (g, w) => {
  const m = w / 2, l = g.createRadialGradient(m, m, 40, m, m, m); l.addColorStop(0, light); l.addColorStop(1, dark); g.fillStyle = l; g.fillRect(0, 0, w, w); g.strokeStyle = 'rgba(226,190,120,.5)'; g.fillStyle = 'rgba(226,190,120,.5)'; g.lineWidth = 3;
  for (const r of [0.9, 0.875]) { g.beginPath(); g.arc(m, m, m * r, 0, 7); g.stroke(); } g.lineWidth = 2; for (let i = 0; i < 48; ++i) { const a = i * PI / 24; g.beginPath(); g.moveTo(m + cos(a) * m * 0.875, m + sin(a) * m * 0.875); g.lineTo(m + cos(a) * m * 0.845, m + sin(a) * m * 0.845); g.stroke(); }
  // Words along a curve in front of whoever sits down, with the suits between.
  g.font = '600 38px Georgia, "Times New Roman", serif'; g.textAlign = 'center'; g.textBaseline = 'middle'; const line = (text, r, step) => [...text].forEach((c, i) => { const a = (i - (text.length - 1) / 2) * step; g.save(); g.translate(m + sin(a) * r, m + cos(a) * r); g.rotate(-a); g.fillText(c, 0, 0); g.restore(); });
  line(words, m * 0.36, words.length > 12 ? 0.115 : 0.17); g.font = '500 21px Georgia, "Times New Roman", serif'; line('PLAY CHIPS ONLY', m * 0.48, 0.075); ['s', 'h', 'c', 'd'].forEach((s, i) => pip(g, s, m + (i - 1.5) * 62, m - 70, 42));
  const all = g.getImageData(0, 0, w, w), p = all.data; let seed = 5; for (let i = 0; i < p.length; i += 4) { seed = seed * 16807 % 2147483647; const k = 0.9 + seed / 2147483647 * 0.2; p[i] *= k; p[i + 1] *= k; p[i + 2] *= k; } g.putImageData(all, 0, 0); });
  return new THREE.MeshStandardMaterial({ map, roughness: 0.96 }); });

/** A stool with a round cushion and a low padded back. `a` is the way it faces. */
export function casinoStool(kit, x, z, a, colour = '#7c2230') {
  const brass = BRASS(), hide = surface('leather', colour), put = m => { m.position.x += x; m.position.z += z; return m; };
  put(kit.add(lathe([[0, SEAT - 0.075], [0.165, SEAT - 0.075], [0.188, SEAT - 0.05], [0.186, SEAT - 0.022], [0.16, SEAT - 0.004], [0, SEAT]], 36), hide)); kit.tube(0.186, 0.012, brass, x, SEAT - 0.082, z, 0.186, 36);
  put(kit.add(lathe([[0.19, 0], [0.19, 0.012], [0.12, 0.028], [0.034, 0.05], [0.024, 0.1], [0.024, SEAT - 0.09], [0.06, SEAT - 0.08]], 36), brass)); const foot = kit.add(new THREE.TorusGeometry(0.13, 0.008, 8, 36), brass, x, 0.17, z, PI / 2); foot.castShadow = false;
  // The back bends round whoever sits there.
  const back = new THREE.TorusGeometry(0.205, 0.03, 10, 24, 1.9), g = back; g.rotateX(PI / 2); g.rotateY(-PI / 2 - 0.95 + PI); g.scale(1, 3.1, 1); const m = kit.add(g, hide, x, SEAT + 0.2, z, 0, a, 0); m.castShadow = true;
  for (const s of [-0.62, 0, 0.62]) kit.rod([x + sin(a + PI + s) * 0.17, SEAT - 0.06, z + cos(a + PI + s) * 0.17], [x + sin(a + PI + s) * 0.212, SEAT + 0.13, z + cos(a + PI + s) * 0.212], 0.008, brass, 8);
}
/** The table itself. TOP is how high the felt is. */
export function casinoTable(kit, game, TOP = 0.76) {
  const w = FELTS[game][2], brass = BRASS(), wood = surface('walnut'), hide = surface('leather', '#5d1a25');
  kit.add(lathe([[0, 0], [w * 0.52, 0], [w * 0.52, 0.045], [w * 0.47, 0.06], [w * 0.46, 0.1], [w * 0.36, 0.125], [0.16, 0.17], [0.115, 0.26], [0.15, 0.4], [0.2, 0.52], [0.31, TOP - 0.13], [w * 0.62, TOP - 0.1], [w * 0.62, TOP - 0.06]], 56), wood);
  for (let i = 0; i < 12; ++i) { const a = i * PI / 6; kit.rod([sin(a) * 0.122, 0.25, cos(a) * 0.122], [sin(a) * 0.206, 0.53, cos(a) * 0.206], 0.011, wood, 8); }
  for (const [r, y, t] of [[w * 0.525, 0.03, 0.007], [0.17, 0.168, 0.008], [w * 0.62, TOP - 0.1, 0.008]]) kit.add(new THREE.TorusGeometry(r, t, 8, 72), brass, 0, y, 0, PI / 2);
  kit.tube(w - 0.03, 0.06, wood, 0, TOP - 0.074, 0, w - 0.005, 72); kit.add(new THREE.TorusGeometry(w - 0.004, 0.007, 8, 96), brass, 0, TOP - 0.052, 0, PI / 2); const top = kit.add(new THREE.CircleGeometry(w - 0.07, 72), felt(game), 0, TOP, 0, -PI / 2, 0, 0, true); top.castShadow = false;
  const rail = kit.add(new THREE.TorusGeometry(w - 0.045, 0.036, 14, 84), hide, 0, TOP - 0.002, 0, PI / 2); rail.scale.z = 0.66; kit.add(new THREE.TorusGeometry(w - 0.085, 0.004, 6, 96), brass, 0, TOP + 0.002, 0, PI / 2);
  // What the dealer pays from.
  if (game === 'poker' || game === 'blackjack') { const z = -(w - 0.21); kit.box(0.34, 0.012, 0.1, plain('#121317', 0.35), 0, TOP, z, 0.004); ['#d9a441', '#23272d', '#c5283a', '#2f5f96', '#c4c0b6', '#c5283a', '#23272d'].forEach((c, i) => { const m = kit.add(new THREE.CylinderGeometry(0.019, 0.019, 0.085, 20), plain(c, 0.45), -0.138 + i * 0.046, TOP + 0.018, z, PI / 2); m.castShadow = false; }); }
}
/** Where stools stand when nobody plays: with the dealer across from whoever walks up. */
export const placesAt = game => game === 'blackjack' ? [-2, -1, 0, 1, 2].map(i => i * 0.62) : (n => Array.from({ length: n }, (_, i) => PI + 2 * PI * (i + 0.5) / n))(game === 'poker' ? 6 : 4);
export const casinoModels = {
  casinotable(kit, { t }) { casinoTable(kit, t); const out = FELTS[t][2] + 0.2; for (const a of placesAt(t)) casinoStool(kit, sin(a) * out, cos(a) * out, a + PI); const s = min(2.7, out * 2 + 0.2); return { w: s, d: s, h: 0.8 }; },
};
