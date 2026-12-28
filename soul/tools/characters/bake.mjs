// Sculpts every part in three levels of detail and writes client/characters/shapes.js.
// node tools/characters/bake.mjs [part ...]   Only the named parts are made again; the rest is kept from last time.
import { Worker, isMainThread, parentPort } from 'node:worker_threads';
import { availableParallelism } from 'node:os';
import { mkdirSync, readFileSync, writeFileSync, existsSync } from 'node:fs';
import path from 'node:path';
import { deflateRawSync } from 'node:zlib';
import { fileURLToPath } from 'node:url';
import { surface, only, reduce, gradient, settle, snip, rim } from './mesh.mjs';
import { skin, form, skull, NECKLINE } from './body.mjs';
import { TOPS, BOTTOMS, SHOES } from './clothes.mjs';
import { HAIR, BEARDS, BROWS, LASHES } from './hair.mjs';
import { EXTRAS, teeth, tongue } from './extras.mjs';
import { OVERS, MORETOPS, MOREBOTTOMS, MORESHOES, CHAIN, PIERCED, RINGS, CARRIED } from './wardrobe.mjs';
import { STREETTOPS, STREETBOTTOMS, STREETOVERS, STREETSHOES, STREETHATS, STREETCHAINS, STREETWRISTS, PENDANTS } from './streetwear.mjs';
import { BONE, REST, seam } from '../../client/characters/rig.js';
const here = path.dirname(fileURLToPath(import.meta.url)), cache = path.join(here, '..', '..', 'node_modules', '.characters'), target = path.join(here, '..', '..', 'client', 'characters', 'shapes.js');
const wrist = REST[BONE.handL], onHands = (x, y) => (Math.abs(x) - wrist[0]) * 0.72 - (y - wrist[1]) * 0.69;
/** name: [pieces, triangles near, mid, far, where to keep more detail] */
const PARTS = {
  head: [() => [{ f: skin, box: [-0.168, 1.405, -0.14, 0.168, 1.79, 0.15], cell: 0.0017, tag: 0, keep: (x, y) => y > NECKLINE - 0.003 }], 12500, 3400, 900, (x, y, z) => { const X = Math.abs(x); return z > 0 && X < 0.1 && Math.abs(y - seam(X)) < 0.022 ? 4 : z > 0.09 && Math.hypot(x, y - 1.584) < 0.034 ? 3 : X > 0.1 ? 1.7 : 1; }],
  body: [() => [{ f: skin, box: [-0.56, -0.01, -0.16, 0.56, 1.47, 0.18], cell: 0.0055, tag: 0, keep: (x, y) => y < NECKLINE + 0.011 && (onHands(x, y) < 0.001 || Math.abs(x) < 0.4) }], 7600, 2700, 800, (x, y) => y > 1.395 ? 5 : 1],
  hands: [() => [{ f: skin, box: [-0.72, 0.84, -0.08, 0.72, 1.06, 0.1], cell: 0.0024, tag: 0, keep: (x, y) => onHands(x, y) > -0.003 && Math.abs(x) > 0.4 }], 5200, 1700, 420],
  mouth: [() => [{ f: teeth, box: [-0.05, 1.525, 0.05, 0.05, 1.555, 0.12], cell: 0.0014, tag: 2 }, { f: tongue, box: [-0.05, 1.5, 0.0, 0.05, 1.545, 0.11], cell: 0.0022, tag: 6 }], 1100, 400, 0],
  ...group('top', { ...TOPS, ...MORETOPS, ...STREETTOPS }, 6500, 2300, 650), ...group('bottom', { ...BOTTOMS, ...MOREBOTTOMS, ...STREETBOTTOMS }, 4800, 1700, 480), ...group('shoes', { ...SHOES, ...MORESHOES, ...STREETSHOES }, 7000, 1700, 340), ...group('over', { ...OVERS, ...STREETOVERS }, 7500, 2500, 700), ...group('hair', { ...HAIR, ...STREETHATS }, 8000, 2600, 700), ...group('beard', BEARDS, 1800, 600, 160), ...group('brows', BROWS, 1100, 300, 60), ...group('lashes', LASHES, 900, 0, 0), ...group('extra', EXTRAS, 1900, 600, 140), ...group('chain', { ...CHAIN, ...STREETCHAINS }, 2600, 500, 110), ...group('pierced', PIERCED, 420, 110, 0), ...group('carried', CARRIED, 2200, 600, 160), 'extra.rings': [RINGS.rings, 2600, 500, 0], ...group('wrist', STREETWRISTS, 2600, 500, 0), ...group('pendant', PENDANTS, 5600, 1100, 200),
};
// Things with more to them than others of their kind.
for (const [n, near, mid] of [['extra.cuban', 5200, 700], ['extra.layers', 8600, 1300], ['extra.medallion', 3600, 700], ['extra.watch', 3200, 600], ['top.puffer', 11000, 3000], ['top.rollneck', 8500, 3000], ['top.track', 8000, 2500], ['top.jacket', 8000, 2500], ['shoes.boots', 4400, 1300], ['shoes.slides', 3000, 900], ['over.puffer', 10000, 3000], ['over.fur', 11000, 3000], ['over.coat', 8500, 2800], ['chain.rope', 5200, 700], ['pierced.bighoops', 1100, 220], ['hair.wicks', 9000, 2400], ['hair.boxbraids', 12000, 3000], ['hair.beadlocs', 10000, 2800], ['hair.halflocs', 11000, 2800], ['hair.locbun', 9500, 2600], ['hair.bucket', 9500, 2600], ['hair.thicklocs', 14000, 3200], ['hair.bigcurls', 15000, 3400], ['hair.spirals', 15000, 3400], ['hair.curlybob', 14000, 3200], ['hair.curlypuff', 13000, 3000], ['hair.longstraight', 11000, 2900], ['hair.longwaves', 12000, 3000], ['hair.longcurls', 17000, 3600], ['hair.longbraids', 16000, 3400], ['hair.longlocs', 15000, 3300], ['hair.longpony', 11000, 2900], ['hair.longplait', 10000, 2800], ['hair.curlypony', 14000, 3200], ['hair.braidpony', 10000, 2800], ['hair.twobraids', 11000, 2900], ['hair.bantu', 10000, 2800], ['hair.edgesoft', 4200, 500], ['hair.edgeswoop', 4600, 550], ['hair.edgeswirl', 5000, 600], ['extra.shades', 3000, 700], ['chain.icecuban', 5200, 700], ['chain.tennis', 5600, 600], ['wrist.digital', 4200, 700], ['wrist.icewatch', 3600, 600], ['over.ziphoodie', 8500, 2700], ['shoes.clogs', 6000, 1500], ['hair.ski', 9000, 2600], ['hair.balaclava', 8500, 2600]]) { PARTS[n][1] = near; PARTS[n][2] = mid; }
for (const n of ['hair.edgesoft', 'hair.edgeswoop', 'hair.edgeswirl']) PARTS[n][3] = 0;      // too fine to see from afar
function group(name, list, ...counts) { return Object.fromEntries(Object.entries(list).map(([k, make]) => [k === name ? k : `${name}.${k}`, [make, ...counts]])); }
const isSkin = n => ['head', 'body', 'hands', 'mouth'].includes(n), wears = Object.keys(PARTS).filter(n => /^(top|bottom|shoes|over)\./.test(n) && !(n.slice(6) in STREETSHOES && n.startsWith('shoes.')));      // the newer shoes cover no more than feet, and those are left out for every shoe

// Skin next to an armhole or a neckline stays: arms swing, and it shows.
const AROUND = [[-0.034, 0, 0], [0.034, 0, 0], [0, -0.03, 0], [0, 0.03, 0], [0.024, 0.02, 0], [-0.024, 0.02, 0]];
if (wears.length > 64) throw new Error('There is room for 64 things that hide what is under them.');
const SIDES = [[-0.014, 0], [0.014, 0], [0, -0.012], [0, 0.012]];
function make(name) {
  const [pieces, ...rest] = PARTS[name], care = rest[3], list = pieces(), meshes = list.map(p => { let m = surface(p.f, p.box, p.cell, p.slack); if (p.keep) m = only(m, p.keep); if (p.clip) m = snip(m, p.clip); return m; }), all = meshes.reduce((n, m) => n + m.tri.length / 3, 0);
  const under = name.startsWith('top.'), hides = name === 'body' || name === 'hands' || under ? wears.map(n => under && !n.startsWith('over.') ? null : PARTS[n][0]().filter(p => p.cell > 0.0033).map(p => p.clip ? (x, y, z) => Math.max(p.f(x, y, z), p.clip(x, y, z)) : p.f)) : null;
  const levels = rest.slice(0, 3).map(count => {
    if (!count) return null;
    const out = { pos: [], normal: [], shade: [], tag: [], hide: [], tri: [] }, near = count === rest[0], mid = count === rest[1];
    meshes.forEach((m, i) => {
      const { f, tag, box, cell, slack } = list[i], want = Math.max(24, Math.min(m.tri.length / 3, Math.round(count * m.tri.length / 3 / all))), base = out.pos.length / 3; let r = reduce(m, want, care);
      // Many small locks can't get any simpler one by one: from afar they become one shape, a little fuller.
      if (!near && r.tri.length / 3 > want * 1.4) { const grow = mid ? 0.0015 : 0.006, one = surface((x, y, z) => f(x, y, z) - grow, box, cell * (mid ? 2 : 4), slack); r = reduce(one, want, care); }
      if (!list[i].keep && (near || r.tri.length / 3 <= want)) settle(r, f, near ? 0.0015 : 0.0006);
      for (let v = 0; v < r.pos.length; v += 3) {
        const [x, y, z] = r.pos.subarray(v, v + 3), g = gradient(f, x, y, z); out.pos.push(x, y, z); out.normal.push(g[0], g[1], g[2]); out.tag.push(tag);
        // How much sky a spot can see: dark in folds, under chins and collars.
        let dark = 0; for (const [h, w] of [[0.005, 0.5], [0.012, 0.45], [0.028, 0.4], [0.06, 0.32]]) { const a = x + g[0] * h, b = y + g[1] * h, c = z + g[2] * h; let d = f(a, b, c); if (!isSkin(name)) d = Math.min(d, form(a, b, c), skull(a, b, c)); else d = Math.min(d, skin(a, b, c)); dark += w * Math.max(0, Math.min(1, (h - d) / h)); }
        out.shade.push(Math.max(0.12, 1 - dark * (isSkin(name) ? 0.5 : 0.62)));
        const bits = [0, 0]; if (hides) hides.forEach((fs, k) => { const below = name === 'body' && { 'bottom.skirt': 0.7, 'bottom.mini': 0.75, 'bottom.denimskirt': 0.71, 'bottom.slitskirt': 0.72 }[wears[k]]; if (below && Math.abs(x) < 0.24 && y < 0.975 && y > below) { bits[k >> 5] |= 1 << (k & 31); return; } const long = name === 'body' && /^bottom\.(jeans|joggers|baggy|bigjeans|trackpants|leather|flares|shorts|court|stacked|work|jorts)/.exec(wears[k]); if (long && Math.abs(x) < 0.24 && y < 0.93 && y > (/shorts|court|jorts/.test(long[1]) ? 0.585 : 0.2)) { bits[k >> 5] |= 1 << (k & 31); return; } if (fs && Math.min(...fs.map(q => q(x + g[0] * 0.003, y + g[1] * 0.003, z + g[2] * 0.003))) < 0 && !(under || wears[k].startsWith('over') ? SIDES.some(([a, b]) => Math.min(...fs.map(q => q(x + a, y + b, z))) > 0.004) : wears[k].startsWith('top') && y > 1.2 && AROUND.some(([a, b, c]) => Math.min(...fs.map(q => q(x + a, y + b, z + c))) > 0.004) || [-1, 1].some(e => Math.min(...fs.map(q => q(x, y + e * (wears[k].startsWith('bottom') ? 0.045 : 0.016), z))) > 0.004))) bits[k >> 5] |= 1 << (k & 31); }); out.hide.push(bits.map(v => v >>> 0));
      }
      for (const t of r.tri) out.tri.push(base + t);
      for (const e of list[i].rims ?? []) {
        const b = rim(m, f, e, near ? 72 : mid ? 36 : 14, near ? 8 : 4), start = out.pos.length / 3;
        for (let v = 0; v < b.pos.length; v += 3) { const p = b.pos.slice(v, v + 3), g = b.normal.slice(v, v + 3), a = p.map((q, k) => q + g[k] * 0.02), d = Math.min(form(...a), skull(...a)); out.pos.push(...p); out.normal.push(...g); out.tag.push(e.tag ?? tag); out.hide.push([0, 0]); out.shade.push(1 - 0.45 * Math.max(0, Math.min(1, (0.02 - d) / 0.03))); }
        for (const t of b.tri) out.tri.push(start + t);
      }
    });
    return out;
  });
  return pack(levels, !!hides);
}
/** For each level: counts, box, then positions (16 bit), normals (octahedral), shade, tag, which clothes hide it, triangles. */
function pack(levels, hides) {
  const parts = [];
  const head = Buffer.alloc(12); parts.push(head);
  levels.forEach((l, i) => {
    if (!l) return;
    const n = l.shade.length, lo = [9, 9, 9], hi = [-9, -9, -9]; l.pos.forEach((v, k) => { lo[k % 3] = Math.min(lo[k % 3], v); hi[k % 3] = Math.max(hi[k % 3], v); });
    const b = Buffer.alloc(32 + n * (6 + 2 + 1 + 1 + (hides ? 8 : 0)) + l.tri.length * 2 + 8); let o = 0;
    b.writeUInt32LE(n, 0); b.writeUInt32LE(l.tri.length, 4); [...lo, ...hi].forEach((v, k) => b.writeFloatLE(v, 8 + k * 4)); o = 32;
    l.pos.forEach((v, k) => { b.writeUInt16LE(Math.round((v - lo[k % 3]) / (hi[k % 3] - lo[k % 3]) * 65535), o); o += 2; }); for (const t of l.tri) { b.writeUInt16LE(t, o); o += 2; }
    if (o % 4) o += 2;
    if (hides) for (const h of l.hide) for (const v of h) { b.writeUInt32LE(v, o); o += 4; }
    for (let k = 0; k < n; ++k) { let [x, y, z] = l.normal.slice(k * 3, k * 3 + 3); const s = Math.abs(x) + Math.abs(y) + Math.abs(z); x /= s; y /= s; z /= s; if (z < 0) [x, y] = [(1 - Math.abs(y)) * Math.sign(x || 1), (1 - Math.abs(x)) * Math.sign(y || 1)]; b.writeInt8(Math.round(x * 127), o++); b.writeInt8(Math.round(y * 127), o++); }
    for (const v of l.shade) b.writeUInt8(Math.round(v * 255), o++); for (const v of l.tag) b.writeUInt8(v, o++);
    while (o % 4) ++o;
    head.writeUInt32LE(o, i * 4); parts.push(b.subarray(0, o));
  });
  return Buffer.concat(parts);
}

if (isMainThread) {
  const asked = process.argv.slice(2), names = Object.keys(PARTS).filter(n => !existsSync(path.join(cache, n)) || !asked.length || asked.some(a => n === a || n.startsWith(`${a}.`))), began = Date.now();
  mkdirSync(cache, { recursive: true });
  // The slow ones first, and a few processors left for whatever else the computer is doing.
  names.sort((a, b) => (b === 'body') - (a === 'body') || (b === 'hands') - (a === 'hands') || (b.startsWith('hair')) - (a.startsWith('hair')));
  const went = [], one = () => new Promise((done, fail) => { const w = new Worker(new URL(import.meta.url)); const next = () => { const n = names.shift(); if (n) w.postMessage(n); else w.terminate().then(done); }; w.on('message', m => { writeFileSync(path.join(cache, m.name), m.bytes); went.push(`${m.name} ${(m.ms / 1000).toFixed(1)}s`); next(); }); w.on('error', fail); next(); });
  await Promise.all(Array.from({ length: Math.min(names.length, Number(process.env.SOUL_CORES) || Math.max(1, availableParallelism() - 4)) }, one));
  const places = {}, all = [readFileSync(path.join(here, 'bends.bin'))]; let at = all[0].length; places.bends = [0, at]; for (const n of Object.keys(PARTS)) { const b = readFileSync(path.join(cache, n)); places[n] = [at, b.length]; all.push(b); at += b.length; }
  const text = deflateRawSync(Buffer.concat(all), { level: 9 }).toString('base64');
  writeFileSync(target, `// Made by tools/characters/bake.mjs. Don't edit.\nexport const WEARS = ${JSON.stringify(wears)};\nexport const PLACES = ${JSON.stringify(places)};\nexport default '${text}';\n`);
  console.log(went.join(', ')); console.log(`${(text.length / 1e6).toFixed(2)} MB in ${((Date.now() - began) / 1000).toFixed(1)} s`);
} else parentPort.on('message', name => { const t = Date.now(), bytes = make(name); parentPort.postMessage({ name, bytes, ms: Date.now() - t }); });
