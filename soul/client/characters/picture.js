// Draws a character without a graphics card: for the creator on such computers, and for the small heads on the floor plan.
import * as THREE from 'three';
import { Character, ready } from './character.js';
import { load } from './build.js';
import { meet } from './people.js';
import { BONE, ARTS, artOf } from './rig.js';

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
  if (!scratch.z || scratch.z.length < W * H) scratch.z = new Float32Array(W * H); const depth = scratch.z.fill(-1e9, 0, W * H), index = g.index.array;
  for (let i = 0; i < index.length; i += 3) {
    const a = index[i], b = index[i + 1], c = index[i + 2], ax = X[a], ay = Y[a], bx = X[b], by = Y[b], cx = X[c], cy = Y[c], area = (bx - ax) * (cy - ay) - (by - ay) * (cx - ax); if (!area) continue;
    const x0 = Math.max(0, Math.ceil(Math.min(ax, bx, cx) - 0.5)), x1 = Math.min(W - 1, Math.floor(Math.max(ax, bx, cx) - 0.5)), y0 = Math.max(0, Math.ceil(Math.min(ay, by, cy) - 0.5)), y1 = Math.min(H - 1, Math.floor(Math.max(ay, by, cy) - 0.5));
    for (let y = y0; y <= y1; ++y) for (let x = x0; x <= x1; ++x) {
      const X0 = x + 0.5, Y0 = y + 0.5, wb = ((X0 - ax) * (cy - ay) - (Y0 - ay) * (cx - ax)) / area, wc = ((bx - ax) * (Y0 - ay) - (by - ay) * (X0 - ax)) / area, wa = 1 - wb - wc; if (wa < 0 || wb < 0 || wc < 0) continue;
      const z = Z[a] * wa + Z[b] * wb + Z[c] * wc, at = y * W + x; if (z <= depth[at]) continue; depth[at] = z;
      for (let q = 0; q < 3; ++q) px[at * 4 + q] = out[Math.min(1023, Math.max(0, (C[a * 3 + q] * wa + C[b * 3 + q] * wb + C[c * 3 + q] * wc) * 640)) | 0]; px[at * 4 + 3] = 255;
    }
  }
  ctx.putImageData(image, 0, 0);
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
  one.blinkAt = 9; one.shown = 1; one.update(0.05, 9); const y = headHeight(one); paint(big, one, { turn: 0.25, view: { y: y + 0.03 * headSize(one), tall: 0.42 * headSize(one) } });
  const g = small.getContext('2d'); g.imageSmoothingQuality = 'high'; g.drawImage(big, 0, 0, size, size); heads.set(key, small); one.dispose(); setTimeout(next, 30);
}
/** How high the middle of the face is, in metres. */
/** How much bigger than life this head is. */
export const headSize = one => one.look.who ? 1 : 1 + (ARTS[artOf(one.look)]?.head ?? 0);
export const headHeight = one => ready(one.look) && one.joints ? (one.joints[BONE.head][1] + 0.075 * headSize(one)) * one.scale : 1.6;
