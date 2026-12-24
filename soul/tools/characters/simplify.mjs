// Makes a mesh with a picture on it lighter. Points are only ever dropped, never moved, so every level shares one set of points and the picture stays put.
// targets: [{ to, slack, loose }]. slack: how far (metres) the surface may stray. loose: the picture isn't used at this level, so its cuts don't matter.
export function simplify({ pos, tri, care, color }, targets) {
  const n = pos.length / 3, spot = new Int32Array(n), where = new Map(), P = []; for (let i = 0; i < n; ++i) { const k = [0, 1, 2].map(q => Math.round(pos[i * 3 + q] * 20000)).join(); let s = where.get(k); if (s === undefined) { where.set(k, s = P.length); P.push([pos[i * 3], pos[i * 3 + 1], pos[i * 3 + 2]]); } spot[i] = s; }
  const T = [], around = P.map(() => new Set()), Q = P.map(() => new Float64Array(10)); const sub = (a, b) => [a[0] - b[0], a[1] - b[1], a[2] - b[2]], cross = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]], dot = (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
  const plane = (q, m, p, w) => { const d = -dot(m, p), v = [m[0], m[1], m[2], d]; let k = 0; for (let i = 0; i < 4; ++i) for (let j = i; j < 4; ++j) q[k++] += v[i] * v[j] * w; };
  for (let i = 0; i < tri.length; i += 3) { const t = [tri[i], tri[i + 1], tri[i + 2]], s = t.map(v => spot[v]); if (s[0] === s[1] || s[1] === s[2] || s[0] === s[2]) continue; const id = T.push(t) - 1, m = cross(sub(P[s[1]], P[s[0]]), sub(P[s[2]], P[s[0]])), a = Math.hypot(...m) || 1e-12, u = m.map(v => v / a); for (const v of s) { around[v].add(id); plane(Q[v], u, P[v], a * care(P[v])); } }
  // Where the picture is cut or the surface ends, walls keep the line in place.
  const sides = new Map(); T.forEach((t, id) => { for (let e = 0; e < 3; ++e) { const a = t[e], b = t[(e + 1) % 3], k = Math.min(spot[a], spot[b]) + '_' + Math.max(spot[a], spot[b]); (sides.get(k) ?? sides.set(k, []).get(k)).push([a, b, id]); } });
  const edge = new Set(); for (const [, l] of sides) { const open = l.length === 1; if (!open && !(l.length === 2 && (new Set([l[0][0], l[0][1], l[1][0], l[1][1]]).size > 2))) continue; const [a, b, id] = l[0], A = P[spot[a]], B = P[spot[b]], d = sub(B, A), t = T[id].map(v => P[spot[v]]), m = cross(d, cross(sub(t[1], t[0]), sub(t[2], t[0]))), len = Math.hypot(...m) || 1; if (open) { edge.add(spot[a]); edge.add(spot[b]); } const w = dot(d, d) * (open ? 3 : 2); plane(Q[spot[a]], m.map(v => v / len), A, w); plane(Q[spot[b]], m.map(v => v / len), A, w); }
  const cost = (q, p) => { const [x, y, z] = p; return q[0] * x * x + 2 * q[1] * x * y + 2 * q[2] * x * z + 2 * q[3] * x + q[4] * y * y + 2 * q[5] * y * z + 2 * q[6] * y + q[7] * z * z + 2 * q[8] * z + q[9]; };
  const version = new Int32Array(P.length), heap = []; const push = e => { let i = heap.push(e) - 1; while (i) { const p = (i - 1) >> 1; if (heap[p][0] <= heap[i][0]) break; [heap[p], heap[i]] = [heap[i], heap[p]]; i = p; } }, pop = () => { const top = heap[0], last = heap.pop(); if (heap.length) { heap[0] = last; let i = 0; for (;;) { let c = i * 2 + 1; if (c >= heap.length) break; if (c + 1 < heap.length && heap[c + 1][0] < heap[c][0]) ++c; if (heap[i][0] <= heap[c][0]) break; [heap[i], heap[c]] = [heap[c], heap[i]]; i = c; } } return top; };
  const offer = (u, v) => { const q = Q[u].map((x, i) => x + Q[v][i]); if (cost(q, P[v]) > slack * slack * (q[0] + q[4] + q[7])) return; push([cost(q, P[v]) + (loose ? change(u, v) : 0) + 1e-10 * dot(sub(P[u], P[v]), sub(P[u], P[v])), u, v, version[u], version[v]]); };
  // Without the picture the points carry the colours, so points where the colour changes are worth keeping.
  const tint = P.map(() => null); for (let i = 0; i < n; ++i) tint[spot[i]] ??= [color[i * 3] / 255, color[i * 3 + 1] / 255, color[i * 3 + 2] / 255]; const change = (u, v) => { const d = sub(tint[u], tint[v]), e = sub(P[u], P[v]); return dot(d, d) * dot(e, e) * 0.004 * care(P[u]); };
  const near = u => { const s = new Set(); for (const t of around[u]) for (const v of T[t]) if (spot[v] !== u) s.add(spot[v]); return s; };
  let slack = 0, loose = false, left = T.length; const out = [], write = () => { const l = []; T.forEach(t => { if (t) l.push(...t); }); out.push(l); };
  for (const { to: target, slack: most, loose: free } of targets) {
    slack = most; loose = !!free; heap.length = 0; for (let u = 0; u < P.length; ++u) for (const v of near(u)) offer(u, v);
    while (left > target && heap.length) {
      const [, u, v, a, b] = pop(); if (a !== version[u] || b !== version[v] || !around[u].size) continue;
      const to = new Map(); let shared = 0; for (const t of around[u]) { const f = T[t], y = f.find(q => spot[q] === v); if (y !== undefined) { ++shared; to.set(f.find(q => spot[q] === u), y); } }
      if (!shared || (edge.has(u) && !(edge.has(v) && shared === 1))) continue;
      let ok = true; for (const t of around[u]) { const f = T[t], x = f.find(q => spot[q] === u); if (f.some(q => spot[q] === v)) continue; if (!to.has(x)) { if (!loose) { ok = false; break; } to.set(x, to.values().next().value); }
        const p = f.map(q => P[spot[q]]), q = f.map(w => spot[w] === u ? P[v] : P[spot[w]]), m = cross(sub(p[1], p[0]), sub(p[2], p[0])), k = cross(sub(q[1], q[0]), sub(q[2], q[0])); if (dot(m, k) <= 0.25 * Math.hypot(...m) * Math.hypot(...k)) { ok = false; break; } }
      if (!ok) continue; const nu = near(u), nv = near(v); let both = 0; for (const s of nu) if (nv.has(s)) ++both; if (both > shared) continue;
      for (const t of [...around[u]]) { const f = T[t]; if (f.some(q => spot[q] === v)) { for (const q of f) around[spot[q]].delete(t); T[t] = null; --left; } else { const i = f.findIndex(q => spot[q] === u); f[i] = to.get(f[i]); around[v].add(t); } }
      around[u].clear(); Q[v] = Q[v].map((x, i) => x + Q[u][i]); ++version[u]; ++version[v]; for (const s of near(v)) { offer(v, s); offer(s, v); }
    }
    write();
  }
  return out;
}
