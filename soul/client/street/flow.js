// Hands that flow: a hand goes along one curve through all its places, instead of stopping at each, and the wrist trails a little behind it.
import * as THREE from 'three';
const { min, max, sin, PI } = Math, V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z);
/** `keys`: [seconds, [numbers…]] in order. Gives the numbers at t, on a curve that passes smoothly through every key. */
export function along(keys, t) {
  const n = keys.length; if (t <= keys[0][0]) return [...keys[0][1]]; if (t >= keys[n - 1][0]) return [...keys[n - 1][1]]; let i = 0; while (t > keys[i + 1][0]) ++i;
  const [ta, a] = keys[i], [tb, b] = keys[i + 1], w = tb - ta, u = (t - ta) / w, u2 = u * u, u3 = u2 * u, before = keys[i - 1], after = keys[i + 2]; return a.map((v, j) => { const ma = before ? (b[j] - before[1][j]) / (tb - before[0]) * w : 0, mb = after ? (after[1][j] - v) / (after[0] - ta) * w : 0; return (2 * u3 - 3 * u2 + 1) * v + (u3 - 2 * u2 + u) * ma + (3 * u2 - 2 * u3) * b[j] + (u3 - u2) * mb; });
}
/** The same, but never past a key: for a hand that has to stop at somebody's chest. */
export function calm(keys, t) {
  const n = keys.length; if (t <= keys[0][0]) return [...keys[0][1]]; if (t >= keys[n - 1][0]) return [...keys[n - 1][1]]; let i = 0; while (t > keys[i + 1][0]) ++i; const h = keys[i + 1][0] - keys[i][0], u = (t - keys[i][0]) / h, u2 = u * u, u3 = u2 * u;
  return keys[i][1].map((v, j) => { const slope = k => (keys[k + 1][1][j] - keys[k][1][j]) / max(1e-6, keys[k + 1][0] - keys[k][0]), lean = k => { if (k <= 0 || k >= n - 1) return 0; const a = slope(k - 1), b = slope(k); return a * b <= 0 ? 0 : 2 * a * b / (a + b) * h; }; return (2 * u3 - 3 * u2 + 1) * v + (u3 - 2 * u2 + u) * lean(i) + (3 * u2 - 2 * u3) * keys[i + 1][1][j] + (u3 - u2) * lean(i + 1); });
}
/** The three vectors of a hand from nine numbers: where it is, which way the fingers point, which way the palm faces. `late`: how far the wrist trails, in seconds. */
export function hand(keys, t, late = 0.07) { const a = along(keys, t), b = along(keys, t - late); return { at: V(a[0], a[1], a[2]), fingers: V(b[3], b[4], b[5]).normalize(), palm: V(b[6], b[7], b[8]).normalize() }; }
/** 0 to 1 and a bit past it, then back: how a thing in a cartoon arrives. */
export const pop = u => u <= 0 ? 0 : u >= 1 ? 1 : 1 - Math.exp(-6 * u) * Math.cos(u * PI * 2.6) * (1 - u);
export const ease = (u, a = 0, b = 1) => { const t = min(1, max(0, (u - a) / (b - a))); return t * t * (3 - 2 * t); };
