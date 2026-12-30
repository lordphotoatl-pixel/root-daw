// Soft shadows, worked out properly: from every hand's breadth of floor, wall and ceiling, rays go out in all directions and bring back the light they find.
// It happens once for each room, in the background, on processors that have nothing better to do.
import * as THREE from 'three';

/** Runs by itself in a worker, so it may use nothing from outside. */
function tracer() {
  let P, box, kids, C, lights, sh, sky, W, D, H, stack = new Int32Array(96), order, seed = 1;
  const rnd = () => { seed = (seed + 0x6d2b79f5) | 0; let t = Math.imul(seed ^ (seed >>> 15), 1 | seed); t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t; return ((t ^ (t >>> 14)) >>> 0) / 4294967296; };
  function grow() { // A tree of boxes round the triangles.
    const n = P.length / 9, mid = new Float32Array(n * 3); order = new Uint32Array(n); for (let i = 0; i < n; ++i) { order[i] = i; for (let k = 0; k < 3; ++k) mid[i * 3 + k] = (P[i * 9 + k] + P[i * 9 + 3 + k] + P[i * 9 + 6 + k]) / 3; }
    const nodes = []; const make = (from, to) => {
      const at = nodes.length, lo = [1e9, 1e9, 1e9], hi = [-1e9, -1e9, -1e9], a = [1e9, 1e9, 1e9], b = [-1e9, -1e9, -1e9]; nodes.push(null);
      for (let i = from; i < to; ++i) { const t = order[i]; for (let k = 0; k < 3; ++k) { for (let v = 0; v < 3; ++v) { const q = P[t * 9 + v * 3 + k]; if (q < lo[k]) lo[k] = q; if (q > hi[k]) hi[k] = q; } const m = mid[t * 3 + k]; if (m < a[k]) a[k] = m; if (m > b[k]) b[k] = m; } }
      const e = [b[0] - a[0], b[1] - a[1], b[2] - a[2]], axis = e[0] > e[1] && e[0] > e[2] ? 0 : e[1] > e[2] ? 1 : 2;
      if (to - from <= 5 || e[axis] < 1e-6) { nodes[at] = { lo, hi, a: from, b: to - from, leaf: true }; return at; }
      const half = a[axis] + e[axis] / 2; let i = from, j = to - 1; while (i <= j) { if (mid[order[i] * 3 + axis] < half) ++i; else { const s = order[i]; order[i] = order[j]; order[j--] = s; } }
      if (i === from || i === to) i = (from + to) >> 1; const l = make(from, i), r = make(i, to); nodes[at] = { lo, hi, a: l, b: r, leaf: false }; return at;
    }; make(0, n);
    box = new Float32Array(nodes.length * 6); kids = new Int32Array(nodes.length * 2); nodes.forEach((q, i) => { box.set(q.lo, i * 6); box.set(q.hi, i * 6 + 3); kids[i * 2] = q.leaf ? -1 - q.a : q.a; kids[i * 2 + 1] = q.b; });
  }
  let hit = -1, far = 0;
  /** The first triangle on the way, or with `any` just whether there is one. */
  function shoot(ox, oy, oz, dx, dy, dz, reach, any) {
    const ix = 1 / (dx || 1e-9), iy = 1 / (dy || 1e-9), iz = 1 / (dz || 1e-9); hit = -1; far = reach; let n = 0; stack[n++] = 0;
    while (n) { const q = stack[--n], b = q * 6; let a0 = (box[b] - ox) * ix, a1 = (box[b + 3] - ox) * ix, t; if (a0 > a1) { t = a0; a0 = a1; a1 = t; } let b0 = (box[b + 1] - oy) * iy, b1 = (box[b + 4] - oy) * iy; if (b0 > b1) { t = b0; b0 = b1; b1 = t; } let c0 = (box[b + 2] - oz) * iz, c1 = (box[b + 5] - oz) * iz; if (c0 > c1) { t = c0; c0 = c1; c1 = t; }
      if (Math.max(a0, b0, c0, 0) > Math.min(a1, b1, c1, far)) continue;
      const l = kids[q * 2]; if (l >= 0) { stack[n++] = l; stack[n++] = kids[q * 2 + 1]; continue; }
      for (let i = -1 - l, end = i + kids[q * 2 + 1]; i < end; ++i) { const p = order[i] * 9, x = P[p], y = P[p + 1], z = P[p + 2], e1x = P[p + 3] - x, e1y = P[p + 4] - y, e1z = P[p + 5] - z, e2x = P[p + 6] - x, e2y = P[p + 7] - y, e2z = P[p + 8] - z, hx = dy * e2z - dz * e2y, hy = dz * e2x - dx * e2z, hz = dx * e2y - dy * e2x, det = e1x * hx + e1y * hy + e1z * hz; if (det > -1e-10 && det < 1e-10) continue;
        const f = 1 / det, sx = ox - x, sy = oy - y, sz = oz - z, u = f * (sx * hx + sy * hy + sz * hz); if (u < 0 || u > 1) continue; const qx = sy * e1z - sz * e1y, qy = sz * e1x - sx * e1z, qz = sx * e1y - sy * e1x, v = f * (dx * qx + dy * qy + dz * qz); if (v < 0 || u + v > 1) continue; const s = f * (e2x * qx + e2y * qy + e2z * qz); if (s > 0.002 && s < far) { far = s; hit = order[i]; if (any) return true; } } }
    return hit >= 0;
  }
  /** What a lamp gives a spot that faces n, before asking whether anything is in the way. */
  function gives(l, x, y, z, nx, ny, nz, spread) { let dx = l.x + (rnd() - 0.5) * spread - x, dy = l.y - y, dz = l.z + (rnd() - 0.5) * spread - z; const r = Math.max(0.05, Math.hypot(dx, dy, dz)); dx /= r; dy /= r; dz /= r; gives.x = dx; gives.y = dy; gives.z = dz; gives.r = r; const face = dx * nx + dy * ny + dz * nz; if (face <= 0) return 0; let cut = l.reach ? Math.max(0, 1 - (r / l.reach) ** 4) ** 2 : 1; if (l.cone !== undefined) { const c = -(dx * l.dx + dy * l.dy + dz * l.dz), t = Math.min(1, Math.max(0, (c - l.cone) / (l.full - l.cone))); cut *= t * t * (3 - 2 * t); } return face * cut * Math.max(r, 0.25) ** -l.decay; }
  const E = [0, 0, 0];
  function around(x, y, z, nx, ny, nz) { const { n, from, to, data } = sh, f = (v, i) => Math.min(n[i] - 1.001, Math.max(0, (v - from[i]) / (to[i] - from[i]) * (n[i] - 1))), a = f(x + nx * 0.2, 0), b = f(y + ny * 0.2, 1), c = f(z + nz * 0.2, 2), i = Math.floor(a), j = Math.floor(b), k = Math.floor(c); E[0] = E[1] = E[2] = 0; for (let q = 0; q < 8; ++q) { const w = (q & 1 ? a - i : 1 + i - a) * (q & 2 ? b - j : 1 + j - b) * (q & 4 ? c - k : 1 + k - c), at = (i + (q & 1) + n[0] * (j + (q >> 1 & 1) + n[1] * (k + (q >> 2)))) * 12; for (let h = 0; h < 3; ++h) E[h] += w * Math.max(data[at + h * 4] * 0.12, data[at + h * 4] + data[at + h * 4 + 1] * nx + data[at + h * 4 + 2] * ny + data[at + h * 4 + 3] * nz); } }
  onmessage = ({ data: m }) => {
    if (m.start) { ({ P, C, lights, sh, sky, W, D, H } = m.start); grow(); postMessage({ ready: true }); return; }
    const { plane: q, row, id, rays } = m, light = new Float32Array(q.nu * 4), seen = new Uint8Array(q.nu * 8), hard = lights.filter(l => !l.soft), soft = lights.filter(l => l.soft); seed = id * 7919 + 13;
    for (let i = 0; i < q.nu; ++i) { const [nx, ny, nz] = q.n, u = (i + 0.5) / q.nu, v = (row + 0.5) / q.nv, ox = q.o[0] + q.u[0] * u + q.v[0] * v + nx * 0.012, oy = q.o[1] + q.u[1] * u + q.v[1] * v + (ny > 0 ? 0.03 : ny * 0.012), oz = q.o[2] + q.u[2] * u + q.v[2] * v + nz * 0.012, turn = rnd(), lift = rnd(); let r = 0, g = 0, b = 0;
      for (let s = 0; s < rays; ++s) { const e = (s + lift) / rays, phi = 6.28318 * ((s * 0.618034 + turn) % 1), rad = Math.sqrt(e), up = Math.sqrt(1 - e), a = Math.cos(phi) * rad, c = Math.sin(phi) * rad; const [tx, ty, tz] = q.t, [sx, sy, sz] = q.s, dx = tx * a + sx * c + nx * up, dy = ty * a + sy * c + ny * up, dz = tz * a + sz * c + nz * up;
        if (!shoot(ox, oy, oz, dx, dy, dz, 60, false)) { if (dz < 0 && oz + dz * 40 < -D) { r += sky[0]; g += sky[1]; b += sky[2]; } continue; }
        const t = hit, k = t * 6, p = t * 9; if (C[k + 3] + C[k + 4] + C[k + 5] > 0) { r += Math.min(3, C[k + 3]); g += Math.min(3, C[k + 4]); b += Math.min(3, C[k + 5]); }
        const x = ox + dx * far, y = oy + dy * far, z = oz + dz * far, ax = P[p + 3] - P[p], ay = P[p + 4] - P[p + 1], az = P[p + 5] - P[p + 2], bx = P[p + 6] - P[p], by = P[p + 7] - P[p + 1], bz = P[p + 8] - P[p + 2]; let mx = ay * bz - az * by, my = az * bx - ax * bz, mz = ax * by - ay * bx; const l = 1 / (Math.hypot(mx, my, mz) || 1), side = mx * dx + my * dy + mz * dz > 0 ? -l : l; mx *= side; my *= side; mz *= side;
        around(x, y, z, mx, my, mz); let er = E[0], eg = E[1], eb = E[2]; if (hard.length) { const lamp = hard[Math.floor(rnd() * hard.length)], much = gives(lamp, x, y, z, mx, my, mz, 0.06) * hard.length; if (much > 1e-4) { const { x: lx, y: ly, z: lz, r: lr } = gives; if (!shoot(x + mx * 0.01, y + my * 0.01, z + mz * 0.01, lx, ly, lz, lr - 0.12, true)) { er += lamp.c[0] * much; eg += lamp.c[1] * much; eb += lamp.c[2] * much; } } }
        r += Math.min(3, er * C[k] / 3.14159); g += Math.min(3, eg * C[k + 1] / 3.14159); b += Math.min(3, eb * C[k + 2] / 3.14159); }
      const f = 3.14159 / rays; r *= f; g *= f; b *= f;
      for (const l of soft) { const about = gives(l, ox, oy, oz, nx, ny, nz, 0) * (l.c[0] + l.c[1] + l.c[2]), tries = about > 0.8 ? 4 : about > 0.2 ? 2 : 1; if (about < 1e-3) continue; let much = 0, sure = 1; if (about < 0.06) { if (rnd() > 0.34) continue; sure = 1 / 0.34; } for (let s = 0; s < tries; ++s) { const v = gives(l, ox, oy, oz, nx, ny, nz, 0.5); if (v > 1e-4 && !shoot(ox, oy, oz, gives.x, gives.y, gives.z, gives.r - 0.1, true)) much += v * sure / tries; } r += l.c[0] * much; g += l.c[1] * much; b += l.c[2] * much; }
      light[i * 4] = r; light[i * 4 + 1] = g; light[i * 4 + 2] = b;
      for (const l of hard) if (l.slot >= 0) { let clear = 0; for (let s = 0; s < 12; ++s) { gives(l, ox, oy, oz, nx, ny, nz, l.wide); if (!shoot(ox, oy, oz, gives.x, gives.y, gives.z, gives.r - l.skip, true)) ++clear; } seen[i * 8 + l.slot] = clear / 12 * 255; } }
    postMessage({ id, row, light, seen }, [light.buffer, seen.buffer]);
  };
}

const averages = new WeakMap();
/** The middling colour of a picture. */
function average(map) {
  if (!map?.image?.width) return [1, 1, 1]; if (averages.has(map)) return averages.get(map);
  const c = document.createElement('canvas'), g = c.getContext('2d', { willReadFrequently: true }); c.width = c.height = 8; let out = [0.5, 0.5, 0.5]; try { g.imageSmoothingQuality = 'high'; g.drawImage(map.image, 0, 0, 8, 8); const d = g.getImageData(0, 0, 8, 8).data, k = new THREE.Color(); out = [0, 0, 0]; for (let i = 0; i < 256; i += 4) { k.setRGB(d[i] / 255, d[i + 1] / 255, d[i + 2] / 255, THREE.SRGBColorSpace); out[0] += k.r / 64; out[1] += k.g / 64; out[2] += k.b / 64; } } catch { /* a picture that can't be read is taken as grey */ }
  averages.set(map, out); return out;
}
/** Somebody who works in the room moves about, so they leave no shadow in its picture of the light. */
const living = o => { for (; o; o = o.parent) if (o.userData.living) return true; return false; };
/** Everything in the room that stops light, as bare triangles with their colours. */
function triangles(root) {
  const parts = []; let n = 0; root.updateMatrixWorld(true);
  root.traverse(o => { const m = o.material; if (!o.isMesh || o.isInstancedMesh || o.isSkinnedMesh || living(o) || !o.visible || !m || Array.isArray(m) || m.transparent || m.userData.clear || m.userData.thin || !m.isMeshStandardMaterial) return; const count = (o.geometry.index ?? o.geometry.attributes.position).count / 3; parts.push([o, m, count]); n += count; });
  const P = new Float32Array(n * 9), C = new Float32Array(n * 6), v = new THREE.Vector3(); let at = 0;
  for (const [o, m, count] of parts) { const p = o.geometry.attributes.position, x = o.geometry.index, a = average(m.map), e = m.emissiveIntensity * (m.emissiveMap ? 0.12 : 1), k = [m.color.r * a[0], m.color.g * a[1], m.color.b * a[2], m.emissive.r * e, m.emissive.g * e, m.emissive.b * e]; if (m.metalness > 0.6) for (let i = 0; i < 3; ++i) k[i] *= 0.5; for (let i = 0; i < count; ++i, ++at) { C.set(k, at * 6); for (let j = 0; j < 3; ++j) { v.fromBufferAttribute(p, x ? x.getX(i * 3 + j) : i * 3 + j).applyMatrix4(o.matrixWorld); P.set([v.x, v.y, v.z], at * 9 + j * 3); } } }
  return { P, C };
}
/** One step of smoothing: neighbours count for more the nearer they are and the more alike, going by what lies round each of them. */
function soften(light, out, q, row, width, step) {
  const { nu, nv } = q, sum = new Float32Array(nu * nv), at = (i, r) => (row + (r < 0 ? 0 : r >= nv ? nv - 1 : r)) * width + (i < 0 ? 0 : i >= nu ? nu - 1 : i), one = (i, r) => { const o = at(i, r) * 4; return light[o] + light[o + 1] + light[o + 2]; }, near = [0.375, 0.25, 0.0625];
  for (let r = 0; r < nv; ++r) for (let i = 0; i < nu; ++i) sum[r * nu + i] = (one(i, r) * 2 + one(i - 1, r) + one(i + 1, r) + one(i, r - 1) + one(i, r + 1)) / 6;
  for (let r = 0; r < nv; ++r) for (let i = 0; i < nu; ++i) { const l = sum[r * nu + i], wide = 1 / (l * 0.3 + 0.006); let all = 0, x = 0, y = 0, z = 0;
    for (let v = -2; v <= 2; ++v) { const b = Math.min(nv - 1, Math.max(0, r + v * step)); for (let u = -2; u <= 2; ++u) { const a = Math.min(nu - 1, Math.max(0, i + u * step)), e = (sum[b * nu + a] - l) * wide, k = near[Math.abs(u)] * near[Math.abs(v)] * Math.exp(-e * e), o = at(a, b) * 4; all += k; x += light[o] * k; y += light[o + 1] * k; z += light[o + 2] * k; } }
    const me = at(i, r) * 4; out[me] = x / all; out[me + 1] = y / all; out[me + 2] = z / all; }
}
const PATCH = 0.055;
/** Traces a room. `calm` says whether there's time for it. Gives { sheet, seen, size } or nothing when it was stopped. */
export function trace(room, volume, { calm = () => true, sky = [0, 0, 0], rays = 96 } = {}) {
  const { w, d, h } = room.size, nx = Math.min(300, Math.round(w * 2 / PATCH)), nz = Math.min(300, Math.round(d * 2 / PATCH)), ny = Math.round(h / PATCH), width = Math.max(nx, nz), rows = [0, nz, nz * 2, nz * 2 + ny, nz * 2 + ny * 2, nz * 2 + ny * 3], height = nz * 2 + ny * 4;
  const X = [w * 2, 0, 0], Y = [0, h, 0], Z = [0, 0, d * 2], planes = [[[-w, 0, -d], X, Z, [0, 1, 0], nx, nz], [[-w, h, -d], X, Z, [0, -1, 0], nx, nz], [[-w, 0, -d], X, Y, [0, 0, 1], nx, ny], [[-w, 0, d], X, Y, [0, 0, -1], nx, ny], [[-w, 0, -d], Z, Y, [1, 0, 0], nz, ny], [[w, 0, -d], Z, Y, [-1, 0, 0], nz, ny]].map(([o, u, v, n, nu, nv]) => { const one = a => { const l = Math.hypot(...a); return a.map(q => q / l); }; return { o, u, v, n, nu, nv, t: one(u), s: one(v) }; });
  const place = new THREE.Vector3(), aim = new THREE.Vector3(); let spots = 0, points = 0; const lights = [];
  room.group.traverse(l => { if (!l.isLight || !(l.intensity > 0) || !(l.visible || l.userData.soft)) { if (l.isPointLight && l.visible) ++points; return; } l.getWorldPosition(place); const one = { x: place.x, y: place.y, z: place.z, c: [l.color.r * l.intensity, l.color.g * l.intensity, l.color.b * l.intensity], reach: l.distance, decay: l.decay, soft: !!l.userData.soft, slot: -1, wide: 0.12, skip: 0.1 };
    if (l.isSpotLight) { l.target.getWorldPosition(aim).sub(place).normalize(); Object.assign(one, { dx: aim.x, dy: aim.y, dz: aim.z, cone: Math.cos(l.angle), full: Math.cos(l.angle * (1 - l.penumbra)) }); if (!l.castShadow && !one.soft) one.slot = spots < 4 ? spots++ : -1; } else if (!one.soft) { one.slot = points < 4 ? 4 + points : -1; ++points; one.wide = 0.22; one.skip = 0.3; } lights.push(one); });
  const light = new Float32Array(width * height * 4), seen = new Uint8Array(width * height * 8).fill(255), jobs = []; planes.forEach((q, i) => { for (let r = 0; r < q.nv; ++r) jobs.push([i, r]); });
  const { P, C } = triangles(room.group), many = Math.max(1, Math.min(4, Math.floor((navigator.hardwareConcurrency || 2) / 2))), url = URL.createObjectURL(new Blob([`(${tracer})()`], { type: 'text/javascript' })), team = []; let next = 0, done = 0, over = false, finish; const result = new Promise(r => { finish = r; });
  const stop = out => { if (over) return; over = true; for (const t of team) t.terminate(); URL.revokeObjectURL(url); finish(out); };
  const give = t => { if (over || next >= jobs.length) return; if (!calm()) return void setTimeout(() => give(t), 400); const [i, row] = jobs[next]; t.postMessage({ plane: planes[i], row, id: next++, rays }); };
  for (let i = 0; i < many; ++i) { const t = new Worker(url); team.push(t); t.onerror = e => { console.warn('light', e.message); stop(null); }; t.onmessage = ({ data: m }) => { if (!m.ready) { const [p, row] = jobs[m.id], { nu } = planes[p], y = rows[p] + row; light.set(m.light, y * width * 4); seen.set(m.seen, y * width * 8); if (nu < width) for (let k = 0; k < 4; ++k) light[(y * width + nu) * 4 + k] = light[(y * width + nu - 1) * 4 + k]; if (++done === jobs.length) return void finished().then(stop); } give(t); }; t.postMessage({ start: { P, C, lights, sh: volume, sky, W: w, D: d, H: h } }); }
  const finished = async () => { // Smoothing in steps that grow takes the grain out, but not the shadows' edges.
    const half = new Uint16Array(width * height * 4), a = new Uint8Array(width * height * 4), b = new Uint8Array(width * height * 4), smooth = new Float32Array(light.length); let from = light;
    for (const step of [1, 2, 4]) { const to = step === 4 ? smooth : new Float32Array(light.length); for (const [p, q] of planes.entries()) { await new Promise(r => setTimeout(r)); soften(from, to, q, rows[p], width, step); } from = to; }
    planes.forEach((q, p) => { const at = (i, r) => ((rows[p] + Math.min(q.nv - 1, Math.max(0, r))) * width + Math.min(q.nu - 1, Math.max(0, i))) * 4; for (let r = 0; r < q.nv; ++r) for (let i = 0; i < q.nu; ++i) { const me = at(i, r);
      for (let c = 0; c < 8; ++c) { let sum = 0, n = 0; for (let v = -1; v <= 1; ++v) for (let u = -1; u <= 1; ++u) { const k = u && v ? 1 : u || v ? 2 : 4; sum += seen[at(i + u, r + v) * 2 + c] * k; n += k; } (c < 4 ? a : b)[me + c % 4] = sum / n; } } });
    // Light finds its way into every corner after enough bounces, more of them than are followed here.
    const dim = [0, 0, 0]; for (let i = 0; i < smooth.length; ++i) if (i % 4 < 3) dim[i % 4] += smooth[i] / (smooth.length / 4) * 0.08;
    for (let i = 0; i < half.length; ++i) half[i] = THREE.DataUtils.toHalfFloat(smooth[i] + (dim[i % 4] ?? 0));
    const texture = (data, type) => { const t = new THREE.DataTexture(data, width, height, THREE.RGBAFormat, type); t.minFilter = t.magFilter = THREE.LinearFilter; t.needsUpdate = true; return t; };
    return { sheet: texture(half, THREE.HalfFloatType), spots: texture(a, THREE.UnsignedByteType), points: texture(b, THREE.UnsignedByteType), cells: [nx, ny, nz], size: [w, h, d], whole: [width, height] };
  };
  return { result, stop: () => stop(null) };
}
