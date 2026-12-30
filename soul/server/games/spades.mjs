// Spades for two to four: two against two with four, everyone for themselves with fewer. The ordinary game, and Joker Joker Deuce Deuce: two jokers and two deuces above the ace of spades.
import { shuffled, RANKS } from './cards.mjs';
import { Company, STAKES } from './company.mjs';

const BIG = 'XB', LITTLE = 'XL', ORDER = 'shcd';
/** The top trumps of each way to play, best first, and the two cards that stay in the box, so there are always 52. */
export const RULES = { hearts: { top: [BIG, LITTLE, '2h', '2s'], out: ['2d', '2c'] }, diamonds: { top: [BIG, LITTLE, '2d', '2s'], out: ['2h', '2c'] }, standard: { top: [], out: [] } };

export const suitOf = (card, rules) => RULES[rules].top.includes(card) ? 's' : card[1];
export const strength = (card, rules) => { const k = RULES[rules].top.indexOf(card); return k >= 0 ? 20 - k : RANKS.indexOf(card[0]); };
/** Which card of a trick takes it. */
export function takes(cards, rules) {
  const led = suitOf(cards[0], rules), value = c => { const s = suitOf(c, rules); return s === 's' ? 100 + strength(c, rules) : s === led ? strength(c, rules) : -1; };
  return cards.reduce((best, c, i) => value(c) > value(cards[best]) ? i : best, 0);
}
/** What one side scored in a hand. `bids` and `tricks` are those of the one or two people on it. Ten tricks too many, over the whole game, cost a hundred. */
export function score(bids, tricks, bags) {
  const sum = all => all.reduce((n, k) => n + k, 0), bid = sum(bids), got = sum(tricks);
  let points = 0, extra = 0;
  bids.forEach((b, i) => { if (b === 0) points += tricks[i] ? -100 : 100; });
  if (got >= bid) { extra = got - bid; points += bid * 10 + extra; } else points -= bid * 10;
  let now = bags + extra;
  if (now >= 10) { now -= 10; points -= 100; }
  return { points, bags: now, extra };
}

export class Spades extends Company {
  static most = 4;
  static game = 'spades';
  static settings = { players: [4, 2, 3], rules: ['hearts', 'diamonds', 'standard'], target: [250, 100, 500], stake: STAKES };
  get teams() { return this.seats.length === 4; }
  side(i) { return this.teams ? i % 2 : i; }
  /** The seats on one side, one or two of them. */
  on(side) { return this.seats.filter((_, i) => this.side(i) === side); }
  begin(now) { const n = this.seats.length; this.scores = Array(this.teams ? 2 : n).fill(0); this.bags = this.scores.map(() => 0); this.dealer = (this.dealer ?? n - 1) % n; this.hand = 0; this.deal(now); }
  deal(now) {
    const { rules } = this.options, { top, out } = RULES[rules], n = this.seats.length, each = n === 3 ? 17 : 13;
    // Three get 17 each, which leaves the lowest club out. Two get 13 each, and nobody knows what the other half of the deck was.
    const none = n === 3 ? [top.length ? '3c' : '2c'] : [];
    const deck = this.nextDeck ? this.nextDeck() : shuffled(1, undefined, top.length ? [BIG, LITTLE] : []).filter(c => !out.includes(c) && !none.includes(c));
    ++this.hand; this.stage = 'bid'; this.trick = []; this.before = null; this.broken = false; this.summary = null; this.dealer = (this.dealer + 1) % n;
    this.seats.forEach((s, i) => { s.cards = deck.slice(i * each, i * each + each).sort((a, b) => ORDER.indexOf(suitOf(a, rules)) - ORDER.indexOf(suitOf(b, rules)) || strength(b, rules) - strength(a, rules)); s.bid = null; s.tricks = 0; });
    this.give((this.dealer + 1) % n, now);
  }
  legal(s) {
    const { rules } = this.options, suit = c => suitOf(c, rules);
    if (!this.trick.length) { const others = s.cards.filter(c => suit(c) !== 's'); return this.broken || !others.length ? s.cards : others; }
    const same = s.cards.filter(c => suit(c) === suit(this.trick[0].card));
    return same.length ? same : s.cards;
  }
  move(s, m, now) {
    const at = this.seats.indexOf(s), n = this.seats.length;
    if (this.turn !== at) this.refuse(409, 'It isn’t your turn.');
    if (this.stage === 'bid') {
      if (m.move !== 'bid' || !Number.isInteger(m.bid) || m.bid < 0 || m.bid > s.cards.length) this.refuse(400, `Bid from 0 to ${s.cards.length}.`);
      s.bid = m.bid;
      if (this.seats.every(o => o.bid !== null)) this.stage = 'play';
      return this.give((at + 1) % n, now);
    }
    if (m.move !== 'card' || !s.cards.includes(m.card)) this.refuse(400, 'You don’t have that card.');
    if (!this.legal(s).includes(m.card)) this.refuse(409, this.trick.length ? 'You have to follow suit.' : 'Spades haven’t been played yet, so you can’t lead one.');
    s.cards = s.cards.filter(c => c !== m.card); this.trick.push({ seat: at, card: m.card });
    if (suitOf(m.card, this.options.rules) === 's') this.broken = true;
    if (this.trick.length < n) return this.give((at + 1) % n, now);
    this.winner = this.trick[takes(this.trick.map(t => t.card), this.options.rules)].seat;
    return this.rest(1500, now, t => this.collect(t));
  }
  collect(now) {
    const w = this.winner; ++this.seats[w].tricks; this.before = this.trick; this.trick = []; this.winner = null;
    if (this.seats[w].cards.length) return this.give(w, now);
    this.summary = this.scores.map((_, side) => { const own = this.on(side), r = score(own.map(s => s.bid), own.map(s => s.tricks), this.bags[side]); this.scores[side] += r.points; this.bags[side] = r.bags; return { bid: own.reduce((n, s) => n + s.bid, 0), got: own.reduce((n, s) => n + s.tricks, 0), points: r.points }; });
    const best = Math.max(...this.scores), over = this.scores.filter(n => n === best).length === 1 && (best >= this.options.target || Math.min(...this.scores) <= -200);
    if (over) { this.last = { scores: [...this.scores], summary: this.summary, hands: this.hand }; return this.finish(this.seats.flatMap((_, i) => this.scores[this.side(i)] === best ? [i] : []), now); }
    return this.rest(7000, now, t => this.deal(t));
  }
  auto(s, now) { return this.move(s, this.stage === 'bid' ? { move: 'bid', bid: guess(s.cards, this.options.rules, this.seats.length) } : { move: 'card', card: this.choose(s) }, now); }
  choose(s) {
    const { rules } = this.options, at = this.seats.indexOf(s), can = this.legal(s), mate = this.teams ? (at + 2) % 4 : -1, partner = this.seats[mate] ?? { bid: null, tricks: 0 }, value = c => (suitOf(c, rules) === 's' ? 100 : 0) + strength(c, rules), up = [...can].sort((a, b) => value(a) - value(b)), low = up[0], none = s.bid === 0;
    const need = s.bid + (partner.bid ?? 0) - s.tricks - partner.tricks;
    if (!this.trick.length) { if (none) return low; const sure = can.filter(c => suitOf(c, rules) !== 's' && c[0] === 'A'); if (need > 0 && sure.length) return sure[0]; if (need > 0 && value(up.at(-1)) >= 117) return up.at(-1); return low; }
    const cards = this.trick.map(t => t.card), wins = c => takes([...cards, c], rules) === cards.length, winning = up.filter(wins), losing = up.filter(c => !wins(c)), holder = this.trick[takes(cards, rules)].seat;
    if (none) return losing.at(-1) ?? low;
    // Taking a trick away from a partner who bid nothing keeps their bid safe.
    if (partner.bid === 0 && holder === mate && winning.length) return winning[0];
    if (holder === mate && partner.bid !== 0) return losing[0] ?? low;
    if (need <= 0) return losing.at(-1) ?? low;
    return winning.length ? this.trick.length === this.seats.length - 1 ? winning[0] : suitOf(winning.at(-1), rules) === 's' && suitOf(cards[0], rules) !== 's' ? winning[0] : winning.at(-1) : losing[0] ?? low;
  }
  look(mine) {
    if (this.phase !== 'on') return {};
    const at = this.seats.indexOf(mine);
    return { teams: this.teams, stage: this.stage, scores: this.scores, bags: this.bags, dealer: this.dealer, hand: this.hand, trick: this.trick, before: this.before, winner: this.winner ?? null, broken: this.broken, summary: this.summary,
      cards: mine?.cards ?? null, may: mine && this.turn === at && this.stage === 'play' ? this.legal(mine) : [], seats: this.seats.map(s => ({ bid: s.bid, tricks: s.tricks, left: s.cards.length })) };
  }
}

/** How many tricks a hand looks good for. */
export function guess(cards, rules, players = 4) {
  const by = { s: [], h: [], d: [], c: [] };
  for (const c of cards) by[suitOf(c, rules)].push(strength(c, rules));
  let n = 0;
  const high = RULES[rules].top.length ? 14 : 11;
  const strong = by.s.filter(v => v >= high).length; n += strong * 0.95 + Math.max(0, by.s.length - strong - 2) * 0.6 + by.s.filter(v => v < high && v >= 10).length * 0.35;
  for (const suit of 'hdc') { const v = by[suit]; if (v.includes(12) && v.length < 7) n += 0.9; if (v.includes(11) && v.length > 1 && v.length < 6) n += 0.6; if (v.length < 2 && by.s.length > 2) n += 0.4; }
  return Math.max(1, Math.min(cards.length, Math.round(n * { 2: 1.6, 3: 1.2, 4: 1 }[players] * (RULES[rules].top.length ? 1 : 1.25))));
}
