// Distance functions: how far a point is from a shape, negative inside. Everything about the characters is sculpted from these.
export const clamp = (x, a = 0, b = 1) => x < a ? a : x > b ? b : x;
export const mix = (a, b, t) => a + (b - a) * t;
export const step = (a, b, x) => { const t = clamp((x - a) / (b - a)); return t * t * (3 - 2 * t); };
export const len = Math.hypot;
/** Joins two shapes with a fillet of about k. */
export const join = (a, b, k) => { const h = Math.max(k - Math.abs(a - b), 0) / k; return Math.min(a, b) - h * h * k * 0.25; };
export const cut = (a, b, k) => -join(-a, b, k);          // a without b
export const meet = (a, b, k) => -join(-a, -b, k);        // where both are
export const ball = (x, y, z, cx, cy, cz, r) => len(x - cx, y - cy, z - cz) - r;
export function egg(x, y, z, cx, cy, cz, rx, ry, rz) {
  x -= cx; y -= cy; z -= cz;
  const a = x / rx, b = y / ry, c = z / rz, k0 = Math.sqrt(a * a + b * b + c * c);
  if (k0 < 1e-6) return -Math.min(rx, ry, rz);
  const d = x / (rx * rx), e = y / (ry * ry), f = z / (rz * rz);
  return k0 * (k0 - 1) / Math.sqrt(d * d + e * e + f * f);
}
/** A rod from a to b whose radius goes from r1 to r2. */
export function rod(x, y, z, ax, ay, az, bx, by, bz, r1, r2 = r1) {
  const dx = bx - ax, dy = by - ay, dz = bz - az, px = x - ax, py = y - ay, pz = z - az;
  const t = clamp((px * dx + py * dy + pz * dz) / (dx * dx + dy * dy + dz * dz));
  return len(px - dx * t, py - dy * t, pz - dz * t) - (r1 + (r2 - r1) * t);
}
export function box(x, y, z, cx, cy, cz, hx, hy, hz, r) {
  const a = Math.abs(x - cx) - hx + r, b = Math.abs(y - cy) - hy + r, c = Math.abs(z - cz) - hz + r;
  return len(Math.max(a, 0), Math.max(b, 0), Math.max(c, 0)) + Math.min(Math.max(a, b, c), 0) - r;
}
/** A ring lying flat, stretched to rx by rz. */
export function ring(x, y, z, cx, cy, cz, rx, rz, r, ry = r) {
  x -= cx; y -= cy; z -= cz;
  const a = x / rx, b = z / rz, k = Math.sqrt(a * a + b * b) || 1e-6, g = Math.sqrt((x / rx / rx) ** 2 + (z / rz / rz) ** 2) || 1e-6;
  return (len(k * (k - 1) / g, y * r / ry) - r) * Math.min(1, ry / r);
}
export const hash = (x, y, z) => { let n = Math.imul(x | 0, 374761393) ^ Math.imul(y | 0, 668265263) ^ Math.imul(z | 0, 2147483647 ^ 73856093); n = Math.imul(n ^ (n >>> 13), 1274126177); return ((n ^ (n >>> 16)) >>> 0) / 4294967296; };
/** Smooth noise, -1 to 1. */
export function noise(x, y, z) {
  const i = Math.floor(x), j = Math.floor(y), k = Math.floor(z), f = x - i, g = y - j, h = z - k, u = f * f * (3 - 2 * f), v = g * g * (3 - 2 * g), w = h * h * (3 - 2 * h);
  const q = (a, b, c) => hash(i + a, j + b, k + c);
  return 2 * mix(mix(mix(q(0, 0, 0), q(1, 0, 0), u), mix(q(0, 1, 0), q(1, 1, 0), u), v), mix(mix(q(0, 0, 1), q(1, 0, 1), u), mix(q(0, 1, 1), q(1, 1, 1), u), v), w) - 1;
}
export const random = seed => () => { seed = (seed + 0x6d2b79f5) | 0; let t = Math.imul(seed ^ (seed >>> 15), 1 | seed); t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t; return ((t ^ (t >>> 14)) >>> 0) / 4294967296; };
