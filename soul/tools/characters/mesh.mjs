// Turns a distance function into triangles, and triangles into fewer triangles.
const E = 6e-4;
export function gradient(f, x, y, z, e = E) {
  const a = f(x + e, y - e, z - e), b = f(x - e, y - e, z + e), c = f(x - e, y + e, z - e), d = f(x + e, y + e, z + e);
  const gx = a - b - c + d, gy = -a - b + c + d, gz = -a + b - c + d, l = Math.hypot(gx, gy, gz) || 1;
  return [gx / l, gy / l, gz / l, l / (4 * e)];
}
/** Surface nets over a box [x0,y0,z0,x1,y1,z1] in cells of size s. `prepare(cx,cy,cz,r)` may give a cheaper function for one block. */
export function surface(f, bounds, s, slack = 1.9, prepare) {
  const [x0, y0, z0, x1, y1, z1] = bounds, nx = Math.ceil((x1 - x0) / s) + 1, ny = Math.ceil((y1 - y0) / s) + 1, nz = Math.ceil((z1 - z0) / s) + 1, B = 8;
  const v = new Float32Array(nx * ny * nz).fill(1), at = (i, j, k) => i + nx * (j + ny * k), half = B * s / 2, reach = half * 1.7321 + s;
  for (let k = 0; k < nz; k += B) for (let j = 0; j < ny; j += B) for (let i = 0; i < nx; i += B) {
    const cx = x0 + i * s + half, cy = y0 + j * s + half, cz = z0 + k * s + half, g = prepare ? prepare(cx, cy, cz, reach) : f, d = g ? g(cx, cy, cz) : 1;
    const far = Math.abs(d) > reach * slack + (slack > 1.2 ? 0.004 : 0);
    for (let c = k; c < Math.min(nz, k + B); ++c) for (let b = j; b < Math.min(ny, j + B); ++b) for (let a = i; a < Math.min(nx, i + B); ++a) v[at(a, b, c)] = far ? d : g(x0 + a * s, y0 + b * s, z0 + c * s);
  }
  const ids = new Int32Array(nx * ny * nz).fill(-1), pos = [], tri = [];
  for (let k = 0; k < nz - 1; ++k) for (let j = 0; j < ny - 1; ++j) for (let i = 0; i < nx - 1; ++i) {
    let n = 0, sx = 0, sy = 0, sz = 0;
    const q = (a, b, c) => v[at(i + a, j + b, k + c)];
    const edge = (a, b, c, d, e, g) => { const p = q(a, b, c), r = q(d, e, g); if ((p < 0) !== (r < 0)) { const t = p / (p - r); sx += a + (d - a) * t; sy += b + (e - b) * t; sz += c + (g - c) * t; ++n; } };
    edge(0, 0, 0, 1, 0, 0); edge(0, 1, 0, 1, 1, 0); edge(0, 0, 1, 1, 0, 1); edge(0, 1, 1, 1, 1, 1);
    edge(0, 0, 0, 0, 1, 0); edge(1, 0, 0, 1, 1, 0); edge(0, 0, 1, 0, 1, 1); edge(1, 0, 1, 1, 1, 1);
    edge(0, 0, 0, 0, 0, 1); edge(1, 0, 0, 1, 0, 1); edge(0, 1, 0, 0, 1, 1); edge(1, 1, 0, 1, 1, 1);
    if (n) { ids[at(i, j, k)] = pos.length / 3; pos.push(x0 + (i + sx / n) * s, y0 + (j + sy / n) * s, z0 + (k + sz / n) * s); }
  }
  const quad = (a, b, c, d, flip) => { if (a < 0 || b < 0 || c < 0 || d < 0) return; if (flip) tri.push(a, c, b, a, d, c); else tri.push(a, b, c, a, c, d); };
  for (let k = 1; k < nz - 1; ++k) for (let j = 1; j < ny - 1; ++j) for (let i = 1; i < nx - 1; ++i) {
    const o = v[at(i, j, k)] < 0;
    if (o !== v[at(i + 1, j, k)] < 0) quad(ids[at(i, j - 1, k - 1)], ids[at(i, j, k - 1)], ids[at(i, j, k)], ids[at(i, j - 1, k)], !o);
    if (o !== v[at(i, j + 1, k)] < 0) quad(ids[at(i - 1, j, k - 1)], ids[at(i - 1, j, k)], ids[at(i, j, k)], ids[at(i, j, k - 1)], !o);
    if (o !== v[at(i, j, k + 1)] < 0) quad(ids[at(i - 1, j - 1, k)], ids[at(i, j - 1, k)], ids[at(i, j, k)], ids[at(i - 1, j, k)], !o);
  }
  const m = { pos: Float32Array.from(pos), tri: Uint32Array.from(tri) };
  settle(m, f, s * 0.7);
  return m;
}
/** Moves points onto the real surface. */
export function settle(m, f, most) {
  for (let i = 0; i < m.pos.length; i += 3) for (let r = 0; r < 2; ++r) {
    const [gx, gy, gz, g] = gradient(f, m.pos[i], m.pos[i + 1], m.pos[i + 2]), d = f(m.pos[i], m.pos[i + 1], m.pos[i + 2]) / Math.max(0.5, g), k = Math.max(-most, Math.min(most, d)) * 0.8;
    m.pos[i] -= gx * k; m.pos[i + 1] -= gy * k; m.pos[i + 2] -= gz * k;
  }
}
/** Keeps the triangles `keep(cx, cy, cz)` says yes to. */
export function only(m, keep) {
  const tri = [];
  for (let i = 0; i < m.tri.length; i += 3) { const [a, b, c] = [m.tri[i] * 3, m.tri[i + 1] * 3, m.tri[i + 2] * 3], p = m.pos; if (keep((p[a] + p[b] + p[c]) / 3, (p[a + 1] + p[b + 1] + p[c + 1]) / 3, (p[a + 2] + p[b + 2] + p[c + 2]) / 3)) tri.push(m.tri[i], m.tri[i + 1], m.tri[i + 2]); }
  return tidy({ pos: m.pos, tri });
}
export function tidy(m) { const map = new Int32Array(m.pos.length / 3).fill(-1), pos = [], tri = []; for (const v of m.tri) { if (map[v] < 0) { map[v] = pos.length / 3; pos.push(m.pos[v * 3], m.pos[v * 3 + 1], m.pos[v * 3 + 2]); } tri.push(map[v]); } return { pos: Float32Array.from(pos), tri: Uint32Array.from(tri) }; }

/** Fewer triangles, by folding up the edges that matter least. `care(x,y,z)` over 1 keeps more detail there. */
export function reduce(m, target, care) {
  const n = m.pos.length / 3, pos = Float64Array.from(m.pos), tri = Uint32Array.from(m.tri), count = tri.length / 3, Q = new Float64Array(n * 10), alive = new Uint8Array(count).fill(1), of = Array.from({ length: n }, () => []), ver = new Uint32Array(n), gone = new Uint8Array(n), weight = new Float64Array(n);
  for (let i = 0; i < n; ++i) weight[i] = care ? care(pos[i * 3], pos[i * 3 + 1], pos[i * 3 + 2]) : 1;
  const normal = (a, b, c) => { const ux = pos[b * 3] - pos[a * 3], uy = pos[b * 3 + 1] - pos[a * 3 + 1], uz = pos[b * 3 + 2] - pos[a * 3 + 2], vx = pos[c * 3] - pos[a * 3], vy = pos[c * 3 + 1] - pos[a * 3 + 1], vz = pos[c * 3 + 2] - pos[a * 3 + 2]; return [uy * vz - uz * vy, uz * vx - ux * vz, ux * vy - uy * vx]; };
  const plane = (v, x, y, z, d, w) => { const q = v * 10; Q[q] += w * x * x; Q[q + 1] += w * x * y; Q[q + 2] += w * x * z; Q[q + 3] += w * x * d; Q[q + 4] += w * y * y; Q[q + 5] += w * y * z; Q[q + 6] += w * y * d; Q[q + 7] += w * z * z; Q[q + 8] += w * z * d; Q[q + 9] += w * d * d; };
  const edges = new Map(), key = (a, b) => a < b ? a * n + b : b * n + a;
  for (let t = 0; t < count; ++t) {
    const v = [tri[t * 3], tri[t * 3 + 1], tri[t * 3 + 2]], [x, y, z] = normal(...v), l = Math.hypot(x, y, z) || 1e-12, d = -(x * pos[v[0] * 3] + y * pos[v[0] * 3 + 1] + z * pos[v[0] * 3 + 2]) / l;
    for (const a of v) { of[a].push(t); plane(a, x / l, y / l, z / l, d, l); }
    for (let e = 0; e < 3; ++e) { const k = key(v[e], v[(e + 1) % 3]); edges.set(k, edges.has(k) ? -1 : t); }
  }
  const rim = new Uint8Array(n);
  for (const [k, t] of edges) if (t >= 0) {       // an open edge: hold it in place
    const a = Math.floor(k / n), b = k % n, [nx, ny, nz] = normal(tri[t * 3], tri[t * 3 + 1], tri[t * 3 + 2]), ex = pos[b * 3] - pos[a * 3], ey = pos[b * 3 + 1] - pos[a * 3 + 1], ez = pos[b * 3 + 2] - pos[a * 3 + 2];
    const px = ny * ez - nz * ey, py = nz * ex - nx * ez, pz = nx * ey - ny * ex, l = Math.hypot(px, py, pz) || 1e-12, d = -(px * pos[a * 3] + py * pos[a * 3 + 1] + pz * pos[a * 3 + 2]) / l, w = (ex * ex + ey * ey + ez * ez) * 60;
    rim[a] = rim[b] = 1; plane(a, px / l, py / l, pz / l, d, w); plane(b, px / l, py / l, pz / l, d, w);
  }
  const heap = [], less = (a, b) => a.c < b.c;
  const push = o => { let i = heap.length; heap.push(o); while (i) { const p = (i - 1) >> 1; if (!less(heap[i], heap[p])) break; [heap[i], heap[p]] = [heap[p], heap[i]]; i = p; } };
  const pop = () => { const top = heap[0], last = heap.pop(); if (heap.length) { heap[0] = last; let i = 0; for (;;) { let c = i * 2 + 1; if (c >= heap.length) break; if (c + 1 < heap.length && less(heap[c + 1], heap[c])) ++c; if (!less(heap[c], heap[i])) break; [heap[i], heap[c]] = [heap[c], heap[i]]; i = c; } } return top; };
  const q = new Float64Array(10), cost = (x, y, z) => q[0] * x * x + 2 * q[1] * x * y + 2 * q[2] * x * z + 2 * q[3] * x + q[4] * y * y + 2 * q[5] * y * z + 2 * q[6] * y + q[7] * z * z + 2 * q[8] * z + q[9];
  const consider = (a, b) => {
    for (let i = 0; i < 10; ++i) q[i] = Q[a * 10 + i] + Q[b * 10 + i];
    const A = q[0], B = q[1], C = q[2], D = q[4], F = q[5], G = q[7], det = A * (D * G - F * F) - B * (B * G - F * C) + C * (B * F - D * C), ax = pos[a * 3], ay = pos[a * 3 + 1], az = pos[a * 3 + 2], bx = pos[b * 3], by = pos[b * 3 + 1], bz = pos[b * 3 + 2], l2 = (ax - bx) ** 2 + (ay - by) ** 2 + (az - bz) ** 2;
    let best = [(ax + bx) / 2, (ay + by) / 2, (az + bz) / 2], c = cost(...best);
    const scale = (A + D + G) ** 3;
    if (Math.abs(det) > scale * 1e-5) { const p = -q[3], r = -q[6], s = -q[8], x = (p * (D * G - F * F) - B * (r * G - F * s) + C * (r * F - D * s)) / det, y = (A * (r * G - F * s) - p * (B * G - F * C) + C * (B * s - r * C)) / det, z = (A * (D * s - r * F) - B * (B * s - r * C) + p * (B * F - D * C)) / det; if ((x - best[0]) ** 2 + (y - best[1]) ** 2 + (z - best[2]) ** 2 < l2) { const v = cost(x, y, z); if (v < c) { c = v; best = [x, y, z]; } } }
    for (const e of [[ax, ay, az], [bx, by, bz]]) { const v = cost(...e); if (v < c) { c = v; best = e; } }
    const w = Math.max(weight[a], weight[b]);
    push({ c: (Math.max(c, 0) + l2 * l2 * 0.02) * w * w, a, b, va: ver[a], vb: ver[b], p: best });
  };
  for (const k of edges.keys()) consider(Math.floor(k / n), k % n);
  let left = count;
  while (left > target && heap.length) {
    const { a, b, va, vb, p } = pop();
    if (gone[a] || gone[b] || ver[a] !== va || ver[b] !== vb) continue;
    if (rim[a] !== rim[b]) { const r = rim[a] ? a : b; p[0] = pos[r * 3]; p[1] = pos[r * 3 + 1]; p[2] = pos[r * 3 + 2]; }
    // The two ends may share no more than two neighbours, and no triangle may turn over.
    const near = v => { const s = new Set(); for (const t of of[v]) if (alive[t]) for (let e = 0; e < 3; ++e) s.add(tri[t * 3 + e]); s.delete(v); return s; }, na = near(a), nb = near(b);
    let shared = 0; for (const v of na) if (nb.has(v)) ++shared;
    if (shared > 2) continue;
    let bad = false;
    for (const [v, w] of [[a, b], [b, a]]) for (const t of of[v]) {
      if (!alive[t] || bad) continue;
      const c = [tri[t * 3], tri[t * 3 + 1], tri[t * 3 + 2]]; if (c.includes(w)) continue;
      const o = normal(...c), k = v * 3, sx = pos[k], sy = pos[k + 1], sz = pos[k + 2]; pos[k] = p[0]; pos[k + 1] = p[1]; pos[k + 2] = p[2]; const u = normal(...c); pos[k] = sx; pos[k + 1] = sy; pos[k + 2] = sz;
      if (o[0] * u[0] + o[1] * u[1] + o[2] * u[2] < 0.25 * Math.hypot(...o) * Math.hypot(...u)) bad = true;
    }
    if (bad) continue;
    pos[a * 3] = p[0]; pos[a * 3 + 1] = p[1]; pos[a * 3 + 2] = p[2]; weight[a] = Math.max(weight[a], weight[b]); rim[a] |= rim[b];
    for (let i = 0; i < 10; ++i) Q[a * 10 + i] += Q[b * 10 + i];
    for (const t of of[b]) { if (!alive[t]) continue; const c = t * 3; if (tri[c] === a || tri[c + 1] === a || tri[c + 2] === a) { alive[t] = 0; --left; } else { for (let e = 0; e < 3; ++e) if (tri[c + e] === b) tri[c + e] = a; of[a].push(t); } }
    of[a] = of[a].filter(t => alive[t]); gone[b] = 1; ++ver[a];
    for (const v of near(a)) consider(a, v);
  }
  const out = []; for (let t = 0; t < count; ++t) if (alive[t]) out.push(tri[t * 3], tri[t * 3 + 1], tri[t * 3 + 2]);
  return tidy({ pos, tri: out });
}

/** Cuts a mesh cleanly where clip passes 0, like scissors through cloth. */
export function snip(m, clip) {
  const n = m.pos.length / 3, pos = [...m.pos], tri = [], c = new Float64Array(n), made = new Map(); for (let i = 0; i < n; ++i) { c[i] = clip(pos[i * 3], pos[i * 3 + 1], pos[i * 3 + 2]); if (Math.abs(c[i]) < 2e-4) c[i] = -1e-9; }
  const between = (a, b) => { const k = a < b ? a * n + b : b * n + a; let v = made.get(k); if (v === undefined) { let lo = 0, hi = 1; const at = t => [0, 1, 2].map(i => pos[a * 3 + i] + (pos[b * 3 + i] - pos[a * 3 + i]) * t), inside = c[a] < 0; for (let i = 0; i < 12; ++i) { const t = (lo + hi) / 2; if ((clip(...at(t)) < 0) === inside) lo = t; else hi = t; } v = pos.length / 3; pos.push(...at((lo + hi) / 2)); made.set(k, v); } return v; };
  for (let i = 0; i < m.tri.length; i += 3) { const v = [m.tri[i], m.tri[i + 1], m.tri[i + 2]], poly = []; for (let e = 0; e < 3; ++e) { const a = v[e], b = v[(e + 1) % 3]; if (c[a] < 0) poly.push(a); if ((c[a] < 0) !== (c[b] < 0)) poly.push(between(a, b)); } for (let e = 1; e + 1 < poly.length; ++e) tri.push(poly[0], poly[e], poly[e + 1]); }
  return tidy({ pos, tri });
}

/** A hem: a smooth rounded strip that runs along the cut edge of a cloth where `clip` passes 0. `around` points along it, `off` moves it into the cloth (or past the edge, below 0). */
export function rim(m, f, { clip, wide, thick, off = wide * 0.3 }, around, sides = 8) {
  const n = m.pos.length / 3, p = m.pos, seen = new Map(), next = new Map(), P = v => [p[v * 3], p[v * 3 + 1], p[v * 3 + 2]], out = { pos: [], normal: [], tri: [] };
  for (let i = 0; i < m.tri.length; i += 3) for (let e = 0; e < 3; ++e) { const a = m.tri[i + e], b = m.tri[i + (e + 1) % 3], back = b * n + a; if (seen.has(back)) seen.delete(back); else seen.set(a * n + b, 1); }
  for (const k of seen.keys()) { const a = Math.floor(k / n), b = k % n; if (Math.abs(clip(...P(a))) < 0.0016 && Math.abs(clip(...P(b))) < 0.0016) next.set(a, b); }
  const ends = new Set(next.values()), starts = [...next.keys()].filter(a => !ends.has(a)), chains = [];
  for (const from of [...starts, ...next.keys()]) { if (!next.has(from)) continue; const chain = [from]; let v = from; while (next.has(v)) { const w = next.get(v); next.delete(v); chain.push(w); v = w; } chains.push({ line: chain.map(P), loop: v === from }); }
  const land = q => { for (let r = 0; r < 3; ++r) { const [x, y, z, l] = gradient(f, ...q), d = f(...q) / Math.max(0.5, l); q[0] -= x * d; q[1] -= y * d; q[2] -= z * d; } return q; };
  for (const { line, loop } of chains) {
    const far = [0]; for (let i = 1; i < line.length; ++i) far.push(far[i - 1] + Math.hypot(...[0, 1, 2].map(k => line[i][k] - line[i - 1][k])));
    const long = far.at(-1); if (long < 0.05) continue;
    const at = (list, count) => { const o = []; let j = 1; for (let i = 0; i < (loop ? count : count + 1); ++i) { const s = long * i / count; while (j < far.length - 1 && far[j] < s) ++j; const t = Math.min(1, Math.max(0, (s - far[j - 1]) / (far[j] - far[j - 1] || 1))); o.push([0, 1, 2].map(k => list[j - 1][k] + (list[j][k] - list[j - 1][k]) * t)); } return o; };
    const M = Math.max(48, Math.round(long / 0.004)); let fine = at(line, M); const L = fine.length, get = (l, i) => loop ? l[(i + L) % L] : l[Math.max(0, Math.min(L - 1, i))];
    for (let r = 0; r < 14; ++r) fine = fine.map((q, i) => !loop && (i === 0 || i === L - 1) ? q : [0, 1, 2].map(k => q[k] * 0.5 + (get(fine, i - 1)[k] + get(fine, i + 1)[k]) * 0.25));
    const count = Math.max(8, Math.round(around * Math.min(1, long / 0.6))), base = out.pos.length / 3, rings = loop ? count : count + 1;
    for (let i = 0; i < rings; ++i) {
      const c = i / count * (loop ? L : L - 1), i0 = Math.floor(c), t = c - i0, q = land([0, 1, 2].map(k => get(fine, i0)[k] * (1 - t) + get(fine, i0 + 1)[k] * t)), a = get(fine, i0 - 2), b = get(fine, i0 + 3), T = [0, 1, 2].map(k => b[k] - a[k]), N = gradient(f, ...q);
      let S = [T[1] * N[2] - T[2] * N[1], T[2] * N[0] - T[0] * N[2], T[0] * N[1] - T[1] * N[0]]; const l = Math.hypot(...S) || 1; S = S.map(v => v / l); const e = 0.002, turned = clip(q[0] + S[0] * e, q[1] + S[1] * e, q[2] + S[2] * e) > clip(q[0] - S[0] * e, q[1] - S[1] * e, q[2] - S[2] * e); if (turned) S = S.map(v => -v);
      for (let s = 0; s < sides; ++s) {
        const A = s / sides * Math.PI * 2, ca = Math.cos(A), sa = Math.sin(A), round = v => Math.sign(v) * Math.sqrt(Math.abs(v)), u = round(ca) * wide / 2 + off, h = round(sa) * thick, on = land([0, 1, 2].map(k => q[k] + S[k] * u)), g = gradient(f, ...on), up = sa * Math.abs(sa) * wide, side = ca * Math.abs(ca) * thick * 1.4, w = [0, 1, 2].map(k => g[k] * up + S[k] * side), wl = Math.hypot(...w) || 1;
        out.pos.push(on[0] + g[0] * h, on[1] + g[1] * h, on[2] + g[2] * h); out.normal.push(w[0] / wl, w[1] / wl, w[2] / wl);
      }
    }
    const tri = []; for (let i = 0; i < count; ++i) { const a = base + i * sides, b = base + ((i + 1) % rings) * sides; for (let s = 0; s < sides; ++s) { const t = (s + 1) % sides; tri.push(a + s, b + s, b + t, a + s, b + t, a + t); } }
    if (!loop) for (const [a, d] of [[base, 1], [base + count * sides, -1]]) for (let s = 1; s + 1 < sides; ++s) tri.push(a, a + (d > 0 ? s : s + 1), a + (d > 0 ? s + 1 : s));
    const X = v => out.pos.slice(v * 3, v * 3 + 3), [a, b, c] = [X(tri[0]), X(tri[1]), X(tri[2])], u = [0, 1, 2].map(k => b[k] - a[k]), v = [0, 1, 2].map(k => c[k] - a[k]), nn = out.normal.slice(tri[0] * 3, tri[0] * 3 + 3), way = (u[1] * v[2] - u[2] * v[1]) * nn[0] + (u[2] * v[0] - u[0] * v[2]) * nn[1] + (u[0] * v[1] - u[1] * v[0]) * nn[2];
    for (let i = 0; i < tri.length; i += 3) way < 0 ? out.tri.push(tri[i], tri[i + 2], tri[i + 1]) : out.tri.push(tri[i], tri[i + 1], tri[i + 2]);
  }
  return out;
}
