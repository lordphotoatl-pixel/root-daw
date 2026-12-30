// Dominoes with a double-six set, for two to four, or two against two. A tile is its two numbers, the bigger one first: '64'.
// Draw: take tiles until one fits. Block: nothing to take. Fives: ends that add up to a multiple of five score at once.
import { mixed } from './cards.mjs';
import { Company, STAKES } from './company.mjs';

export const TILES = []; for (let a = 0; a <= 6; ++a) for (let b = 0; b <= a; ++b) TILES.push(`${a}${b}`);
export const pips = tiles => tiles.reduce((n, t) => n + Number(t[0]) + Number(t[1]), 0);
/** What the two open ends come to. A double counts both its halves, and so does a single tile. */
export function ends(line) {
  if (!line.length) return 0;
  if (line.length === 1) return line[0].a + line[0].b;
  const first = line[0], last = line.at(-1);
  return (first.a === first.b ? first.a * 2 : first.a) + (last.a === last.b ? last.b * 2 : last.b);
}
const five = n => Math.round(n / 5) * 5;

export class Dominoes extends Company {
  static most = 4;
  static game = 'dominoes';
  static settings = { players: [4, 3, 2], rules: ['draw', 'block', 'fives'], partners: [false, true], target: [100, 50, 150, 250], stake: STAKES };
  get teams() { return this.options.partners && this.seats.length === 4; }
  side(i) { return this.teams ? i % 2 : i; }
  begin(now) { this.scores = Array(this.teams ? 2 : this.seats.length).fill(0); this.hand = 0; this.opener = null; this.deal(now); }
  deal(now) {
    const n = this.seats.length, each = n === 4 && this.options.rules !== 'block' && !this.teams ? 5 : 7;
    let tiles;
    // The first hand opens with the highest double, so somebody has to have one.
    do { tiles = this.nextDeck ? this.nextDeck() : mixed([...TILES]); } while (this.opener === null && !tiles.slice(0, n * each).some(t => t[0] === t[1]));
    ++this.hand; this.line = []; this.summary = null; this.lately = null; this.must = null;
    this.seats.forEach((s, i) => { s.tiles = tiles.slice(i * each, i * each + each).sort().reverse(); s.passed = false; });
    this.pile = tiles.slice(n * each);
    if (this.opener === null) { for (let d = 6; d >= 0 && !this.must; --d) { const at = this.seats.findIndex(s => s.tiles.includes(`${d}${d}`)); if (at >= 0) { this.must = `${d}${d}`; this.opener = at; } } }
    this.give(this.opener, now);
  }
  /** Where a tile can go: at the left end, the right end, both or neither. */
  fits(tile) {
    if (!this.line.length) return !this.must || tile === this.must ? ['right'] : [];
    const has = n => tile.includes(String(n));
    return [has(this.line[0].a) && 'left', has(this.line.at(-1).b) && 'right'].filter(Boolean);
  }
  can(s) { return s.tiles.some(t => this.fits(t).length); }
  next(at, now) {
    const to = (at + 1) % this.seats.length;
    this.seats[to].passed = false;
    if (this.can(this.seats[to]) || this.pile.length) return this.give(to, now);
    // Nothing fits and there's nothing to take, so they pass. When everybody has to, the hand is blocked.
    if (!this.seats.some(s => this.can(s))) return this.settleHand(null, now);
    this.seats[to].passed = true;
    return this.rest(1100, now, t => this.next(to, t));
  }
  move(s, m, now) {
    const at = this.seats.indexOf(s);
    if (this.turn !== at) this.refuse(409, 'It isn’t your turn.');
    if (m.move === 'draw') {
      if (this.can(s)) this.refuse(409, 'You have a tile that fits.');
      s.tiles.push(this.pile.pop()); this.lately = { seat: at, drew: true };
      return this.can(s) || this.pile.length ? this.give(at, now) : (s.passed = true, this.rest(1100, now, t => this.next(at, t)));
    }
    if (m.move !== 'tile' || !s.tiles.includes(m.tile)) this.refuse(400, 'You don’t have that tile.');
    const may = this.fits(m.tile), end = may.length === 1 && m.end === undefined ? may[0] : m.end;
    if (!may.length) this.refuse(409, this.must && !this.line.length ? 'The highest double opens the first hand.' : 'That tile doesn’t fit.');
    if (!may.includes(end)) this.refuse(409, 'It doesn’t fit at that end.');
    s.tiles = s.tiles.filter(t => t !== m.tile);
    const [x, y] = [Number(m.tile[0]), Number(m.tile[1])];
    if (!this.line.length) this.line.push({ a: x, b: y });
    else if (end === 'left') { const { a } = this.line[0]; this.line.unshift(x === a ? { a: y, b: x } : { a: x, b: y }); }
    else { const { b } = this.line.at(-1); this.line.push(x === b ? { a: x, b: y } : { a: y, b: x }); }
    this.must = null;
    const sum = ends(this.line), points = this.options.rules === 'fives' && sum && sum % 5 === 0 ? sum : 0;
    this.scores[this.side(at)] += points; this.lately = { seat: at, tile: m.tile, end, points };
    return s.tiles.length ? this.next(at, now) : this.settleHand(at, now);
  }
  /** Going out scores what the others still hold. In a blocked hand the lightest does, unless two sides are as light. */
  settleHand(out, now) {
    const held = this.seats.map(s => pips(s.tiles)), sides = this.scores.map((_, side) => held.reduce((n, h, i) => n + (this.side(i) === side ? h : 0), 0));
    let side = out === null ? null : this.side(out), points = 0;
    if (out === null) { const least = Math.min(...sides); if (sides.filter(n => n === least).length === 1) side = sides.indexOf(least); }
    if (side !== null) { points = sides.reduce((n, h, i) => n + (i === side ? 0 : h), 0) - (out === null ? sides[side] : 0); if (this.options.rules === 'fives') points = five(points); this.scores[side] += points; }
    // After a tie the same person opens again.
    if (side !== null) this.opener = out ?? this.seats.findIndex((s, i) => this.side(i) === side && held[i] === Math.min(...held.filter((_, k) => this.side(k) === side)));
    this.summary = { out, side, points, blocked: out === null, tiles: this.seats.map(s => s.tiles) };
    const best = Math.max(...this.scores), top = this.scores.flatMap((n, i) => n === best ? [i] : []);
    if (best >= this.options.target && top.length === 1) return this.rest(5000, now, t => { this.last = { scores: [...this.scores], hands: this.hand }; this.finish(this.seats.flatMap((s, i) => this.side(i) === top[0] ? [i] : []), t); });
    return this.rest(8000, now, t => this.deal(t));
  }
  auto(s, now) {
    const at = this.seats.indexOf(s), options = s.tiles.flatMap(t => this.fits(t).map(end => ({ tile: t, end })));
    if (!options.length) return this.move(s, { move: 'draw' }, now);
    const worth = o => {
      const rest = s.tiles.filter(t => t !== o.tile), [x, y] = [Number(o.tile[0]), Number(o.tile[1])], line = !this.line.length ? [{ a: x, b: y }] : o.end === 'left' ? [x === this.line[0].a ? { a: y, b: x } : { a: x, b: y }, ...this.line] : [...this.line, x === this.line.at(-1).b ? { a: x, b: y } : { a: y, b: x }], sum = ends(line);
      const open = [line[0].a, line.at(-1).b];
      return (x + y) * 0.5 + (x === y ? 4 : 0) + rest.filter(t => open.some(n => t.includes(String(n)))).length * 2 + (this.options.rules === 'fives' && sum && sum % 5 === 0 ? sum * 1.5 : 0);
    };
    const best = options.reduce((a, b) => worth(b) > worth(a) ? b : a);
    return this.move(this.seats[at], { move: 'tile', ...best }, now);
  }
  look(mine) {
    if (this.phase !== 'on') return {};
    const mineNow = mine && this.turn === this.seats.indexOf(mine);
    return { line: this.line, pile: this.pile.length, scores: this.scores, teams: this.teams, hand: this.hand, lately: this.lately, must: this.must, summary: this.summary, sum: this.options.rules === 'fives' ? ends(this.line) : null,
      tiles: mine?.tiles ?? null, may: mineNow ? Object.fromEntries(mine.tiles.map(t => [t, this.fits(t)]).filter(e => e[1].length)) : {}, draw: !!mineNow && !this.can(mine) && this.pile.length > 0,
      seats: this.seats.map(s => ({ left: s.tiles.length, passed: !!s.passed })) };
  }
}
