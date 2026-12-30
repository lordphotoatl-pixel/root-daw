// Spades, dominoes, Mixdown and Tonk on their own: their rules with known cards, and many whole games between computer players.
import test from 'node:test';
import assert from 'node:assert/strict';
import { shuffled } from '../server/games/cards.mjs';
import { Spades, takes, score, suitOf, RULES } from '../server/games/spades.mjs';
import { Dominoes, TILES, ends, pips } from '../server/games/dominoes.mjs';
import { Mixdown, pack } from '../server/games/mixdown.mjs';
import { Tonk, spread, spreads, count } from '../server/games/tonk.mjs';

const refuse = (status, message) => { throw Object.assign(new Error(message), { status }); };
const wrong = (status, work) => assert.throws(work, error => error.status === status, `${work}`);
class Purse {
  constructor() { this.all = new Map(); this.games = []; }
  of(user) { if (!this.all.has(user)) this.all.set(user, { balance: 1000, held: 0 }); return this.all.get(user); }
  hold(user, n) { const p = this.of(user); if (!Number.isInteger(n) || n <= 0 || p.balance < n) return false; p.balance -= n; p.held += n; return true; }
  settle(_, changes) { for (const { user, held, now = 0, back = 0 } of changes) { const p = this.of(user); p.held += now - held; p.balance += back; assert.ok(p.held >= 0 && back >= 0 && Number.isInteger(p.balance), `${user}: ${JSON.stringify(p)}`); } }
  played(user, game, won) { this.games.push([user, game, won]); }
}
const T = 1e12, words = text => text.split(' ');
/** A table with these people at it, set like this and started. */
const table = (Game, people, options = {}, more = {}) => { const chips = new Purse(), t = new Game({ chips, refuse, pace: 0, ...more }); t.sit(people[0]); for (const [k, v] of Object.entries(options)) t.act(people[0], { move: 'set', name: k, value: v }, T); for (const p of people.slice(1)) t.sit(p); for (const p of people) t.act(p, { move: 'ready' }, T); return t; };
const at = (t, user) => t.seats.findIndex(s => s?.id === user);
/** Plays on until something is true, with everybody's turn played by the computer. */
const run = (t, done, most = 60000) => { let now = T; for (let i = 0; i < most; ++i) { if (done()) return now; now += 60000; if (t.running && !t.then && t.turn !== null) { const s = t.seats[t.turn]; if (!s.bot) { t.auto(s, now); continue; } } t.tick(now); } throw new Error(`still going: ${JSON.stringify(t.view('nobody')).slice(0, 600)}`); };

test('spades: jokers and deuces are the top trumps, in tone’s order', () => {
  const beats = (rules, ...cards) => cards[takes(cards, rules)];
  assert.deepEqual(RULES.hearts.top, ['XB', 'XL', '2h', '2s']);
  for (let i = 0; i < 3; ++i) assert.equal(beats('hearts', RULES.hearts.top[i + 1], RULES.hearts.top[i]), RULES.hearts.top[i]);
  assert.equal(beats('hearts', 'As', '2s'), '2s'); assert.equal(beats('hearts', '2h', 'Ah'), '2h'); assert.equal(suitOf('2h', 'hearts'), 's'); assert.equal(suitOf('2h', 'standard'), 'h');
  assert.equal(beats('diamonds', '2s', '2d'), '2d'); assert.equal(beats('standard', 'As', '2s'), 'As'); assert.equal(beats('standard', '5h', 'Ah', 'Kd', '3s'), '3s'); assert.equal(beats('standard', '5h', 'Ad', 'Kd', '4h'), '5h');
  for (const rules of ['hearts', 'diamonds', 'standard']) { const t = table(Spades, ['a'], { rules }); const all = t.seats.flatMap(s => s.cards); assert.equal(new Set(all).size, 52); assert.ok(t.seats.every(s => s.cards.length === 13)); for (const c of RULES[rules].out) assert.ok(!all.includes(c)); assert.equal(all.includes('XB'), rules !== 'standard'); }
});
test('spades: what a hand scores', () => {
  assert.deepEqual(score([4, 3], [5, 3], 0), { points: 71, bags: 1, extra: 1 }); assert.equal(score([4, 3], [3, 3], 0).points, -70); assert.deepEqual(score([2, 2], [4, 3], 8), { points: 43 - 100, bags: 1, extra: 3 });
  assert.equal(score([0, 4], [0, 4], 0).points, 140); assert.equal(score([0, 4], [1, 3], 0).points, -60); assert.equal(score([0, 0], [0, 0], 0).points, 200);
});
test('spades: following suit, breaking spades, partners across the table', () => {
  const hands = [words('3s 4h 5h 6h 7h 8h 9h Th Jh Qh Kh Ah 3d'), words('4s 5s 6s 7s 8s 9s Ts Js Qs Ks As 2s 4d'), words('3c 4c 5c 6c 7c 8c 9c Tc Jc Qc Kc Ac 5d'), words('XB XL 2h 6d 7d 8d 9d Td Jd Qd Kd Ad 3h')];
  const t = table(Spades, ['a', 'b'], {}, { deck: () => hands.flat() }); assert.equal(at(t, 'a'), 0); assert.equal(at(t, 'b'), 1);
  assert.equal(t.turn, 1); wrong(409, () => t.act('a', { move: 'bid', bid: 1 }, T)); wrong(400, () => t.act('b', { move: 'bid', bid: 14 }, T)); wrong(400, () => t.act('b', { move: 'card', card: '4d' }, T)); t.act('b', { move: 'bid', bid: 9 }, T); t.move(t.seats[2], { move: 'bid', bid: 1 }, T); t.move(t.seats[3], { move: 'bid', bid: 3 }, T); t.act('a', { move: 'bid', bid: 0 }, T);
  assert.equal(t.stage, 'play'); assert.deepEqual(t.legal(t.seats[1]), ['4d']); wrong(409, () => t.act('b', { move: 'card', card: 'As' }, T)); t.act('b', { move: 'card', card: '4d' }, T);
  t.move(t.seats[2], { move: 'card', card: '5d' }, T); assert.ok(!t.legal(t.seats[3]).includes('2h'), 'the high deuce is a spade'); t.move(t.seats[3], { move: 'card', card: 'Ad' }, T); wrong(409, () => t.act('a', { move: 'card', card: 'Ah' }, T)); t.act('a', { move: 'card', card: '3d' }, T);
  assert.equal(t.view('a').winner, 3); t.tick(T + 9); assert.equal(t.turn, 3); assert.equal(t.seats[3].tricks, 1);
});
test('spades: for two and three, everyone for themselves', () => {
  for (const rules of ['hearts', 'diamonds', 'standard']) for (const [players, each] of [[2, 13], [3, 17], [4, 13]]) { const t = table(Spades, ['a', 'b'], { players, rules }), all = t.seats.flatMap(s => s.cards); assert.equal(all.length, players * each); assert.equal(new Set(all).size, all.length); if (players === 3 && rules !== 'standard') for (const c of RULES[rules].top) assert.ok(all.includes(c), 'every top trump is dealt'); assert.equal(t.scores.length, players === 4 ? 2 : players); }
  const t = table(Spades, ['a', 'b'], { players: 3 }); assert.throws(() => t.act('b', { move: 'bid', bid: 18 }, T), /0 to 17/); assert.deepEqual(score([4], [6], 9), { points: 42 - 100, bags: 1, extra: 2 }); assert.equal(score([0], [0], 0).points, 100);
  t.seats.forEach((s, i) => { s.cards = [['As', 'Kd', 'Qd'][i]]; s.bid = 1; s.tricks = 0; }); t.stage = 'play'; t.trick = []; t.broken = true; t.scores = [240, 0, 0]; t.give(0, T); for (const s of [...t.seats]) t.move(s, { move: 'card', card: s.cards[0] }, T); t.tick(T + 9); assert.deepEqual(t.last.scores, [250, -10, -10]); assert.deepEqual(t.last.winners, [0]);
});
test('dominoes: ends, opening, taking, passing and a blocked hand', () => {
  assert.equal(TILES.length, 28); assert.equal(pips(TILES), 168); assert.equal(ends([{ a: 5, b: 5 }]), 10); assert.equal(ends([{ a: 5, b: 5 }, { a: 5, b: 0 }]), 10); assert.equal(ends([{ a: 6, b: 4 }, { a: 4, b: 1 }]), 7);
  const first = words('66 61 50 40 30 20 10 65 55 44 33 22 11 00'), rest = TILES.filter(t => !first.includes(t)), t = table(Dominoes, ['a', 'b'], { players: 2, rules: 'fives' }, { deck: () => [...first, ...rest] });
  assert.equal(t.turn, 0); assert.equal(t.must, '66'); wrong(409, () => t.act('a', { move: 'tile', tile: '61' }, T)); wrong(400, () => t.act('a', { move: 'tile', tile: '55' }, T)); t.act('a', { move: 'tile', tile: '66' }, T); assert.deepEqual(t.scores, [0, 0]);
  wrong(409, () => t.act('b', { move: 'draw' }, T)); wrong(409, () => t.act('b', { move: 'tile', tile: '44' }, T)); t.act('b', { move: 'tile', tile: '65', end: 'right' }, T); assert.equal(ends(t.line), 17); t.act('a', { move: 'tile', tile: '61', end: 'left' }, T); assert.equal(ends(t.line), 6);
  t.act('b', { move: 'tile', tile: '55' }, T); assert.equal(ends(t.line), 11); t.act('a', { move: 'tile', tile: '50' }, T); assert.deepEqual(t.line, [{ a: 1, b: 6 }, { a: 6, b: 6 }, { a: 6, b: 5 }, { a: 5, b: 5 }, { a: 5, b: 0 }]);
  const b = table(Dominoes, ['a', 'b'], { players: 2, rules: 'block' }, { deck: () => [...words('66 50 40 30 20 10 00 55 54 53 52 51 44 43'), ...TILES] }); b.pile = []; b.act('a', { move: 'tile', tile: '66' }, T); assert.equal(b.summary.blocked, true); assert.equal(b.summary.side, 0); assert.equal(b.scores[0], pips(words('55 54 53 52 51 44 43')) - 15);
});
test('Mixdown: matching, passing cards on, and the last card', () => {
  const cards = pack(); assert.equal(cards.length, 104); assert.equal(new Set(cards).size, 50);
  const t = table(Mixdown, ['a', 'b', 'c'], { players: 3 }); t.turn = null; t.colour = 'r'; t.pile = ['r5']; const hand = (u, text) => { t.seats[at(t, u)].cards = words(text); };
  hand('a', 'r7 b5 g1 wx rl gm'); hand('b', 'bl g2 g3'); hand('c', 'b9 a1 a2'); t.give(0, T); assert.deepEqual(t.may(t.seats[0]), ['r7', 'b5', 'wx', 'rl']); wrong(409, () => t.act('a', { move: 'card', card: 'g1' }, T)); wrong(400, () => t.act('a', { move: 'card', card: 'wx' }, T)); wrong(409, () => t.act('b', { move: 'card', card: 'bl' }, T));
  t.act('a', { move: 'card', card: 'rl' }, T); assert.equal(t.owed, 2); assert.deepEqual(t.may(t.seats[1]), ['bl']); wrong(409, () => t.act('b', { move: 'card', card: 'g2' }, T)); t.act('b', { move: 'card', card: 'bl' }, T); assert.equal(t.owed, 4); t.act('c', { move: 'draw' }, T); assert.equal(t.seats[2].cards.length, 7); assert.equal(t.turn, 0); assert.equal(t.colour, 'b');
  t.act('a', { move: 'card', card: 'wx', colour: 'g' }, T); assert.equal(t.colour, 'g'); t.act('b', { move: 'card', card: 'g2' }, T); assert.equal(t.view('b').quiet, 1); wrong(409, () => t.act('b', { move: 'catch' }, T)); t.act('a', { move: 'catch' }, T); assert.equal(t.seats[1].cards.length, 3); wrong(409, () => t.act('a', { move: 'catch' }, T));
  hand('c', 'g9 g8'); t.act('c', { move: 'solo' }, T); t.act('c', { move: 'card', card: 'g9' }, T); assert.equal(t.quiet, null); t.act('a', { move: 'card', card: 'gm' }, T); assert.equal(t.turn, 2, 'the muted person is passed over'); t.act('c', { move: 'card', card: 'g8' }, T); assert.equal(t.summary.out, 2); t.tick(T + 99); assert.deepEqual(t.last.winners, [2]);
});
test('Tonk: spreads, knocking, being caught, and a hand that wins as it’s dealt', () => {
  for (const [text, good] of [['7s 7h 7d', true], ['As 2s 3s', true], ['Qs Ks As', false], ['4h 5h 6h 7h', true], ['4h 5h 6d', false], ['4h 5h', false], ['4h 4h 4d', false]]) assert.equal(spread(words(text)), good, text);
  assert.equal(count(words('As Kd Th 4c')), 25); assert.deepEqual(spreads(words('4h 5h 6h 9s 9d')).map(s => s.length), [3]);
  const deal = (...hands) => () => { const used = hands.flatMap(words); return [...shuffled().filter(c => !used.includes(c)), ...hands.toReversed().flatMap(words)]; }, play = (stake, ...hands) => { const t = new Tonk({ chips: new Purse(), refuse, pace: 0, deck: deal(...hands) }); t.first = hands.length - 1; ['a', 'b', 'c'].slice(0, hands.length).forEach(u => t.sit(u)); t.act('a', { move: 'set', name: 'players', value: hands.length }, T); t.act('a', { move: 'set', name: 'stake', value: stake }, T); for (const u of ['a', 'b', 'c'].slice(0, hands.length)) t.act(u, { move: 'ready' }, T); return t; }, has = t => ['a', 'b', 'c'].map(u => t.chips.of(u).balance + t.chips.of(u).held);
  const low = 'As 2d 3h 4c 5s', high = 'Kd Qh 9c 8s 7d', mid = 'Ac 2h 4d 5d 6d';
  let t = play(50, low, high, mid); assert.equal(t.turn, 0); t.act('a', { move: 'knock' }, T); assert.deepEqual(t.last.winners, [0]); assert.deepEqual(has(t), [1100, 950, 950]);
  t = play(50, mid, low, high); t.act('a', { move: 'knock' }, T); assert.equal(t.last.how, 'caught'); assert.deepEqual(has(t), [900, 1150, 950]);
  t = play(10, 'Kd Qh Jc Ts 9d', low, mid); assert.equal(t.last.how, 'dealt'); assert.deepEqual(has(t), [1040, 980, 980]); assert.equal(t.phase, 'waiting');
  t = play(10, '4h 5h 6h 9s 9d', high, mid); wrong(409, () => t.act('a', { move: 'discard', card: '9s' }, T)); t.pile = ['9h']; t.act('a', { move: 'draw', from: 'pile' }, T); wrong(409, () => t.act('a', { move: 'knock' }, T)); wrong(400, () => t.act('a', { move: 'spread', cards: ['4h', '5h', '9h'] }, T)); t.act('a', { move: 'spread', cards: ['6h', '4h', '5h'] }, T); t.act('a', { move: 'spread', cards: ['9h', '9s', '9d'] }, T); assert.equal(t.last.how, 'tonk'); assert.deepEqual(has(t), [1040, 980, 980]);
});
test('whole games between a person and computer players end, with every card where it should be', () => {
  for (const [Game, settings] of [[Spades, [{ target: 100 }, { rules: 'standard' }, { rules: 'diamonds', target: 500 }, { players: 3 }, { players: 3, rules: 'standard' }, { players: 2 }]], [Dominoes, [{}, { rules: 'fives', players: 2 }, { rules: 'block', partners: true }, { players: 3, rules: 'block' }]], [Mixdown, [{}, { players: 2, target: 200 }, { players: 6, stack: false }]], [Tonk, [{}, { players: 2 }, { players: 4 }]]])
    for (const options of settings) for (let i = 0; i < 25; ++i) {
      const t = table(Game, ['a', 'b'], { ...options, stake: 10 });
      const whole = () => { if (!t.running) return; if (Game === Dominoes) assert.equal(new Set([...t.pile, ...t.seats.flatMap(s => s.tiles), ...t.line.map(l => `${Math.max(l.a, l.b)}${Math.min(l.a, l.b)}`)]).size, 28); if (Game === Mixdown) assert.equal(t.deck.length + t.pile.length + t.seats.reduce((n, s) => n + s.cards.length, 0), 104); if (Game === Tonk) assert.equal(new Set([...t.deck, ...t.pile, ...t.down.flatMap(d => d.cards), ...t.seats.flatMap(s => s.cards)]).size, 52); if (Game === Spades && !t.then) assert.equal(new Set(t.seats.map(s => s.cards.length)).size <= 2, true); };
      run(t, () => { whole(); return !t.running; }); assert.ok(t.last.winners.length); assert.equal(t.chips.games.length, 2); assert.equal(t.chips.of('a').held + t.chips.of('b').held, 0);
      if (options.players === 2) assert.equal(t.chips.of('a').balance + t.chips.of('b').balance, 2000, 'nothing made or lost between two people');
    }
});
test('nobody is shown anyone else’s cards, and refusals are never crashes', () => {
  for (const Game of [Spades, Dominoes, Mixdown, Tonk]) {
    const t = table(Game, ['a', 'b']), own = s => s.cards ?? s.tiles;
    for (const who of ['a', 'b', 'watcher']) { const v = t.view(who); if (t.running) assert.deepEqual(v.cards ?? v.tiles ?? null, who === 'watcher' ? null : own(t.seats[at(t, who)])); const { cards, tiles, last, ...rest } = v; for (const s of rest.seats) assert.ok(!s.cards && !s.tiles); }
    for (const m of [{}, { move: 'card' }, { move: 'card', card: {} }, { move: 'tile', tile: null }, { move: 'spread', cards: [{}, [], null] }, { move: 'spread', cards: 'As' }, { move: 'hit', on: '__proto__', card: 1 }, { move: 'draw', from: {} }, { move: 'bid', bid: '3' }, { move: 'set', name: '__proto__', value: 1 }, { move: 'swap', seat: 'length' }, { move: 'discard', card: ['As'] }, { move: 'constructor' }]) for (const who of ['a', 'b']) { try { t.act(who, m, T); } catch (error) { assert.ok(error.status, `${Game.game} ${JSON.stringify(m)}: ${error.stack}`); } }
  }
});
test('settings, seats and being ready', () => {
  const chips = new Purse(), t = new Spades({ chips, refuse, pace: 0 }); t.sit('a'); t.sit('b'); t.act('b', { move: 'swap', seat: 2 }, T); assert.equal(at(t, 'b'), 2, 'partners'); wrong(409, () => t.act('b', { move: 'swap', seat: 0 }, T)); t.act('a', { move: 'ready' }, T); t.act('b', { move: 'set', name: 'stake', value: 100 }, T); assert.ok(!t.seats[0].ready, 'asked again when the stake changes');
  chips.of('b').balance = 40; t.act('a', { move: 'ready' }, T); wrong(409, () => t.act('b', { move: 'ready' }, T)); assert.equal(chips.of('a').held, 0); t.tick(T + 61000); assert.equal(at(t, 'b'), -1); assert.ok(t.running); assert.equal(chips.of('a').held, 100);
  wrong(409, () => t.sit('c')); assert.ok(!t.hasRoom); t.leave('a'); assert.deepEqual([chips.of('a').balance, chips.of('a').held], [900, 0]); assert.ok(t.seats.every(s => s.bot));
  const d = new Dominoes({ chips, refuse, pace: 0 }); for (const u of ['a', 'b', 'c']) d.sit(u); wrong(409, () => d.act('a', { move: 'set', name: 'players', value: 2 }, T)); d.act('a', { move: 'set', name: 'players', value: 3 }, T); assert.equal(d.seats.length, 3); assert.ok(!d.hasRoom);
});
test('a friend can take a computer player’s hand in a game for fun, and somebody who’s away gets up', () => {
  const t = table(Mixdown, ['a']), i = t.spare(), { cards } = t.seats[i]; t.sit('b'); assert.equal(t.seats[i].cards, cards); assert.deepEqual(t.view('b').cards, cards);
  let now = T; const u = table(Dominoes, ['a', 'b'], { players: 2, target: 250 }); for (let k = 0; k < 4000 && u.seats.some(s => s && !s.bot); ++k) { now += 46000; u.tick(now); } assert.ok(u.seats.every(s => !s || s.bot), 'after three turns without them');
});
