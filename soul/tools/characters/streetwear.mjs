// The clothing lines' own cuts: jackets, jerseys, denim, sneakers, boots, ski masks, beanies, iced chains, watches and rings. What is printed on them is client/characters/prints.js.
import { join, cut, meet, ball, egg, rod, box, ring, step, noise, clamp, len } from './sdf.mjs';
import { form, skin } from './body.mjs';
import { ARMY, LONG, SHOE, neckline, sleeve, armhole, most, hem, folds, cloth, hang, tee, lower, straight, trousers, outline, slab, upper, shoe, sneaker, laces, SIX, TOPS, down } from './clothes.mjs';
import { open, collar, buttons, patch, OUTER, pad, EIGHT, CHAINS, flat, line2 } from './wardrobe.mjs';
import { p, hung, round8, loop, WRIST, ARMBOX } from './extras.mjs';
import { HAIR, bunch } from './hair.mjs';
import { armAt, onHand, FINGERS, EYE } from '../../client/characters/rig.js';
import { unpack, SHEET } from '../../client/characters/prints.js';
const sheet = await unpack();
/** How far inside its edge a spot of an icon is, as a part of its height, for sculpting it. */
const icon = (i, layer) => (u, v) => {
  const n = SHEET.cell, x = (clamp(u + 0.5) * (n - 1)), y = (clamp(0.5 - v) * (n - 1)), x0 = Math.min(n - 2, Math.floor(x)), y0 = Math.min(n - 2, Math.floor(y)), a = x - x0, b = y - y0, at = (q, r) => sheet[(((Math.floor(i / 5) * n + r) * SHEET.w) + i % 5 * n + q) * 4 + layer];
  const s = (at(x0, y0) * (1 - a) + at(x0 + 1, y0) * a) * (1 - b) + (at(x0, y0 + 1) * (1 - a) + at(x0 + 1, y0 + 1) * a) * b;
  return (s / 255 - 0.5) * 2 * SHEET.deep / n - Math.max(0, Math.abs(u) - 0.5, Math.abs(v) - 0.5);
};
/** A flat strip of the cloth itself, in another colour. */
const strip = (f, out, on, box_, tag = 4, thick = 0.0036) => ({ f: (x, y, z) => Math.max(Math.abs(f(x, y, z) - out(x, y, z) - 0.0012) - thick, on(x, y, z)) - 0.0006, box: box_, cell: 0.004, tag });
const armOf = (x, y) => { const [a, o] = armAt(x, y); return o > -0.1 && a > 0 ? a : -1; };

export const STREETTOPS = {
  /** Buttons all the way down, short wide sleeves, piping in the second colour. */
  baseball() {
    const at = 0.858, long = 0.225, t = tee(long, { low: 0.03, at, loose: 0.034, base: 0.0145, sleeves: 0.024, trim: 4 })[0], f = hang(0.034, at), out = (x, y, z) => t.f && 0.0165 + step(1.25, 0.95, y) * 0.004 + folds(x, y, z, 0.0028);
    const dots = [1.33, 1.25, 1.17, 1.09, 1.01, 0.93].map(y => { let z = 0.25; while (t.f(0, y, z) > 0.0032 && z > 0) z -= 0.0008; return [y, z]; });
    return [{ ...t, box: [-0.46, at - 0.03, -0.21, 0.46, 1.5, 0.23], rims: [{ ...t.rims[0], wide: 0.011 }, t.rims[1], { ...t.rims[2], tag: 4 }] },
      strip(f, out, (x, y, z) => Math.max(Math.abs(Math.abs(x) - 0.0165) - 0.0024, at + 0.006 - y, y - 1.372, 0.02 - z), [-0.04, at - 0.02, 0.02, 0.04, 1.4, 0.23]),
      { f: (x, y, z) => Math.min(...dots.map(([a, b]) => egg(x, y, z, 0, a, b, 0.0058, 0.0058, 0.0028))), box: [-0.012, 0.9, 0.02, 0.012, 1.36, 0.23], cell: 0.0018, tag: 2 }];
  },
  /** Wide enough for pads: bands round the hem and the sleeves. */
  hockey() {
    const at = 0.838, long = LONG - 0.014, t = tee(long, { low: 0.012, at, loose: 0.04, base: 0.0175, sleeves: 0.02, trim: 4 })[0], b = [-0.6, 0.8, -0.23, 0.6, 1.5, 0.25];
    const on = (lo, hi, a0, a1) => (x, y, z) => { const a = armOf(x, y); return Math.max(Math.abs(t.f(x, y, z) - 0.0018) - 0.0044, a > 0.08 ? Math.max(a0 - a, a - a1) : Math.max(lo - y, y - hi), t.clip(x, y, z)) - 0.0006; };
    return [{ ...t, box: b, rims: [t.rims[0], t.rims[1], { ...t.rims[2], wide: 0.02, tag: 4 }] }, { f: on(0.885, 0.932, 0.31, 0.352), box: b, cell: 0.0046, tag: 4 }, { f: on(0.94, 0.95, 0.292, 0.302), box: b, cell: 0.004, tag: 2 }];
  },
  /** A rugby shirt: white collar, one wide band across. */
  rugby() {
    const own = TOPS.shirt(), t = own[0], b = [-0.58, 1.0, -0.2, 0.58, 1.46, 0.22], short = own[2].f;
    return [{ ...t, rims: [{ ...t.rims[0], tag: 1 }, { ...t.rims[1], wide: 0.03, thick: 0.0036, tag: 2 }] }, { ...own[1], tag: 2 }, { ...own[2], f: (x, y, z) => Math.max(short(x, y, z), 1.245 - y), tag: 2, box: [-0.03, 1.22, 0.02, 0.03, 1.41, 0.2] }, { ...own[3], f: (x, y, z) => Math.max(own[3].f(x, y, z), 1.25 - y), tag: 3 },
      { f: (x, y, z) => { const a = armOf(x, y); return Math.max(Math.abs(t.f(x, y, z) - 0.0018) - 0.0044, a > 0.08 ? Math.abs(a - 0.235) - 0.034 : Math.abs(y - 1.165) - 0.036, t.clip(x, y, z)) - 0.0006; }, box: b, cell: 0.0045, tag: 4 }];
  },
};
export const STREETBOTTOMS = {
  /** Cut-off denim, wide, past the knee. */
  jorts: () => { const f = straight(0.101, 0.113, 0.042); return trousers(f, () => 0.012, 0.43, { crumple: 0.0052, hemTag: 1, trim: [seat(f, 0.0155)] }); },
  /** Slim, and far too long: the extra piles up over the shoe. */
  stacked: () => { const f = straight(0.076, 0.056, 0.03); return trousers(f, (x, y, z) => 0.0085 + step(0.4, 0.1, y) * (0.0035 + 0.0062 * Math.sin(y * 128 + noise(x * 12, y * 6, z * 12) * 3.4)), 0.018, { crumple: 0.0036, hemTag: 1, trim: [seat(f, 0.012)] }); },
  /** Work trousers: doubled knees, a hammer loop, a rule pocket. */
  work: () => { const f = straight(0.094, 0.093, 0.032), on = (thick, q) => (x, y, z) => pad(Math.abs(f(x, y, z) - 0.0135) - thick, q(Math.abs(x), y, z), 0.0012); return trousers(f, () => 0.011, 0.01, { crumple: 0.0046, hemTag: 1, trim: [{ f: on(0.0034, (X, y, z) => Math.max(Math.abs(y - 0.5) - 0.185, 0.012 - z, Math.abs(X - 0.106) - 0.066)), tag: 0 }, { f: on(0.004, (X, y, z) => Math.max(Math.abs(y - 0.655) - 0.05, Math.abs(z + 0.018) - 0.034, 0.12 - X)), tag: 0 }, seat(f, 0.0148), { f: (x, y, z) => pad(Math.abs(f(x, y, z) - 0.021) - 0.0026, Math.max(Math.abs(y - 0.79 - z * 0.2) - 0.0085, Math.abs(z) - 0.05, 0.1 - x), 0.001), tag: 1 }] }); },
};
/** Two pockets behind. */
function seat(f, out) { return { f: (x, y, z) => { const X = Math.abs(x); return Math.max(Math.abs(f(x, y, z) - out) - 0.0032, Math.max(Math.abs(X - 0.078) - 0.037, Math.abs(y - 0.885) - 0.042 + Math.abs(X - 0.078) * 0.25, z + 0.03)) - 0.0008; }, tag: 1 }; }

const ribbed = (j, tall = 0.02, thick = 0.005) => ({ f: (x, y, z) => pad(Math.abs(j.f(x, y, z) - 0.036) - thick, Math.max(y - j.line(x, z) - tall, down(j.line, x, y, z) - 0.014, j.front(x, y, z) - 0.004), 0.001), box: [-0.2, 1.31, -0.2, 0.2, 1.54, 0.19], cell: 0.0035, tag: 1 });
export const STREETOVERS = {
  /** A hoodie that zips, left open, with the hood down. */
  ziphoodie() {
    const j = open({ at: 0.925, base: 0.031, loose: 0.026, gap: 0.036, spread: 0.17, crumple: 0.0052 }), hood = (x, y, z) => { let d = ring(x, y + (z + 0.02) * 0.5, z, 0, 1.44, -0.03, 0.088, 0.088, 0.021, 0.026); d = join(d, egg(x, y, z, 0, 1.4, -0.122, 0.1, 0.068, 0.046), 0.03); d = cut(d, egg(x, y, z, 0, 1.48, -0.085, 0.056, 0.055, 0.034), 0.02); return meet(d, j.front(x, y, z) - 0.004, 0.008) + folds(x, y, z, 0.004); };
    return [{ ...cloth(j.f, j.out, j.clip), box: OUTER, cell: 0.005, tag: 0, rims: [{ clip: j.arms, wide: 0.036, thick: 0.0046, off: -0.012, tag: 1 }, { clip: hem(0.925), wide: 0.044, thick: 0.005, off: -0.014, tag: 1 }] }, { f: hood, box: [-0.18, 1.26, -0.22, 0.18, 1.54, 0.15], cell: 0.0042, tag: 0 }, j.edge(0.0042, 0.0042, 5, 0.0026), patch(j, 0.1, 1.02, 0.042, 0.05, 0.0034, 0)];
  },
  /** Short and round, ribbed at the neck, wrists and waist, with a zip pocket on the arm. */
  bomber() {
    const j = open({ at: 0.965, base: 0.036, loose: 0.036, gap: 0.05, crumple: 0.0062, more: (x, y, z, a) => a > 0 ? 0.006 * step(0.02, 0.2, a) * step(0.47, 0.4, a) : 0.005 * step(0.98, 1.06, y) });
    return [{ ...cloth(j.f, j.out, j.clip), box: OUTER, cell: 0.005, tag: 0, rims: [{ clip: j.arms, wide: 0.044, thick: 0.0052, off: -0.013, tag: 1 }, { clip: hem(0.965), wide: 0.05, thick: 0.006, off: -0.016, tag: 1 }] }, ribbed(j, 0.016), j.edge(0.0046, 0.0048, 5, 0.0028),
      { f: (x, y, z) => { const [a, o] = armAt(x, y); return x < 0.1 || o < 0 ? 0.05 : Math.max(Math.abs(j.f(x, y, z) - j.out(x, y, z) - 0.001) - 0.0026, Math.abs(a - 0.15) - 0.036, Math.abs(z + 0.004 - (a - 0.15) * 0.4) - 0.0034); }, box: [0.15, 1.1, -0.1, 0.46, 1.46, 0.12], cell: 0.0024, tag: 5 }, { f: (x, y, z) => { const X = Math.abs(x), t = clamp(((X - 0.09) * 0.045 + (y - 1.03) * 0.075) / (0.045 ** 2 + 0.075 ** 2)), q = Math.hypot(X - 0.09 - 0.045 * t, y - 1.03 - 0.075 * t) - 0.0034; return Math.max(Math.abs(j.f(x, y, z) - j.out(x, y, z) - 0.001) - 0.0024, q, 0.02 - z); }, box: [-0.2, 0.98, 0.01, 0.2, 1.15, 0.28], cell: 0.0024, tag: 5 }];
  },
  /** Thin nylon with a pointed collar and snaps. */
  coach() { const j = open({ at: 0.905, base: 0.03, loose: 0.03, gap: 0.045, crumple: 0.0058 }); return [{ ...cloth(j.f, j.out, j.clip), box: OUTER, cell: 0.005, tag: 0, rims: [{ clip: j.arms, wide: 0.014, thick: 0.003 }, { clip: hem(0.905), wide: 0.014, thick: 0.003 }] }, collar(j, 0.032, 0.034, 0), j.edge(0.01, 0.0036, 0), buttons(j, [1.34, 1.25, 1.16, 1.07, 0.98], 0.053, 0.0066, 2), patch(j, 0.115, 1.03, 0.03, 0.0095, 0.0032, 0)]; },
  /** A vest that is all pockets. */
  utility() {
    const j = open({ at: 0.985, base: 0.032, loose: 0.03, gap: 0.034, crumple: 0.003, bare: true }), flap = (x0, y0, w) => patch(j, x0, y0, w, 0.0105, 0.0098, 1);
    return [{ ...cloth(j.f, j.out, j.clip), box: [-0.3, 0.93, -0.24, 0.3, 1.52, 0.26], cell: 0.005, tag: 0, rims: [{ clip: j.arms, wide: 0.014, thick: 0.004, tag: 1 }, { clip: hem(0.985), wide: 0.03, thick: 0.0046, off: -0.006, tag: 1 }] }, j.edge(0.0048, 0.0048, 5, 0.0028), patch(j, 0.098, 1.235, 0.032, 0.036, 0.0082, 0), flap(0.098, 1.272, 0.034), patch(j, 0.102, 1.085, 0.042, 0.05, 0.0098, 0), flap(0.102, 1.137, 0.044)];
  },
};

// Sneakers and boots.
const over_ = (up, on, tag = 4, thick = 0.0042) => ({ f: (x, y, z) => Math.max(Math.abs(upper(x, y, z) - up) - thick, on(Math.abs(x), y, z)) - 0.001, box: SHOE, cell: 0.003, tag });
const side = X => Math.abs(X - 0.109);
/** A tongue so full that it stands up over the laces. */
const fat = (y, z, r, tag = 0) => ({ f: (x, yy, zz) => { const X = Math.abs(x) - 0.106; return join(egg(X, yy, zz, 0, y, z, 0.029, r, 0.0165), egg(X, yy, zz, 0, y - 0.03, z + 0.016, 0.026, 0.024, 0.013), 0.012); }, box: [-0.15, 0.04, -0.03, 0.15, 0.24, 0.12], cell: 0.003, tag });
export const STREETSHOES = {
  /** Leather court shoes in two colours: toe, eyelets and heel cut out of the second. */
  court: () => { const up = 0.0075, lace = SIX.map(([y, z, w]) => [y + 0.004, z + 0.004, w + 0.001]); return [...shoe(0.106, 0.33, { r: 0.0065, thick: 0.036, out: up, lace }), ...sneaker(0.106, lace, up).slice(0, 2), over_(up, (X, y, z) => Math.max(z - 0.088 + side(X) * 0.2, 0.03 - z - side(X) * 0.6, y - 0.042 - Math.max(0, 0.075 - z) * 0.32)), over_(up, (X, y, z) => Math.max(z + 0.034 + (y - 0.04) * 0.3, y - 0.088, 0.012 - y)), over_(up, (X, y, z) => Math.max(0.0205 - side(X), side(X) - 0.036, y - 0.103, 0.058 - y, z - 0.07, -0.004 - z), 4, 0.0046), { f: slab(0.008, -0.036, -0.026, 0.003), box: SHOE, cell: 0.0034, tag: 4 }]; },
  /** Rubber over the toes with ribs in it. */
  shell: () => { const s = shoe(0.096, 0.34, { r: 0.0048, thick: 0.027, out: 0.0052, lace: SIX }); return [...s.slice(0, 3), ...sneaker(0.096, SIX, 0.0052).slice(0, 3), { f: (x, y, z) => { const X = Math.abs(x) - 0.113, a = Math.atan2(X, z - 0.072); return Math.max(upper(x, y, z) - 0.0078 - 0.0011 * Math.sin(a * 17), 0.078 + X * X * 6 - z, y - 0.052, -0.002 - y) - 0.0006; }, box: [-0.19, -0.01, 0.05, 0.19, 0.08, 0.2], cell: 0.0026, tag: 2 }, over_(0.0052, (X, y, z) => Math.max(0.024 - side(X), Math.abs(Math.abs(z - 0.036) - (0.082 - y) * 0.42) - 0.0044, y - 0.079, 0.016 - y), 4, 0.0036)]; },
  /** For playing in: a high padded ankle, a cage over the middle and a clear cushion in the heel. */
  hoop: () => { const lace = [...SIX, [0.116, 0.036, 0.016], [0.134, 0.031, 0.015], [0.15, 0.0285, 0.015]], up = 0.0092; return [...shoe(0.168, 0.16, { r: 0.0075, thick: 0.038, lace, out: up, sole: 0.001 }), ...sneaker(0.168, lace, up).slice(0, 2).map(o => ({ ...o, f: (x, y, z) => Math.max(o.f(x, y, z), z > 0.03 ? 0.024 - y : -1) })), over_(up, (X, y, z) => Math.max(0.02 - side(X), Math.abs(y - 0.043 - Math.abs((((z + 0.2) / 0.034) % 1) - 0.5) * 0.034) - 0.0055, z - 0.058, -0.062 - z), 4, 0.0046), over_(up, (X, y, z) => Math.max(z + 0.03 + (y - 0.05) * 0.1, Math.abs(y - 0.128) - 0.02)), { f: (x, y, z) => { const s = slab(0.0095, -0.03, -0.008, 0.005)(x, y, z); return Math.max(s, z + 0.012, Math.abs((((z + 0.2) / 0.0145) % 1) - 0.5) * 0.0145 - 0.0052); }, box: SHOE, cell: 0.0028, tag: 4 }]; },
  /** No laces: an elastic on either side of a plain tongue. */
  slipon: () => { const s = shoe(0.088, 0.24, { r: 0.0035, thick: 0.025, out: 0.005, lace: SIX }); return [s[0], s[1], over_(0.005, (X, y, z) => Math.max(Math.abs(side(X) - 0.0235) - 0.0056, Math.abs(z - 0.036) - 0.019, 0.05 - y, y - 0.083 - (z - 0.03) * 0.2), 3, 0.0034), { f: (x, y, z) => Math.max(slab(0.0042, -0.008, -0.0045, 0.001)(x, y, z)), box: SHOE, cell: 0.0028, tag: 4 }]; },
  /** Full tongue, thick laces, wide everywhere. */
  puffy: () => { const lace = SIX.map(([y, z, w]) => [y + 0.009, z + 0.013, w + 0.007]), up = 0.0118; const s = shoe(0.1, 0.3, { r: 0.0105, thick: 0.034, out: up, lace }); return [s[0], s[1], { f: laces(lace, 0.0052), box: SHOE, cell: 0.0026, tag: 2 }, fat(0.118, 0.052, 0.027), over_(up, (X, y, z) => Math.max(0.062 - z + side(X) * 0.45, y - 0.05, 0.024 - y), 4, 0.005), over_(up, (X, y, z) => Math.max(z + 0.03, y - 0.082), 4, 0.0055), over_(up, (X, y, z) => Math.max(0.024 - side(X), Math.abs(y - 0.036 - 0.012 * Math.sin((z + 0.05) * 52)) - 0.0088, z - 0.066, -0.05 - z), 4, 0.0052)]; },
  /** Moulded foam with holes and a strap behind. */
  clogs: () => { const body = (x, y, z) => upper(x, y, z) - 0.0085 - step(0.02, 0.09, z) * 0.003, line = (x, y, z) => Math.max(y - 0.052 - step(-0.01, 0.07, z) * 0.034, (0.035 - z) * 0.5 + (y - 0.03)), holes = [[0, 0.098], [0.017, 0.088], [-0.017, 0.088], [0.0085, 0.076], [-0.0085, 0.076], [0.026, 0.07], [-0.026, 0.07], [0, 0.112], [0.015, 0.104], [-0.015, 0.104]]; return [{ f: (x, y, z) => { let d = Math.max(Math.abs(body(x, y, z)) - 0.0045, line(x, y, z)); const X = Math.abs(x) - 0.112; for (const [u, v] of holes) if (y > 0.03) d = Math.max(d, 0.0048 - Math.hypot(X - u, z - v)); return d - 0.001; }, box: SHOE, cell: 0.0027, tag: 0 }, { f: slab(0.0095, -0.034, 0.01, 0.008, 0.01), box: SHOE, cell: 0.0036, tag: 0 }, { f: (x, y, z) => Math.max(Math.abs(upper(x, y, z) - 0.008) - 0.003, Math.abs(y - 0.064 - (z + 0.02) * 0.1) - 0.0085, z - 0.024) - 0.001, box: SHOE, cell: 0.003, tag: 1 }, { f: (x, y, z) => ball(Math.abs(Math.abs(x) - 0.107), y, z, 0.0465, 0.062, 0.016, 0.0088), box: [-0.18, 0.04, -0.01, 0.18, 0.09, 0.05], cell: 0.0024, tag: 4 }]; },
  /** The builder's boot: padded collar, thick laces, a lugged sole. */
  work: () => { const list = EIGHT.slice(0, 7), s = shoe(0.196, 0.05, { r: 0.0085, thick: 0.038, out: 0.0095, white: 2, lace: list }); return [s[0], s[1], { f: laces(list.map(([y, z, w]) => [y, z + 0.002, w + 0.002]), 0.0042), box: SHOE, cell: 0.0024, tag: 1 }, { f: (x, y, z) => { const q = (y - 0.182) / 0.0125; return pad(Math.abs(upper(x, y, z) - 0.026) - 0.0065 * Math.sqrt(Math.max(0, 1 - ((q % 1 + 1) % 1 * 2 - 1) ** 2 * 0.7)), Math.max(Math.abs(y - 0.186 - (z + 0.02) * 0.05) - 0.0245, z - 0.018), 0.002); }, box: SHOE, cell: 0.0032, tag: 3 }, over_(0.0095, (X, y, z) => Math.max(z + 0.03 + (y - 0.05) * 0.15, y - 0.095), 0, 0.0044), { f: (x, y, z) => { const q = slab(0.0125, -0.038, -0.014, 0.003)(x, y, z); return Math.max(q, -q - 0.012, Math.abs(((z + 0.2) / 0.023) % 1 - 0.5) * 0.023 - 0.007); }, box: SHOE, cell: 0.003, tag: 2 }, { f: (x, y, z) => { const X = Math.abs(x) - 0.106; return Math.min(...list.map(([a, b, w]) => ball(Math.abs(X), y, z, w + 0.004, a - w * w * 7, b - w * w * 2.8 + 0.002, 0.0044))); }, box: [-0.14, 0.05, 0.01, 0.14, 0.23, 0.1], cell: 0.0021, tag: 5 }]; },
  /** Quilted, for the snow. */
  puffboot: () => { const f = (x, y, z) => upper(x, y, z) - 0.0105 - step(0.05, 0.1, y) * 0.011 - 0.0105 * Math.sqrt(Math.abs(Math.sin((y - 0.012) * Math.PI / 0.047))) * step(0.02, 0.05, y), clip = (x, y) => y - 0.214; return [{ f, clip, box: [-0.2, -0.02, -0.14, 0.2, 0.25, 0.21], cell: 0.0038, tag: 0, rims: [{ clip, wide: 0.014, thick: 0.005, tag: 1 }] }, { f: slab(0.0125, -0.034, 0.018, 0.008), box: SHOE, cell: 0.0036, tag: 3 }, { f: (x, y, z) => Math.max(Math.abs(f(x, y, z) - 0.001) - 0.004, Math.abs(y - 0.106 - (0.04 - z) * 0.1) - 0.0075), box: SHOE, cell: 0.0032, tag: 4 }]; },
  /** Smooth leather with elastic at the ankle and loops to pull. */
  chelsea: () => { const s = shoe(0.168, 0.02, { r: 0.0045, thick: 0.03, out: 0.0068, white: 3, lace: SIX }); return [s[0], s[1], over_(0.0158, (X, y, z) => Math.max(0.02 - side(X), Math.abs(z + 0.012) - 0.007 - (y - 0.08) * 0.14, 0.085 - y, y - 0.163), 3, 0.0034), { f: (x, y, z) => { const X = Math.abs(x) - 0.103, a = len(y - 0.178, z + 0.062) - 0.013; return Math.max(Math.abs(a) - 0.0022, Math.abs(X) - 0.0085, 0.16 - y) - 0.0008; }, box: [-0.13, 0.14, -0.09, 0.13, 0.21, -0.03], cell: 0.0022, tag: 1 }, { f: (x, y, z) => Math.max(slab(0.0048, -0.036, -0.012, 0.003)(x, y, z), z + 0.03), box: SHOE, cell: 0.0034, tag: 3 }]; },
};

// Hats. A mask is knitted round the whole head, ears and all.
const HEADBOX = [-0.17, 1.42, -0.2, 0.17, 1.86, 0.19], RIM = z => 1.688 - (0.08 - z) * 0.17;
/** The head with its ears pressed flat, as they are under a mask. client/characters/build.js presses the real ones the same way. */
const knitted = (x, y, z) => meet(skin(x, y, z), Math.abs(x) - 0.105, 0.012), masked = (x, y, z) => knitted(x, y, z) - 0.0066, chin = (x, y, z) => 1.476 - (z + 0.02) * 0.2 - y;
// One opening for both eyes and none for the mouth. A pale mouth in a dark mask is the old racist cartoon that nobody here may look like.
const eyes = (x, y, z) => { if (z < 0.02) return -1; const a = Math.max(Math.abs(x) - 0.046, 0) / 0.034, b = (y - EYE[1] - 0.002) / 0.0375; return 1 - Math.hypot(a, b); }, scaled = (f, k) => (x, y, z) => f(x, y, z) * k, face = (x, y, z) => z < 0.01 ? -1 : 1 - Math.hypot(x / 0.084, (y - 1.606) / (y > 1.606 ? 0.1 : 0.084));
const mask = holes => [{ f: masked, clip: most(chin, ...holes), box: HEADBOX, cell: 0.0025, tag: 4, rims: [...holes.map(clip => ({ clip, wide: 0.0062, thick: 0.0026, tag: 4 })), { clip: chin, wide: 0.016, thick: 0.003, tag: 4 }] }];
export const STREETHATS = {
  ski: () => mask([scaled(eyes, 0.036)]),
  balaclava: () => mask([scaled(face, 0.084)]),
  pom: () => { const b = HAIR.beanie(); return [b[0], b[1], { f: (x, y, z) => { const r = len(x, y - 1.806, z + 0.016), k = noise(x * 150, y * 150, z * 150); return r - 0.032 - k * 0.0075; }, box: [-0.05, 1.75, -0.07, 0.05, 1.86, 0.04], cell: 0.0026, tag: 4 }, b[2]]; },
  /** Rolled high, over the ears. */
  fisher: () => { const b = HAIR.beanie(), up = 0.03, lift = f => (x, y, z) => { const k = 1 + up * 1.9; return f(x * k, y - up, (z + 0.012) * k - 0.012) / k; }; return [{ ...b[0], f: (x, y, z) => Math.max(b[0].f(x, y, z), RIM(z) + up - 0.012 - y) }, { ...b[1], f: lift(b[1].f) }, b[2]]; },
  /** Foam in front, mesh behind. */
  trucker: () => { const s = HAIR.snapback(), front = (x, y, z) => z - 0.004 + Math.abs(x) * 0.12; return [{ ...s[0], clip: most(s[0].clip, (x, y, z) => -front(x, y, z)) }, { ...s[0], clip: most(s[0].clip, front), tag: 3 }, { ...s[1], tag: 3 }, { ...s[2], tag: 3 }, s[3]]; },
};

// Jewellery. Tag 2 is stones.
const stones = (path, r) => round8(path, r), thin = (low, r, every) => { const { path } = hung(low, r, every); return path; };
export const STREETCHAINS = {
  tennis: () => { const path = thin(1.316, 0.0042, 0.0083); return [p(stones(path, 0.0043), 0.0015, 2, CHAINS), p(bunch(path.slice(1).map((b, i) => [...path[i], ...b, 0.0021, 0.0021]), 0.0002), 0.0016, 5, CHAINS)]; },
  icecuban: () => [p(hung(1.272, 0.0098, 0.0116, true).f, 0.0016, 2, CHAINS)],
  /** Three round links, then a long one. */
  figaro: () => { const path = thin(1.258, 0.0056, 0.0052), rods = []; for (let i = 0; i + 1 < path.length; ++i) { const k = i % 7; if (k < 3) rods.push([...path[i], ...path[i], 0.0043, 0.0043].map((v, j) => j === 3 ? v + 1e-5 : v)); else if (k === 3 && i + 3 < path.length) rods.push([...path[i], ...path[i + 3], 0.0046, 0.0046]); } rods.push(...path.slice(1).map((b, i) => [...path[i], ...b, 0.0019, 0.0019])); return [p(bunch(rods, 0.0003), 0.0015, 5, CHAINS)]; },
  /** Two plates that knock together. */
  dogtags: () => { const { f, end: [, y0, z0] } = hung(1.215, 0.0022, 0.0042), cz = z0 + 0.003, plate = (x, y, z, dx, a, dz) => { const c = Math.cos(a), s = Math.sin(a), X = (x - dx) * c - (y + 0.03) * s, Y = (x - dx) * s + (y + 0.03) * c, q = Math.max(Math.abs(X) - 0.0035, 0), v = Math.max(Math.abs(Y) - 0.0115, 0), d = Math.max(len(Math.max(Math.abs(X) - 0.004, 0), v) - 0.0098, 0.0021 - len(X, Y - 0.0165)); return flat(d + q * 0, z - dz, 0.0008 + 0.0011 * step(-0.0022, -0.0006, d) + 0.0007 * (Math.abs(((Y / 0.0052) % 1 + 1) % 1 - 0.5) < 0.17 && Math.abs(X) < 0.0078 && Y < 0.01 ? 1 : 0), 0.0005); }; return [p(f, 0.0014, 5, CHAINS), p((x, y, z) => Math.min(plate(x, y - y0, z - cz, 0.004, 0.14, 0.0032), plate(x, y - y0, z - cz, -0.004, -0.16, 0)), 0.0011, 5, [-0.035, y0 - 0.06, cz - 0.01, 0.035, y0 + 0.006, cz + 0.014])]; },
};
/** Each app's icon, cast and filled with enamel, on a chain of its own. Tag 5 is metal; 0, 1 and 2 are the icon's own colours. */
export const PENDANTS = Object.fromEntries(['root', 'kiln', 'echo', 'stomp', 'soul', 'wordsmith', 'hooligan', 'shenaniganz', 'loot', 'crowbar'].map((name, i) => [name, () => {
  const { f, end: [, y0, z0] } = hung(1.2, 0.0062, 0.0082, true), tall = 0.066, cy = y0 - tall * 0.5 - 0.006, cz = z0 + 0.005, [a, b, c] = [0, 1, 2].map(l => icon(i, l)), box_ = [-0.044, cy - 0.044, cz - 0.012, 0.044, y0 + 0.01, cz + 0.016];
  const at = g => (x, y) => -g(x / tall, (y - cy) / tall) * tall, A = at(a), B = at(b), C = at(c), rim = 0.0028, face_ = (d, from, to) => (x, y, z) => Math.max(d(x, y), Math.abs(z - cz - (from + to) / 2) - (to - from) / 2) - 0.0003;
  return [p(f, 0.0016, 5, CHAINS), { ...p((x, y, z) => { const d = A(x, y); return Math.min(Math.max(d - rim, Math.abs(z - cz) - 0.0032, Math.min(0.0004 + d, 0) + 0), Math.max(Math.abs(d - rim * 0.5) - rim * 0.5, Math.abs(z - cz) - 0.0054), ring(x, z - cz, y, 0, 0, y0 - 0.002, 0.0046, 0.0046, 0.0017)) - 0.0004; }, 0.0013, 5, box_) },
    p(face_(A, 0.0026, 0.0043), 0.0013, 0, box_), p(face_(B, 0.0038, 0.0053), 0.0011, 1, box_), ...(sheetHas(i, 2) ? [p(face_(C, 0.0048, 0.0062), 0.0011, 2, box_)] : [])];
}]));
function sheetHas(i, layer) { const g = icon(i, layer); for (let v = -0.45; v < 0.5; v += 0.02) for (let u = -0.45; u < 0.5; u += 0.02) if (g(u, v) > 0) return true; return false; }

/** Where the top of the wrist is, for whatever sits flat on it. */
const top_ = (() => { let o = 0.06; const [x, y, z] = onHand(WRIST - 0.5, -0.004, 0); for (; o > 0 && skin(x + 0.6947 * o, y + 0.7193 * o, z) > 0; o -= 0.0005); return armAt(x + 0.6947 * o, y + 0.7193 * o)[1]; })();
const onWrist = f => (x, y, z) => { if (x < 0.4) return 0.05; const [a, o] = armAt(x, y); return f(a - WRIST, z + 0.008, o - top_); }, sq = (u, v, w, h, r) => len(Math.max(Math.abs(u) - w + r, 0), Math.max(Math.abs(v) - h + r, 0)) + Math.min(Math.max(Math.abs(u) - w, Math.abs(v) - h) + r, 0) - r;
const hands_ = (n, m, l1, l2) => (u, v) => Math.min(...[[n, l1], [m, l2]].map(([g, l]) => { const x1 = Math.sin(g), y1 = Math.cos(g), t = Math.max(0, Math.min(l, u * x1 + v * y1)); return len(u - x1 * t, v - y1 * t) - 0.0009; }));
/** Links laid round a wrist: out of the skin by `out`, `n` of them. */
const round_ = (sideways, at, make) => (x, y, z) => { if (x * sideways < 0.4) return 0.05; const [a, o] = armAt(x, y), s = skin(x, y, z); return make(a - at, Math.atan2(o, z + 0.006) / (Math.PI * 2), s); };
export const STREETWRISTS = {
  icewatch: () => [p(loop(1, WRIST, 0.0098, 0.0036), 0.0019, 2, ARMBOX(1)), p(onWrist((u, v, o) => { const r = len(u, v); return Math.max(r - 0.0212, Math.abs(o - 0.0046) - 0.0066, 0.0148 - r > 0 && o > 0.009 ? 0.0148 - r : -1) - 0.0009; }), 0.0014, 2, ARMBOX(1)), p(onWrist((u, v, o) => Math.max(len(u, v) - 0.0152, Math.abs(o - 0.0094) - 0.0014)), 0.0016, 5, ARMBOX(1)), p(onWrist((u, v, o) => Math.max(hands_(0.9, -1.1, 0.0098, 0.0072)(u, v), Math.abs(o - 0.0112) - 0.0009)), 0.0009, 3, ARMBOX(1))],
  squarewatch: () => [p(loop(1, WRIST, 0.0088, 0.0026), 0.002, 3, ARMBOX(1)), p(onWrist((u, v, o) => pad(sq(u, v, 0.0168, 0.0138, 0.005), Math.abs(o - 0.0038) - 0.0056, 0.001)), 0.0015, 5, ARMBOX(1)), p(onWrist((u, v, o) => Math.max(sq(u, v, 0.0132, 0.0102, 0.003), Math.abs(o - 0.0102) - 0.0012)), 0.0014, 4, ARMBOX(1)), p(onWrist((u, v, o) => Math.max(hands_(0.4, -1.3, 0.0082, 0.006)(u, v), Math.abs(o - 0.0117) - 0.0009)), 0.0009, 3, ARMBOX(1))],
  /** Tough rubber with a grey screen. */
  digital: () => [p(loop(1, WRIST, 0.0105, 0.0042), 0.0021, 0, ARMBOX(1)), p(onWrist((u, v, o) => { const oct = Math.max(sq(u, v, 0.0215, 0.0205, 0.004), (Math.abs(u) + Math.abs(v)) * 0.7071 - 0.0232); return Math.min(pad(oct, Math.abs(o - 0.0048) - 0.0072, 0.0014), ...[[-1, -1], [1, -1], [-1, 1], [1, 1]].map(([a, b]) => len(u - a * 0.012, v - b * 0.0205, o - 0.005) - 0.0028)); }), 0.0015, 0, ARMBOX(1)), p(onWrist((u, v, o) => Math.max(sq(u, v, 0.0142, 0.012, 0.002), Math.abs(o - 0.0128) - 0.0011)), 0.0015, 1, ARMBOX(1)), p(onWrist((u, v, o) => { const seg = (cu, cv, on) => { const h = 0.0026, t = 0.0007, all = [[0, 2 * h, h, 0], [0, 0, h, 0], [0, -2 * h, h, 0], [-h, h, 0, h], [h, h, 0, h], [-h, -h, 0, h], [h, -h, 0, h]]; return Math.min(...on.map(k => { const [a, b, w, q] = all[k]; return Math.max(Math.abs(v * -1 - cv - a) - Math.max(w * 0.8, t), Math.abs(u * -1 - cu - b) - Math.max(q * 0.8, t)); })); }; return Math.max(Math.min(seg(0, -0.0062, [4, 6]), seg(0, -0.0002, [0, 1, 2, 4, 5]), seg(0, 0.007, [0, 1, 2, 3, 6])), Math.abs(o - 0.014) - 0.0007); }), 0.0007, 3, [0.485, 1.0, -0.03, 0.56, 1.08, 0.014])],
  cubanwrist: () => [p(round_(-1, WRIST - 0.001, (u, t, s) => { const n = 13, k = ((t * n) % 1 + 1) % 1 - 0.5, w = k * 0.0125, X = u * 0.8 + w * 0.55, Y = w * 0.9 - u * 0.35; return Math.max(len(Math.abs(len(X / 0.0068, Y / 0.0054) - 1) * 0.0054, s - 0.0046) - 0.0032, Math.abs(u) - 0.0098); }), 0.0014, 5, ARMBOX(-1))],
  tennis: () => [p(round_(1, WRIST + 0.0165, (u, t, s) => { const k = ((t * 26) % 1 + 1) % 1 - 0.5; return len(u, k * 0.0062, s - 0.0044) - 0.0031; }), 0.0012, 2, ARMBOX(1)), p(round_(1, WRIST + 0.0165, (u, t, s) => len(u, s - 0.0026) - 0.0018), 0.0016, 5, ARMBOX(1))],
  beads: () => [p(round_(-1, WRIST + 0.0075, (u, t, s) => { const k = ((t * 18) % 1 + 1) % 1 - 0.5; return len(u, k * 0.009, s - 0.0044) - 0.0043; }), 0.0016, 3, ARMBOX(-1)), p(round_(-1, WRIST - 0.0025, (u, t, s) => { const k = ((t * 18) % 1 + 1) % 1 - 0.5; return len(u, k * 0.009, s - 0.0048) - 0.0043; }), 0.0016, 4, ARMBOX(-1))],
  signet: () => [p(finger(3, -1, (u, v, o, r, s) => join(Math.max(Math.abs(s - 0.0014) - 0.0018, Math.abs(u) - 0.0031, Math.abs(v) - r * 1.35) - 0.0008, Math.max(len(u, v) - 0.0072, Math.abs(o - r * 1.32 - 0.0028) - 0.0019) - 0.0008, 0.0022)), 0.0011, 5, HANDBOX), p(finger(3, -1, (u, v, o, r) => Math.max(len(u, v) - 0.0053, Math.abs(o - r * 1.32 - 0.0052) - 0.0007)), 0.0011, 3, HANDBOX)],
  icerings: () => [p(both_(finger(2, 1, icy), finger(0, -1, icy)), 0.0011, 2, HANDBOX)],
};
function icy(u, v, o, r, s) { return join(Math.max(Math.abs(s - 0.0018) - 0.0022, Math.abs(u) - 0.0042, Math.abs(v) - r * 1.35) - 0.0008, box(u, o, v, 0, r * 1.36 + 0.003, 0, 0.0068, 0.0028, 0.0072, 0.0014), 0.001); }
function both_(a, b) { return (x, y, z) => Math.min(a(x, y, z), b(x, y, z)); }
function finger(i, s, make) { const [z0, from, , r] = FINGERS[i]; return (x, y, z) => { if (x * s < 0.5) return 0.05; const [a, o] = armAt(x, y); return make(a - 0.5 - from - 0.021, z - z0 + 0.008, o, r, skin(x, y, z)); }; }
var HANDBOX = [-0.68, 0.86, -0.07, 0.68, 0.99, 0.05];
void ARMY; void neckline; void sleeve; void armhole; void lower; void outline; void rod; void line2;
