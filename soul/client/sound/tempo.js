// How fast a finished track goes and where its first beat is, worked out from the sound itself.
const HOP = 0.005;
/** mono: samples between -1 and 1. Gives { bpm, first }, or null when there's no steady beat in it. */
export function tempoOf(mono, rate) {
  const hop = Math.round(rate * HOP), n = Math.min(Math.floor(mono.length / hop), Math.round(150 / HOP)); if (n < 6 / HOP) return null;
  // How much louder it just got, above 150 Hz and below. A held bass note swings by itself, so the low half is looked at over more than one swing of it.
  const rise = new Float32Array(n), high = new Float32Array(n), bass = new Float32Array(n), k = 1 - Math.exp(-2 * Math.PI * 150 / rate); let low = 0, lower = 0, hum = 0, mean = 0;
  for (let i = 0; i < n; ++i) { let a = 0, b = 0; for (let j = i * hop, end = j + hop; j < end; ++j) { const v = mono[j]; low += (v - low) * k; lower += (low - lower) * k; const h = v - low; hum += (h - hum) * k; a += (h - hum) ** 2; b += lower * lower; } high[i] = a / hop; bass[i] = b / hop; }
  const wide = [1, 3, 6, 8, 9, 8, 6, 3, 1], over = (list, i) => { let s = 0; for (let w = 0; w < 9; ++w) s += wide[w] * (list[i + w - 4] ?? 0); return s / 45; }; let was = 0, wasLow = 0;
  for (let i = 0; i < n; ++i) { const all = Math.log10(high[i] + 1e-5), deep = Math.log10(over(bass, i) + 1e-5); rise[i] = i ? Math.max(0, all - was) + 1.5 * Math.max(0, deep - wasLow) : 0; was = all; wasLow = deep; mean += rise[i]; }
  mean /= n; let power = 0; for (let i = 0; i < n; ++i) { rise[i] -= mean; power += rise[i] * rise[i]; } if (power < 1e-3) return null;
  // Smoothed a little, so a beat needn't fall on the very same hundredth to count.
  const x = new Float32Array(n); for (let i = 2; i < n - 2; ++i) x[i] = (rise[i - 2] + 2 * rise[i - 1] + 3 * rise[i] + 2 * rise[i + 1] + rise[i + 2]) / 9; power = 0; for (const v of x) power += v * v;
  const like = lag => { const i0 = Math.floor(lag), f = lag - i0; let s = 0; for (let i = i0 + 1; i < n; ++i) s += x[i] * (x[i - i0] * (1 - f) + x[i - i0 - 1] * f); return s / power * n / (n - i0); }, lagOf = b => 60 / b / HOP;
  const score = b => { const lag = lagOf(b); return (like(lag) + 1.2 * like(lag * 2) + 1.2 * like(lag * 4)) * Math.exp(-(Math.log2(b / 100) ** 2) * 0.55); };
  let best = 0, bpm = 0; for (let b = 66; b <= 178; b += 0.5) { const s = score(b); if (s > best) { best = s; bpm = b; } } if (best < 0.25) return null;
  // Finer, over many beats at once.
  const many = b => like(lagOf(b) * 4) + like(lagOf(b) * 8) + (n > lagOf(b) * 40 ? like(lagOf(b) * 16) + like(lagOf(b) * 32) : 0); for (const step of [0.1, 0.02]) { const from = bpm, far = step * 6; let top = -Infinity; for (let b = from - far; b <= from + far + 1e-6; b += step) { const s = many(b); if (s > top) { top = s; bpm = b; } } }
  if (Math.abs(bpm - Math.round(bpm)) < 0.06) bpm = Math.round(bpm);
  const lag = lagOf(bpm); let top = -Infinity, first = 0; for (let o = 0; o < lag; o += 0.5) { let s = 0; for (let i = o; i < n - 1; i += lag) { const j = Math.floor(i); s += rise[j] * (1 - (i - j)) + rise[j + 1] * (i - j); } if (s > top) { top = s; first = o; } }
  return { bpm: Math.round(bpm * 100) / 100, first: Math.round(first * HOP * 1000) / 1000 };
}
/** The shape of a track for drawing it: how loud it is in each of `count` pieces, 0 to 1. */
export function shapeOf(channels, count = 160) { const [a, b = a] = channels, n = a.length, out = new Array(count); let most = 0.001; for (let i = 0; i < count; ++i) { const from = Math.floor(i * n / count), to = Math.floor((i + 1) * n / count), step = Math.max(1, Math.floor((to - from) / 400)); let s = 0, c = 0; for (let j = from; j < to; j += step) { const v = (a[j] + b[j]) / 2; s += v * v; ++c; } out[i] = Math.sqrt(s / Math.max(1, c)); most = Math.max(most, out[i]); } return out.map(v => Math.round(v / most * 100) / 100); }
