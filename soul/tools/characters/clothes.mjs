// Clothes, cut round the same body, so that anything fits anyone. Each is a list of pieces: { f, box, cell, tag }.
// Tags pick colours: 0 main, 1 a shade of main, 2 white, 3 near black, 4 second colour, 5 metal.
import { join, cut, meet, ball, egg, rod, box, ring, step, noise, clamp } from './sdf.mjs';
import { form, torso, leg, foot } from './body.mjs';
import { armAt } from '../../client/characters/rig.js';
export const TOP = [-0.6, 0.6, -0.2, 0.6, 1.5, 0.2], ARMY = [-0.56, 0.86, -0.17, 0.56, 1.5, 0.2], TRUNK = [-0.24, 0.8, -0.19, 0.24, 1.5, 0.2], LEGS = [-0.25, -0.03, -0.18, 0.25, 1.04, 0.2], NECK = [-0.16, 1.24, -0.19, 0.16, 1.52, 0.16];
export const LONG = 0.485;     // shoulder to wrist
/** Above the neckline: lower in front, higher behind. */
export const neckline = (low = 0, open = 0) => (x, y, z) => -meet(Math.hypot(x, z + 0.02) - 0.069 - open - Math.max(0, z) * 0.35, 1.419 - low * (0.35 + 0.65 * step(-0.04, 0.04, z)) - (z + 0.06) * (0.36 + low) - y, 0.03);
export const sleeve = long => (x, y) => { const [a, o] = armAt(x, y); return a > 0.03 && o > -0.105 ? a - long : -1; };
export const armhole = (wide = 0) => (x, y) => { const X = Math.abs(x); return X - 0.135 + wide - Math.max(0, 1.3 - y) * 0.75 - Math.max(0, y - 1.4) * 0.2; };
/** How high a thick jacket comes round the neck: low in front, highest on the shoulders. Its edge is cut level, because up here the cloth runs straight up. */
export const rise = out => (x, z) => { const c = (z + 0.02) / (Math.hypot(x, z + 0.02) || 1); return 1.478 - c * c * (c > 0 ? 0.046 : 0.034) + (out - 0.032) * 1.6; };
/** How far down from that edge a spot is, along the cloth. */
export const down = (line, x, y, z) => Math.max(Math.hypot(x, z + 0.02) - 0.097, line(x, z) - y);
export const most = (...list) => (x, y, z) => { let m = -1; for (const f of list) m = Math.max(m, f(x, y, z)); return m; };
export const hem = at => (x, y) => at - y;
export const folds = (x, y, z, much) => much * (noise(x * 9 + 3, y * 22, z * 9) * 0.6 + noise(x * 21, y * 38 + x * 14, z * 17) * 0.4);
/** A cloth over f, `out` away from it, cut off where `clip` passes 0. */
export const cloth = (f, out, clip) => ({ f: (x, y, z) => f(x, y, z) - out(x, y, z), clip });
/** A ribbed or plain edge that follows a clip line. */
export const band = (f, out, clip, wide, thick = 0.0035, off = 0) => (x, y, z) => { const a = Math.abs(f(x, y, z) - out(x, y, z) - 0.0005) - thick; if (a > 0.03) return a; const c = clip(x, y, z), e = 1e-3, g = Math.hypot(clip(x + e, y, z) - c, clip(x, y + e, z) - c, clip(x, y, z + e) - c) / e, b = Math.abs(c / Math.max(0.6, g) + wide / 2 + off) - wide / 2; return Math.hypot(Math.max(a, 0), Math.max(b, 0)) + Math.min(Math.max(a, b), 0) - 0.0012; };
/** The trunk without the hollows of a waist: how loose cloth hangs. */
export const hang = (loose, low = 0.93) => (x, y, z) => { const t = clamp((1.27 - y) / 0.4), rx = 0.128 + loose * t, rz = 0.088 + loose * t, k = Math.hypot(x / rx, (z + 0.004) / rz), tube = Math.max((k - 1) * rz, y - 1.27, low - 0.06 - y); return join(form(x, y, z), tube, 0.05); };
const ribs = f => f;

export const tee = (long, { low = 0, at = 0.905, loose = 0.012, base = 0.008, sleeves = 0.01, tag = 0, trim = 1 } = {}) => {
  const f = hang(loose, at), clip = most(hem(at), sleeve(long), neckline(low)), out = (x, y, z) => { const [a, o] = armAt(x, y), arm = o > -0.08 && a > 0; return base + step(1.25, 0.95, y) * 0.004 + (arm ? step(0, 0.15, a) * sleeves * (long > 0.3 ? step(0.5, 0.2, a) * 0.6 + 0.3 : 1) : 0) + folds(x, y, z, arm && long > 0.3 ? 0.0045 : 0.0028); };
  const wide = [-(long > 0.3 ? 0.56 : 0.38), at - 0.03, -0.17, long > 0.3 ? 0.56 : 0.38, 1.5, 0.2];
  return [{ ...cloth(f, out, clip), box: wide, cell: 0.005, tag, rims: [{ clip: neckline(low), wide: 0.015, thick: 0.0032, tag: trim }, { clip: hem(at), wide: 0.014, thick: 0.0024 }, long > 0.3 ? { clip: sleeve(long), wide: 0.03, thick: 0.0034, tag: trim, off: 0.006 } : { clip: sleeve(long), wide: 0.013, thick: 0.0024 }] }];
};
export const tank = ({ low = 0.045, at = 0.9, loose = 0.012, base = 0.006, wide = 0, stripes = false } = {}) => {
  const f = hang(loose, at), holes = armhole(wide), neck = neckline(low, 0.002), clip = most(hem(at), holes, neck), out = (x, y, z) => base + step(1.25, 0.95, y) * loose * 0.4 + folds(x, y, z, loose > 0.01 ? 0.0028 : 0.0008);
  const edge = { wide: stripes ? 0.015 : 0.01, thick: 0.003, tag: stripes ? 2 : 1 };
  return [{ ...cloth(f, out, clip), box: TRUNK, cell: 0.0045, tag: 0, rims: [{ ...edge, clip: neck }, { ...edge, clip: holes }, { clip: hem(at), wide: 0.012, thick: 0.0022 }] },
    ...(stripes ? [{ f: (x, y, z) => { const a = Math.abs(f(x, y, z) - out(x, y, z)) - 0.0018, b = Math.abs(z + 0.006) - 0.017, c = Math.max(at + 0.001 - y, y - 1.19); return Math.max(a, b, c, 0.05 - Math.abs(x)); }, box: TRUNK, cell: 0.004, tag: 2 }] : [])];
};
const cuff = { clip: sleeve(LONG - 0.02), wide: 0.036, thick: 0.0045, off: -0.012, tag: 1 };
export const TOPS = {
  hoodie() {
    const f = hang(0.018, 0.9), out = (x, y, z) => { const [a, o] = armAt(x, y); return 0.019 + (o > -0.08 && a > 0 ? step(0, 0.08, a) * step(0.47, 0.38, a) * 0.004 - step(0.4, 0.48, a) * 0.006 : 0) - step(0.945, 0.92, y) * 0.004 + folds(x, y, z, 0.0055); };
    const clip = most(hem(0.915), sleeve(LONG - 0.02), neckline(-0.012, 0.01));
    const hood = (x, y, z) => { let d = ring(x, y - 0 + (z + 0.02) * 0.5, z, 0, 1.434, -0.03, 0.074, 0.076, 0.0215, 0.026); d = join(d, egg(x, y, z, 0, 1.4, -0.108, 0.092, 0.062, 0.043), 0.03); d = cut(d, egg(x, y, z, 0, 1.47, -0.075, 0.05, 0.05, 0.03), 0.02); return d + folds(x, y, z, 0.004); };
    const on = (px, py) => { let z = 0.25; while (f(px, py, z) > out(px, py, z) && z > 0) z -= 0.001; return z; }, za = on(0.032, 1.392) + 0.012, cord = Array.from({ length: 7 }, (_, i) => { const y = 1.392 - i * 0.0225, x = 0.032 + i * 0.0007; return [x, y, on(x, y) + (i ? 0.0035 : 0.008)]; });
    return [{ ...cloth(f, out, clip), box: ARMY, cell: 0.005, tag: 0, rims: [cuff, { clip: hem(0.915), wide: 0.044, thick: 0.005, off: -0.014, tag: 1 }] }, { f: hood, box: [-0.16, 1.28, -0.2, 0.16, 1.52, 0.13], cell: 0.004, tag: 0 },
      { f: (x, y, z) => { const X = Math.abs(x), a = Math.abs(f(x, y, z) - out(x, y, z) - 0.003) - 0.0035, b = Math.max(Math.abs(y - 1.0) - 0.055, X - 0.108 + Math.max(0, y - 0.985) * 0.75, 0.03 - z); return Math.hypot(Math.max(a, 0), Math.max(b, 0)) + Math.min(Math.max(a, b), 0) - 0.002; }, box: [-0.13, 0.93, 0.02, 0.13, 1.07, 0.2], cell: 0.0038, tag: 0 },
      { f: (x, y, z) => { const X = Math.abs(x); let d = 1; for (let i = 0; i < 6; ++i) d = Math.min(d, rod(X, y, z, ...cord[i], ...cord[i + 1], i === 5 ? 0.0044 : 0.0032)); return d; }, box: [-0.05, 1.24, 0.03, 0.05, 1.41, 0.16], cell: 0.0022, tag: 2 }];
  },
  tee: () => tee(0.155),
  jacket() {
    const f = hang(0.022, 0.92), out = (x, y, z) => { const [a, o] = armAt(x, y); return 0.021 + (o > -0.08 && a > 0 ? step(0, 0.08, a) * 0.003 - step(0.4, 0.48, a) * 0.007 : 0) + folds(x, y, z, 0.005); };
    const front = (x, y, z) => z > 0.01 ? 0.036 + Math.max(0, y - 1.2) * 0.13 - Math.abs(x) : -1, line = rise(0.021), clip = most(hem(0.94), sleeve(LONG - 0.02), (x, y, z) => y - line(x, z), (x, y, z) => front(x, y, z) + 0.003), white = tee(0.05, { tag: 4, trim: 4 });
    const edge = (x, y, z) => { const a = Math.abs(f(x, y, z) - out(x, y, z)) - 0.0042, b = Math.max(Math.abs(front(x, y, z) + 0.004) - 0.005, 0.915 - y, y - 1.405, 0.02 - z); return Math.hypot(Math.max(a, 0), Math.max(b, 0)) + Math.min(Math.max(a, b), 0) - 0.001; };
    return [{ ...cloth(f, out, clip), box: ARMY, cell: 0.005, tag: 0, rims: [cuff, { clip: hem(0.94), wide: 0.044, thick: 0.0055, off: -0.014, tag: 1 }] }, { ...white[0], rims: white[0].rims.slice(0, 2), clip: (x, y, z) => Math.max(white[0].clip(x, y, z), Math.abs(x) - 0.105, 0.005 - z), box: [-0.13, 0.87, -0.01, 0.13, 1.5, 0.2] },
      { f: ribs((x, y, z) => { const a = Math.abs(f(x, y, z) - 0.0205) - 0.0048, b = Math.max(y - line(x, z) - 0.016, down(line, x, y, z) - 0.016, front(x, y, z) - 0.004); return Math.hypot(Math.max(a, 0), Math.max(b, 0)) + Math.min(Math.max(a, b), 0) - 0.0012; }), box: [-0.17, 1.33, -0.17, 0.17, 1.52, 0.16], cell: 0.0035, tag: 1 }, { f: edge, box: [-0.1, 0.9, 0.01, 0.1, 1.42, 0.2], cell: 0.0028, tag: 5 }];
  },
  tank: () => tank(),
  longsleeve: () => tee(LONG, { base: 0.007, sleeves: 0.007 }),
  jersey: () => tank({ low: 0.03, at: 0.86, loose: 0.03, base: 0.011, wide: 0.004, stripes: true }),
  crop: () => tee(0.12, { at: 1.115, loose: 0.006, base: 0.006, sleeves: 0.007 }),
  bra: () => tank({ low: 0.05, at: 1.185, loose: 0, base: 0.0045, wide: 0.012 }),
  shirt() {
    const own = tee(LONG, { base: 0.013, loose: 0.018, sleeves: 0.01, at: 0.885 }), f = hang(0.018, 0.885), out = () => 0.0145;
    const collar = (x, y, z) => { const X = Math.abs(x), t = neckline(-0.022, 0.018)(x, y, z), d = f(x, y, z), flap = step(-0.02, 0.05, z) * 0.026; const a = Math.abs(d - 0.017 - Math.max(0, -t) * 0.12) - 0.003, b = Math.max(t, -t - 0.03 - flap * step(0.075, 0.03, X), z > 0.02 ? 0.006 + Math.max(0, 1.42 - y) * 0.35 - X : -1); return Math.hypot(Math.max(a, 0), Math.max(b, 0)) + Math.min(Math.max(a, b), 0) - 0.001; };
    const placket = (x, y, z) => { const a = Math.abs(f(x, y, z) - out() - 0.001) - 0.0035, b = Math.max(Math.abs(x) - 0.013, 0.89 - y, y - 1.39, 0.03 - z); return Math.hypot(Math.max(a, 0), Math.max(b, 0)) + Math.min(Math.max(a, b), 0) - 0.001; };
    const dots = [1.35, 1.27, 1.19, 1.11, 1.03, 0.95].map(y => { let z = 0.25; while (f(0, y, z) > 0.0185 && z > 0) z -= 0.001; return [y, z]; });
    return [{ ...own[0], clip: most(own[0].clip, (x, y, z) => y - rise(0.013)(x, z) - 0.004), rims: own[0].rims.slice(1) }, { f: collar, box: [-0.15, 1.33, -0.15, 0.15, 1.52, 0.15], cell: 0.003, tag: 0 }, { f: placket, box: [-0.03, 0.87, 0.02, 0.03, 1.41, 0.2], cell: 0.0032, tag: 0 }, { f: (x, y, z) => Math.min(...dots.map(([a, b]) => egg(x, y, z, 0, a, b, 0.0052, 0.0052, 0.0028))), box: [-0.01, 0.93, 0.02, 0.01, 1.37, 0.2], cell: 0.0018, tag: 2 }];
  },
  dress() {
    const top = tank({ low: 0.035, at: 1.0, loose: 0.004, base: 0.0065 }), s = skirt(0.56, 0.098, 1.07, 0.012);
    return [{ ...top[0], f: (x, y, z) => join(top[0].f(x, y, z), s(x, y, z), 0.02), clip: most(neckline(0.035, 0.002), armhole(), hem(0.56)), box: [-0.33, 0.52, -0.28, 0.33, 1.5, 0.28], rims: [...top[0].rims.slice(0, 2), { clip: hem(0.56), wide: 0.009, thick: 0.0018 }] }, { f: band(hang(0.004, 1.0), () => 0.0085, hem(1.05), 0.016, 0.003), box: [-0.2, 1.02, -0.16, 0.2, 1.1, 0.18], cell: 0.003, tag: 1 }];
  },
};
/** The tab that a zip is pulled by. */
export const pull = (f, out, x0, y0) => { let z = 0.25; while (f(x0, y0, z) > out(x0, y0, z) + 0.004 && z > 0) z -= 0.0005; return { f: (x, y, q) => Math.min(rod(x, y, q, x0, y0, z, x0, y0 - 0.008, z + 0.003, 0.0052), Math.max(rod(x, y, q, x0, y0 - 0.012, z + 0.003, x0, y0 - 0.034, z + 0.003, 0.0062), Math.abs(q - z - 0.003) - 0.0026)), box: [x0 - 0.02, y0 - 0.05, z - 0.015, x0 + 0.02, y0 + 0.015, z + 0.02], cell: 0.0018, tag: 5 }; };
Object.assign(TOPS, {
  /** Two sizes too big, sleeves to the elbow. */
  bigtee() { const t = tee(0.235, { at: 0.845, loose: 0.036, base: 0.015, sleeves: 0.026 })[0]; return [{ ...t, box: [-0.46, 0.81, -0.21, 0.46, 1.5, 0.23] }]; },
  puffer() {
    const f = hang(0.026, 0.93), puff = v => Math.pow(Math.abs(Math.sin(v * Math.PI / 0.066)), 0.72) * 0.0185, out = (x, y, z) => { const [a, o] = armAt(x, y), arm = o > -0.1 ? step(0.02, 0.09, a) : 0; return 0.026 + puff(y + 0.012) * (1 - arm) + puff(a) * arm * step(0.49, 0.45, a) + folds(x, y, z, 0.0035); };
    const front = (x, y, z) => z > 0.01 ? 0.05 + Math.max(0, y - 1.2) * 0.1 - Math.abs(x) : -1, clip = most(hem(0.925), sleeve(LONG - 0.01), neckline(-0.01, 0.014), front), white = tee(0.05, { tag: 4, trim: 4 });
    const collar = (x, y, z) => { const e = 0.082 + (y - 1.42) * 0.12, d = Math.abs(ring(x, y, z, 0, y, -0.014, e, e + 0.004, 0.0001)) - 0.0125 - Math.pow(Math.abs(Math.sin((y - 1.4) * Math.PI / 0.034)), 0.6) * 0.004, b = Math.abs(y - 1.437 + z * 0.22) - 0.034; return Math.max(join(d, d, 0.001), b, front(x, y, z) - 0.002) - 0.002; };
    return [{ ...cloth(f, out, clip), box: [-0.6, 0.86, -0.22, 0.6, 1.5, 0.24], cell: 0.005, tag: 0, rims: [{ clip: sleeve(LONG - 0.01), wide: 0.02, thick: 0.005, off: -0.006, tag: 1 }, { clip: hem(0.925), wide: 0.02, thick: 0.006, off: -0.006, tag: 1 }] }, { ...white[0], rims: white[0].rims.slice(0, 2), clip: (x, y, z) => Math.max(white[0].clip(x, y, z), Math.abs(x) - 0.115, 0.005 - z), box: [-0.14, 0.87, -0.01, 0.14, 1.5, 0.2] }, { f: collar, box: [-0.15, 1.37, -0.16, 0.15, 1.51, 0.14], cell: 0.003, tag: 0 }, { f: (x, y, z) => Math.max(Math.abs(f(x, y, z) - 0.034) - 0.011, Math.abs(front(x, y, z) + 0.002) - 0.0052, 0.93 - y, y - 1.39, 0.02 - z) - 0.001, box: [-0.1, 0.9, 0.01, 0.1, 1.42, 0.24], cell: 0.0028, tag: 5 }];
  },
  track() {
    const f = hang(0.014, 0.91), out = (x, y, z) => { const [a, o] = armAt(x, y); return 0.013 + (o > -0.08 && a > 0 ? step(0, 0.08, a) * 0.005 : 0) + folds(x, y, z, 0.0042); }, clip = most(hem(0.92), sleeve(LONG - 0.02), neckline(-0.012, 0.004));
    const collar = (x, y, z) => { const d = Math.abs(ring(x, y, z, 0, y, -0.016, 0.074, 0.078, 0.0001)) - 0.0042, b = Math.abs(y - 1.432 + z * 0.3) - 0.024; return Math.max(d, b) - 0.0012; };
    const zip = (x, y, z) => Math.max(Math.abs(f(x, y, z) - out(x, y, z)) - 0.0028, Math.abs(x) - 0.0042, 0.925 - y, y - 1.4, 0.03 - z), line = (x, y, z) => { const [a, o] = armAt(x, y); return Math.max(Math.abs(f(x, y, z) - out(x, y, z)) - 0.0042, Math.abs(Math.abs(z + 0.012) - 0.011) - 0.0058, 0.01 - o, 0.012 - a, a - LONG + 0.05); };
    return [{ ...cloth(f, out, clip), box: ARMY, cell: 0.005, tag: 0, rims: [cuff, { clip: hem(0.92), wide: 0.036, thick: 0.0045, off: -0.012, tag: 1 }] }, { f: collar, box: [-0.12, 1.37, -0.12, 0.12, 1.5, 0.1], cell: 0.0032, tag: 0 }, { f: zip, box: [-0.02, 0.9, 0.02, 0.02, 1.42, 0.2], cell: 0.0024, tag: 5 }, pull(f, out, 0, 1.372), { f: line, box: [-0.56, 1.0, -0.06, 0.56, 1.47, 0.04], cell: 0.0034, tag: 2 }];
  },
});
export const skirt = (at, flare, waist, wave) => (x, y, z) => {
  const t = clamp((waist - y) / (waist - at)), a = Math.atan2(x, z), pleat = Math.sin(a * 18 + Math.sin(a * 3) * 0.7) * wave * t * 0.55, open = Math.pow(t, 0.8), rx = 0.117 + step(0, 0.095, waist - y) * 0.041 + flare * open + pleat, rz = 0.086 + step(0, 0.095, waist - y) * 0.034 + flare * open * 0.95 + pleat, k = Math.hypot(x / rx, (z + 0.006) / rz), d = (k - 1) * Math.min(rx, rz) * 0.93;
  // The hips push a narrow skirt out, never through it.
  return Math.max(join(d, leg(x, y, z) - 0.0085, 0.025), y - waist - 0.02, at - 0.02 - y);
};
/** Trousers and shorts, over the legs and hips. */
export const lower = (x, y, z) => { let d = leg(x, y, z); return y < 0.16 ? join(d, rod(Math.abs(x), y, z, 0.103, 0.15, -0.012, 0.104, 0.0, -0.01, 0.034, 0.036), 0.03) : d; };
// Below the crotch the two legs of the cloth stay apart, however wide they are.
// `gap` is measured before the cloth's own thickness is added, so thick cloth needs more of it.
export const straight = (r1, r2, gap = 0.0185) => (x, y, z) => meet(join(lower(x, y, z), Math.max(rod(Math.abs(x), y, z, 0.092, 0.84, -0.002, 0.108, 0.02, -0.004, r1, r2), 0 - y), 0.03), gap - Math.abs(x) - Math.max(0, y - (gap > 0.02 ? 0.735 : 0.79)) * 1.2, 0.02);
export const trousers = (f, out, low, { cell = 0.0055, waist = 0.99, crumple = 0.003, belt = true, hemTag = 0, trim = [] } = {}) => {
  const o = (x, y, z) => { const knee = Math.exp(-(((y - 0.47) / 0.07) ** 2)), ankle = step(0.32, 0.12, y); return out(x, y, z) + folds(x, y, z, crumple * (0.6 + knee * 0.5)) + ankle * crumple * 0.75 * Math.sin(y * 150 + noise(x * 20, y * 9, z * 20) * 4); }, clip = most(hem(low), (x, y) => y - waist), wide = [-0.27, low - 0.03, -0.19, 0.27, waist + 0.03, 0.2];
  return [{ ...cloth(f, o, clip), box: wide, cell, tag: 0, rims: [{ clip: hem(low), wide: low < 0.03 ? 0.01 : 0.016, thick: 0.0024, tag: hemTag }, ...(belt ? [{ clip: (x, y) => y - waist, wide: 0.032, thick: 0.0036, tag: 1 }] : [])] }, ...trim.map(t => ({ box: wide, cell: 0.0042, tag: 1, ...t }))];
};
export const stripe = (f, out, low, wide = 0.013) => ({ f: (x, y, z) => Math.max(Math.abs(f(x, y, z) - out(x, y, z)) - 0.0026, Math.abs(z + 0.004) - wide, low + 0.002 - y, y - 0.955, 0.07 - Math.abs(x) - Math.max(0, 0.5 - y) * 0.03), tag: 2 });
export const BOTTOMS = {
  jeans: () => trousers(lower, (x, y) => 0.0085 + step(0.3, 0.1, y) * 0.004, 0.055, { hemTag: 1 }),
  joggers: () => { const f = straight(0.082, 0.05, 0.033), out = (x, y) => 0.011 + step(0.3, 0.16, y) * 0.006; return trousers(f, out, 0.115, { crumple: 0.0045, trim: [{ f: ribs(band(lower, () => 0.0085, hem(0.075), 0.05, 0.004)) }] }); },
  baggy: () => trousers(straight(0.09, 0.084, 0.031), () => 0.011, 0.012, { crumple: 0.005, trim: [{ f: (x, y, z) => { const X = Math.abs(x), a = Math.abs(straight(0.09, 0.084)(x, y, z) - 0.015) - 0.004, b = Math.max(Math.abs(y - 0.585) - 0.062, Math.abs(z) - 0.05, 0.12 - X); return Math.hypot(Math.max(a, 0), Math.max(b, 0)) + Math.min(Math.max(a, b), 0) - 0.002; }, tag: 0 }] }),
  shorts: () => trousers(straight(0.088, 0.088, 0.033), (x, y) => 0.01 + step(0.9, 0.55, y) * 0.004, 0.575, { crumple: 0.0035 }),
  court: () => { const f = straight(0.094, 0.1, 0.04), out = (x, y) => 0.012 + step(0.9, 0.5, y) * 0.007; return trousers(f, out, 0.475, { crumple: 0.0045, hemTag: 2, trim: [stripe(f, out, 0.475, 0.018)] }); },
  skirt: () => [{ f: skirt(0.6, 0.085, 1.0, 0.013), clip: (x, y) => Math.max(y - 1.0, 0.6 - y), box: [-0.32, 0.57, -0.28, 0.32, 1.02, 0.28], cell: 0.0048, tag: 0, rims: [{ clip: hem(0.6), wide: 0.009, thick: 0.0018 }, { clip: (x, y) => y - 1.0, wide: 0.034, thick: 0.0036, off: 0.004, tag: 1 }] }],
  leggings: () => trousers(lower, () => 0.0042, 0.09, { crumple: 0.0004, cell: 0.005 }),
  bigjeans: () => { const f = straight(0.097, 0.1, 0.034); return trousers(f, (x, y) => 0.012 + step(0.3, 0.05, y) * 0.004, 0.004, { crumple: 0.0062, hemTag: 1, trim: [{ f: (x, y, z) => { const X = Math.abs(x), a = Math.abs(f(x, y, z) - 0.0155) - 0.0032, b = Math.max(Math.abs(X - 0.078) - 0.037, Math.abs(y - 0.885) - 0.042 + Math.abs(X - 0.078) * 0.25, z + 0.03); return Math.max(a, b) - 0.0008; }, tag: 1 }] }); },
  trackpants: () => { const f = straight(0.084, 0.07, 0.033), out = (x, y) => 0.011 + step(0.3, 0.1, y) * 0.004; return trousers(f, out, 0.04, { crumple: 0.0048, trim: [-1, 1].map(s => { const q = stripe(f, out, 0.045, 0.0062); return { f: (x, y, z) => q.f(x, y, z + s * 0.011), tag: 2 }; }) }); },
};

// Shoes. The sole reaches below the floor of the sculpt; whoever wears them is lifted by LIFT.
export const outline = (x, z, r = 0) => { const X = Math.abs(x), seg = (ax, az, bx, bz, r1, r2) => { const dx = bx - ax, dz = bz - az, t = clamp(((X - ax) * dx + (z - az) * dz) / (dx * dx + dz * dz)); return Math.hypot(X - ax - dx * t, z - az - dz * t) - r1 - (r2 - r1) * t; }; return join(seg(0.103, -0.045, 0.108, 0.03, 0.037, 0.038), seg(0.108, 0.03, 0.113, 0.108, 0.037, 0.0475), 0.02) - r; };
export const slab = (r, y0, y1, round, spring = 0.012) => (x, y, z) => { const up = Math.max(0, z - 0.085) ** 2 * spring * 200, a = outline(x, z, r) + round, b = Math.abs(y - up - (y0 + y1) / 2) - (y1 - y0) / 2 + round; return Math.hypot(Math.max(a, 0), Math.max(b, 0)) + Math.min(Math.max(a, b), 0) - round; };
export const upper = (x, y, z) => { const X = Math.abs(x); let d = rod(X, y, z, 0.103, 0.24, -0.014, 0.103, 0.05, -0.02, 0.036, 0.0385); d = join(d, egg(X, y, z, 0.104, 0.035, -0.03, 0.041, 0.047, 0.05), 0.02); d = join(d, rod(X, y, z, 0.104, 0.062, 0.01, 0.111, 0.03, 0.095, 0.042, 0.035), 0.03); d = join(d, egg(X, y, z, 0.113, 0.022, 0.108, 0.0465, 0.034, 0.046), 0.02);
  // The top of a shoe slopes down to the toes; it isn't a ball.
  if (z > 0.04 && y > 0.015) { const s = (y - 0.0745 + (z - 0.07) * 0.62 + (z > 0.07 ? 0 : (0.07 - z) * -6)) * 0.85; d = meet(d, s, 0.024); }
  return Math.max(d, -0.004 - y); };
export const SHOE = [-0.19, -0.05, -0.12, 0.19, 0.27, 0.2];
export const laces = (list, r = 0.0032) => (x, y, z) => { const X = Math.abs(x) - 0.106; let d = 1; for (const [ly, lz, w] of list) { const bend = X * X * 7; d = Math.min(d, rod(X, y + bend, z + bend * 0.4, -w, ly - 0.004, lz, w, ly + 0.002, lz, r)); } return d; };
export const shoe = (top, tilt, { r = 0.003, thick = 0.028, out = 0.004, white = 2, lace, sole = 0 } = {}) => {
  const clip = (x, y, z) => y - top - (z + 0.02) * tilt + Math.abs(z + 0.012) * 0.12, up = (x, y) => out + (top > 0.2 ? step(0.04, 0.09, y) * 0.0145 : top > 0.12 ? step(0.05, 0.1, y) * 0.009 : 0), spring = z => 0.0105 + Math.max(0, z - 0.085) ** 2 * 2.4, body = (x, y, z) => upper(x, y, z) - up(x, y) + 0.0042 * step(spring(z) + 0.012, spring(z), y);
  return [{ f: body, clip, box: SHOE, cell: 0.0036, tag: 0, rims: [{ clip, wide: 0.012, thick: 0.004, tag: 1 }] }, { f: slab(r + sole, -thick, 0.014, 0.006), box: SHOE, cell: 0.0036, tag: white }, { f: laces(lace), box: SHOE, cell: 0.0022, tag: 2 },
    { f: (x, y, z) => { const a = Math.abs(upper(x, y, z) - out) - 0.0035, b = Math.max(outline(x, z) - 0.02, 0.092 + Math.abs(Math.abs(x) - 0.113) * 0.25 - z, y - 0.055, spring(z) - y); return Math.max(a, b); }, box: [-0.19, -0.01, 0.06, 0.19, 0.08, 0.2], cell: 0.0032, tag: 1 }];
};
/** What makes a sneaker one: a padded tongue, metal eyelets, a heel tab and a piece laid over the side. */
export const sneaker = (top, list, out) => [
  { f: (x, y, z) => { const X = Math.abs(x) - 0.106, [y1, z1] = list.at(-1); return join(rod(X, y, z, 0, y1 - 0.012, z1 - 0.004, 0, y1 + 0.019, z1 + 0.003, 0.0135) - 0.0025 + Math.abs(X) * 0.12, egg(X, y, z, 0, y1 + 0.016, z1 + 0.002, 0.021, 0.0125, 0.0085), 0.008); }, box: [-0.14, 0.05, -0.02, 0.14, 0.22, 0.12], cell: 0.003, tag: 0 },
  { f: (x, y, z) => { const X = Math.abs(x) - 0.106; let d = 1; for (const [ly, lz, w] of list) { const b = w * w * 7; d = Math.min(d, ball(Math.abs(X), y, z, w + 0.0006, ly - b, lz - b * 0.4 + 0.0008, 0.0046)); } return d; }, box: [-0.14, 0.05, 0.01, 0.14, 0.17, 0.09], cell: 0.0021, tag: 5 },
  { f: (x, y, z) => { const a = Math.abs(upper(x, y, z) - out) - 0.0042, b = Math.max(z + 0.052 + (y - 0.05) * 0.28, 0.012 - y, y - top * 0.92); return Math.max(a, b) - 0.001; }, box: SHOE, cell: 0.003, tag: 4 },
  { f: (x, y, z) => { const a = Math.abs(upper(x, y, z) - out) - 0.0038, X = Math.abs(Math.abs(x) - 0.108), t = (z + 0.035) / 0.11, b = Math.max(0.024 - X, -t, t - 1, Math.abs(y - 0.03 - (1 - t) * 0.026) - 0.0045 - (1 - t) * 0.005); return Math.max(a, b) - 0.001; }, box: SHOE, cell: 0.0028, tag: 4 }];
export const SIX = [[0.0805, 0.072, 0.017], [0.0905, 0.058, 0.0165], [0.1, 0.044, 0.016]];
export const SHOES = {
  chunky: () => [...sneaker(0.108, SIX.map(([y, z, w]) => [y + 0.004, z + 0.005, w + 0.002]), 0.009), ...shoe(0.108, 0.33, { r: 0.007, thick: 0.04, out: 0.009, sole: 0.002, lace: SIX.map(([y, z, w]) => [y + 0.004, z + 0.005, w + 0.002]) }), { f: slab(0.0125, -0.03, -0.012, 0.005), box: SHOE, cell: 0.0036, tag: 1 }],
  low: () => [...shoe(0.098, 0.35, { lace: SIX }), ...sneaker(0.098, SIX, 0.004)],
  high: () => { const lace = [...SIX, [0.115, 0.034, 0.016], [0.132, 0.029, 0.015], [0.148, 0.0265, 0.015]]; return [...shoe(0.158, 0.1, { lace, out: 0.0085 }), ...sneaker(0.158, lace, 0.0085)]; },
  boots: () => [...shoe(0.215, 0.04, { r: 0.006, thick: 0.03, out: 0.0075, white: 3, lace: [[0.092, 0.079, 0.017], [0.106, 0.062, 0.017], [0.122, 0.0515, 0.017], [0.14, 0.047, 0.017], [0.158, 0.0455, 0.017], [0.176, 0.0445, 0.017], [0.194, 0.044, 0.017]] }).map((p, i) => i === 2 ? { ...p, tag: 3 } : p), { f: slab(0.009, 0.006, 0.0155, 0.004), box: SHOE, cell: 0.0034, tag: 1 }],
  slides: () => [{ f: slab(0.004, -0.024, 0.003, 0.007, 0.006), box: SHOE, cell: 0.0036, tag: 0 }, { f: (x, y, z) => { const d = foot(x, y, z), a = Math.abs(d - 0.0045) - 0.0035, b = Math.max(Math.abs(z - 0.055) - 0.034, -0.01 - y, y - 0.07 + Math.abs(z - 0.055) * 0.2); return Math.hypot(Math.max(a, 0), Math.max(b, 0)) + Math.min(Math.max(a, b), 0) - 0.0015; }, box: SHOE, cell: 0.0034, tag: 1 }],
};
void ball; void box; void TOP;
