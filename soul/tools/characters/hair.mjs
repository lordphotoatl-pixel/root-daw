// Hair, hats, beards and brows. Hair is laid as locks that follow the skull and then fall.
import { join, cut, meet, ball, egg, rod, ring, step, noise, random, clamp, mix, len } from './sdf.mjs';
import { skull, torso, neck, arm } from './body.mjs';
import { gradient } from './mesh.mjs';
import { armAt, EYE, EYE_R } from '../../client/characters/rig.js';
/** Over 0 where there's face, ear or neck instead of hair. */
export const bare = (x, y, z, { line = 0, ears = 1, nape = 0, side = 0 } = {}) => {
  const X = Math.abs(x), back = y > 1.66 ? mix(0.05, 0.085, clamp((y - 1.66) / 0.03)) : y > 1.6 ? mix(0.03, 0.05, (y - 1.6) / 0.06) : 0.03 - (1.6 - y) * 0.2;
  const face = Math.min(1.693 + line - X * X * 4.2 - y, z - back - side), low = 1.527 - nape + step(-0.045, 0.02, z) * (0.05 - side * 0.5) - y, ear = ears ? 0.03 - len((z + 0.012) * 1.1, y - 1.594) - (X > 0.05 ? 0 : 1) : -1;
  return Math.max(face, low, ear);
};
/** Hair lying on the skull: `thick` deep, thinning towards its edge. */
export const coat = (thick, mask = {}, soft = 0.012) => (x, y, z) => { const m = bare(x, y, z, mask), t = typeof thick === 'function' ? thick(x, y, z) : thick; return Math.max(skull(x, y, z) - t * step(0.001, -soft, m) - 0.0004, m - 0.002, -skull(x, y, z) - 0.007); };
/** Many rods, found quickly by where they are. */
export function bunch(rods, k = 0.004, flat = 1) {
  const S = 0.03, R = 0.03, grid = new Map(), key = (i, j, l) => (i + 60) * 40000 + (j + 60) * 200 + l + 60;
  for (const r of rods) { const m = Math.max(r[6], r[7]) + R; for (let i = Math.floor((Math.min(r[0], r[3]) - m) / S); i <= Math.floor((Math.max(r[0], r[3]) + m) / S); ++i) for (let j = Math.floor((Math.min(r[1], r[4]) - m) / S); j <= Math.floor((Math.max(r[1], r[4]) + m) / S); ++j) for (let l = Math.floor((Math.min(r[2], r[5]) - m) / S); l <= Math.floor((Math.max(r[2], r[5]) + m) / S); ++l) { const q = key(i, j, l); let list = grid.get(q); if (!list) grid.set(q, list = []); list.push(r); } }
  void flat;
  return (x, y, z) => { const list = grid.get(key(Math.floor(x / S), Math.floor(y / S), Math.floor(z / S))); let d = R; if (list) for (const r of list) { const dx = r[3] - r[0], dy = r[4] - r[1], dz = r[5] - r[2], px = x - r[0], py = y - r[1], pz = z - r[2], q = (px * dx + py * dy + pz * dz) / (dx * dx + dy * dy + dz * dz), t = q < 0 ? 0 : q > 1 ? 1 : q, a = px - dx * t, b = py - dy * t, c = pz - dz * t, e = Math.sqrt(a * a + b * b + c * c) - r[6] - (r[7] - r[6]) * t; if (e < d + k) d = join(d, e, k); } return d; };
}
const under = (x, y, z) => { let d = skull(x, y, z); if (y < 1.56) d = join(d, neck(x, y, z), 0.02); if (y < 1.48) d = Math.min(torso(x, y, z) - 0.024, d); return d; };
/** One lock: starts on the skull, goes where `dir` says, stays `lift(t)` off whatever is below it. */
function lock(start, dir, length, r0, lift, { tip = 0.25, steps = 9, belly = 0.35 } = {}) {
  let p = [...start]; const out = [], h = length / steps, pts = [];
  for (let i = 0; i <= steps; ++i) {
    const t = i / steps, want = lift(t), d = under(...p), g = gradient(under, ...p, 0.002); if (d < want || i < 2) for (let a = 0; a < 3; ++a) p[a] += g[a] * (want - d) * (i ? 0.85 : 1);
    pts.push([...p]); const v = dir(p, t, g), l = Math.hypot(...v) || 1; p = p.map((c, a) => c + v[a] / l * h);
  }
  const r = t => r0 * (t < belly ? mix(0.5, 1, t / belly) : mix(1, tip, ((t - belly) / (1 - belly)) ** 1.4));
  for (let i = 0; i < steps; ++i) out.push([...pts[i], ...pts[i + 1], r(i / steps), r((i + 1) / steps)]);
  return out;
}
/** Evenly spread places on the skull that have hair. */
function roots(count, mask, where = () => true, seed = 3) {
  const out = [], r = random(seed);
  for (let i = 0; i < count; ++i) { const y = 1 - (i + 0.5) / count * 2, a = i * 2.39996 + r() * 0.35, s = Math.sqrt(1 - y * y), v = [Math.cos(a) * s, y, Math.sin(a) * s]; let t = 0.02; while (skull(v[0] * t, 1.62 + v[1] * t, -0.005 + v[2] * t) < 0 && t < 0.3) t += 0.002; const p = [v[0] * t, 1.62 + v[1] * t, -0.005 + v[2] * t]; if (bare(...p, mask) < -0.004 && where(...p)) out.push([...p]); }
  return out;
}
const along = (v, g) => { const d = v[0] * g[0] + v[1] * g[1] + v[2] * g[2]; return [v[0] - g[0] * d, v[1] - g[1] * d, v[2] - g[2] * d]; };
const both = (...f) => (x, y, z) => Math.min(...f.map(q => q(x, y, z))), fuse = (a, b, k) => (x, y, z) => join(a(x, y, z), b(x, y, z), k);
const HEAD = [-0.17, 1.42, -0.2, 0.17, 1.86, 0.19], LONGBOX = [-0.24, 1.14, -0.24, 0.24, 1.8, 0.2];
const one = (f, box = HEAD, cell = 0.003, tag = 0) => [{ f, box, cell, tag, slack: box === LONGBOX ? 1.05 : 1.6 }];
const parted = (gap, down = 1) => (p, t, g) => { const s = p[0] < gap ? -1 : 1; if (p[1] < 1.52) return [s * 0.02, -1, p[2] > 0 ? 0.12 : -0.16]; return along([s * (0.9 - t), -down * (0.35 + t * 1.8), p[2] > 0.03 ? 0.25 - t * 1.7 : -0.35 + t * 0.2], under(...p) < 0.03 ? g : [0, 0, 0]); };
const falling = (length, { r = 0.0092, wave = 0, seed = 5, gap = 0.012, off = 0.011, count = 330, tip = 0.35 } = {}) => {
  const q = random(seed), rods = [], mask = { line: 0.004, ears: 0, side: -0.004, nape: -0.012 };
  for (const p of roots(count, mask, (x, y) => y > 1.56, seed)) { const s = q(), base = parted(gap), long = (p[1] - 1.5) + length * (0.9 + s * 0.16); rods.push(...lock(p, (c, t, g) => { const v = base(c, t, g), l = Math.hypot(...v) || 1, w = wave * step(0.2, 0.5, t) * Math.cos(t * 17 + s * 1.6 + (p[0] < gap ? 1 : 0)); return [v[0] / l + w, v[1] / l, v[2] / l + w * 0.6]; }, long, r * (0.8 + s * 0.4), t => off + s * 0.006 + step(0, 0.3, t) * 0.004, { steps: wave ? 16 : 11, tip })); }
  return fuse(bunch(rods, 0.006), coat(0.014, mask), 0.004);
};
const bumps = (list, k = 0.003) => bunch(list.map(([x, y, z, r]) => [x, y, z, x + 1e-4, y, z, r, r]), k);

/** Hats that change everything about a head: flat-brimmed caps either way round, a durag, a bucket hat. */
function hats() {
  const Z = (x, y) => Math.hypot(Math.max(x, 0), Math.max(y, 0)) + Math.min(Math.max(x, y), 0);
  const crown = (x, y, z) => skull(x, y, z) - 0.013 - step(1.675, 1.745, y) * 0.013, seams = (x, y, z) => { const w = Math.abs(((Math.atan2(x, z + 0.012) / (Math.PI / 3) + 0.5) % 1 + 1) % 1 - 0.5); return crown(x, y, z) + 0.0012 * step(0.03, 0.0, w); };
  const flat = way => (x, y, z) => { const q = z * way, w = (q - (way > 0 ? 0.07 : 0.085)) / 0.105, curve = (way > 0 ? 1.672 : 1.655) - x * x * 0.9 - (q - 0.09) * (way > 0 ? 0.13 : 0.22); return Math.max(Z(Math.abs(y - curve) - 0.0022, (Math.pow(Math.abs(x / 0.09) ** 2.6 + Math.max(0, w) ** 2.6, 1 / 2.6) - 1) * 0.088), -(skull(x, y, z) - 0.008), 0.02 - q) - 0.0028; };
  const low = (x, y, z) => Math.max(coat(0.006)(x, y, z), y - 1.675), button = { f: (x, y, z) => egg(x, y, z, 0, 1.7685, -0.014, 0.008, 0.0045, 0.008), box: [-0.02, 1.75, -0.04, 0.02, 1.78, 0.02], cell: 0.002, tag: 4 };
  const snap = way => [{ f: seams, clip: (x, y, z) => 1.667 - (z + 0.02) * 0.08 * way - y, box: HEAD, cell: 0.0034, tag: 4 }, { f: flat(way), box: way > 0 ? [-0.1, 1.62, 0.02, 0.1, 1.69, 0.2] : [-0.1, 1.58, -0.22, 0.1, 1.68, -0.02], cell: 0.0019, tag: 4 }, button, { f: low, box: HEAD, cell: 0.0032, tag: 0 }];
  const line = (x, y, z) => 1.676 - (0.085 - z) * 0.22 - step(-0.035, -0.095, z) * 0.085 - y, wrap = (x, y, z) => skull(x, y, z) - 0.0065 - 0.0018 * step(0.004, 0, Math.abs(x)) + 0.0009 * Math.sin((y - z * 0.5) * 260 + noise(x * 20, y * 20, z * 20) * 3) * step(0.02, 0.07, Math.abs(x));
  const tail = (x, y, z) => { const t = clamp((1.58 - y) / 0.19), back = -0.108 - 0.02 * Math.sin(t * 2.2), w = 0.034 + t * 0.022; return Math.max(Math.abs(z - back - Math.cos(x * 130) * 0.0035 * (0.3 + t)) - 0.0024, Math.abs(x) - w, y - 1.59, 1.385 - y + Math.abs(x) * 0.3) - 0.001; };
  const brim = (x, y, z) => { const d = skull(x, 1.68, z), curve = 1.678 - Math.max(0, d) * 0.62; return Math.max(Z(Math.abs(y - curve) * 0.85 - 0.0018, d - 0.06), -d + 0.003) - 0.0028; }, pail = (x, y, z) => { const d = skull(x, Math.min(y, 1.69), z) - 0.013 + Math.max(0, y - 1.69) * 0.28; return meet(d, y - 1.776, 0.018); };
  return {
    snapback: () => snap(1), backwards: () => snap(-1),
    durag: () => [{ f: wrap, clip: line, box: [-0.13, 1.5, -0.17, 0.13, 1.8, 0.14], cell: 0.0032, tag: 4, rims: [{ clip: line, wide: 0.013, thick: 0.003, tag: 4 }] }, { f: tail, box: [-0.07, 1.36, -0.16, 0.07, 1.61, -0.08], cell: 0.0028, tag: 4 }],
    bucket: () => [{ f: (x, y, z) => Math.max(pail(x, y, z), 1.672 - y, -skull(x, y, z) - 0.004), box: HEAD, cell: 0.0034, tag: 4 }, { f: brim, box: [-0.19, 1.61, -0.22, 0.19, 1.7, 0.2], cell: 0.0024, tag: 4 }, { f: low, box: HEAD, cell: 0.0032, tag: 0 }],
  };
}

export const HAIR = {
  short() {      // short, brushed forward, a little rough
    const q = random(11), rods = [];
    for (const p of roots(300, { line: 0.002 }, (x, y) => y > 1.6)) { const s = q(), a = q() - 0.5, high = step(1.62, 1.7, p[1]); rods.push(...lock(p, (c, t, g) => along([a * 0.7 + c[0] * 2, -0.12 - (1 - high) * 0.9, 1], g).map((v, i) => v + g[i] * 0.2 * high), 0.03 + high * 0.026, 0.0068 + s * 0.002, t => 0.004 + high * 0.012 * (0.3 + t) + s * 0.004, { steps: 4, tip: 0.2 })); }
    return one(fuse(bunch(rods, 0.0025), coat((x, y) => 0.004 + step(1.6, 1.7, y) * 0.011), 0.005));
  },
  afro() { const f = (x, y, z) => { const d = egg(x, y, z, 0, 1.684, -0.03, 0.158, 0.148, 0.146) + noise(x * 60, y * 60, z * 60) * 0.0042 + noise(x * 130, y * 130, z * 130) * 0.0022, face = Math.min(1.7 - y - x * x * 3, z - 0.05), ear = Math.min(1.61 - y, z + 0.03); return Math.max(meet(d, -Math.max(-Math.max(face, ear), -1), 0.02), -skull(x, y, z) - 0.006, 1.55 - y); }; return one(f, [-0.18, 1.52, -0.2, 0.18, 1.85, 0.14], 0.0035); },
  long: () => one(falling(0.17), LONGBOX, 0.0034),
  bun() { const slick = (x, y, z) => coat((a, b, c) => 0.0095 + 0.0016 * Math.sin(Math.atan2(a, b - 1.66 - c * 0.3) * 38 + noise(a * 30, b * 30, c * 30) * 1.4), { line: 0.004, side: -0.003 })(x, y, z), top = (x, y, z) => { const a = Math.atan2(z + 0.075, x), d = ball(x, y, z, 0, 1.768, -0.072, 0.044); return d + 0.0024 * Math.sin(a * 5 + (y - 1.77) * 130); }; return [{ f: fuse(slick, top, 0.006), box: HEAD, cell: 0.003, tag: 0 }, { f: (x, y, z) => ring(x, y + z * 0.5 + 0.0, z, 0, 1.7, -0.061, 0.031, 0.031, 0.0058), box: [-0.05, 1.68, -0.12, 0.05, 1.78, 0.0], cell: 0.0025, tag: 4 }]; },
  locs() {
    const q = random(23), rods = [], mask = { line: 0.002, ears: 0, side: -0.004 };
    for (const p of roots(150, mask, (x, y) => y > 1.57)) { const s = q(), base = parted(0.004), pieces = lock(p, base, (p[1] - 1.5) + 0.1 + s * 0.05, 0.0092, t => 0.009 + s * 0.012 + step(0, 0.3, t) * 0.004, { steps: 12, tip: 0.8 }); rods.push(...pieces.map((r, i) => [...r.slice(0, 6), r[6] * (i % 2 ? 1.12 : 0.92), r[7] * (i % 2 ? 0.92 : 1.12)])); }
    return one(both(bunch(rods, 0.0012), coat(0.006, mask)), LONGBOX, 0.003);
  },
  swept() {      // short sides, long on top, thrown over to one side
    const q = random(31), rods = [], mask = { line: 0.006 };
    for (const p of roots(620, mask, (x, y) => y > 1.655, 9)) { const s = q(), front = step(-0.05, 0.08, p[2]); rods.push(...lock(p, (c, t, g) => along([1, 0.1 - t * 0.5, 0.42 - t * 0.9 + front * 0.35], g).map((v, i) => v + g[i] * (0.62 - t * 1.25) * (0.5 + front)), (0.058 + front * 0.036 + s * 0.012) * (1 - step(0.01, 0.075, p[0]) * 0.5), 0.0078, t => 0.011 + Math.sin(Math.min(1, t * 1.15) * 3) * (0.012 + front * 0.017) + s * 0.002, { steps: 7, tip: 0.18 })); }
    return one(fuse(bunch(rods, 0.0055), coat((x, y, z) => 0.0055 + step(1.63, 1.7, y) * (0.0165 + 0.014 * Math.exp(-(((x + 0.045) / 0.035) ** 2) - ((z - 0.06) / 0.045) ** 2)) + 0.0008 * Math.sin((y * 2 + z) * 330)), 0.005)).map(p => ({ ...p, f: fuse(p.f, (x, y, z) => egg(x, y, z, -0.012, 1.728, 0.014, 0.068, 0.04, 0.072), 0.008) }));
  },
  curls() { const q = random(41), list = []; for (const p of roots(560, { line: 0.004 }, (x, y) => y > 1.63, 4)) { const h = step(1.62, 1.7, p[1]), g = gradient(skull, ...p), r = 0.0105 + h * 0.006 * q() + h * 0.002; for (let i = 0; i < 1 + h * 2; ++i) { const o = 0.005 + i * 0.013 * h; list.push([p[0] + g[0] * o + (q() - 0.5) * 0.012, p[1] + g[1] * o + (q() - 0.5) * 0.012, p[2] + g[2] * o + (q() - 0.5) * 0.012, r]); } } return one(fuse(bumps(list, 0.002), coat((x, y) => 0.0045 + step(1.62, 1.69, y) * 0.008), 0.004)); },
  braids() {
    const rods = [], rows = 9, q = random(51);
    for (let i = 0; i < rows; ++i) {
      const a = (i / (rows - 1) - 0.5) * 2, x0 = a * 0.066, pts = []; let p = [x0, 1.694 - x0 * x0 * 5, 0.075 - Math.abs(a) * 0.03];
      for (let s = 0; s < 90; ++s) { const d = under(...p), g = gradient(under, ...p, 0.002), hangs = p[2] < -0.05 && p[1] < 1.64; for (let c = 0; c < 3; ++c) p[c] += g[c] * ((hangs ? 0.012 : 0.0055) - d) * (hangs && d > 0.012 ? 0 : 0.9); pts.push([...p]); if (p[1] < 1.33 + q() * 0.012) break; const v = hangs ? [a * 0.06, -1, -0.03] : along([a * 0.25, 0.25, -1], g), l = Math.hypot(...v); p = p.map((c, k) => c + v[k] / l * 0.0085); }
      for (let s = 0; s + 1 < pts.length; ++s) { const r = 0.0092 * (s % 2 ? 1 : 0.78) * (s > pts.length - 5 ? 0.75 : 1), e = 0.0092 * (s % 2 ? 0.78 : 1), w = (s % 2 ? 1 : -1) * 0.002; rods.push([pts[s][0] + w, pts[s][1], pts[s][2], pts[s + 1][0] - w, pts[s + 1][1], pts[s + 1][2], r, e]); }
    }
    return one(fuse(bunch(rods, 0.0015), coat(0.0022, { line: 0.002 }), 0.002), LONGBOX, 0.0027);
  },
  bob: () => one(falling(0.02, { count: 340, r: 0.0102, off: 0.014, seed: 8, gap: -0.02, tip: 0.6 }), LONGBOX, 0.0032),
  ponytail() {
    const slick = coat((a, b, c) => 0.0095 + 0.0015 * Math.sin(Math.atan2(a, b - 1.63 - c * 0.2) * 40 + noise(a * 30, b * 30, c * 30) * 1.4), { line: 0.004, side: -0.003 }), q = random(61), rods = [];
    for (let i = 0; i < 34; ++i) { const a = i * 2.4, r = Math.sqrt((i + 0.5) / 34) * 0.017, s = q(); let p = [Math.cos(a) * r, 1.715 + Math.sin(a) * r * 0.8, -0.115], v = [Math.cos(a) * 0.18, 0.35, -1]; const n = 13; for (let k = 0; k < n; ++k) { const t = k / n, e = p.map((c, j) => c + v[j] * 0.0245 / Math.hypot(...v)); rods.push([...p, ...e, 0.0095 * (1 - t ** 3 * 0.75), 0.0095 * (1 - ((k + 1) / n) ** 3 * 0.75)]); p = e; v = [v[0] * 0.8 + Math.sin(t * 7 + s) * 0.1, v[1] - 0.34, v[2] * 0.72 - (p[2] > -0.15 ? 0.15 : -0.02)]; } }
    return [{ f: fuse(slick, bunch(rods, 0.003), 0.006), box: [-0.17, 1.36, -0.25, 0.17, 1.8, 0.14], cell: 0.0031, tag: 0 }, { f: (x, y, z) => { const a = (z + 0.124), b = y - 1.717, u = a * 0.93 - b * 0.36, v = a * 0.36 + b * 0.93; return len(len(x, v) - 0.0235, u) - 0.0065; }, box: [-0.04, 1.67, -0.16, 0.04, 1.77, -0.08], cell: 0.0024, tag: 4 }];
  },
  puffs() { const slick = coat((a, b, c) => 0.0075 + 0.0013 * Math.sin(Math.atan2(Math.abs(a) - 0.07, b - 1.72) * 14 + c * 90), { line: 0.003 }), puff = (x, y, z) => ball(Math.abs(x), y, z, 0.092, 1.752, -0.03, 0.06) + noise(x * 60, y * 60, z * 60) * 0.0042 + noise(x * 130, y * 130, z * 130) * 0.002; return [{ f: fuse(slick, puff, 0.006), box: HEAD, cell: 0.0031, tag: 0 }]; },
  waves: () => one(falling(0.2, { wave: 0.62, r: 0.0102, count: 280, seed: 14, gap: 0.02, off: 0.013 }), LONGBOX, 0.0034),
  buzz: () => one(coat(0.0032, { line: 0 }, 0.008), HEAD, 0.0034),
  twists() { const q = random(71), rods = []; for (const p of roots(520, { line: 0.002 }, (x, y) => y > 1.655, 6)) { const g = gradient(skull, ...p), s = q(), b = [g[0] + (q() - 0.5) * 0.9, g[1] * 0.8 + 0.1 + (q() - 0.5) * 0.4, g[2] + (q() - 0.4) * 0.9], l = Math.hypot(...b), n = 5, h = (0.034 + s * 0.012) / n; let c = [...p]; for (let i = 0; i < n; ++i) { const e = c.map((v, k) => v + (b[k] / l) * h - (k === 1 ? i * 0.0011 : 0)); rods.push([...c, ...e, i % 2 ? 0.0076 : 0.0062, i % 2 ? 0.0062 : 0.0076]); c = e; } } return one(both(bunch(rods, 0.001), coat((x, y) => 0.0032 + step(1.62, 1.68, y) * 0.009)), HEAD, 0.0027); },
  cap() {
    const crown = (x, y, z) => skull(x, y, z) - 0.0115 - step(1.67, 1.74, y) * 0.004, seams = (x, y, z) => { const a = Math.atan2(x, z + 0.012), w = Math.abs(((a / (Math.PI / 3) + 0.5) % 1 + 1) % 1 - 0.5); return crown(x, y, z) + 0.0011 * step(0.03, 0.0, w); };
    const brim = (x, y, z) => { const u = x / 0.083, w = (z - 0.07) / 0.105, curve = 1.6655 - x * x * 3.4 - (z - 0.09) * 0.17; return Math.max(Math.abs(y - curve) - 0.0024, (Math.hypot(u, Math.max(0, w)) - 1) * 0.083, -(skull(x, y, z) - 0.008)) - 0.001; };
    return [{ f: seams, clip: (x, y, z) => 1.664 - (z + 0.02) * 0.1 - y, box: HEAD, cell: 0.0034, tag: 4 }, { f: brim, box: [-0.1, 1.62, 0.02, 0.1, 1.69, 0.2], cell: 0.0026, tag: 4 }, { f: (x, y, z) => egg(x, y, z, 0, 1.7565, -0.014, 0.008, 0.0045, 0.008), box: [-0.02, 1.74, -0.04, 0.02, 1.77, 0.02], cell: 0.002, tag: 4 }, { f: (x, y, z) => Math.max(coat(0.006)(x, y, z), y - 1.675), box: HEAD, cell: 0.0032, tag: 0 }];
  },
  beanie() {
    const d0 = (x, y, z) => skull(x, y, z) - 0.013 - step(1.7, 1.77, y) * 0.012, low = (x, y, z) => 1.655 - (z + 0.02) * 0.22 - y, knit = (x, y, z) => 0.0013 * Math.sin(Math.atan2(x, z + 0.012) * 46);
    return [{ f: (x, y, z) => Math.max(d0(x, y, z) + knit(x, y, z), low(x, y, z) + 0.0, -skull(x, y, z) - 0.004), box: HEAD, cell: 0.0032, tag: 4 }, { f: (x, y, z) => { const a = Math.abs(d0(x, y, z) - 0.003) - 0.0055 + knit(x, y, z), b = Math.abs(low(x, y, z) + 0.017) - 0.018; return Math.hypot(Math.max(a, 0), Math.max(b, 0)) + Math.min(Math.max(a, b), 0) - 0.002; }, box: HEAD, cell: 0.0032, tag: 4 }, { f: (x, y, z) => Math.max(coat(0.006)(x, y, z), y - 1.67), box: HEAD, cell: 0.0032, tag: 0 }];
  },
  ...hats(),
  /** A few dozen thick ones, each rolled by hand. */
  thicklocs() {
    const q = random(83), rods = [], mask = { line: 0.002, ears: 0, side: -0.004 };
    for (const p of roots(92, mask, (x, y) => y > 1.585, 12)) { const s = q(), long = Math.max(0.07, (p[1] - 1.5) + 0.045 + s * 0.05), pieces = lock(p, parted(0.006), long, 0.0172 + s * 0.0035, t => 0.013 + s * 0.013 + step(0, 0.3, t) * 0.006, { steps: 9, tip: 0.72, belly: 0.25 }); rods.push(...pieces.map((r, i) => [...r.slice(0, 6), r[6] * (i % 2 ? 1.06 : 0.95), r[7] * (i % 2 ? 0.95 : 1.06)])); }
    return one(both(bunch(rods, 0.0012), coat(0.007, mask)), LONGBOX, 0.0034);
  },
  /** Thick rows, tight to the head, that end at the neck. */
  cornrows() {
    const rods = [], rows = 7;
    for (let i = 0; i < rows; ++i) {
      const a = (i / (rows - 1) - 0.5) * 2, x0 = a * 0.064, pts = []; let p = [x0, 1.692 - x0 * x0 * 5, 0.076 - Math.abs(a) * 0.03];
      for (let s = 0; s < 60; ++s) { const d = skull(...p), g = gradient(skull, ...p, 0.002); for (let c = 0; c < 3; ++c) p[c] += g[c] * (0.0058 - d); pts.push([...p]); if (p[1] < 1.548 && p[2] < 0) break; const v = along([-a * 0.12 * step(0, -0.09, p[2]) + a * 0.3 * step(0, 0.06, p[2]), 0.2 - step(-0.05, -0.1, p[2]), -1], g), l = Math.hypot(...v); p = p.map((c, k) => c + v[k] / l * 0.0105); }
      for (let s = 0; s + 1 < pts.length; ++s) { const end = Math.min(1, (pts.length - s) / 5, (s + 2) / 4), w = (s % 2 ? 1 : -1) * 0.0022; rods.push([pts[s][0] + w, pts[s][1], pts[s][2], pts[s + 1][0] - w, pts[s + 1][1], pts[s + 1][2], (s % 2 ? 0.0118 : 0.0094) * end, (s % 2 ? 0.0094 : 0.0118) * end]); }
    }
    return one(fuse(bunch(rods, 0.0015), coat(0.0014, { line: 0.002 }), 0.0015), HEAD, 0.0026);
  },
  fade() { return one((x, y, z) => { const t = step(1.655, 1.7, y); return Math.max(coat((a, b, c) => 0.0006 + t * 0.0085 + t * 0.0011 * Math.sin(len(a, b - 1.77, c + 0.05) * 420), { line: 0.001 }, 0.006)(x, y, z), 1.652 - y); }, HEAD, 0.003); },
  hightop() { return one((x, y, z) => { const up = clamp((y - 1.68) / 0.11), r = 1 + up * 0.1, d = (Math.pow(Math.abs(x / (0.094 * r)) ** 3 + Math.abs((z + 0.012) / (0.112 * r)) ** 3, 1 / 3) - 1) * 0.095, top = meet(d, y - 1.806 + x * x * 0.8, 0.02) + noise(x * 60, y * 60, z * 60) * 0.0032 + noise(x * 130, y * 130, z * 130) * 0.0018; return Math.max(join(top, coat(0.004)(x, y, z), 0.008), bare(x, y, z, { line: 0.002 }) - 0.002, 1.655 - y, -skull(x, y, z) - 0.006); }, [-0.18, 1.6, -0.18, 0.18, 1.86, 0.16], 0.0033); },
  hijab() {
    const f = (x, y, z) => { let d = join(skull(x, y, z) - 0.012, egg(Math.abs(x), y, z, 0.085, 1.595, -0.012, 0.034, 0.05, 0.045), 0.03); d = join(d, rod(x, y, z, 0, 1.4, -0.012, 0, 1.52, 0.004, 0.078, 0.074), 0.05); d = join(d, egg(x, y, z, 0, 1.385, 0.0, 0.15, 0.06, 0.098), 0.05); if (y < 1.46) d = Math.max(d, -torso(x, y, z) - 0.004); const g = Math.sin((y * 1.0 + Math.abs(x) * 0.75 - z * 0.35) * 150 + noise(x * 14, y * 14, z * 14) * 2) * 0.0028 * step(1.55, 1.47, y); d -= g; const face = Math.max((len(x / 0.073, (y - 1.592) / 0.104) - 1) * 0.073, 0.02 - z); return Math.max(cut(d, face, 0.008), -skull(x, y, z) - 0.004); };
    return [{ f, box: [-0.2, 1.3, -0.17, 0.2, 1.79, 0.17], cell: 0.0036, tag: 4 }];
  },
};
const jawline = (x, y, z) => { const X = Math.abs(x), side = z - 0.03 - (1.6 - y) * 0.1; return Math.max(y - (1.553 + Math.max(0, X - 0.045) * 1.4), -(z - 0.012), 1.468 - y, X > 0.07 ? y - 1.6 : -1) - side * 0; };
const mouthGap = (x, y, grow = 0) => (len(x / (0.029 + grow), (y - 1.5305) / (0.0125 + grow)) - 1) * 0.0125;
const fur = (x, y, z) => 0.0011 * Math.sin((y * 3 + Math.abs(x)) * 210 + noise(x * 60, y * 40, z * 60) * 3);
const beard = (thick, area) => (x, y, z) => { const m = area(x, y, z); return Math.max(skull(x, y, z) - 0.0028 - thick * step(0.002, -0.014, m) + fur(x, y, z), m, -skull(x, y, z) - 0.004); };
const tache = (x, y, z) => { const X = Math.abs(x), d = rod(X, y, z, 0.004, 1.5435, 0.1035, 0.0305, 1.534, 0.0885, 0.0062, 0.0028); return d + fur(x, y, z) * 0.6; };
export const BEARDS = {
  moustache: () => one(tache, [-0.05, 1.51, 0.05, 0.05, 1.57, 0.13], 0.0022),
  goatee: () => one((x, y, z) => join(tache(x, y, z), beard(0.009, (a, b, c) => Math.max((len(a / 0.027, (b - 1.492) / 0.0255) - 1) * 0.026, 0.03 - c))(x, y, z), 0.003), [-0.06, 1.45, 0.0, 0.06, 1.57, 0.13], 0.0024),
  /** Edges as neat as if cut with a knife, and the lips left clear. */
  boxed: () => one((x, y, z) => { const b = beard(0.0088, (a, q, c) => Math.max(jawline(a, q, c), -mouthGap(a, q, 0.003)))(x, y, z), t = rod(Math.abs(x), y, z, 0.002, 1.5475, 0.1035, 0.036, 1.532, 0.083, 0.0066, 0.0056); return join(b, t, 0.006); }, [-0.12, 1.44, -0.02, 0.12, 1.62, 0.13], 0.0026),
  full: () => one((x, y, z) => { const b = beard(0.0125, (a, q, c) => Math.max(jawline(a, q, c), -mouthGap(a, q)))(x, y, z); return join(b, tache(x, y, z), 0.005); }, [-0.12, 1.44, -0.02, 0.12, 1.62, 0.13], 0.0028),
};
const browOn = (thick, tall, lift = 0) => one((x, y, z) => { const X = Math.abs(x), t = clamp((X - 0.017) / 0.055), mid = 1.6455 + lift + Math.sin(t * 2.5) * 0.0045 - t * t * 0.004, h = tall * mix(1, 0.42, t ** 1.6) * (0.62 + 0.38 * step(0, 0.16, t)), a = Math.abs(y - mid) - h, b = Math.abs(X - 0.044) - 0.0285, q = Math.max(a, b), d = skull(x, y, z) - 0.0035 + 0.0003 * Math.sin((X * 1.2 + y * 0.8) * 420); return Math.max(d - thick * step(0.002, -0.004, q), q, -d - 0.012); }, [-0.09, 1.615, 0.02, 0.09, 1.68, 0.13], 0.0017);
export const BROWS = { natural: () => browOn(0.0048, 0.0064), thick: () => browOn(0.0058, 0.0088), thin: () => browOn(0.004, 0.0046, 0.0015), sculpted: () => browOn(0.0088, 0.0112, 0.0025) };
/** Lashes along the upper lid, longer towards the outside. */
export const LASHES = { lashes: () => one((x, y, z) => { const X = Math.abs(x); let d = 1; const n = 14, at = t => { const u = mix(-0.0215, 0.0238, t), p = u / 0.0236, h = Math.sqrt(Math.max(0, 1 - p * p)) * (0.0163 - Math.max(0, -u) * 0.12) + u * 0.12 + 0.0005, dz = Math.sqrt(Math.max(0, (EYE_R + 0.0042) ** 2 - u * u - h * h)); return [EYE[0] + u, EYE[1] + h, EYE[2] + dz]; }; for (let i = 0; i < n; ++i) { const a = at(i / n), b = at((i + 1) / n), r = mix(0.0009, 0.0021, i / n); d = Math.min(d, rod(X, y, z, ...a, ...b, r, r * 1.05)); } const e = at(1); return join(d, rod(X, y, z, ...at(0.9), e[0] + 0.0075, e[1] + 0.0062, e[2] - 0.001, 0.0022, 0.0006), 0.001); }, [-0.09, 1.59, 0.04, 0.09, 1.65, 0.12], 0.0012, 3) };
void armAt; void cut;
