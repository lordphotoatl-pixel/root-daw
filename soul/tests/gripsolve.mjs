// Finds how a hand closes round each thing in the party games, at four sizes of hand, and writes client/world/grips.js. node tests/gripsolve.mjs [name ...]
import { writeFileSync, existsSync } from 'node:fs'; import { spawn } from 'node:child_process'; import { lab, touch, bent, BODIES } from './handlab.mjs'; import { SHAPES, WANTS } from './gripshapes.mjs';
const one = process.argv[2] === '--one', only = process.argv.slice(one ? 3 : 2), file = new URL('../client/world/grips.js', import.meta.url), old = existsSync(file) ? (await import(file)).GRIPS : {}, SIZES = ['small', 'woman', 'man', 'big'];
let seed = 7; const random = () => (seed = seed * 16807 % 2147483647) / 2147483647, normal = () => (random() + random() + random() - 1.5) * 1.4;
export const split = (p, w) => ({ index: [p[0], p[1]], grip: [p[2], p[3]], thumb: [p[4], p[5], p[6], p[7]], more: p.slice(8), w });
function cost(l, w, p) {
  let c = 0; const q = split(p); for (const [a, lo, hi] of [[p[0], 0, 1.55], [p[1], 0, 1.35], [p[2], 0, 1.55], [p[3], 0, 1.35], [p[7], -0.3, 1.1]]) c += 900 * (Math.max(0, lo - a) ** 2 + Math.max(0, a - hi) ** 2);
  const t = Math.hypot(p[4], p[5], p[6]); c += 60 * (t - 1) ** 2 + 200 * Math.max(0, 0.15 - p[4] / t) ** 2; p.forEach((v, i) => c += (w.keep?.[i] ?? 0.6) * ((v - w.start[i]) / (i < 8 ? 0.35 : 0.012)) ** 2);
  const { near, sum } = touch(l, q, SHAPES[w.shape](q.more, l.size), w.deep ?? 2); c += sum * 0.12; for (const [part, [lo, hi, much = 1]] of Object.entries(w.near)) c += much * 1.4 * (Math.max(0, near[part] - hi) ** 2 + Math.max(0, lo - near[part]) ** 2); return c + (w.extra?.(q, l) ?? 0);
}
const GRIPS = { ...old };
// Each on its own processor.
if (!one) await Promise.all(Object.keys(WANTS).filter(n => !only.length || only.includes(n)).map(name => new Promise(done => { let said = ''; const p = spawn(process.execPath, [process.argv[1], '--one', name], { stdio: ['ignore', 'pipe', 'inherit'] }); p.stdout.on('data', d => said += d); p.on('close', () => { const at = said.lastIndexOf('JSON'); console.log(said.slice(0, at)); GRIPS[name] = JSON.parse(said.slice(at + 4)); done(); }); })));
else for (const [name, w] of Object.entries(WANTS)) {
  if (!only.includes(name)) continue; GRIPS[name] = []; let from = w.start;
  for (const body of SIZES) {
    const full = lab(body, 0), l = { ...full, verts: full.verts.filter((_, i) => i % 3 === 0) }; let best = null, least = Infinity;
    for (let go = 0; go < 3; ++go) { let p = go ? from.map((v, i) => v + normal() * (i < 8 ? 0.25 : 0.006)) : [...from], c = cost(l, w, p), step = 1; for (let n = 0; n < 1500; ++n) { const q = p.map((v, i) => random() < 0.3 ? v + normal() * step * (i < 8 ? 0.16 : 0.005) : v), d = cost(l, w, q); if (d < c) { p = q; c = d; step = Math.min(1.6, step * 1.25); } else step = Math.max(0.02, step * 0.985); } if (c < least) { least = c; best = p; } }
    from = best; const q = split(best), t = Math.hypot(...q.thumb.slice(0, 3)); for (let i = 0; i < 3; ++i) q.thumb[i] /= t; const r = touch(full, q, SHAPES[w.shape](q.more, full.size), 2), f = (v, d = 3) => Math.round(v * 10 ** d) / 10 ** d;
    GRIPS[name].push({ size: f(full.size), index: q.index.map(v => f(v)), grip: q.grip.map(v => f(v)), thumb: q.thumb.map(v => f(v)), more: q.more.map(v => f(v, 4)) }); console.log(name.padEnd(7), body.padEnd(6), 'cost', least.toFixed(1).padStart(6), Object.entries(r.near).map(([k, v]) => `${k} ${v.toFixed(1)}`).join(' '), '| bends', q.index.concat(q.grip).map(v => v.toFixed(2)).join(' '), 'thumb', q.thumb.map(v => v.toFixed(2)).join(' '), 'more', q.more.map(v => v.toFixed(3)).join(' '));
  }
}
if (one) console.log('JSON' + JSON.stringify(GRIPS[only[0]])); else writeFileSync(file, `// How a hand closes round the things in the party games, for four sizes of hand from small to big. Found by tests/gripsolve.mjs from the real
// skin of real bodies, so fingers touch and don't sink in; tests/party.grips.test.mjs checks it on every body. index, grip, thumb are as in hands.js;\n// more says where the thing is in the hand, as tests/gripshapes.mjs and holding.js have it.\nexport const GRIPS = {\n${Object.entries(GRIPS).map(([n, list]) => `  ${n}: [\n${list.map(o => `    ${JSON.stringify(o).replace(/"/g, '').replace(/([:,])/g, '$1 ')},`).join('\n')}\n  ],`).join('\n')}\n};\n`);
