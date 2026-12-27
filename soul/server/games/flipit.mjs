// Flip It: everybody gets the same sample and the same time to make a beat out of it, in any program they like. Then all of them are
// played, without names, and the room picks the best.
import { randomBytes } from 'node:crypto';
import { Party, chance, mixed } from './party.mjs';
import { SOUL_BEATS, sampleOf, flipped } from './made/beats.mjs';

const HEARD = 40;
export class FlipIt extends Party {
  static most = 6;
  static game = 'flip';
  static settings = { players: [4, 3, 5, 6], minutes: [10, 5, 20, 30, 45] };
  begin(now) { this.sample = sampleOf(SOUL_BEATS[Math.floor(chance() * SOUL_BEATS.length)]); this.beats = []; this.playing = null; this.loud = new Map(); for (const s of this.seats) { s.entry = null; s.vote = null; s.ended = false; } this.open('make', this.options.minutes * 60000, now, this.all(), later => this.hear(later), { free: true }); }
  move(s, m, now) {
    const at = this.seats.indexOf(s);
    if (m.move === 'enter') {
      if (this.stage !== 'make') this.refuse(409, 'Time’s up.'); const t = typeof m.track === 'string' ? this.tracks().get(m.track) : null; if (!t || t.by !== s.id) this.refuse(404, 'That track is gone.'); const long = t.seconds ?? (Number.isFinite(m.seconds) ? Math.min(900, Math.max(1, m.seconds)) : HEARD), from = Number.isFinite(m.from) ? Math.max(0, Math.min(m.from, long - 5)) : 0;
      s.entry = { track: t.id, name: t.name, user: s.id, from: Math.max(0, from), seconds: Math.max(1, Math.min(HEARD, long - from)) }; this.dirty = true; return undefined;
    }
    if (m.move === 'done') { this.waits(at, 'make'); if (!s.entry) this.refuse(409, 'Hand your beat in first.'); s.ended = true; return this.did(at, now); }
    if (m.move === 'vote') { this.waits(at, 'vote'); if (!Number.isInteger(m.beat) || !this.beats[m.beat] || this.beats[m.beat].by === at) this.refuse(400, 'Pick somebody else’s beat.'); s.vote = m.beat; return this.did(at, now); }
    return this.refuse(400, 'That didn’t make sense.');
  }
  crowd(user, m) { if (m.move !== 'vote' || this.stage !== 'vote' || !Number.isInteger(m.beat) || !this.beats[m.beat]) this.refuse(409, 'There’s nothing to vote on just now.'); this.loud.set(user, m.beat); this.dirty = true; }
  hear(now) {
    for (const s of this.seats) if (s.bot && !s.entry) s.entry = { beat: flipped(this.sample, chance), seconds: 24 };
    this.beats = mixed(this.seats.flatMap((s, i) => s.entry && (s.entry.beat || this.tracks().get(s.entry.track)) ? [{ ...s.entry, by: i, clip: randomBytes(9).toString('base64url') }] : [])); this.next(now, 0);
  }
  next(now, i) {
    const b = this.beats[i]; if (!b) { this.playing = null; if (this.beats.length < 2) return this.show(now); return this.open('vote', 40000, now, this.all((_, at) => this.beats.some(o => o.by !== at)), later => this.show(later)); }
    this.playing = i; const lead = 4000; this.open('play', lead + b.seconds * 1000 + 1200, now, [], later => this.next(later, i + 1)); this.sound = { id: `f${i}`, start: now + lead, seconds: b.seconds, ...(b.beat ? { beat: b.beat } : { clip: b.clip, from: b.from }) }; return undefined;
  }
  show(now) { this.beats.forEach((b, i) => { b.votes = this.seats.filter(s => s.vote === i).length + [...this.loud.values()].filter(v => v === i).length; }); this.open('show', 12000, now, [], later => { const points = this.seats.map((_, i) => this.beats.find(b => b.by === i)?.votes ?? -1); this.last = { scores: points.map(p => Math.max(0, p)) }; this.finish(this.top(points), later); }); }
  auto(s, now) { const at = this.seats.indexOf(s); if (this.stage === 'make') { s.entry ??= { beat: flipped(this.sample, chance), seconds: 24 }; return this.did(at, now); } const may = this.beats.flatMap((b, i) => b.by === at ? [] : [i]); return this.move(s, { move: 'vote', beat: may[Math.floor(chance() * may.length)] }, now); }
  hears(user, clip) { return this.running && clip && this.sound?.clip === clip ? this.beats[this.playing].track : null; }
  look(mine, user) { const at = this.seats.indexOf(mine), on = this.running, open = this.stage === 'show'; return { sample: on ? this.sample : null, playing: on ? this.playing : null, entry: on && mine?.entry?.track ? { name: mine.entry.name, from: mine.entry.from, seconds: mine.entry.seconds } : null, chose: on ? mine ? mine.vote : this.loud.get(user) ?? null : null, beats: on ? (this.beats ?? []).map(b => ({ mine: !!mine && b.by === at, seconds: b.seconds, ...(open ? { by: b.by, votes: b.votes } : {}) })) : [], seats: this.seats.map(s => s && { in: on && !!s.entry, ended: on && !!s.ended }) }; }
}
