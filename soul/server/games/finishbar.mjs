// Finish the Bar: a first line over a beat, everybody writes the next one, and the room votes without knowing who wrote what.
import { Party, chance, mixed, written } from './party.mjs';
import { BARS } from './made/words.mjs';
import { SOUL_BEATS, music } from './made/beats.mjs';

export class FinishBar extends Party {
  static most = 8;
  static game = 'bars';
  static settings = { players: [4, 3, 5, 6, 7, 8], target: [3, 5, 1] };
  begin(now) { for (const s of this.seats) s.points = 0; this.bars = mixed(BARS); this.beats = mixed(SOUL_BEATS); this.round = 0; this.deal(now); }
  deal(now) {
    this.bar = this.bars[this.round % this.bars.length]; this.beat = this.beats[this.round % this.beats.length]; ++this.round; this.lines = []; this.loud = new Map(); this.taken = mixed(this.bar.next); for (const s of this.seats) { s.line = null; s.vote = null; }
    this.open('write', 75000, now, this.all(), later => this.ballot(later)); this.sound = { id: `r${this.round}`, beat: music(this.beat), start: now + 1500 };
  }
  ballot(now) {
    this.lines = mixed(this.seats.flatMap((s, i) => s.line ? [{ by: i, user: s.id, text: s.line }] : [])); const { start } = { start: now + 800 };
    if (this.lines.length < 2) return this.show(now); this.open('vote', 20000 + this.lines.length * 4000, now, this.all((_, i) => this.lines.some(l => l.by !== i)), later => this.show(later)); this.sound = { id: `v${this.round}`, beat: music(this.beat), start }; return undefined;
  }
  move(s, m, now) {
    const at = this.seats.indexOf(s);
    if (m.move === 'line') { this.waits(at, 'write'); const text = written(m.text, 90); if (text.length < 3) this.refuse(400, 'Write the next line.'); s.line = text; return this.did(at, now); }
    if (m.move === 'vote') { this.waits(at, 'vote'); if (!Number.isInteger(m.line) || !this.lines[m.line] || this.lines[m.line].by === at) this.refuse(400, 'Pick somebody else’s line.'); s.vote = m.line; return this.did(at, now); }
    return this.refuse(400, 'That didn’t make sense.');
  }
  /** Whoever is watching votes too, once. */
  crowd(user, m) { if (m.move !== 'vote' || this.stage !== 'vote' || !Number.isInteger(m.line) || !this.lines[m.line]) this.refuse(409, 'There’s nothing to vote on just now.'); this.loud.set(user, m.line); this.dirty = true; }
  votes(i) { return this.seats.filter(s => s.vote === i).length + [...this.loud.values()].filter(v => v === i).length; }
  show(now) {
    const votes = this.lines.map((_, i) => this.votes(i)), best = Math.max(0, ...votes); this.lines.forEach((l, i) => { l.votes = votes[i]; this.seats[l.by].points += votes[i] + (votes[i] === best && best ? 1 : 0); });
    this.open('show', 9000, now, [], later => { const points = this.seats.map(s => s.points); if (this.round >= this.options.target) { this.last = { scores: points }; return this.finish(this.top(points), later); } return this.deal(later); });
  }
  auto(s, now) { const at = this.seats.indexOf(s); if (this.stage === 'write') return this.move(s, { move: 'line', text: this.taken.pop() ?? 'and the beat goes on' }, now); const may = this.lines.flatMap((l, i) => l.by === at ? [] : [i]); return this.move(s, { move: 'vote', line: may[Math.floor(chance() * may.length)] }, now); }
  look(mine, user) { const at = this.seats.indexOf(mine), on = this.running, open = this.stage === 'show'; return { round: this.round ?? 0, bar: on ? this.bar.bar : null, wrote: on ? mine?.line ?? null : null, chose: on ? mine ? mine.vote : this.loud.get(user) ?? null : null, lines: on && this.stage !== 'write' ? this.lines.map(l => ({ text: l.text, mine: !!mine && l.by === at, ...(open ? { by: l.by, votes: l.votes } : {}) })) : [], seats: this.seats.map(s => s && { points: s.points ?? 0 }) }; }
}
