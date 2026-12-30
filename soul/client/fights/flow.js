// How one pose goes over into the next: a curve through all of them, so nothing stops at every pose on its way. It never swings
// past a pose either, so whatever touches the ground or the other one in a pose still does.
const { min, max, abs, sign } = Math, clamp = (v, a = 0, b = 1) => min(b, max(a, v));
/** How a stretch is gone through when it isn't even: `quick` sets off at once, `falls` gets faster to the end. */
export const quick = Symbol('quick'), falls = Symbol('falls');
const tangent = (a, b, ha, hb) => a * b <= 0 ? 0 : sign(a) * min(abs(a), abs(b), abs((a * hb + b * ha) / (ha + hb)) / 1) * 1.5;
/** `list` is [when, value, how]. The value at `t`. */
export function curve(t, list, get = v => v) {
  const n = list.length; if (t <= list[0][0]) return get(list[0][1]); if (t >= list[n - 1][0]) return get(list[n - 1][1]); let i = 0; while (i < n - 2 && t > list[i + 1][0]) ++i;
  const at = k => list[k][0], v = k => get(list[k][1]), h = at(i + 1) - at(i), s = (v(i + 1) - v(i)) / h, how = list[i][2], u = clamp((t - at(i)) / h);
  const m0 = how === quick ? s * 2.2 : how === falls ? 0 : i ? tangent((v(i) - v(i - 1)) / (at(i) - at(i - 1)), s, at(i) - at(i - 1), h) : 0, m1 = how === falls ? s * 2 : i < n - 2 ? tangent(s, (v(i + 2) - v(i + 1)) / (at(i + 2) - at(i + 1)), h, at(i + 2) - at(i + 1)) : 0, w = u * u, c = w * u;
  return (2 * c - 3 * w + 1) * v(i) + (c - 2 * w + u) * h * m0 + (3 * w - 2 * c) * v(i + 1) + (c - w) * h * m1;
}
/** Things that lead and things that trail, in seconds: hips go first, then the back, then arms, and hands and the head last. */
const LEAD = { hr: 0.03, hx: 0.03, hz: 0.03, ty: 0.016, tx: 0.012, tz: 0.012, nx: -0.012, ny: -0.012, grip: -0.01 };
/** A whole pose at `t`. `loose` is how much its parts lead and trail one another, 0 to 1. */
export function flow(t, list, keys, rest, loose = 0) { const out = {}; for (const k of keys) out[k] = curve(t + (LEAD[k] ?? 0) * loose, list, p => p[k] ?? rest[k] ?? 0); return out; }
