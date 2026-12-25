// The instruments as sound: in tune, never silent, never too loud, quick enough, and the same notes as MIDI.
import test from 'node:test';
import assert from 'node:assert/strict';
import { bounce, Instrument, KIT, midiFile, SOUNDS, STRINGS, PEDAL, BEND, HUSH } from '../client/sound/instruments.js';

const loud = (x, from = 0, to = x.length) => { let s = 0; for (let i = from; i < to; ++i) s += x[i] * x[i]; return Math.sqrt(s / (to - from)); }, peak = x => x.reduce((m, v) => Math.max(m, Math.abs(v)), 0);
/** How strongly one frequency is there. */
const at = (x, f, from, n, rate = 48000) => { let re = 0, im = 0; for (let i = 0; i < n; ++i) { const w = 0.5 - 0.5 * Math.cos(2 * Math.PI * i / n), p = 2 * Math.PI * f * i / rate; re += x[from + i] * w * Math.cos(p); im += x[from + i] * w * Math.sin(p); } return Math.hypot(re, im) / n; };

test('every sound of every instrument plays its note, in tune, and stops', () => {
  for (const rate of [48000, 44100]) for (const [kind, sounds] of Object.entries(SOUNDS)) for (const [sound] of sounds) for (const note of kind === 'drums' ? Object.values(KIT) : { piano: [28, 60, 90], synth: [36, 60, 84], guitar: [40, 59, 76], bass: [28, 43, 55] }[kind]) {
    const [L, R] = bounce(kind, sound, [[0, note, 100], [1.2, note, 0]], 4.5, rate), what = `${kind} ${sound} ${note} at ${rate}`;
    assert.ok(L.every(Number.isFinite) && R.every(Number.isFinite), what); const p = Math.max(peak(L), peak(R)); assert.ok(p > 0.08 && p <= 1, `${what}: ${p}`); assert.ok(loud(L, L.length - 4800) < 0.012, `${what} goes on`);
    if (kind !== 'drums') { const f = 440 * 2 ** ((note - 69) / 12), n = 32768, from = 9600, one = c => Math.max(...[1, 2, 3].map(k => at(L, f * k * 2 ** (c / 1200), from, n, rate) * 1)); let best = 0, where = 0; for (let c = -60; c <= 60; c += 4) { const v = one(c); if (v > best) { best = v; where = c; } } assert.ok(Math.abs(where) <= 12, `${what} is ${where} cents off`); }
  }
});
test('hitting harder is louder, the pedal holds, bending bends, and hush is quiet', () => {
  for (const [kind, note] of [['piano', 60], ['synth', 60], ['guitar', 52], ['bass', 33], ['drums', 38]]) { const soft = loud(bounce(kind, '', [[0, note, 40]], 0.4)[0]), hard = loud(bounce(kind, '', [[0, note, 120]], 0.4)[0]); assert.ok(hard > soft * 1.6, `${kind} ${soft} ${hard}`); }
  const held = bounce('piano', 'grand', [[0, PEDAL, 1], [0.1, 60, 100], [0.3, 60, 0], [2, PEDAL, 0]], 3)[0]; assert.ok(loud(held, 72000, 90000) > 0.01); assert.ok(loud(held, 134000, 144000) < 0.003);
  const bent = bounce('guitar', 'clean', [[0, 57, 100, 2], [0.02, BEND, 128]], 1)[0]; assert.ok(at(bent, 246.9, 9600, 24000) > at(bent, 220, 9600, 24000) * 3, 'a whole tone up');
  assert.ok(loud(bounce('guitar', 'lead', [[0, 40, 120, 0], [0.5, HUSH, 0]], 3)[0], 130000, 144000) < 0.004);
});
test('one note to a string, a closed hat stops the open one, and a wild player neither clips nor slows down', () => {
  const g = new Instrument(48000, 'guitar', 'clean'), L = new Float32Array(128), R = new Float32Array(128); g.note(STRINGS.guitar[0], 100, 0); g.note(STRINGS.guitar[0] + 3, 100, 0); assert.equal(g.voices.filter(v => v.held).length, 1);
  const open = bounce('drums', 'studio', [[0, KIT.open, 110]], 0.6)[0], shut = bounce('drums', 'studio', [[0, KIT.open, 110], [0.1, KIT.closed, 20]], 0.6)[0]; assert.ok(loud(shut, 12000, 28000) < loud(open, 12000, 28000) * 0.4);
  for (const kind of Object.keys(SOUNDS)) for (const [sound] of SOUNDS[kind]) {
    const i = new Instrument(48000, kind, sound); let n = 1; const r = () => (n = n * 16807 % 2147483647) / 2147483647, started = performance.now(); let top = 0;
    for (let b = 0; b < 1500; ++b) { if (b % 4 === 0) i.note(kind === 'drums' ? Object.values(KIT)[Math.floor(r() * 12)] : 30 + Math.floor(r() * 60), 1 + Math.floor(r() * 126), kind === 'guitar' ? Math.floor(r() * 6) : undefined); i.render(L, R, b * 128); top = Math.max(top, peak(L), peak(R)); }
    const took = performance.now() - started; assert.ok(top <= 1, `${kind} ${sound} ${top}`); assert.ok(took < (process.env.SOUL_PATIENCE ? 3600 : 2400), `${kind} ${sound}: four seconds took ${Math.round(took)} ms`);
  }
  // Nonsense changes nothing.
  const i = new Instrument(48000, 'constructor', '__proto__'); i.note(0, 127); i.note(127, 127); i.render(L, R, 0); assert.ok(L.every(Number.isFinite));
});
test('notes for later come exactly when they should', () => {
  const [L] = bounce('drums', 'box', [[0.5, KIT.kick, 127]], 1); assert.equal(L.findIndex(v => Math.abs(v) > 1e-4) >= 24000, true); assert.ok(L.findIndex(v => Math.abs(v) > 1e-3) < 24060);
});
test('the MIDI file says the same', () => {
  const f = midiFile([[0, 60, 100], [0.5, 60, 0], [0.5, 64, 90], [1, 64, 0], [1, PEDAL, 1]], { bpm: 120, name: 'x' }), text = String.fromCharCode(...f); assert.ok(text.startsWith('MThd')); assert.equal(text.indexOf('MTrk'), 14); const size = f[18] << 24 | f[19] << 16 | f[20] << 8 | f[21]; assert.equal(size, f.length - 22);
  const at = f.findIndex((v, i) => v === 0x90 && f[i + 1] === 60); assert.equal(f[at + 2], 100); assert.deepEqual([...f.slice(at + 3, at + 8)], [0x83, 0x60, 0x80, 60, 0], 'half a second is a beat at 120'); assert.deepEqual([...f.slice(-3)], [0xff, 0x2f, 0]);
});
