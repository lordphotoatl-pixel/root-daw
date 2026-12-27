// What spades, dominoes, Mixdown and Tonk have in common: settings, who sits where, getting ready, stakes, turns, and computer players in the seats nobody took.
// A game built on this says how to deal (`begin`), what may be done (`move`), what a computer player would do (`auto`) and what each person may see (`look`).
// Computer players get their own hand and what's on the table, as anyone does. The same code plays a turn for somebody who let theirs run out.
import { randomInt } from 'node:crypto';

const TURN_TIME = 45000, READY_TIME = 60000, IDLE = 3;
const BOTS = ['Dex', 'Mira', 'Otis', 'June', 'Cass', 'Theo', 'Nova', 'Reese', 'Wes'];
export const STAKES = [0, 10, 50, 100];

export class Company {
  static settings = {};      // name: what it may be, the first one to start with
  static risk = 1;           // how many times the stake somebody can lose in one game
  constructor({ chips, refuse, nameOf = id => id, pace = 1, deck }) {
    Object.assign(this, { chips, refuse, nameOf, pace, nextDeck: deck, phase: 'waiting', turn: null, until: null, then: null, last: null, dirty: true, bots: 0 });
    this.options = Object.fromEntries(Object.entries(this.constructor.settings).map(([k, v]) => [k, v[0]]));
    this.seats = Array(this.options.players ?? this.constructor.most).fill(null);
  }
  get running() { return this.phase === 'on'; }
  get places() { return this.seats.length; }
  seat(user) { return this.seats.find(s => s && !s.bot && s.id === user); }
  /** A seat somebody could have now. Between games a computer player gives theirs up, and in a game too when nothing is at stake. */
  spare() { const empty = this.seats.indexOf(null); if (this.running) return this.options.stake ? -1 : this.seats.findIndex(s => s?.bot); return empty >= 0 ? empty : this.seats.findIndex(s => s?.bot); }
  get hasRoom() { return this.spare() >= 0; }
  sit(user) {
    const at = this.spare();
    if (at < 0) this.refuse(409, this.running && this.options.stake && this.seats.some(s => s.bot) ? 'They’re playing for chips, so you can sit down when this game ends. You can watch until then.' : 'That table is full.');
    const was = this.running ? this.seats[at] : {};
    this.seats[at] = { ...was, id: user, bot: false, name: undefined, ready: false, idle: 0, held: 0 };
    if (this.running && this.turn === at) this.until = Date.now() + TURN_TIME;
    if (!this.running) this.unready();
    this.dirty = true;
  }
  robot(seat = {}) { const name = BOTS.find(n => !this.seats.some(s => s?.name === n)) ?? 'House'; return { ...seat, id: `bot${++this.bots}`, bot: true, name, ready: false, idle: 0, held: 0 }; }
  /** Getting up in the middle of a game costs what was at stake, and a computer player finishes it for the others. */
  leave(user, now = Date.now()) {
    const s = this.seat(user);
    if (!s) return;
    this.dirty = true;
    const at = this.seats.indexOf(s);
    if (!this.running) { this.seats[at] = null; this.unready(); return; }
    if (s.held) this.chips.settle(this.constructor.game, [{ user, held: s.held }]);
    this.chips.played(user, this.constructor.game, false);
    this.seats[at] = this.robot(s);
    if (this.turn === at) this.thinks = now + 900 * this.pace;
  }
  unready() { for (const s of this.seats) if (s) s.ready = false; if (!this.running) this.until = null; }

  act(user, m, now) {
    const s = this.seat(user) ?? this.refuse(409, 'Sit down first.');
    if (this.running) { if (['ready', 'set', 'swap'].includes(m.move)) this.refuse(409, 'Wait until this game is over.'); this.move(s, m, now); s.idle = 0; s.late = false; this.dirty = true; return; }
    if (m.move === 'ready') return this.ready(s, now);
    if (m.move === 'set') return this.set(m.name, m.value);
    if (m.move === 'swap') {
      if (!Number.isInteger(m.seat) || m.seat < 0 || m.seat >= this.seats.length) this.refuse(400, 'There’s no such seat.');
      const there = this.seats[m.seat];
      if (there && !there.bot) this.refuse(409, 'Somebody is sitting there.');
      this.seats[this.seats.indexOf(s)] = null; this.seats[m.seat] = s; this.unready(); this.last = null; this.dirty = true; return;
    }
    this.refuse(400, 'Start a game first.');
  }
  set(name, value) {
    const may = Object.hasOwn(this.constructor.settings, name) ? this.constructor.settings[name] : null;
    if (!may?.includes(value)) this.refuse(400, 'That can’t be set like that.');
    if (name === 'players') { const people = this.seats.filter(s => s && !s.bot); if (people.length > value) this.refuse(409, 'There are more of you than that.'); const kept = this.seats.map(s => s && !s.bot ? s : null); while (kept.length > value) kept.splice(kept.lastIndexOf(null), 1); while (kept.length < value) kept.push(null); this.seats = kept; }
    this.options[name] = value; this.unready(); this.last = null; this.dirty = true;
  }
  /** Everyone at the table has to say they're ready, so nobody's chips go on it because of somebody else. */
  ready(s, now) {
    if (this.options.stake && this.chips.of(s.id).balance < this.options.stake * this.constructor.risk) this.refuse(409, `You need ${this.options.stake * this.constructor.risk} chips for this table.`);
    s.ready = true; this.dirty = true;
    if (this.seats.every(o => !o || o.bot || o.ready)) this.start(now); else this.until ??= now + READY_TIME;
  }
  start(now) {
    const stake = this.options.stake * this.constructor.risk;
    if (stake) {
      const paid = [], short = this.seats.find(s => s && !s.bot && !(this.chips.hold(s.id, stake) && paid.push(s)));
      if (short) { if (paid.length) this.chips.settle(this.constructor.game, paid.map(s => ({ user: s.id, held: stake, back: stake }))); this.unready(); this.refuse(409, 'Somebody at the table doesn’t have enough chips.'); }
    }
    this.seats = this.seats.map(s => s && !s.bot ? { id: s.id, bot: false, ready: false, idle: 0, held: stake } : null);
    for (let i = 0; i < this.seats.length; ++i) this.seats[i] ??= this.robot();
    this.phase = 'on'; this.last = null; this.turn = null; this.until = null; this.then = null; this.dirty = true;
    this.begin(now);
  }
  /** `pays` is how many stakes each seat lost; the winners share them. What computer players lose or win is the house's. */
  finish(winners, now, pays = null) {
    const { stake } = this.options, owed = this.seats.map((s, i) => winners.includes(i) ? 0 : pays?.[i] ?? 1), pot = owed.reduce((n, k) => n + k, 0) * stake;
    const share = i => { const k = winners.indexOf(i); return k < 0 ? 0 : Math.floor(pot / winners.length) + (k < pot % winners.length ? 1 : 0); };
    const change = this.seats.map((s, i) => share(i) - owed[i] * stake);
    if (stake) this.chips.settle(this.constructor.game, this.seats.flatMap((s, i) => s.bot ? [] : [{ user: s.id, held: s.held, back: s.held + change[i] }]));
    this.seats.forEach((s, i) => { if (!s.bot) this.chips.played(s.id, this.constructor.game, winners.includes(i)); s.held = 0; s.ready = false; });
    this.last = { ...this.last, names: this.seats.map(s => ({ id: s.id, name: s.bot ? s.name : this.nameOf(s.id) })), winners, change: stake ? change : null };
    this.phase = 'waiting'; this.turn = null; this.until = null; this.then = null; this.dirty = true;
  }
  give(at, now) { if (this.turn !== at) this.seats[at].late = false; this.turn = at; this.until = now + TURN_TIME; this.then = null; this.thinks = now + (800 + randomInt(900)) * this.pace; this.dirty = true; }
  /** Nobody's turn for a moment, so people can see what happened. */
  rest(ms, now, then) { this.turn = null; this.until = now + ms * this.pace; this.then = then; this.dirty = true; }
  tick(now) {
    if (!this.running) { if (this.until && now >= this.until) { this.until = null; for (const s of this.seats) if (s && !s.bot && !s.ready) this.seats[this.seats.indexOf(s)] = null; this.dirty = true; if (this.seats.some(s => s?.ready)) try { this.start(now); } catch { /* they were short of chips, and everyone is asked again */ } } return undefined; }
    if (this.then) { if (now >= this.until) { const { then } = this; this.then = null; then(now); } return undefined; }
    this.meanwhile?.(now);
    const s = this.seats[this.turn];
    if (!s) return undefined;
    if (s.bot) { if (now >= this.thinks) { this.dirty = true; this.auto(s, now); } return undefined; }
    if (now < this.until) return undefined;
    this.dirty = true;
    // One turn can be several moves, like taking a card and throwing one, and only counts once.
    if (!s.late && ++s.idle >= IDLE) return this.leave(s.id, now);
    s.late = true; this.auto(s, now);
    if (this.running && this.seats[this.turn] === s && s.late) this.until = now + 800 * this.pace;
    return undefined;
  }
  view(user) {
    const mine = this.seat(user) ?? null, more = this.look(mine, user);
    return { phase: this.phase, turn: this.turn, until: this.turn === null && this.running ? null : this.until, options: this.options, choices: this.constructor.settings, open: this.hasRoom, last: this.last, you: this.seats.indexOf(mine), ...more,
      seats: this.seats.map((s, i) => s && { id: s.id, name: s.name, bot: !!s.bot, ready: !!s.ready, ...more.seats?.[i] }) };
  }
}
