// Puts one character together from its look: plain arrays, no graphics card and no three.js needed.
import { EYE, EYE_R, OPEN, opening, BONE, weigh, place, shapeOf, ARTS, artOf } from './rig.js';
import { PARTS } from './look.js';
import { stuffOf } from './clay.js';
export const MATERIALS = ['skin', 'cloth', 'hair', 'shiny'];
let shapes = null, wears = [], loading = null;
/** Gets the sculpted parts, once. Everything else here needs them. */
export const load = () => loading ??= import('./shapes.js').then(async m => {
  const text = atob(m.default), packed = new Uint8Array(text.length); for (let i = 0; i < text.length; ++i) packed[i] = text.charCodeAt(i);
  const all = new Uint8Array(await new Response(new Blob([packed]).stream().pipeThrough(new DecompressionStream('deflate-raw'))).arrayBuffer());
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
  const [n, t] = new Uint32Array(buffer, from, 2), box = new Float32Array(buffer, from + 8, 6), hides = name === 'body' || name === 'hands', raw = new Uint16Array(buffer, from + 32, n * 3), pos = new Float32Array(n * 3), normal = new Float32Array(n * 3);
  let o = from + 32 + n * 6; const tri = new Uint16Array(buffer, o, t); o += t * 2; if (o % 4) o += 2;
  let hide = null; if (hides) { hide = new Uint32Array(buffer, o, n); o += n * 4; }
  const oct = new Int8Array(buffer, o, n * 2), shade = new Uint8Array(buffer, o + n * 2, n), tag = new Uint8Array(buffer, o + n * 3, n);
  for (let i = 0; i < n * 3; ++i) pos[i] = box[i % 3] + raw[i] / 65535 * (box[3 + i % 3] - box[i % 3]);
  for (let i = 0; i < n; ++i) { let x = oct[i * 2] / 127, y = oct[i * 2 + 1] / 127; const z = 1 - Math.abs(x) - Math.abs(y); if (z < 0) [x, y] = [(1 - Math.abs(y)) * Math.sign(x || 1), (1 - Math.abs(x)) * Math.sign(y || 1)]; const l = Math.hypot(x, y, z); normal[i * 3] = x / l; normal[i * 3 + 1] = y / l; normal[i * 3 + 2] = z / l; }
  const kind = KIND(name), bone = new Uint8Array(n * 4), much = new Float32Array(n * 4), w = [];
  for (let i = 0; i < n; ++i) {
    weigh(pos[i * 3], pos[i * 3 + 1], pos[i * 3 + 2], kind, w);
    const best = []; for (let k = 0; k < w.length; k += 2) { const same = best.find(b => b[0] === w[k]); if (same) same[1] += w[k + 1]; else best.push([w[k], w[k + 1]]); }
    // A collar stays with the neck, however big the head is.
    if (name.startsWith('top.') || /^extra\.(chain|cuban|medallion|layers)/.test(name)) for (const b of best) if (b[0] === BONE.head || b[0] === BONE.jaw) b[0] = BONE.neck;
    best.sort((a, b) => b[1] - a[1]); best.length = Math.min(4, best.length); const sum = best.reduce((s, b) => s + b[1], 0); best.forEach(([b, q], k) => { bone[i * 4 + k] = b; much[i * 4 + k] = q / sum; });
  }
  kept.set(id, p = { n, pos, normal, shade, tag, tri, hide, bone, much, kind, flat: spread(pos, normal, tri) });
  return p;
}
const KIND = n => n === 'mouth' ? 'mouth' : n.startsWith('hair.') ? 'hair' : n.startsWith('beard.') ? 'head' : n.startsWith('brows.') ? 'brow' : n === 'lashes' ? 'lid' : /^extra\.(round|square|shades|studs|hoops|headphones|diamonds)/.test(n) ? BONE.head : n === 'bottom.skirt' ? 'skirt' : n === 'top.dress' ? 'dress' : 'body';
/** Each point's direction as its triangles see it. */
function spread(pos, _, tri) { const out = new Float32Array(pos.length); for (let i = 0; i < tri.length; i += 3) { const a = tri[i] * 3, b = tri[i + 1] * 3, c = tri[i + 2] * 3, ux = pos[b] - pos[a], uy = pos[b + 1] - pos[a + 1], uz = pos[b + 2] - pos[a + 2], vx = pos[c] - pos[a], vy = pos[c + 1] - pos[a + 1], vz = pos[c + 2] - pos[a + 2], x = uy * vz - uz * vy, y = uz * vx - ux * vz, z = ux * vy - uy * vx; for (const v of [a, b, c]) { out[v] += x; out[v + 1] += y; out[v + 2] += z; } } for (let i = 0; i < out.length; i += 3) { const l = Math.hypot(out[i], out[i + 1], out[i + 2]) || 1; out[i] /= l; out[i + 1] /= l; out[i + 2] /= l; } return out; }

const WHITE = rgb('#efeeea'), BLACK = rgb('#17181c'), METALS = ['#e2ab45', '#d6dbe2', '#df9478'], PINK = rgb('#b4585c');
/** What to wear: [part, material, colours by tag]. */
function outfit(look) {
  const list = [], add = (name, material, colour) => list.push([name, material, colour]), tags = (main, second) => { const c = rgb(main), l = c[0] * 0.3 + c[1] * 0.6 + c[2] * 0.1; return [c, l < 0.03 ? blend(c, [0.35, 0.36, 0.4], 0.12) : c.map(v => v * 0.62), WHITE, BLACK, second ? rgb(second) : WHITE, metal, PINK]; }, metal = rgb(METALS[look.metal ?? 0]);
  const hair = PARTS.style[look.style], beard = PARTS.beard[look.beard], glasses = PARTS.glasses[look.glasses], ear = PARTS.ear[look.ear], top = PARTS.wear[look.wear], dress = top === 'dress';
  add(`top.${top}`, 1, tags(look.top, look.extra)); if (!dress || look.bottom === 6) add(`bottom.${PARTS.bottom[look.bottom]}`, 1, tags(look.legs, look.extra)); add(`shoes.${PARTS.shoe[look.shoe]}`, 1, tags(look.shoes, look.extra));
  if (hair) add(`hair.${hair}`, 2, tags(look.hair, look.extra)); if (beard) add(`beard.${beard}`, 2, tags(look.hair)); add(`brows.${PARTS.brow[look.brow]}`, 2, tags(look.hair).map(c => { const l = c[0] * 0.3 + c[1] * 0.6 + c[2] * 0.1; return l > 0.12 ? blend(c, rgb('#3b2417'), 0.8) : c; })); if (look.lash) add('lashes', 2, tags('#17120f').map(() => rgb('#140f0e')));
  if (glasses) add(`extra.${glasses}`, 3, tags('#17181c', look.extra)); if (ear && hair !== 'hijab') add(`extra.${ear}`, 3, tags(METALS[look.metal ?? 0])); if (look.cans) add('extra.headphones', 3, tags('#17181c', look.extra)); if (look.chain && hair !== 'hijab') add(`extra.${PARTS.chain[look.chain]}`, 3, tags(METALS[look.metal ?? 0]));
  if (look.wrist & 1) add('extra.watch', 3, tags(METALS[look.metal ?? 0])); if (look.wrist & 2) add('extra.bracelets', 3, tags(METALS[look.metal ?? 0]));
  return list;
}

const LASH = rgb('#1d1210');
/** Skin is never one flat colour: warmer cheeks, nose, ears and knuckles, lips, make-up, a shaved shadow. */
function skinPaint(look, g) {
  const skin = rgb(look.skin), light = skin[0] * 0.3 + skin[1] * 0.6 + skin[2] * 0.1, flush = [Math.min(1, skin[0] * 1.02), skin[1] * (0.56 + 0.3 * (1 - light)), skin[2] * (0.52 + 0.3 * (1 - light))], deep = skin.map((v, i) => v * [0.74, 0.6, 0.56][i]);
  const natural = blend(flush, rgb('#a8434a'), 0.16 + light * 0.22), lips = look.paint === 2 ? blend(rgb('#b3203a'), skin, 0.12) : look.paint === 1 ? blend(natural, rgb('#c4525c'), 0.42) : blend(natural, skin, 0.22 + (1 - g.f) * 0.1);
  const shadow = look.paint === 2 ? blend(deep, rgb('#4a2433'), 0.6) : look.paint === 1 ? blend(skin, deep, 0.75) : blend(skin, deep, 0.35), hair = rgb(look.hair), stubble = look.beard === 1 ? 0.42 : look.beard > 1 ? 0.22 : 0, fade = look.style === 22 || look.style === 23 || look.style === 25, buzz = look.style === 16 ? 0.55 : fade ? 0.82 : 0, blush = (look.paint ? 0.6 : 0.42) * (1 + (ARTS[artOf(look)]?.blush ?? 0));
  return (x, y, z) => {
    const X = Math.abs(x); let c = skin;
    if (y > 1.45 && X < 0.2) {
      const warm = Math.min(1, bump(X, y, z, 0.056, 1.563, 0.075, 0.046) * blush * 1.5 + bump(x, y, z, 0, 1.566, 0.118, 0.027) * 0.62 + step(0.092, 0.104, X) * step(1.55, 1.565, y) * 0.5 + bump(x, y, z, 0, 1.497, 0.085, 0.03) * 0.2); c = blend(c, flush, warm);
      if (z > 0.05) {
        const e = Math.hypot((X - EYE[0]) / 0.038, (y - EYE[1] - 0.005) / 0.033); if (e < 1.25 && y > EYE[1] - 0.004) c = blend(c, shadow, step(1.25, 0.72, e) * step(EYE[1] - 0.004, EYE[1] + 0.012, y));
        const rim = Math.hypot(...opening(X - EYE[0], y - EYE[1])); if (rim < 1.25) c = blend(c, deep, step(1.24, 1.0, rim) * 0.75);
        const curve = 1.5298 + X * X * 9.5, upper = y > curve, h = upper ? 0.0152 * (1 - (X / 0.037) ** 2) - Math.exp(-((x / 0.005) ** 2)) * 0.0024 : 0.0182 * (1 - (X / 0.034) ** 2), m = Math.abs(y - curve) / Math.max(0.0008, h); if (X < 0.036 && z > 0.072) c = blend(c, upper ? lips.map(v => v * 0.86) : lips, step(1.15, 0.72, m));
        if (z < 0.082 && Math.abs(y - 1.531) < 0.012 && X < 0.03) c = [0.05, 0.012, 0.014];
      }
      if (stubble) { const area = Math.max(y - 1.552 - Math.max(0, X - 0.045) * 1.4, 0.008 - z, 1.462 - y), lip = Math.hypot(x / 0.031, (y - 1.5295) / 0.019); c = blend(c, hair, stubble * step(0.004, -0.018, area) * step(0.95, 1.25, lip)); }
      if (buzz) { const back = y > 1.66 ? 0.07 : 0.04; c = blend(c, hair, buzz * (fade ? step(1.575, 1.66, y) : 1) * step(0.006, -0.012, Math.max(Math.min(1.693 - X * X * 4.2 - y, z - back), 1.535 - y))); }
    } else if (X > 0.5) c = blend(c, flush, step(0.6, 0.66, X) * 0.4);
    return c;
  };
}
/** An eyeball: rings of colour round where it looks. */
function eyeball(look, level, put) {
  const iris = rgb(look.eyes), rings = [[0, 'p'], [0.21, 'p'], [0.225, 'i'], [0.38, 'm'], [0.53, 'o'], [0.58, 'r'], [0.605, 'w'], [0.8, 'w'], [1.35, 'w'], [1.75, 's']], sides = [28, 16, 10][level], tint = { p: [0.004, 0.004, 0.005], i: iris.map(v => v * 1.15), m: iris.map(v => v * 1.6 + 0.012), o: iris.map(v => v * 0.62), r: iris.map(v => v * 0.16), w: [0.86, 0.84, 0.82], s: [0.72, 0.62, 0.6] };
  for (const s of [1, -1]) {
    const pos = [], normal = [], colour = [], tri = [];
    rings.forEach(([a, k]) => { for (let i = 0; i < sides; ++i) { const t = i / sides * Math.PI * 2, x = Math.cos(t) * Math.sin(a), y = Math.sin(t) * Math.sin(a), z = Math.cos(a); pos.push(s * EYE[0] + x * EYE_R, EYE[1] + y * EYE_R, EYE[2] + z * EYE_R); normal.push(x, y, z); let c = tint[k]; if ('imo'.includes(k)) { const q = 1.12 - Math.sin(t) * 0.42 + (i % 2 ? 0.12 : -0.06); c = c.map(v => v * q); } if (k === 'w') { const q = 1 - step(0.2, 0.9, y / Math.sin(Math.max(a, 0.5))) * 0.3; c = c.map(v => v * q); } colour.push(...c); } });
    for (let r = 0; r + 1 < rings.length; ++r) for (let i = 0; i < sides; ++i) { const j = (i + 1) % sides, a = r * sides + i, b = r * sides + j, c = a + sides, d = b + sides; tri.push(a, c, d, a, d, b); }
    put(pos, normal, colour, tri, BONE[s > 0 ? 'eyeL' : 'eyeR'], 3);
    // The light everyone has in their eyes.
    if (level < 2) for (const [ox, oy, r, v] of [[0.0052, 0.0066, 0.0031, 2.6], [-0.0055, -0.006, 0.0014, 0.9]]) { const p = [], n = [], c = [], q = [], R = EYE_R + 0.0004, ring = 10; for (let i = 0; i <= ring; ++i) { const a = i / ring * Math.PI * 2, x = ox + (i === ring ? 0 : Math.cos(a) * r), y = oy + (i === ring ? 0 : Math.sin(a) * r * 1.15), z = Math.sqrt(R * R - x * x - y * y); p.push(s * EYE[0] + x, EYE[1] + y, EYE[2] + z); n.push(x / R, y / R, z / R); c.push(v, v, v); } for (let i = 0; i < ring; ++i) q.push(ring, i, (i + 1) % ring); put(p, n, c, q, BONE.head, 3); }
  }
}
/** The upper lids: thick pieces of clay that slide down over the eyes from behind the skin. */
function lids(level, colour, put) {
  const round = [26, 14, 8][level], up = [6, 4, 3][level], thick = OPEN.lid, edge = level ? [[0.0006, 0.35], [thick, 0.02]] : [[0.0006, 0.35], [0.0011, -0.0016], [thick * 0.5, -0.0026], [thick - 0.0006, -0.0013], [thick, 0.0006]];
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
const FRECKLES = Array.from({ length: 46 }, (_, i) => { const a = i * 2.39996, r = Math.sqrt((i % 23 + 0.5) / 23) * 0.024, s = i < 23 ? 1 : -1; return [s * (0.038 + Math.cos(a) * r * 1.15), 1.571 + Math.sin(a) * r * 0.62, 0.0007 + (i * 7 % 5) * 0.00011]; });

/** Everything for drawing one character: arrays per point, triangles by material, and the bones where this body has them. */
export function build(look, level = 0) {
  const g = shapeOf(look), dressed = outfit(look), bits = dressed.reduce((b, [n]) => { const i = wears.indexOf(n); return i < 0 ? b : b | (1 << i); }, 0) >>> 0, paint = skinPaint(look, g), lift = { low: 0.028, high: 0.028, boots: 0.03, slides: 0.024, chunky: 0.04 }[PARTS.shoe[look.shoe]];
  const chunks = [], skinTone = rgb(look.skin); let points = 0;
  const o = [0, 0, 0], w = [];
  const put = (P, N, C, T, bones, material, much, rest, stuff) => { chunks.push({ P, N, C, T, bones, material, much, rest, stuff, at: points }); points += P.length / 3; };
  const move = P => { for (let i = 0; i < P.length; i += 3) { const s = P[i] > 0 ? 'L' : 'R', b = g.at[BONE['eye' + s]], e = EYE[0] * (s === 'L' ? 1 : -1), k = g.k[BONE.head][0] * g.eye; P[i] = b[0] + (P[i] - e) * k; P[i + 1] = b[1] + (P[i + 1] - EYE[1]) * k; P[i + 2] = b[2] + (P[i + 2] - EYE[2]) * k; } return P; };
  const wear = (name, material, colours) => {
    const p = part(name, level); if (!p) return;
    const tucked = name.startsWith('top.') && look.bottom === 5 && ![2, 6, 7, 9, 10, 11, 12].includes(look.wear);      // into the skirt
    const { n, pos, normal, shade, tag, tri, bone, much, flat } = p, P = new Float32Array(n * 3), C = new Float32Array(n * 3), F = new Float32Array(n * 3), kind = p.kind === 'hair' || p.kind === 'brow' || p.kind === 'lid' || p.kind === BONE.head || p.kind === 'mouth' || name.startsWith('beard') ? (p.kind === 'hair' ? 'hair' : 'head') : 'body'; let hide = p.hide;
    for (let i = 0; i < n; ++i) {
      const a = i * 3; let x = pos[a], y = pos[a + 1], z = pos[a + 2]; w.length = 0; for (let k = 0; k < 4; ++k) if (much[i * 4 + k]) w.push(bone[i * 4 + k], much[i * 4 + k]);
      if (tucked && Math.abs(x) < 0.26 && y < 1.07) { y = Math.max(y, 0.99); const q = 1 - 0.2 * Math.min(1, (1.07 - y) / 0.08); x *= q; z *= q; }
      F.set(stuffOf(name, tag[i], pos[a + 1]), a); place(x, y, z, w, g, kind, o); P[a] = o[0]; P[a + 1] = o[1]; P[a + 2] = o[2];
      let c = colours ? colours[tag[i]] : paint(x, y, z), q = shade[i] / 255;
      if (name === 'mouth') c = tag[i] === 2 ? look.grill ? rgb(METALS[look.metal ?? 0]) : [0.78, 0.75, 0.7] : PINK;
      // Shade on skin is warm, not grey.
      if (material === 0) { C[a] = c[0] * (0.35 + 0.65 * q); C[a + 1] = c[1] * (0.16 + 0.84 * q); C[a + 2] = c[2] * (0.12 + 0.88 * q); } else { C[a] = c[0] * q; C[a + 1] = c[1] * q; C[a + 2] = c[2] * q; }
      if (F[a] === 1) F[a + 1] = g.face.lines;
    }
    if (name === 'body' && look.shoe !== 3) { hide = hide.slice(); for (let i = 0; i < n; ++i) if (pos[i * 3 + 1] < 0.078) hide[i] = -1 >>> 0; }      // feet are inside the shoes
    let T = tri; if (hide && bits) { T = []; for (let i = 0; i < tri.length; i += 3) if (!((hide[tri[i]] & bits) && (hide[tri[i + 1]] & bits) && (hide[tri[i + 2]] & bits))) T.push(tri[i], tri[i + 1], tri[i + 2]); }
    // Under an open jacket, a chain goes in behind the zip.
    if (/^extra\.(chain|cuban|medallion|layers)/.test(name) && (look.wear === 2 || look.wear === 11)) { const [open, more] = look.wear === 2 ? [0.036, 0.13] : [0.05, 0.1], under = i => Math.abs(pos[i * 3]) > open + Math.max(0, pos[i * 3 + 1] - 1.2) * more, all = T; T = []; for (let i = 0; i < all.length; i += 3) if (!(under(all[i]) && under(all[i + 1]) && under(all[i + 2]))) T.push(all[i], all[i + 1], all[i + 2]); }
    const now = spread(P, null, tri), N = new Float32Array(n * 3); for (let i = 0; i < n * 3; i += 3) { const x = normal[i] + now[i] - flat[i], y = normal[i + 1] + now[i + 1] - flat[i + 1], z = normal[i + 2] + now[i + 2] - flat[i + 2], l = Math.hypot(x, y, z) || 1; N[i] = x / l; N[i + 1] = y / l; N[i + 2] = z / l; }
    put(P, N, C, T, bone, material, much, pos, F); return P;
  };
  const face = wear('head', 0); wear('body', 0); wear('hands', 0); wear('mouth', 3);
  for (const [name, material, colours] of dressed) wear(name, material, colours);
  eyeball(look, level, (P, N, C, T, b, m) => put(move(P), N, C, T, b, m));
  lids(level, blend(skinTone, look.paint === 2 ? rgb('#4a2433') : skinTone.map((v, k) => v * [0.74, 0.58, 0.54][k]), look.paint ? 0.6 : 0.4), (P, N, C, T, b, m) => put(move(P), N, C, T, b, m));
  if (look.spots && level < 2 && face) {
    const head = part('head', level), dark = blend(skinTone.map((v, i) => v * [0.62, 0.42, 0.34][i]), skinTone, 0.25);
    for (const [fx, fy, r] of FRECKLES.filter((_, i) => look.spots > 1 || i % 2)) { let best = 0, far = 9; for (let i = 0; i < head.n; ++i) if (head.pos[i * 3 + 2] > 0.05) { const d = Math.hypot(head.pos[i * 3] - fx, head.pos[i * 3 + 1] - fy); if (d < far) { far = d; best = i * 3; } } const nx = head.normal[best], ny = head.normal[best + 1], nz = head.normal[best + 2], ux = nz, uz = -nx, ul = Math.hypot(ux, uz) || 1, P = [], N = [], C = [], T = []; for (let i = 0; i < 6; ++i) { const a = i / 6 * Math.PI * 2, u = Math.cos(a) * r / ul, v = Math.sin(a) * r; P.push(face[best] + ux * u + nx * 0.0004, face[best + 1] + v + ny * 0.0004, face[best + 2] + uz * u - v * ny / Math.max(0.3, nz) + nz * 0.0004); N.push(nx, ny, nz); C.push(...dark); if (i > 1) T.push(0, i - 1, i); } put(P, N, C, T, BONE.head, 0); }
  }
  // One set of arrays, with the triangles sorted by material.
  const position = new Float32Array(points * 3), normal = new Float32Array(points * 3), color = new Float32Array(points * 3), rest = new Float32Array(points * 3), stuff = new Float32Array(points * 3), skinIndex = new Uint8Array(points * 4), skinWeight = new Float32Array(points * 4), groups = [], index = [];
  for (const c of chunks) { position.set(c.P, c.at * 3); normal.set(c.N, c.at * 3); color.set(c.C, c.at * 3); if (c.rest) rest.set(c.rest, c.at * 3); if (c.stuff) stuff.set(c.stuff, c.at * 3); if (c.much) { skinIndex.set(c.bones, c.at * 4); skinWeight.set(c.much, c.at * 4); } else for (let i = 0; i < c.P.length / 3; ++i) { skinIndex[(c.at + i) * 4] = c.bones; skinWeight[(c.at + i) * 4] = 1; } }
  for (let m = 0; m < 4; ++m) { const from = index.length; for (const c of chunks) if (c.material === m) for (let i = 0; i < c.T.length; ++i) index.push(c.T[i] + c.at); if (index.length > from) groups.push({ start: from, count: index.length - from, material: m }); }
  for (let i = 1; i < points * 3; i += 3) position[i] += lift;
  let top = 0; for (let i = 1; i < points * 3; i += 3) top = Math.max(top, position[i]);
  return { position, normal, color, rest, stuff, skinIndex, skinWeight, index: points > 65535 ? Uint32Array.from(index) : Uint16Array.from(index), groups, joints: g.at.map(p => [p[0], p[1] + lift, p[2]]), scale: g.overall, lid: (ARTS[artOf(look)]?.lid ?? 0) + (ARTS[artOf(look)]?.lid ? ((look.lids ?? 50) - 50) / 50 * 0.3 : 0), top: top * g.overall, hang: 0.07 + g.big * 0.2 + g.fit * 0.07, triangles: index.length / 3 };
}
