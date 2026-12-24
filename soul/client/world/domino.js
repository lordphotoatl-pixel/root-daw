// How a line of dominoes lies on a table, for the flat view and the 3D one.
/** Where every tile of the line goes. It starts in the middle and turns back on itself at the sides, one arm downwards and the other upwards. */
export function lay(line, start, wide = 8) {
  const out = [], box = [0, 0, 0, 0], put = (t, x, y, stands, flip) => { const w = stands ? 0.5 : 1, hh = stands ? 1 : 0.5; out.push({ a: flip ? t.b : t.a, b: flip ? t.a : t.b, x, y, stands }); box[0] = Math.min(box[0], x - w); box[1] = Math.min(box[1], y - hh); box[2] = Math.max(box[2], x + w); box[3] = Math.max(box[3], y + hh); };
  if (!line.length) return { tiles: out, box };
  const s = line[start], double = t => t.a === t.b, half = double(s) ? 0.5 : 1;
  put(s, 0, 0, double(s), false);
  for (const way of [1, -1]) {
    let x = half * way, y = 0, dir = way, down = 0;      // the middle of the edge the next tile touches
    for (let i = start + way; i >= 0 && i < line.length; i += way) {
      const t = line[i], near = way > 0 ? t.a : t.b, far = way > 0 ? t.b : t.a, len = double(t) ? 1 : 2;
      if (!down && Math.abs(x + dir * len) > wide && x * dir > 0) { down = 2; x += dir * 0.5; y -= way * 0.5; }
      if (down) { y += way; out.push({ a: way > 0 ? near : far, b: way > 0 ? far : near, x, y, stands: true }); box[0] = Math.min(box[0], x - 0.5); box[2] = Math.max(box[2], x + 0.5); box[1] = Math.min(box[1], y - 1); box[3] = Math.max(box[3], y + 1); y += way; if (!--down) { dir = -dir; x += dir * 0.5; y -= way * 0.5; } continue; }
      put({ a: dir > 0 ? near : far, b: dir > 0 ? far : near }, x + dir * len / 2, y, double(t), false); x += dir * len;
    }
  }
  return { tiles: out, box };
}
