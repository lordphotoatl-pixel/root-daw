// Puts one character together from its look: plain arrays, no graphics card and no three.js needed.
import { EYE, EYE_R, LID, seam, BONE, BUILT, bend, weigh, place, shapeOf } from './rig.js';
import { PARTS, LIFT, SHORT, SKIRTS, MASKS, ONEWRIST } from './look.js'; import { LINES } from './lines.js';
import { stuffOf, scalp } from './stuff.js'; import { printOf, unpack } from './prints.js';
export const MATERIALS = ['skin', 'cloth', 'hair', 'shiny'];
let shapes = null, wears = [], loading = null, later = null, here = null;
/** How far the sculpted parts are: `part` from 0 to 1, and `failed` once they couldn't be had. `heard` is told of every change. */
export const coming = { part: 0, failed: false, heard: new Set() };
const say = (part, failed = false) => { Object.assign(coming, { part, failed }); for (const f of coming.heard) f(); };
const arrived = new Promise(r => { here = r; });
/** One go at the file. Over somebody's home line it can take a while, so it says how far it is, and a line that has gone quiet counts as broken. */
async function fetched(url, size) {
  const stop = new AbortController(); let quiet; const alive = () => { clearTimeout(quiet); quiet = setTimeout(() => stop.abort(), 20000); };
  try {
    alive(); const r = await fetch(url, { signal: stop.signal }); if (!r.ok) throw new Error(`The character parts answered ${r.status}`);
    const packed = new Uint8Array(size), from = r.body.getReader(); let got = 0, told = 0;
    for (;;) { const { done, value } = await from.read(); if (done) break; alive(); if (got + value.length > size) throw new Error('The character parts are not the right size'); packed.set(value, got); got += value.length; if (got - told > size / 50) { told = got; say(got / size); } }
    if (got !== size) throw new Error('The character parts stopped halfway'); return packed;
  } finally { clearTimeout(quiet); }
}
async function unpacked(m) {
  if (typeof m.default === 'string') { const text = atob(m.default), packed = new Uint8Array(text.length); for (let i = 0; i < text.length; ++i) packed[i] = text.charCodeAt(i); return packed; }
  const { file, size } = m.default, url = new URL(file, document.baseURI).href;
  for (let go = 0; ; ++go) try { return await fetched(url, size); } catch (error) { if (go === 2) throw error; say(0); await new Promise(r => setTimeout(r, 700 * (go + 1))); }
}
/** Gets the sculpted parts, once. Everything else here needs them. Settles when they're here: if they can't be had it says so in `coming`, and goes on trying every so often. */
export const load = () => { if (!loading) { clearTimeout(later); say(0); loading = parts().then(() => { say(1); here(); }, error => { console.warn(error); loading = null; say(0, true); later = setTimeout(load, 15000); }); } return arrived; };
const parts = () => import('./shapes.js').then(async m => { await unpack(); const packed = await unpacked(m);
  const all = new Uint8Array(await new Response(new Blob([packed]).stream().pipeThrough(new DecompressionStream('deflate-raw'))).arrayBuffer());
  { const [from, size] = m.PLACES.bends, long = new DataView(all.buffer, from).getInt32(0, true); bend({ ...JSON.parse(new TextDecoder().decode(all.subarray(from + 4, from + 4 + long))), data: new Int8Array(all.buffer, from + 4 + long, size - 4 - long) }); }
  shapes = Object.fromEntries(Object.entries(m.PLACES).map(([n, [from, size]]) => [n, all.buffer.slice(from, from + size)])); wears = m.WEARS;
});
export const loaded = () => !!shapes;

const linear = v => v <= 0.04045 ? v / 12.92 : ((v + 0.055) / 1.055) ** 2.4;
export const rgb = hex => [1, 3, 5].map(i => linear(parseInt(hex.slice(i, i + 2), 16) / 255));
const blend = (a, b, t) => [a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t];
const clamp = (x, a = 0, b = 1) => x < a ? a : x > b ? b : x, step = (a, b, x) => { const t = clamp((x - a) / (b - a)); return t * t * (3 - 2 * t); };
const bump = (x, y, z, cx, cy, cz, r) => { const d = ((x - cx) ** 2 + (y - cy) ** 2 + (z - cz) ** 2) / (r * r); return d >= 1 ? 0 : (1 - d) ** 2; };

const kept = new Map();
/** One part at one level: positions, normals, shade, tags, triangles and which bones move each point. */
function part(name, level) {
  const id = `${name}/${level}`; let p = kept.get(id);
  if (p !== undefined) return p;
  const buffer = shapes[name], head = new Uint32Array(buffer, 0, 3); let from = 12; for (let i = 0; i < level; ++i) from += head[i];
  if (!head[level]) { kept.set(id, null); return null; }
  const [n, t] = new Uint32Array(buffer, from, 2), box = new Float32Array(buffer, from + 8, 6), hides = name === 'body' || name === 'hands' || name.startsWith('top.'), raw = new Uint16Array(buffer, from + 32, n * 3), pos = new Float32Array(n * 3), normal = new Float32Array(n * 3);
  let o = from + 32 + n * 6; const tri = new Uint16Array(buffer, o, t); o += t * 2; if (o % 4) o += 2;
  let hide = null; if (hides) { hide = new Uint32Array(buffer, o, n * 2); o += n * 8; }
  const oct = new Int8Array(buffer, o, n * 2), shade = new Uint8Array(buffer, o + n * 2, n), tag = new Uint8Array(buffer, o + n * 3, n);
  for (let i = 0; i < n * 3; ++i) pos[i] = box[i % 3] + raw[i] / 65535 * (box[3 + i % 3] - box[i % 3]);
  for (let i = 0; i < n; ++i) { let x = oct[i * 2] / 127, y = oct[i * 2 + 1] / 127; const z = 1 - Math.abs(x) - Math.abs(y); if (z < 0) [x, y] = [(1 - Math.abs(y)) * Math.sign(x || 1), (1 - Math.abs(x)) * Math.sign(y || 1)]; const l = Math.hypot(x, y, z); normal[i * 3] = x / l; normal[i * 3 + 1] = y / l; normal[i * 3 + 2] = z / l; }
  // A few points of the simpler shirts came out of the sculpting facing the wrong way, which showed as a black spot on the chest. They face the way the cloth around them does.
  if (name === 'top.shirt') { const way = new Float32Array(n * 3), at = (i, k) => pos[i * 3 + k]; for (let i = 0; i < t; i += 3) { const [a, b, c] = [tri[i], tri[i + 1], tri[i + 2]], u = [0, 1, 2].map(k => at(b, k) - at(a, k)), v = [0, 1, 2].map(k => at(c, k) - at(a, k)); for (let k = 0; k < 3; ++k) { const q = u[(k + 1) % 3] * v[(k + 2) % 3] - u[(k + 2) % 3] * v[(k + 1) % 3]; for (const p of [a, b, c]) way[p * 3 + k] += q; } }
    for (let i = 0; i < n * 3; i += 3) { const l = Math.hypot(way[i], way[i + 1], way[i + 2]); if (l && (way[i] * normal[i] + way[i + 1] * normal[i + 1] + way[i + 2] * normal[i + 2]) / l < 0.75) for (let k = 0; k < 3; ++k) normal[i + k] = way[i + k] / l; } }
  const kind = KIND(name), bone = new Uint8Array(n * 4), much = new Float32Array(n * 4), w = [];
  const lies = /^(top|over|chain|carried|pendant)\./.test(name) || /^extra\.(chain|cuban|medallion|layers)/.test(name);
  for (let i = 0; i < n; ++i) {
    // A collar moves with the shoulders all the way up, not suddenly with the head.
    const X = pos[i * 3], Y = pos[i * 3 + 1], Z = pos[i * 3 + 2]; weigh(X, lies && Math.abs(X) < 0.25 ? Math.min(Y, 1.46 - Z * 0.5) : Y, Z, kind, w);
    // The underside of a long coat's sleeve is close to where its skirt would be, and must not be pulled by the hips when an arm goes up.
    if (/^(over|top)\./.test(name) && Math.abs(X) > 0.38 && Y > 0.9 && w.some((b, k) => k % 2 === 0 && (b === BONE.hips || b === BONE.thighL || b === BONE.thighR) && w[k + 1] > 0.2)) w.splice(0, w.length, BONE[X > 0 ? 'forearmL' : 'forearmR'], 1);
    const best = []; for (let k = 0; k < w.length; k += 2) { const same = best.find(b => b[0] === w[k]); if (same) same[1] += w[k + 1]; else best.push([w[k], w[k + 1]]); }
    // Collars and chains lie on the shoulders, however long the neck and big the head is.
    if (lies) for (const b of best) if (b[0] === BONE.head || b[0] === BONE.jaw || b[0] === BONE.neck) b[0] = name === 'top.rollneck' ? BONE.neck : BONE.chest;
    best.sort((a, b) => b[1] - a[1]); best.length = Math.min(4, best.length); const sum = best.reduce((s, b) => s + b[1], 0); best.forEach(([b, q], k) => { bone[i * 4 + k] = b; much[i * 4 + k] = q / sum; });
  }
  kept.set(id, p = { n, pos, normal, shade, tag, tri, hide, bone, much, kind, flat: spread(pos, normal, tri) });
  return p;
}
const KIND = n => n === 'mouth' ? 'mouth' : n.startsWith('hair.') && !/ski|balaclava/.test(n) ? 'hair' : n.startsWith('beard.') || n === 'pierced.lipring' || n === 'hair.ski' || n === 'hair.balaclava' ? 'head' : n.startsWith('brows.') || n === 'pierced.browbar' ? 'brow' : n === 'lashes' ? 'lid' : n.startsWith('pierced.') || /^extra\.(round|square|shades|studs|hoops|headphones|diamonds)/.test(n) ? BONE.head : /^bottom\.(skirt|mini|denimskirt|slitskirt)$/.test(n) ? 'skirt' : n === 'top.dress' || n === 'over.coat' ? 'dress' : 'body';
/** Each point's direction as its triangles see it. */
function spread(pos, _, tri) { const out = new Float32Array(pos.length); for (let i = 0; i < tri.length; i += 3) { const a = tri[i] * 3, b = tri[i + 1] * 3, c = tri[i + 2] * 3, ux = pos[b] - pos[a], uy = pos[b + 1] - pos[a + 1], uz = pos[b + 2] - pos[a + 2], vx = pos[c] - pos[a], vy = pos[c + 1] - pos[a + 1], vz = pos[c + 2] - pos[a + 2], x = uy * vz - uz * vy, y = uz * vx - ux * vz, z = ux * vy - uy * vx; for (const v of [a, b, c]) { out[v] += x; out[v + 1] += y; out[v + 2] += z; } } for (let i = 0; i < out.length; i += 3) { const l = Math.hypot(out[i], out[i + 1], out[i + 2]) || 1; out[i] /= l; out[i + 1] /= l; out[i + 2] /= l; } return out; }

const WHITE = rgb('#efeeea'), BLACK = rgb('#17181c'), METALS = ['#e2ab45', '#d6dbe2', '#df9478'], PINK = rgb('#b4585c'), TONGUE = rgb('#96343c');
/** What to wear: [part, material, colours by tag]. */
function outfit(look) {
  const list = [], add = (name, material, colour) => list.push([name, material, colour]), tags = (main, second) => { const c = rgb(main), l = c[0] * 0.3 + c[1] * 0.6 + c[2] * 0.1; return [c, l < 0.03 ? blend(c, [0.35, 0.36, 0.4], 0.12) : c.map(v => v * 0.62), WHITE, BLACK, second ? rgb(second) : WHITE, metal, PINK]; }, metal = rgb(METALS[look.metal ?? 0]);
  const hair = PARTS.style[look.style], beard = PARTS.beard[look.beard], glasses = PARTS.glasses[look.glasses], hat = PARTS.hat[look.hat ?? 0], over = PARTS.over[look.over ?? 0], masked = MASKS.includes(look.hat), veiled = hat === 'hijab', bling = tags(METALS[look.metal ?? 0]), many = set => PARTS[set].filter((_, i) => (look[set] ?? 0) >> i & 1);
  // Two jackets don't go on over each other: the one underneath becomes a T-shirt.
  const wear = PARTS.wear[look.wear], top = over && (wear === 'jacket' || wear === 'puffer') ? 'tee' : wear, dress = top === 'dress';
  add(`top.${top}`, 1, tags(look.top, look.extra)); if (!dress || look.bottom === 6) add(`bottom.${PARTS.bottom[look.bottom]}`, 1, tags(look.legs, look.extra)); add(`shoes.${PARTS.shoe[look.shoe]}`, 1, tags(look.shoes, look.extra)); if (over) add(`over.${over}`, 1, tags(look.coat ?? '#23252e', look.extra));
  if (hat) add(`hair.${hat}`, 2, tags(look.hair, look.extra)); if (hair && !veiled && !masked) add(`hair.${hair}`, 2, tags(look.hair, look.extra));
  if (look.edges && !veiled && !masked) add(`hair.${PARTS.edges[look.edges]}`, 2, tags(look.hair));
  if (beard && !masked) add(`beard.${beard}`, 2, tags(look.hair)); if (hat !== 'ski') add(`brows.${PARTS.brow[look.brow]}`, 2, tags(look.hair).map(c => { const l = c[0] * 0.3 + c[1] * 0.6 + c[2] * 0.1; return l > 0.12 ? blend(c, rgb('#3b2417'), 0.8) : c; })); if (look.lash) add('lashes', 2, tags('#17120f').map(() => rgb('#140f0e')));
  if (glasses) add(`extra.${glasses}`, 3, tags('#17181c', look.extra)); if (look.cans) add('extra.headphones', 3, tags('#17181c', look.extra));
  for (const n of many('pierced')) if (!veiled && !masked || /nose|septum|brow|lip/.test(n) && hat !== 'ski') add(n, 3, bling);
  if (!veiled) for (const n of many('chains')) add(n, 3, bling);
  if (!veiled && look.pendant) { const ink = LINES[look.pendant - 1].ink.map(rgb); add(PARTS.pendant[look.pendant], 3, [...ink, BLACK, WHITE, metal, PINK]); }
  const waist = look.tuck || SHORT.includes(look.wear);      // a belt under a long top can't be seen
  let hands = look.hands ?? 0; for (const set of ONEWRIST) while ((hands & set) & (hands & set) - 1) hands &= ~((hands & set) & -(hands & set));
  for (const [i, n] of PARTS.hands.entries()) if (hands >> i & 1) add(n, 3, n === 'wrist.beads' || n === 'wrist.digital' ? tags('#1b1c20', look.extra) : n === 'wrist.squarewatch' ? tags(METALS[look.metal ?? 0], '#f1efe8') : bling); for (const n of many('carried')) if (n !== 'carried.belt' || waist && !dress) add(n, 1, tags(look.extra, look.extra));
  return list;
}

const BAGGY = [2, 7, 8, 15, 17], BARE = [9, 13]; const LASH = rgb('#1d1210'), EYEPAINT = [null, null, null, '#d9a336', '#2f9a93', '#8d5bc4', '#d0607e'];
/** Felt is dyed: rosier on the cheeks and the nose, with make-up and freckles put on, and stubble or a close shave dabbed in the colour of the hair. */
function skinPaint(look) {
  const skin = rgb(look.skin), light = skin[0] * 0.3 + skin[1] * 0.6 + skin[2] * 0.1, flush = [Math.min(1, skin[0] * 1.02), skin[1] * (0.56 + 0.3 * (1 - light)), skin[2] * (0.52 + 0.3 * (1 - light))], deep = skin.map((v, i) => v * [0.74, 0.6, 0.56][i]);
  // Lipstick is a thin line in a shade of somebody's own skin, a little deeper than it and never brighter. Wide bright lips on a dark face are an old racist cartoon, and nobody here may look like one.
  const stick = (red, much) => { const c = skin.map((v, i) => v * red[i]), l = c[0] * 0.3 + c[1] * 0.6 + c[2] * 0.1; return c.map(v => v * light * much / l); }, lips = look.paint === 2 ? stick([1.7, 0.5, 0.75], 0.62) : look.paint ? stick([1.3, 0.72, 0.85], 0.78) : stick([1.14, 0.86, 0.88], 0.84), tint = EYEPAINT[look.paint], shadow = tint ? blend(skin, rgb(tint), 0.8) : look.paint === 2 ? blend(deep, rgb('#4a2433'), 0.6) : look.paint === 1 ? blend(skin, deep, 0.75) : null;
  const hair = rgb(look.hair), stubble = look.beard === 1 ? 0.5 : look.beard > 1 ? 0.25 : 0, fade = look.style === 22 || look.style === 23 || look.style === 25, buzz = look.style === 16 ? 0.55 : fade ? 0.82 : 0, inside = [0.045, 0.007, 0.011];
  return (x, y, z, sx = x, sy = y, sz = z) => {
    const X = Math.abs(sx); if (sy < 1.45 || X > 0.2) return X > 0.5 ? blend(skin, flush, step(0.6, 0.66, X) * 0.3) : skin; let c = skin;
    // The whole inside of the mouth is dark, its back wall too: that's what shows between the lips.
    if (sz > -0.03 && X < 0.086 && Math.abs(sy - 1.545) < 0.05) { const front = 0.013 + 0.094 * Math.sqrt(Math.max(0, 1 - (X / 0.104) ** 2 - ((sy - 1.553) / 0.066) ** 2)); if (sz < front - 0.003 && sz > 0.03 - front && Math.abs(sy - seam(X)) < 0.024 || sz > 0 && X < 0.078 && Math.abs(sy - seam(X)) < 0.0024) return inside; }
    c = blend(c, flush, bump(X, sy, sz, 0.066, 1.572, 0.075, 0.036) * (look.paint ? 1 : 0.8)); if (sz > 0.105 && Math.hypot(sx, sy - 1.585) < 0.03) c = blend(c, flush, 0.72).map(v => v * 0.93);
    if (lips && sz > 0.02) c = blend(c, lips, step(0.0115, 0.0065, Math.abs(sy - seam(X))) * step(0.082, 0.056, X));
    if (shadow && sz > 0.05) { const e = Math.hypot(X - EYE[0], sy - EYE[1]); if (sy > EYE[1] - 0.006) c = blend(c, shadow, step(0.04, 0.031, e) * step(EYE[1] - 0.006, EYE[1] + 0.01, sy) * 0.9); }
    if (stubble) { const top = X < 0.088 ? seam(X) + (X < 0.05 ? 0.034 : 0.022) : 1.6; c = blend(c, hair, stubble * step(0.004, -0.014, Math.max(sy - top, 0.016 - sz, 1.462 - sy)) * step(0.013, 0.019, Math.abs(sy - seam(X)))); }
    if (buzz) { const back = sy > 1.66 ? 0.07 : 0.04; c = blend(c, hair, buzz * (fade ? step(1.575, 1.66, sy) : 1) * step(0.006, -0.012, Math.max(Math.min(1.693 - X * X * 4.2 - sy, sz - back), 1.535 - sy))); }
    return c;
  };
}
/** An eyeball: rings of colour round where it looks. */
function eyeball(look, level, put) {
  const iris = rgb(look.eyes), rings = [[0, 'p'], [0.27, 'p'], [0.285, 'i'], [0.36, 'm'], [0.43, 'o'], [0.455, 'r'], [0.475, 'w'], [0.8, 'w'], [1.35, 'w'], [1.9, 's']], sides = [36, 20, 12][level], tint = { p: [0.004, 0.004, 0.005], i: iris.map(v => v * 1.15), m: iris.map(v => v * 1.6 + 0.012), o: iris.map(v => v * 0.62), r: iris.map(v => v * 0.16), w: [0.86, 0.84, 0.81], s: [0.66, 0.6, 0.57] };
  for (const s of [1, -1]) {
    const pos = [], normal = [], colour = [], tri = [], way = [], eye = [];
    rings.forEach(([a, k]) => { for (let i = 0; i < sides; ++i) { const t = i / sides * Math.PI * 2, x = Math.cos(t) * Math.sin(a), y = Math.sin(t) * Math.sin(a), z = Math.cos(a); pos.push(s * EYE[0] + x * EYE_R, EYE[1] + y * EYE_R, EYE[2] + z * EYE_R); normal.push(x, y, z); way.push(x * s, y, z); eye.push(27, 0, 0); let c = tint[k]; if ('imo'.includes(k)) { const q = 1.12 - Math.sin(t) * 0.42 + (i % 2 ? 0.12 : -0.06); c = c.map(v => v * q); } if (k === 'w') { const q = 1 - step(0.2, 0.9, y / Math.sin(Math.max(a, 0.5))) * 0.3; c = c.map(v => v * q); } colour.push(...c); } });
    for (let r = 0; r + 1 < rings.length; ++r) for (let i = 0; i < sides; ++i) { const j = (i + 1) % sides, a = r * sides + i, b = r * sides + j, c = a + sides, d = b + sides; tri.push(a, c, d, a, d, b); }
    put(pos, normal, colour, tri, BONE[s > 0 ? 'eyeL' : 'eyeR'], 3, way, eye);
    // The light everyone has in their eyes.
    if (level < 2) for (const [ox, oy, r, v] of [[0.0034, 0.0046, 0.0022, 2.4], [-0.0042, -0.0044, 0.0011, 0.8]]) { const p = [], n = [], c = [], q = [], R = EYE_R + 0.0002, ring = 10; for (let i = 0; i <= ring; ++i) { const a = i / ring * Math.PI * 2, x = ox + (i === ring ? 0 : Math.cos(a) * r), y = oy + (i === ring ? 0 : Math.sin(a) * r * 1.15), z = Math.sqrt(R * R - x * x - y * y); p.push(s * EYE[0] + x, EYE[1] + y, EYE[2] + z); n.push(x / R, y / R, z / R); c.push(v, v, v); } for (let i = 0; i < ring; ++i) q.push(ring, i, (i + 1) % ring); put(p, n, c, q, BONE.head, 3); }
  }
}
/** The upper lids: caps of felt that roll down over the eyes. */
function lids(level, colour, put) {
  const round = [32, 18, 10][level], up = [8, 5, 3][level], thick = LID, edge = level ? [[0.0003, 0.35], [thick, 0.01]] : [[0.0003, 0.35], [0.0006, -0.0008], [thick * 0.5, -0.0013], [thick - 0.0003, -0.0007], [thick, 0.0003]];
  for (const s of [1, -1]) {
    const P = [], N = [], C = [], T = [], rows = edge.length + up;
    for (let j = 0; j < rows; ++j) for (let i = 0; i <= round; ++i) {
      const a = (i / round - 0.5) * Math.PI * 1.7, k = Math.min(j, edge.length - 1), e = j < edge.length ? 0 : (j - edge.length + 1) / up * Math.PI / 2, r = EYE_R + edge[k][0], drop = j < edge.length && j ? edge[k][1] : 0, x = Math.cos(e) * Math.sin(a), y = Math.sin(e), z = Math.cos(e) * Math.cos(a), under = j < edge.length ? 1 - j / (edge.length - 1) : 0, dark = [0.5, 0.62, 0.86, 1, 1][j < edge.length ? level ? j * 4 : j : 4] * (e > 0.95 ? 0.75 : 1);
      P.push(s * EYE[0] + x * r, EYE[1] + y * r + drop, EYE[2] + z * r); const n = [x * (1 - under * 0.7), y - under * 1.1, z * (1 - under * 0.7)], l = Math.hypot(...n); N.push(n[0] / l, n[1] / l, n[2] / l); C.push(...colour.map(v => v * dark));
    }
    for (let j = 0; j + 1 < rows; ++j) for (let i = 0; i < round; ++i) { const a = j * (round + 1) + i, b = a + round + 1; T.push(a, a + 1, b + 1, a, b + 1, b); }
    put(P, N, C, T, BONE[s > 0 ? 'lidL' : 'lidR'], 0);
  }
}
const FRECKLES = Array.from({ length: 46 }, (_, i) => { const a = i * 2.39996, r = Math.sqrt((i % 23 + 0.5) / 23) * 0.024, s = i < 23 ? 1 : -1; return [s * (0.058 + Math.cos(a) * r * 1.05), 1.583 + Math.sin(a) * r * 0.62, 0.0013 + (i * 7 % 5) * 0.0002]; });

/** Everything for drawing one character: arrays per point, triangles by material, and the bones where this body has them. */
const MOST = [74300, 21600, 6400], count = (name, level) => { const head = new Uint32Array(shapes[name], 0, 3); let from = 12; for (let i = 0; i < level; ++i) from += head[i]; return head[level] ? new Uint32Array(shapes[name], from, 2)[1] / 3 : 0; };
/** However much somebody wears at once, they stay light enough to draw: past the limit the jewellery gets simpler first, then the shoes, and only then the rest. */
function simpler(list, level) {
  // The parts of the body that clothes cover aren't drawn.
  const at = new Map(), all = ['head', 'hands', 'mouth', ...list], size = n => { const l = at.get(n) ?? level; return l > 2 ? 0 : count(n, l) * (n.startsWith('top.') && list.some(q => q.startsWith('over.')) ? 0.7 : 1); }; let sum = [1500, 700, 300][level] + (level ? 200 : 1300) + all.reduce((s, n) => s + size(n), 0);
  for (const kind of [/^(chain|pierced|carried|extra|wrist|pendant)\./, /^shoes\./, /^(bottom|over|top)\./, /^hair\./]) for (;;) {
    if (sum <= MOST[level]) return at; if (level === 2 && !kind.source.includes('chain')) return at;
    const next = list.filter(n => kind.test(n) && !at.has(n)).sort((a, b) => size(b) - size(a))[0]; if (!next) break; sum -= size(next); at.set(next, level + 1); sum += size(next);
  }
  return at;
}
export function build(look, level = 0) {
  const g = shapeOf(look), dressed = outfit(look), bits = dressed.reduce((b, [n]) => { const i = wears.indexOf(n); if (i >= 0) b[i >> 5] |= 1 << (i & 31); return b; }, [0, 0]), paint = skinPaint(look, g), lift = LIFT[PARTS.shoe[look.shoe]], hat = PARTS.hat[look.hat ?? 0], tall = PARTS.shoe[look.shoe] === 'tall', worn = PARTS.wear[look.wear], over = look.over ?? 0, thick = over ? 0.022 : { hoodie: 0.012, puffer: 0.036, jacket: 0.012, sweater: 0.01, bigtee: 0.012, track: 0.006, baseball: 0.012, hockey: 0.016, rugby: 0.008 }[worn] ?? 0;
  const plain = simpler(dressed.map(([n]) => n), level), chunks = [], skinTone = rgb(look.skin); let points = 0;
  const o = [0, 0, 0], w = [], tips = rgb(look.tips ?? look.hair);
  const put = (P, N, C, T, bones, material, much, rest, stuff, print) => { chunks.push({ P, N, C, T, bones, material, much, rest, stuff, print, at: points }); points += P.length / 3; };
  const move = P => { for (let i = 0; i < P.length; i += 3) { const s = P[i] > 0 ? 'L' : 'R', b = g.at[BONE['eye' + s]], e = EYE[0] * (s === 'L' ? 1 : -1), k = g.k[BONE.head][0] * g.eye; P[i] = b[0] + (P[i] - e) * k; P[i + 1] = b[1] + (P[i + 1] - EYE[1]) * k; P[i + 2] = b[2] + (P[i + 2] - EYE[2]) * k; } return P; };
  const wear = (name, material, colours) => {
    const p = plain.get(name) > 2 ? null : part(name, plain.get(name) ?? level); if (!p) return;
    const tucked = name.startsWith('top.') && (look.tuck || worn === 'ribtank' && SKIRTS.includes(look.bottom)) && !SHORT.includes(look.wear) && look.wear !== 9, loose = name.startsWith('top.') && !tucked && !SHORT.includes(look.wear) && /tank|tee|sleeve|roll|jersey|rugby/.test(name), press = hat && hat !== 'headband' && name.startsWith('hair.') && name !== `hair.${hat}` , blouse = tall && name.startsWith('bottom.') && !SKIRTS.includes(look.bottom), into = name.startsWith('bottom.') && [0, 1, 6, 12].includes(look.bottom) ? { high: 0.155, retro: 0.155, boots: 0.2, combat: 0.235, platform: 0.19, hoop: 0.165, work: 0.19, puffboot: 0.205, chelsea: 0.165 }[PARTS.shoe[look.shoe]] : 0, push = name === 'carried.crossbody' || name === 'carried.scarf' ? (over ? [0, 0.028, 0.03, 0.052, 0.026, 0.03, 0.044, 0.028, 0.025, 0.05, 0.03, 0.036, 0.028, 0.034][over] : thick) : 0, flatEars = name === 'head' && MASKS.includes(look.hat), cloth = name.startsWith('top.') ? look.pattern : name.startsWith('over.') ? look.overPattern : name.startsWith('bottom.') ? look.legPattern : 0;
    const { n, pos, normal, shade, tag, tri, bone, much, flat } = p, P = new Float32Array(n * 3), C = new Float32Array(n * 3), F = new Float32Array(n * 3), I = material === 1 || material === 2 ? new Float32Array(n * 4) : null, kind = p.kind === 'hair' || p.kind === 'brow' || p.kind === 'lid' || p.kind === BONE.head || p.kind === 'mouth' || p.kind === 'head' || name.startsWith('beard') ? (p.kind === 'hair' ? 'hair' : 'head') : material ? 'cloth' : 'body'; let hide = p.hide;
    for (let i = 0; i < n; ++i) {
      const a = i * 3; let x = pos[a], y = pos[a + 1], z = pos[a + 2]; w.length = 0; for (let k = 0; k < 4; ++k) if (much[i * 4 + k]) w.push(bone[i * 4 + k], much[i * 4 + k]);
      if (tucked && Math.abs(x) < 0.26 && y < 1.07) { y = Math.max(y, 0.985); const q = 1 - 0.2 * Math.min(1, (1.07 - y) / 0.08); x *= q; z *= q; }
      // A close top still falls over the waistband, not through it.
      if (loose && y < 1.06) { const q = (BAGGY.includes(look.bottom) && !over ? 0.021 : 0.0095) * step(1.06, 0.99, y); x += normal[a] * q; z += normal[a + 2] * q; }
      // A tall boot holds the calf in.
      if (name === 'body' && look.shoe === 8 && y < 0.47) { const m = x < 0 ? -1 : 1, cx = m * 0.1, cz = -0.008, r = Math.hypot(x - cx, z - cz) || 1, q = Math.max(0.3, 1 - 0.016 * step(0.47, 0.435, y) / r); x = cx + (x - cx) * q; z = cz + (z - cz) * q; }
      if (flatEars && Math.abs(x) > 0.1035) x = Math.sign(x) * (0.1035 + (Math.abs(x) - 0.1035) * 0.04);
      // Hair under a hat is pressed flat where the hat sits.
      if (press) { const line = 1.7 - (0.08 - z) * 0.17, up = y - line, from = hat === 'bucket' ? -0.055 : hat === 'beanie' || hat === 'pom' ? -0.04 : -0.018; const r = Math.hypot(x / 0.099, (z + 0.012) / 0.108); if (r > 1 && up > from) { const q = 1 - (1 - 1 / r) * step(from, from * 0.3, up); x *= q; z = (z + 0.012) * q - 0.012; } if (up > 0) y = line + up * 0.05; }
      // Long hair falls outside a jacket.
      if (over && p.kind === 'hair' && y < 1.42) { const much = [0, 0.02, 0.022, 0.046, 0.016, 0.022, 0.038, 0.02, 0.016, 0.044, 0.022, 0.03, 0.02, 0.026][over] * step(1.42, 1.34, y) * step(0, 0.05, Math.abs(z)); z += z < 0 ? -much : much * 1.45; if (z > 0) y += much * 0.5 * step(1.24, 1.32, y); }
      // A headband goes round the hair, not under it.
      if (hat === 'headband' && name.startsWith('hair.') && name !== 'hair.headband') { const off = Math.abs(y - 1.703 + (0.07 - z) * 0.16), r = Math.hypot(x / 0.1, (z + 0.008) / 0.101, (y - 1.64) / 0.109), q = 1 - (1 - 1 / Math.max(1, r)) * step(0.026, 0.015, off); if (off < 0.026 && y > 1.6) { x *= q; z = (z + 0.008) * q - 0.008; y = 1.64 + (y - 1.64) * q; } }
      // Trousers go into tall boots.
      if (blouse && y < 0.5) { const m = x < 0 ? -1 : 1, cx = m * 0.1, cz = -0.008, r = Math.hypot(x - cx, z - cz), most = 0.05 + step(0.4, 0.47, y) * 0.06; if (r > most) { x = cx + (x - cx) * most / r; z = cz + (z - cz) * most / r; } if (y < 0.3) y = 0.3 + (y - 0.3) * 0.02; }
      // Narrow ones go into anything that comes up over the ankle; wide ones fall over it.
      if (into && y < into + 0.02) { const m = x < 0 ? -1 : 1, cx = m * 0.106, cz = -0.012, r = Math.hypot(x - cx, z - cz), most = 0.034 + step(into - 0.02, into + 0.02, y) * 0.03; if (r > most) { x = cx + (x - cx) * most / r; z = cz + (z - cz) * most / r; } }
      // A waistband is taken in where the waist is small, so it never stands away from the skin.
      if (name.startsWith('bottom.') && y > 0.945 && (look.waist ?? 50) < 50) { const r = Math.hypot(x, z) || 1, q = 1 - (50 - look.waist) / 50 * 0.017 * step(0.945, 0.985, y) / r; x *= q; z *= q; }
      // Wide ones fall round the heel and the sides of a shoe, never through it.
      if (name.startsWith('bottom.') && !into && !blouse && [2, 7, 8, 13, 16, 17].includes(look.bottom) && y < 0.17 && look.shoe !== 3 && look.shoe !== 16) { const m = x < 0 ? -1 : 1, dx = x - m * 0.106, dz = z + 0.012, r = Math.hypot(dx, dz) || 1, need = (0.063 + 0.022 * Math.max(0, -dz / r)) * step(0.17, 0.11, y) * step(0.97, 0.75, dz / r); if (r < need && m * (m * 0.106 + dx * need / r) > 0.012) { x = m * 0.106 + dx * need / r; z = dz * need / r - 0.012; } }
      if (name === 'carried.walletchain') { const r = Math.hypot(x, z) || 1, q = 1 + (BAGGY.includes(look.bottom) ? 0.03 : 0.008) / r; x *= q; z *= q; }
      if (push) { const u = x / 0.0225, v = Math.max(0, pos[a + 1] - 1.31) / 0.0169, q = (z + 0.01) / 0.0121, l = push / Math.hypot(u, v, q); x += u * l; y += v * l; z += q * l; }
      F.set(stuffOf(name, tag[i], pos[a + 1], cloth), a); if (F[a] >= 28) F[a + 1] = scalp(pos[a], pos[a + 1], pos[a + 2]); if (F[a] === 1) F[a + 1] = look.lines / 100; if (I) I.set(printOf(name, tag[i], pos[a + 1], look), i * 4); place(x, y, z, w, g, kind, o); P[a] = o[0]; P[a + 1] = o[1]; P[a + 2] = o[2];
      let c = colours ? colours[tag[i]] : paint(x, y, z), q = shade[i] / 255; if (name === 'head' && z > 0.02 && Math.abs(Math.abs(x) - 0.08) < 0.02 && Math.abs(y - seam(Math.abs(x))) > 0.004 && Math.abs(y - seam(Math.abs(x))) < 0.03) q = Math.max(q, 0.93);
      if (kind === 'hair' && look.dye && tag[i] === 0 && name.startsWith('hair.')) { const t = look.dye === 1 ? step(1.56, 1.42, pos[a + 1]) * 0.92 : step(0.2, 0.5, Math.sin(Math.atan2(pos[a], pos[a + 2] + 0.02) * 9 + 1)) * 0.85; c = blend(c, tips, t); }
      if (name === 'mouth') c = tag[i] === 2 ? rgb(METALS[look.metal ?? 0]) : TONGUE;
      // Shade on skin is warm, not grey.
      if (material === 0) { C[a] = c[0] * (0.35 + 0.65 * q); C[a + 1] = c[1] * (0.16 + 0.84 * q); C[a + 2] = c[2] * (0.12 + 0.88 * q); } else { C[a] = c[0] * q; C[a + 1] = c[1] * q; C[a + 2] = c[2] * q; }
    }
    if (name === 'body' && look.shoe !== 3 && look.shoe !== 16) { hide = hide.slice(); for (let i = 0; i < n; ++i) if (pos[i * 3 + 1] < 0.078) hide[i * 2] = hide[i * 2 + 1] = -1 >>> 0; }      // feet are inside the shoes
    let T = tri; if (hide) { T = []; const gone = v => hide[v * 2] & bits[0] || hide[v * 2 + 1] & bits[1]; for (let i = 0; i < tri.length; i += 3) if (!(gone(tri[i]) && gone(tri[i + 1]) && gone(tri[i + 2]))) T.push(tri[i], tri[i + 1], tri[i + 2]); }
    // The hood of a hoodie comes out over the jacket, and the jacket's collar goes away under it.
    if (name.startsWith('over.') && worn === 'hoodie') { const from = Int32Array.from({ length: n }, (_, i) => i), root = i => { while (from[i] !== i) i = from[i] = from[from[i]]; return i; }; for (let i = 0; i < tri.length; i += 3) { from[root(tri[i + 1])] = root(tri[i]); from[root(tri[i + 2])] = root(tri[i]); } const low = new Float32Array(n).fill(9); for (let i = 0; i < n; ++i) { const r = root(i); low[r] = Math.min(low[r], pos[i * 3 + 1]); } const t = T; T = []; for (let i = 0; i < t.length; i += 3) if (low[root(t[i])] < 1.355) T.push(t[i], t[i + 1], t[i + 2]); }
    // A print down the sides takes the place of the stripes that were sewn there.
    if (name.startsWith('bottom.') && look.legBrand && look.legPrint === 6) { const t = T; T = []; for (let i = 0; i < t.length; i += 3) if (tag[t[i]] !== 2) T.push(t[i], t[i + 1], t[i + 2]); }
    // A sleeve inside another sleeve isn't seen, and a wide one wouldn't fit.
    if (name.startsWith('top.') && over && !BARE.includes(over)) { const inside = i => { const ax = Math.abs(pos[i * 3]) - 0.163, b = pos[i * 3 + 1] - 1.372, a = ax * 0.7193 - b * 0.6947; return a > 0.045 && a < 0.445 && ax * 0.6947 + b * 0.7193 > -0.1; }, t = T; T = []; for (let i = 0; i < t.length; i += 3) if (!(inside(t[i]) && inside(t[i + 1]) && inside(t[i + 2]))) T.push(t[i], t[i + 1], t[i + 2]); }
    if (name === 'mouth' && !look.grill) { const all = T; T = []; for (let i = 0; i < all.length; i += 3) if (tag[all[i]] !== 2) T.push(all[i], all[i + 1], all[i + 2]); }      // puppets have no teeth; a grill is what gives them some
    if (hat && name === `hair.${hat}`) { const t = T; T = []; for (let i = 0; i < t.length; i += 3) if (tag[t[i]] !== 0) T.push(t[i], t[i + 1], t[i + 2]); }      // the hair under it is its own part
    // Under an open jacket, a chain goes in behind the zip.
    if (/^(chain|extra)\.(chain|cuban|medallion|layers|pearls|heart|bolt|rope|key|mic|tennis|icecuban|figaro|dogtags)|^pendant/.test(name) && (over || look.wear === 2 || look.wear === 11)) { const [open, more] = over ? [[0, 0.055, 0.05, 0.062, 0.034, 0.05, 0.05, 0.05, 0.042, 0.058, 0.036, 0.05, 0.045, 0.034][over], 0.12] : look.wear === 2 ? [0.036, 0.13] : [0.05, 0.1], under = i => pos[i * 3 + 2] < -0.01 || Math.abs(pos[i * 3]) > open + Math.max(0, pos[i * 3 + 1] - 1.2) * more, all = T; T = []; for (let i = 0; i < all.length; i += 3) if (!(under(all[i]) && under(all[i + 1]) && under(all[i + 2]))) T.push(all[i], all[i + 1], all[i + 2]); }
    const now = spread(P, null, tri), N = new Float32Array(n * 3); for (let i = 0; i < n * 3; i += 3) { const x = normal[i] + now[i] - flat[i], y = normal[i + 1] + now[i + 1] - flat[i + 1], z = normal[i + 2] + now[i + 2] - flat[i + 2], l = Math.hypot(x, y, z) || 1; N[i] = x / l; N[i + 1] = y / l; N[i + 2] = z / l; }
    put(P, N, C, T, bone, material, much, pos, F, I); return P;
  };
  const face = wear('head', 0); wear('body', 0); wear('hands', 0); wear('mouth', 3);
  for (const [name, material, colours] of dressed) wear(name, material, colours);
  eyeball(look, level, (P, N, C, T, b, m, way, eye) => put(move(P), N, C, T, b, m, null, way, eye));
  lids(level, blend(skinTone, EYEPAINT[look.paint] ? rgb(EYEPAINT[look.paint]) : look.paint === 2 ? rgb('#4a2433') : skinTone.map((v, k) => v * [0.74, 0.58, 0.54][k]), look.paint > 2 ? 0.8 : look.paint ? 0.6 : 0.4), (P, N, C, T, b, m) => put(move(P), N, C, T, b, m));
  if (look.spots && level < 2 && face) {
    const head = part('head', level), dark = blend(skinTone.map((v, i) => v * [0.62, 0.42, 0.34][i]), skinTone, 0.25);
    for (const [fx, fy, r] of FRECKLES.filter((_, i) => look.spots > 1 || i % 2)) { let best = 0, far = 9; for (let i = 0; i < head.n; ++i) if (head.pos[i * 3 + 2] > 0.05) { const d = Math.hypot(head.pos[i * 3] - fx, head.pos[i * 3 + 1] - fy); if (d < far) { far = d; best = i * 3; } } const nx = head.normal[best], ny = head.normal[best + 1], nz = head.normal[best + 2], ux = nz, uz = -nx, ul = Math.hypot(ux, uz) || 1, P = [], N = [], C = [], T = []; for (let i = 0; i < 6; ++i) { const a = i / 6 * Math.PI * 2, u = Math.cos(a) * r / ul, v = Math.sin(a) * r; P.push(face[best] + ux * u + nx * 0.0004, face[best + 1] + v + ny * 0.0004, face[best + 2] + uz * u - v * ny / Math.max(0.3, nz) + nz * 0.0004); N.push(nx, ny, nz); C.push(...dark); if (i > 1) T.push(0, i - 1, i); } put(P, N, C, T, BONE.head, 0); }
  }
  // One set of arrays, with the triangles sorted by material.
  const position = new Float32Array(points * 3), normal = new Float32Array(points * 3), color = new Float32Array(points * 3), rest = new Float32Array(points * 3), stuff = new Float32Array(points * 3), print = new Float32Array(points * 4), skinIndex = new Uint8Array(points * 4), skinWeight = new Float32Array(points * 4), groups = [], index = [];
  for (const c of chunks) { position.set(c.P, c.at * 3); normal.set(c.N, c.at * 3); color.set(c.C, c.at * 3); if (c.rest) rest.set(c.rest, c.at * 3); if (c.stuff) stuff.set(c.stuff, c.at * 3); if (c.print) print.set(c.print, c.at * 4); if (c.much) { skinIndex.set(c.bones, c.at * 4); skinWeight.set(c.much, c.at * 4); } else for (let i = 0; i < c.P.length / 3; ++i) { skinIndex[(c.at + i) * 4] = c.bones; skinWeight[(c.at + i) * 4] = 1; } }
  for (let m = 0; m < 4; ++m) { const from = index.length; for (const c of chunks) if (c.material === m) for (let i = 0; i < c.T.length; ++i) index.push(c.T[i] + c.at); if (index.length > from) groups.push({ start: from, count: index.length - from, material: m }); }
  for (let i = 1; i < points * 3; i += 3) position[i] += lift;
  let top = 0; for (let i = 1; i < points * 3; i += 3) top = Math.max(top, position[i]);
  return { position, normal, color, rest, stuff, print, skinIndex, skinWeight, index: points > 65535 ? Uint32Array.from(index) : Uint16Array.from(index), groups, joints: g.at.map(p => [p[0], p[1] + lift, p[2]]), scale: g.overall, lid: BUILT.lid + ((look.lids ?? 50) - 50) / 50 * 0.32, tilt: g.tilt, top: top * g.overall, hang: 0.075 + g.big * 0.15 + g.fit * 0.07 + Math.max(0, (look.hips ?? 50) - 50) / 50 * 0.13 + Math.max(0, g.thigh) * 0.05 + (SKIRTS.includes(look.bottom) || look.wear === 9 ? 0.06 : 0), triangles: index.length / 3 };
}
