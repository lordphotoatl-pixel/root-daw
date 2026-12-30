// Beats made by the tests themselves, as WAV files, so that everything about them is known.
export const RATE = 48000;
/** Samples of a plain beat: a kick, a snare, hats, and a bass note to scratch. */
export function beat(bpm, seconds, first = 0, tone = 55) {
  const n = Math.round(seconds * RATE), x = new Float32Array(n), half = 30 / bpm; let seed = 7; const noise = () => ((seed = seed * 16807 % 2147483647) / 1073741823.5 - 1);
  for (let k = 0; first + k * half < seconds; ++k) { const at = Math.round((first + k * half) * RATE), kick = k % 8 === 0 || k % 8 === 5, snare = k % 4 === 2; for (let i = 0; i < RATE * 0.18 && at + i < n; ++i) { const t = i / RATE; if (kick) x[at + i] += Math.sin(2 * Math.PI * (48 * t + 3 * (1 - Math.exp(-t * 40)))) * Math.exp(-t * 18) * 0.55; if (snare) x[at + i] += noise() * Math.exp(-t * 28) * 0.3; x[at + i] += noise() * Math.exp(-t * 130) * 0.12; } }
  for (let i = 0; i < n; ++i) x[i] = Math.max(-1, Math.min(1, x[i] + Math.sin(2 * Math.PI * tone * i / RATE) * 0.12)); return x;
}
export function wav(x, rate = RATE) {
  const b = Buffer.alloc(44 + x.length * 2); b.write('RIFF', 0); b.writeUInt32LE(36 + x.length * 2, 4); b.write('WAVEfmt ', 8); b.writeUInt32LE(16, 16); b.writeUInt16LE(1, 20); b.writeUInt16LE(1, 22); b.writeUInt32LE(rate, 24); b.writeUInt32LE(rate * 2, 28); b.writeUInt16LE(2, 32); b.writeUInt16LE(16, 34); b.write('data', 36); b.writeUInt32LE(x.length * 2, 40);
  for (let i = 0; i < x.length; ++i) b.writeInt16LE(Math.round(x[i] * 32000), 44 + i * 2); return b;
}
