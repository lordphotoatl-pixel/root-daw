// How a kart drives. The server decides where everybody is; a page runs the same code for its own kart, so it answers at once
// and doesn't wait for the server. Flat, without a wheel-by-wheel model: a heading, a speed and how much it slides.
export const STEP = 1 / 60;
const { hypot, sin, cos, min, max, abs, atan2, PI } = Math, clamp = (v, a, b) => max(a, min(b, v));
const TOP = 19, SPACE = 1.6, VERGE = 2.6;

/** A smooth loop through these points, cut into even pieces. */
function loop(name, half, through, pads, cans) {
  const fine = []; for (let i = 0; i < through.length; ++i) { const [p, a, b, q] = [-1, 0, 1, 2].map(k => through[(i + k + through.length) % through.length]); for (let k = 0; k < 40; ++k) { const t = k / 40, f = d => 0.5 * (2 * a[d] + (b[d] - p[d]) * t + (2 * p[d] - 5 * a[d] + 4 * b[d] - q[d]) * t * t + (3 * a[d] - p[d] - 3 * b[d] + q[d]) * t * t * t); fine.push([f(0), f(1)]); } }
  const gaps = fine.map((p, i) => { const q = fine[(i + 1) % fine.length]; return hypot(q[0] - p[0], q[1] - p[1]); }), long = gaps.reduce((n, g) => n + g, 0), n = Math.round(long / SPACE), points = [];
  for (let i = 0, k = 0, gone = 0; i < n; ++i) { const want = i * long / n; while (gone + gaps[k] < want) gone += gaps[k++]; const t = (want - gone) / gaps[k], p = fine[k], q = fine[(k + 1) % fine.length]; points.push({ x: p[0] + (q[0] - p[0]) * t, z: p[1] + (q[1] - p[1]) * t }); }
  points.forEach((p, i) => { const a = points[(i + n - 1) % n], b = points[(i + 1) % n], d = hypot(b.x - a.x, b.z - a.z); p.tx = (b.x - a.x) / d; p.tz = (b.z - a.z) / d; });
  /** How sharp it turns there: above zero to the left, as it's driven. */
  points.forEach((p, i) => { const q = points[(i + 4) % n], o = points[(i + n - 4) % n]; p.bend = (o.tz * q.tx - o.tx * q.tz) / (SPACE * 8); });
  const spot = ([share, off]) => { const at = Math.round(share * n) % n, p = points[at]; return { at, off: off * half, x: p.x + p.tz * off * half, z: p.z - p.tx * off * half, a: atan2(p.tx, p.tz) }; };
  return { name, half, long, points, pads: pads.map(spot), cans: cans.map(spot) };
}
export const TRACKS = {
  harbour: loop('Harbour Run', 4.6, [[-10, -46], [30, -47], [62, -38], [70, -12], [48, 4], [22, 0], [8, 14], [22, 34], [10, 50], [-22, 48], [-36, 28], [-60, 20], [-70, -6], [-54, -34]], [[0.16, 0.3], [0.52, -0.3], [0.83, 0]], [[0.09, -0.5], [0.09, 0], [0.09, 0.5], [0.4, -0.5], [0.4, 0.5], [0.68, -0.5], [0.68, 0], [0.68, 0.5]]),
  heights: loop('Night Heights', 4.4, [[-20, -52], [22, -54], [44, -38], [30, -18], [40, 4], [68, 12], [70, 40], [42, 52], [14, 38], [-6, 18], [-28, 26], [-40, 50], [-68, 46], [-74, 16], [-52, -4], [-34, -20], [-46, -40]], [[0.05, 0], [0.33, 0.4], [0.61, -0.4], [0.9, 0]], [[0.18, -0.5], [0.18, 0.5], [0.45, -0.5], [0.45, 0], [0.45, 0.5], [0.78, -0.5], [0.78, 0.5]]),
};
/** A kart standing so many metres past the line and so far to the side. */
export function place(track, metres, off) { const n = track.points.length, i = Math.round(metres / (track.long / n)), at = (i % n + n) % n, p = track.points[at]; return { x: p.x + p.tz * off, z: p.z - p.tx * off, a: atan2(p.tx, p.tz), vx: 0, vz: 0, v: 0, wheel: 0, drift: 0, charge: 0, boost: 0, at, lap: Math.floor(i / n), can: 0, best: 1 }; }
export const grid = (track, i) => place(track, -5 - i * 2.2, (i % 2 ? -1 : 1) * 1.9);
/** How far it has come, in pieces of the track. */
export const gone = (k, track) => k.lap * track.points.length + k.at;

/** One sixtieth of a second. input: g from -1 (brake) to 1, t from -1 (right) to 1 (left), d while drifting. */
export function drive(k, input, track) {
  const { points, half } = track, n = points.length; let fx = sin(k.a), fz = cos(k.a), v = k.vx * fx + k.vz * fz, side = k.vx * fz - k.vz * fx;
  let p = points[k.at]; const wide = (k.x - p.x) * p.tz - (k.z - p.z) * p.tx, grass = abs(wide) > half;
  k.wheel += clamp(input.t - k.wheel, -7 * STEP, 7 * STEP);
  if (input.d && !k.drift && v > 7 && abs(input.t) > 0.3) k.drift = input.t > 0 ? 1 : -1;
  if (k.drift && (!input.d || v < 5)) { if (k.charge > 0.75 && !input.d) k.boost = max(k.boost, k.charge > 1.6 ? 1.3 : 0.7); k.drift = 0; k.charge = 0; }
  if (k.drift) k.charge = min(2, k.charge + STEP * (0.75 + 0.35 * input.t * k.drift) * (grass ? 0 : 1));
  k.boost = max(0, k.boost - STEP); const top = (grass && !k.boost ? 8 : TOP) * k.best + (k.boost ? 6 : 0);
  if (input.g > 0) v += v < top * input.g ? (k.boost ? 26 : 13 * (1 - v / (top * 1.25))) * STEP : -min(9 * STEP, v - top * input.g); else if (input.g < 0) v -= v > 0 ? min(22 * STEP * -input.g + 0, v + 1) : v > -5 ? 6 * STEP : 0; else v -= clamp(v, -5 * STEP, 5 * STEP); if (v > top) v -= min(v - top, 14 * STEP);
  const speed = abs(v), rate = k.drift ? k.drift * 1.18 + k.wheel * 0.85 : k.wheel * 2.05; k.a += rate * (speed / (speed + 3.4)) * (v < 0 ? -1 : 1) * STEP;
  // The heading turns first and the kart follows, slowly while it drifts.
  const nx = sin(k.a), nz = cos(k.a), mx = fx * v + fz * side, mz = fz * v - fx * side; v = mx * nx + mz * nz + (v > 0 ? 1 : -1) * 0; side = mx * nz - mz * nx; const lost = abs(side); side *= 1 - (k.drift ? 3.2 : 11) * STEP; v += (v > 0 ? 0.62 : 0) * (lost - abs(side)); fx = nx; fz = nz;
  k.vx = fx * v + fz * side; k.vz = fz * v - fx * side; k.x += k.vx * STEP; k.z += k.vz * STEP;
  // Which piece of the track it's on, looking only nearby, so nobody can cut across.
  const was = k.at; let best = Infinity, at = was; for (let i = -5; i <= 5; ++i) { const c = (was + i + n) % n, q = points[c], d = (k.x - q.x) ** 2 + (k.z - q.z) ** 2; if (d < best) { best = d; at = c; } } if (at - was > n / 2) --k.lap; else if (was - at > n / 2) ++k.lap; k.at = at;
  p = points[at]; const off = (k.x - p.x) * p.tz - (k.z - p.z) * p.tx, most = half + VERGE; k.hit = 0;
  if (abs(off) > most) { const s = off > 0 ? 1 : -1, wx = p.tz * s, wz = -p.tx * s, into = k.vx * wx + k.vz * wz; k.x -= wx * (abs(off) - most); k.z -= wz * (abs(off) - most); if (into > 0) { k.vx = (k.vx - wx * into * 1.3) * 0.985; k.vz = (k.vz - wz * into * 1.3) * 0.985; k.hit = into; } }
  for (const o of track.pads) if (abs(o.at - k.at) < 2 && abs(off - o.off) < 1.5) k.boost = max(k.boost, 0.9);
  k.v = k.vx * fx + k.vz * fz; if (k.a > PI) k.a -= PI * 2; else if (k.a < -PI) k.a += PI * 2; return k;
}
