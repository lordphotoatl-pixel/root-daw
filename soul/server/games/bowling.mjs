// Ten-pin bowling on two lanes, for one to six. A page says how somebody throws; which pins fall is worked out here.
import { randomInt } from 'node:crypto';
import { Company, STAKES } from './company.mjs';
import { Throw, aimed } from '../../client/play/lane.js';

const chance = () => randomInt(1e6) / 1e6, ALL = [...Array(10).keys()], within = (v, low, high) => Number.isFinite(v) && v >= low && v <= high;
/** The score sheet: every frame with what's written in it, and the sum so far, or null while it isn't known yet. */
export function sheet(rolls, frames) {
  const out = []; let i = 0, sum = 0; const mark = (n, spare) => spare ? '/' : n === 10 ? 'X' : n ? String(n) : '-';
  for (let f = 1; f <= frames; ++f) {
    const [a, b, c] = [rolls[i], rolls[i + 1], rolls[i + 2]], strike = a === 10, spare = !strike && a + b === 10, needs = strike || spare ? 3 : 2, last = f === frames, whole = [a, b, c].slice(0, needs).every(n => n !== undefined), marks = [];
    if (a !== undefined) marks.push(mark(a)); if (b !== undefined && (!strike || last)) marks.push(mark(b, spare)); if (last && c !== undefined && needs === 3) marks.push(mark(c, strike && b !== 10 && b + c === 10));
    if (whole && sum !== null) sum += a + b + (needs === 3 ? c : 0); else sum = null; out.push({ marks, sum, done: strike && !last ? true : last ? whole : b !== undefined }); i += strike ? 1 : 2;
  }
  return out;
}

export class Bowling extends Company {
  static most = 6;
  static game = 'bowling';
  static settings = { players: [2, 1, 3, 4, 5, 6], frames: [5, 3, 10], stake: STAKES };
  begin(now) { for (const s of this.seats) s.rolls = []; this.lately = null; this.shot = null; this.first = this.first === undefined ? 0 : (this.first + 1) % this.seats.length; this.up(this.first, now); }
  get lane() { return (this.turn ?? this.shot?.seat ?? 0) % 2; }
  up(at, now) { this.pins = [...ALL]; this.give(at, now); }
  frame(at) { const all = sheet(this.seats[at].rolls, this.options.frames), i = all.findIndex(f => !f.done); return i < 0 ? this.options.frames : i; }
  move(s, m, now) {
    const at = this.seats.indexOf(s); if (this.turn !== at) this.refuse(409, this.turn === null ? 'Wait for the pins.' : 'It isn’t your turn.'); const { x, a, power, spin } = m;
    if (m.move !== 'bowl' || !within(x, -1, 1) || !within(a, -1, 1) || !within(power, 0, 1) || !within(spin, -1, 1)) this.refuse(400, 'That didn’t make sense.'); this.bowl(at, m, 0.03, now);
  }
  bowl(at, { x, a, power, spin }, off, now) {
    const near = v => v + (chance() + chance() - 1) * off, start = aimed({ x, a: near(a), power, spin: near(spin) }), thrown = new Throw({ ...start, pins: this.pins }).end();
    this.shot = { ...start, pins: this.pins, seat: at, lane: at % 2, at: now, n: this.count = (this.count ?? 0) + 1 }; this.dirty = true; this.rest(thrown.time * 1000 + 1700, now, later => this.judge(at, thrown.down, later, thrown.gutter));
  }
  judge(at, down, now, gutter = false) {
    const s = this.seats[at], before = this.frame(at), had = this.pins.length; s.rolls.push(down.length); this.pins = this.pins.filter(p => !down.includes(p)); this.shot = null; this.lately = { seat: at, down: down.length, what: !this.pins.length ? had === 10 ? 'strike' : 'spare' : gutter ? 'gutter' : null, n: this.count ?? 0 }; this.dirty = true;
    const goes = this.frame(at) === before; if (goes) { if (!this.pins.length) this.pins = [...ALL]; return this.give(at, now); }
    const n = this.seats.length; for (let k = 1; k <= n; ++k) if (this.frame((at + k) % n) < this.options.frames) return this.up((at + k) % n, now);
    const scores = this.seats.map((_, i) => this.sheet(i).at(-1).sum), best = Math.max(...scores); this.last = { scores }; return this.finish(scores.flatMap((v, i) => v === best ? [i] : []), now);
  }
  sheet(at) { return sheet(this.seats[at].rolls ?? [], this.options.frames); }
  /** Looks for a good line and then throws it as well as a person might. */
  auto(s, now) {
    let best = null; for (let i = 0; i < 9; ++i) { const one = { x: chance() * 1.6 - 0.8, a: chance() * 0.9 - 0.45, power: 0.5 + chance() * 0.4, spin: chance() * 1.4 - 0.7 }, n = new Throw({ ...aimed(one), pins: this.pins }).end().down.length; if (!best || n > best.n) best = { ...one, n }; }
    this.bowl(this.seats.indexOf(s), best, 0.16, now);
  }
  look() { return { pins: this.pins ?? ALL, lane: this.lane, shot: this.shot ?? null, lately: this.lately ?? null, seats: this.seats.map((s, i) => s && { frames: this.sheet(i), at: s.rolls && this.running ? this.frame(i) : 0 }) }; }
}
