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
/** The head is made after anatomy in its own space (eyes at 0, chin near -0.115) and is this much bigger here. */
const H = 1.22, MID = EYE[1];
const bone = (X, x, y, z) => {
  let d = egg(x, y, z, 0, 0.037, -0.019, 0.0745, 0.0775, 0.0945);
  d = join(d, egg(x, y, z, 0, -0.025, 0.014, 0.0585, 0.083, 0.066), 0.05);
  d = join(d, egg(X, y, z, 0.0465, -0.0235, 0.045, 0.0195, 0.0165, 0.0235), 0.045);
  d = join(d, rod(Math.sqrt(x * x + 0.0001), y, z, 0.0525, -0.057, -0.006, 0.0215, -0.0945, 0.0535, 0.0155, 0.0165), 0.04);
  d = join(d, egg(x, y, z, 0, -0.0965, 0.0625, 0.0205, 0.0145, 0.0145), 0.032);
  d = join(d, egg(X, y, z, 0.0375, -0.055, 0.03, 0.0275, 0.0335, 0.03), 0.04);
  return join(d, egg(x, y, z, 0, -0.099, 0.018, 0.037, 0.024, 0.043), 0.035);
};
/** The head without nose, ears or openings: hair, hats and beards sit on this. */
export const skull = (x, y, z) => bone(Math.abs(x) / H, x / H, (y - MID) / H, z / H) * H;
/** Where the lips meet, and how far out they are, that far from the middle. In the head's own space. */
const seam = X => -0.0668 + X * X * 1.2, front = X => 0.0915 - X * X * 17;
function faceOf(x, y, z) {
  const X = Math.abs(x); let d = bone(X, x, y, z);
  d = join(d, rod(Math.sqrt(x * x + 0.0001), y, z, 0.009, 0.0215, 0.079, 0.045, 0.0245, 0.061, 0.0077, 0.0068), 0.022);      // the bone under the brows
  d = cut(d, egg(X, y, z, 0.0325, 0.0005, 0.096, 0.0235, 0.0135, 0.0165), 0.018);
  // Nose: bone, tip, wings and nostrils.
  let n = rod(x, y, z, 0, 0.013, 0.0795, 0, -0.0275, 0.1, 0.0064, 0.0096); n = join(n, egg(x, y, z, 0, -0.0318, 0.1042, 0.0128, 0.0108, 0.0112), 0.01);
  n = join(n, egg(X, y, z, 0.0145, -0.0353, 0.0918, 0.0094, 0.0088, 0.0118), 0.005); d = join(d, n, 0.013);
  d = cut(d, egg(X, y, z, 0.0079, -0.0443, 0.0968, 0.0044, 0.0042, 0.0062), 0.003); d = cut(d, rod(X, y, z, 0.0242, -0.0278, 0.086, 0.022, -0.0438, 0.085, 0.0004, 0.0003), 0.0045);
  // Eyes: a shell round the ball that melts into the face, a crease above it, then the opening.
  const ex = EYE[0] / H, ez = EYE[2] / H, R = EYE_R / H, ball_ = ball(X, y, z, ex, 0, ez, 0), u = X - ex;
  d = join(d, ball_ - R - 0.0026, 0.006); d = cut(d, Math.abs(Math.hypot(u * 0.8, y + 0.0045, z - ez + 0.001) - R - 0.0026) + Math.abs(y - 0.0107 + u * u * 14) * 0.8 - 0.0009, 0.0045);
  const [p, q] = opening(u * H, y * H); d = cut(d, Math.max((Math.hypot(p, q) - 1) * 0.0055, ez + 0.002 - z), 0.0016);
  d = Math.max(d, -(ball_ - R - (OPEN.lid + 0.0006) / H));
  // Lips with a gap between them, which the jaw closes again.
  const my = seam(X), mz = front(X), L = 1.32;
  d = join(d, egg(x, y, z, 0, -0.066, 0.071, 0.031, 0.022, 0.0195), 0.02);
  let up = rod(X, y, z, 0.0042, my + 0.0062 * L, mz + 0.0008, 0.0245, my + 0.0018, 0.0795, 0.0062 * L ** 0.6, 0.0024); up = cut(up, rod(x, y, z, 0, my + 0.0145 * L, mz + 0.006, 0, my + 0.014 * L, mz - 0.01, 0.0014, 0.0014), 0.0065);
  const low = rod(X, y, z, 0.003, my - 0.0072 * L, mz - 0.001, 0.0212, my - 0.002, 0.0785, 0.0074 * L ** 0.6, 0.0026);
  d = join(d, join(up, low, 0.0012), 0.0045);
  d = cut(d, egg(x, y, z, 0, -0.0868, 0.0935, 0.016, 0.0042, 0.0075), 0.01); d = cut(d, rod(x, y, z, 0, -0.0495, 0.1005, 0, -0.0565, 0.0985, 0.0004, 0.0008), 0.0065);
  d = cut(d, Math.max(Math.abs(y - my) - 0.0013 * step(0.026, 0.006, X) - 0.0001, X - 0.0238, 0.045 - z), 0.0018); d = cut(d, egg(x, y, z, 0, -0.0655, 0.062, 0.0245, 0.0135, 0.017), 0.003);
  // Ears.
  const e = z + 0.012, a = X - 0.0725 + e * 0.38, b = y + 0.012 + e * 0.2;
  let ear = egg(a, b, e, 0, 0.002, 0, 0.0062, 0.0315, 0.0185); ear = join(ear, egg(a, b, e, 0, -0.024, 0.0035, 0.006, 0.0105, 0.009), 0.007);
  ear = cut(ear, egg(a, b, e, 0.0062, 0.0015, 0.003, 0.0052, 0.0155, 0.0095), 0.003); ear = cut(ear, Math.abs(Math.hypot(b - 0.003, e * 1.55) - 0.0225) + Math.abs(a - 0.0062) - 0.0014, 0.003); ear = join(ear, egg(a, b, e, 0.002, -0.004, 0.0135, 0.004, 0.0062, 0.0036), 0.004);
  return join(d, ear, 0.007);
}
export const head = (x, y, z) => faceOf(x / H, (y - MID) / H, z / H) * H;
/** Places on the face that other parts hang on to: the lobe and rim of an ear, a wing of the nose, the wall between the nostrils, the tail of a brow, the lower lip. */
const spot = (x, y, z) => [x * H, MID + y * H, z * H];
export const SPOTS = { lobe: spot(0.0795, -0.0375, -0.008), rim: i => spot(0.084 + i * 0.0012, 0.004 - i * 0.0085, -0.0285 + i * 0.0005), wing: spot(0.0232, -0.036, 0.0935), septum: spot(0, -0.0475, 0.1), brow: spot(0.0508, 0.026, 0.0675), lip: spot(0.0135, -0.083, 0.0865), lips: X => spot(X, seam(X), front(X)) };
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
