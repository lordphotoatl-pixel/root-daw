// Draws a character without a graphics card: for the creator on such computers, and for the small heads on the floor plan.
import * as THREE from 'three';
import { Character, ready } from './character.js';
import { load } from './build.js';
import { meet } from './people.js';
import { BONE, BUILT } from './rig.js';
import { inkAt } from './prints.js'; import { work } from './fine.js'; import { STUFF } from './stuff.js';

const KEY = [-0.52, 0.55, 0.66], RIM = [0.62, 0.35, -0.7], out = new Float32Array(1024).map((_, i) => { const v = i / 1023 * 1.6; return 255 * Math.pow(Math.min(1, v * (2.51 * v + 0.35) / (v * (2.43 * v + 0.59) + 0.14)), 1 / 2.2); });
const M = new THREE.Matrix4(), scratch = { z: null };
/** Paints `one` (a Character that has been updated) on a canvas. turn: radians. view: { y, tall } in metres, the middle and height of what's shown. */
export function paint(canvas, one, { turn = 0, view = { y: 0.93, tall: 2.05 }, level = 1 } = {}) {
  const m = one.level(level), g = m.geometry, W = canvas.width, H = canvas.height, ctx = canvas.getContext('2d'), image = ctx.createImageData(W, H), px = image.data, scale = H / view.tall;
  one.group.updateMatrixWorld(true); one.skeleton.update();
  const pos = g.attributes.position.array, nor = g.attributes.normal.array, col = g.attributes.color.array, si = g.attributes.skinIndex.array, sw = g.attributes.skinWeight.array, n = pos.length / 3, bones = one.skeleton.boneMatrices, count = one.bones.length;
  // One matrix per bone, straight to the screen's directions.
  const all = new Float32Array(count * 12), t = one.group.matrixWorld.clone().invert(), spin = new THREE.Matrix4().makeRotationY(turn).multiply(t);
  for (let b = 0; b < count; ++b) { M.fromArray(bones, b * 16).premultiply(spin); const e = M.elements; for (let c = 0; c < 4; ++c) for (let r = 0; r < 3; ++r) all[b * 12 + c * 3 + r] = e[c * 4 + r]; }
  const X = new Float32Array(n), Y = new Float32Array(n), Z = new Float32Array(n), C = new Float32Array(n * 3), k = new Float32Array(12);
  for (let i = 0; i < n; ++i) {
    k.fill(0); for (let j = i * 4; j < i * 4 + 4; ++j) { const w = sw[j]; if (w) { const o = si[j] * 12; for (let q = 0; q < 12; ++q) k[q] += all[o + q] * w; } }
    const a = i * 3, x = pos[a], y = pos[a + 1], z = pos[a + 2], u = nor[a], v = nor[a + 1], w = nor[a + 2];
    X[i] = W / 2 + (k[0] * x + k[3] * y + k[6] * z + k[9]) * scale; Y[i] = H / 2 - (k[1] * x + k[4] * y + k[7] * z + k[10] - view.y) * scale; Z[i] = k[2] * x + k[5] * y + k[8] * z + k[11];
    let p = k[0] * u + k[3] * v + k[6] * w, q = k[1] * u + k[4] * v + k[7] * w, r = k[2] * u + k[5] * v + k[8] * w; const l = Math.hypot(p, q, r) || 1; p /= l; q /= l; r /= l;
    const key = Math.max(0, (p * KEY[0] + q * KEY[1] + r * KEY[2] + 0.18) / 1.18) * 0.72, back = Math.max(0, p * RIM[0] + q * RIM[1] + r * RIM[2]) * 0.55, sky = 0.25 + q * 0.1;
    C[a] = col[a] * (key + sky + back); C[a + 1] = col[a + 1] * (key * 0.95 + sky + back * 0.62); C[a + 2] = col[a + 2] * (key * 0.89 + sky * 1.05 + back * 0.6);
  }
  if (!scratch.z || scratch.z.length < W * H) scratch.z = new Float32Array(W * H); const depth = scratch.z.fill(-1e9, 0, W * H), index = g.index.array, rest = g.attributes.rest?.array, print = g.attributes.print?.array, bare = [0, 0, 0];
  for (let i = 0; i < index.length; i += 3) {
    const a = index[i], b = index[i + 1], c = index[i + 2], ax = X[a], ay = Y[a], bx = X[b], by = Y[b], cx = X[c], cy = Y[c], area = (bx - ax) * (cy - ay) - (by - ay) * (cx - ax); if (!area) continue;
    const x0 = Math.max(0, Math.ceil(Math.min(ax, bx, cx) - 0.5)), x1 = Math.min(W - 1, Math.floor(Math.max(ax, bx, cx) - 0.5)), y0 = Math.max(0, Math.ceil(Math.min(ay, by, cy) - 0.5)), y1 = Math.min(H - 1, Math.floor(Math.max(ay, by, cy) - 0.5));
    for (let y = y0; y <= y1; ++y) for (let x = x0; x <= x1; ++x) {
      const X0 = x + 0.5, Y0 = y + 0.5, wb = ((X0 - ax) * (cy - ay) - (Y0 - ay) * (cx - ax)) / area, wc = ((bx - ax) * (Y0 - ay) - (by - ay) * (X0 - ax)) / area, wa = 1 - wb - wc; if (wa < 0 || wb < 0 || wc < 0) continue;
      const z = Z[a] * wa + Z[b] * wb + Z[c] * wc, at = y * W + x; if (z <= depth[at]) continue; depth[at] = z;
      if (print && print[a * 4] && print[b * 4] && print[c * 4]) {
        const s = q => rest[a * 3 + q] * wa + rest[b * 3 + q] * wb + rest[c * 3 + q] * wc; for (let q = 0; q < 3; ++q) bare[q] = col[a * 3 + q]; const ink = inkAt(print[a * 4], print[a * 4 + 1], print[a * 4 + 2], print[a * 4 + 3], s(0), s(1), s(2), bare);
        if (ink) { const lit = bare[0] + bare[1] + bare[2] + 1e-5, shine = Math.min(1.1, ((C[a * 3] + C[a * 3 + 1] + C[a * 3 + 2]) * wa + (C[b * 3] + C[b * 3 + 1] + C[b * 3 + 2]) * wb + (C[c * 3] + C[c * 3 + 1] + C[c * 3 + 2]) * wc) / lit); for (let q = 0; q < 3; ++q) px[at * 4 + q] = out[Math.min(1023, ink[q] * shine * 640) | 0]; px[at * 4 + 3] = 255; continue; }
      }
      for (let q = 0; q < 3; ++q) px[at * 4 + q] = out[Math.min(1023, Math.max(0, (C[a * 3 + q] * wa + C[b * 3 + q] * wb + C[c * 3 + q] * wc) * 640)) | 0]; px[at * 4 + 3] = 255;
    }
  }
  ctx.putImageData(image, 0, 0);
}

/** How much each stuff shines, and how tightly. */
const SHINE = { [STUFF.skin]: [0.05, 12], [STUFF.puffer]: [0.24, 26], [STUFF.track]: [0.16, 18], [STUFF.zip]: [0.6, 30], [STUFF.shoe]: [0.16, 24], [STUFF.sole]: [0.06, 14], [STUFF.leather]: [0.28, 30], [STUFF.metal]: [1.1, 26], [STUFF.ice]: [1.5, 40], [STUFF.pearl]: [0.7, 40], [STUFF.eye]: [1, 160], [STUFF.strands]: [0.1, 14], [STUFF.plait]: [0.16, 20], [STUFF.loc]: [0.05, 10], [STUFF.curls]: [0.07, 12] }, HALF = (() => { const v = [KEY[0], KEY[1], KEY[2] + 1], l = Math.hypot(...v); return v.map(q => q / l); })();
/** Hair shines in a band across it, not in a spot: the light catches every strand where it bends towards the lamp. */
const hairBand = (u, v, w) => { const l = Math.sqrt(Math.max(1e-4, 1 - v * v)), t = (-u * v * HALF[0] + l * l * HALF[1] - w * v * HALF[2]) / l; return Math.pow(Math.max(0, 1 - t * t), 26) * Math.max(0, w * 0.7 + u * KEY[0] * 0.6 + 0.1); };
/** The same picture with every triangle, stitch and strand. It takes a while, so it works a little at a time: each next() is a few milliseconds, and the canvas changes when all of it is done. */
export function* finely(canvas, one, { turn = 0, view = { y: 0.93, tall: 2.05 } } = {}) {
  const g = one.level(0).geometry, W = canvas.width, H = canvas.height, scale = H / view.tall, dot = 1 / scale, bones = one.skeleton.boneMatrices, count = one.bones.length; one.group.updateMatrixWorld(true); one.skeleton.update();
  const of = n => g.attributes[n].array, pos = of('position'), nor = of('normal'), col = of('color'), si = of('skinIndex'), sw = of('skinWeight'), rest = of('rest'), stuff = of('stuff'), print = of('print'), index = g.index.array, n = pos.length / 3, all = new Float32Array(count * 12), spin = new THREE.Matrix4().makeRotationY(turn).multiply(one.group.matrixWorld.clone().invert());
  for (let b = 0; b < count; ++b) { M.fromArray(bones, b * 16).premultiply(spin); const e = M.elements; for (let c = 0; c < 4; ++c) for (let r = 0; r < 3; ++r) all[b * 12 + c * 3 + r] = e[c * 4 + r]; }
  let clock = performance.now(); const late = () => performance.now() - clock > 12, P = new Float32Array(n * 3), N = new Float32Array(n * 3), k = new Float32Array(12); yield; clock = performance.now();
  for (let i = 0; i < n; ++i) {
    k.fill(0); for (let j = i * 4; j < i * 4 + 4; ++j) { const w = sw[j]; if (w) { const o = si[j] * 12; for (let q = 0; q < 12; ++q) k[q] += all[o + q] * w; } }
    const a = i * 3, x = pos[a], y = pos[a + 1], z = pos[a + 2], u = nor[a], v = nor[a + 1], w = nor[a + 2]; P[a] = W / 2 + (k[0] * x + k[3] * y + k[6] * z + k[9]) * scale; P[a + 1] = H / 2 - (k[1] * x + k[4] * y + k[7] * z + k[10] - view.y) * scale; P[a + 2] = k[2] * x + k[5] * y + k[8] * z + k[11];
    N[a] = k[0] * u + k[3] * v + k[6] * w; N[a + 1] = k[1] * u + k[4] * v + k[7] * w; N[a + 2] = k[2] * u + k[5] * v + k[8] * w; if (!(i & 2047) && late()) { yield; clock = performance.now(); }
  }
  // First which triangle is in front at every dot, and where in it.
  const depth = new Float32Array(W * H).fill(-1e9), which = new Int32Array(W * H).fill(-1), inB = new Float32Array(W * H), inC = new Float32Array(W * H);
  for (let i = 0; i < index.length; i += 3) {
    const a = index[i] * 3, b = index[i + 1] * 3, c = index[i + 2] * 3, ax = P[a], ay = P[a + 1], bx = P[b], by = P[b + 1], cx = P[c], cy = P[c + 1], area = (bx - ax) * (cy - ay) - (by - ay) * (cx - ax); if (!area) continue;
    const x0 = Math.max(0, Math.ceil(Math.min(ax, bx, cx) - 0.5)), x1 = Math.min(W - 1, Math.floor(Math.max(ax, bx, cx) - 0.5)), y0 = Math.max(0, Math.ceil(Math.min(ay, by, cy) - 0.5)), y1 = Math.min(H - 1, Math.floor(Math.max(ay, by, cy) - 0.5));
    for (let y = y0; y <= y1; ++y) for (let x = x0; x <= x1; ++x) { const X = x + 0.5 - ax, Y = y + 0.5 - ay, wb = (X * (cy - ay) - Y * (cx - ax)) / area, wc = ((bx - ax) * Y - (by - ay) * X) / area; if (wb < 0 || wc < 0 || wb + wc > 1) continue; const z = P[a + 2] * (1 - wb - wc) + P[b + 2] * wb + P[c + 2] * wc, at = y * W + x; if (z > depth[at]) { depth[at] = z; which[at] = i; inB[at] = wb; inC[at] = wc; } }
    if (!(i % 6144) && late()) { yield; clock = performance.now(); }
  }
  // Then what that spot is made of: its colour, its height, and which way it faces.
  const C = new Float32Array(W * H * 3), F = new Float32Array(W * H * 3), T = new Float32Array(W * H), K = new Uint8Array(W * H), c = [0, 0, 0], ctx = canvas.getContext('2d'), image = ctx.createImageData(W, H), px = image.data;
  for (let at = 0; at < W * H; ++at) {
    if (!(at & 1023) && late()) { yield; clock = performance.now(); } const i = which[at]; if (i < 0) continue;
    const ia = index[i], ib = index[i + 1], ic = index[i + 2], a = ia * 3, b = ib * 3, d = ic * 3, wb = inB[at], wc = inC[at], wa = 1 - wb - wc, mixed = (list, q) => list[a + q] * wa + list[b + q] * wb + list[d + q] * wc;
    let u = mixed(N, 0), v = mixed(N, 1), w = mixed(N, 2); const l = (w < 0 ? -1 : 1) * Math.hypot(u, v, w) || 1; u /= l; v /= l; w /= l; F[at * 3] = u; F[at * 3 + 1] = v; F[at * 3 + 2] = w;
    for (let q = 0; q < 3; ++q) c[q] = mixed(col, q); const bare = [c[0], c[1], c[2]], x = mixed(rest, 0), y = mixed(rest, 1), z = mixed(rest, 2), kind = wa > 0.34 ? a : wb > wc ? b : d; K[at] = stuff[kind] + 0.5;
    T[at] = work(stuff[kind], mixed(stuff, 1), mixed(stuff, 2), x, y, z, u, dot * (1 + 0.8 * (1 - w)), c);
    const p = ia * 4; if (print[p] && print[ib * 4] && print[ic * 4]) { const ink = inkAt(print[p], print[p + 1], print[p + 2], print[p + 3], x, y, z, bare); if (ink) for (let q = 0; q < 3; ++q) c[q] = ink[q]; }
    C[at * 3] = c[0]; C[at * 3 + 1] = c[1]; C[at * 3 + 2] = c[2];
  }
  // Last the light: it catches on whatever stands up, and little gets into corners.
  const near = Math.max(2, Math.round(0.012 * scale)), wide = Math.round(0.034 * scale), ROUND = [0, 1, 2, 3, 4, 5, 6, 7].map(i => [Math.cos(i * 0.785 + 0.3), Math.sin(i * 0.785 + 0.3)]);
  for (let y = 0; y < H; ++y) { if (late()) { yield; clock = performance.now(); } for (let x = 0; x < W; ++x) {
    const at = y * W + x; if (which[at] < 0) continue; let u = F[at * 3], v = F[at * 3 + 1], w = F[at * 3 + 2]; const z = depth[at], kind = K[at], flat = Math.max(0.3, w);
    const rise = by => { const o = at + by; return which[o] >= 0 && K[o] === kind && Math.abs(depth[o] - z) < dot * 5 ? T[o] - T[at] : NaN; }, slope = (p, m) => { const a = rise(p), b = -rise(m), s = a !== a ? b !== b ? 0 : b : b !== b ? a : (a + b) / 2, most = dot * 0.8; return Math.max(-most, Math.min(most, s)) / dot; };
    if (x && y && x < W - 1 && y < H - 1) { const sx = slope(1, -1), sy = slope(-W, W); u -= sx * flat; v -= sy * flat; const l = Math.hypot(u, v, w) || 1; u /= l; v /= l; w /= l; }
    let shut = 0; for (let i = 0; i < 16; ++i) { const [p, q] = ROUND[i & 7], r = i < 8 ? near : wide, X = x + Math.round(p * r), Y = y + Math.round(q * r); if (X < 0 || Y < 0 || X >= W || Y >= H) continue; const o = depth[Y * W + X] - z - (F[at * 3] * -p + F[at * 3 + 1] * q) * r * dot / flat; if (o > 0.004 && o < 0.16) shut += Math.min(1, o / (r * dot)) * (1 - o / 0.16); }
    const open = 1 - Math.min(0.62, shut * 0.085), key = Math.max(0, (u * KEY[0] + v * KEY[1] + w * KEY[2] + 0.14) / 1.14) * 0.78 * (0.45 + 0.55 * open), back = Math.max(0, u * RIM[0] + v * RIM[1] + w * RIM[2]) * 0.55, sky = (0.25 + v * 0.11) * open, [much, tight] = SHINE[kind] ?? [0.02, 8], glint = much * Math.pow(Math.max(0, u * HALF[0] + v * HALF[1] + w * HALF[2]), tight) * open, band = kind === STUFF.strands ? hairBand(u, v, w) * open : 0, own = kind === STUFF.metal || kind === STUFF.strands || kind === STUFF.plait;
    for (let q = 0; q < 3; ++q) { const m = C[at * 3 + q], light = q === 0 ? key + sky + back : q === 1 ? key * 0.95 + sky + back * 0.62 : key * 0.89 + sky * 1.05 + back * 0.6; px[at * 4 + q] = out[Math.min(1023, Math.max(0, (m * light + glint * (own ? m * 1.3 + 0.08 : 0.55) + band * (m * 0.9 + 0.05)) * 640)) | 0]; } px[at * 4 + 3] = 255;
  } }
  if (canvas.width === W && canvas.height === H) ctx.putImageData(image, 0, 0);
}

const heads = new Map(), queue = []; let busy = false;
/** A small picture of someone's head and shoulders as a canvas, or null until it's ready. Kept, and made one at a time so the sound isn't held up. */
export function headOf(look, size = 96) {
  const key = JSON.stringify(look), had = heads.get(key); if (had !== undefined) return had;
  heads.set(key, null); if (heads.size > 60) for (const [k, v] of heads) { if (v && k !== key) { heads.delete(k); break; } }
  queue.push([key, look, size]); if (!busy) { busy = true; load().then(next, () => { busy = false; }); } return null;
}
function next() {
  const job = queue.shift(); if (!job) { busy = false; return; }
  const [key, look, size] = job, one = new Character(look), big = document.createElement('canvas'), small = document.createElement('canvas'); big.width = big.height = size * 2; small.width = small.height = size;
  if (!one.levels[1]) { one.dispose(); Promise.all([load(), meet(look.who)]).then(() => { queue.unshift(job); next(); }, next); return; }
  one.blinkAt = 9; one.shown = 1; one.update(0.05, 20); const y = headHeight(one), view = { turn: 0.25, view: { y: y + 0.03 * headSize(one), tall: 0.42 * headSize(one) } }, steps = look.who ? null : finely(big, one, view);
  if (!steps) paint(big, one, view); else { const more = () => { if (!steps.next().done) setTimeout(more, 8); else done(); }; more(); return; } done();
  function done() {
  const g = small.getContext('2d'); g.imageSmoothingQuality = 'high'; g.drawImage(big, 0, 0, size, size); heads.set(key, small); one.dispose(); setTimeout(next, 30);
  }
}
/** How high the middle of the face is, in metres. */
/** How much bigger than life this head is. */
export const headSize = one => one.look.who ? 1 : 1 + BUILT.head;
export const headHeight = one => ready(one.look) && one.joints ? (one.joints[BONE.head][1] + 0.075 * headSize(one)) * one.scale : 1.6;
