// Kart races for one to eight. A page says what's pressed and nothing else; where everybody is, who picked what up and who was first
// over the line is worked out here, sixty steps a second.
import { randomInt } from 'node:crypto';
import { Company, STAKES } from './company.mjs';
import { TRACKS, STEP, grid, drive, gone } from '../../client/play/drive.js';

const { hypot, abs, atan2, sin, cos, max, min } = Math, chance = () => randomInt(1e6) / 1e6, clamp = (v, a, b) => max(a, min(b, v)), LIGHTS = 4000, STILL = 25, REST = 30000, R = 0.85, NONE = { g: 0, t: 0, d: false };
export class Karts extends Company {
  static most = 8;
  static live = true;
  static game = 'karts';
  static settings = { players: [6, 1, 2, 3, 4, 5, 7, 8], track: Object.keys(TRACKS), laps: [3, 1, 2, 5], stake: STAKES };
  get track() { return TRACKS[this.options.track]; }
  begin(now) {
    this.stage = 'lights'; this.start = now + LIGHTS; this.done = 0; this.ends = null; this.cans = this.track.cans.map(c => ({ ...c, back: 0 })); const order = this.seats.map((_, i) => i); for (let i = order.length - 1; i > 0; --i) { const k = randomInt(i + 1); [order[i], order[k]] = [order[k], order[i]]; }
    order.forEach((seat, i) => { const s = this.seats[seat]; Object.assign(s, { kart: grid(this.track, i), input: NONE, n: 0, e: 0, still: 0, time: null, off: (chance() - 0.5) * 3, skill: 0.93 + chance() * 0.055, resetAt: 0 }); });
  }
  act(user, m, now) { if (this.running && m.move === 'go') { const { dirty } = this; super.act(user, m, now); this.dirty = dirty; return; } super.act(user, m, now); }
  move(s, m, now) {
    if (m.move === 'go') { const { g, w: t, n } = m; if (![g, t].every(v => Number.isFinite(v) && abs(v) <= 1) || !Number.isInteger(n) || n < 0) this.refuse(400, 'That didn’t make sense.'); if (n <= s.n) return; s.input = { g, t, d: m.d === true }; s.n = n; s.e = 0; return; }
    if (m.move === 'turbo') { if (this.stage !== 'race' || !s.kart.can || s.time) this.refuse(409, 'You haven’t got a can.'); --s.kart.can; s.kart.boost = max(s.kart.boost, 1.15); return; }
    if (m.move === 'reset') { if (this.stage !== 'race' || s.time || now - s.resetAt < 3000) this.refuse(409, 'Not just now.'); s.resetAt = now; this.back(s); return; }
    this.refuse(400, 'That didn’t make sense.');
  }
  /** Back onto the middle of the road, standing. */
  back(s) { const { kart: k } = s, { points } = this.track, p = points[k.at]; Object.assign(k, { x: p.x, z: p.z, a: atan2(p.tx, p.tz), vx: 0, vz: 0, v: 0, drift: 0, charge: 0, boost: 0 }); }
  leave(user, now) { const s = this.seat(user); super.leave(user, now); if (this.running && s) { const bot = this.seats.find(o => o.kart === s.kart); if (bot) { bot.off = 0; bot.skill = 0.94; } } }
  tick(now) {
    if (!this.running) return super.tick(now);
    if (this.stage === 'lights') { if (now < this.start) return undefined; this.stage = 'race'; this.dirty = true; }
    const steps = min(12, Math.floor((now - this.start) / 1000 / STEP) - this.done); if (now - this.start > (this.done + 60) * STEP * 1000) this.done = Math.floor((now - this.start) / 1000 / STEP) - steps;
    for (let i = 0; i < steps; ++i) { ++this.done; for (const s of this.seats) this.step(s, now); this.bump(); }
    this.collect(now); const over = this.seats.filter(s => s.time);
    if (over.length && !this.ends) { this.ends = now + REST; this.dirty = true; }
    for (const s of [...this.seats]) if (!s.bot && !s.time) { s.still = abs(s.kart.v) < 0.6 ? s.still + steps * STEP : 0; if (s.still > STILL) this.leave(s.id, now); }
    if (over.length === this.seats.length || this.ends && now >= this.ends || now - this.start > 600000) this.end(now); return undefined;
  }
  step(s) {
    const k = s.kart, input = s.time ? { g: 0.35, t: this.wheel(s, 10), d: false } : s.bot ? this.think(s) : s.input; drive(k, input, this.track); ++s.e;
    if (!s.time && k.lap >= this.options.laps) { s.time = Math.round(this.done * STEP * 1000); s.idle = 0; this.dirty = true; }
  }
  wheel(s, far) { const k = s.kart, { points } = this.track, n = points.length, p = points[(k.at + far) % n], off = clamp(s.off + points[(k.at + far) % n].bend * 38, -3, 3), want = atan2(p.x + p.tz * off - k.x, p.z - p.tx * off - k.z), d = want - k.a; return clamp(atan2(sin(d), cos(d)) * 2.7, -1, 1); }
  think(s) {
    const k = s.kart, { points } = this.track, n = points.length, far = 4 + Math.round(max(0, k.v) * 0.3), t = this.wheel(s, far); let bend = 0; for (let i = 2; i < 14; i += 3) bend = max(bend, abs(points[(k.at + i) % n].bend)); if (this.done % 90 === 0) s.off = clamp(s.off + (chance() - 0.5) * 1.6, -2.4, 2.4);
    // They keep the race together a little: quicker when the people are far ahead, slower when they're far behind.
    if (this.done % 30 === 0) { const people = this.seats.filter(o => !o.bot && !o.time).map(o => gone(o.kart, this.track)), ahead = people.length ? max(...people) - gone(k, this.track) : 0; k.best = s.skill * clamp(1 + ahead * 0.0012, 0.95, 1.05); }
    if (abs(k.v) < 1) { s.stuck = (s.stuck ?? 0) + 1; if (s.stuck > 120) { s.stuck = 0; this.back(s); } } else s.stuck = 0; if (k.can && bend < 0.02 && chance() < 0.01) { --k.can; k.boost = max(k.boost, 1.15); }
    return { g: bend > 0.085 && k.v > 14 || abs(t) > 0.95 && k.v > 12 ? 0.25 : 1, t, d: k.drift ? abs(t) > 0.25 && Math.sign(t) === k.drift && k.charge < 1.7 : abs(t) > 0.75 && k.v > 13 && bend > 0.05 };
  }
  /** Karts push each other aside. */
  bump() { const all = this.seats.map(s => s.kart); for (let i = 0; i < all.length; ++i) for (let j = i + 1; j < all.length; ++j) { const a = all[i], b = all[j]; let dx = b.x - a.x, dz = b.z - a.z, d = hypot(dx, dz); if (d >= R * 2) continue; if (!d) { dx = 1; d = 1; } const nx = dx / d, nz = dz / d, apart = (R * 2 - min(d, R * 2)) / 2; a.x -= nx * apart; a.z -= nz * apart; b.x += nx * apart; b.z += nz * apart; const into = (a.vx - b.vx) * nx + (a.vz - b.vz) * nz; if (into <= 0) continue; const p = into * 0.75; a.vx -= nx * p; a.vz -= nz * p; b.vx += nx * p; b.vz += nz * p; } }
  collect(now) { this.cans.forEach(c => { if (c.back > now) return; const s = this.seats.find(o => !o.time && o.kart.can < 2 && hypot(o.kart.x - c.x, o.kart.z - c.z) < 1.5); if (s) { ++s.kart.can; c.back = now + 5000; } else c.back = 0; }); }
  get order() { const far = s => s.time ? 1e9 - s.time : gone(s.kart, this.track); return this.seats.map((_, i) => i).sort((a, b) => far(this.seats[b]) - far(this.seats[a])); }
  end(now) { const { order } = this; this.last = { order, times: this.seats.map(s => s.time), track: this.options.track, laps: this.options.laps }; this.stage = null; this.finish([order[0]], now); }
  frame() {
    const r = v => Math.round(v * 1000) / 1000; return { t: this.done, o: this.stage === 'lights' ? null : this.order, c: this.cans.map(c => c.back ? 0 : 1),
      k: this.seats.map(({ kart: k, n, e, time }) => [r(k.x), r(k.z), r(k.a), r(k.vx), r(k.vz), r(k.wheel), k.drift, r(k.charge), r(k.boost), k.at, k.lap, k.can, n, e, time ?? 0]) };
  }
  look() { const on = this.running && !!this.seats[0]?.kart; return { stage: on ? this.stage : null, start: on ? this.start : null, ends: on ? this.ends : null, frame: on ? this.frame() : null, seats: this.seats.map(s => s && { time: on ? s.time : null }) }; }
}
