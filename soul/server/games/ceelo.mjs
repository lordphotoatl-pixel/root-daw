// Cee-lo, three dice against the wall, for two to six. The dice are thrown here, and only for play chips.
import { randomInt } from 'node:crypto';
import { Company, STAKES } from './company.mjs';

/** What a throw is worth, higher is better, or null when it's nothing and has to be thrown again. */
export function worth(dice) {
  const [a, b, c] = [...dice].sort((x, y) => x - y);
  if (a === 4 && b === 5 && c === 6) return 100;
  if (a === 1 && b === 2 && c === 3) return 0;
  if (a === b && b === c) return 10 + a;
  return a === b ? c : b === c ? a : null;
}

export class Ceelo extends Company {
  static most = 6;
  static game = 'ceelo';
  static settings = { players: [4, 2, 3, 5, 6], target: [3, 1, 5], stake: STAKES };
  constructor(more) { super(more); this.dice = more.dice ?? (() => [1, 2, 3].map(() => 1 + randomInt(6))); }
  begin(now) { for (const s of this.seats) s.wins = 0; this.round = 0; this.lately = null; this.first = this.first === undefined ? 0 : (this.first + 1) % this.seats.length; this.deal(now); }
  /** A new round, or only those who tied throwing again. */
  deal(now, among = null) {
    const n = this.seats.length; if (!among) { ++this.round; this.took = null; } const from = (this.first + this.round - 1) % n;
    for (const s of this.seats) Object.assign(s, { score: null, thrown: null, tries: 0 });
    this.queue = [...Array(n).keys()].map(i => (from + i) % n).filter(i => !among || among.includes(i)); this.among = [...this.queue]; this.give(this.queue[0], now);
  }
  move(s, m, now) {
    const at = this.seats.indexOf(s); if (this.turn !== at) this.refuse(409, this.turn === null ? 'The dice are still rolling.' : 'It isn’t your turn.'); if (m.move !== 'roll') this.refuse(400, 'That didn’t make sense.');
    const dice = this.dice(), score = worth(dice); Object.assign(s, { thrown: dice, score }); ++s.tries; this.lately = { seat: at, dice, score, n: (this.lately?.n ?? 0) + 1 };
    this.rest(2600, now, later => this.next(at, score, later));
  }
  next(at, score, now) {
    if (score === null) return this.give(at, now);
    this.queue.shift(); const points = this.among.map(i => this.seats[i].score), standing = this.among.filter(i => this.seats[i].score !== 0);
    if (score === 100) return this.won(at, now);
    // Everybody but one threw 1-2-3: there's nothing left to beat.
    if (standing.length === 1) return this.won(standing[0], now);
    if (this.queue.length) return this.give(this.queue[0], now);
    const best = Math.max(...points), top = this.among.filter(i => this.seats[i].score === best);
    if (top.length === 1) return this.won(top[0], now);
    return this.rest(1500, now, later => this.deal(later, top));
  }
  won(at, now) {
    this.took = at; if (++this.seats[at].wins >= this.options.target) { this.last = { scores: this.seats.map(s => s.wins), dice: this.seats.map(s => s.thrown) }; return this.finish([at], now); }
    return this.rest(2200, now, later => this.deal(later));
  }
  auto(s, now) { this.move(s, { move: 'roll' }, now); }
  look() { return { round: this.round ?? 0, among: this.running ? this.among : [], took: this.took ?? null, lately: this.lately ?? null, seats: this.seats.map(s => s && { wins: s.wins ?? 0, thrown: s.thrown ?? null, score: s.score ?? null }) }; }
}
