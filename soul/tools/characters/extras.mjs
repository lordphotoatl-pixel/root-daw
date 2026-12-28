// Glasses, earrings, headphones, a chain, and the insides of eyes and mouths.
import { join, ball, egg, rod, box, ring, len, step } from './sdf.mjs';
import { form, skin, SPOTS } from './body.mjs'; import { bunch } from './hair.mjs'; import { gradient } from './mesh.mjs';
import { EYE, armAt, onHand, seam } from '../../client/characters/rig.js';
const FACE = [-0.125, 1.56, -0.06, 0.125, 1.69, 0.15];
const glasses = (rim, thick) => (x, y, z) => { const X = Math.abs(x), bend = 0.1235 - X * X * 2.6, a = rim(X - EYE[0] - 0.0015, y - EYE[1]), b = z - bend; let d = len(a, b * 0.8) - thick; d = Math.min(d, rod(X, y, z, 0, EYE[1] + 0.008, 0.1245, 0.0065, EYE[1] + 0.005, 0.1235, thick * 0.95)); d = Math.min(d, rod(X, y, z, 0.0665, EYE[1] + 0.006, 0.1115, 0.1125, 1.622, -0.004, thick * 1.05), rod(X, y, z, 0.1125, 1.622, -0.004, 0.112, 1.592, -0.044, thick * 1.05)); return d; };
const round = (u, v) => len(u, v) - 0.0315, square = (u, v) => { const a = Math.abs(u) - 0.0225, b = Math.abs(v) - 0.0175; return len(Math.max(a, 0), Math.max(b, 0)) + Math.min(Math.max(a, b), 0) - 0.0095; };
const lens = rim => (x, y, z) => { const X = Math.abs(x); return Math.max(Math.abs(z - (0.1235 - X * X * 2.6)) - 0.0024, rim(X - EYE[0] - 0.0015, y - EYE[1])); };
export const p = (f, cell, tag, box = FACE) => ({ f, box, cell, tag });
export const EXTRAS = {
  round: () => [p(glasses(round, 0.0021), 0.0021, 5)], square: () => [p(glasses(square, 0.0031), 0.0024, 3)], shades: () => [p(glasses(square, 0.0029), 0.0024, 3), p(lens(square), 0.0022, 3)],
  studs: () => [p((x, y, z) => ball(Math.abs(x), y, z, SPOTS.lobe[0] + 0.0035, SPOTS.lobe[1], SPOTS.lobe[2], 0.0044), 0.0016, 5, [-0.135, 1.55, -0.03, 0.135, 1.59, 0.02])],
  hoops: () => [p((x, y, z) => { const a = Math.abs(x) - SPOTS.lobe[0] - 0.002; return len(len(y - SPOTS.lobe[1] + 0.0165, z - SPOTS.lobe[2]) - 0.0165, a) - 0.0018; }, 0.0017, 5, [-0.135, 1.52, -0.05, 0.135, 1.59, 0.03])],
  headphones: () => [p((x, y, z) => { const X = Math.abs(x), a = Math.abs(len(x / 0.128, (y - 1.62) / 0.15) - 1) * 0.128 - 0.0045, band = Math.max(len(Math.max(a, 0), Math.max(Math.abs(z + 0.012) - 0.011, 0)) - 0.003, 1.63 - y); void X; return band; }, 0.0036, 3, [-0.15, 1.6, -0.05, 0.15, 1.8, 0.03]),
    p((x, y, z) => { const X = Math.abs(x) - 0.134, r = len((y - 1.6) * 0.92, z + 0.012); return join(Math.max(Math.abs(X) - 0.012, r - 0.036) - 0.003, len(r - 0.031, X + 0.012) - 0.01, 0.006); }, 0.0032, 3, [-0.165, 1.54, -0.07, 0.165, 1.66, 0.05]), p((x, y, z) => { const X = Math.abs(x) - 0.1495, r = len((y - 1.6) * 0.92, z + 0.012); return Math.max(Math.abs(X) - 0.0015, Math.abs(r - 0.0225) - 0.0022) - 0.0006; }, 0.0018, 4, [-0.165, 1.56, -0.05, 0.165, 1.64, 0.03])],
  chain: () => [p(hung(1.368, 0.0025, 0.0054).f, 0.0015, 5, [-0.13, 1.33, -0.14, 0.13, 1.5, 0.2])],
};
/** A chain that lies on the chest, over whatever is worn. low: how far down it hangs. */
/** Lays the half of a chain from the middle of the chest to the nape on whatever is worn: down the front, over the top of the shoulder beside the neck, and round the back. */
const drape = (front, far) => {
  const near = y => far - 0.0125 * step(1.35, 1.425, y);
  const side = front.slice(0, 61).filter(([x]) => x < 0.066), n = 26, [x0, , z0] = side.at(-1), start = Math.atan2(x0 / 0.088, (z0 + 0.016) / 0.102);
  for (let i = 1; i <= n; ++i) {
    const a = start + (Math.PI - start) * i / n, r = Math.min(1, i / 6), R = Math.hypot(x0 / 0.088, (z0 + 0.016) / 0.102) * (1 - r) + r; const x = Math.sin(a) * 0.088 * R, back = step(0.2, -0.6, Math.cos(a)), z = Math.cos(a) * (0.102 - 0.014 * back) * R - 0.016;
    let y = 1.52; while (y > 1.3 + 0.125 * back && Math.min(form(x, y, z), form(x, y - 0.012, z) + 0.008) > near(y)) y -= 0.0008; side.push([i === n ? 0 : x, y, z]);
  }
  // An even line that still lies on the cloth and never in it.
  for (let k = 0; k < 40; ++k) for (let i = 1; i < side.length - 1; ++i) { const c = side[i].map((v, j) => v * 0.5 + (side[i - 1][j] + side[i + 1][j]) * 0.25), d = form(...c), out = near(c[1]); if (d < out) { const g = gradient(form, ...c, 0.003); for (let j = 0; j < 3; ++j) c[j] += g[j] * (out - d); } side[i] = c; }
  return side;
};
export const hung = (low, r, links, heavy) => {
  const out = 0.0255 + r * 0.5, at = (x, y) => { let z = 0.25; while (form(x, y, z) > out && z > -0.02) z -= 0.0008; return z; }, side = [];
  for (let i = 0; i <= 60; ++i) { const t = i / 60, a = t * Math.PI / 2, x = Math.sin(a) ** 0.8 * 0.086, y = 1.418 - (1.418 - low) * Math.cos(a) ** 0.85; side.push([x, y, at(x, y)]); } const top = side.at(-1), n = 14; for (let i = 1; i <= n; ++i) { const a = i / n * Math.PI / 2; side.push([Math.cos(a) * top[0], top[1] + Math.sin(a) * 0.035, top[2] - Math.sin(a) * (top[2] + 0.088)]); }
  side.splice(0, side.length, ...drape(side, out)); const path = [...side.slice(1).reverse().map(([x, y, z]) => [-x, y, z]), ...side], even = [path[0]]; let need = links; for (let i = 1; i < path.length; ++i) { let a = path[i - 1]; const b = path[i]; for (;;) { const d = len(b[0] - a[0], b[1] - a[1], b[2] - a[2]); if (d < need) { need -= d; break; } a = a.map((v, k) => v + (b[k] - v) * need / d); even.push(a); need = links; } }
  // Heavy ones have real links, each turned against the next.
  if (heavy) { const rods = []; for (let i = 1; i + 1 < even.length; ++i) { const c = even[i], t = [0, 1, 2].map(k => even[i + 1][k] - even[i - 1][k]), tl = len(...t), T = t.map(v => v / tl), g = gradient(form, ...c, 0.004), B = [T[1] * g[2] - T[2] * g[1], T[2] * g[0] - T[0] * g[2], T[0] * g[1] - T[1] * g[0]], lean = 0.62, U = B.map((v, k) => v * Math.cos(lean) + g[k] * Math.sin(lean)), at8 = a => c.map((v, k) => v + g[k] * 0.001 + (T[k] * Math.cos(a) * 0.92 + U[k] * Math.sin(a) + T[k] * Math.sin(a) * 0.45) * r); for (let s = 0; s < 8; ++s) rods.push([...at8(s * Math.PI / 4), ...at8((s + 1) * Math.PI / 4), r * 0.36, r * 0.36]); } return { f: bunch(rods, 0.0004), end: [0, low, at(0, low)], path: even }; }
  return { f: bunch(even.slice(1).map((b, i) => [...even[i], ...b, r * (i % 2 ? 1 : 0.62), r * (i % 2 ? 0.62 : 1)]), 0.0008), end: [0, low, at(0, low)], path: even };
};
/** Beads on a string. */
export const round8 = (path, r) => bunch(path.map(([x, y, z]) => [x, y, z, x + 1e-5, y, z, r, r]), 0.0002);
/** Three at once: a short one, a thick one, and a long one with its medal. */
EXTRAS.layers = () => [p(hung(1.336, 0.0046, 0.0066).f, 0.0019, 5, [-0.13, 1.28, -0.14, 0.13, 1.5, 0.2]), ...EXTRAS.cuban(), ...EXTRAS.medallion()];
EXTRAS.diamonds = () => [p((x, y, z) => { const X = Math.abs(x) - SPOTS.lobe[0] - 0.004, r = len(y - SPOTS.lobe[1], z - SPOTS.lobe[2]), a = Math.atan2(y - SPOTS.lobe[1], z - SPOTS.lobe[2]); return Math.max(r - 0.0074 + 0.0006 * Math.cos(a * 8), Math.abs(X) - 0.0055 + r * 0.45); }, 0.0013, 2, [-0.14, 1.55, -0.03, 0.14, 1.59, 0.02])];
/** Worn on the wrists. The watch is on the left, bracelets on the right. */
export const WRIST = 0.478, loop = (side, at, wide, thick) => (x, y, z) => x * side < 0.4 ? 0.05 : Math.max(skin(x, y, z) - 0.0035 - thick * Math.sqrt(Math.max(0, 1 - ((armAt(x, y)[0] - at) / wide) ** 2)), Math.abs(armAt(x, y)[0] - at) - wide), ARMBOX = side => side > 0 ? [0.42, 0.95, -0.07, 0.6, 1.13, 0.06] : [-0.6, 0.95, -0.07, -0.42, 1.13, 0.06];
EXTRAS.watch = () => { const face = (x, y, z) => { const [a, o] = armAt(x, y); return [len(a - WRIST, z + 0.008), o]; }, top = (() => { let o = 0.06; const [x, y, z] = onHand(WRIST - 0.5, -0.004, 0); for (; o > 0 && skin(x + 0.6947 * o, y + 0.7193 * o, z) > 0; o -= 0.0005); return armAt(x + 0.6947 * o, y + 0.7193 * o)[1]; })(); return [p(loop(1, WRIST, 0.0085, 0.0032), 0.0021, 5, ARMBOX(1)), p((x, y, z) => { const [r, o] = face(x, y, z); const [a] = armAt(x, y), turn = Math.atan2(a - WRIST, z + 0.008); return x < 0.4 ? 0.05 : Math.min(Math.max(r - 0.0185 - 0.0006 * Math.cos(turn * 20), Math.abs(o - top - 0.004) - 0.0062) - 0.001, len(Math.max(0, Math.abs(a - WRIST - 0.0205) - 0.0014), o - top - 0.004, z + 0.008) - 0.0026); }, 0.0015, 5, ARMBOX(1)), p((x, y, z) => { const [r, o] = face(x, y, z); return x < 0.4 ? 0.05 : Math.max(r - 0.0145, Math.abs(o - top - 0.0106) - 0.0014); }, 0.0016, 2, ARMBOX(1)), p((x, y, z) => { const [a, o] = armAt(x, y), u = a - WRIST, v = z + 0.008, r = len(u, v), turn = Math.atan2(u, v), mark = Math.max(Math.abs(r - 0.0118) - 0.0016, Math.abs(((turn / (Math.PI / 6)) % 1 + 1.5) % 1 - 0.5) * 0.0062 - 0.0006), hand = (ang, l) => { const x1 = Math.sin(ang), y1 = Math.cos(ang), t = Math.max(0, Math.min(l, u * x1 + v * y1)); return len(u - x1 * t, v - y1 * t) - 0.0008; }; return x < 0.4 ? 0.05 : Math.max(Math.min(mark, hand(0.9, 0.0085), hand(-1.1, 0.0062)), Math.abs(o - top - 0.0122) - 0.0009); }, 0.0009, 3, [0.485, 1.0, -0.03, 0.56, 1.075, 0.014])]; };
EXTRAS.bracelets = () => [p((x, y, z) => Math.min(loop(-1, WRIST + 0.006, 0.0056, 0.0056)(x, y, z), loop(-1, WRIST - 0.008, 0.0048, 0.0046)(x, y, z), loop(-1, WRIST - 0.0205, 0.0056, 0.0056)(x, y, z)), 0.0019, 5, ARMBOX(-1))];
EXTRAS.cuban = () => [p(hung(1.292, 0.0082, 0.0098, true).f, 0.0015, 5, [-0.13, 1.26, -0.14, 0.13, 1.5, 0.2])];
EXTRAS.medallion = () => { const { f, end: [, y0, z0] } = hung(1.225, 0.0042, 0.0062), cy = y0 - 0.032, cz = z0 + 0.004; return [p(f, 0.0018, 5, [-0.13, 1.2, -0.14, 0.13, 1.5, 0.2]), p((x, y, z) => { const u = x, v = y - cy, q = len(u, v), a = Math.atan2(u, v), star = q - 0.0175 * (0.62 + 0.38 * Math.abs(((a / (Math.PI * 2 / 5) % 1 + 1) % 1) * 2 - 1)), high = Math.max(0.0036 * step(0.0012, -0.0012, star), 0.0034 * step(0.0225, 0.0245, q)); return Math.max(q - 0.029, Math.abs(z - cz) - 0.0032 - high - 0.0016 * step(0.0024, 0.0008, len(q - 0.0262, (((a / (Math.PI / 12)) % 1 + 1) % 1 - 0.5) * 0.0068))) - 0.0008; }, 0.0013, 5, [-0.04, cy - 0.035, cz - 0.012, 0.04, cy + 0.035, cz + 0.014])]; };
/** A row of teeth, which only shows with a grill in, and a felt tongue. They hang from the head and from the jaw. */
export const teeth = (x, y, z) => { const X = Math.abs(x), bend = 0.103 - X * X * 5.5, gap = 0.0011 * step(0.0014, 0, Math.abs((X / 0.0105 + 0.5) % 1 - 0.5) * 0.0105); return Math.max(Math.abs(z - bend) - 0.003 + gap, Math.abs(y - seam(X) - 0.0058) - 0.0062 + gap, X - 0.042) - 0.0006; };
export const tongue = (x, y, z) => { const X = Math.abs(x); return egg(x, y - X * X * 1.4 + 0.0035 * step(0.006, 0, X), z, 0, 1.5195, 0.044, 0.036, 0.0075, 0.046); };
void box;
