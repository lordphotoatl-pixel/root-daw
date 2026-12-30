// Beat Pads: notes come down on four pads in time with a beat, alone or against somebody. A page says which pad and at which moment
// of the beat; whether that could be true, and what it's worth, is decided here.
import { Party, chance } from './party.mjs';
import { SOUL_BEATS, music } from './made/beats.mjs';

export const LEAD = 4000, LATE = 600;
const PAD = [0, 1, 1, 3, 2, 3, 3, 3, 3, 3, 3], RIGHT = [[45, 100], [95, 60], [145, 30]];
/** What a hit is worth when it's so many milliseconds off. */
export const judged = off => RIGHT.find(([most]) => Math.abs(off) <= most)?.[1] ?? 0;
/** What's to be hit in a beat: [ms, pad], and how long it all takes. */
export function chart(beat, level) {
  const step = 15000 / beat.bpm, turns = Math.max(2, Math.round(40000 / (step * 32))), notes = [], one = beat.parts.find(p => p.kind === 'drums');
  for (let turn = 0; turn < turns * 2 / one.bars; ++turn) for (const [at, row, , vel] of one.notes) {
    const pad = PAD[row]; if (level === 'easy' && (pad > 1 && at % 4 || at % 2)) continue; if (level === 'normal' && pad === 2 && at % 4 !== 2 || level === 'normal' && vel < 80) continue; if (level === 'hard' && pad === 2 && at % 2) continue;
    // Off beats come a little late when a beat swings, exactly as it's played.
    const step16 = turn * one.bars * 16 + at, ms = Math.round((step16 + (step16 & 1 ? beat.swing / 100 * 0.62 : 0)) * step), same = notes.filter(n => n[0] === ms); if (same.length < 2 && !same.some(n => n[1] === pad)) notes.push([ms, pad]);
  }
  return { notes: notes.sort((a, b) => a[0] - b[0] || a[1] - b[1]), ms: Math.round(turns * 32 * step) };
}

export class BeatPads extends Party {
  static most = 2;
  static live = true;
  static game = 'pads';
  static settings = { players: [2, 1], level: ['normal', 'easy', 'hard'] };
  begin(now) {
    let i; do i = Math.floor(chance() * SOUL_BEATS.length); while (i === this.was); this.was = i; const beat = SOUL_BEATS[i]; this.title = beat.name; this.chart = chart(beat, this.options.level); this.start = now + LEAD; for (const s of this.seats) { Object.assign(s, { points: 0, combo: 0, best: 0, hits: 0, missed: 0, seen: 0, got: new Set(), skill: 0.8 + chance() * 0.12 }); if (s.bot) s.plan = this.chart.notes.map(([ms]) => chance() < s.skill ? ms + Math.round((chance() + chance() - 1) * 85) : null); }
    this.open('play', LEAD + this.chart.ms + LATE + 900, now, this.all(), later => this.end(later), { free: true }); this.sound = { id: `p${now}`, beat: music(beat), start: this.start, seconds: this.chart.ms / 1000 };
  }
  move(s, m, now) {
    if (m.move !== 'hit' || !Number.isInteger(m.pad) || m.pad < 0 || m.pad > 3 || !Number.isFinite(m.ms)) this.refuse(400, 'That didn’t make sense.'); const real = now - this.start;
    // Somebody far away is heard a little late, but nobody can have played what hasn't come yet.
    if (m.ms > real + 60 || m.ms < real - LATE) return; this.hit(s, m.pad, m.ms);
  }
  act(user, m, now) { if (this.running && m.move === 'hit') { const { dirty } = this; super.act(user, m, now); this.dirty = dirty; return; } super.act(user, m, now); }
  hit(s, pad, ms) { let best = -1; const { notes } = this.chart; for (let i = s.seen; i < notes.length && notes[i][0] < ms + 150; ++i) if (notes[i][1] === pad && !s.got.has(i) && (best < 0 || Math.abs(notes[i][0] - ms) < Math.abs(notes[best][0] - ms))) best = i; const worth = best < 0 ? 0 : judged(notes[best][0] - ms); if (!worth) { s.combo = 0; return; } s.got.add(best); ++s.hits; ++s.combo; s.best = Math.max(s.best, s.combo); s.points += worth * (1 + Math.floor(Math.min(s.combo - 1, 40) / 10)); }
  tick(now) {
    if (this.running && this.stage === 'play') { const real = now - this.start, { notes } = this.chart; for (const s of this.seats) { if (s.bot && s.plan) for (let i = s.seen; i < notes.length && notes[i][0] < real + 200; ++i) if (s.plan[i] !== null && real >= s.plan[i]) { this.hit(s, notes[i][1], s.plan[i]); s.plan[i] = null; } while (s.seen < notes.length && notes[s.seen][0] < real - LATE - 150) { if (!s.got.has(s.seen)) { ++s.missed; s.combo = 0; } ++s.seen; } } }
    super.tick(now);
  }
  auto(s) { s.thinks = Infinity; }
  end(now) { const points = this.seats.map(s => s.points), right = this.seats.map(s => Math.round(s.hits / this.chart.notes.length * 100)); this.last = { scores: points, right, best: this.seats.map(s => s.best), title: this.title }; if (this.seats.every(s => s.bot || s.hits)) for (const s of this.seats) s.idle = 0; this.finish(this.top(points), now); }
  frame() { return { p: this.seats.map(s => s?.points ?? 0), c: this.seats.map(s => s?.combo ?? 0), h: this.seats.map(s => s?.hits ?? 0) }; }
  look() { return { chart: this.running ? this.chart.notes : [], start: this.running ? this.start : null, ms: this.chart?.ms ?? 0, title: this.running ? this.title : null, frame: this.running ? this.frame() : { p: [], c: [], h: [] }, seats: this.seats.map(s => s && {}) }; }
}
