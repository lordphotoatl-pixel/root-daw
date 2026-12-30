// What makes a room feel lived in: beams, panelling, curtains, lamps, a fire, cushions and rugs. Everything here stays by a wall, on something or overhead, so nobody's way changes.
import * as THREE from 'three';
import { Kit, mergeAll } from '../models.js';
import { surface, plain, glow, picture, random } from '../textures.js';
import { photo } from './surfaces.js';

const { PI, sin, cos } = Math, V = (x, y, z) => new THREE.Vector3(x, y, z), brass = () => plain('#b08d4a', 0.32, 0.9), iron = () => plain('#141416', 0.55, 0.5), WARM = '#ffc487', kept = new Map(), once = (key, make) => { if (!kept.has(key)) { const m = make(); m.userData = { metres: 1, shared: true, ...m.userData }; kept.set(key, m); } return kept.get(key); };

/** Light that is worked out once with the room and costs nothing afterwards. Weak computers do without it. */
export function free(room, x, y, z, power = 6, colour = WARM, reach = 7) { const l = room.light(colour, power, x, y, z, reach); l.userData.soft = l.userData.free = true; return l; }
/** A place on a wall: puts what `make` builds there, facing into the room. */
export function at(room, x, z, turn, make, y = 0) { const kit = new Kit(); make(kit); kit.group.position.set(x, y, z); kit.group.rotation.y = turn; room.group.add(kit.group); return kit; }

/** Things that are only there to look good. They stay in a group of their own, which the low setting leaves out: nobody bumps into them and nothing is done with them. */
export const spare = make => (room, ...how) => {
  if (!room.extra) { room.extra = new THREE.Group(); room.group.add(room.extra); }
  const { group, fixed } = room; room.fixed = new Kit(); room.extra.add(room.fixed.group); room.group = room.extra; try { return make(room, ...how); } finally { room.group = group; room.fixed = fixed; }
};
/** Beams under the ceiling, from wall to wall. */
export const beams = spare(function (room, { along = 'z', step = 2.2, size = [0.17, 0.22], wood = 'oak', tint } = {}) {
  const { w, d, h } = room.size, k = room.fixed, half = along === 'z' ? w : d, long = (along === 'z' ? d : w) * 2, n = Math.max(1, Math.round(half * 2 / step) - 1);
  for (let i = 1; i <= n; ++i) { const p = -half + i * half * 2 / (n + 1); if (along === 'z') k.box(size[0], size[1], long, surface(wood, tint), p, h - size[1], 0, 0.012); else k.box(long, size[1], size[0], surface(wood, tint), 0, h - size[1], p, 0.012); }
});
/** Wood panels on the lower wall with a rail on top. `leave` are stretches without them: { front: [[from, to]] }. */
export const panelling = spare(function (room, high = 1.05, wood = 'walnut', leave = {}, tint) {
  const { w, d } = room.size, k = room.fixed, sides = { front: [w, 0, -d, 0], back: [w, 0, d, PI], left: [d, -w, 0, PI / 2], right: [d, w, 0, -PI / 2] };
  for (const [name, [half, x, z, turn]] of Object.entries(sides)) {
    const upright = name === 'left' || name === 'right', gaps = [...leave[name] ?? []]; if (gaps[0] === true) continue;
    for (const q of room.doors) if (q.wall !== false && q.to !== undefined && Math.abs(upright ? q.x - x : q.z - z) < 0.6) gaps.push([(upright ? q.z : q.x) - 0.66, (upright ? q.z : q.x) + 0.66]);
    gaps.sort((a, b) => a[0] - b[0]); let from = -half; const runs = []; for (const [a, b] of gaps) { if (a - from > 0.12) runs.push([from, a]); from = Math.max(from, b); } if (half - from > 0.12) runs.push([from, half]);
    const put = (wide, tall, deep, p, y, out, m, r = 0) => upright ? k.box(deep, tall, wide, m, x - Math.sign(x) * out, y, p, r) : k.box(wide, tall, deep, m, p, y, z - Math.sign(z) * out, r);
    for (const [a, b] of runs) { const long = b - a, mid = (a + b) / 2, m = surface(wood, tint), n = Math.max(1, Math.round(long / 0.72));
      put(long, high, 0.026, mid, 0, 0.013, m, 0); put(long, 0.13, 0.042, mid, 0, 0.021, m); put(long, 0.08, 0.038, mid, high - 0.1, 0.019, m); put(long, 0.028, 0.06, mid, high, 0.03, m, 0.006); for (let i = 0; i <= n; ++i) put(0.075, high - 0.2, 0.038, Math.min(b - 0.038, Math.max(a + 0.038, a + i * long / n)), 0.12, 0.019, m); }
  }
});
/** A curtain that hangs in folds from a brass rod. */
export const curtain = spare(function (room, x, z, turn, wide, high, colour, { from = 0.02, rod = 0 } = {}) {
  at(room, x, z, turn, k => {
    const folds = Math.max(3, Math.round(wide / 0.15)), g = new THREE.PlaneGeometry(1, 1, folds * 10, 12), p = g.attributes.position, uv = g.attributes.uv, r = random(Math.round(x * 31 + z * 17 + 400)), lean = Array.from({ length: folds + 1 }, () => r() * 1.6), tall = high - from;
    for (let i = 0; i < p.count; ++i) { const u = p.getX(i) + 0.5, v = p.getY(i) + 0.5, a = u * folds * 2 * PI, own = lean[Math.floor(u * folds)] ?? 0, deep = 0.034 + 0.026 * (1 - v); p.setXYZ(i, (u - 0.5) * wide * (1 + 0.05 * (1 - v)) + sin(a * 0.5 + own) * 0.012 * (1 - v), from + v * tall, 0.1 + sin(a + own * (1 - v) * 0.5) * deep + sin(a * 0.31 + own) * 0.012); uv.setXY(i, u * wide * 3, v * tall * 2); }
    g.computeVertexNormals(); k.add(g, once('velvet' + colour, () => new THREE.MeshStandardMaterial({ color: colour, roughness: 0.82, normalMap: photo('linen-n', '#8080ff'), normalScale: new THREE.Vector2(0.5, 0.5), side: THREE.DoubleSide })), 0, 0, 0, 0, 0, 0, true);
    const o = Math.max(rod, wide / 2 + 0.06); k.rod([-o, high + 0.03, 0.1], [o, high + 0.03, 0.1], 0.013, brass()); for (const s of [-o, o]) { k.add(new THREE.SphereGeometry(0.026, 16, 12), brass(), s, high + 0.03, 0.1); k.rod([s * 0.96, high + 0.03, 0], [s * 0.96, high + 0.03, 0.1], 0.008, brass()); }
    for (let i = 0; i <= folds; ++i) k.add(new THREE.TorusGeometry(0.02, 0.0035, 6, 18), brass(), (i / folds - 0.5) * wide, high + 0.022, 0.1, 0, PI / 2);
  });
});
/** Linen with a bulb behind it. */
const linen = (strength = 1.15) => once('linen' + strength, () => new THREE.MeshStandardMaterial({ color: '#f0dcb8', emissive: '#fff', emissiveMap: picture('warm linen', 64, 256, (g, w, h) => { const l = g.createLinearGradient(0, 0, 0, h); for (const [a, c] of [[0, '#8f5a2a'], [0.3, '#d99a58'], [0.6, '#ffd9a0'], [0.85, '#e0a566'], [1, '#a56a35']]) l.addColorStop(a, c); g.fillStyle = l; g.fillRect(0, 0, w, h); }), emissiveIntensity: strength, roughness: 0.95, side: THREE.DoubleSide, normalMap: photo('linen-n', '#8080ff', { times: [5, 1.4] }) }));
const shell = (low, top, tall, sides = 40) => new THREE.LatheGeometry([[low, 0], [top, tall], [top - 0.003, tall], [low - 0.003, 0]].map(p => new THREE.Vector2(...p)), sides);
/** A lamp on the wall: a brass arm and a small linen shade. */
export const sconce = spare(function (room, x, z, turn, { y = 1.75, power = 3.2 } = {}) {
  at(room, x, z, turn, k => { k.add(new THREE.CylinderGeometry(0.05, 0.05, 0.016, 28), brass(), 0, 0, 0.012, PI / 2); k.rod([0, 0, 0.02], [0, -0.02, 0.13], 0.007, brass()); k.rod([0, -0.03, 0.13], [0, 0.05, 0.13], 0.011, brass()); k.add(shell(0.095, 0.062, 0.17, 32), linen(1.3), 0, 0.03, 0.13, 0, 0, 0, true); k.add(new THREE.SphereGeometry(0.024, 14, 10), glow('#ffd9a0', 6), 0, 0.09, 0.13); }, y);
  free(room, x + sin(turn) * 0.24, y + 0.1, z + cos(turn) * 0.24, power, WARM, 5);
});
/** A big shade of linen over a group of chairs. */
export const pendant = spare(function (room, x, z, { y = 2.3, wide = 0.5, tall = 0.34, power = 12 } = {}) {
  const { h } = room.size, k = room.fixed; k.rod([x, y + tall * 0.8, z], [x, h, z], 0.004, iron(), 6); k.tube(0.06, 0.03, brass(), x, h - 0.03, z); k.add(shell(wide, wide * 0.92, tall, 56), linen(1.25), x, y, z, 0, 0, 0, true); for (const [r, up] of [[wide, 0], [wide * 0.92, tall]]) k.add(new THREE.TorusGeometry(r, 0.005, 6, 64), brass(), x, y + up, z, PI / 2);
  k.add(new THREE.CircleGeometry(wide * 0.97, 48), once('diffuser', () => new THREE.MeshStandardMaterial({ color: '#f3dfbd', emissive: '#ffcf96', emissiveIntensity: 1.7, roughness: 0.9, side: THREE.DoubleSide })), x, y + 0.02, z, PI / 2, 0, 0, true); free(room, x, y - 0.25, z, power, WARM, 9);
});
/** A dome of enamel and brass over a table, lit inside. */
export const dome = spare(function (room, x, z, { y = 2.05, wide = 0.42, colour = '#5a1822', power = 9 } = {}) {
  const { h } = room.size, k = room.fixed, line = []; for (let i = 0; i <= 14; ++i) { const a = i / 14 * PI * 0.46; line.push(new THREE.Vector2(wide * cos(a), wide * 0.62 * sin(a))); }
  k.add(new THREE.LatheGeometry(line, 56), plain(colour, 0.22, 0.25), x, y, z, 0, 0, 0, true); k.add(new THREE.LatheGeometry(line.map(p => new THREE.Vector2(p.x * 0.985, p.y * 0.98 - 0.003)).reverse(), 56), once('inside', () => new THREE.MeshStandardMaterial({ color: '#f2dcb4', emissive: '#ffbf7a', emissiveIntensity: 1.1, roughness: 0.6 })), x, y, z, 0, 0, 0, true);
  k.add(new THREE.TorusGeometry(wide, 0.008, 8, 64), brass(), x, y, z, PI / 2); k.tube(0.05, 0.07, brass(), x, y + wide * 0.6, z, 0.03); k.rod([x, y + wide * 0.6 + 0.06, z], [x, h, z], 0.005, iron(), 6); k.tube(0.06, 0.03, brass(), x, h - 0.03, z); k.add(new THREE.SphereGeometry(0.055, 20, 14), glow('#ffe0b0', 7), x, y + 0.07, z); free(room, x, y - 0.05, z, power, WARM, 7);
});
/** Little bulbs on a cable that sags between hooks. */
export const strings = spare(function (room, hooks, { sag = 0.28, gap = 0.34, power = 1.6 } = {}) {
  const bulbs = [], caps = [], k = room.fixed;
  for (let i = 0; i + 1 < hooks.length; ++i) { const a = V(...hooks[i]), b = V(...hooks[i + 1]), long = a.distanceTo(b), n = Math.max(2, Math.round(long / gap)), spot = t => a.clone().lerp(b, t).setY(a.y + (b.y - a.y) * t - sag * 4 * t * (1 - t)), line = new THREE.CatmullRomCurve3(Array.from({ length: 9 }, (_, j) => spot(j / 8)));
    k.add(new THREE.TubeGeometry(line, 24, 0.0045, 5), iron(), 0, 0, 0, 0, 0, 0, true); for (let j = 0; j < n; ++j) { const p = spot((j + 0.5) / n); caps.push(new THREE.CylinderGeometry(0.009, 0.011, 0.035, 8).translate(p.x, p.y - 0.018, p.z)); bulbs.push(new THREE.SphereGeometry(0.019, 10, 8).scale(1, 1.25, 1).translate(p.x, p.y - 0.06, p.z)); }
    const m = spot(0.5); free(room, m.x, m.y - 0.15, m.z, power * long / 2.5, '#ffb870', 5); }
  k.add(mergeAll(caps.map(g => g.toNonIndexed())), iron(), 0, 0, 0, 0, 0, 0, true); k.add(mergeAll(bulbs.map(g => g.toNonIndexed())), glow('#ffb566', 3), 0, 0, 0, 0, 0, 0, true).castShadow = false;
});
const flame = () => picture('hearth flame', 128, 256, (g, w, h) => { for (const [x, wide, tall, c] of [[64, 50, 238, [255, 96, 20]], [50, 32, 175, [255, 140, 40]], [80, 30, 190, [255, 150, 50]], [64, 22, 135, [255, 226, 150]]]) for (let i = 0; i < 46; ++i) { const t = i / 45, y = h - 10 - t * tall, r = wide * Math.sin(Math.min(1, t * 1.9 + 0.24) * PI * 0.5) * (1 - t) ** 0.8 + 1.5, l = g.createRadialGradient(x + sin(t * 5) * 7, y, 0, x + sin(t * 5) * 7, y, r); l.addColorStop(0, `rgba(${c},${0.2 * (1 - t * 0.6)})`); l.addColorStop(1, `rgba(${c},0)`); g.fillStyle = l; g.fillRect(0, y - r, w, r * 2); } });
/** A fireplace: brick, a thick oak mantel, logs and a fire that moves. */
export function fireplace(room, x, z, turn, { brick = 'charcoalWall', power = 15 } = {}) {
  const fires = [], kit = at(room, x, z, turn, k => {
    const wall = surface(brick); for (const s of [-1, 1]) k.box(0.42, 1.18, 0.4, wall, s * 0.69, 0, 0.2, 0.006); k.box(1.8, 0.34, 0.4, wall, 0, 0.84, 0.2, 0.006); k.box(1.3, room.size.h - 1.27, 0.26, wall, 0, 1.27, 0.13, 0.006); k.box(2.0, 0.09, 0.5, surface('oak'), 0, 1.18, 0.25, 0.014); k.box(2.0, 0.05, 0.86, plain('#2a2b2e', 0.55), 0, 0, 0.43, 0.01);
    k.box(0.98, 0.84, 0.02, plain('#0b0a0a', 1), 0, 0.03, 0.03, 0); k.box(0.98, 0.02, 0.36, plain('#121011', 1), 0, 0.05, 0.2, 0);
    const bark = surface('oak', '#4a3526'); for (const [a, b, r] of [[[-0.3, 0.13, 0.2], [0.3, 0.13, 0.24], 0.058], [[-0.26, 0.13, 0.32], [0.28, 0.14, 0.31], 0.05], [[-0.2, 0.23, 0.31], [0.22, 0.24, 0.19], 0.05]]) k.rod(a, b, r, bark, 12); k.box(0.62, 0.03, 0.22, glow('#ff4a12', 2.6), 0, 0.072, 0.25, 0.01); for (const s of [-0.34, 0.34]) { k.rod([s, 0.07, 0.1], [s, 0.1, 0.38], 0.012, iron()); k.rod([s, 0.07, 0.38], [s, 0.3, 0.38], 0.012, iron()); k.add(new THREE.SphereGeometry(0.022, 14, 10), brass(), s, 0.31, 0.38); }
    // On the mantel: a clock's worth of small things.
    k.tube(0.045, 0.16, plain('#8c3a35', 0.4), -0.72, 1.27, 0.25, 0.03); k.tube(0.03, 0.11, plain('#d9cfbb', 0.7), -0.6, 1.27, 0.3); k.tube(0.03, 0.15, plain('#d9cfbb', 0.7), 0.74, 1.27, 0.22); for (const [cx, cy, cz] of [[-0.6, 1.4, 0.3], [0.74, 1.44, 0.22]]) k.add(new THREE.SphereGeometry(0.01, 10, 8).scale(1, 1.9, 1), glow('#ffc46a', 9), cx, cy, cz); let bx = 0.3; for (const [c, t, h] of [['#7d2f2a', 0.03, 0.2], ['#26313a', 0.04, 0.22], ['#b08a4a', 0.025, 0.19], ['#3f4a3a', 0.035, 0.21]]) { k.box(t, h, 0.15, plain(c, 0.65), bx, 1.27, 0.24, 0.002); bx += t + 0.002; }
  });
  for (let i = 0; i < 5; ++i) { const m = new THREE.MeshBasicMaterial({ map: flame(), transparent: true, depthWrite: false, blending: THREE.AdditiveBlending, toneMapped: false, side: THREE.DoubleSide }); m.userData.clear = true; m.color.setScalar(1.5); const f = new THREE.Mesh(new THREE.PlaneGeometry(0.34, 0.5).translate(0, 0.25, 0), m); f.userData.apart = true; f.position.set((i - 2) * 0.12, 0.12, 0.2 + (i % 2) * 0.09); f.rotation.y = (i - 2) * 0.16; kit.group.add(f); fires.push(f); }
  const light = room.light('#ff9a4c', power, x + sin(turn) * 0.62, 0.62, z + cos(turn) * 0.62, 7); light.userData.near = true;
  room.moving.push(t => { fires.forEach((f, i) => { const a = t * (5 + i * 1.3) + i * 2.1; f.scale.set(1 + 0.12 * sin(a * 0.8), 0.72 + 0.2 * sin(a) + 0.1 * sin(a * 2.3), 1); f.rotation.z = sin(a * 0.7) * 0.07; }); });
  const own = room.dispose.bind(room); room.dispose = () => { for (const f of fires) f.material.dispose(); own(); };
  const deep = 0.86, side = Math.abs(sin(turn)) > 0.5, a = side ? [x, z - 1] : [x - 1, z], b = side ? [x + sin(turn) * deep, z + 1] : [x + 1, z + cos(turn) * deep]; room.walls.push([Math.min(a[0], b[0]), Math.min(a[1], b[1]), Math.max(a[0], b[0]), Math.max(a[1], b[1])]);
}
/** A cushion, plump in the middle and thin at its seams. */
export function cushion(kit, x, y, z, colour, { size = 0.42, rx = 0, ry = 0, rz = 0 } = {}) {
  const g = new THREE.SphereGeometry(1, 28, 20), p = g.attributes.position, soft = v => Math.sign(v) * Math.abs(v) ** 0.42; for (let i = 0; i < p.count; ++i) { const a = soft(p.getX(i)), b = soft(p.getY(i)), c = p.getZ(i), thin = (1 - a ** 6 * 0.75) * (1 - b ** 6 * 0.75); p.setXYZ(i, a * size / 2 * (1 + 0.05 * b * b), b * size / 2 * (1 + 0.05 * a * a), Math.sign(c) * Math.abs(c) ** 0.8 * size * 0.19 * thin); } g.computeVertexNormals();
  return kit.add(g, surface('cloth', colour), x, y, z, rx, ry, rz);
}
/** A round seat of thick wool to put your feet on. */
export function pouf(room, x, z, colour, r = 0.3) {
  const line = [[0, 0], [0.8, 0], [0.97, 0.12], [1, 0.34], [0.95, 0.58], [0.75, 0.74], [0.4, 0.8], [0, 0.81]].map(([a, b]) => new THREE.Vector2(a * r, b * r * 1.25)); room.fixed.add(new THREE.LatheGeometry(new THREE.SplineCurve(line).getPoints(28), 48), surface('knit', colour), x, 0, z); room.walls.push([x - r, z - r, x + r, z + r]);
}
/** A woven rug with borders and a medallion, as large as wanted. */
export function carpet(room, x, z, wide, deep, { ground = '#6d1f28', dark = '#1f1a1d', light = '#c9a878', turn = 0 } = {}) {
  const key = `carpet ${ground} ${dark} ${light} ${(wide / deep).toFixed(2)}`, W = 1536, H = Math.round(W * deep / wide), map = picture(key, W, H, (g, w, h) => {
    const r = random(91), fill = (c, inset) => { g.fillStyle = c; g.fillRect(inset, inset, w - inset * 2, h - inset * 2); }, bloom = (px, py, s, c) => { g.fillStyle = c; for (let i = 0; i < 8; ++i) { g.beginPath(); g.ellipse(px + cos(i * PI / 4) * s * 0.6, py + sin(i * PI / 4) * s * 0.6, s * 0.42, s * 0.18, i * PI / 4, 0, 7); g.fill(); } g.fillStyle = light; g.beginPath(); g.arc(px, py, s * 0.2, 0, 7); g.fill(); };
    fill(light, 0); fill(dark, 10); fill(light, 34); fill(ground, 40); fill(light, 132); fill(dark, 138); fill(light, 160); fill(ground, 166);
    const n = Math.round((w - 172) / 92), m = Math.round((h - 172) / 92); for (let i = 0; i <= n; ++i) for (const y of [86, h - 86]) bloom(86 + i * (w - 172) / n, y, i % 2 ? 26 : 36, i % 2 ? dark : light); for (let i = 1; i < m; ++i) for (const px of [86, w - 86]) bloom(px, 86 + i * (h - 172) / m, i % 2 ? 26 : 36, i % 2 ? dark : light);
    g.save(); g.beginPath(); g.rect(172, 172, w - 344, h - 344); g.clip(); g.lineWidth = 3; g.strokeStyle = light; for (let py = 230, row = 0; py < h - 180; py += 78, ++row) for (let px = 220 + (row % 2) * 48; px < w - 180; px += 96) { g.globalAlpha = 0.55; bloom(px, py, 17, dark); g.globalAlpha = 0.35; g.beginPath(); g.arc(px + 48, py, 21, 0.4, 2.7); g.stroke(); } g.globalAlpha = 1; g.restore();
    for (const [k, c] of [[1, light], [0.965, dark], [0.84, light], [0.815, ground], [0.5, light], [0.47, dark]]) { g.fillStyle = c; g.beginPath(); for (let i = 0; i <= 160; ++i) { const a = i / 160 * 2 * PI, s = k * (1 + 0.05 * cos(a * 16)) * Math.min(h * 0.31, w * 0.27); g[i ? 'lineTo' : 'moveTo'](w / 2 + cos(a) * s * 1.32, h / 2 + sin(a) * s); } g.fill(); } for (let i = 0; i < 12; ++i) bloom(w / 2 + cos(i * PI / 6) * h * 0.29, h / 2 + sin(i * PI / 6) * h * 0.22, 26, dark); bloom(w / 2, h / 2, 84, ground); bloom(w / 2, h / 2, 48, light);
    const all = g.getImageData(0, 0, w, h), p = all.data; for (let y = 0; y < h; ++y) { const line = 0.93 + r() * 0.12; for (let px = 0; px < w; ++px) { const i = (y * w + px) * 4, k = line * (0.78 + r() * 0.4) * (1 + 0.09 * sin(px / 140 + 2 * sin(y / 190))) * 0.62; p[i] *= k; p[i + 1] *= k; p[i + 2] *= k; } } g.putImageData(all, 0, 0); });
  const m = once(key, () => new THREE.MeshStandardMaterial({ map, normalMap: photo('carpet-n', '#8080ff', { times: [7, 5] }), normalScale: new THREE.Vector2(2.2, 2.2), roughness: 1 })); at(room, x, z, turn, k => { k.box(wide, 0.007, deep, plain('#1a1a1e', 1), 0, 0, 0, 0); k.face(wide, deep, m, 0, 0.0085, 0, -PI / 2); const ends = []; for (const s of [-1, 1]) for (let i = 0; i < deep / 0.022; ++i) ends.push(new THREE.BoxGeometry(0.075, 0.004, 0.008).toNonIndexed().translate(s * (wide / 2 + 0.035), 0.003, -deep / 2 + 0.011 + i * 0.022)); k.add(mergeAll(ends), plain('#b7a68a', 1), 0, 0, 0, 0, 0, 0, true).castShadow = false; });
}
/** Records in frames, one above the other or side by side. */
export const framed = spare(function (room, x, z, turn, list, { y = 1.72, gap = 0.52 } = {}) {
  at(room, x, z, turn, k => list.forEach((c, i) => { const px = (i - (list.length - 1) / 2) * gap; k.box(0.44, 0.44, 0.022, surface('walnut'), px, -0.22, 0.011, 0.004); k.box(0.39, 0.39, 0.006, plain('#d8cfbf', 0.9), px, -0.195, 0.023, 0); k.add(new THREE.CylinderGeometry(0.15, 0.15, 0.005, 56), c === 'gold' ? plain('#c79a3f', 0.24, 0.95) : plain('#0c0c0e', 0.3), px, 0, 0.029, PI / 2); k.add(new THREE.CylinderGeometry(0.05, 0.05, 0.006, 32), plain(c === 'gold' ? '#7d2331' : c, 0.6), px, 0, 0.03, PI / 2); }), y);
});
/** A crate of records on the floor. */
export function crate(room, x, z, turn, seed = 1) {
  at(room, x, z, turn, k => { const r = random(seed), oak = surface('oak'); for (const s of [-1, 1]) { for (const y of [0.02, 0.13, 0.24]) k.box(0.42, 0.085, 0.014, oak, 0, y, s * 0.19, 0.003); k.box(0.014, 0.31, 0.39, oak, s * 0.205, 0.015, 0, 0.003); } k.box(0.4, 0.014, 0.38, oak, 0, 0.01, 0, 0); for (let v = -0.16; v < 0.14; v += 0.011 + r() * 0.004) k.box(0.32, 0.315, 0.004, plain('#' + new THREE.Color().setHSL(r() * 0.16, 0.42, 0.14 + r() * 0.38).getHexString(), 0.7), 0, 0.03 + r() * 0.012, v, 0, -0.14); }); room.walls.push([x - 0.23, z - 0.23, x + 0.23, z + 0.23]);
}
/** Boxes of games stacked on open shelves. */
export function games(room, x, z, turn, wide = 1.5) {
  at(room, x, z, turn, k => { const r = random(23), oak = surface('walnut'), tones = ['#8a2a30', '#a3622d', '#c79a4a', '#33524a', '#2c3e52', '#5b3040', '#d6c7a8']; for (const s of [-1, 1]) k.box(0.035, 1.95, 0.34, oak, s * wide / 2, 0, 0.17, 0.005); k.box(wide, 1.95, 0.015, oak, 0, 0, 0.008, 0);
    for (let row = 0; row < 6; ++row) { const y = 0.05 + row * 0.375; k.box(wide, 0.03, 0.34, oak, 0, y, 0.17, 0.004); if (row === 5) break; for (let bx = -wide / 2 + 0.05; bx < wide / 2 - 0.2;) { const flat = r() > 0.45, bw = flat ? 0.28 + r() * 0.12 : 0.05 + r() * 0.03; if (bx + bw > wide / 2 - 0.03) break; if (flat) { let up = y + 0.03; for (let n = 1 + Math.floor(r() * 4); n > 0 && up < y + 0.28; --n) { const t = 0.05 + r() * 0.025; k.box(bw - r() * 0.03, t, 0.27, plain(tones[Math.floor(r() * 7)], 0.6), bx + bw / 2, up, 0.18, 0.003, 0, (r() - 0.5) * 0.08); up += t + 0.001; } } else k.box(bw, 0.27 + r() * 0.03, 0.26, plain(tones[Math.floor(r() * 7)], 0.6), bx + bw / 2, y + 0.03, 0.18, 0.003); bx += bw + 0.012; } } });
  const side = Math.abs(sin(turn)) > 0.5; room.walls.push(side ? [Math.min(x, x + sin(turn) * 0.36), z - wide / 2, Math.max(x, x + sin(turn) * 0.36), z + wide / 2] : [x - wide / 2, Math.min(z, z + cos(turn) * 0.36), x + wide / 2, Math.max(z, z + cos(turn) * 0.36)]);
}

// Bigger rooms: steel, ducts, stage lamps, banners and what a gym or a garage keeps by its walls.
const steel = () => plain('#3a3d43', 0.55, 0.35), tin = () => plain('#9a9ea4', 0.36, 0.55), black = () => plain('#15161a', 0.5, 0.45);
/** Steel beams under the ceiling, shaped like an I. */
export const steels = spare(function (room, { along = 'z', step = 3.2, high = 0.3 } = {}) {
  const { w, d, h } = room.size, k = room.fixed, half = along === 'z' ? w : d, long = (along === 'z' ? d : w) * 2, n = Math.max(1, Math.round(half * 2 / step) - 1), put = (wide, tall, p, y) => along === 'z' ? k.box(wide, tall, long, steel(), p, y, 0, 0) : k.box(long, tall, wide, steel(), 0, y, p, 0);
  for (let i = 1; i <= n; ++i) { const p = -half + i * half * 2 / (n + 1); put(0.17, 0.02, p, h - 0.02); put(0.02, high, p, h - high); put(0.17, 0.02, p, h - high - 0.01); }
});
/** A lattice girder between two points at the same height. */
export const truss = spare(function (room, [x0, z0], [x1, z1], y, { size = 0.3 } = {}) {
  // Too thin to throw a shadow worth working out, and slow to work out.
  const m = once('lattice', () => { const one = new THREE.MeshStandardMaterial({ color: '#202227', roughness: 0.5, metalness: 0.4 }); one.userData.thin = true; return one; });
  const k = room.fixed, a = V(x0, y, z0), b = V(x1, y, z1), long = a.distanceTo(b), n = Math.round(long / size / 1.3), dir = b.clone().sub(a).normalize(), side = V(-dir.z, 0, dir.x).multiplyScalar(size / 2), p = (t, s, up) => { const q = a.clone().lerp(b, t).addScaledVector(side, s); return [q.x, y + up * size / 2, q.z]; };
  for (const s of [-1, 1]) for (const up of [-1, 1]) k.rod(p(0, s, up), p(1, s, up), 0.019, m, 10);
  for (let i = 0; i < n; ++i) { const f = i / n, t = (i + 1) / n, u = i % 2 ? 1 : -1; for (const s of [-1, 1]) k.rod(p(f, s, u), p(t, s, -u), 0.009, m, 4); for (const up of [-1, 1]) k.rod(p(f, u, up), p(t, -u, up), 0.009, m, 4); }
});
/** A round air duct with its seams, hangers and grilles. */
export const duct = spare(function (room, [x0, z0], [x1, z1], y, r = 0.22, tint = '#7f838a') {
  const { h } = room.size, k = room.fixed, long = Math.hypot(x1 - x0, z1 - z0), flat = Math.abs(x1 - x0) > Math.abs(z1 - z0), at_ = t => [x0 + (x1 - x0) * t, y, z0 + (z1 - z0) * t], m = plain(tint, 0.36, 0.5), n = Math.round(long / 1.15); k.rod(at_(0), at_(1), r, m, 36);
  for (let i = 0; i <= n; ++i) { const [x, , z] = at_(i / n); k.add(new THREE.TorusGeometry(r + 0.004, 0.012, 5, 28), m, x, y, z, 0, flat ? PI / 2 : 0); if (i % 2) for (const s of [-1, 1]) k.rod([x + (flat ? 0 : s * r), y, z + (flat ? s * r : 0)], [x + (flat ? 0 : s * r), h, z + (flat ? s * r : 0)], 0.004, iron(), 5); else if (i && i < n) { const [wide, deep] = flat ? [0.44, 0.13] : [0.13, 0.44]; k.box(wide, 0.03, deep, black(), x, y - r - 0.012, z, 0.004); } }
});
/** Stage lamps hanging from a girder, each turned to a point on the floor. */
export const cans = spare(function (room, y, list) {
  const k = room.fixed; for (const [x, z, tx, tz, c] of list) { const from = V(x, y - 0.3, z), dir = V(tx, 0.4, tz).sub(from).normalize(), q = t => from.clone().addScaledVector(dir, t).toArray(); k.rod([x, y, z], [x, y - 0.16, z], 0.012, black(), 8); k.rod(q(-0.14), q(0.13), 0.085, black(), 24); k.rod(q(-0.2), q(-0.14), 0.05, black(), 20); k.rod(q(0.13), q(0.134), 0.072, glow(c, 5), 24); for (const s of [-1, 1]) { const o = V(dir.z, 0, -dir.x).normalize().multiplyScalar(s * 0.1); k.rod([x, y - 0.16, z], [x + o.x, y - 0.3, z + o.z], 0.007, black(), 6); } }
});
/** An industrial bell lamp over a big floor. */
export const bell = spare(function (room, x, z, { y = 5.6, wide = 0.34, power = 22, colour = '#ffe6c8', reach = 13, shell: c = '#1d1f23' } = {}) {
  const { h } = room.size, k = room.fixed, line = [[1, 0], [0.95, 0.03], [0.62, 0.16], [0.16, 0.3], [0.11, 0.36], [0.09, 0.42]].map(([a, b]) => new THREE.Vector2(a * wide, b * wide * 1.5)); k.add(new THREE.LatheGeometry(line, 48), plain(c, 0.35, 0.4), x, y, z, 0, 0, 0, true); k.add(new THREE.LatheGeometry(line.map(p => new THREE.Vector2(p.x * 0.97, p.y - 0.006)).reverse(), 48), once('white enamel', () => new THREE.MeshStandardMaterial({ color: '#f4efe6', emissive: '#ffe2bd', emissiveIntensity: 0.75, roughness: 0.4 })), x, y, z, 0, 0, 0, true);
  k.add(new THREE.SphereGeometry(wide * 0.24, 20, 14), glow(colour, 8), x, y + wide * 0.16, z); k.tube(wide * 0.12, 0.12, black(), x, y + wide * 0.62, z); k.rod([x, y + wide * 0.6, z], [x, h, z], 0.007, iron(), 6); free(room, x, y - 0.12, z, power, colour, reach);
});
/** A cloth banner on the wall. */
export const banner = spare(function (room, x, z, turn, words, { wide = 0.9, high = 2.4, y = 3, colour = '#8d2230', ink = '#f1e6d2' } = {}) {
  const map = picture(`banner ${words} ${colour} ${wide / high}`, 512, Math.round(512 * high / wide), (g, w, h) => { g.fillStyle = colour; g.fillRect(0, 0, w, h); g.strokeStyle = ink; g.lineWidth = 7; g.strokeRect(26, 26, w - 52, h - 52); g.lineWidth = 2; g.strokeRect(40, 40, w - 80, h - 80); g.fillStyle = ink; g.textAlign = 'center'; g.textBaseline = 'middle'; const list = words.split(' '); let size = Math.min(150, (h - 150) / list.length * 0.8); g.font = `800 ${size}px Inter, system-ui`; const wideest = Math.max(...list.map(t => g.measureText(t).width)); size *= Math.min(1, (w - 130) / wideest); g.font = `800 ${size}px Inter, system-ui`; list.forEach((t, i) => g.fillText(t, w / 2, h / 2 + (i - (list.length - 1) / 2) * size * 1.16));
    const r = random(5), all = g.getImageData(0, 0, w, h), p = all.data; for (let i = 0; i < p.length; i += 4) { const v = 0.86 + r() * 0.16; p[i] *= v; p[i + 1] *= v; p[i + 2] *= v; } g.putImageData(all, 0, 0); });
  at(room, x, z, turn, k => { const g = new THREE.PlaneGeometry(wide, high, 18, 2), p = g.attributes.position; for (let i = 0; i < p.count; ++i) p.setZ(i, 0.05 + sin(p.getX(i) / wide * 9) * 0.012 * (0.5 - p.getY(i) / high)); g.computeVertexNormals(); k.add(g, once('banner' + words + colour, () => new THREE.MeshStandardMaterial({ map, roughness: 0.9, normalMap: photo('linen-n', '#8080ff', { times: [3, 7] }), side: THREE.DoubleSide })), 0, y + high / 2, 0, 0, 0, 0, true); k.rod([-wide / 2 - 0.06, y + high, 0.05], [wide / 2 + 0.06, y + high, 0.05], 0.014, brass()); for (const s of [-1, 1]) k.rod([s * wide * 0.4, y + high, 0], [s * wide * 0.4, y + high, 0.05], 0.008, brass()); });
});
/** Metal lockers along a wall. */
export function lockers(room, x, z, turn, n = 5, tint = '#4a2f33') {
  const wide = n * 0.36; at(room, x, z, turn, k => { const m = plain(tint, 0.42, 0.3); k.box(wide + 0.02, 0.08, 0.44, black(), 0, 0, 0.23, 0); for (let i = 0; i < n; ++i) { const px = (i + 0.5) * 0.36 - wide / 2; k.box(0.355, 1.76, 0.44, black(), px, 0.08, 0.22, 0.004); k.box(0.335, 1.72, 0.02, m, px, 0.1, 0.45, 0.006); for (let s = 0; s < 5; ++s) for (const y of [0.24, 1.52]) k.box(0.17, 0.008, 0.006, black(), px, y + s * 0.026, 0.461, 0); k.box(0.022, 0.12, 0.022, tin(), px + 0.12, 0.92, 0.47, 0.006); } }); wallBox(room, x, z, turn, wide, 0.48);
}
function wallBox(room, x, z, turn, wide, deep) { const side = Math.abs(sin(turn)) > 0.5, u = x + sin(turn) * deep, v = z + cos(turn) * deep; room.walls.push(side ? [Math.min(x, u), z - wide / 2, Math.max(x, u), z + wide / 2] : [x - wide / 2, Math.min(z, v), x + wide / 2, Math.max(z, v)]); }
/** Open shelves with rolled towels, bottles, balls or kettlebells. */
export function kitShelf(room, x, z, turn, wide = 1.5) {
  at(room, x, z, turn, k => { const oak = surface('oak'), r = random(14); for (const s of [-1, 1]) for (const dz of [0.03, 0.39]) k.box(0.035, 1.5, 0.035, black(), s * wide / 2, 0, dz, 0.004); for (const y of [0.16, 0.62, 1.08]) k.box(wide, 0.035, 0.42, oak, 0, y, 0.21, 0.004);
    for (let i = 0, n = Math.floor(wide / 0.24); i < n; ++i) { const px = (i + 0.5) * wide / n - wide / 2, s = 0.075 + (i % 3) * 0.012; k.add(new THREE.SphereGeometry(s, 24, 18).scale(1, 0.92, 1), plain('#1b1c20', 0.55, 0.3), px, 0.195 + s * 0.9, 0.22); k.add(new THREE.TorusGeometry(s * 0.6, 0.014, 10, 24), plain('#1b1c20', 0.5, 0.3), px, 0.195 + s * 1.85, 0.22); k.add(new THREE.CylinderGeometry(s * 0.45, s * 0.45, 0.004, 20), plain(['#8d2230', '#c79a4a', '#34424c'][i % 3], 0.6), px, 0.195 + s * 0.95, 0.22 + s * 0.97, PI / 2); }
    for (let i = 0, n = Math.floor(wide / 0.34); i < n; ++i) k.add(new THREE.SphereGeometry(0.135, 28, 20), surface('leather', ['#c98a62', '#7f5648', '#54585f'][i % 3]), (i + 0.5) * wide / n - wide / 2, 0.79, 0.21);
    for (let px = -wide / 2 + 0.1; px < wide / 2 - 0.06; px += 0.135) for (const up of [0, 0.118]) if (up === 0 || r() > 0.3) k.rod([px + up * 0.5, 1.178 + up, 0.06], [px + up * 0.5, 1.178 + up, 0.37], 0.06, surface('knit', r() > 0.7 ? '#a8404a' : '#d9d2c6'), 18); }); wallBox(room, x, z, turn, wide, 0.44);
}
/** A workbench: a thick oak top, red drawers, and a board of tools over it. */
export function workbench(room, x, z, turn, wide = 2.4) {
  at(room, x, z, turn, k => { const red = plain('#8d2230', 0.35, 0.4); k.box(wide, 0.07, 0.66, surface('oak'), 0, 0.86, 0.33, 0.01); for (const s of [-1, 1]) { k.box(0.62, 0.8, 0.56, red, s * (wide / 2 - 0.36), 0.05, 0.3, 0.012); for (let i = 0; i < 4; ++i) { k.box(0.56, 0.165, 0.012, red, s * (wide / 2 - 0.36), 0.085 + i * 0.187, 0.586, 0.006); k.box(0.4, 0.014, 0.022, tin(), s * (wide / 2 - 0.36), 0.2 + i * 0.187, 0.6, 0.004); } } k.box(wide - 1.4, 0.03, 0.5, surface('oak'), 0, 0.26, 0.3, 0.005); k.tube(0.15, 0.3, plain('#26303a', 0.4, 0.3), -0.18, 0.29, 0.3); k.tube(0.12, 0.22, plain('#c79a4a', 0.4, 0.3), 0.2, 0.29, 0.3);
    k.box(wide, 0.95, 0.024, surface('oak', '#b59a78'), 0, 1.12, 0.03, 0.004); for (let i = 0; i < 9; ++i) { const px = -wide / 2 + 0.16 + i * 0.13, l = 0.34 - i * 0.022; k.box(0.018, l, 0.008, tin(), px, 1.92 - l, 0.05, 0.002); for (const y of [1.92, 1.92 - l]) k.add(new THREE.TorusGeometry(0.02, 0.007, 8, 18), tin(), px, y, 0.05); }
    for (let i = 0; i < 4; ++i) { const px = 0.28 + i * 0.13; k.rod([px, 1.92, 0.055], [px, 1.79, 0.055], 0.017, i % 2 ? red : black(), 12); k.rod([px, 1.79, 0.055], [px, 1.6, 0.055], 0.005, tin(), 8); } k.rod([wide / 2 - 0.22, 1.88, 0.055], [wide / 2 - 0.22, 1.6, 0.055], 0.015, surface('oak'), 10); k.box(0.17, 0.05, 0.05, black(), wide / 2 - 0.22, 1.86, 0.06, 0.008); for (let i = 0; i < 6; ++i) k.tube(0.028, 0.09, plain(['#8d2230', '#c79a4a', '#34424c'][i % 3], 0.4), -0.28 + i * 0.11, 1.2, 0.09); k.box(0.7, 0.02, 0.12, black(), 0, 1.18, 0.09, 0.003);
    k.box(0.32, 0.18, 0.2, red, -wide / 2 + 0.4, 0.93, 0.3, 0.015); k.rod([-wide / 2 + 0.29, 1.16, 0.3], [-wide / 2 + 0.51, 1.16, 0.3], 0.009, tin()); k.box(wide - 0.4, 0.04, 0.09, black(), 0, 2.16, 0.12, 0.006); k.box(wide - 0.46, 0.01, 0.06, glow('#ffe6c8', 6), 0, 2.152, 0.12, 0); }); free(room, x + sin(turn) * 0.4, 2.05, z + cos(turn) * 0.4, 7, '#ffe2bd', 6); wallBox(room, x, z, turn, wide, 0.68);
}
/** A roller door of steel slats, shut. */
export function shutter(room, x, z, turn, wide = 3.2, high = 2.8) {
  at(room, x, z, turn, k => { const m = plain('#7d828a', 0.45, 0.35), n = Math.round(high / 0.1); for (let i = 0; i < n; ++i) k.rod([-wide / 2, 0.05 + i * high / n, 0.03], [wide / 2, 0.05 + i * high / n, 0.03], 0.052, m, 14); for (const s of [-1, 1]) k.box(0.14, high + 0.1, 0.12, black(), s * (wide / 2 + 0.05), 0, 0.06, 0.006); k.box(wide + 0.3, 0.42, 0.42, black(), 0, high, 0.21, 0.02); k.box(wide, 0.07, 0.1, plain('#c79a3f', 0.5), 0, 0.02, 0.07, 0.006); });
}
/** Dark rubber tiles with coloured flecks, as gyms lay them. */
export function rubber(room, x, z, wide, deep, fleck = '#8d4a50') {
  const map = picture('rubber ' + fleck, 512, 512, (g, w, h) => { const r = random(8); g.fillStyle = '#24262a'; g.fillRect(0, 0, w, h); for (let i = 0; i < 5200; ++i) { g.fillStyle = r() > 0.72 ? fleck : r() > 0.5 ? '#6d7278' : '#121316'; g.globalAlpha = 0.35 + r() * 0.5; g.fillRect(r() * w, r() * h, 1 + r() * 3, 1 + r() * 3); } g.globalAlpha = 1; g.strokeStyle = '#0c0d0f'; g.lineWidth = 3; g.strokeRect(0, 0, w, h); });
  const m = once('rubber' + fleck, () => { map.wrapS = map.wrapT = THREE.RepeatWrapping; return new THREE.MeshStandardMaterial({ map, roughness: 0.94, normalMap: photo('concrete-n', '#8080ff'), normalScale: new THREE.Vector2(0.7, 0.7) }); }), g = new THREE.PlaneGeometry(wide, deep), uv = g.attributes.uv; for (let i = 0; i < uv.count; ++i) uv.setXY(i, uv.getX(i) * Math.round(wide), uv.getY(i) * Math.round(deep));
  room.fixed.box(wide + 0.05, 0.012, deep + 0.05, plain('#141518', 0.9), x, 0, z, 0.004); room.fixed.add(g, m, x, 0.0135, z, -PI / 2, 0, 0, true);
}
/** A lamp in a wire cage, for walls outside. */
export const cage = spare(function (room, x, z, turn, { y = 3, power = 9, colour = '#ffbf80', reach = 8 } = {}) {
  at(room, x, z, turn, k => { k.box(0.13, 0.13, 0.07, black(), 0, -0.02, 0.035, 0.01); k.rod([0, 0.05, 0.05], [0, 0.08, 0.24], 0.016, black(), 10); k.tube(0.07, 0.07, black(), 0, 0.02, 0.24, 0.05); k.add(new THREE.CapsuleGeometry(0.045, 0.09, 6, 16), glow(colour, 6), 0, -0.07, 0.24); for (let i = 0; i < 6; ++i) { const a = i * PI / 3, sx = sin(a) * 0.075, sz = cos(a) * 0.075; k.rod([sx, 0.03, 0.24 + sz], [sx, -0.15, 0.24 + sz], 0.004, black(), 5); k.rod([sx, -0.15, 0.24 + sz], [0, -0.2, 0.24], 0.004, black(), 5); } for (const up of [-0.03, -0.12]) k.add(new THREE.TorusGeometry(0.076, 0.004, 5, 24), black(), 0, up, 0.24, PI / 2); }, y); free(room, x + sin(turn) * 0.45, y - 0.1, z + cos(turn) * 0.45, power, colour, reach);
});
