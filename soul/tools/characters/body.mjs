// A soft hand puppet: the body is a grown-up from MakeHuman (CC0), read from the distances fit.py wrote; the head, the hands and the feet are sculpted here.
import { readFileSync } from 'node:fs';
import { inflateRawSync } from 'node:zlib';
import { join, cut, egg, rod, step } from './sdf.mjs';
import { ARM, onHand, FINGERS, EYE, EYE_R, REST, BONE, seam } from '../../client/characters/rig.js';
const [skins, tights] = (() => {
  const b = readFileSync(new URL('./person.bin', import.meta.url)), at = [0, 4, 8].map(i => b.readFloatLE(i)), c = b.readFloatLE(12), n = [16, 20, 24].map(i => b.readInt32LE(i)), raw = inflateRawSync(b.subarray(28)), all = new Int16Array(raw.buffer.slice(raw.byteOffset, raw.byteOffset + raw.length)), many = n[0] * n[1] * n[2];
  return [0, 1].map(k => { const v = new Float32Array(many); for (let i = 0, was = 0; i < many; ++i) { was = i % n[2] ? was + all[k * many + i] : all[k * many + i]; v[i] = was * 0.00005; } return grid(at, c, n, v); });
})();
/** Reads a grid of distances smoothly, the same on both sides. */
function grid([ox, oy, oz], c, [nx, ny, nz], v) {
  const w = new Float64Array(9);
  return (x, y, z) => {
    const a = (Math.abs(x) - ox) / c, b = (y - oy) / c, e = (z - oz) / c, i = Math.min(nx - 2.01, Math.max(1, a)), j = Math.min(ny - 2.01, Math.max(1, b)), k = Math.min(nz - 2.01, Math.max(1, e)), out = a !== i || b !== j || e !== k ? Math.hypot(a - i, b - j, e - k) * c : 0;
    const I = Math.round(i), J = Math.round(j), K = Math.round(k), f = i - I, g = j - J, h = k - K;
    w[0] = 0.5 * (0.5 - f) ** 2; w[1] = 0.75 - f * f; w[2] = 0.5 * (0.5 + f) ** 2; w[3] = 0.5 * (0.5 - g) ** 2; w[4] = 0.75 - g * g; w[5] = 0.5 * (0.5 + g) ** 2; w[6] = 0.5 * (0.5 - h) ** 2; w[7] = 0.75 - h * h; w[8] = 0.5 * (0.5 + h) ** 2;
    let s = 0; for (let p = 0; p < 3; ++p) for (let q = 0; q < 3; ++q) { const o = ((I + p - 1) * ny + J + q - 1) * nz + K; s += w[p] * w[3 + q] * (w[6] * v[o - 1] + w[7] * v[o] + w[8] * v[o + 1]); }
    return s + out;
  };
}
/** Two legs, with air between them. */
const split = (d, x, y, gap) => { if (y > 0.86) return d; const g = gap - Math.abs(x) - Math.max(0, y - 0.79) * 1.2, k = 0.02, h = Math.max(k - Math.abs(d - g), 0) / k; return Math.max(d, g) + h * h * k * 0.25; };
const legLow = (x, y, z) => rod(Math.abs(x), y, z, 0.096, 0.47, 0.002, 0.103, 0.1, -0.014, 0.05, 0.036);
export const neck = (x, y, z) => rod(x, y, z, 0, 1.39, -0.022, 0, 1.54, -0.008, 0.052, 0.046);
/** The smooth body that clothes are cut round: arms, trunk and legs, and a neck that goes on up. */
export function form(x, y, z) {
  let d = split(tights(x, y, z), x, y, 0.0135); if (y < 0.2) d += (legLow(x, y, z) - d) * step(0.2, 0.13, y);
  if (y > 1.28) { const top = y - 1.432 - Math.max(0, Math.abs(x) - 0.06), k = 0.02, h = Math.max(k - Math.abs(d - top), 0) / k; d = Math.max(d, top) + h * h * k * 0.25; d = join(d, neck(x, y, z), 0.045); }
  if (y > 1.0 && y < 1.36 && Math.abs(x) < 0.09) d = join(d, egg(x, y, z, 0, 1.24, 0.03, 0.075, 0.1, 0.05), 0.05);
  return d;
}
export const torso = form, leg = form, arm = form;
// Shoes are made round this foot.
export function foot(x, y, z) {
  const X = Math.abs(x);
  let d = rod(X, y, z, 0.103, 0.12, -0.014, 0.103, 0.06, -0.018, 0.03, 0.034);
  d = join(d, egg(X, y, z, 0.103, 0.032, -0.036, 0.03, 0.033, 0.034), 0.02);
  d = join(d, rod(X, y, z, 0.104, 0.06, 0.0, 0.112, 0.026, 0.092, 0.034, 0.024), 0.03);
  d = join(d, egg(X, y, z, 0.112, 0.022, 0.085, 0.043, 0.021, 0.045), 0.02);
  for (const [tx, tz, r] of [[0.088, 0.142, 0.0135], [0.106, 0.143, 0.0105], [0.12, 0.138, 0.0098], [0.133, 0.13, 0.0092], [0.144, 0.12, 0.0086]]) d = join(d, rod(X, y, z, tx, 0.017, tz - 0.035, tx, 0.0125, tz, r, r * 0.96), 0.006);
  return Math.max(d, 0.001 - y);
}
/** The soft shape inside the head, without ears, nose or mouth. Hair and hats sit on it. */
export const skull = (x, y, z) => join(egg(x, y, z, 0, 1.64, -0.008, 0.099, 0.108, 0.1), egg(x, y, z, 0, 1.553, 0.013, 0.104, 0.066, 0.094), 0.06);
/** How far the mouth goes to the sides, and back. */
export const MOUTH = 0.08;
/** One soft shape that opens all the way across, a ball for a nose, and flat round ears. The eyes are balls of their own, sunk in halfway. */
export function head(x, y, z) {
  const X = Math.abs(x); let d = skull(x, y, z);
  const e = Math.hypot(X - 0.117, (y - 1.592) * 0.8, z + 0.008); d = join(d, Math.max(e - 0.027, Math.abs(X - 0.11) - 0.007), 0.012);
  if (z > -0.01 && y < 1.6) {
    // Two lips rolled over the edge, ending in a soft corner, and the slot between them.
    const u = Math.abs(y - seam(X)), end = Math.max(0, X - MOUTH + 0.006); d = join(d, Math.hypot(d * 0.95, (u - 0.0068) * (1 - 0.2 * step(0, 0.008, end)), end) - 0.0048, 0.005);
    d = cut(d, Math.max(u - 0.0022, X - MOUTH, 0.012 - z), 0.0025); d = cut(d, egg(X, y - seam(X) + 1.5295, z, 0, 1.5295, 0.037, 0.078, 0.017, 0.058), 0.002);
  }
  d = join(d, egg(X, y, z, 0, 1.585, 0.117, 0.0235, 0.02, 0.0235), 0.003);
  return y < 1.56 ? join(d, neck(x, y, z), 0.012) : d;
}
/** Where things go on this head. */
export const SPOTS = { lobe: [0.119, 1.572, -0.008], rim: i => [0.1185, 1.613 - i * 0.0085, -0.018 + i * 0.001], wing: [0.0188, 1.58, 0.13], septum: [0, 1.566, 0.1285], brow: [0.05, 1.68, 0.07], lip: [0.022, 1.514, 0.109], lips: X => [X, seam(X), 0.111] };
/** A soft hand: four fingers sewn side by side, and a thumb. The bones inside are still those of a whole hand. */
const mitt = (() => {
  const p = [], T = [onHand(0.018, 0.02, 0.006), onHand(0.055, 0.052, 0.012), onHand(0.088, 0.066, 0.017)], W = REST[BONE.handL];
  for (const [across, start, length, thick] of FINGERS) { const a = onHand(start - 0.022, across * 0.95, 0), b = onHand(start + length * 0.45, across * 1.12, 0.003), c = onHand(start + length * 0.9, across * 1.15, 0.014); p.push([a, b, thick * 1.4, thick * 1.34], [b, c, thick * 1.34, thick * 1.26]); }
  p.push([T[0], T[1], 0.02, 0.0165], [T[1], T[2], 0.0165, 0.0145]);
  return (x, y, z) => { const X = Math.abs(x), u = X - W[0], v = y - W[1], w = z - W[2], a = u * ARM.x + v * ARM.y, n = u * ARM.y - v * ARM.x; let d = join(egg(a, w, n, 0.05, 0.001, 0, 0.062, 0.045, 0.021), rod(a, w, n, -0.06, 0, 0, 0.03, 0, 0, 0.029, 0.026), 0.02); for (const [q, r, r1, r2] of p) d = join(d, rod(X, y, z, ...q, ...r, r1, r2), 0.006); return d; };
})();
export const hand = mitt;
export const NECKLINE = 1.43;
export function skin(x, y, z) {
  const X = Math.abs(x);
  const upper = () => join(head(x, y, z), y < 1.5 ? form(x, y, z) + 0.0012 : 1, 0.02); if (y > 1.42 && X < 0.17) return upper();
  if (X > 0.475 && y < 1.07 && y > 0.83) return mitt(x, y, z);
  // Skin never reaches outside the smooth form that clothes are cut round.
  let d = split(skins(x, y, z), x, y, 0.016); if (y > 0.2 && y < 1.4 && X < 0.46) d = Math.max(d, form(x, y, z) + 0.0012); if (y > 1.37 && X < 0.17) d += (upper() - d) * step(1.37, 1.42, y);      // the neck grows out of the chest without a step
  return y > 0.13 ? d : Math.max(d + (foot(x, y, z) - d) * step(0.13, 0.085, y), 0.001 - y);
}
void EYE; void EYE_R;
