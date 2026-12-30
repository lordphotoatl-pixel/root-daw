// Darts for two to six: down from 301 or 501 to exactly nothing. A page says where somebody aims; where the dart goes is decided here.
import { randomInt } from 'node:crypto';
import { Company, STAKES } from './company.mjs';
import { BOARD, at, middle, spread } from '../../client/play/board.js';

const chance = () => randomInt(1e6) / 1e6, anywhere = r => { const a = chance() * Math.PI * 2, d = r * chance(); return [Math.cos(a) * d, Math.sin(a) * d]; };

export class Darts extends Company {
  static most = 6;
  static game = 'darts';
  static settings = { players: [2, 3, 4, 5, 6], target: [301, 501], finish: ['any', 'double'], stake: STAKES };
  constructor(more) { super(more); this.luck = more.luck ?? anywhere; }
  begin(now) { this.first = this.first === undefined ? 0 : (this.first + 1) % this.seats.length; this.lately = null; for (const s of this.seats) s.left = s.before = this.options.target; this.up(this.first, now); }
  up(at_, now) { this.darts = []; this.steady = null; this.seats[at_].before = this.seats[at_].left; this.give(at_, now); }
  move(s, m, now) {
    const seat = this.seats.indexOf(s); if (this.turn !== seat) this.refuse(409, this.turn === null ? 'That dart is still on its way.' : 'It isn’t your turn.');
    if (m.move === 'steady') { this.steady = now; return; }
    if (m.move !== 'throw' || !Number.isFinite(m.x) || !Number.isFinite(m.y) || Math.hypot(m.x, m.y) > BOARD.wide) this.refuse(400, 'Aim at the board.');
    const held = this.steady === null ? 0 : (now - this.steady) / 1000; this.land(s, m.x, m.y, spread(held), now);
  }
  land(s, x, y, off, now) {
    const seat = this.seats.indexOf(s), [dx, dy] = this.luck(off), to = [Math.round((x + dx) * 10) / 10, Math.round((y + dy) * 10) / 10], hit = at(...to), left = s.left - hit.points, double = this.options.finish === 'double'; this.steady = null; this.dirty = true;
    const done = left === 0 && (!double || hit.times === 2), bust = !done && left < (double ? 2 : 1); this.darts.push({ x: to[0], y: to[1], ...hit }); this.lately = { seat, ...hit, x: to[0], y: to[1], bust, id: (this.lately?.id ?? 0) + 1 }; s.left = bust ? s.before : left;
    if (done) return this.rest(1500, now, later => { this.last = { scores: this.seats.map(o => o.left) }; this.finish([seat], later); });
    if (bust || this.darts.length === 3) return this.rest(2000, now, later => this.up((seat + 1) % this.seats.length, later));
    return this.rest(650, now, later => this.give(seat, later));
  }
  /** What a player would go for with so much left. */
  aim(left) {
    if (this.options.finish === 'double') { if (left <= 40 && left % 2 === 0) return middle(left / 2, 2); if (left === 50) return middle(25, 2); if (left < 40) return middle(left - 32 > 0 ? left - 32 : left % 2 ? 1 : 2); if (left <= 60) return middle(left - 40 || 20); }
    else if (left <= 20) return middle(left); else if (left <= 40 && left % 2 === 0) return middle(left / 2, 2); else if (left <= 40) return middle(left - 20); return middle(20, 3);
  }
  auto(s, now) { this.land(s, ...this.aim(s.left), 34, now); }
  look() { return { darts: this.darts ?? [], steady: this.running && this.steady !== null, lately: this.lately ?? null, seats: this.seats.map(s => s && { left: s.left ?? this.options.target }) }; }
}
