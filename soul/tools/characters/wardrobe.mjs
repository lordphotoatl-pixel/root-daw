// More to wear, made to go on over each other: open jackets for on top of any top, more tops, skirts, trousers, sneakers, boots, jewellery and bags.
import { join, cut, meet, ball, egg, rod, box, ring, step, noise, clamp, len, mix } from './sdf.mjs';
import { form, skin, SPOTS } from './body.mjs';
import { rise, down, ARMY, LONG, NECK, TRUNK, SHOE, neckline, sleeve, armhole, most, hem, folds, cloth, band, hang, tee, tank, skirt, lower, straight, trousers, stripe, outline, slab, upper, laces, shoe, sneaker, SIX, pull } from './clothes.mjs';
import { p, hung, round8 } from './extras.mjs';
import { bunch } from './hair.mjs';
import { armAt, FINGERS } from '../../client/characters/rig.js';
export const pad = (a, b, r) => Math.hypot(Math.max(a, 0), Math.max(b, 0)) + Math.min(Math.max(a, b), 0) - r;
const isArm = (x, y) => { const [a, o] = armAt(x, y); return o > -0.1 && a > 0 ? a : -1; };

/** A jacket worn open. `out` is what makes each one itself; everything sits far enough out for a hoodie to go under it. */
export const open = ({ loose = 0.03, base = 0.033, at = 0.93, gap = 0.05, spread = 0.12, long = LONG - 0.012, more = () => 0, shape, crumple = 0.005, bare = false } = {}) => {
  const f = shape ?? hang(loose, at), out = (x, y, z) => { const a = isArm(x, y); return base + (a > 0 ? -step(0.38, 0.48, a) * 0.008 : 0) + more(x, y, z, a) + folds(x, y, z, crumple); };
  const front = (x, y, z) => z > 0.005 ? gap + Math.max(0, y - 1.2) * spread - Math.abs(x) : -1, arms = bare ? armhole(-0.012) : sleeve(long), line = rise(base), clip = most(hem(at), arms, (x, y, z) => y - line(x, z), (x, y, z) => front(x, y, z) + 0.004);
  return { f, out, front, clip, arms, at, line, edge: (wide, thick, tag, cell = 0.003) => ({ f: (x, y, z) => pad(Math.abs(f(x, y, z) - out(x, y, z)) - thick, Math.max(Math.abs(front(x, y, z) + wide * 0.7) - wide, at + 0.004 - y, y - 1.41, 0.01 - z), 0.001), box: [-0.16, at - 0.03, 0, 0.16, 1.44, 0.26], cell, tag }) };
};
/** A folded collar on an open jacket. */
export const collar = (j, tall, wide, tag) => ({ f: (x, y, z) => { const X = Math.abs(x), low = down(j.line, x, y, z), t = y - j.line(x, z) - 0.014, d = j.f(x, y, z), flap = step(-0.02, 0.06, z) * wide; return pad(Math.abs(d - j.out(x, y, z) - 0.004 - Math.max(0, low) * 0.1) - 0.0034, Math.max(t, low - tall - flap * step(0.11, 0.05, X), z > 0.02 ? j.front(x, y, z) - 0.006 : -1), 0.001); }, box: [-0.2, 1.28, -0.2, 0.2, 1.54, 0.2], cell: 0.0033, tag });
export const OUTER = [-0.62, 0.84, -0.24, 0.62, 1.54, 0.26];
export const buttons = (j, ys, x0, r = 0.0062, tag = 5) => { const at = ys.map(y => { let z = 0.28; const X = x0 + Math.max(0, y - 1.2) * 0.12; while (j.f(X, y, z) > j.out(X, y, z) + 0.002 && z > 0) z -= 0.001; return [X, y, z]; }); return { f: (x, y, z) => Math.min(...at.map(([a, b, c]) => egg(x, y, z, a, b, c, r, r, r * 0.5))), box: [0, ys.at(-1) - 0.03, 0, 0.16, ys[0] + 0.03, 0.27], cell: 0.0019, tag }; };
export const patch = (j, x0, y0, w, h, thick, tag, extra = 0) => ({ f: (x, y, z) => { const a = Math.abs(j.f(x, y, z) - j.out(x, y, z) - 0.0015) - thick, b = Math.max(Math.abs(Math.abs(x) - x0) - w, Math.abs(y - y0) - h - Math.max(0, y0 - y) * extra * Math.max(0, 1 - Math.abs(Math.abs(x) - x0) / w), 0.02 - z); return pad(a, b, 0.0014); }, box: [-0.2, y0 - h - 0.03, 0.01, 0.2, y0 + h + 0.02, 0.26], cell: 0.0033, tag });
export const OVERS = {
  denim() { const j = open({ at: 0.95, base: 0.032, gap: 0.05 }); return [{ ...cloth(j.f, j.out, j.clip), box: OUTER, cell: 0.005, tag: 0, rims: [{ clip: j.arms, wide: 0.034, thick: 0.004, off: -0.008 }, { clip: hem(0.95), wide: 0.036, thick: 0.0045, off: -0.01 }] }, collar(j, 0.034, 0.03, 0), j.edge(0.011, 0.0042, 0), patch(j, 0.108, 1.245, 0.026, 0.024, 0.0032, 0, 0.5), patch(j, 0.108, 1.281, 0.028, 0.0095, 0.0052, 0, 0.6), buttons(j, [1.36, 1.29, 1.22, 1.15, 1.08, 1.01], 0.058)]; },
  varsity() {
    const j = open({ at: 0.945, base: 0.034 }), cut_ = (x, y, z) => { const a = isArm(x, y); return a > 0 ? a - 0.012 : -0.02; }, one = cloth(j.f, j.out, most(j.clip, cut_)), two = cloth(j.f, j.out, most(j.clip, (x, y) => -cut_(x, y)));
    return [{ ...one, box: OUTER, cell: 0.005, tag: 0, rims: [{ clip: hem(0.945), wide: 0.046, thick: 0.0058, off: -0.014, tag: 1 }] }, { ...two, box: OUTER, cell: 0.005, tag: 4, rims: [{ clip: j.arms, wide: 0.04, thick: 0.0052, off: -0.012, tag: 1 }] },
      { f: (x, y, z) => pad(Math.abs(j.f(x, y, z) - 0.036) - 0.005, Math.max(y - j.line(x, z) - 0.02, down(j.line, x, y, z) - 0.014, j.front(x, y, z) - 0.004), 0.001), box: [-0.2, 1.31, -0.2, 0.2, 1.54, 0.19], cell: 0.0035, tag: 1 }, j.edge(0.008, 0.004, 0), buttons(j, [1.34, 1.26, 1.18, 1.1, 1.02], 0.056, 0.0072, 2)];
  },
  puffer() {
    const puff = v => (Math.sqrt(Math.sin(v * Math.PI / 0.066) ** 2 + 0.05) - 0.22) * 0.0185, j = open({ loose: 0.034, at: 0.955, base: 0.036, gap: 0.062, spread: 0.1, crumple: 0.0035, more: (x, y, z, a) => { const k = a > 0 ? step(0, 0.15, a) : 0; return puff(y + 0.012) * (1 - k) + puff(a) * k * step(0.49, 0.45, a); } });
    const high = (x, y, z) => { const e = 0.094 + (y - 1.42) * 0.12, d = Math.abs(ring(x, y, z, 0, y, -0.014, e, e + 0.004, 0.0001)) - 0.0135 - Math.pow(Math.abs(Math.sin((y - 1.4) * Math.PI / 0.034)), 0.6) * 0.004; return meet(meet(d, Math.abs(y - 1.437 + z * 0.22) - 0.034, 0.008), z > -0.02 ? 0.052 - Math.abs(x) : -0.05, 0.01) - 0.002; };
    return [{ ...cloth(j.f, j.out, j.clip), box: OUTER, cell: 0.005, tag: 0, rims: [{ clip: j.arms, wide: 0.02, thick: 0.005, off: -0.006, tag: 1 }, { clip: hem(0.955), wide: 0.02, thick: 0.006, off: -0.006, tag: 1 }] }, { f: high, box: [-0.16, 1.37, -0.17, 0.16, 1.51, 0.15], cell: 0.0032, tag: 0 }, j.edge(0.0036, 0.0055, 5, 0.0024)];
  },
  cardigan() { const j = open({ at: 0.88, base: 0.031, loose: 0.026, gap: 0.034, spread: 0.2, crumple: 0.0045 }); return [{ ...cloth(j.f, j.out, j.clip), box: OUTER, cell: 0.005, tag: 0, rims: [{ clip: j.arms, wide: 0.04, thick: 0.0046, off: -0.012, tag: 1 }, { clip: hem(0.88), wide: 0.04, thick: 0.005, off: -0.012, tag: 1 }] }, j.edge(0.012, 0.0048, 1), patch(j, 0.112, 1.01, 0.036, 0.04, 0.0034, 0), buttons(j, [1.24, 1.16, 1.08, 1.0, 0.93], 0.044, 0.0072, 3)]; },
  coat() {
    const s = skirt(0.42, 0.075, 1.06, 0.006), h = hang(0.026, 0.95), shape = (x, y, z) => join(h(x, y, z), s(x, y, z) - 0.004, 0.03), j = open({ at: 0.44, base: 0.033, gap: 0.052, spread: 0.12, shape }), tall = [-0.62, 0.4, -0.32, 0.62, 1.52, 0.33];
    return [{ ...cloth(j.f, j.out, j.clip), box: tall, cell: 0.0058, tag: 0, rims: [{ clip: j.arms, wide: 0.02, thick: 0.004 }, { clip: hem(0.44), wide: 0.014, thick: 0.003 }] }, collar(j, 0.04, 0.075, 1), { ...j.edge(0.009, 0.0042, 0), box: [-0.17, 0.41, 0, 0.17, 1.44, 0.33] }, patch(j, 0.115, 0.95, 0.036, 0.011, 0.0042, 0), buttons(j, [1.2, 1.1, 1.0], 0.064, 0.0085, 3)];
  },
  fur() { const j = open({ at: 1.0, base: 0.042, loose: 0.036, gap: 0.05, long: LONG - 0.03, crumple: 0.004, more: (x, y, z) => 0.0075 * noise(x * 46, y * 38, z * 46) + 0.0035 * noise(x * 100, y * 80, z * 100) }), fluffy = c => ({ ...c, f: (x, y, z) => c.f(x, y, z) - 0.007 - 0.004 * noise(x * 60, y * 60, z * 60) }); return [{ ...cloth(j.f, j.out, j.clip), box: [-0.63, 0.9, -0.25, 0.63, 1.53, 0.27], cell: 0.005, tag: 0, rims: [{ clip: j.arms, wide: 0.02, thick: 0.006 }, { clip: hem(1.0), wide: 0.02, thick: 0.006 }] }, fluffy(collar(j, 0.05, 0.05, 0)), fluffy({ ...j.edge(0.006, 0.004, 0), cell: 0.0036 })]; },
  leather() { const j = open({ at: 0.965, base: 0.031, loose: 0.024, crumple: 0.0042 }), zip = (x0, y0, x1, y1) => ({ f: (x, y, z) => { const X = Math.abs(x), t = clamp(((X - x0) * (x1 - x0) + (y - y0) * (y1 - y0)) / ((x1 - x0) ** 2 + (y1 - y0) ** 2)), q = Math.hypot(X - x0 - (x1 - x0) * t, y - y0 - (y1 - y0) * t) - 0.0034; return Math.max(Math.abs(j.f(x, y, z) - j.out(x, y, z) - 0.001) - 0.0024, q, 0.02 - z); }, box: [-0.2, 0.95, 0.01, 0.2, 1.35, 0.26], cell: 0.0024, tag: 5 }); return [{ ...cloth(j.f, j.out, j.clip), box: OUTER, cell: 0.005, tag: 0, rims: [{ clip: j.arms, wide: 0.016, thick: 0.004 }, { clip: hem(0.965), wide: 0.03, thick: 0.0045, off: -0.008 }] }, collar(j, 0.036, 0.06, 0), j.edge(0.0042, 0.0046, 5, 0.0028), zip(0.085, 1.265, 0.145, 1.29), zip(0.088, 1.035, 0.128, 1.09)]; },
  flannel() { const j = open({ at: 0.865, base: 0.029, loose: 0.028, gap: 0.042, crumple: 0.0055 }); return [{ ...cloth(j.f, j.out, j.clip), box: OUTER, cell: 0.005, tag: 0, rims: [{ clip: j.arms, wide: 0.03, thick: 0.0034 }, { clip: hem(0.865), wide: 0.012, thick: 0.0024 }] }, collar(j, 0.03, 0.028, 0), j.edge(0.011, 0.0036, 0), patch(j, 0.105, 1.255, 0.027, 0.03, 0.003, 0, 0.4), buttons(j, [1.33, 1.25, 1.17, 1.09, 1.01, 0.93], 0.05, 0.0054, 2)]; },
  vest() {
    const puff = v => (Math.sqrt(Math.sin(v * Math.PI / 0.066) ** 2 + 0.05) - 0.22) * 0.017, j = open({ loose: 0.032, at: 0.96, base: 0.034, gap: 0.058, crumple: 0.003, bare: true, more: (x, y) => puff(y + 0.012) }), high = (x, y, z) => { const e = 0.09 + (y - 1.42) * 0.12, d = Math.abs(ring(x, y, z, 0, y, -0.014, e, e + 0.004, 0.0001)) - 0.0125; return meet(meet(d, Math.abs(y - 1.435 + z * 0.22) - 0.03, 0.008), z > -0.02 ? 0.05 - Math.abs(x) : -0.05, 0.01) - 0.002; };
    return [{ ...cloth(j.f, j.out, j.clip), box: [-0.3, 0.9, -0.24, 0.3, 1.52, 0.26], cell: 0.005, tag: 0, rims: [{ clip: j.arms, wide: 0.016, thick: 0.005, tag: 1 }, { clip: hem(0.96), wide: 0.02, thick: 0.006, off: -0.006, tag: 1 }] }, { f: high, box: [-0.16, 1.37, -0.17, 0.16, 1.51, 0.15], cell: 0.0032, tag: 0 }, j.edge(0.0036, 0.0055, 5, 0.0024)];
  },
};

export const MORETOPS = {
  ribtank: () => tank({ low: 0.055, at: 0.905, loose: 0, base: 0.0042, wide: 0.016 }),
  croptank: () => tank({ low: 0.045, at: 1.105, loose: 0, base: 0.0044, wide: 0.014 }),
  halter: () => tank({ low: 0.012, at: 1.09, loose: 0, base: 0.0046, wide: 0.046 }),
  /** The shirt goes up the neck inside the collar, and the collar spreads at its foot, so however somebody is built or turns no skin shows between the two. */
  rollneck() {
    const t = tee(LONG, { base: 0.0052, loose: 0.004, sleeves: 0.003, low: -0.075 }), fold = (x, y, z) => { const v = y + z * 0.25, e = 0.0625 + step(1.428, 1.4, v) * 0.012 + step(1.455, 1.468, v) * 0.001; return pad(Math.abs(ring(x, y, z, 0, y, -0.012, e, e + 0.004, 0.0001)) - 0.0045, Math.max(v - 1.4658, 1.4062 + (z > 0 ? x * x * 5.5 : step(0, -0.05, z) * 0.017) - v), 0.0042); };
    return [{ ...t[0], rims: t[0].rims.slice(1) }, { f: fold, box: [-0.115, 1.36, -0.125, 0.115, 1.51, 0.105], cell: 0.0024, tag: 1 }];
  },
  sweater() { const t = tee(LONG - 0.008, { base: 0.017, loose: 0.02, sleeves: 0.014, at: 0.9 })[0], at = 0.9; return [{ ...t, box: [-0.6, 0.86, -0.21, 0.6, 1.5, 0.22], rims: [{ clip: neckline(0), wide: 0.024, thick: 0.0046, tag: 1 }, { clip: hem(at), wide: 0.042, thick: 0.0052, off: -0.012, tag: 1 }, { clip: sleeve(LONG - 0.008), wide: 0.038, thick: 0.0048, off: -0.01, tag: 1 }] }]; },
  cutoff: () => tank({ low: 0.006, at: 0.865, loose: 0.026, base: 0.0105, wide: -0.02 }),
};

const flared = (x, y, z) => meet(join(lower(x, y, z), Math.max(rod(Math.abs(x), y, z, 0.096, 0.5, 0.004, 0.11, -0.02, 0.008, 0.052, 0.106), 0 - y), 0.03), 0.026 - Math.abs(x) - Math.max(0, y - 0.76) * 1.2, 0.02);
const wrapSkirt = (at, flare, wave, cell = 0.0048) => ({ f: skirt(at, flare, 1.0, wave), clip: (x, y) => Math.max(y - 1.0, at - y), box: [-0.33, at - 0.03, -0.3, 0.33, 1.02, 0.3], cell, tag: 0, rims: [{ clip: hem(at), wide: 0.009, thick: 0.0018 }, { clip: (x, y) => y - 1.0, wide: 0.03, thick: 0.0034, off: 0.002, tag: 1 }] });
export const MOREBOTTOMS = {
  mini: () => [wrapSkirt(0.7, 0.07, 0.03, 0.0042)], denimskirt: () => [wrapSkirt(0.665, 0.016, 0)],
  slitskirt: () => { const s = wrapSkirt(0.25, 0.034, 0.002), slit = (x, y, z) => z > 0 ? 0.004 + Math.max(0, 0.7 - y) * 0.14 - Math.abs(x - 0.085) - Math.max(0, y - 0.7) * 9 : -1; return [{ ...s, clip: most(s.clip, slit), cell: 0.0046, rims: [...s.rims.slice(1), { clip: hem(0.25), wide: 0.009, thick: 0.0018 }] }]; },
  leather: () => trousers(lower, (x, y) => 0.0068 + step(0.3, 0.1, y) * 0.003, 0.06, { crumple: 0.0034 }),
  flares: () => trousers(flared, () => 0.0088, 0.004, { crumple: 0.003, hemTag: 1 }),
  bikers: () => trousers(lower, () => 0.004, 0.565, { crumple: 0.0004, cell: 0.005 }),
};

/** One line laid over the side of a sneaker, from the toe up to the heel. */
const wave = (out, at = 0.034, tag = 4) => ({ f: (x, y, z) => { const a = Math.abs(upper(x, y, z) - out) - 0.0036, X = Math.abs(Math.abs(x) - 0.108), t = clamp((z + 0.05) / 0.12), b = Math.max(0.022 - X, z - 0.075, -0.06 - z, Math.abs(y - at - 0.012 * Math.sin(t * 6.5)) - 0.0062 + t * 0.002); return Math.max(a, b) - 0.001; }, box: SHOE, cell: 0.0028, tag });
const TALL = [-0.2, -0.09, -0.13, 0.2, 0.47, 0.2];
/** The leather of a tall boot. */
const shaft = top => (x, y, z) => join(upper(x, y, z), Math.max(rod(Math.abs(x), y, z, 0.1, top + 0.03, -0.008, 0.103, 0.16, -0.014, 0.054, 0.037), 0.1 - y), 0.03);
export const EIGHT = [[0.092, 0.079, 0.017], [0.106, 0.062, 0.017], [0.122, 0.0515, 0.017], [0.14, 0.047, 0.017], [0.158, 0.0455, 0.017], [0.176, 0.0445, 0.017], [0.194, 0.044, 0.017], [0.212, 0.044, 0.017]];
export const MORESHOES = {
  runner() { const lace = SIX.map(([y, z, w]) => [y + 0.002, z + 0.003, w]); return [...shoe(0.1, 0.36, { r: 0.006, thick: 0.034, out: 0.0065, sole: 0.001, lace }), ...sneaker(0.1, lace, 0.0065).slice(0, 3), wave(0.0065), { f: (x, y, z) => Math.max(slab(0.0095, -0.026, -0.008, 0.005)(x, y, z), z + 0.02), box: SHOE, cell: 0.0034, tag: 4 }, { f: slab(0.0085, -0.036, -0.03, 0.002), box: SHOE, cell: 0.0034, tag: 3 }]; },
  skate() { const s = shoe(0.092, 0.3, { r: 0.004, thick: 0.024, out: 0.0045, lace: SIX }); return [...s, ...sneaker(0.092, SIX, 0.0045).slice(0, 2), { f: (x, y, z) => Math.max(Math.abs(upper(x, y, z) - 0.0045) - 0.0034, 0.078 - z + Math.abs(Math.abs(x) - 0.11) * 0.5, y - 0.055) - 0.0008, box: SHOE, cell: 0.003, tag: 4 }]; },
  retro() { const lace = [...SIX, [0.115, 0.034, 0.016], [0.132, 0.029, 0.015], [0.148, 0.0265, 0.015]], up = 0.0085, on = b => ({ f: (x, y, z) => Math.max(Math.abs(upper(x, y, z) - up) - 0.0044, b(Math.abs(x), y, z)) - 0.001, box: SHOE, cell: 0.003, tag: 4 }); return [...shoe(0.158, 0.1, { r: 0.004, thick: 0.03, lace, out: up }), ...sneaker(0.158, lace, up).slice(0, 2), on((X, y, z) => Math.max(0.12 - y, y - 0.152, z - 0.012)), on((X, y, z) => Math.max(y - 0.05 + (z - 0.03) * 0.2, z - 0.09 + Math.abs(X - 0.11) * 0.1, 0.03 - z)), on((X, y, z) => Math.max(z + 0.04, y - 0.075))]; },
  tall() { const f = shaft(0.4), up = (x, y) => 0.005 + step(0.05, 0.12, y) * 0.009, clip = (x, y) => y - 0.4; return [{ f: (x, y, z) => f(x, y, z) - up(x, y) - folds(x, y * 1.6, z, 0.004) * step(0.06, 0.12, y), clip, box: TALL, cell: 0.0042, tag: 0, rims: [{ clip, wide: 0.014, thick: 0.004, tag: 1 }] }, { f: slab(0.005, -0.024, 0.012, 0.005), box: SHOE, cell: 0.0034, tag: 3 }, { f: (x, y, z) => Math.max(slab(0.005, -0.046, -0.02, 0.004)(x, y, z), z + 0.022), box: SHOE, cell: 0.0034, tag: 3 }, { f: (x, y, z) => { const X = Math.abs(x); return Math.max(Math.abs(f(x, y, z) - 0.015) - 0.002, Math.abs(z + 0.012) - 0.0026, X - 0.1, 0.07 - y, y - 0.385); }, box: TALL, cell: 0.0026, tag: 5 }]; },
  combat() { return [...shoe(0.235, 0.02, { r: 0.0075, thick: 0.044, out: 0.0082, white: 3, sole: 0.002, lace: EIGHT }).map((q, i) => i === 2 ? { ...q, tag: 3 } : q), { f: slab(0.0125, 0.004, 0.0145, 0.004), box: SHOE, cell: 0.0034, tag: 1 }, { f: (x, y, z) => { const s = slab(0.0125, -0.044, -0.018, 0.003)(x, y, z); return Math.max(s, -s - 0.012, Math.abs(((z + 0.2) / 0.021) % 1 - 0.5) * 0.021 - 0.0066); }, box: SHOE, cell: 0.003, tag: 3 }, { f: (x, y, z) => { const X = Math.abs(x) - 0.106, q = EIGHT.map(([a, b, w]) => ball(Math.abs(X), y, z, w + 0.001, a - w * w * 7, b - w * w * 2.8 + 0.001, 0.0042)); return Math.min(...q); }, box: [-0.14, 0.05, 0.01, 0.14, 0.23, 0.1], cell: 0.0021, tag: 5 }]; },
  platform() { return [...shoe(0.19, 0.05, { r: 0.006, thick: 0.074, out: 0.0075, white: 2, lace: EIGHT.slice(0, 6) }), { f: slab(0.0115, -0.03, -0.016, 0.004), box: [-0.2, -0.09, -0.12, 0.2, 0.02, 0.2], cell: 0.0034, tag: 1 }, { f: slab(0.0085, -0.078, -0.066, 0.003), box: [-0.2, -0.09, -0.12, 0.2, 0.02, 0.2], cell: 0.0034, tag: 3 }].map(q => q.box === SHOE ? { ...q, box: [-0.19, -0.09, -0.12, 0.19, 0.27, 0.2] } : q); },
};

// Jewellery. Every chain hangs to its own depth, so that all of them can be worn together.
export const CHAINS = [-0.13, 1.1, -0.14, 0.13, 1.5, 0.22];
const fine = (low, r = 0.0026, links = 0.0056) => hung(low, r, links);
const charm = (low, make, tag = 5, r) => { const { f, end: [, y0, z0] } = fine(low, r), cz = z0 + 0.003; return [p(f, 0.0015, 5, CHAINS), p((x, y, z) => make(x, y - y0, z - cz), 0.0012, tag, [-0.04, y0 - 0.07, cz - 0.016, 0.04, y0 + 0.012, cz + 0.02])]; };
export const flat = (d, z, t, r = 0.0012) => pad(d, Math.abs(z) - t, r);
export const line2 = (x, y, ax, ay, bx, by, r) => { const dx = bx - ax, dy = by - ay, t = clamp(((x - ax) * dx + (y - ay) * dy) / (dx * dx + dy * dy)); return Math.hypot(x - ax - dx * t, y - ay - dy * t) - r; };
export const CHAIN = {
  choker: () => [p((x, y, z) => { const a = Math.atan2(x, z + 0.015), d = skin(x, y, z); return pad(Math.abs(Math.max(d, -0.02) - 0.0035) - 0.0016, Math.abs(y - 1.452 + (z + 0.015) * 0.3) - 0.0042 - 0.0008 * Math.sin(a * 44), 0.0008); }, 0.0018, 5, [-0.09, 1.41, -0.1, 0.09, 1.49, 0.08])],
  pearls: () => { const { path } = hung(1.352, 0.0046, 0.0096); return [p(round8(path, 0.0051), 0.0017, 2, CHAINS)]; },
  heart: () => charm(1.332, (x, y, z) => { const X = Math.abs(x), Y = y + 0.019; return flat(join(len(X - 0.0066, Y - 0.0045) - 0.0088, (X * 0.72 + Math.max(-Y, Y * 0.35) * 0.7 - 0.0112), 0.003), z, 0.0028, 0.0014); }),
  bolt: () => charm(1.264, (x, y, z) => flat(Math.min(line2(x, y, 0.006, -0.004, -0.0055, -0.024, 0.0036), line2(x, y, -0.0055, -0.024, 0.0068, -0.0225, 0.0034), line2(x, y, 0.0068, -0.0225, -0.005, -0.05, 0.003)), z, 0.0024)),
  rope: () => { const { path } = hung(1.246, 0.0062, 0.0048), rods = []; for (let s = 0; s < 2; ++s) for (let i = 1; i + 2 < path.length; ++i) { const q = k => { const c = path[k], a = k * 0.95 + s * Math.PI; return [c[0] + Math.cos(a) * 0.0026, c[1] + Math.sin(a) * 0.0026, c[2] + Math.sin(a) * 0.0018]; }; rods.push([...q(i), ...q(i + 1), 0.0036, 0.0036]); } return [p(bunch(rods, 0.0003), 0.0015, 5, CHAINS)]; },
  key: () => charm(1.205, (x, y, z) => flat(Math.min(Math.abs(len(x, y + 0.012) - 0.0085) - 0.0028, line2(x, y, 0, -0.022, 0, -0.056, 0.0026), line2(x, y, 0, -0.054, 0.009, -0.054, 0.0024), line2(x, y, 0, -0.045, 0.0068, -0.045, 0.0022)), z, 0.0022)),
  mic: () => charm(1.176, (x, y, z) => Math.min(egg(x, y, z, 0, -0.014, 0, 0.0112, 0.0122, 0.0112) + 0.0006 * Math.sin(x * 1100) * Math.sin(y * 1100), ring(x, y, z, 0, -0.0235, 0, 0.0082, 0.0082, 0.0022), rod(x, y, z, 0, -0.024, 0, 0, -0.06, 0, 0.0068, 0.0044)), 5, 0.0032),
};
// Piercings go into the places body.mjs names.
const HEADBOX = [-0.135, 1.5, -0.06, 0.135, 1.69, 0.15], around = (c, r) => [-Math.abs(c[0]) - r, c[1] - r, c[2] - r, Math.abs(c[0]) + r, c[1] + r, c[2] + r];
const hoop = (c, R, t, [nx, ny, nz]) => { const l = Math.hypot(nx, ny, nz); nx /= l; ny /= l; nz /= l; return (x, y, z, s = 1) => { const a = x * s - c[0], b = y - c[1], d = z - c[2], n = a * nx + b * ny + d * nz; return len(Math.sqrt(Math.max(0, a * a + b * b + d * d - n * n)) - R, n) - t; }; };
const leftOnly = f => (x, y, z) => f(x, y, z), pair = f => (x, y, z) => f(Math.abs(x), y, z), L = SPOTS.lobe;
export const PIERCED = {
  bighoops: () => { const c = [L[0] + 0.003, L[1] - 0.0275, L[2]]; return [p(pair(hoop(c, 0.0275, 0.0019, [1, 0, 0])), 0.0018, 5, around(c, 0.033))]; },
  drops: () => { const x0 = L[0] + 0.0035; return [p(pair((x, y, z) => join(Math.min(ball(x, y, z, x0, L[1], L[2], 0.0034), rod(x, y, z, x0, L[1], L[2], x0, L[1] - 0.026, L[2], 0.001)), egg(x, y, z, x0, L[1] - 0.034, L[2], 0.0048, 0.0086, 0.0048), 0.002)), 0.0013, 5, around([x0, L[1] - 0.022, L[2]], 0.028))]; },
  helix: () => { const a = SPOTS.rim(0), b = SPOTS.rim(1.5); return [p(pair((x, y, z) => Math.min(hoop([a[0] - 0.0035, a[1], a[2]], 0.0044, 0.0013, [0.25, 1, 0.1])(x, y, z), hoop([b[0] - 0.0035, b[1], b[2]], 0.0044, 0.0013, [0.25, 1, 0.1])(x, y, z))), 0.0012, 5, around(a, 0.03))]; },
  nosestud: () => { const c = SPOTS.wing; return [p(leftOnly((x, y, z) => ball(x, y, z, c[0] + 0.0006, c[1], c[2] + 0.0008, 0.0025)), 0.0008, 5, [c[0] - 0.006, c[1] - 0.006, c[2] - 0.006, c[0] + 0.006, c[1] + 0.006, c[2] + 0.006])]; },
  nosering: () => { const c = SPOTS.wing; return [p((x, y, z) => hoop([-c[0] + 0.0012, c[1] - 0.0052, c[2] + 0.0015], 0.0062, 0.00105, [-0.62, 0, -0.78])(x, y, z), 0.0008, 5, [-c[0] - 0.012, c[1] - 0.016, c[2] - 0.012, -c[0] + 0.014, c[1] + 0.008, c[2] + 0.014])]; },
  septum: () => { const c = SPOTS.septum; return [p((x, y, z) => { const b = y - c[1] + 0.0035, d = len(len(x, b) - 0.0066, z - c[2] - 0.002) - 0.0012; return Math.min(Math.max(d, b - 0.0035), ball(Math.abs(x), y, z, 0.0034, c[1] - 0.0095, c[2] + 0.002, 0.0021)); }, 0.0008, 5, [-0.012, c[1] - 0.016, c[2] - 0.008, 0.012, c[1] + 0.006, c[2] + 0.012])]; },
  browbar: () => { const c = SPOTS.brow; return [p((x, y, z) => Math.min(ball(x, y, z, c[0], c[1] + 0.0065, c[2], 0.0026), ball(x, y, z, c[0] + 0.0035, c[1] - 0.0075, c[2] + 0.001, 0.0026)), 0.0009, 5, [c[0] - 0.01, c[1] - 0.014, c[2] - 0.008, c[0] + 0.012, c[1] + 0.012, c[2] + 0.01])]; },
  lipring: () => { const c = SPOTS.lip; return [p((x, y, z) => hoop([-c[0], c[1] + 0.004, c[2] - 0.001], 0.0066, 0.0012, [0.96, 0, -0.28])(x, y, z), 0.0009, 5, [-c[0] - 0.012, c[1] - 0.008, c[2] - 0.012, -c[0] + 0.012, c[1] + 0.016, c[2] + 0.012])]; },
};
/** Rings on fingers, as sculpted: [finger, side, big stone]. */
export const RINGS = { rings: () => { const ONE = 0.5, all = [[0, 1, 0], [1, 1, 1], [3, 1, 0], [1, -1, 0], [2, -1, 1]].map(([i, s, big]) => { const [z0, from, , r] = FINGERS[i]; return (x, y, z) => { if (x * s < 0.5) return 0.05; const [a, o] = armAt(x, y), u = a - ONE - from - 0.021, v = z - z0 - 0.004 + 0.012, d = Math.max(Math.abs(skin(x, y, z) - 0.0012) - 0.0016, Math.abs(u) - 0.0026, Math.abs(v) - r * 1.35) - 0.0008; return big ? join(d, box(u, o, v, 0, r * 1.36 + 0.0028, 0, 0.0056, 0.0024, 0.0056, 0.001), 0.001) : d; }; }); return [p((x, y, z) => Math.min(...all.map(f => f(x, y, z))), 0.0013, 5, [-0.68, 0.86, -0.07, 0.68, 0.99, 0.05])]; } };
/** Carried or tied on. */
export const CARRIED = {
  belt: () => [p((x, y, z) => pad(Math.abs(form(x, y, z) - 0.014) - 0.0024, Math.abs(y - 0.982) - 0.0165, 0.001), 0.0034, 3, [-0.2, 0.94, -0.17, 0.2, 1.02, 0.18]), (() => { let z0 = 0.2; while (form(0, 0.982, z0) > 0.018) z0 -= 0.0005; return p((x, y, z) => { const e = Math.max(Math.abs(x) - 0.024, Math.abs(y - 0.982) - 0.019), d = Math.max(Math.abs(e + 0.003) - 0.0034, Math.abs(z - z0) - 0.0024); return Math.min(d, Math.max(Math.abs(x) - 0.0022, Math.abs(y - 0.982) - 0.016, Math.abs(z - z0 - 0.001) - 0.002)) - 0.0008; }, 0.0018, 5, [-0.04, 0.95, z0 - 0.015, 0.04, 1.01, z0 + 0.015]); })()],
  walletchain: () => { const loop = (sag, r) => { const out = []; for (let i = 0; i <= 44; ++i) { const t = i / 44, a = mix(0.55, 2.55, t), y = 0.955 - Math.sin(t * Math.PI) * sag; let R = 0.3; while (lower(-Math.sin(a) * R, y, Math.cos(a) * R) > 0.026 + r && R > 0.05) R -= 0.0008; out.push([-Math.sin(a) * R, y, Math.cos(a) * R]); } return out; }, rods = []; for (const [sag, r] of [[0.15, 0.0036], [0.225, 0.003]]) { const q = loop(sag, r); for (let i = 1; i < q.length; ++i) rods.push([...q[i - 1], ...q[i], r * (i % 2 ? 1.1 : 0.6), r * (i % 2 ? 0.6 : 1.1)]); } return [p(bunch(rods, 0.0005), 0.002, 5, [-0.3, 0.68, -0.2, 0.05, 0.98, 0.22])]; },
  crossbody: () => {
    const f = hang(0.012, 0.93), s = [0.24, -0.44], l = Math.hypot(...s), n = [-s[1] / l, s[0] / l], side = (x, y) => (x + 0.09) * n[0] + (y - 1.42) * n[1], strap = (x, y, z) => pad(Math.abs(f(x, y, z) - 0.016) - 0.0022, Math.max(Math.abs(side(x, y)) - 0.0125, 0.955 - y), 0.0008);
    const cx = 0.052, cy = 1.16, u = (x, y) => (x - cx) * s[0] / l + (y - cy) * s[1] / l, v = (x, y) => (x - cx) * n[0] + (y - cy) * n[1], bag = (w, h, a, b, r) => (x, y, z) => z < 0.02 ? 0.05 : pad(Math.abs(f(x, y, z) - (a + b) / 2) - (b - a) / 2 + r, Math.max(Math.abs(u(x, y)) - w + r, Math.abs(v(x, y)) - h + r), r), B = [-0.08, 1.02, 0.02, 0.19, 1.3, 0.2];
    return [p(strap, 0.0034, 3, [-0.24, 0.93, -0.2, 0.24, 1.48, 0.2]), p(bag(0.092, 0.05, 0.014, 0.05, 0.01), 0.0036, 4, B), p(bag(0.062, 0.03, 0.045, 0.06, 0.007), 0.0032, 4, B), p((x, y, z) => z < 0.02 ? 0.05 : Math.max(Math.abs(f(x, y, z) - 0.051) - 0.0022, Math.abs(v(x, y) - 0.036) - 0.0026, Math.abs(u(x, y)) - 0.07), 0.0022, 5, B)];
  },
  scarf: () => [p((x, y, z) => { let d = ring(x, y + (z + 0.02) * 0.35, z, 0, 1.436, -0.012, 0.086, 0.09, 0.026, 0.03); d = join(d, ring(x, y - (z + 0.02) * 0.1, z, 0, 1.418, -0.006, 0.096, 0.1, 0.02, 0.022), 0.008); return d + 0.004 * noise(x * 30, y * 40, z * 30); }, 0.004, 4, [-0.16, 1.34, -0.17, 0.16, 1.51, 0.17]), p((x, y, z) => { const a = Math.abs(form(x, y, z) - 0.036) - 0.0062, w = Math.abs(x - 0.052) - 0.036 - Math.max(0, 1.3 - y) * 0.03; return z < 0 ? 0.05 : pad(a, Math.max(w, 1.12 - y - (Math.sin(x * 900) > 0 ? 0.012 : 0), y - 1.42), 0.002); }, 0.004, 4, [-0.02, 1.08, 0, 0.14, 1.44, 0.22])],
};
void cut; void NECK; void TRUNK; void ARMY; void stripe; void outline; void laces; void straight; void pull; void HEADBOX;
