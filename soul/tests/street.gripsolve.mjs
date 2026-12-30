// Finds how a hand closes round a can, a cup, a pill bottle and a paper being rolled, at four sizes of hand, and writes client/street/grips.js. node tests/street.gripsolve.mjs
// The same search as tests/gripsolve.mjs, for the things of the back alley. more is where the middle of the thing is in the hand: along the fingers, towards the thumb, out of the palm.
import { writeFileSync } from 'node:fs'; import { pathToFileURL } from 'node:url'; import { lab, touch, rod } from './handlab.mjs';
export const ROUND = { can: 0.036, cup: 0.041, vial: 0.0315, roll: 0.006 };
const round = r => ([a, t, n]) => rod([a, 0, n], [0, 1, 0], r);
export const SHAPES = { can: round(ROUND.can), cup: round(ROUND.cup), vial: round(ROUND.vial),
  // It lies along the first finger, under the thumb, and stays clear of the palm behind.
  roll: ([a, t, n]) => { const line = rod([a, t, n], [1, -0.12, 0], ROUND.roll); return (x, y, z) => x > a - 0.03 ? line(x, y, z) : Math.hypot(Math.max(0, line(x, y, z)), a - 0.03 - x); } };
const ON = [-1.8, 0.6], ALL = { hand: ON, indexTip: ON, gripTip: ON, thumbTip: ON };
export const WANTS = {
  can: { start: [0.6, 0.85, 0.6, 0.85, 0.8, 0.5, 0.2, 0.4, 0.07, 0, 0.064], near: ALL }, cup: { start: [0.6, 0.85, 0.6, 0.85, 0.8, 0.5, 0.2, 0.4, 0.07, 0, 0.068], near: ALL },
  vial: { start: [0.6, 0.85, 0.6, 0.85, 0.8, 0.5, 0.2, 0.4, 0.07, 0, 0.06], near: ALL }, roll: { start: [0.7, 0.55, 0.9, 0.8, 0.8, 0.3, 0.5, 0.2, 0.135, 0.02, 0.05], near: { indexTip: [-0.9, 0.4, 3], thumbTip: [-0.9, 0.4, 3], hand: [6, 90] } } };
if (import.meta.url === pathToFileURL(process.argv[1]).href) {
  let seed = 7; const random = () => (seed = seed * 16807 % 2147483647) / 2147483647, normal = () => (random() + random() + random() - 1.5) * 1.4, split = p => ({ index: [p[0], p[1]], grip: [p[2], p[3]], thumb: p.slice(4, 8), more: p.slice(8) }), GRIPS = {};
  const cost = (l, w, name, p) => { let c = 0; const q = split(p); for (const [a, lo, hi] of [[p[0], 0, 1.55], [p[1], 0, 1.35], [p[2], 0, 1.55], [p[3], 0, 1.35], [p[7], -0.3, 1.1]]) c += 900 * (Math.max(0, lo - a) ** 2 + Math.max(0, a - hi) ** 2);
    const t = Math.hypot(p[4], p[5], p[6]); c += 60 * (t - 1) ** 2 + 200 * Math.max(0, 0.1 - p[4] / t) ** 2 + (name === 'roll' ? 0 : 60 * ((p[0] - p[2]) ** 2 + (p[1] - p[3]) ** 2) + 40 * Math.max(0, p[5] / t - 0.55) ** 2); p.forEach((v, i) => c += 0.6 * ((v - w.start[i]) / (i < 8 ? 0.35 : 0.014)) ** 2);
    const { near, sum } = touch(l, q, SHAPES[name](q.more), 1.5); c += sum * 0.12; for (const [part, [lo, hi, much = 1]] of Object.entries(w.near)) c += much * 1.4 * (Math.max(0, near[part] - hi) ** 2 + Math.max(0, lo - near[part]) ** 2); return c; };
  for (const [name, w] of Object.entries(WANTS)) { GRIPS[name] = []; let from = w.start;
    for (const body of ['small', 'woman', 'man', 'big']) { const full = lab(body, 0), l = { ...full, verts: full.verts.filter((_, i) => i % 3 === 0) }; let best, least = Infinity;
      for (let go = 0; go < 3; ++go) { let p = go ? from.map((v, i) => v + normal() * (i < 8 ? 0.25 : 0.006)) : [...from], c = cost(l, w, name, p), step = 1; for (let n = 0; n < 1300; ++n) { const q = p.map((v, i) => random() < 0.3 ? v + normal() * step * (i < 8 ? 0.16 : 0.005) : v), d = cost(l, w, name, q); if (d < c) { p = q; c = d; step = Math.min(1.6, step * 1.25); } else step = Math.max(0.02, step * 0.985); } if (c < least) { least = c; best = p; } }
      from = best; const q = split(best), t = Math.hypot(...q.thumb.slice(0, 3)), f = (v, d = 3) => Math.round(v * 10 ** d) / 10 ** d; for (let i = 0; i < 3; ++i) q.thumb[i] /= t; const r = touch(full, q, SHAPES[name](q.more)); GRIPS[name].push({ size: f(full.size), index: q.index.map(v => f(v)), grip: q.grip.map(v => f(v)), thumb: q.thumb.map(v => f(v)), more: q.more.map(v => f(v, 4)) }); console.log(name, body, least.toFixed(1), Object.entries(r.near).map(([k, v]) => `${k} ${v.toFixed(1)}`).join(' '), JSON.stringify(GRIPS[name].at(-1))); } }
  writeFileSync(new URL('../client/street/grips.js', import.meta.url), `// How a hand closes round a can, a cup, a pill bottle and a paper being rolled, for four sizes of hand. Found by tests/street.gripsolve.mjs.\nexport const HOLDS = {\n${Object.entries(GRIPS).map(([n, list]) => `  ${n}: [\n${list.map(o => `    ${JSON.stringify(o).replace(/"/g, '').replace(/([:,])/g, '$1 ')},`).join('\n')}\n  ],`).join('\n')}\n};\n`); process.exit();
}
