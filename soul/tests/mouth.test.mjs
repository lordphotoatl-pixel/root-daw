// Mouths: the right shape for the sound, shut between words, and the same for a quiet microphone.
import test from 'node:test';
import assert from 'node:assert/strict';
import { Mouth } from '../client/sound/mouth.js';

const RATE = 48000, VOWELS = { ah: [730, 1090, 2440], oh: [450, 800, 2500], oo: [300, 700, 2240], ee: [280, 2350, 3010], eh: [560, 1840, 2480] };
/** Somebody's voice saying one sound: a buzz through a throat. */
function say(vowel, seconds, pitch = 120, loud = 0.2) {
  const out = new Float32Array(Math.round(seconds * RATE)); let phase = 0; const f = vowel && vowel !== 's' ? VOWELS[vowel].map((hz, i) => { const r = Math.exp(-Math.PI * [80, 100, 140][i] / RATE); return { a: 2 * r * Math.cos(2 * Math.PI * hz / RATE), b: -r * r, y: 0, z: 0, g: 1 - r }; }) : [];
  let was = 0; for (let i = 0; i < out.length; ++i) { if (vowel === 's') { const n = Math.random() * 2 - 1; out[i] = n - was; was = n; continue; } if (!vowel) continue; phase += pitch / RATE; let v = 0; if (phase >= 1) { phase -= 1; v = 1; } v = was = was * 0.96 + v; for (const p of f) { const y = p.g * v + p.a * p.y + p.b * p.z; p.z = p.y; p.y = y; v = y; } out[i] = v; }
  for (let i = out.length - 1; i > 0 && vowel !== 's'; --i) out[i] -= out[i - 1] * 0.98;      // lips let the high sounds out more easily
  const top = Math.max(1e-9, ...[0].concat(Array.from(out, Math.abs).filter((_, i) => i % 7 === 0))); return out.map(v => v / top * loud);
}
const watch = (mouth, sound) => { const seen = []; for (let at = 1600; at <= sound.length; at += 1600) seen.push(mouth.hear(sound.subarray(at - 1600, at), 1 / 30)); return seen; };
const settled = (vowel, more) => { const m = new Mouth(RATE); return watch(m, say(vowel, 0.5, ...(more ?? []))).at(-1); };

test('each sound has its own shape', () => {
  for (const pitch of [100, 210]) {
    const at = Object.fromEntries(Object.keys(VOWELS).map(v => [v, settled(v, [pitch])]));
    assert.ok(at.ah[0] > 0.6, `ah opens: ${at.ah}`); assert.ok(at.ah[0] > at.oo[0] * 1.5 && at.ah[0] > at.ee[0] * 1.4, `ah opens furthest ${JSON.stringify(at)}`);
    assert.ok(at.oo[1] > 0.5 && at.oo[1] > at.ah[1] + 0.3 && at.oo[1] > at.ee[1] + 0.3, `oo is round ${JSON.stringify(at)}`); assert.ok(at.ee[2] > 0.3 && at.ee[2] > at.ah[2] + 0.2 && at.ee[2] > at.oo[2] + 0.2, `ee is wide ${JSON.stringify(at)}`);
  }
  const s = settled('s'); assert.ok(s[0] < 0.25 && s[2] > 0.3, `s shows the teeth: ${s}`);
});
test('it moves with every syllable and shuts between them', () => {
  const words = []; for (const v of ['ah', 'oo', 'ee', 'ah', 'eh', 'oh']) { words.push(say(v, 0.14), say(null, 0.09)); } const all = new Float32Array(words.reduce((n, w) => n + w.length, 0)); let at = 0; for (const w of words) { all.set(w, at); at += w.length; }
  const open = watch(new Mouth(RATE), all).map(m => m[0]); let turns = 0; for (let i = 1, up = true; i < open.length; ++i) if (up ? open[i] < 0.12 && Math.max(...open.slice(Math.max(0, i - 6), i)) > 0.2 : open[i] > 0.2) { up = !up; ++turns; } assert.ok(turns >= 10, `${turns} openings and closings: ${open.map(v => v.toFixed(2)).join(' ')}`);
  assert.deepEqual(new Mouth(RATE).hear(new Float32Array(1024)), [0, 0, 0]);
});
test('a quiet microphone moves it as far, and room noise doesn’t', () => {
  const loud = settled('ah', [120, 0.5]), quiet = settled('ah', [120, 0.06]); assert.ok(Math.abs(loud[0] - quiet[0]) < 0.15, `${loud} and ${quiet}`);
  const hum = Float32Array.from({ length: RATE }, () => (Math.random() - 0.5) * 0.004); assert.ok(Math.max(...watch(new Mouth(RATE), hum).map(m => m[0])) < 0.02);
});
test('it’s light work', () => { const m = new Mouth(RATE), s = say('ah', 0.2), from = performance.now(); for (let i = 0; i < 3000; ++i) m.hear(s); const each = (performance.now() - from) / 3000; assert.ok(each < 0.3, `${each} ms a look`); });
