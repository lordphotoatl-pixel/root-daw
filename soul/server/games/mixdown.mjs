// Mixdown: get rid of your cards by matching the colour, the number or the sign of the last one. For two to six.
// A card is its colour and what it says: 'r7'. m mutes the next person, b plays the round backwards, l layers two cards on the next person;
// 'wx' is a Remix, which picks a new colour, and 'wd' a Drop, which picks one and gives the next person four.
import { randomInt } from 'node:crypto';
import { mixed } from './cards.mjs';
import { Company, STAKES } from './company.mjs';

export const COLOURS = 'ragb';      // red, amber, green, blue
export const worth = card => card[0] === 'w' ? 50 : /\d/.test(card[1]) ? Number(card[1]) : 20;
export function pack() {
  const cards = [];
  for (const c of COLOURS) for (const what of '123456789mbl') cards.push(c + what, c + what);
  for (let i = 0; i < 4; ++i) cards.push('wx', 'wd');
  return cards;
}

export class Mixdown extends Company {
  static most = 6;
  static game = 'mixdown';
  static settings = { players: [4, 2, 3, 5, 6], target: [0, 200, 500], stack: [true, false], stake: STAKES };      // a target of 0 is a single round
  begin(now) { this.scores = this.seats.map(() => 0); this.round = 0; this.first = randomInt(this.seats.length); this.deal(now); }
  deal(now) {
    ++this.round; this.deck = this.nextDeck ? this.nextDeck() : mixed(pack()); this.pile = []; this.way = 1; this.owed = 0; this.drawn = null; this.quiet = null; this.summary = null; this.lately = null;
    for (const s of this.seats) { s.cards = this.deck.splice(-7); s.solo = false; }
    // The first card up is a plain one, so nobody starts by being punished.
    const at = this.deck.findLastIndex(c => /\d/.test(c[1])); this.pile.push(...this.deck.splice(at, 1)); this.colour = this.pile[0][0];
    this.sort(); this.give(this.first, now);
  }
  sort() { for (const s of this.seats) s.cards.sort((a, b) => (COLOURS + 'w').indexOf(a[0]) - (COLOURS + 'w').indexOf(b[0]) || a.localeCompare(b)); }
  get top() { return this.pile.at(-1); }
  step(from, n = 1) { const all = this.seats.length; return ((from + this.way * n) % all + all) % all; }
  may(s) {
    if (this.drawn) return this.fits(this.drawn) ? [this.drawn] : [];
    return [...new Set(s.cards.filter(c => this.fits(c)))];
  }
  /** When cards are owed, only another of the same kind passes them on. */
  fits(card) { if (this.owed) return this.options.stack && card[1] === this.top[1] && (card[0] === 'w') === (this.top[0] === 'w'); return card[0] === 'w' || card[0] === this.colour || card[1] === this.top[1] && this.top[0] !== 'w'; }
  take(s, n) {
    const got = [];
    for (let i = 0; i < n; ++i) { if (!this.deck.length) { const top = this.pile.pop(); this.deck = mixed(this.pile); this.pile = [top]; } if (!this.deck.length) break; got.push(this.deck.pop()); }
    s.cards.push(...got); if (s.cards.length > 1) s.solo = false; this.sort();
    return got;
  }
  move(s, m, now) {
    const at = this.seats.indexOf(s);
    if (m.move === 'solo') { if (this.quiet?.seat === at) this.quiet = null; else if (!(this.turn === at && s.cards.length === 2)) this.refuse(409, 'Say it when you’re about to have one card left.'); s.solo = true; return undefined; }
    if (m.move === 'catch') { if (!this.quiet || this.quiet.seat === at) this.refuse(409, 'There’s nobody to catch.'); const who = this.quiet.seat; this.quiet = null; this.take(this.seats[who], 2); this.lately = { seat: at, caught: who }; return undefined; }
    if (this.turn !== at) this.refuse(409, 'It isn’t your turn.');
    if (m.move === 'draw') {
      if (this.drawn) this.refuse(409, 'You’ve already taken one.');
      this.quiet = null;
      if (this.owed) { const n = this.owed; this.owed = 0; this.take(s, n); this.lately = { seat: at, took: n }; return this.give(this.step(at), now); }
      const [card] = this.take(s, 1); this.lately = { seat: at, took: 1 };
      if (card && this.fits(card)) { this.drawn = card; return this.give(at, now); }
      return this.give(this.step(at), now);
    }
    if (m.move === 'keep') { if (!this.drawn) this.refuse(409, 'Take a card first.'); this.drawn = null; return this.give(this.step(at), now); }
    if (m.move !== 'card' || !s.cards.includes(m.card)) this.refuse(400, 'You don’t have that card.');
    if (!this.may(s).includes(m.card)) this.refuse(409, this.owed ? 'You have to take the cards, or pass them on.' : this.drawn ? 'You can only play the card you took.' : 'That card doesn’t match.');
    const wild = m.card[0] === 'w';
    if (wild && !(typeof m.colour === 'string' && m.colour.length === 1 && COLOURS.includes(m.colour))) this.refuse(400, 'Pick a colour.');
    s.cards.splice(s.cards.indexOf(m.card), 1); this.pile.push(m.card); this.colour = wild ? m.colour : m.card[0]; this.drawn = null; this.quiet = null;
    this.lately = { seat: at, card: m.card, colour: this.colour };
    let next = this.step(at);
    if (m.card[1] === 'm') { this.lately.muted = next; next = this.step(at, 2); }
    if (m.card[1] === 'b') { this.way = -this.way; next = this.seats.length === 2 ? at : this.step(at); }
    if (m.card[1] === 'l') this.owed += 2;
    if (m.card === 'wd') this.owed += 4;
    if (!s.cards.length) return this.settleRound(at, now);
    if (s.cards.length === 1 && !s.solo) this.quiet = { seat: at, since: now };
    return this.give(next, now);
  }
  /** Computer players forget to say it now and then, and notice when somebody else does. */
  meanwhile(now) {
    if (!this.quiet) return;
    const s = this.seats[this.quiet.seat], { since } = this.quiet;
    if (s.bot && !this.quiet.asked && now - since > 500 * this.pace) { this.quiet.asked = true; if (randomInt(100) < 80) { this.quiet = null; s.solo = true; this.dirty = true; return; } }
    if (!this.quiet.tried && now - since > 3500 * this.pace) { this.quiet.tried = true; const other = this.seats.findIndex((o, i) => o.bot && i !== this.quiet.seat); if (other >= 0 && randomInt(100) < 50) { this.move(this.seats[other], { move: 'catch' }, now); this.dirty = true; } }
  }
  settleRound(at, now) {
    if (this.owed) { this.take(this.seats[this.step(at)], this.owed); this.owed = 0; }
    const points = this.seats.reduce((n, s) => n + s.cards.reduce((k, c) => k + worth(c), 0), 0); this.scores[at] += points; this.first = at; this.summary = { out: at, points, left: this.seats.map(s => s.cards.length) };
    if (this.scores[at] >= this.options.target) return this.rest(3500, now, t => { this.last = { scores: this.options.target ? [...this.scores] : null, hands: this.round }; this.finish([at], t); });
    return this.rest(7000, now, t => this.deal(t));
  }
  auto(s, now) {
    const can = this.may(s), next = this.seats[this.step(this.seats.indexOf(s))];
    if (!can.length) return this.move(s, { move: this.drawn ? 'keep' : 'draw' }, now);
    const count = c => s.cards.filter(o => o[0] === c).length, value = c => c[0] === 'w' ? next.cards.length < 3 ? 40 : -20 : worth(c) + count(c[0]) * 2 + (next.cards.length < 3 && /[ml]/.test(c[1]) ? 30 : 0), card = can.reduce((a, b) => value(b) > value(a) ? b : a);
    if (s.bot && s.cards.length === 2 && randomInt(100) < 70) s.solo = true;
    return this.move(s, { move: 'card', card, colour: [...COLOURS].reduce((a, b) => count(b) > count(a) ? b : a) }, now);
  }
  look(mine) {
    if (this.phase !== 'on') return {};
    const at = this.seats.indexOf(mine), turn = !!mine && this.turn === at;
    return { top: this.top, colour: this.colour, deck: this.deck.length, way: this.way, owed: this.owed, scores: this.scores, round: this.round, lately: this.lately, summary: this.summary, quiet: this.quiet?.seat ?? null,
      cards: mine?.cards ?? null, may: turn ? this.may(mine) : [], drawn: turn ? this.drawn : null, solo: !!mine && !mine.solo && (this.quiet?.seat === at || turn && mine.cards.length === 2), seats: this.seats.map(s => ({ left: s.cards.length, solo: !!s.solo && s.cards.length === 1 })) };
  }
}
