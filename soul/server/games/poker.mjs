// No-limit Texas Hold'em for two to six. Free seats can be given to computer players, who see their own cards and the board, as anyone does.
import { randomInt } from 'node:crypto';
import { shuffled, worth, called, RANKS, SUITS, HIDDEN } from './cards.mjs';

export const SMALL = 5, BIG = 10, BUY_LEAST = 200, BUY_MOST = 2000;
const TURN_TIME = 30000, SHOW_TIME = 8000, NEXT_TIME = 4000, RUN_TIME = 1300, STREETS = { preflop: 3, flop: 1, turn: 1 }, AFTER = { preflop: 'flop', flop: 'turn', turn: 'river' };
const BOTS = ['Dex', 'Mira', 'Otis', 'June', 'Cass'];

/** Splits what was put in: everyone still in plays for each part they paid towards. `paid` is [{ seat, total, folded }]. */
export function pots(paid) {
  const out = [];
  let before = 0;
  for (const level of [...new Set(paid.filter(p => !p.folded).map(p => p.total))].sort((a, b) => a - b)) {
    if (level === before) continue;
    out.push({ amount: paid.reduce((n, p) => n + Math.max(0, Math.min(p.total, level) - before), 0), seats: paid.filter(p => !p.folded && p.total >= level).map(p => p.seat) });
    before = level;
  }
  const over = paid.reduce((n, p) => n + Math.max(0, p.total - before), 0);      // left by somebody who folded after paying more
  if (over && out.length) out.at(-1).amount += over;
  return out;
}

export class Poker {
  static most = 6;
  constructor({ chips, refuse, deck }) { this.chips = chips; this.refuse = refuse; this.nextDeck = deck ?? (() => shuffled()); this.seats = Array(6).fill(null); this.phase = 'waiting'; this.board = []; this.button = -1; this.turn = null; this.until = null; this.dirty = true; this.bots = 0; }
  seat(user) { return this.seats.find(s => s && s.id === user && !s.gone); }
  sit(user, m) {
    const at = this.seats.indexOf(null);
    if (at < 0) this.refuse(409, 'That table is full.');
    const { balance } = this.chips.of(user), stack = m.amount === undefined ? Math.min(balance, 1000) : m.amount;
    if (!Number.isInteger(stack) || stack < BUY_LEAST || stack > BUY_MOST) this.refuse(400, `Bring ${BUY_LEAST} to ${BUY_MOST} chips.`);
    if (!this.chips.hold(user, stack)) this.refuse(409, 'You don’t have that many chips.');
    this.seats[at] = { id: user, stack, held: stack, idle: 0 };
    this.dirty = true;
  }
  addBot() {
    const at = this.seats.indexOf(null);
    if (at < 0) this.refuse(409, 'That table is full.');
    const name = BOTS.find(n => !this.seats.some(s => s?.name === n)) ?? 'House';
    this.seats[at] = { id: `bot${++this.bots}`, bot: true, name, stack: 1000, held: 0, idle: 0, nerve: 0.7 + randomInt(60) / 100 }; this.dirty = true;
  }
  get running() { return !['waiting', 'show'].includes(this.phase); }
  leave(user) {
    const s = this.seat(user);
    if (!s) return;
    this.dirty = true;
    if (!this.running || !s.cards) { this.seats[this.seats.indexOf(s)] = null; if (!s.bot) this.chips.settle('poker', [{ user, held: s.held, back: s.stack }]); return; }
    s.gone = true;
    // Somebody all in, or whose cards are already up, has nothing left to decide, so their hand plays on without them.
    if (!s.folded && s.stack > 0 && !this.open) { const turn = this.turn === this.seats.indexOf(s); s.folded = true; if (turn || this.left().length === 1) this.onward(); }
  }
  left() { return this.seats.filter(s => s?.cards && !s.folded); }
  after(from, fits) { for (let i = 1; i <= 6; ++i) { const n = (from + i + 6) % 6; if (this.seats[n] && fits(this.seats[n])) return n; } return -1; }

  start(now) {
    const inPlay = this.seats.filter(s => s?.stack > 0);
    this.deck = this.nextDeck(); this.board = []; this.results = null; this.open = false; this.phase = 'preflop'; this.dirty = true;
    for (const s of this.seats) if (s) Object.assign(s, { cards: null, folded: false, bet: 0, total: 0, last: null, seen: null, won: 0, hand: null });
    this.button = this.after(this.button, s => s.stack > 0);
    for (let round = 0; round < 2; ++round) for (let i = 0, at = this.button; i < inPlay.length; ++i) { at = this.after(at, s => s.stack > 0); (this.seats[at].cards ??= []).push(this.deck.pop()); }
    const small = inPlay.length === 2 ? this.button : this.after(this.button, s => s.cards), big = this.after(small, s => s.cards);
    this.pay(this.seats[small], SMALL); this.seats[small].last = 'small blind'; this.pay(this.seats[big], BIG); this.seats[big].last = 'big blind';
    this.price = BIG; this.raise = BIG;
    this.pass(big, now);
  }
  pay(s, amount) { const paid = Math.min(amount, s.stack); s.stack -= paid; s.bet += paid; s.total += paid; return paid; }
  owes(s) { return s.cards && !s.folded && s.stack > 0 && (s.seen === null || s.bet < this.price); }
  /** Gives the turn to whoever is next, or goes on when everyone has answered. */
  pass(from, now = Date.now()) {
    this.dirty = true;
    if (this.left().length === 1) return this.end(now);
    const next = this.after(from, s => this.owes(s)), able = this.left().filter(s => s.stack > 0);
    // One person with chips left has nobody to bet against, once they've matched what's there.
    if (next >= 0 && !(able.length === 1 && this.seats[next].bet >= this.price)) { this.turn = next; this.until = now + TURN_TIME; if (this.seats[next].bot) this.thinks = now + 900 + randomInt(1500); return undefined; }
    this.turn = null;
    if (this.phase === 'river') return this.end(now);
    if (able.length < 2) { this.open = true; this.until = now + RUN_TIME; return undefined; }       // no more betting: turn the cards over one street at a time
    return this.street(now);
  }
  onward(now) { return this.pass(this.turn ?? this.button, now); }
  street(now) {
    this.deck.pop();
    for (let i = 0; i < STREETS[this.phase]; ++i) this.board.push(this.deck.pop());
    this.phase = AFTER[this.phase]; this.price = 0; this.raise = BIG;
    for (const s of this.seats) if (s?.cards) { s.bet = 0; s.seen = null; if (!s.folded && s.stack) s.last = null; }
    this.pass(this.button, now);
  }
  /** What this person may do now: how much a call costs, and from where to where they can raise. */
  may(s) {
    if (this.turn === null || this.seats[this.turn] !== s) return null;
    const call = Math.min(s.stack, this.price - s.bet), top = s.bet + s.stack;
    // Somebody all in for less than a full raise doesn't let those who already answered raise again.
    const again = s.seen === null || this.price - s.seen >= this.raise, others = this.left().some(o => o !== s && o.stack > 0);
    return { check: call <= 0, call: Math.max(0, call), raise: again && others && top > this.price ? { least: Math.min(top, this.price + this.raise), most: top } : null };
  }
  act(user, m, now) {
    const s = this.seat(user) ?? this.refuse(409, 'Sit down first.');
    if (m.move === 'bot') { if (this.seats.filter(o => o?.bot).length >= 5) this.refuse(409, 'That’s as many as fit.'); return this.addBot(); }
    if (m.move === 'no bots') { if (this.running) this.refuse(409, 'Wait until this hand is over.'); this.seats = this.seats.map(o => o?.bot ? null : o); this.dirty = true; return undefined; }
    if (m.move === 'buy') {
      if (this.running && s.cards && !s.folded) this.refuse(409, 'Wait until this hand is over.');
      if (!Number.isInteger(m.amount) || m.amount < BIG || s.stack + m.amount > BUY_MOST) this.refuse(400, `You can have up to ${BUY_MOST} in front of you.`);
      if (!this.chips.hold(user, m.amount)) this.refuse(409, 'You don’t have that many chips.');
      s.stack += m.amount; s.held += m.amount; s.idle = 0; this.dirty = true;
      return undefined;
    }
    s.idle = 0;
    return this.move(s, m.move, m.amount, now);
  }
  move(s, move, amount, now) {
    const may = this.may(s) ?? this.refuse(409, 'It isn’t your turn.');
    if (move === 'fold') { s.folded = true; s.last = 'folded'; }
    else if (move === 'check') { if (!may.check) this.refuse(409, 'There’s a bet to answer.'); s.last = 'checked'; }
    else if (move === 'call') { if (may.check) this.refuse(409, 'There’s nothing to call.'); this.pay(s, may.call); s.last = s.stack ? 'called' : 'all in'; }
    else if (move === 'raise') {
      if (!may.raise) this.refuse(409, 'You can’t raise now.');
      if (!Number.isInteger(amount) || amount < may.raise.least || amount > may.raise.most) this.refuse(400, `Raise to ${may.raise.least} at least, and ${may.raise.most} at most.`);
      const first = this.price === 0;
      this.pay(s, amount - s.bet); this.raise = Math.max(this.raise, s.bet - this.price); this.price = s.bet;
      s.last = s.stack ? `${first ? 'bet' : 'raised to'} ${amount}` : 'all in';
    } else this.refuse(400, 'That didn’t make sense.');
    s.seen = this.price;
    this.pass(this.seats.indexOf(s), now);
  }
  end(now) {
    const inHand = this.seats.filter(s => s?.cards), still = this.left();
    // What nobody matched goes back first.
    const most = inHand.reduce((a, b) => b.total > a.total ? b : a), second = Math.max(...inHand.filter(s => s !== most).map(s => s.total));
    if (most.total > second) { most.stack += most.total - second; most.total = second; }
    const shown = still.length > 1;
    if (shown) { this.open = true; for (const s of still) { s.worth = worth([...s.cards, ...this.board]); s.hand = called(s.worth); } }
    this.results = [];
    for (const pot of pots(inHand.map(s => ({ seat: this.seats.indexOf(s), total: s.total, folded: s.folded })))) {
      const best = shown ? Math.max(...pot.seats.map(i => this.seats[i].worth)) : 0, winners = shown ? pot.seats.filter(i => this.seats[i].worth === best) : pot.seats;
      // An odd chip goes to whoever sits first after the button.
      winners.sort((a, b) => (a - this.button + 5) % 6 - (b - this.button + 5) % 6);
      winners.forEach((i, k) => { const share = Math.floor(pot.amount / winners.length) + (k < pot.amount % winners.length ? 1 : 0); this.seats[i].stack += share; this.seats[i].won += share; });
      this.results.push({ amount: pot.amount, winners: winners.map(i => this.seats[i].id), hand: shown ? this.seats[winners[0]].hand : null });
    }
    this.chips.settle('poker', this.seats.filter(s => s && !s.bot).map(s => s.gone ? { user: s.id, held: s.held, back: s.stack } : { user: s.id, held: s.held, now: s.stack }));
    for (const s of inHand) if (!s.bot) this.chips.played(s.id, 'poker', s.won > 0);
    for (const s of this.seats) if (s && !s.bot) s.held = s.gone ? 0 : s.stack;
    this.phase = 'show'; this.turn = null; this.until = now + (shown ? SHOW_TIME : NEXT_TIME); this.dirty = true;
  }
  tick(now) {
    if (this.phase === 'waiting') { if (this.seats.filter(s => s?.stack > 0).length >= 2 && this.seats.some(s => s && !s.bot && s.stack > 0)) { this.until ??= now + 2500; if (now >= this.until) this.start(now); } else this.until = null; return; }
    if (this.phase === 'show') {
      if (now < this.until) return;
      for (const s of this.seats) if (s && !s.bot && !s.stack) ++s.idle;
      for (const s of this.seats) if (s && !s.gone && s.idle >= 2) this.leave(s.id);
      this.seats = this.seats.map(s => !s || s.gone ? null : s);
      for (const s of this.seats) { if (s) Object.assign(s, { cards: null, bet: 0, total: 0, last: null, won: 0, hand: null }); if (s?.bot && s.stack < BIG * 5) s.stack = 1000; }
      this.phase = 'waiting'; this.until = null; this.board = []; this.results = null; this.open = false; this.dirty = true;
      return;
    }
    if (this.turn === null) { if (now >= this.until) this.run(now); return; }
    const s = this.seats[this.turn];
    if (s.bot) { if (now >= this.thinks) this.decide(s, now); return; }
    if (now >= this.until) { ++s.idle; this.move(s, this.may(s).check ? 'check' : 'fold', 0, now); }
  }
  /** Nobody can bet any more, so the rest of the board comes by itself. */
  run(now) { this.deck.pop(); for (let i = 0; i < STREETS[this.phase]; ++i) this.board.push(this.deck.pop()); this.phase = AFTER[this.phase]; this.dirty = true; if (this.phase === 'river') return this.end(now); this.until = now + RUN_TIME; return undefined; }

  /** A computer player: guesses its chances by dealing the unseen cards a few times, from what it can see itself. */
  decide(s, now) {
    const may = this.may(s), chance = chances(s.cards, this.board, Math.min(3, this.left().length - 1)), pot = this.seats.reduce((n, o) => n + (o?.total ?? 0), 0), price = may.call / (pot + may.call || 1), mood = randomInt(100) / 100;
    const to = part => Math.max(may.raise.least, Math.min(may.raise.most, Math.round((this.price + pot * part) / 5) * 5));
    if (may.raise && chance * s.nerve > 0.62 && mood < 0.7) return this.move(s, 'raise', to(chance > 0.8 ? 0.8 : 0.5), now);
    if (may.raise && may.check && mood < 0.08) return this.move(s, 'raise', to(0.4), now);
    if (may.check) return this.move(s, 'check', 0, now);
    return this.move(s, chance * (0.85 + s.nerve * 0.2) > price + 0.04 ? 'call' : 'fold', 0, now);
  }
  view(user) {
    const mine = this.seat(user);
    return { phase: this.phase, until: this.until, turn: this.turn, button: this.button, board: this.board, price: this.price ?? 0, blinds: [SMALL, BIG], buy: [BUY_LEAST, BUY_MOST], results: this.results, may: mine ? this.may(mine) : null,
      pot: this.phase === 'show' ? this.results.reduce((n, r) => n + r.amount, 0) : this.seats.reduce((n, s) => n + (s?.total ?? 0), 0),
      seats: this.seats.map(s => s && { id: s.id, name: s.name, bot: !!s.bot, stack: s.stack, bet: s.bet ?? 0, folded: !!s.folded, gone: !!s.gone, last: s.last ?? null, won: s.won ?? 0, hand: this.phase === 'show' ? s.hand ?? null : null,
        cards: s.cards ? s === mine || (this.open && !s.folded) ? s.cards : s.folded ? [] : [HIDDEN, HIDDEN] : [] }) };
  }
}

/** How often two cards win against so many others. */
export function chances(cards, board, others, times = 80) {
  const seen = new Set([...cards, ...board]), rest = [];
  for (const s of SUITS) for (const r of RANKS) if (!seen.has(r + s)) rest.push(r + s);
  let won = 0;
  for (let t = 0; t < times; ++t) {
    const need = 5 - board.length + others * 2;
    for (let i = 0; i < need; ++i) { const k = i + Math.floor(Math.random() * (rest.length - i)); [rest[i], rest[k]] = [rest[k], rest[i]]; }
    const full = [...board, ...rest.slice(0, 5 - board.length)], own = worth([...cards, ...full]);
    let good = 1;
    for (let o = 0; o < others; ++o) { const theirs = worth([...full, ...rest.slice(5 - board.length + o * 2, 7 - board.length + o * 2)]); if (theirs > own) { good = 0; break; } if (theirs === own) good = 0.5; }
    won += good;
  }
  return won / times;
}
