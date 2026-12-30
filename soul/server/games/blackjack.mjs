// Blackjack for up to five against the house: six packs, the dealer stands on every 17, blackjack pays 3 to 2.
import { shuffled, HIDDEN } from './cards.mjs';

export const LEAST = 10, MOST = 500;
const PACKS = 6, BET_TIME = 15000, TURN_TIME = 25000, SHOW_TIME = 7000, HANDS = 4;
const points = card => card[0] === 'A' ? 11 : 'TJQK'.includes(card[0]) ? 10 : Number(card[0]);
/** The total, with aces counted as eleven while that fits. */
export function total(cards) {
  let sum = 0, aces = 0;
  for (const c of cards) { sum += points(c); if (c[0] === 'A') ++aces; }
  while (sum > 21 && aces) { sum -= 10; --aces; }
  return { sum, soft: aces > 0 };
}
const natural = cards => cards.length === 2 && total(cards).sum === 21;

export class Blackjack {
  static most = 5;
  constructor({ chips, refuse, shoe }) { this.chips = chips; this.refuse = refuse; this.seats = Array(5).fill(null); this.shoe = shoe ?? shuffled(PACKS); this.fixed = !!shoe; this.dealer = []; this.phase = 'betting'; this.until = null; this.turn = null; this.dirty = true; }
  seat(user) { return this.seats.find(s => s && s.id === user && !s.gone); }
  sit(user) { const at = this.seats.indexOf(null); if (at < 0) this.refuse(409, 'That table is full.'); this.seats[at] = { id: user, bet: 0, hands: [], gone: false, idle: 0 }; this.dirty = true; }
  leave(user) {
    const s = this.seat(user);
    if (!s) return;
    this.dirty = true;
    if (this.phase === 'betting' || !s.hands.length) { if (s.bet) this.chips.settle('blackjack', [{ user, held: s.bet, back: s.bet }]); this.seats[this.seats.indexOf(s)] = null; if (!this.seats.some(o => o?.bet) && this.phase === 'betting') this.until = null; return; }
    s.gone = true;       // what they bet still plays out, and is paid
    if (this.turn && this.seats[this.turn.seat] === s) { for (const h of s.hands) h.done = true; this.next(); }
  }
  draw() { if (!this.shoe.length) this.shoe = shuffled(PACKS); return this.shoe.pop(); }

  act(user, m, now) {
    const s = this.seat(user) ?? this.refuse(409, 'Sit down first.');
    s.idle = 0;
    if (m.move === 'bet') {
      if (this.phase !== 'betting') this.refuse(409, 'Wait for the next round.');
      const bet = m.amount;
      if (!Number.isInteger(bet) || bet < LEAST || bet > MOST || bet % 10) this.refuse(400, `Bet ${LEAST} to ${MOST}, in tens.`);
      if (s.bet) this.refuse(409, 'Your bet is down.');
      if (!this.chips.hold(user, bet)) this.refuse(409, 'You don’t have that many chips.');
      s.bet = bet; this.until ??= now + BET_TIME; this.dirty = true;
      if (this.seats.every(o => !o || o.bet)) this.deal(now);
      return;
    }
    if (this.phase !== 'playing' || !this.turn || this.seats[this.turn.seat] !== s) this.refuse(409, 'It isn’t your turn.');
    if (!this.may(s).includes(m.move)) this.refuse(409, 'You can’t do that with this hand.');
    const hand = s.hands[this.turn.hand];
    if (m.move === 'hit') { hand.cards.push(this.draw()); if (total(hand.cards).sum >= 21) hand.done = true; }
    if (m.move === 'stand') hand.done = true;
    if (m.move === 'double') { this.more(user, hand.bet); hand.bet *= 2; hand.doubled = true; hand.cards.push(this.draw()); hand.done = true; }
    if (m.move === 'split') {
      this.more(user, hand.bet);
      const aces = hand.cards[0][0] === 'A', other = { cards: [hand.cards.pop()], bet: hand.bet, split: true };
      hand.split = true;
      s.hands.splice(this.turn.hand + 1, 0, other);
      for (const h of [hand, other]) { h.cards.push(this.draw()); if (aces || total(h.cards).sum === 21) h.done = true; }
    }
    this.until = now + TURN_TIME; this.dirty = true;
    if (hand.done) this.next(now);
  }
  more(user, amount) { if (!this.chips.hold(user, amount)) this.refuse(409, 'You don’t have enough chips for that.'); }
  /** What this person can do with the hand that's being played. */
  may(s) {
    if (this.phase !== 'playing' || !this.turn || this.seats[this.turn.seat] !== s) return [];
    const { cards, bet } = s.hands[this.turn.hand], two = cards.length === 2, rich = this.chips.of(s.id).balance >= bet;
    return ['hit', 'stand', ...(two && rich ? ['double'] : []), ...(two && rich && s.hands.length < HANDS && points(cards[0]) === points(cards[1]) ? ['split'] : [])];
  }

  deal(now) {
    if (!this.fixed && this.shoe.length < PACKS * 52 / 4) this.shoe = shuffled(PACKS);
    this.phase = 'playing'; this.dealer = []; this.dirty = true;
    const playing = this.seats.filter(s => s?.bet);
    for (const s of this.seats) if (s) { s.hands = s.bet ? [{ cards: [], bet: s.bet }] : []; if (!s.bet) ++s.idle; }
    for (let i = 0; i < 2; ++i) { for (const s of playing) s.hands[0].cards.push(this.draw()); this.dealer.push(this.draw()); }
    for (const s of playing) if (natural(s.hands[0].cards)) s.hands[0].done = true;
    if (natural(this.dealer)) return this.finish(now);        // the dealer looks first, so nobody doubles into a lost hand
    return this.next(now);
  }
  next(now = Date.now()) {
    for (let i = 0; i < this.seats.length; ++i) for (let k = 0; k < (this.seats[i]?.hands.length ?? 0); ++k) if (!this.seats[i].hands[k].done) {
      if (this.seats[i].gone) { this.seats[i].hands[k].done = true; continue; }
      this.turn = { seat: i, hand: k }; this.until = now + TURN_TIME; this.dirty = true; return;
    }
    const alive = this.seats.some(s => s?.hands.some(h => total(h.cards).sum <= 21 && !(natural(h.cards) && !h.split)));
    if (alive) while (total(this.dealer).sum < 17) this.dealer.push(this.draw());
    this.finish(now);
  }
  finish(now) {
    const house = total(this.dealer).sum, houseNatural = natural(this.dealer), changes = [];
    for (const s of this.seats) if (s?.hands.length) {
      let held = 0, back = 0;
      for (const h of s.hands) {
        const { sum } = total(h.cards), own = natural(h.cards) && !h.split;
        h.result = sum > 21 ? 'bust' : own && !houseNatural ? 'blackjack' : houseNatural && !own ? 'lost' : house > 21 || sum > house ? 'won' : sum === house ? 'push' : 'lost';
        h.back = { blackjack: h.bet * 5 / 2, won: h.bet * 2, push: h.bet }[h.result] ?? 0; h.done = true;
        held += h.bet; back += h.back;
      }
      s.change = back - held;
      changes.push({ user: s.id, held, back });
    }
    this.chips.settle('blackjack', changes);
    for (const { user, held, back } of changes) this.chips.played(user, 'blackjack', back > held);
    this.phase = 'done'; this.turn = null; this.until = now + SHOW_TIME; this.dirty = true;
  }
  tick(now) {
    if (this.until === null || now < this.until) return;
    this.dirty = true;
    if (this.phase === 'betting') this.deal(now);
    else if (this.phase === 'playing') { const s = this.seats[this.turn.seat]; ++s.idle; s.hands[this.turn.hand].done = true; this.next(now); }
    else {
      this.seats = this.seats.map(s => !s || s.gone || s.idle >= 4 ? null : { ...s, bet: 0, hands: [], change: undefined });
      this.phase = 'betting'; this.until = null; this.dealer = [];
    }
  }
  view(user) {
    const mine = this.seat(user);
    return { phase: this.phase, until: this.until, turn: this.turn, least: LEAST, most: MOST, may: mine ? this.may(mine) : [],
      dealer: { cards: this.phase === 'playing' ? this.dealer.map((c, i) => i ? HIDDEN : c) : this.dealer, total: this.dealer.length ? total(this.phase === 'playing' ? this.dealer.slice(0, 1) : this.dealer).sum : null },
      seats: this.seats.map(s => s && { id: s.id, bet: s.bet, change: s.change, gone: s.gone, hands: s.hands.map(h => ({ cards: h.cards, bet: h.bet, total: total(h.cards).sum, soft: total(h.cards).soft, result: h.result })) }) };
  }
}
