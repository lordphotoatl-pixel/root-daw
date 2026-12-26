// The DJ booth of a room: whose turn it is, what's on the two decks and where, and the mixer between them.
// Nothing here makes sound. A deck is a line: at this moment the record was here, going this fast. Every program draws the same line and plays along it.
const { min, max, abs } = Math, DECKS = 2, QUIET = 120000;
const num = (v, low, high, otherwise) => Number.isFinite(v) ? min(high, max(low, v)) : otherwise;
const deck = () => ({ track: null, playing: false, pos: 0, at: Date.now(), rate: 1, cue: 0 });

export class Booth {
  constructor() { this.dj = null; this.used = 0; this.decks = Array.from({ length: DECKS }, deck); this.mix = { level: [0.85, 0.85], eq: [[0, 0, 0], [0, 0, 0]], cross: 0 }; }
  /** Where the record is now. */
  static now(d, at = Date.now()) { return d.playing ? d.pos + (at - d.at) / 1000 * d.rate : d.pos; }
  get playing() { return this.decks.some(d => d.track && d.playing && Booth.now(d) < (d.track.seconds ?? Infinity)); }
  get idle() { return !this.playing && Date.now() - this.used > QUIET; }
  load(n, track) { this.decks[n] = { ...deck(), track }; }
  /** Play, stop, somewhere else, faster or slower: all of it is a new line. */
  set(n, m) {
    const d = this.decks[n], now = Date.now(); if (!d.track) return null; const long = d.track.seconds ?? 86400;
    d.at = num(m.at, now - 3000, now + 500, now); d.playing = m.playing === true; d.pos = num(m.pos, 0, long, 0); d.rate = num(m.rate, 0.5, 2, 1); d.cue = num(m.cue, 0, long, d.cue); return this.line(n);
  }
  line(n) { const { playing, pos, at, rate, cue } = this.decks[n]; return { playing, pos, at, rate, cue }; }
  /** A hand on the record: where it was, moment by moment. */
  static spin(e) { const now = Date.now(); return Array.isArray(e) ? e.slice(0, 80).filter(p => Array.isArray(p) && Number.isFinite(p[0]) && Number.isFinite(p[1]) && abs(p[0] - now) < 5000).map(([at, pos]) => [Math.round(at * 10) / 10, Math.round(num(pos, -5, 86400, 0) * 1e5) / 1e5]) : []; }
  turn(m) {
    const { mix } = this; if (Array.isArray(m.level)) mix.level = mix.level.map((v, i) => num(m.level[i], 0, 1, v)); if (Array.isArray(m.eq)) mix.eq = mix.eq.map((bands, i) => bands.map((v, b) => num(m.eq[i]?.[b], -1, 1, v))); mix.cross = num(m.cross, -1, 1, mix.cross); return mix;
  }
}
