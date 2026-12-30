// Eight-ball, one on one or two against two. A page sends which way, how hard and where on the ball; the whole shot is worked out here first.
import { randomInt } from 'node:crypto';
import { Company, STAKES } from './company.mjs';
import { TABLE, POCKETS, HEAD, FOOT, Roll, rack, free } from '../../client/play/cue.js';

const { L, W, R } = TABLE, { hypot, min, max, atan2, cos, sin, PI } = Math, chance = () => randomInt(1e6) / 1e6, within = (v, most) => Number.isFinite(v) && Math.abs(v) <= most;
const kind = n => n === 8 ? 'eight' : n < 8 ? 'solid' : 'stripe';

export class Pool extends Company {
  static most = 4;
  static game = 'pool';
  static settings = { players: [2, 4], stake: STAKES };
  begin(now) { this.first = this.first === undefined ? 0 : 1 - this.first; this.balls = rack(chance); this.groups = [null, null]; this.broke = false; this.hand = true; this.foul = null; this.shot = null; this.lately = null; this.aim = null; this.next = [0, 0]; this.up(this.first, now); }
  /** The other side's turn. In teams, partners take turns too. */
  up(side, now) { const at = this.seats.length === 2 ? side : side + 2 * (this.next[side]++ % 2); this.aim = null; this.give(at, now); }
  left(side) { return this.balls.filter(b => b.n && kind(b.n) === this.groups[side]).length; }
  /** What a side may hit first. */
  target(side, n) { const own = this.groups[side]; return !own ? n !== 8 : this.left(side) ? kind(n) === own : n === 8; }
  move(s, m, now) {
    const at = this.seats.indexOf(s); if (this.turn !== at) this.refuse(409, this.turn === null ? 'The balls are still rolling.' : 'It isn’t your turn.');
    if (m.move === 'aim') { if (!within(m.a, 7)) this.refuse(400, 'That didn’t make sense.'); this.aim = Math.round(m.a * 1e4) / 1e4; return; }
    if (m.move === 'place') { if (!this.hand) this.refuse(409, 'The white ball stays where it is.'); if (!within(m.x, L) || !within(m.z, W) || !free(this.balls, m.x, m.z)) this.refuse(400, 'There’s no room for it there.'); if (!this.broke && m.x > HEAD.x + 0.001) this.refuse(400, 'For the break it goes behind the line.'); Object.assign(this.balls.find(b => b.n === 0), { x: m.x, z: m.z }); return; }
    if (m.move !== 'shoot') this.refuse(400, 'That didn’t make sense.');
    const { a, power, top = 0, side = 0 } = m; if (!within(a, 7) || !within(power, 1) || power < 0 || !within(top, 1) || !within(side, 1) || hypot(top, side) > 1.01) this.refuse(400, 'That didn’t make sense.'); this.shoot(at, a, power, top, side, now);
  }
  shoot(at, a, power, top, side, now) {
    const shot = { dx: cos(a), dz: sin(a), power, top, side }, before = this.balls, roll = new Roll(before, shot).end(); this.foul = null; this.aim = null; this.hand = false;
    this.shot = { ...shot, a, seat: at, at: now, n: this.count = (this.count ?? 0) + 1 }; this.dirty = true; this.rest(roll.time * 1000 + 900, now, later => this.judge(at, roll, later));
  }
  judge(at, roll, now) {
    const side = at % 2, first = !this.broke, potted = roll.potted.map(p => p.n).filter(Boolean), white = roll.potted.some(p => p.n === 0), had = this.groups[side] && !this.left(side), right = roll.first !== null && this.target(side, roll.first);
    const foul = white ? 'white' : roll.first === null ? 'missed' : !first && !right ? 'wrong' : !potted.length && !roll.cushions ? 'cushion' : null; this.balls = roll.balls; this.shot = null; this.broke = true; this.foul = foul; this.lately = { seat: at, potted, foul };
    if (potted.includes(8)) {
      if (!first) { const won = had && !foul ? side : 1 - side; this.last = { how: won === side ? 'eight' : 'early' }; return this.finish(this.seats.flatMap((_, i) => i % 2 === won ? [i] : []), now); }
      let { x } = FOOT; while (!free(this.balls, x, 0, -1)) x += 0.005; this.balls.push({ n: 8, x, z: 0 });
    }
    if (white) { let { x } = HEAD; while (!free(this.balls, x, 0)) x -= 0.005; this.balls.unshift({ n: 0, x, z: 0 }); }
    const mine = potted.filter(n => n !== 8); if (!this.groups[0] && !first && !foul && mine.length) { this.groups[side] = kind(mine[0]); this.groups[1 - side] = this.groups[side] === 'solid' ? 'stripe' : 'solid'; }
    if (foul) { this.hand = true; return this.up(1 - side, now); }
    return mine.some(n => !this.groups[side] || kind(n) === this.groups[side]) ? this.give(at, now) : this.up(1 - side, now);
  }

  /** The easiest ball there is, from where the white one lies: which way, how hard, and how hard it is to make. */
  best(side, white) {
    const clear = (x1, z1, x2, z2, but) => { const dx = x2 - x1, dz = z2 - z1, d = hypot(dx, dz); return this.balls.every(b => { if (b.n === 0 || but.includes(b.n)) return true; const t = max(0, min(d, ((b.x - x1) * dx + (b.z - z1) * dz) / d)); return hypot(b.x - x1 - dx / d * t, b.z - z1 - dz / d * t) > R * 2.02; }); }; let best = null;
    for (const b of this.balls) if (b.n && this.target(side, b.n)) for (const p of POCKETS) {
      const far = hypot(p.x - b.x, p.z - b.z), ux = (p.x - b.x) / far, uz = (p.z - b.z) / far, gx = b.x - ux * R * 2, gz = b.z - uz * R * 2, d = hypot(gx - white.x, gz - white.z), straight = ((gx - white.x) * ux + (gz - white.z) * uz) / (d || 1);
      if (p.x === 0 && Math.abs(uz) < 0.55) continue; if (straight < 0.2 || Math.abs(gx) > L - R || Math.abs(gz) > W - R || !clear(white.x, white.z, gx, gz, [b.n]) || !clear(b.x, b.z, p.x, p.z, [b.n])) continue;
      const hard = (d + far * 1.6) / straight ** 1.5; if (!best || hard < best.hard) best = { hard, a: atan2(gz - white.z, gx - white.x), power: min(0.8, 0.17 + (d + far / straight) * 0.13), b, ux, uz };
    }
    return best;
  }
  auto(s, now) {
    const at = this.seats.indexOf(s), side = at % 2, white = this.balls.find(b => b.n === 0), off = (chance() + chance() - 1) * 0.011;
    if (!this.broke) return this.shoot(at, off * 1.5, 0.92 + chance() * 0.08, 0, 0, now);
    if (this.hand) { let good = null; for (const b of this.balls) if (b.n && this.target(side, b.n)) for (const p of POCKETS) { const d = hypot(p.x - b.x, p.z - b.z), x = b.x - (p.x - b.x) / d * 0.32, z = b.z - (p.z - b.z) / d * 0.32; if (!free(this.balls, x, z)) continue; const one = this.best(side, { x, z }); if (one && (!good || one.hard < good.hard)) good = { ...one, x, z }; } if (good) Object.assign(white, { x: good.x, z: good.z }); }
    const one = this.best(side, white); if (one) return this.shoot(at, one.a + off, one.power, one.hard < 1 ? -0.2 : 0.1, 0, now);
    // Nothing to go for: at least hit one of the right ones.
    const near = this.balls.filter(b => b.n && this.target(side, b.n)).sort((a, b) => hypot(a.x - white.x, a.z - white.z) - hypot(b.x - white.x, b.z - white.z))[0]; return this.shoot(at, atan2(near.z - white.z, near.x - white.x) + off * 3, 0.45, 0, 0, now);
  }
  look() { return { balls: this.balls ?? [], groups: this.groups ?? [null, null], hand: !!this.hand, broke: !!this.broke, foul: this.foul ?? null, shot: this.shot ?? null, aim: this.aim ?? null, lately: this.lately ?? null }; }
}
