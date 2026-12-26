// The small games: Pong for two, Codebreaker for up to four, and Minefield together.
import { randomInt } from 'node:crypto';

const clamp = (v, low, high) => Math.min(high, Math.max(low, v));

/** Pong, first to seven. With one person there, the computer holds the other bat. */
export class Pong {
  static most = 2;
  static live = true;
  constructor({ chips, refuse }) { this.chips = chips; this.refuse = refuse; this.seats = [null, null]; this.bats = [0, 0]; this.go = [0, 0]; this.score = [0, 0]; this.phase = 'waiting'; this.until = null; this.ball = { x: 0, y: 0, vx: 0, vy: 0 }; this.aim = 0; this.dirty = true; }
  sit(user) { const at = this.seats.indexOf(null); if (at < 0) this.refuse(409, 'Two are playing already.'); this.seats[at] = { id: user }; if (this.phase !== 'waiting') this.reset(); this.dirty = true; }
  leave(user) { const at = this.seats.findIndex(s => s?.id === user); if (at >= 0) { this.seats[at] = null; this.reset(); } }
  reset() { this.phase = 'waiting'; this.until = null; this.score = [0, 0]; this.go = [0, 0]; this.bats = [0, 0]; this.dirty = true; }
  act(user, m, now) {
    const at = this.seats.findIndex(s => s?.id === user);
    if (at < 0) this.refuse(409, 'Sit down first.');
    if (m.move === 'go') this.go[at] = clamp(Number.isFinite(m.y) ? m.y : 0, -1, 1);
    else if (m.move === 'start') { if (!['waiting', 'over'].includes(this.phase)) this.refuse(409, 'You’re playing.'); this.score = [0, 0]; this.bats = [0, 0]; this.serve(randomInt(2) ? 1 : -1, now); }
    else this.refuse(400, 'That didn’t make sense.');
  }
  serve(way, now) { this.ball = { x: 0, y: 0, vx: way * 0.85, vy: (randomInt(100) / 100 - 0.5) * 0.9 }; this.phase = 'ready'; this.until = now + 1200; this.dirty = true; }
  tick(now) {
    if (this.phase === 'ready' && now >= this.until) { this.phase = 'on'; this.dirty = true; }
    const dt = Math.min(0.1, (now - (this.was ?? now)) / 1000);
    this.was = now;
    if (!['on', 'ready'].includes(this.phase)) return;
    for (let i = 0; i < 2; ++i) { if (!this.seats[i]) { const d = this.ball.y + this.aim - this.bats[i]; this.go[i] = this.ball.vx * (i ? 1 : -1) > 0 && Math.abs(d) > 0.05 ? Math.sign(d) * 0.62 : 0; } this.bats[i] = clamp(this.bats[i] + this.go[i] * 1.7 * dt, -0.82, 0.82); }
    // Small steps, so a fast ball can't jump through a bat.
    for (let n = 0; n < 4 && this.phase === 'on'; ++n) this.step(dt / 4, now);
  }
  step(dt, now) {
    const { ball } = this;
    ball.x += ball.vx * dt; ball.y += ball.vy * dt;
    if (Math.abs(ball.y) > 0.97) { ball.y = Math.sign(ball.y) * 0.97; ball.vy = -Math.sign(ball.y) * Math.abs(ball.vy); }
    const side = ball.x > 0 ? 1 : 0;
    if (Math.abs(ball.x) > 1.46 && Math.abs(ball.x) < 1.54 && Math.sign(ball.vx) === Math.sign(ball.x) && Math.abs(ball.y - this.bats[side]) < 0.22) {
      const speed = Math.min(2.6, Math.hypot(ball.vx, ball.vy) * 1.06), bend = (ball.y - this.bats[side]) / 0.22 * 0.9;
      ball.vx = (side ? -1 : 1) * speed * Math.cos(bend); ball.vy = speed * Math.sin(bend);
      if (this.seats[side]) this.aim = (randomInt(100) / 100 - 0.5) * 0.32;   // the computer hits it off its middle, or a flat ball would go back and forth for good
    } else if (Math.abs(ball.x) > 1.65) {
      const won = side ? 0 : 1;
      if (++this.score[won] < 7) return this.serve(won ? -1 : 1, now);
      this.phase = 'over'; this.until = null; this.dirty = true;
      this.seats.forEach((s, i) => s && this.chips.played(s.id, 'pong', i === won));
    }
    return undefined;
  }
  frame() { const r = v => Math.round(v * 1000) / 1000; return { b: [r(this.ball.x), r(this.ball.y)], p: this.bats.map(r) }; }
  view(user) { return { phase: this.phase, until: this.until, score: this.score, seats: this.seats, you: this.seats.findIndex(s => s?.id === user), frame: this.frame() }; }
}

export const COLOURS = 6, LONG = 4, TRIES = 10;
/** How many are right and in place, and how many are right but somewhere else. */
export function mark(code, guess) { const right = code.filter((c, i) => c === guess[i]).length; let both = 0; for (let c = 0; c < COLOURS; ++c) both += Math.min(code.filter(x => x === c).length, guess.filter(x => x === c).length); return [right, both - right]; }

/** Codebreaker: everyone works on the same hidden code, and whoever needs the fewest guesses wins. */
export class Codebreaker {
  static most = 4;
  constructor({ chips, refuse, code }) { this.chips = chips; this.refuse = refuse; this.seats = Array(4).fill(null); this.phase = 'waiting'; this.code = code ?? null; this.fixed = !!code; this.until = null; this.dirty = true; }
  sit(user) { const at = this.seats.indexOf(null); if (at < 0) this.refuse(409, 'That table is full.'); this.seats[at] = { id: user, rows: [], in: false }; this.dirty = true; }
  leave(user) { const at = this.seats.findIndex(s => s?.id === user); if (at < 0) return; this.seats[at] = null; this.dirty = true; this.check(); }
  act(user, m, now) {
    const s = this.seats.find(o => o?.id === user) ?? this.refuse(409, 'Sit down first.');
    if (m.move === 'start') {
      if (this.phase === 'on') this.refuse(409, 'This round isn’t over.');
      if (!this.fixed) this.code = Array.from({ length: LONG }, () => randomInt(COLOURS));
      for (const o of this.seats) if (o) Object.assign(o, { rows: [], in: true, done: false });
      this.phase = 'on'; this.winners = null; this.until = now + 600000; this.dirty = true;
      return;
    }
    if (m.move !== 'guess') this.refuse(400, 'That didn’t make sense.');
    if (this.phase !== 'on' || !s.in || s.done) this.refuse(409, 'Wait for the next round.');
    const { guess } = m;
    if (!Array.isArray(guess) || guess.length !== LONG || guess.some(c => !Number.isInteger(c) || c < 0 || c >= COLOURS)) this.refuse(400, 'Pick four colours.');
    const marks = mark(this.code, guess);
    s.rows.push({ guess: [...guess], marks }); s.solved = marks[0] === LONG; s.done = s.solved || s.rows.length >= TRIES; this.dirty = true;
    this.check();
  }
  check(late = false) {
    const all = this.seats.filter(s => s?.in);
    if (this.phase !== 'on' || (!late && all.some(s => !s.done))) return;
    const best = Math.min(...all.filter(s => s.solved).map(s => s.rows.length));
    this.winners = all.filter(s => s.solved && s.rows.length === best).map(s => s.id);
    for (const s of all) this.chips.played(s.id, 'code', this.winners.includes(s.id));
    this.phase = 'over'; this.until = null; this.dirty = true;
  }
  tick(now) { if (this.phase === 'on' && now >= this.until) this.check(true); }
  view(user) {
    const over = this.phase === 'over';
    return { phase: this.phase, until: this.until, tries: TRIES, code: over ? this.code : null, winners: over ? this.winners : null,
      // Other people's guesses stay hidden until the round is over; how close they are doesn't.
      seats: this.seats.map(s => s && { id: s.id, in: s.in, done: !!s.done, solved: !!s.done && !!s.solved && s.in, rows: s.rows.map(r => ({ marks: r.marks, guess: over || s.id === user ? r.guess : null })) }) };
  }
}

export const FIELD = { w: 12, h: 10, mines: 18 };
/** Minefield: one field for everybody at the table. The first dig is always safe. */
export class Minefield {
  static most = 6;
  constructor({ chips, refuse, mines }) { this.chips = chips; this.refuse = refuse; this.given = mines; this.seats = Array(6).fill(null); this.until = null; this.dirty = true; this.fresh(); }
  fresh() { this.phase = 'on'; this.mines = null; this.open = new Set(); this.flags = new Map(); this.boom = null; this.dirty = true; for (const s of this.seats) if (s) s.dug = 0; }
  sit(user) { const at = this.seats.indexOf(null); if (at < 0) this.refuse(409, 'That table is full.'); this.seats[at] = { id: user, dug: 0 }; this.dirty = true; }
  leave(user) { const at = this.seats.findIndex(s => s?.id === user); if (at >= 0) { this.seats[at] = null; this.dirty = true; } }
  around(c) { const x = c % FIELD.w, y = Math.floor(c / FIELD.w), out = []; for (let dy = -1; dy <= 1; ++dy) for (let dx = -1; dx <= 1; ++dx) if ((dx || dy) && x + dx >= 0 && x + dx < FIELD.w && y + dy >= 0 && y + dy < FIELD.h) out.push(c + dx + dy * FIELD.w); return out; }
  number(c) { return this.around(c).filter(n => this.mines.has(n)).length; }
  act(user, m) {
    const s = this.seats.find(o => o?.id === user) ?? this.refuse(409, 'Sit down first.');
    if (m.move === 'start') { if (this.phase === 'on' && this.open.size) this.refuse(409, 'Finish this field first.'); return this.fresh(); }
    const c = m.cell;
    if (!['dig', 'flag'].includes(m.move) || !Number.isInteger(c) || c < 0 || c >= FIELD.w * FIELD.h) this.refuse(400, 'That didn’t make sense.');
    if (this.phase !== 'on' || this.open.has(c)) return undefined;
    this.dirty = true;
    if (m.move === 'flag') { if (!this.flags.delete(c)) this.flags.set(c, user); return undefined; }
    if (this.flags.has(c)) return undefined;
    if (!this.mines) {
      const safe = new Set([c, ...this.around(c)]), free = [...Array(FIELD.w * FIELD.h).keys()].filter(n => !safe.has(n));
      this.mines = new Set(this.given); while (this.mines.size < (this.given?.length ?? FIELD.mines)) this.mines.add(free[randomInt(free.length)]);
    }
    if (this.mines.has(c)) { this.boom = { cell: c, by: user }; return this.finish(false); }
    const todo = [c];
    while (todo.length) { const n = todo.pop(); if (this.open.has(n)) continue; this.open.add(n); this.flags.delete(n); ++s.dug; if (!this.number(n)) todo.push(...this.around(n).filter(o => !this.open.has(o))); }
    if (this.open.size === FIELD.w * FIELD.h - this.mines.size) this.finish(true);
    return undefined;
  }
  finish(won) { this.phase = won ? 'won' : 'lost'; for (const s of this.seats) if (s) this.chips.played(s.id, 'mines', won); }
  tick() {}
  view() {
    const over = this.phase !== 'on';
    return { phase: this.phase, w: FIELD.w, h: FIELD.h, left: (this.mines?.size ?? FIELD.mines) - this.flags.size, boom: this.boom, seats: this.seats,
      cells: Array.from({ length: FIELD.w * FIELD.h }, (_, c) => this.open.has(c) ? this.number(c) : over && this.mines.has(c) ? 'mine' : this.flags.has(c) ? 'flag' : null) };
  }
}
