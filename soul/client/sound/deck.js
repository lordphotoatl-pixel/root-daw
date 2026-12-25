// A record on a turntable, sample by sample: it follows a line of moments and places, so playing, scratching and jumping are all the same thing.
const { min, max, abs, exp, floor } = Math, FADE = 0.005;

/** Points are [frame, seconds into the record, speed, jump]: at that frame the record is there, going on at that speed. */
export class Deck {
  constructor(rate) { this.rate = rate; this.sound = null; this.list = []; this.line = { at: 0, pos: 0, speed: 0 }; this.p = 0; this.v = 0; this.loud = 0; this.level = 0; this.old = null; this.follow = 1 / (0.004 * rate); this.ease = 1 - exp(-1 / (0.001 * rate)); this.near = 1 - exp(-1 / (0.002 * rate)); }
  /** left and right in 16 bits, at this deck's own rate. */
  load(sound) { this.sound = sound; this.n = sound?.[0].length ?? 0; this.list = []; this.old = null; this.v = 0; this.p = 0; this.line = { at: 0, pos: 0, speed: 0 }; }
  /** Adds points; `fresh` first forgets everything that was still to come. */
  points(list, fresh) { if (fresh) this.list.length = 0; for (const p of list) this.list.push(p); if (this.list.length > 1) this.list.sort((a, b) => a[0] - b[0]); }
  /** Where the line says the record is, in samples. */
  target(frame) { const { at, pos, speed } = this.line; return pos + (frame - at) * speed; }
  read(channel, p) {
    const i = floor(p), f = p - i, s = this.sound[channel]; if (i < -1 || i >= this.n) return 0; const a = s[i - 1] ?? 0, b = s[i] ?? 0, c = s[i + 1] ?? 0, d = s[i + 2] ?? 0;
    return (b + 0.5 * f * (c - a + f * (2 * a - 5 * b + 4 * c - d + f * (3 * (b - c) + d - a)))) / 32768;
  }
  render(left, right, frame) {
    const size = left.length; if (!this.sound) { left.fill(0); right.fill(0); this.level = 0; this.list.length = 0; return; } let sum = 0;
    for (let i = 0; i < size; ++i) {
      const now = frame + i;
      while (this.list.length && this.list[0][0] <= now) { const [at, pos, speed, jump] = this.list.shift(), from = at || now; this.line = { at: from, pos: pos * this.rate, speed }; if (jump || abs(this.target(now) - this.p) > this.rate * 0.4) { this.old = { p: this.p, v: this.v, loud: this.loud, left: FADE * this.rate }; this.p = this.target(now); this.v = speed; this.loud = 0; } }
      const { speed } = this.line, off = this.target(now) - this.p; this.v += (speed + max(-6, min(6, off * this.follow)) - this.v) * this.ease; this.p += this.v; if (!speed && abs(this.v) < 1e-4 && abs(off) < 0.5) this.v = 0;
      // A needle only gives sound while the record moves under it.
      this.loud += (min(1, abs(this.v) * 3) - this.loud) * this.near; let l = this.loud > 1e-5 ? this.read(0, this.p) * this.loud : 0, r = this.loud > 1e-5 ? this.read(1, this.p) * this.loud : 0;
      if (this.old) { const o = this.old, k = o.left / (FADE * this.rate) * o.loud; l += this.read(0, o.p) * k; r += this.read(1, o.p) * k; o.p += o.v; if (--o.left <= 0) this.old = null; }
      left[i] = l; right[i] = r; sum += l * l + r * r;
    }
    this.level = max(Math.sqrt(sum / size / 2), this.level * 0.93);
  }
}

/** One scratch of a hand: there and back is two of these. Points from `frame` on, moving `far` seconds of the record in `secs`. */
export function stroke(frame, from, far, secs, rate, end = 0) {
  const steps = max(4, Math.round(secs / 0.006)), at = i => from + far * (1 - Math.cos(Math.PI * i / steps)) / 2, wide = secs / steps, out = [];
  for (let i = 0; i < steps; ++i) out.push([Math.round(frame + i * wide * rate), at(i), (at(i + 1) - at(i)) / wide]); out.push([Math.round(frame + secs * rate), from + far, end]); return out;
}
