// The body and head, sculpted from scratch. One person of no particular sex or size; client/characters/rig.js makes everyone else from it.
import { join, cut, ball, egg, rod, box, step, mix } from './sdf.mjs';
import { ARM, onHand, FINGERS, EYE, EYE_R, OPEN, opening, REST, BONE } from '../../client/characters/rig.js';
const SH = REST[BONE.armL], EL = REST[BONE.forearmL], WR = REST[BONE.handL];

export function torso(x, y, z, k = 0.05) {
  const X = Math.abs(x);
  let d = egg(x, y, z, 0, 0.94, -0.006, 0.136, 0.105, 0.09);
  d = join(d, egg(x, y, z, 0, 1.085, 0.0, 0.112, 0.15, 0.079), k);
  d = join(d, egg(x, y, z, 0, 1.25, -0.008, 0.132, 0.155, 0.09), k);
  d = join(d, rod(X, y, z, 0, 1.372, -0.014, 0.125, 1.362, -0.014, 0.05, 0.044), k);
  d = join(d, egg(x, y, z, 0, 1.3, 0.036, 0.108, 0.058, 0.044), 0.05);
  d = join(d, rod(X, y, z, 0.12, 1.385, -0.02, 0.02, 1.45, -0.022, 0.023, 0.032), 0.05);
  d = join(d, egg(X, y, z, 0.066, 0.9, -0.05, 0.068, 0.076, 0.058), 0.04);
  return d;
}
export function arm(x, y, z) {
  const X = Math.abs(x);
  let d = rod(X, y, z, ...SH, ...EL, 0.045, 0.034);
  d = join(d, ball(X, y, z, SH[0] - 0.006, SH[1] - 0.012, SH[2], 0.0475), 0.02);
  d = join(d, rod(X, y, z, ...EL, ...WR, 0.034, 0.0235), 0.015);
  const at = t => [mix(EL[0], WR[0], t), mix(EL[1], WR[1], t), mix(EL[2], WR[2], t)], a = at(0.08), b = at(0.42);
  return join(d, rod(X, y, z, a[0], a[1], a[2] - 0.003, ...b, 0.036, 0.032), 0.02);
}
const palm = [];
for (const [across, from, length, thick] of FINGERS) {
  const a = onHand(from - 0.022, across * 0.93, 0.0), b = onHand(from + length * 0.48, across * 1.1, 0.003), c = onHand(from + length * 0.8, across * 1.13, 0.011), e = onHand(from + length, across * 1.13, 0.02);
  palm.push([a, b, thick * 1.02, thick * 0.95], [b, c, thick * 0.95, thick * 0.88], [c, e, thick * 0.88, thick * 0.8]);
}
const T = [onHand(0.018, 0.022, 0.006), onHand(0.048, 0.05, 0.011), onHand(0.072, 0.0635, 0.014), onHand(0.094, 0.07, 0.017)];
export function hand(x, y, z) {
  const X = Math.abs(x), u = X - WR[0], v = y - WR[1], w = z - WR[2], a = u * ARM.x + v * ARM.y, n = u * ARM.y - v * ARM.x;
  let d = egg(a, w, n, 0.05, 0.001, 0.0, 0.056, 0.04, 0.0165);
  d = join(d, box(a, w, n, 0.062, 0, 0.0, 0.03, 0.036, 0.0118, 0.0115), 0.016);
  d = join(d, rod(a, w, n, -0.03, 0, 0, 0.03, 0, 0, 0.022, 0.021), 0.02);
  for (let f = 0; f < 4; ++f) { const q = palm.slice(f * 3, f * 3 + 3); let one = 1; for (const [p, r, r1, r2] of q) one = join(one, rod(X, y, z, ...p, ...r, r1, r2), 0.004); d = join(d, one, 0.007); }
  let t = rod(X, y, z, ...T[0], ...T[1], 0.0165, 0.0125); t = join(t, rod(X, y, z, ...T[1], ...T[2], 0.0125, 0.0112), 0.004); t = join(t, rod(X, y, z, ...T[2], ...T[3], 0.0112, 0.0088), 0.004);
  return join(d, t, 0.014);
}
export function leg(x, y, z) {
  const X = Math.abs(x);
  let d = rod(X, y, z, 0.082, 0.875, -0.002, 0.095, 0.51, 0.006, 0.077, 0.0485);
  d = join(d, egg(X, y, z, 0.096, 0.494, 0.016, 0.032, 0.04, 0.036), 0.02);
  d = join(d, rod(X, y, z, 0.096, 0.47, 0.002, 0.103, 0.1, -0.014, 0.0435, 0.029), 0.02);
  return join(d, egg(X, y, z, 0.1, 0.355, -0.018, 0.044, 0.1, 0.044), 0.03);
}
export function foot(x, y, z) {
  const X = Math.abs(x);
  let d = rod(X, y, z, 0.103, 0.12, -0.014, 0.103, 0.06, -0.018, 0.03, 0.034);
  d = join(d, egg(X, y, z, 0.103, 0.032, -0.036, 0.03, 0.033, 0.034), 0.02);
  d = join(d, rod(X, y, z, 0.104, 0.06, 0.0, 0.112, 0.026, 0.092, 0.034, 0.024), 0.03);
  d = join(d, egg(X, y, z, 0.112, 0.022, 0.085, 0.043, 0.021, 0.045), 0.02);
  for (const [tx, tz, r] of [[0.088, 0.142, 0.0135], [0.106, 0.143, 0.0105], [0.12, 0.138, 0.0098], [0.133, 0.13, 0.0092], [0.144, 0.12, 0.0086]]) d = join(d, rod(X, y, z, tx, 0.017, tz - 0.035, tx, 0.0125, tz, r, r * 0.96), 0.006);
  return Math.max(d, 0.001 - y);
}
export const neck = (x, y, z) => join(rod(x, y, z, 0, 1.39, -0.022, 0, 1.54, -0.014, 0.049, 0.0415), rod(Math.abs(x), y, z, 0.018, 1.405, 0.018, 0.044, 1.53, -0.022, 0.01, 0.012), 0.03);
/** The head without nose, ears or openings: hair, hats and beards sit on this. */
export function skull(x, y, z) {
  const X = Math.abs(x);
  let d = egg(x, y, z, 0, 1.637, -0.012, 0.0925, 0.104, 0.108);
  d = join(d, egg(x, y, z, 0, 1.568, 0.02, 0.0695, 0.089, 0.077), 0.045);
  d = join(d, ball(x, y, z, 0, 1.5, 0.064, 0.0225), 0.05);
  d = join(d, ball(X, y, z, 0.036, 1.526, 0.014, 0.025), 0.05);
  return join(d, ball(X, y, z, 0.044, 1.566, 0.056, 0.03), 0.035);
}
export function head(x, y, z) {
  const X = Math.abs(x), [ex, ey, ez] = EYE;
  let d = skull(x, y, z);
  d = join(d, rod(X, y, z, 0.012, 1.64, 0.088, 0.058, 1.647, 0.07, 0.0165, 0.0125), 0.026);          // the bone under the brows
  d = cut(d, egg(X, y, z, ex - 0.002, ey - 0.002, 0.114, 0.038, 0.029, 0.022), 0.02);            // sockets
  // Bags under the eyes, and the fold from the nose down past the mouth, pressed in with a tool.
  d = join(d, rod(X, y, z, ex - 0.02, ey - 0.0275, 0.0855, ex + 0.017, ey - 0.026, 0.0775, 0.0062, 0.0052), 0.012);
  d = join(d, egg(X, y, z, 0.052, 1.558, 0.066, 0.023, 0.021, 0.022), 0.016);
  d = cut(d, rod(X, y, z, 0.0235, 1.572, 0.1035, 0.0405, 1.545, 0.0945, 0.0026, 0.0032), 0.0075);
  d = cut(d, rod(X, y, z, 0.0405, 1.545, 0.0945, 0.0435, 1.516, 0.082, 0.0032, 0.0016), 0.0075);
  // Nose.
  let n = rod(x, y, z, 0, 1.622, 0.087, 0, 1.574, 0.11, 0.0088, 0.0125);
  n = join(n, ball(x, y, z, 0, 1.568, 0.1145, 0.0165), 0.012);
  n = join(n, egg(X, y, z, 0.0175, 1.5625, 0.101, 0.0105, 0.0098, 0.0128), 0.006);
  d = join(d, n, 0.0115);
  d = cut(d, egg(X, y, z, 0.0098, 1.5525, 0.108, 0.0052, 0.0048, 0.0066), 0.003);
  // Lids: a shell round the eyeball that melts into the face, then the opening.
  d = join(d, ball(X, y, z, ex, ey, ez, EYE_R + 0.0086), 0.007);
  const [p, q] = opening(X - ex, y - ey), open = Math.max((Math.sqrt(p * p + q * q) - 1) * 0.016, ez + 0.004 - z);
  d = cut(d, open, 0.0036);
  d = Math.max(d, -(ball(X, y, z, ex, ey, ez, EYE_R + OPEN.lid + 0.001)));
  // Mouth: lips with a gap between them, which the jaw closes again.
  const curve = 1.5298 + X * X * 9.5, front = 0.0955 - X * X * 14;
  let lips = rod(X, y, z, 0.0065, curve + 0.0088, front + 0.0012, 0.0275, 1.5385, 0.084, 0.0102, 0.0048);
  lips = join(lips, rod(X, y, z, 0, 1.5188, 0.0955, 0.0235, 1.5305, 0.0855, 0.0122, 0.0052), 0.0015);
  d = join(d, lips, 0.0055);
  d = cut(d, egg(x, y, z, 0, 1.5025, 0.107, 0.021, 0.0055, 0.0085), 0.01);
  d = cut(d, rod(x, y, z, 0, 1.5575, 0.11, 0, 1.549, 0.108, 0.003, 0.004), 0.006);
  const gap = Math.max(Math.abs(y - curve) - 0.0017 * step(0.031, 0.007, X) - 0.0001, X - 0.0295, 0.045 - z);
  d = cut(d, gap, 0.0022);
  d = cut(d, egg(x, y, z, 0, 1.531, 0.066, 0.03, 0.016, 0.017), 0.004);
  // Ears.
  const a = X - 0.0955 - (-(z + 0.012)) * 0.42, b = y - 1.594 + (z + 0.012) * 0.12, e = z + 0.014;
  let ear = egg(a, b, e, 0, 0.004, 0, 0.0105, 0.0375, 0.026); ear = join(ear, egg(a, b, e, 0, -0.027, 0.005, 0.0105, 0.016, 0.0135), 0.01);
  ear = cut(ear, egg(a, b, e, 0.0105, 0.007, 0.0035, 0.0078, 0.0245, 0.0155), 0.004); ear = join(ear, egg(a, b, e, 0.001, 0.002, 0.0145, 0.0045, 0.008, 0.0045), 0.004);
  return join(d, ear, 0.008);
}
export const NECKLINE = 1.455;
export function skin(x, y, z) {
  let d = 1;
  if (y < 1.5) { d = join(join(torso(x, y, z), arm(x, y, z), 0.035), hand(x, y, z), 0.012); if (y < 1.05) d = join(d, y < 0.16 ? join(leg(x, y, z), foot(x, y, z), 0.02) : leg(x, y, z), 0.035); }
  if (y > 1.3) d = join(d, neck(x, y, z), 0.035);
  if (y > 1.4) d = join(d, head(x, y, z), 0.013);
  return d;
}
/** The body clothes are cut round: no hands, feet or face, and nothing pinched in. */
export function form(x, y, z) { let d = join(torso(x, y, z, 0.07), arm(x, y, z), 0.045); if (y < 1.08) d = join(d, leg(x, y, z), 0.04); if (y > 1.3) d = join(d, neck(x, y, z), 0.03); return d; }
/** Eyelids that close over the eye: part of a ball, resting open. */
export const lid = (x, y, z) => { const X = Math.abs(x), r = Math.hypot(X - EYE[0], y - EYE[1], z - EYE[2]); return Math.max(Math.abs(r - EYE_R - 0.0009) - 0.0004, -(y - EYE[1]) - 0.0); };
