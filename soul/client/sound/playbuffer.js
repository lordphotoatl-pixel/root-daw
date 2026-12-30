// Holds music that arrives in pieces, late or out of order, and lets it out evenly.
export const RATE = 48000;
const SIZE = 1 << 17;     // 2.7 seconds

export class PlayBuffer {
  /** `settle` is how long to listen before the first sound: a page that has just started someone's music is busy with that for a moment. */
  constructor(delay = 0.18, settle = 0) {
    this.settle = Math.round(settle * RATE);
    this.left = new Float32Array(SIZE); this.right = new Float32Array(SIZE); this.have = new Uint8Array(SIZE);
    this.setDelay(delay); this.reset(); this.gaps = 0; this.level = 0;
  }
  setDelay(seconds) { this.least = Math.round(Math.min(1.5, Math.max(0.04, seconds)) * RATE); this.target = Math.max(this.least, this.target ?? 0); if (this.target > this.least * 4) this.target = this.least; }
  reset() { this.at = null; this.end = null; this.running = false; this.gain = 0; this.quiet = 0; this.have.fill(0); this.average = null; }
  /** Puts in a piece of stereo sound that starts at this sample of the sender's count. */
  put(at, sound) {
    const frames = sound.length / 2;
    if (this.end !== null && Math.abs(at - this.end) > SIZE / 2) this.reset();       // they started again
    if (this.end === null) { this.at = at; this.end = at; }
    if (at < Math.floor(this.at) - SIZE / 2) return;
    for (let i = 0; i < frames; ++i) {
      const n = at + i;
      if (n < this.at) continue;
      const k = ((n % SIZE) + SIZE) % SIZE;
      this.left[k] = sound[i * 2]; this.right[k] = sound[i * 2 + 1]; this.have[k] = 1;
    }
    this.end = Math.max(this.end, at + frames);
  }
  get held() { return this.end === null ? 0 : (this.end - this.at) / RATE; }
  /** Fills two channels. Gives back the sender's sample that sounds first, or null when nothing does. */
  take(left, right) {
    const n = left.length;
    if (this.end !== null && this.settle > 0) this.settle -= n;
    if (this.end === null || this.settle > 0 || (!this.running && this.end - this.at < this.target)) { left.fill(0); right.fill(0); this.level *= 0.9; return null; }
    if (!this.running) { this.running = true; this.average = this.end - this.at; if (this.average > this.target * 1.5) { this.skip(this.end - this.target); this.average = this.target; } }
    const held = this.end - this.at;
    this.average += (held - this.average) * n / RATE / 2;
    // Two computers never count at quite the same speed. Lean a little one way or the other to stay the same distance behind.
    const off = (this.average - this.target) / this.target, speed = this.steady || Math.abs(off) < 0.18 ? 1 : 1 + Math.max(-0.004, Math.min(0.004, off * 0.01));
    if (held > this.target * 3 + RATE / 4) { this.skip(this.end - this.target); this.average = this.target; }
    const first = this.at;
    if (speed === 1) this.at = Math.round(this.at);
    let loud = 0;
    for (let i = 0; i < n; ++i) {
      const whole = Math.floor(this.at), part = this.at - whole, a = ((whole % SIZE) + SIZE) % SIZE, b = (a + 1) % SIZE, there = whole < this.end && this.have[a];
      // Fades over 5 ms into and out of anything that's missing, so there's never a click.
      this.gain = there ? Math.min(1, this.gain + 1 / 240) : Math.max(0, this.gain - 1 / 240);
      if (there) { this.lastL = this.left[a] + (part && this.have[b] ? (this.left[b] - this.left[a]) * part : 0); this.lastR = this.right[a] + (part && this.have[b] ? (this.right[b] - this.right[a]) * part : 0); this.missing = 0; }
      else { this.missing = (this.missing ?? 0) + 1; if (this.missing === 1) ++this.gaps; }
      left[i] = (this.lastL ?? 0) * this.gain; right[i] = (this.lastR ?? 0) * this.gain;
      loud = Math.max(loud, Math.abs(left[i]), Math.abs(right[i]));
      if (whole < this.end) { this.at += speed; for (let gone = whole; gone < Math.floor(this.at); ++gone) this.have[((gone % SIZE) + SIZE) % SIZE] = 0; }
    }
    this.level = Math.max(loud, this.level * 0.94);
    if (this.at >= this.end && this.gain === 0) {        // it ran dry: wait longer before starting again
      this.running = false;
      this.quiet += 1;
      this.target = Math.min(RATE, Math.max(this.target, Math.round(this.target * 1.35)));
    }
    return first;
  }
  skip(to) { for (let n = Math.floor(this.at); n < to; ++n) this.have[((n % SIZE) + SIZE) % SIZE] = 0; this.at = Math.floor(to); this.gain = 0; }
}
