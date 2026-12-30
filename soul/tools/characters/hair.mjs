// Hair, hats, beards and brows. Hair is laid as locks that follow the skull and then fall.
import { join, cut, meet, ball, egg, rod, ring, step, noise, random, clamp, mix, len } from './sdf.mjs';
import { skull, head, torso, neck } from './body.mjs';
import { gradient } from './mesh.mjs';
import { EYE, EYE_R, LID, seam } from '../../client/characters/rig.js';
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
function lock(start, dir, length, r0, lift, { tip = 0.25, steps = 9, belly = 0.35, soft = 5 } = {}) {
  let p = [...start]; const out = [], h = length / steps, pts = [];
  for (let i = 0; i <= steps; ++i) {
    const t = i / steps, want = lift(t), d = under(...p), g = gradient(under, ...p, 0.002); if (d < want || i < 2) for (let a = 0; a < 3; ++a) p[a] += g[a] * (want - d) * (i ? 0.85 : 1);
    pts.push([...p]); const v = dir(p, t, g), l = Math.hypot(...v) || 1; p = p.map((c, a) => c + v[a] / l * h);
  }
  // No kinks where it leaves the head or meets a shoulder: an even curve, with twice the points, that still stays off whatever is below.
  for (let k = 0; k < soft; ++k) for (let i = 2; i < pts.length - 1; ++i) { const q = pts[i].map((v, a) => v * 0.5 + (pts[i - 1][a] + pts[i + 1][a]) * 0.25), d = under(...q), want = lift(i / steps) * 0.75; if (d < want) { const g = gradient(under, ...q, 0.002); for (let a = 0; a < 3; ++a) q[a] += g[a] * (want - d); } pts[i] = q; }
  const fine = []; for (let i = 0; i < steps; ++i) { const [a, b, c, e] = [pts[Math.max(0, i - 1)], pts[i], pts[i + 1], pts[Math.min(steps, i + 2)]]; fine.push(b, b.map((v, k) => (v + c[k]) * 0.5625 - (a[k] + e[k]) * 0.0625)); } fine.push(pts[steps]); pts.length = 0; pts.push(...fine); steps *= 2;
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
  for (const p of roots(count, mask, (x, y) => y > 1.56, seed)) { const s = q(), base = parted(gap), long = (p[1] - 1.5) + length * (0.9 + s * 0.16); rods.push(...lock(p, (c, t, g) => { const v = base(c, t, g), l = Math.hypot(...v) || 1, w = wave * step(0.2, 0.5, t) * Math.cos(t * 17 + s * 1.6 + (p[0] < gap ? 1 : 0)); return [v[0] / l + w, v[1] / l, v[2] / l + w * 0.6]; }, long, r * (0.8 + s * 0.4), t => off + s * 0.006 + step(0, 0.3, t) * 0.004, { steps: wave ? 16 : 11, tip, soft: wave ? 1 : 4 })); }
  return fuse(bunch(rods, 0.006), coat(0.014, mask), 0.004);
};
/** A lock wound round itself like a spring: `wide` across, a turn every `turn` metres, tight at the root and looser on the way down. */
const spring = (rods, { wide = 0.009, turn = 0.03, r = 0.0062, start = 0, tip = 0.75 }) => {
  const out = [], total = rods.reduce((s, q) => s + len(q[3] - q[0], q[4] - q[1], q[5] - q[2]), 0); let gone = 0, last = null, side = null, wound = start;
  for (const q of rods) {
    const d = [q[3] - q[0], q[4] - q[1], q[5] - q[2]], l = len(...d) || 1e-6, n = Math.max(1, Math.ceil(l / 0.0042)), a = d.map(v => v / l);
    // The frame is carried along the lock, so the spring never flips over.
    let u = side ?? (Math.abs(a[1]) < 0.8 ? [0, 1, 0] : [1, 0, 0]); const k = u[0] * a[0] + u[1] * a[1] + u[2] * a[2]; u = u.map((v, i) => v - a[i] * k); const m = len(...u) || 1; u = side = u.map(v => v / m); const w = [a[1] * u[2] - a[2] * u[1], a[2] * u[0] - a[0] * u[2], a[0] * u[1] - a[1] * u[0]];
    for (let i = 0; i < n; ++i) { const t = gone / total, wide_ = wide * step(0, 0.08, t) * (0.8 + 0.35 * t), c = Math.cos(wound) * wide_, s = Math.sin(wound) * wide_, p = [0, 1, 2].map(j => q[j] + d[j] * i / n + u[j] * c + w[j] * s), R = r * mix(1, tip, step(0.8, 1, t)); if (last) out.push([...last.p, ...p, last.R, R]); last = { p, R }; gone += l / n; wound += l / n / turn * Math.PI * 2; }
  }
  return out;
};
/** A whole head of springs. `up` is how far they stand off the head before they fall. */
const curly = ({ count, long, wide, turn, r, up, seed, from = 1.6, mask = { line: 0.004, ears: 0, side: -0.004 }, under_ = 0.02 }) => {
  const q = random(seed), rods = [];
  for (const p of roots(count, mask, (x, y) => y > from, seed)) { const s = q(), way = parted(0.01), high = step(1.6, 1.74, p[1]); rods.push(...spring(lock(p, (c, t, g) => { const v = way(c, t, g), l = len(...v) || 1; return v.map((e, i) => e / l + g[i] * Math.max(0, 0.75 - t * 2) * high); }, (p[1] - 1.5) * 0.9 + long * (0.85 + s * 0.3), r, t => 0.013 + wide * 0.6 + up * high * step(0, 0.3, t) * (0.6 + s * 0.6), { steps: 11, tip: 1, soft: 3 }), { wide, turn: turn * (0.85 + s * 0.3), r: r * (0.9 + s * 0.25), start: s * 6.28 })); }
  return fuse(bunch(rods, 0.0022), coat(under_, mask), 0.004);
};
const bumps = (list, k = 0.003) => bunch(list.map(([x, y, z, r]) => [x, y, z, x + 1e-4, y, z, r, r]), k);

/** How low a hat comes: just over the brows in front, down to the nape behind. */
const RIM = z => 1.688 - (0.08 - z) * 0.17;
/** Hats that change everything about a head: flat-brimmed caps either way round, a durag, a bucket hat. */
function hats() {
  const Z = (x, y) => Math.hypot(Math.max(x, 0), Math.max(y, 0)) + Math.min(Math.max(x, y), 0);
  const crown = (x, y, z) => skull(x, y, z) - 0.013 - step(1.675, 1.745, y) * 0.013, seams = (x, y, z) => { const w = Math.abs(((Math.atan2(x, z + 0.012) / (Math.PI / 3) + 0.5) % 1 + 1) % 1 - 0.5); return crown(x, y, z) + 0.0012 * step(0.03, 0.0, w); };
  const flat = way => (x, y, z) => { const q = z * way, w = (q - (way > 0 ? 0.07 : 0.085)) / 0.105, curve = (way > 0 ? 1.692 : 1.667) - x * x * 0.9 - (q - 0.09) * (way > 0 ? 0.13 : 0.22); return Math.max(Z(Math.abs(y - curve) - 0.0022, (Math.pow(Math.abs(x / 0.09) ** 2.6 + Math.max(0, w) ** 2.6, 1 / 2.6) - 1) * 0.088), -(skull(x, y, z) - 0.008), 0.02 - q) - 0.0028; };
  const low = (x, y, z) => Math.max(coat(0.006)(x, y, z), y - RIM(z) - 0.008), button = { f: (x, y, z) => egg(x, y, z, 0, 1.7765, -0.014, 0.008, 0.0045, 0.008), box: [-0.02, 1.75, -0.04, 0.02, 1.79, 0.02], cell: 0.002, tag: 4 };
  const rim0 = (x, y, z) => RIM(z) - y;
  const snap = way => [{ f: seams, clip: rim0, box: HEAD, cell: 0.0034, tag: 4 }, { f: flat(way), box: way > 0 ? [-0.1, 1.64, 0.02, 0.1, 1.71, 0.2] : [-0.1, 1.59, -0.22, 0.1, 1.69, -0.02], cell: 0.0019, tag: 4 }, button, { f: low, box: HEAD, cell: 0.0032, tag: 0 }];
  const line = (x, y, z) => 1.698 - (0.085 - z) * 0.3 - step(-0.035, -0.095, z) * 0.085 - y, wrap = (x, y, z) => skull(x, y, z) - 0.0065 - 0.0018 * step(0.004, 0, Math.abs(x)) + 0.0009 * Math.sin((y - z * 0.5) * 260 + noise(x * 20, y * 20, z * 20) * 3) * step(0.02, 0.07, Math.abs(x));
  const tail = (x, y, z) => { const t = clamp((1.58 - y) / 0.19), back = -0.108 - 0.02 * Math.sin(t * 2.2), w = 0.034 + t * 0.022; return Math.max(Math.abs(z - back - Math.cos(x * 130) * 0.0035 * (0.3 + t)) - 0.0024, Math.abs(x) - w, y - 1.59, 1.385 - y + Math.abs(x) * 0.3) - 0.001; };
  const brim = (x, y, z) => { const d = skull(x, 1.69, z), curve = 1.698 - Math.max(0, d) * 0.55; return Math.max(Z(Math.abs(y - curve) * 0.85 - 0.0018, d - 0.06), -d + 0.003) - 0.0028; }, pail = (x, y, z) => { const d = skull(x, Math.min(y, 1.69), z) - 0.013 + Math.max(0, y - 1.7) * 0.24; return meet(d, y - 1.785, 0.018); };
  return {
    snapback: () => snap(1), backwards: () => snap(-1),
    durag: () => [{ f: wrap, clip: line, box: [-0.13, 1.5, -0.17, 0.13, 1.8, 0.14], cell: 0.0032, tag: 4, rims: [{ clip: line, wide: 0.013, thick: 0.003, tag: 4 }] }, { f: tail, box: [-0.07, 1.36, -0.16, 0.07, 1.61, -0.08], cell: 0.0028, tag: 4 }],
    bucket: () => [{ f: (x, y, z) => Math.max(pail(x, y, z), 1.692 - y, -skull(x, y, z) - 0.004), box: HEAD, cell: 0.0034, tag: 4 }, { f: brim, box: [-0.19, 1.63, -0.22, 0.19, 1.72, 0.2], cell: 0.0024, tag: 4 }, { f: low, box: HEAD, cell: 0.0032, tag: 0 }],
  };
}

export const HAIR = {
  /** Big, soft and round: springs that stand off the head and end at the shoulders. */
  bigcurls: () => one(curly({ count: 130, long: 0.075, wide: 0.0135, turn: 0.041, r: 0.0106, up: 0.036, seed: 71, under_: 0.014 }), LONGBOX, 0.0034),
  /** Down past the shoulders, one spring beside the other. */
  spirals: () => one(curly({ count: 92, long: 0.19, wide: 0.0128, turn: 0.046, r: 0.0112, up: 0.02, seed: 73, under_: 0.014 }), LONGBOX, 0.0034),
  curlybob: () => one(curly({ count: 140, long: 0.012, wide: 0.012, turn: 0.036, r: 0.0098, up: 0.026, seed: 79, under_: 0.013 }), LONGBOX, 0.0033),
  /** Smooth to the top, then all of it out at once. */
  curlypuff() {
    const slick = coat((a, b, c) => 0.0085 + 0.0012 * Math.sin(Math.atan2(a, b - 1.68 - c * 0.3) * 38 + noise(a * 30, b * 30, c * 30) * 1.4), { line: 0.004, side: -0.003 }), at = [0, 1.79, -0.04], q = random(83), rods = [];
    for (let i = 0; i < 74; ++i) { const y = 1 - (i + 0.5) / 74 * 1.45, a = i * 2.39996, s = Math.sqrt(1 - y * y), v = [Math.cos(a) * s, y, Math.sin(a) * s], long = 0.084 + q() * 0.02, pts = Array.from({ length: 8 }, (_, k) => { const t = k / 7; return [at[0] + v[0] * long * t, at[1] + v[1] * long * t * 0.85 - t * t * 0.018, at[2] + v[2] * long * t]; }); rods.push(...spring(pts.slice(1).map((p, k) => [...pts[k], ...p, 0.007, 0.007]), { wide: 0.0115, turn: 0.036, r: 0.0098, start: q() * 6.28 })); }
    const puff = fuse(bunch(rods, 0.0022), (x, y, z) => ball(x, y, z, ...at, 0.06), 0.005), base = skull;
    return [{ f: fuse(slick, (x, y, z) => Math.max(puff(x, y, z), -base(x, y, z) + 0.004), 0.004), box: [-0.17, 1.42, -0.2, 0.17, 1.92, 0.19], cell: 0.0033, tag: 0, slack: 1.05 }, { f: (x, y, z) => ring(x, y, z, 0, 1.75, -0.038, 0.034, 0.034, 0.006), box: [-0.06, 1.73, -0.1, 0.06, 1.77, 0.03], cell: 0.0026, tag: 4 }];
  },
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
    const brim = (x, y, z) => { const u = x / 0.083, w = (z - 0.07) / 0.105, curve = 1.689 - x * x * 3.4 - (z - 0.09) * 0.17; return Math.max(Math.abs(y - curve) - 0.0024, (Math.hypot(u, Math.max(0, w)) - 1) * 0.083, -(skull(x, y, z) - 0.008)) - 0.001; };
    return [{ f: seams, clip: (x, y, z) => RIM(z) - y, box: HEAD, cell: 0.0034, tag: 4 }, { f: brim, box: [-0.1, 1.62, 0.02, 0.1, 1.71, 0.2], cell: 0.0026, tag: 4 }, { f: (x, y, z) => egg(x, y, z, 0, 1.767, -0.014, 0.008, 0.0045, 0.008), box: [-0.02, 1.74, -0.04, 0.02, 1.78, 0.02], cell: 0.002, tag: 4 }, { f: (x, y, z) => Math.max(coat(0.006)(x, y, z), y - RIM(z) - 0.008), box: HEAD, cell: 0.0032, tag: 0 }];
  },
  beanie() {
    const d0 = (x, y, z) => skull(x, y, z) - 0.013 - step(1.7, 1.77, y) * 0.012, low = (x, y, z) => RIM(z) - 0.012 - y, knit = (x, y, z) => 0.0013 * Math.sin(Math.atan2(x, z + 0.012) * 46);
    return [{ f: (x, y, z) => Math.max(d0(x, y, z) + knit(x, y, z), low(x, y, z) + 0.0, -skull(x, y, z) - 0.004), box: HEAD, cell: 0.0032, tag: 4 }, { f: (x, y, z) => { const a = Math.abs(d0(x, y, z) - 0.003) - 0.0055 + knit(x, y, z), b = Math.abs(low(x, y, z) + 0.017) - 0.018; return Math.hypot(Math.max(a, 0), Math.max(b, 0)) + Math.min(Math.max(a, b), 0) - 0.002; }, box: HEAD, cell: 0.0032, tag: 4 }, { f: (x, y, z) => Math.max(coat(0.006)(x, y, z), y - RIM(z)), box: HEAD, cell: 0.0032, tag: 0 }];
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
    const f = (x, y, z) => { let d = join(skull(x, y, z) - 0.012, egg(Math.abs(x), y, z, 0.092, 1.595, -0.012, 0.042, 0.05, 0.045), 0.03); d = join(d, rod(x, y, z, 0, 1.4, -0.012, 0, 1.52, 0.004, 0.078, 0.074), 0.05); d = join(d, egg(x, y, z, 0, 1.385, 0.0, 0.15, 0.06, 0.098), 0.05); if (y < 1.46) d = Math.max(d, -torso(x, y, z) - 0.004); const g = Math.sin((y * 1.0 + Math.abs(x) * 0.75 - z * 0.35) * 150 + noise(x * 14, y * 14, z * 14) * 2) * 0.0028 * step(1.55, 1.47, y); d -= g; const face = Math.max((len(x / 0.094, (y - 1.585) / 0.118) - 1) * 0.094, 0.02 - z); return Math.max(cut(d, face, 0.008), -skull(x, y, z) - 0.004); };
    return [{ f, box: [-0.2, 1.3, -0.17, 0.2, 1.79, 0.17], cell: 0.0036, tag: 4 }];
  },
};
/** Rolled by hand: thick and thin by turns. */
const rolled = (pieces, a = 1.12, b = 0.92) => pieces.map((r, i) => [...r.slice(0, 6), r[6] * (i % 2 ? a : b), r[7] * (i % 2 ? b : a)]);
const beads = (list, tag = 5) => ({ f: bunch(list, 0.0003), box: LONGBOX, cell: 0.0022, tag, slack: 1.05 });
/** Hair drawn up to one spot on top, following the head. */
const gather = (count, mask, to, r, seed, where) => { const rods = [], q = random(seed); for (const s of roots(count, mask, where, seed)) { let c = [...s]; const pts = [c]; for (let i = 0; i < 26; ++i) { const v = to.map((e, k) => e - c[k]), l = Math.hypot(...v); if (l < 0.014) break; c = c.map((e, k) => e + v[k] / l * 0.0105); const d = skull(...c), g = gradient(skull, ...c, 0.002), want = r * 0.9 + 0.012 * step(0.05, 0.01, l); if (d < want) c = c.map((e, k) => e + g[k] * (want - d)); pts.push(c); } const wide = r * (0.85 + q() * 0.3); for (let i = 1; i < pts.length; ++i) rods.push([...pts[i - 1], ...pts[i], wide * (i % 2 ? 1.1 : 0.92), wide * (i % 2 ? 0.92 : 1.1)]); } return rods; };
/** Loops of locs piled on that spot. */
const pile = (at, n, r, size, seed) => { const q = random(seed), rods = []; for (let i = 0; i < n; ++i) { const a = i * 2.4 + q(), t = q() * 0.9 - 0.15, lean = [Math.cos(a), t, Math.sin(a)]; let was = null; for (let k = 0; k <= 9; ++k) { const u = k / 9, w = Math.sin(u * Math.PI), c = [at[0] + lean[0] * size * w + (q() - 0.5) * 0.003 - lean[2] * size * 0.5 * (u - 0.5), at[1] + 0.012 + size * (0.75 + t * 0.5) * w - u * 0.012, at[2] + lean[2] * size * w + lean[0] * size * 0.5 * (u - 0.5)]; if (was) rods.push([...was, ...c, r * (k % 2 ? 1.1 : 0.92), r * (k % 2 ? 0.92 : 1.1)]); was = c; } } return rods; };
const TOPBOX = [-0.17, 1.5, -0.2, 0.17, 1.9, 0.15];
Object.assign(HAIR, {
  /** Locs up in a bun. */
  locbun() { const mask = { line: 0.003, side: -0.003 }, at = [0, 1.768, -0.045]; return one(both(bunch([...gather(120, mask, at, 0.0088, 29, () => true), ...pile(at, 22, 0.0088, 0.042, 31)], 0.0012), coat(0.0065, mask)), TOPBOX, 0.0028); },
  /** The top half up, the rest down. */
  halflocs() {
    const q = random(37), mask = { line: 0.002, ears: 0, side: -0.004 }, at = [0, 1.772, -0.05], rods = [...gather(90, mask, at, 0.0088, 39, (x, y, z) => y > 1.675 && z > -0.06), ...pile(at, 16, 0.0086, 0.036, 41)];
    for (const c of roots(150, mask, (x, y, z) => y > 1.575 && (y < 1.685 || z < -0.05), 43)) { const s = q(); rods.push(...rolled(lock(c, parted(0.0), (c[1] - 1.5) + 0.12 + s * 0.05, 0.0092, t => 0.009 + s * 0.012 + step(0, 0.3, t) * 0.004, { steps: 12, tip: 0.8 }))); }
    return one(both(bunch(rods, 0.0012), coat(0.0065, mask)), [-0.24, 1.14, -0.24, 0.24, 1.9, 0.2], 0.003).map(e => ({ ...e, slack: 1.05 }));
  },
  /** A few very thick ones, standing up. */
  wicks() { const q = random(47), rods = []; for (const c of roots(46, { line: 0.0, side: 0 }, (x, y) => y > 1.665, 5)) { const g = gradient(skull, ...c), b = [g[0] + (q() - 0.5) * 0.3, g[1] * 0.9 + 0.35, g[2] + (q() - 0.5) * 0.3], l = Math.hypot(...b), n = 6, h = (0.066 + q() * 0.02) / n; let was = c.map((v, k) => v - g[k] * 0.004); for (let i = 0; i < n; ++i) { const e = was.map((v, k) => v + b[k] / l * h + (k === 1 ? -i * 0.0011 : g[k] * i * 0.0012)), t = i / n, r = 0.0135 * (1 - t * 0.12); rods.push([...was, ...e, r * (i % 2 ? 1.05 : 0.95), r * (i % 2 ? 0.95 : 1.05)]); was = e; } } return one(both(bunch(rods, 0.0015), coat((x, y) => 0.0024 + step(1.63, 1.68, y) * 0.007)), [-0.2, 1.5, -0.2, 0.2, 1.88, 0.2], 0.003); },
  /** Long locs with gold cuffs. */
  beadlocs() {
    const q = random(53), rods = [], gold = [], mask = { line: 0.002, ears: 0, side: -0.004 }; let n = 0;
    for (const c of roots(125, mask, (x, y) => y > 1.57, 7)) { const s = q(), pieces = rolled(lock(c, parted(-0.012), (c[1] - 1.5) + 0.17 + s * 0.05, 0.0102, t => 0.01 + s * 0.013 + step(0, 0.3, t) * 0.004, { steps: 14, tip: 0.8 })); rods.push(...pieces); if (n++ % 3 === 0) for (const at of n % 2 ? [0.86] : [0.68, 0.79]) { const e = pieces[Math.floor(at * pieces.length)], m = [0, 1, 2].map(k => e[k] + (e[k + 3] - e[k]) * 0.62); gold.push([e[0], e[1], e[2], ...m, 0.0122, 0.0122]); } }
    return [...one(both(bunch(rods, 0.0012), coat(0.0068, mask)), LONGBOX, 0.0031), beads(gold)];
  },
  /** Two coiled buns. */
  spacebuns() { const slick = coat((a, b, c) => 0.0075 + 0.0013 * Math.sin(Math.atan2(Math.abs(a) - 0.06, b - 1.73) * 15 + c * 90), { line: 0.003, side: -0.002 }), coil = (x, y, z) => { const a = Math.abs(x) - 0.066, b = y - 1.775, c = z + 0.03, up = a * 0.5 + b * 0.866, turn = Math.atan2(c, a * 0.866 - b * 0.5); return egg(a, b, c, 0, 0, 0, 0.0415, 0.0415, 0.0415) + 0.0034 * Math.cos(up * 210 + turn); }; return [{ f: fuse(slick, coil, 0.004), box: TOPBOX, cell: 0.003, tag: 0 }, { f: (x, y, z) => { const a = Math.abs(x) - 0.049, b = y - 1.7455, c = z + 0.03, up = a * 0.5 + b * 0.866, r = Math.hypot(a * 0.866 - b * 0.5, c); return Math.hypot(r - 0.0275, up) - 0.0062; }, box: [-0.1, 1.71, -0.08, 0.1, 1.79, 0.02], cell: 0.0024, tag: 4 }]; },
  /** Shaved sides and a tall stripe of curls. */
  frohawk() { return one((x, y, z) => { const a = Math.atan2(z + 0.02, y - 1.6), R = 0.193 + 0.012 * Math.sin(a * 2 + 1), d = Math.max(Math.hypot(y - 1.6, z + 0.02) - R, 0.09 - Math.hypot(y - 1.6, z + 0.02)), q = meet(d, Math.abs(x) - 0.037 + Math.max(0, Math.hypot(y - 1.6, z + 0.02) - 0.14) * 0.12, 0.022) + noise(x * 60, y * 60, z * 60) * 0.0042 + noise(x * 130, y * 130, z * 130) * 0.0024; return Math.max(join(Math.max(q, 1.6 - y + (z > 0 ? 0.07 : -0.03)), coat(0.0014, { line: 0.001 }, 0.006)(x, y, z), 0.004), bare(x, y, z, { line: 0.003 }) - 0.004, -skull(x, y, z) - 0.006); }, [-0.13, 1.5, -0.25, 0.13, 1.84, 0.19], 0.0032); },
  /** Thin braids by the dozen, down to the chest. */
  boxbraids() {
    const q = random(59), rods = [], mask = { line: 0.003, ears: 0, side: -0.004 };
    for (const c of roots(185, mask, (x, y) => y > 1.575, 9)) { const s = q(), pieces = lock(c, parted(0.014), (c[1] - 1.5) + 0.235 + s * 0.035, 0.0071, t => 0.008 + s * 0.013 + step(0, 0.3, t) * 0.003, { steps: 22, tip: 0.78, belly: 0.08 }); rods.push(...pieces.map((r, i) => { const w = (i % 2 ? 1 : -1) * 0.0014; return [r[0] + w, r[1], r[2], r[3] - w, r[4], r[5], r[6] * (i % 2 ? 1.14 : 0.86), r[7] * (i % 2 ? 0.86 : 1.14)]; })); }
    return one(both(bunch(rods, 0.0009), coat(0.0055, mask)), LONGBOX, 0.0028);
  },
  /** Rows to the back, two braids in front, and beads on the ends. */
  fulani() {
    const rods = [], gold = [], rows = 7;
    for (let i = 0; i < rows; ++i) {
      const a = (i / (rows - 1) - 0.5) * 2, x0 = a * 0.064, pts = []; let c = [x0, 1.692 - x0 * x0 * 5, 0.076 - Math.abs(a) * 0.03];
      for (let s = 0; s < 80; ++s) { const d = under(...c), g = gradient(under, ...c, 0.002), hangs = c[2] < -0.05 && c[1] < 1.6; for (let k = 0; k < 3; ++k) c[k] += g[k] * ((hangs ? 0.011 : 0.0055) - d) * (hangs && d > 0.011 ? 0 : 0.9); pts.push([...c]); if (c[1] < 1.36) break; const v = hangs ? [a * 0.05, -1, -0.02] : along([a * 0.2, 0.2 - step(-0.05, -0.1, c[2]), -1], g), l = Math.hypot(...v); c = c.map((e, k) => e + v[k] / l * 0.0088); }
      for (let s = 0; s + 1 < pts.length; ++s) { const w = (s % 2 ? 1 : -1) * 0.002, m = Math.min(1, (s + 2) / 4); rods.push([pts[s][0] + w, pts[s][1], pts[s][2], pts[s + 1][0] - w, pts[s + 1][1], pts[s + 1][2], (s % 2 ? 0.0102 : 0.008) * m, (s % 2 ? 0.008 : 0.0102) * m]); }
      const e = pts.at(-1); for (let b = 0; b < 3; ++b) gold.push([e[0], e[1] - 0.002 - b * 0.0135, e[2], e[0], e[1] - 0.0095 - b * 0.0135, e[2], 0.0092, 0.0092]);
    }
    for (const m of [1, -1]) { let c = [m * 0.05, 1.684, 0.066]; for (let s = 0; s < 34; ++s) { const d = under(...c), g = gradient(under, ...c, 0.002), want = 0.0068; if (d < want) c = c.map((e, k) => e + g[k] * (want - d)); const e = [c[0] + m * 0.0085 * step(12, 2, s) * 0.55, c[1] - 0.0085, c[2] - 0.0028 * step(10, 0, s)], w = (s % 2 ? 1 : -1) * 0.0014; rods.push([c[0] + w, c[1], c[2], e[0] - w, e[1], e[2], s % 2 ? 0.0078 : 0.0062, s % 2 ? 0.0062 : 0.0078]); c = e; } for (let b = 0; b < 3; ++b) gold.push([c[0], c[1] - 0.002 - b * 0.012, c[2], c[0], c[1] - 0.0085 - b * 0.012, c[2], 0.008, 0.008]); }
    return [...one(fuse(bunch(rods, 0.0012), coat(0.0014, { line: 0.002 }), 0.0015), LONGBOX, 0.0028), beads(gold)];
  },
  /** Waves down, the top half tied up. */
  halfup() { const mask = { line: 0.004, side: -0.003 }, scalp = coat(0.0075, mask), at = [0, 1.768, -0.055], up = bunch(gather(150, mask, at, 0.0085, 61, (x, y, z) => y > 1.68 && z > -0.06), 0.005), down = falling(0.19, { wave: 0.55, r: 0.0102, count: 260, seed: 67, gap: 0, off: 0.012 }), knot = (x, y, z) => { const a = Math.atan2(z - at[2], x); return ball(x, y, z, 0, at[1] + 0.026, at[2], 0.034) + 0.0022 * Math.sin(a * 5 + (y - at[1]) * 140); }; return [{ f: (x, y, z) => Math.min(join(meet(down(x, y, z), y - 1.712 - Math.max(0, -0.05 - z) * 2, 0.022), up(x, y, z), 0.004), knot(x, y, z), scalp(x, y, z)), box: [-0.24, 1.14, -0.24, 0.24, 1.86, 0.2], cell: 0.0033, tag: 0, slack: 1.05 }]; },
  headband() { const f = (x, y, z) => Math.max(Math.abs(skull(x, y, z) - 0.0095) - 0.0045, Math.abs(y - 1.703 + (0.07 - z) * 0.16) - 0.0155) - 0.0014; return [{ f, box: HEAD, cell: 0.003, tag: 4 }]; },
  bandana() { const low = (x, y, z) => 1.698 - (0.085 - z) * 0.4 - y, f = (x, y, z) => skull(x, y, z) - 0.0085 - 0.0016 * Math.sin((z * 1.2 + Math.abs(x) * 0.4) * 120 + noise(x * 16, y * 16, z * 16) * 2) * step(-0.02, -0.09, z), knot = (x, y, z) => { const X = Math.abs(x), z0 = -0.118; let d = egg(x, y, z, 0, 1.612, z0, 0.013, 0.011, 0.011); d = join(d, Math.max(rod(X, y, z, 0.004, 1.61, z0 - 0.003, 0.03, 1.565, z0 - 0.012, 0.008, 0.02), Math.abs(z - z0 + 0.006 + (1.61 - y) * 0.12) - 0.003), 0.004); return d; }; return [{ f, clip: low, box: [-0.13, 1.5, -0.17, 0.13, 1.8, 0.14], cell: 0.0032, tag: 4, rims: [{ clip: low, wide: 0.011, thick: 0.003, tag: 4 }] }, { f: knot, box: [-0.07, 1.53, -0.17, 0.07, 1.64, -0.09], cell: 0.0026, tag: 4 }]; },
});
/** Combed flat, with the hairline a little further back so there is room for baby hairs in front of it. */
const SLEEK = { line: 0.032, side: -0.023 }, sleek = (to = [0, 1.7, -0.11], parting = null) => coat((x, y, z) => 0.0085 + 0.0011 * Math.sin(Math.atan2(Math.abs(x - (parting ?? 0)) + 0.02, len(y - to[1], z - to[2]) + 0.02) * 46 + noise(x * 30, y * 30, z * 30) * 1.2) - (parting === null ? 0 : 0.0075 * step(0.0032, 0.0012, Math.abs(x - parting)) * step(-0.09, -0.06, z) * step(1.66, 1.68, y)), SLEEK);
/** A band of `list`, each [x, y, z, how wide, how thick], round a tail that points along `dir`. */
const tie = (at, dir, wide, thick) => (x, y, z) => { const a = x - at[0], b = y - at[1], c = z - at[2], u = a * dir[0] + b * dir[1] + c * dir[2]; return Math.hypot(Math.sqrt(Math.max(0, a * a + b * b + c * c - u * u)) - wide, u) - thick; };
/** One fat plait along `pts`: three strands that change places. */
const plait = (pts, r, turn = 0.034, grow = 0.05) => { const rods = []; let gone = 0; for (let k = 0; k < 3; ++k) { let was = null; gone = 0; for (let i = 0; i < pts.length - 1; ++i) { const a = pts[i], b = pts[i + 1], l = len(b[0] - a[0], b[1] - a[1], b[2] - a[2]), n = Math.max(1, Math.ceil(l / 0.004)), d = [0, 1, 2].map(j => (b[j] - a[j]) / l); let s = [d[1], -d[0], 0], m = len(...s); if (m < 0.2) { s = [1, 0, 0]; m = 1; } s = s.map(v => v / m); const f = [d[1] * s[2] - d[2] * s[1], d[2] * s[0] - d[0] * s[2], d[0] * s[1] - d[1] * s[0]]; for (let j = 0; j < n; ++j) { const w = (gone / turn + k / 3) * Math.PI * 2, t = (i + j / n) / (pts.length - 1), q = r * (grow > 0.05 ? mix(0.42, 1, step(0.04, grow, t)) : step(0, grow, t)) * mix(1, 0.62, step(0.55, 1, t)), p = [0, 1, 2].map(e => a[e] + (b[e] - a[e]) * j / n + s[e] * Math.sin(w) * q * 0.95 + f[e] * Math.sin(w * 2) * q * 0.42); if (was) rods.push([...was, ...p, q * 0.74, q * 0.74]); was = p; gone += l / n; } } } return rods; };
/** A path that leaves `at` along `v` and then falls, off whatever is below it. */
const drop = (at, v, long, off, { n = 26, heavy = 0.16 } = {}) => { const pts = [at]; let c = at, w = v; for (let i = 0; i < n; ++i) { const l = Math.hypot(...w); c = c.map((e, k) => e + w[k] / l * long / n); const d = under(...c); if (d < off) { const g = gradient(under, ...c, 0.002); c = c.map((e, k) => e + g[k] * (off - d)); } pts.push(c); w = [w[0] / l * 0.86, w[1] / l - heavy, w[2] / l * 0.86]; } return pts; };
const rope = (pts, r0, r1) => pts.slice(1).map((p, i) => [...pts[i], ...p, mix(r0, r1, (i / pts.length) ** 2), mix(r0, r1, ((i + 1) / pts.length) ** 2)]);
const BACKBOX = [-0.24, 1.0, -0.32, 0.24, 1.9, 0.19], out = part => [{ ...part, box: part.box ?? BACKBOX, cell: part.cell ?? 0.0033, tag: 0, slack: 1.05 }];
Object.assign(HAIR, {
  /** All of it up high and smooth, then a long straight tail down the back. */
  highpony() { const at = [0, 1.712, -0.09], q = random(101), rods = []; for (let i = 0; i < 44; ++i) { const a = i * 2.39996, r = Math.sqrt((i + 0.5) / 44) * 0.022, s = q(); rods.push(...rope(drop([Math.cos(a) * r, at[1] + 0.01, at[2] + Math.sin(a) * r * 0.8], [Math.cos(a) * 0.3, 0.75, -0.7 + Math.sin(a) * 0.25], 0.47 + s * 0.05, 0.014 + s * 0.022, { heavy: 0.2 }), 0.0104, 0.004)); } return [...out({ f: fuse(sleek(at), bunch(rods, 0.0035), 0.006) }), { f: tie([0, 1.7235, -0.1015], [0, 0.69, -0.724], 0.026, 0.0068), box: [-0.05, 1.67, -0.15, 0.05, 1.78, -0.05], cell: 0.0024, tag: 4 }]; },
  /** The same, with springs instead of a straight tail. */
  curlypony() { const at = [0, 1.71, -0.09], q = random(103), rods = []; for (let i = 0; i < 40; ++i) { const a = i * 2.39996, r = Math.sqrt((i + 0.5) / 40), s = q(); rods.push(...spring(rope(drop([Math.cos(a) * r * 0.02, at[1] + 0.01, at[2] + Math.sin(a) * r * 0.018], [Math.cos(a) * 0.95 * r, 0.42, -0.75 + Math.sin(a) * 0.45 * r], 0.29 + s * 0.08, 0.022 + s * 0.04, { n: 16, heavy: 0.3 }), 0.01, 0.01), { wide: 0.0125, turn: 0.04, r: 0.0104, start: s * 6.28 })); } return [...out({ f: fuse(sleek(at), bunch(rods, 0.0022), 0.005) }), { f: tie([0, 1.7235, -0.1015], [0, 0.69, -0.724], 0.025, 0.0066), box: [-0.05, 1.67, -0.15, 0.05, 1.78, -0.05], cell: 0.0024, tag: 4 }]; },
  /** A long plait from high on the head. */
  braidpony() { const at = [0, 1.712, -0.09]; return [...out({ f: fuse(sleek(at), bunch(plait(drop([0, at[1], at[2]], [0, 0.85, -0.8], 0.58, 0.026, { n: 30, heavy: 0.2 }), 0.021, 0.075), 0.0012), 0.005), cell: 0.003 }), { f: tie([0, 1.7235, -0.1015], [0, 0.69, -0.724], 0.024, 0.0066), box: [-0.05, 1.67, -0.15, 0.05, 1.78, -0.05], cell: 0.0024, tag: 4 }]; },
  /** Parted in the middle, a bun low on the neck. */
  lowbun() { const c = [0, 1.578, -0.128], knot = (x, y, z) => { const a = Math.atan2(y - c[1], x), r = Math.hypot(x, y - c[1]); return egg(x, y, z, ...c, 0.05, 0.046, 0.036) + 0.0028 * Math.sin(a * 2 + r * 190); }; return out({ f: fuse(sleek([0, 1.58, -0.12], 0), knot, 0.005), box: [-0.17, 1.42, -0.21, 0.17, 1.8, 0.16], cell: 0.0029 }); },
  /** Parted in the middle, two fat plaits over the shoulders. */
  twobraids() { const rods = []; for (const m of [1, -1]) { const pts = []; let c = [m * 0.036, 1.7, 0.066]; for (let s = 0; s < 70; ++s) { const g = gradient(under, ...c, 0.002), d = under(...c), down = c[2] < -0.045 || c[1] < 1.6; if (d < 0.015 || !down) c = c.map((e, k) => e + g[k] * ((down ? 0.015 : 0.0045) - d) * 0.9); pts.push([...c]); if (c[1] < 1.2) break; const v = down ? [m * 0.12 * step(1.5, 1.6, c[1]) - m * 0.1 * step(1.5, 1.4, c[1]), -1, c[1] < 1.56 ? 0.55 * step(0.11, 0.06, c[2]) : 0.25] : along([m * 0.45, 0.1, -1], g), l = Math.hypot(...v); c = c.map((e, k) => e + v[k] / l * 0.011); } rods.push(...plait(pts, 0.0165, 0.062, 0.34)); } return out({ f: fuse(bunch(rods, 0.0012), sleek([0, 1.62, -0.1], 0), 0.003), box: LONGBOX, cell: 0.003 }); },
  /** A deep part on one side and long loose waves. */
  sidewaves: () => one(falling(0.21, { wave: 0.5, r: 0.0106, count: 290, seed: 107, gap: 0.046, off: 0.0135 }), LONGBOX, 0.0034),
  /** Squares of hair, each wound into a knot. */
  bantu() { const knots = [], spots = [[0.032, 0.052], [0.078, 0.012], [0.03, -0.012], [0.082, -0.062], [0.03, -0.082]]; for (const [x, z] of spots) for (const m of [1, -1]) { let y = 1.84; while (skull(m * x, y, z) > 0 && y > 1.5) y -= 0.001; const p = [m * x, y, z], g = gradient(skull, ...p), u = Math.abs(g[1]) < 0.9 ? [g[2], 0, -g[0]] : [1, 0, 0], l = len(...u), a = u.map(v => v / l), b = [g[1] * a[2] - g[2] * a[1], g[2] * a[0] - g[0] * a[2], g[0] * a[1] - g[1] * a[0]]; let was = null; for (let i = 0; i <= 46; ++i) { const t = i / 46, w = t * Math.PI * 2 * 3.1 * m, r = 0.0205 * (1 - t * 0.78), h = 0.006 + t * 0.034, c = p.map((e, k) => e + g[k] * h + a[k] * Math.cos(w) * r + b[k] * Math.sin(w) * r); if (was) knots.push([...was, ...c, 0.0074, 0.0074]); was = c; } knots.push([...p, ...p.map((e, k) => e + g[k] * 0.034), 0.017, 0.008]); }
    const net = (x, y, z) => { let a = 9, b = 9; for (const [u, w] of spots) { const d = Math.hypot(Math.abs(x) - u, z - w); if (d < a) { b = a; a = d; } else if (d < b) b = d; } return Math.min(b - a, Math.abs(x) * 2); }, base = coat((x, y, z) => 0.0072 - 0.006 * step(0.004, 0.0015, net(x, y, z)) * step(1.6, 1.66, y), SLEEK); return out({ f: fuse(bunch(knots, 0.0011), base, 0.003), box: TOPBOX, cell: 0.0028 }); },
  /** Short, pressed into shining ridges that run round the head. */
  fingerwaves() { return out({ f: coat((x, y, z) => { const u = Math.atan2(x + 0.05, z + 0.02), v = y - 0.35 * z + 0.011 * Math.sin(u * 5); return 0.0098 + 0.0042 * Math.sin(v * 250) + 0.0007 * Math.sin(u * 90); }, { ...SLEEK, nape: -0.004 }), box: HEAD, cell: 0.0027 }); },
});
/** Hair that goes down behind the shoulders to the seat, with a few locks left in front. */
const BUTT = [-0.29, 0.8, -0.32, 0.29, 1.82, 0.22], SEAT = 0.865;
const flowing = ({ count, seed, r, gap = 0, front = 0.22, off = 0.012, room = 0.012, steps = 48, tip = 0.5, soft = 3, wave = 0, make = null }) => {
  const q = random(seed), rods = [], mask = { line: 0.004, ears: 0, side: -0.004, nape: -0.012 };
  for (const p of roots(count, mask, (x, y) => y > 1.565, seed)) {
    const s = q(), m = p[0] < gap ? -1 : 1, fore = p[2] > 0.025 && q() < front, base = parted(gap), end = fore ? 1.2 + s * 0.05 : SEAT + (s ** 2) * 0.09;
    rods.push(...(make ?? (e => e))(lock(p, (c, t, g) => { let v = fore || c[1] > 1.63 ? base(c, t, g) : [-m * 0.4 * step(0.0, 0.05, Math.abs(c[0]) - 0.03 - Math.abs(p[0]) * 1.2), -1, -1.15 * step(-0.1 - s * 0.02, -0.02, c[2])]; if (c[1] > 1.55) { const n = len(...v) || 1, k = Math.min(1.1, Math.max(0, under(...c) - off - s * room - 0.003) * 90); v = v.map((e, i) => e / n - g[i] * k); } const l = len(...v) || 1, w = wave * step(0.12, 0.3, t) * Math.cos(t * 27 + s * 1.4 + m); return [v[0] / l + w, v[1] / l, v[2] / l]; }, (p[1] - end) * 1.1 + 0.02, r * (0.85 + s * 0.3), t => -0.003 + (off + s * room + 0.007) * step(0, 0.13, t), { steps, tip, soft, belly: 0.08 }), s));
  }
  return [rods.filter(e => e[1] > 0.82 && e[4] > 0.82), mask];
};
const woven = (a, b, w) => pieces => pieces.map((e, i) => { const k = (i % 2 ? 1 : -1) * w; return [e[0] + k, e[1], e[2], e[3] - k, e[4], e[5], e[6] * (i % 2 ? a : b), e[7] * (i % 2 ? b : a)]; });
const long = (f, cell = 0.0035) => [{ f, box: BUTT, cell, tag: 0, slack: 1.05 }];
Object.assign(HAIR, {
  longstraight() { const [rods, mask] = flowing({ count: 330, seed: 131, r: 0.0108, tip: 0.6 }); return long(fuse(bunch(rods, 0.006), coat(0.013, mask), 0.004)); },
  longwaves() { const [rods, mask] = flowing({ count: 300, seed: 137, r: 0.0114, gap: 0.03, wave: 0.55, soft: 1, tip: 0.55, off: 0.014 }); return long(fuse(bunch(rods, 0.005), coat(0.0135, mask), 0.004)); },
  longcurls() { const [rods, mask] = flowing({ count: 84, seed: 139, r: 0.0128, off: 0.02, room: 0.022, make: (e, s) => spring(e, { wide: 0.0145, turn: 0.056 * (0.85 + s * 0.3), r: 0.0128, start: s * 6.28 }) }); return long(fuse(bunch(rods, 0.0022), coat(0.014, mask), 0.004)); },
  longbraids() { const [rods, mask] = flowing({ count: 170, seed: 149, r: 0.0076, gap: 0.014, room: 0.018, steps: 52, tip: 0.8, make: woven(1.14, 0.86, 0.0014) }); return long(both(bunch(rods, 0.0009), coat(0.0055, mask)), 0.003); },
  longlocs() { const [rods, mask] = flowing({ count: 112, seed: 151, r: 0.0108, room: 0.018, tip: 0.8, make: e => rolled(e) }); return long(both(bunch(rods, 0.0012), coat(0.007, mask)), 0.0032); },
  longpony() { const at = [0, 1.712, -0.09], q = random(157), rods = []; for (let i = 0; i < 50; ++i) { const a = i * 2.39996, r = Math.sqrt((i + 0.5) / 50) * 0.022, s = q(); rods.push(...rope(drop([Math.cos(a) * r, at[1] + 0.01, at[2] + Math.sin(a) * r * 0.8], [Math.cos(a) * 0.3, 0.62, -0.62 + Math.sin(a) * 0.22], 0.93 + s * 0.05, 0.016 + s * 0.024, { n: 44, heavy: 0.36 }), 0.0112, 0.005)); } return [...long(fuse(sleek(at), bunch(rods.filter(e => e[4] > 0.82), 0.0035), 0.006)), { f: tie([0, 1.7235, -0.1015], [0, 0.69, -0.724], 0.026, 0.0068), box: [-0.05, 1.67, -0.15, 0.05, 1.78, -0.05], cell: 0.0024, tag: 4 }].map((e, i) => i ? e : { ...e, box: [-0.2, 0.8, -0.36, 0.2, 1.88, 0.19] }); },
  longplait() { const pts = drop([0, 1.585, -0.108], [0, -0.5, -0.8], 0.75, 0.024, { n: 40, heavy: 0.3 }).filter(e => e[1] > 0.83); return long(fuse(bunch(plait(pts, 0.027, 0.09), 0.0012), sleek([0, 1.585, -0.115], 0), 0.005), 0.0031); },
});
/** Baby hairs: fine strands brushed flat on the skin in front of the hairline. Each is a list of [degrees round from the front, height]. */
const laid = (swoops, seed) => {
  const q = random(seed), rods = [], face = (x, y, z) => Math.min(skull(x, y, z), head(x, y, z)), at = (deg, y) => { const a = deg / 57.2958, s = Math.sin(a), c = Math.cos(a); let lo = 0.02, hi = 0.17; for (let i = 0; i < 22; ++i) { const r = (lo + hi) / 2; if (skull(s * r, y, -0.005 + c * r) < 0) lo = r; else hi = r; } return [s * lo, y, -0.005 + c * lo]; };
  for (const { path: way, strands = 5, wide = 0.0085, r = 0.0014 } of swoops) for (const m of [1, -1]) for (let k = 0; k < strands; ++k) {
    const o = strands > 1 ? k / (strands - 1) - 0.5 : 0, short = 1 - Math.abs(o) * 0.2 - q() * 0.08, N = 30; let was = null;
    for (let i = 0; i <= N; ++i) {
      const t = i / N * short * (way.length - 1), j = Math.min(way.length - 2, Math.floor(t)), f = t - j, P = e => way[Math.max(0, Math.min(way.length - 1, j + e))], s = c => { const [a, b, d, e] = [P(-1)[c], P(0)[c], P(1)[c], P(2)[c]]; return b + 0.5 * f * (d - a + f * (2 * a - 5 * b + 4 * d - e + f * (3 * (b - d) + e - a))); }, ds = c => { const e = 0.05, u = Math.min(way.length - 1, t + e), i0 = Math.min(way.length - 2, Math.floor(u)); return way[i0][c] + (way[i0 + 1][c] - way[i0][c]) * (u - i0) - (way[j][c] + (way[j + 1][c] - way[j][c]) * f); };
      // The strands lie side by side at the root and come together at the tip.
      const du = ds(0) * 0.0017, dv = ds(1), l = Math.hypot(du, dv) || 1, w = o * wide * (1 - (i / N) ** 3 * 0.75), p = at(s(0) - dv / l * w / 0.0017, s(1) + du / l * w); p[0] *= m;
      const g = gradient(face, ...p, 0.002), d = face(...p); for (let c = 0; c < 3; ++c) p[c] += g[c] * (0.0006 - d);
      const R = r * (i / N > 0.7 ? mix(1, 0.6, (i / N - 0.7) / 0.3) : 1); if (was) rods.push([...was.p, ...p, was.R, R]); was = { p, R };
    }
  }
  return [{ f: bunch(rods, 0.0004), box: [-0.118, 1.6, -0.01, 0.118, 1.74, 0.115], cell: 0.00095, tag: 0, slack: 1.05 }];
};
const WISPS = [[[10, 1.722], [15, 1.713], [21, 1.71], [27, 1.714]], [[27, 1.717], [33, 1.706], [40, 1.702], [46, 1.706]], [[42, 1.708], [47, 1.692], [54, 1.684], [60, 1.687]]];
Object.assign(HAIR, {
  edgesoft: () => laid([...WISPS.map(path => ({ path, strands: 3, wide: 0.0088 })), { path: [[60, 1.684], [55, 1.667], [57, 1.648], [64, 1.638]], strands: 3, wide: 0.0088 }], 109),
  edgeswoop: () => laid([{ path: [[8, 1.724], [15, 1.712], [24, 1.708], [32, 1.713], [35, 1.72]], strands: 3, wide: 0.0088 }, { path: [[33, 1.717], [39, 1.7], [48, 1.692], [56, 1.697], [59, 1.704]], strands: 3, wide: 0.0088 }, { path: [[58, 1.696], [49, 1.676], [48, 1.652], [57, 1.634], [66, 1.639], [67, 1.65]], strands: 4, wide: 0.0135 }], 113),
  edgeswirl: () => laid([{ path: [[7, 1.726], [14, 1.712], [24, 1.707], [33, 1.712], [34, 1.72], [29, 1.721]], strands: 3, wide: 0.0088 }, { path: [[32, 1.719], [38, 1.7], [48, 1.69], [57, 1.695], [58, 1.704], [53, 1.705]], strands: 3, wide: 0.0088 }, { path: [[60, 1.698], [47, 1.68], [43, 1.652], [50, 1.625], [63, 1.617], [71, 1.63], [67, 1.643], [60, 1.639], [60, 1.631]], strands: 4, wide: 0.0135 }], 127),
});
const fur = (x, y, z) => 0.0011 * Math.sin((y * 3 + Math.abs(x)) * 210 + noise(x * 60, y * 40, z * 60) * 3);
/** Under the mouth from one ear to the other, with the lips left clear. */
const jawline = (x, y, z) => { const X = Math.abs(x), top = X < 0.088 ? seam(X) - 0.0195 : mix(seam(0.088) - 0.0195, 1.618, step(0.088, 0.1, X)); return Math.max(y - top, 0.018 - z, 1.462 - y); };
const beard = (thick, area) => (x, y, z) => { const m = area(x, y, z), s = Math.min(skull(x, y, z), m < 0.02 ? head(x, y, z) : 1); return Math.max(s - 0.0015 - thick * step(0.002, -0.014, m) * (1 - 0.6 * step(1.53, 1.575, y)) + fur(x, y, z), m, -skull(x, y, z) - 0.012); };
/** Between the nose and the upper lip. */
const tache = (wide, tall) => beard(0.0095, (x, y, z) => { const X = Math.abs(x), t = clamp(X / wide); return Math.max(Math.abs(y - seam(X) - 0.0235 + t * t * 0.006) - tall * (1 - 0.55 * t * t), X - wide, 0.03 - z); });
const LOWER = [-0.13, 1.44, -0.02, 0.13, 1.64, 0.15];
export const BEARDS = {
  moustache: () => one(tache(0.052, 0.0085), [-0.07, 1.52, 0.03, 0.07, 1.585, 0.15], 0.0022),
  goatee: () => one((x, y, z) => Math.min(tache(0.044, 0.007)(x, y, z), beard(0.012, (a, b, c) => Math.max((len(a / 0.032, (b - 1.488) / 0.0235) - 1) * 0.026, 0.03 - c))(x, y, z)), [-0.07, 1.44, 0.0, 0.07, 1.585, 0.15], 0.0024),
  /** Edges as neat as if cut with a knife. */
  boxed: () => one((x, y, z) => Math.min(beard(0.0095, jawline)(x, y, z), tache(0.06, 0.0066)(x, y, z)), LOWER, 0.0026),
  full: () => one((x, y, z) => Math.min(beard(0.0165, jawline)(x, y, z), tache(0.066, 0.0095)(x, y, z)), LOWER, 0.0028),
};
const browOn = (thick, tall, lift = 0) => one((x, y, z) => { const X = Math.abs(x), t = clamp((X - 0.0135) / 0.052), mid = 1.679 + lift + 0.0056 * (1 - t) ** 1.5 + Math.sin(Math.min(1, t * 1.25) * 2.2) * 0.0078, h = 1.5 * tall * mix(1, 0.42, t ** 1.6) * (0.34 + 0.66 * step(0, 0.24, t)), a = Math.abs(y - mid) - h, b = Math.abs(X - 0.0395) - 0.026, q = Math.max(a, b), d = Math.min(skull(x, y, z), head(x, y, z)) + 0.0004 + 0.0003 * Math.sin((X * 1.2 + y * 0.8) * 420); return Math.max(d - 2.4 * thick * step(0.002, -0.004, q), q, -d - 0.012); }, [-0.1, 1.65, 0.0, 0.1, 1.73, 0.15], 0.0016);
export const BROWS = { natural: () => browOn(0.0024, 0.0046), thick: () => browOn(0.003, 0.0066), thin: () => browOn(0.002, 0.0031, 0.002), sculpted: () => browOn(0.0026, 0.0052, 0.003) };
/** Lashes along the edge of the upper lid, longer towards the outside. */
export const LASHES = { lashes: () => one((x, y, z) => { const X = Math.abs(x); let d = 1; const n = 16, R = EYE_R + LID, at = t => { const a = mix(-1.05, 1.3, t); return [EYE[0] + Math.sin(a) * R, EYE[1] + 0.0006, EYE[2] + Math.cos(a) * R]; }; for (let i = 0; i < n; ++i) { const a = at(i / n), b = at((i + 1) / n), r = mix(0.0009, 0.0021, i / n); d = Math.min(d, rod(X, y, z, ...a, ...b, r, r * 1.05)); } for (const [t, o, u, f] of [[0.66, 0.0032, 0.003, 0.0066], [0.82, 0.0062, 0.0036, 0.0046], [0.97, 0.0088, 0.004, 0.0012]]) { const e = at(t); d = join(d, rod(X, y, z, ...e, e[0] + o, e[1] + u, e[2] + f, 0.0016, 0.0006), 0.001); } return d; }, [-0.085, 1.63, 0.07, 0.085, 1.65, 0.13], 0.001, 3) };
void cut;
