// Turns a recording into a WAV that knows where in the song it belongs, and works out where that is.
import { RATE } from './playbuffer.js';

/** A 24-bit WAV. `startSeconds` goes in as the time stamp that DAWs use to put a recording where it was made. */
export function wavFile(pieces, channels, { startSeconds = 0, description = '', by = 'Soul' } = {}) {
  const samples = pieces.reduce((n, p) => n + p.length, 0), data = samples * 3, bext = 602, size = 12 + 8 + bext + 8 + 16 + 8 + data + (data & 1);
  const buffer = new ArrayBuffer(size), v = new DataView(buffer), text = (at, s, most) => { for (let i = 0; i < Math.min(s.length, most); ++i) v.setUint8(at + i, s.charCodeAt(i) & 127); };
  let at = 0;
  text(0, 'RIFF', 4); v.setUint32(4, size - 8, true); text(8, 'WAVE', 4); at = 12;
  text(at, 'bext', 4); v.setUint32(at + 4, bext, true); at += 8;
  const now = new Date().toISOString(), stamp = Math.max(0, Math.round(startSeconds * RATE));
  text(at, description, 256); text(at + 256, by, 32); text(at + 320, now.slice(0, 10), 10); text(at + 330, now.slice(11, 19), 8); v.setUint32(at + 338, stamp >>> 0, true); v.setUint32(at + 342, Math.floor(stamp / 4294967296), true); v.setUint16(at + 346, 1, true); at += bext;
  text(at, 'fmt ', 4); v.setUint32(at + 4, 16, true); v.setUint16(at + 8, 1, true); v.setUint16(at + 10, channels, true); v.setUint32(at + 12, RATE, true); v.setUint32(at + 16, RATE * channels * 3, true); v.setUint16(at + 20, channels * 3, true); v.setUint16(at + 22, 24, true); at += 24;
  text(at, 'data', 4); v.setUint32(at + 4, data, true); at += 8;
  for (const piece of pieces) for (let i = 0; i < piece.length; ++i, at += 3) { const n = Math.round(Math.max(-1, Math.min(1, piece[i])) * 8388607); v.setUint8(at, n & 255); v.setUint8(at + 1, (n >> 8) & 255); v.setUint8(at + 2, (n >> 16) & 255); }
  return new Uint8Array(buffer);
}

/** Remembers which moment of the song sounded at which moment here. */
export class SongClock {
  constructor() { this.marks = []; this.notes = []; }
  /** From the packets: sender's sample -> song. */
  packet(at, seconds, beats, bpm, playing) { this.marks.push({ at, seconds, beats, bpm, playing }); if (this.marks.length > 400) this.marks.splice(0, 100); }
  /** From the player: this frame here played that sample of the sender's. */
  played(frame, at) { if (at === null) return; this.notes.push({ frame, at }); if (this.notes.length > 2400) this.notes.splice(0, 400); }
  /** Where the song was when this frame sounded, or null if it wasn't playing. */
  songAt(frame) {
    let note = null;
    for (const n of this.notes) if (!note || Math.abs(n.frame - frame) < Math.abs(note.frame - frame)) note = n;
    if (!note || Math.abs(note.frame - frame) > RATE) return null;
    const at = note.at + frame - note.frame;
    let mark = null;
    for (const m of this.marks) if (m.at <= at && (!mark || m.at > mark.at)) mark = m;
    if (!mark || !mark.playing || at - mark.at > 4800) return null;
    const ahead = (at - mark.at) / RATE;
    return { seconds: mark.seconds + ahead, beats: mark.beats + ahead * mark.bpm / 60, bpm: mark.bpm };
  }
}

/** Finds how late `heard` is against `played`, in samples: for measuring a computer's own delay. */
export function findDelay(played, heard, most) {
  let best = 0, at = -1, energy = 0;
  for (const s of played) energy += s * s;
  for (let lag = 0; lag < most && lag + played.length <= heard.length; ++lag) {
    let sum = 0, own = 0;
    for (let i = 0; i < played.length; i += 2) { sum += played[i] * heard[lag + i]; own += heard[lag + i] ** 2; }
    const match = Math.abs(sum) / (Math.sqrt(energy / 2 * own) + 1e-9);
    if (own > 1e-5 && match > best) { best = match; at = lag; }
  }
  return best > 0.35 ? at : null;
}
/** The sound used for that: a quick sweep, which can't be mistaken for noise. */
export const sweep = (length = 2400) => Float32Array.from({ length }, (_, i) => { const t = i / RATE, whole = length / RATE; return 0.5 * Math.sin(2 * Math.PI * (400 * t + (5600 / whole) * t * t / 2)) * Math.sin(Math.PI * i / length); });
