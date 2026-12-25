// What a voice's sound says about the mouth that makes it: how open, how round, and how wide. Nothing is understood or kept, only the shape.
const SIZE = 1024, re = new Float32Array(SIZE), im = new Float32Array(SIZE), window = Float32Array.from({ length: SIZE }, (_, i) => 0.5 - 0.5 * Math.cos(2 * Math.PI * i / (SIZE - 1)));
function transform() {
  for (let i = 1, j = 0; i < SIZE; ++i) { let bit = SIZE >> 1; for (; j & bit; bit >>= 1) j ^= bit; j ^= bit; if (i < j) { const t = re[i]; re[i] = re[j]; re[j] = t; } }
  for (let len = 2; len <= SIZE; len <<= 1) {
    const a = -2 * Math.PI / len, cr = Math.cos(a), ci = Math.sin(a), half = len >> 1;
    for (let i = 0; i < SIZE; i += len) { let wr = 1, wi = 0; for (let k = i; k < i + half; ++k) { const l = k + half, xr = re[l] * wr - im[l] * wi, xi = re[l] * wi + im[l] * wr; re[l] = re[k] - xr; im[l] = im[k] - xi; re[k] += xr; im[k] += xi; const n = wr * cr - wi * ci; wi = wr * ci + wi * cr; wr = n; } }
  }
}
const clamp = v => v < 0 ? 0 : v > 1 ? 1 : v;

export class Mouth {
  constructor(rate = 48000) { this.rate = rate; this.top = 0.03; this.open = this.round = this.wide = 0; }
  /** The latest samples, newest last, and how long since the last look. Gives [open, round, wide], each 0 to 1. */
  hear(samples, seconds = 0.033) {
    const from = samples.length - SIZE; let sum = 0, was = 0; for (let i = 0; i < SIZE; ++i) { const v = samples[from + i]; sum += v * v; re[i] = (v - was * 0.94) * window[i]; im[i] = 0; was = v; }
    const loud = Math.sqrt(sum / SIZE);
    // Quiet microphones move a mouth as far as loud ones: everything is measured against how loud this voice has been lately.
    this.top = Math.max(0.02, loud, this.top * Math.exp(-seconds * 0.25)); const much = loud < 0.004 ? 0 : clamp((loud / this.top - 0.06) * 1.5);
    let open = 0, round = 0, wide = 0;
    if (much > 0) {
      transform(); const band = (a, b) => { let e = 0; for (let k = Math.ceil(a * SIZE / this.rate), to = Math.min(SIZE / 2, b * SIZE / this.rate); k < to; ++k) e += re[k] * re[k] + im[k] * im[k]; return Math.sqrt(e); };
      const low = band(180, 480), mid = band(480, 980), back = band(980, 1650), front = band(1650, 3400), hiss = band(4500, 9000), all = low + mid + back + front + 1e-9;
      const ah = clamp((mid + back - low * 0.55) / all * 1.9), ee = clamp((front * 2.4 - back) / all * 1.6), oo = clamp(1 - (back + front * 1.6) / all * 3.4), ss = clamp(hiss / (all + hiss) * 2 - 0.5);
      open = much * (0.3 + 0.7 * ah) * (1 - 0.75 * ss); round = much * oo * (1 - ss); wide = much * Math.max(ee * (1 - oo), ss * 0.7);
    }
    // Lips open fast and close a little slower.
    for (const [k, v] of [['open', open], ['round', round], ['wide', wide]]) this[k] += (v - this[k]) * (1 - Math.exp(-seconds * (v > this[k] ? 42 : 36)));
    return [this.open, this.round, this.wide];
  }
}
