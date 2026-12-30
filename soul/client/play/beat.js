// A beat made of parts: who plays what, on which sixteenth, on which row. The server, the sound and the page all read it the same way.
import { SOUNDS, KIT } from '../sound/instruments.js';

const { floor, round, max, min } = Math;
export const LETTER = ['C', 'C♯', 'D', 'E♭', 'E', 'F', 'F♯', 'G', 'A♭', 'A', 'B♭', 'B'], STEPS = { minor: [0, 2, 3, 5, 7, 8, 10], major: [0, 2, 4, 5, 7, 9, 11] };
export const MOST_PARTS = 8, MOST_NOTES = 512, BARS = [1, 2, 4], BPM = [50, 200], KINDS = Object.keys(SOUNDS);
/** The rows of a drum part from the bottom up, and how many rows of the key the others have. */
export const DRUMS = [['Kick', KIT.kick], ['Snare', KIT.snare], ['Clap', KIT.clap], ['Rim', KIT.rim], ['Hats', KIT.closed], ['Open hat', KIT.open], ['Low tom', KIT.low], ['Mid tom', KIT.mid], ['High tom', KIT.high], ['Ride', KIT.ride], ['Crash', KIT.crash]];
const LOW = { piano: 57, synth: 57, guitar: 45, bass: 28 }, TALL = 15;
export const rowsOf = kind => kind === 'drums' ? DRUMS.length : TALL;
/** The note a row plays. Every row is a note of the key, so nobody can be out of tune with the others. */
export function noteOf(beat, part, row) {
  if (part.kind === 'drums') return DRUMS[row][1]; const low = part.sound === 'bass' || part.sound === 'sub' ? 28 : LOW[part.kind], scale = STEPS[beat.mode];
  return low + ((beat.key - low) % 12 + 12) % 12 + scale[row % 7] + 12 * floor(row / 7);
}
export const nameOfRow = (beat, part, row) => part.kind === 'drums' ? DRUMS[row][0] : LETTER[noteOf(beat, part, row) % 12];

const whole = (v, low, high) => Number.isInteger(v) && v >= low && v <= high;
/** One note as it may be kept: [sixteenth, row, how long, how hard], or null when it's nonsense. */
export function cleanNote(n, kind, bars) { return Array.isArray(n) && whole(n[0], 0, bars * 16 - 1) && whole(n[1], 0, rowsOf(kind) - 1) && whole(n[2], 1, 64) && whole(n[3], 1, 127) ? [n[0], n[1], min(n[2], bars * 16), n[3]] : null; }
export const cleanSound = (kind, sound) => SOUNDS[kind].some(([one]) => one === sound) ? sound : SOUNDS[kind][0][0];
export const FRESH_BEAT = { name: '', bpm: 88, swing: 0, key: 9, mode: 'minor', parts: [] };
/** What is set for the whole beat, taken from something that may be anything. */
export function cleanSet(m, was = FRESH_BEAT) { return { bpm: Number.isFinite(m.bpm) ? max(BPM[0], min(BPM[1], round(m.bpm))) : was.bpm, swing: Number.isFinite(m.swing) ? max(0, min(60, round(m.swing))) : was.swing, key: whole(m.key, 0, 11) ? m.key : was.key, mode: Object.hasOwn(STEPS, m.mode) ? m.mode : was.mode }; }
/** Adds and takes away notes. There's one note to a square. Gives what really changed. */
export function change(part, add = [], del = []) {
  const at = new Map(part.notes.map(n => [n[0] * 32 + n[1], n])), gone = [], came = [];
  for (const d of del) { const k = d[0] * 32 + d[1]; if (at.delete(k)) gone.push([d[0], d[1]]); }
  for (const n of add) { const k = n[0] * 32 + n[1]; if (!at.has(k) && at.size >= MOST_NOTES) continue; at.set(k, n); came.push(n); }
  part.notes = [...at.values()].sort((a, b) => a[0] - b[0] || a[1] - b[1]); return { add: came, del: gone };
}

/** When a sixteenth sounds, counted in sixteenths: with swing every other one comes late. */
export const swung = (step, swing) => step + (step & 1 ? swing / 100 * 0.62 : 0);
/** Everything a part plays from one moment up to another, both in sixteenths since the start: [when, note, how hard, string]. How hard 0 lets go. */
export function eventsOf(beat, part, from, to) {
  const long = part.bars * 16, out = []; if (part.mute || !part.notes.length) return out;
  for (let turn = max(0, floor((from - 1) / long)); turn * long < to; ++turn) for (const [step, row, len, vel] of part.notes) {
    const at = turn * long + swung(step, beat.swing); if (at < from || at >= to) continue; const note = noteOf(beat, part, row); out.push([at, note, vel]); if (part.kind !== 'drums') out.push([at + max(0.4, len - 0.12), note, 0]);
  }
  return out.sort((a, b) => a[0] - b[0] || a[2] - b[2]);
}
/** How long the whole thing is until it comes round again, in sixteenths. */
export const roundOf = beat => max(16, ...beat.parts.map(p => p.bars * 16));
/** Where a jam is at a moment of the server's clock, in sixteenths. */
export const stepAt = (jam, now) => jam.playing ? max(0, (now - jam.epoch) / 1000 * jam.bpm / 15) : 0;

/** A finished beat as it's kept and handed on. Anything that isn't right is left out; null when there's no music in it. */
export function cleanBeat(b) {
  if (!b || typeof b !== 'object' || !Array.isArray(b.parts)) return null; const parts = [];
  for (const p of b.parts.slice(0, MOST_PARTS)) {
    if (!p || !Object.hasOwn(SOUNDS, p.kind) || !BARS.includes(p.bars) || !Array.isArray(p.notes)) continue; const part = { kind: p.kind, sound: cleanSound(p.kind, p.sound), bars: p.bars, level: Number.isFinite(p.level) ? max(0, min(1, p.level)) : 0.8, mute: p.mute === true, maker: typeof p.maker === 'string' ? p.maker.slice(0, 24) : null, notes: [] };
    change(part, p.notes.slice(0, MOST_NOTES).map(n => cleanNote(n, p.kind, p.bars)).filter(Boolean)); if (part.notes.length) parts.push(part);
  }
  return parts.length ? { ...cleanSet(b), parts } : null;
}
