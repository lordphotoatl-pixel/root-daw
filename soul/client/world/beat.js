// Finds the beat in music from how loud it is, so people nod in time to whatever is playing.
const RATE = 40, KEEP = RATE * 8;
export class Beat {
  constructor() { this.clear(); }
  clear() { this.rises = new Float32Array(KEEP); this.n = 0; this.was = 0; this.due = 0; this.at = null; this.bpm = 0; this.phase = 0; this.sure = 0; this.judged = 0; }
  /** level 0 to 1 at time t (seconds). Give it one on every frame. */
  hear(level, t) {
    if (this.at === null || t - this.at > 0.5) { this.clear(); this.at = t; this.started = t; this.was = level; return; }
    const from = this.was, start = this.at;
    while (this.started + (this.n + 1) / RATE <= t) { const when = this.started + (this.n + 1) / RATE, v = from + (level - from) * Math.min(1, Math.max(0, (when - start) / Math.max(0.001, t - start))), db = Math.log10(Math.max(v, 0.003)); this.rises[this.n % KEEP] = this.n ? Math.max(0, db - this.last) : 0; this.last = db; ++this.n; }
    this.was = level; this.at = t; if (this.n - this.judged >= RATE / 2 && this.n > RATE * 4) { this.judged = this.n; this.judge(); }
  }
  judge() {
    const size = Math.min(this.n, KEEP), x = new Float32Array(size); let mean = 0; for (let i = 0; i < size; ++i) mean += x[i] = this.rises[(this.n - size + i) % KEEP]; mean /= size; let power = 0; for (let i = 0; i < size; ++i) power += (x[i] -= mean) * x[i]; if (power < 1e-4) { this.sure = 0; return; }
    const like = lag => { const k = Math.floor(lag), f = lag - k; let s = 0; for (let i = k + 1; i < size; ++i) s += x[i] * (x[i - k] * (1 - f) + x[i - k - 1] * f); return s / power * size / (size - k); };
    let best = 0, bpm = 0; for (let b = 68; b <= 150; b += 0.5) { const lag = RATE * 60 / b, s = (like(lag) + 0.6 * like(lag * 2) + 0.3 * like(lag * 4)) * Math.exp(-(Math.log2(b / 98) ** 2) * 0.8); if (s > best) { best = s; bpm = b; } }
    this.sure = Math.min(1, best); if (best < 0.22) return;
    const lag = RATE * 60 / bpm; let top = -Infinity, offset = 0; for (let o = 0; o < lag; o += 0.5) { let s = 0; for (let i = size - 1 - o; i >= 1; i -= lag) { const k = Math.floor(i); s += x[k] * (1 - (i - k)) + (x[k + 1] ?? 0) * (i - k); } if (s > top) { top = s; offset = o; } }
    // Keep counting from where it was, moved gently: nobody's head should jump.
    const hit = this.started + (this.n - offset) / RATE, near = this.bpm && Math.abs(this.bpm - bpm) < 3; const before = near ? this.count(hit) : 0; this.bpm = near ? this.bpm + (bpm - this.bpm) * 0.3 : bpm; const want = Math.round(before); this.phase = (near ? before + (want - before) * 0.5 : 0) - hit * this.bpm / 60;
  }
  /** Beats counted so far at time t. */
  count(t) { return t * this.bpm / 60 + this.phase; }
  /** The beat to move to, or undefined when there isn't one worth following. */
  now(t) { return this.bpm && this.sure > 0.22 ? this.count(t) : undefined; }
}
