// The fine work of stuff.js for computers without a graphics card: the same stitches, seams, ribs and strands of hair, one spot at a time, for picture.js.
import { STUFF as S } from './stuff.js';
const { sin, cos, abs, exp, floor, atan2, hypot, sign, min, max } = Math, TAU = 6.2832;
const step = (a, b, x) => { let t = (x - a) / (b - a); t = t < 0 ? 0 : t > 1 ? 1 : t; return t * t * (3 - 2 * t); }, fract = x => x - floor(x), mix = (a, b, t) => a + (b - a) * t;
// Numbers out of a table: the same everywhere, and quicker than sines.
const ROLL = new Float32Array(4096).map((_, i) => fract(sin(i * 12.9898 + 4.1) * 43758.5453)), at = (i, j, k) => ROLL[(Math.imul(i, 73856093) ^ Math.imul(j, 19349663) ^ Math.imul(k, 83492791)) >>> 7 & 4095];
export function lump(x, y, z) {
  const i = floor(x), j = floor(y), k = floor(z); let u = x - i, v = y - j, w = z - k; u = u * u * (3 - 2 * u); v = v * v * (3 - 2 * v); w = w * w * (3 - 2 * w);
  return mix(mix(mix(at(i, j, k), at(i + 1, j, k), u), mix(at(i, j + 1, k), at(i + 1, j + 1, k), u), v), mix(mix(at(i, j, k + 1), at(i + 1, j, k + 1), u), mix(at(i, j + 1, k + 1), at(i + 1, j + 1, k + 1), u), v), w);
}
let h = 0; const thread = [0, 0, 0], times = (c, m) => { c[0] *= m; c[1] *= m; c[2] *= m; };
const dash = (v, n) => step(0.12, 0.24, abs(fract(v * n) - 0.5));
/** A groove where two pieces meet, and a row of thick thread on each side of it. */
function seam(d, along, t, show, c) {
  if (abs(d) > 0.009) return; h -= 0.0011 * exp(-d * d / 0.0000036) * show; const row = step(0.0018, 0.0008, abs(abs(d) - 0.0056)) * dash(along, 88) * show; h += row * 0.0006;
  const dark = 1 - 0.22 * exp(-d * d / 0.000003) * show; for (let q = 0; q < 3; ++q) c[q] = mix(c[q], t[q], row * 0.85) * dark;
}
/** Changes the colour `c` of one spot and gives back its height in metres. stuff, hem, sleeve: from stuffOf. x, y, z: where it was sculpted. across: -1 to 1, from one side of a lock of hair to the other. size: how much of the character one dot covers. */
export function work(stuff, hem, sleeve, x, y, z, across, size, c) {
  h = 0; const k = stuff + 0.5 | 0; if (!k) return 0;
  const fine = 1 - step(0.0007, 0.0026, size), show = 1 - step(0.0025, 0.0075, size), X = abs(x), along = (X - 0.163) * 0.7193 - (y - 1.372) * 0.6947, over = (X - 0.163) * 0.6947 + (y - 1.372) * 0.7193, top = y > 0.8 && k !== S.denim, arm = top && along > 0 && over > -0.09;
  if (k === S.skin) {
    const a = lump(x * 800, y * 800, z * 800), b = lump(x * 330, y * 330, z * 330), fuzz = 0.5 + hem * 1.7, tone = lump(x * 26, y * 26, z * 26) - 0.5; h += (a * 0.00026 + b * 0.0002) * show * fuzz; times(c, mix(1, 1 + (0.1 * a + 0.11 * b - 0.105) * min(1.6, fuzz), show)); c[0] *= 1 + 0.1 * tone; c[1] *= 1 + 0.02 * tone; c[2] *= 1 - 0.02 * tone;
    for (let q = 0; q < 3; ++q) thread[q] = c[q] * 0.75; if (y > 1.6) seam(z + 0.03, y, thread, 0.55 * show * step(0.02, 0.05, X), c); if (X > 0.2 && y > 0.9) seam(z + 0.012, y - x, thread, 0.55 * show, c); return h;
  }
  if (k === S.strands || k === S.plait || k === S.loc) return hair(hem > 0.5 ? S.strands : k, x, y, z, across, size, show, c);
  if (k <= 7 || k === S.mesh || k >= 20 && k <= 22) {
    const down = arm ? along : y, bend = arm ? exp(-(((along - 0.26) / 0.07) ** 2)) : exp(-(((y - 0.47) / 0.09) ** 2)) + exp(-(((y - 0.84) / 0.05) ** 2)) * 0.7 + exp(-(((y - 1) / 0.06) ** 2)) * 0.5;
    if (k !== S.rib) h += (lump(x * 13 + 9, down * 38 + X * 22 + 9, z * 15 + 9) - 0.5) * 0.0075 * (0.45 + bend);
  }
  if (k === S.denim) { thread[0] = 0.62; thread[1] = 0.33; thread[2] = 0.1; } else { const light = (c[0] + c[1] + c[2]) * 0.33 > 0.3; for (let q = 0; q < 3; ++q) thread[q] = light ? c[q] * 0.8 : c[q] * 1.35 + 0.012; }
  const round = atan2(z + 0.012, over), t = thread;
  if (k === S.denim || k === S.cotton || k === S.fleece || k === S.track || k === S.mesh) {
    if (!top || y < 1 && hem < 0.8) {
      if (X > 0.12) seam(z + 0.004, y, t, show, c);
      if (z > 0.02 && y > 0.87 && k === S.denim) { seam(hypot(X - 0.155, y - 0.99) - 0.062, atan2(X - 0.155, y - 0.99) * 0.062, t, show, c); if (x > 0 && y > 0.88) seam(x - 0.018, y, t, show, c); }
    } else {
      if (!arm && y < 1.27 && X > 0.09) seam(z + 0.006, y, t, show * 0.8, c); if (over > -0.085 && (sleeve < 8.5 || k === S.fleece || k === S.track)) seam(along - 0.014, round * 0.055, t, show * step(-0.07, -0.045, over), c); if (arm && sleeve < 8.5) seam(along - sleeve + 0.022, round * 0.055, t, show, c);
    }
    if (!arm && hem > -1) seam(y - hem - 0.024, atan2(top ? x : X - 0.104, z) * (top ? 0.13 : 0.09), t, show, c);
  }
  switch (k) {
    case S.denim: { const s = sin((x + z) * 1500 + y * 2100), worn = 0.55 * exp(-(((y - 0.56) / 0.15) ** 2) - ((X - 0.108) / 0.045) ** 2) * step(0, 0.05, z) * (0.6 + 0.6 * lump(x * 60, y * 160, z * 60)); times(c, 1 + 0.14 * s * fine); h += s * 0.00012 * fine; for (let q = 0; q < 3; ++q) c[q] = mix(c[q], c[q] * 1.75 + 0.02, worn); break; }
    case S.cotton: h += sin(y * 2300) * sin((x + z) * 2300) * 0.00014 * fine; break;
    case S.fleece: h += (lump(x * 420, y * 420, z * 420) - 0.5) * 0.0008 * fine; break;
    case S.rib: { const s = sin(along > 0.2 && over > -0.09 ? round * 22 : y > 1.3 ? atan2(x, z + 0.02) * 46 : y < 0.3 ? atan2(X - 0.104, z) * 24 : atan2(x, z) * 62) * show; h += s * 0.0011; times(c, 1 + 0.14 * s); break; }
    case S.puffer: { const v = arm && along > 0.05 ? along : y + 0.012, d = (fract(v / 0.066 + 0.5) - 0.5) * 0.066, u = arm ? round * 0.07 : atan2(x, z) * 0.16, near = exp(-d * d / 0.00022), row = step(0.0024, 0.001, abs(d)) * dash(u, 88) * show; h += sin(u * 620 + lump(x * 40, y * 40, z * 40) * 7) * 0.0011 * near * show; for (let q = 0; q < 3; ++q) c[q] = mix(c[q] * (1 - 0.22 * near), t[q], row * 0.7); break; }
    case S.zip: { const s = step(-0.3, 0.3, sin(y * 1150 + (x > 0 ? 3.14 : 0))); h += s * 0.0016 * show; times(c, mix(1, 0.45 + 0.75 * s, show)); break; }
    case S.lace: { const s = sin((x + y) * 1250) * sin((x - y) * 1250); h += s * 0.0006 * fine; times(c, 1 + 0.16 * s * fine); break; }
    case S.sole: { const ridge = y < -0.012 ? sin((z * 0.8 + X) * 640) : 0, d = y + 0.0085, g = exp(-d * d / 0.000003), row = step(0.0016, 0.0007, abs(y - 0.0045)) * dash(z + X, 100) * show; h += ridge * 0.0009 * show - 0.0016 * g + row * 0.0008; times(c, (1 + 0.1 * ridge * show) * (1 - 0.35 * g * show) * (1 - 0.45 * row)); break; }
    case S.shoe: case S.leather: {
      const side = step(0.018, 0.026, abs(X - 0.108)); if (z < 0.07) { seam(z - 0.012 - y * 0.55, y, t, show * side, c); seam(z + 0.046 + y * 0.22, y, t, show, c); }
      if (k === S.shoe && z > 0.095 && y > 0.036 && hypot(X - 0.113, z - 0.115) < 0.024) { const hole = step(0.24, 0.16, hypot(fract((X - 0.113) / 0.0085 + 0.5) - 0.5, fract(z / 0.0085 + 0.5) - 0.5)) * show; h -= hole * 0.0012; times(c, 1 - 0.6 * hole); }
      h += (lump(x * 300, y * 300, z * 300) - 0.5) * (k === S.leather ? 0.001 : 0.0004) * fine; break; }
    case S.mesh: { const v = y / 0.0062, u = (X + z) / 0.0062 + 0.5 * (floor(v) & 1), hole = step(0.3, 0.18, hypot(fract(u) - 0.5, fract(v) - 0.5)) * show * (1 - step(0.0012, 0.003, size)); h -= hole * 0.0007; times(c, 1 - 0.35 * hole); break; }
    case S.canvas: {
      const turn = atan2(x, z + 0.012) / 1.0471976 + 0.5, out = hypot(x, z + 0.012), d = (fract(turn + 0.5) - 0.5) * 1.0472 * out;
      if (y > 1.692 && y < 1.762) { seam(d, y, t, show, c); const o = hypot((fract(turn) - 0.5) * 1.0472 * out, y - 1.733); h += 0.0011 * step(0.0022, 0.0008, abs(o - 0.0042)) * show; times(c, 1 - 0.6 * step(0.0032, 0.002, o) * show); }
      if (out > 0.112 && y < 1.69) { const row = step(0.0016, 0.0007, abs((fract((out - 0.112) / 0.0105) - 0.5) * 0.0105)) * dash(atan2(x, z), 13) * show; h += row * 0.0004; for (let q = 0; q < 3; ++q) c[q] = mix(c[q], t[q], row * 0.7); }
      h += sin(y * 1900) * sin((x + z) * 1900) * 0.00012 * fine; break; }
    case S.plaid: { const u = arm ? round * 0.06 : y > 0.8 || y > 0.5 && hem < -1 ? atan2(x, z) * 0.15 : atan2(X - 0.1, z) * 0.08, f = abs(fract(u / 0.058) - 0.5), g = abs(fract((arm ? along : y) / 0.058) - 0.5), wide = (step(0.27, 0.25, f) + step(0.27, 0.25, g)) * 0.5, line = max(step(0.03, 0.012, abs(f - 0.42)), step(0.03, 0.012, abs(g - 0.42))) * 0.62; for (let q = 0; q < 3; ++q) c[q] = mix(mix(c[q], c[q] * 0.32, wide), [0.78, 0.74, 0.68][q], line); break; }
    case S.stripes: { const s = step(0.24, 0.26, abs(fract((arm ? along : y) / 0.044) - 0.5)) * 0.9; c[0] = mix(c[0], 0.8, s); c[1] = mix(c[1], 0.78, s); c[2] = mix(c[2], 0.74, s); break; }
    case S.camo: { const u = x * 17, v = y * 24, w = z * 17, a = lump(u, v, w) * 0.7 + lump(u * 2.3 + 5, v * 2.3 + 5, w * 2.3 + 5) * 0.3, b = lump(u * 1.2 + 21, v * 1.2 + 21, w * 1.2 + 21) * 0.7 + lump(u * 2.7 + 9, v * 2.7 + 9, w * 2.7 + 9) * 0.3, d = lump(u * 1.5 + 40, v * 1.5 + 40, w * 1.5 + 40) * 0.7 + lump(u * 3, v * 3, w * 3) * 0.3; for (let q = 0; q < 3; ++q) { const m = c[q]; c[q] = mix(mix(mix(m, m * 0.36, step(0.53, 0.55, a)), m * 1.7 + 0.05, step(0.6, 0.62, b)), m * 0.1, step(0.64, 0.66, d)); } break; }
    case S.fur: { const o = lump(x * 40, y * 40, z * 40) * 3, a = lump(x * 150 + o, y * 46 + o, z * 150 + o), b = lump(x * 420, y * 120, z * 420); h += (a * 0.006 + b * 0.002) * show; times(c, mix(1, 0.55 + 0.7 * a + 0.2 * b, show)); break; }
    case S.chunky: case S.knit: { const knit = k === S.knit, u = knit ? atan2(x, z + 0.012) * 0.1 / 0.0052 : (arm ? round * 0.06 : atan2(x, z) * 0.15) / 0.0085, s = abs(fract(u) - 0.5), v = sin(((knit ? y : arm ? along : y) / (knit ? 0.0042 : 0.0062) + s * (knit ? 1.5 : 1.6)) * TAU), much = knit ? 1 - step(0.0012, 0.0032, size) : show; h += ((0.5 - s) * (knit ? 0.0016 : 0.0022) + v * (knit ? 0.0004 : 0.0007)) * much; times(c, mix(1, (knit ? 0.8 + 0.34 * (1 - 2 * s) + 0.09 * v : 0.78 + 0.3 * (1 - 2 * s) + 0.12 * v), much)); break; }
    case S.ice: { const i = floor(x * 620), j = floor(y * 620), l = floor(z * 620), a = at(i, j, l) - 0.5, b = at(j, l, i) - 0.5, d = at(l, i, j) - 0.5; h += ((x * 620 - i - 0.5) * a + (y * 620 - j - 0.5) * b + (z * 620 - l - 0.5) * d) * 0.0022 * show; times(c, mix(1, 0.62 + 0.8 * fract(a * 7 + b * 3), show)); break; }
    case S.eye: { const a = Math.acos(min(1, max(-1, z))), u = atan2(y, x), ring = step(0.272, 0.3, a) * step(0.462, 0.43, a), fibre = sin(u * 37 + sin(u * 11) * 2) * 0.5 + sin(u * 71 + a * 14) * 0.5, m = step(0.75, 1.25, a) * 0.55; times(c, (1 + ring * (0.3 * fibre + 0.5 * step(0.36, 0.29, a) - 0.35 * step(0.39, 0.455, a))) * (1 - 0.3 * step(0, 0.6, y))); c[1] *= 1 - 0.2 * m; c[2] *= 1 - 0.24 * m; break; }
    case S.curls: { let a = lump(x * 105, y * 105, z * 105); const b = lump(x * 330, y * 330, z * 330); a *= a * 1.4; h += (a * 0.0085 + b * 0.002) * show; times(c, mix(1, 0.62 + 0.75 * a, show)); break; }
    case S.short: { const s = lump(x * 420 + y * 160 * sign(x), y * 130, z * 300); h += s * 0.0016 * show; times(c, mix(1, 0.72 + 0.56 * s, show)); break; }
  }
  if (top) h *= step(0, 0.007, abs(max(-along, -0.09 - over)));
  return h;
}
function hair(k, x, y, z, across, size, show, c) {
  const turn = atan2(x, z + 0.008), w = lump(x * 26, y * 6, z * 26) * 2.6 + sin(y * 30) * 0.3, seen = n => 1 - step(0.45, 1, size * n / (TAU * 0.12));
  const one = sin(turn * 61 + w * 1.3), two = sin(turn * 149 + w * 2.6 + 1), three = sin(turn * 331 + w * 4.1), a = seen(61), b = seen(149), d = seen(331);
  if (k === S.strands) { h += one * 0.0008 * a + two * 0.0005 * b + three * 0.00028 * d; times(c, 1 + 0.08 * one * a + 0.15 * two * b + 0.24 * three * d); return h; }
  // Down a braid; over the top of the head, from front to back.
  const v = y < 1.6 ? z < 0 ? y : 1.9456 + 1.6 - y : 1.6 + 0.11 * atan2(y - 1.6, -z);
  if (k === S.plait) { const s = fract(v / 0.0155 + abs(across) * 0.62 + (across > 0 ? 0.5 : 0)), pad = sin(s * 3.1416), gap = 1 - step(0, 0.3, pad), hairs = sin(s * 25 + across * 3); h += (pad * 0.0024 + hairs * 0.0003) * show * step(0, 0.2, abs(across)); times(c, mix(1, (0.7 + 0.5 * pad) * (1 - 0.62 * gap) * (1 + 0.16 * hairs), show)); return h; }
  const s = sin(v * 330 + across * 3.6 + lump(x * 60, y * 45, z * 60) * 7), fuzz = lump(x * 520, y * 260, z * 520); h += (s * 0.001 + fuzz * 0.0012) * show; times(c, mix(1, 0.76 + 0.09 * s + 0.5 * fuzz, show)); return h;
}
