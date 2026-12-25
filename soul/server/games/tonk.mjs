// Tonk, or knock rummy, for two to four. Five cards each, a game is one deal, and the lowest count wins when somebody knocks.
import { randomInt } from 'node:crypto';
import { shuffled, RANKS } from './cards.mjs';
import { Company, STAKES } from './company.mjs';

const LOW = 'A23456789TJQK', SUITS = 'shcd';
export const points = card => card[0] === 'A' ? 1 : 'TJQK'.includes(card[0]) ? 10 : Number(card[0]);
export const count = cards => cards.reduce((n, c) => n + points(c), 0);
/** Three or four of a kind, or three or more in a row of one suit with the ace low. */
export function spread(cards) {
  if (cards.length < 3 || new Set(cards).size !== cards.length) return false;
  if (cards.every(c => c[0] === cards[0][0])) return true;
  const at = cards.map(c => LOW.indexOf(c[0])).sort((a, b) => a - b);
  return cards.every(c => c[1] === cards[0][1]) && at.every((n, i) => !i || n === at[i - 1] + 1);
}
const tidy = cards => [...cards].sort((a, b) => LOW.indexOf(a[0]) - LOW.indexOf(b[0]) || SUITS.indexOf(a[1]) - SUITS.indexOf(b[1]));
/** Every spread a hand has in it, the heaviest first. */
export function spreads(cards) {
  const out = [];
  for (const r of RANKS) { const same = cards.filter(c => c[0] === r); if (same.length >= 3) out.push(same); }
  for (const s of SUITS) { const run = tidy(cards.filter(c => c[1] === s)); for (let i = 0; i < run.length; ++i) for (let k = run.length; k >= i + 3; --k) if (spread(run.slice(i, k))) out.push(run.slice(i, k)); }
  return out.sort((a, b) => count(b) - count(a));
}

export class Tonk extends Company {
  static most = 4;
  static game = 'tonk';
  static risk = 2;
  static settings = { players: [3, 2, 4], stake: STAKES };
  begin(now) {
    this.deck = this.nextDeck ? this.nextDeck() : shuffled(); this.first = this.first === undefined ? randomInt(this.seats.length) : (this.first + 1) % this.seats.length; this.down = []; this.drew = false; this.lately = null;
    for (const s of this.seats) s.cards = tidy(this.deck.splice(-5));
    this.pile = [this.deck.pop()];
    // 49 or 50 in the first five cards wins at once, for double.
    const made = this.seats.map(s => count(s.cards)), most = Math.max(...made);
    if (most >= 49) return this.over('dealt', made.flatMap((n, i) => n === most ? [i] : []), now, () => 2);
    return this.give(this.first, now);
  }
  move(s, m, now) {
    const at = this.seats.indexOf(s);
    if (this.turn !== at) this.refuse(409, 'It isn’t your turn.');
    if (m.move === 'knock') {
      if (this.drew) this.refuse(409, 'You can only knock before you take a card.');
      const made = this.seats.map(o => count(o.cards)), others = made.filter((_, i) => i !== at), least = Math.min(...others);
      if (made[at] < least) return this.over('knock', [at], now, () => 1, at);
      // Somebody was as low or lower: whoever knocked is caught, and pays double.
      return this.over('caught', made.flatMap((n, i) => i !== at && n === least ? [i] : []), now, i => i === at ? 2 : 1, at);
    }
    if (m.move === 'draw') {
      if (this.drew) this.refuse(409, 'You’ve already taken a card.');
      if (m.from !== 'deck' && m.from !== 'pile') this.refuse(400, 'Take one from the deck or the pile.');
      if (m.from === 'pile' && !this.pile.length) this.refuse(409, 'There’s nothing on the pile.');
      s.cards.push(m.from === 'deck' ? this.deck.pop() : this.pile.pop()); s.cards = tidy(s.cards); this.drew = true; this.lately = { seat: at, drew: m.from };
      return this.give(at, now);
    }
    if (!this.drew) this.refuse(409, 'Take a card first, or knock.');
    if (m.move === 'spread') {
      const cards = Array.isArray(m.cards) && m.cards.length <= 6 ? m.cards.map(String) : [];
      if (!cards.every(c => s.cards.includes(c)) || !spread(cards)) this.refuse(400, 'A spread is three or four of a kind, or three or more in a row of one suit.');
      s.cards = s.cards.filter(c => !cards.includes(c)); this.down.push({ by: at, cards: tidy(cards) }); this.lately = { seat: at, spread: true };
      return s.cards.length ? this.give(at, now) : this.over('tonk', [at], now, () => 2);
    }
    if (m.move === 'hit') {
      const to = Number.isInteger(m.on) ? this.down[m.on] : null;
      if (!s.cards.includes(m.card)) this.refuse(400, 'You don’t have that card.');
      if (!to || !spread([...to.cards, m.card])) this.refuse(409, 'That card doesn’t go there.');
      s.cards = s.cards.filter(c => c !== m.card); to.cards = tidy([...to.cards, m.card]); this.lately = { seat: at, hit: m.card };
      return s.cards.length ? this.give(at, now) : this.over('tonk', [at], now, () => 2);
    }
    if (m.move !== 'discard' || !s.cards.includes(m.card)) this.refuse(400, 'You don’t have that card.');
    s.cards = s.cards.filter(c => c !== m.card); this.pile.push(m.card); this.drew = false; this.lately = { seat: at, threw: m.card };
    if (!s.cards.length) return this.over('out', [at], now, () => 1);
    if (!this.deck.length) { const made = this.seats.map(o => count(o.cards)), least = Math.min(...made); return this.over('empty', made.flatMap((n, i) => n === least ? [i] : []), now, () => 1); }
    return this.give((at + 1) % this.seats.length, now);
  }
  /** Everybody's cards go up, and stay up until the next game. */
  over(how, winners, now, pays, by = null) {
    this.last = { how, by, cards: this.seats.map(s => s.cards), counts: this.seats.map(s => count(s.cards)), down: this.down };
    this.finish(winners, now, this.seats.map((_, i) => pays(i)));
  }
  auto(s, now) {
    const at = this.seats.indexOf(s), hits = card => this.down.findIndex(d => spread([...d.cards, card]));
    if (!this.drew) {
      const mine = count(s.cards), fewest = Math.min(...this.seats.filter((_, i) => i !== at).map(o => o.cards.length));
      if (s.bot && mine <= (fewest <= 2 ? 3 : fewest <= 4 ? 7 : 11)) return this.move(s, { move: 'knock' }, now);
      const top = this.pile.at(-1), use = top && (hits(top) >= 0 || spreads([...s.cards, top]).some(x => x.includes(top)));
      return this.move(s, { move: 'draw', from: use ? 'pile' : 'deck' }, now);
    }
    const [best] = spreads(s.cards);
    if (best) return this.move(s, { move: 'spread', cards: best }, now);
    const hit = s.cards.find(c => hits(c) >= 0);
    if (hit) return this.move(s, { move: 'hit', card: hit, on: hits(hit) }, now);
    // Throw the heaviest card that isn't halfway to a spread.
    const near = c => s.cards.filter(o => o !== c && (o[0] === c[0] || o[1] === c[1] && Math.abs(LOW.indexOf(o[0]) - LOW.indexOf(c[0])) <= 2)).length, heavy = c => points(c) - near(c) * 4;
    return this.move(s, { move: 'discard', card: s.cards.reduce((a, b) => heavy(b) > heavy(a) ? b : a) }, now);
  }
  look(mine) {
    if (this.phase !== 'on') return {};
    const at = this.seats.indexOf(mine);
    return { deck: this.deck.length, pile: this.pile.at(-1) ?? null, down: this.down, lately: this.lately, drew: !!mine && this.turn === at && this.drew, cards: mine?.cards ?? null, count: mine ? count(mine.cards) : null,
      hits: mine && this.turn === at && this.drew ? Object.fromEntries(mine.cards.map(c => [c, this.down.flatMap((d, i) => spread([...d.cards, c]) ? [i] : [])]).filter(e => e[1].length)) : {}, seats: this.seats.map(s => ({ left: s.cards.length })) };
  }
}
