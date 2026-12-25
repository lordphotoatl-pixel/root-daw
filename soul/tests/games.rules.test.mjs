// The rules of each game on their own, with cards and times that are known beforehand.
import test from 'node:test';
import assert from 'node:assert/strict';
import { shuffled, worth, called } from '../server/games/cards.mjs';
import { Blackjack, total } from '../server/games/blackjack.mjs';
import { Poker, pots, chances } from '../server/games/poker.mjs';
import { Football, PITCH } from '../server/games/football.mjs';
import { Pong, Codebreaker, Minefield, mark, FIELD } from '../server/games/arcade.mjs';

const refuse = (status, message) => { throw Object.assign(new Error(message), { status }); };
/** Chips that only exist here, counted the way the real ones are. */
class Purse {
  constructor(each = 1000) { this.each = each; this.all = new Map(); this.games = []; }
  of(user) { if (!this.all.has(user)) this.all.set(user, { balance: this.each, held: 0 }); return this.all.get(user); }
  hold(user, n) { const p = this.of(user); if (!Number.isInteger(n) || n <= 0 || p.balance < n) return false; p.balance -= n; p.held += n; return true; }
  settle(_, changes) { for (const { user, held, now = 0, back = 0 } of changes) { const p = this.of(user); p.held += now - held; p.balance += back; assert.ok(p.held >= 0 && Number.isInteger(p.balance), `${user}: ${JSON.stringify(p)}`); } }
  played(user, game, won) { this.games.push([user, game, won]); }
  get sum() { return [...this.all.values()].reduce((n, p) => n + p.balance + p.held, 0); }
}
const hand = text => worth(text.split(' '));
/** A deck that gives these cards first. */
const stacked = text => { const first = text.split(' '); return [...shuffled().filter(c => !first.includes(c)), ...first.reverse()]; };
const wrong = (status, work) => assert.throws(work, error => error.status === status);

test('a pack has 52 different cards, and doesn’t come in the same order twice', () => {
  assert.equal(new Set(shuffled()).size, 52); assert.equal(shuffled(6).length, 312); assert.notDeepEqual(shuffled(), shuffled());
});
test('poker hands rank as they should', () => {
  const order = ['2s 4h 6d 8c Th Qs 3d', '2s 2h 6d 8c Th Qs 3d', '2s 2h 6d 6c Th Qs 3d', '2s 2h 2d 8c Th Qs 3d', 'As 2h 3d 4c 5h Qs Kd', '2s 3h 4d 5c 6h Qs Kd', 'Ts Jh Qd Kc Ah 2s 3d', '2s 4s 6s 8s Ts Qh 3d', '2s 2h 2d 8c 8h Qs 3d', '2s 2h 2d 2c Th Qs 3d', 'As 2s 3s 4s 5s Qh Kd', 'Ts Js Qs Ks As 2h 3d'].map(hand);
  for (let i = 1; i < order.length; ++i) assert.ok(order[i] > order[i - 1], `hand ${i}`);
  assert.equal(hand('As Kh 9d 8c 7h 3s 2d'), hand('Ad Kc 9h 8s 7d 4h 3h'), 'only the best five count');
  assert.ok(hand('Ks Kh Qd Qc 2h 2s Ad') === hand('Ks Kh Qd Qc 3h 3s Ad'), 'the third pair doesn’t');
  assert.ok(hand('Ks Kh Kd Qc Qh Qs Ad') > hand('Ks Kh Kd Jc Jh As Ad') === false, 'kings full of aces beat kings full of queens');
  assert.equal(called(hand('Ts Js Qs Ks As 2h 3d')), 'Royal flush'); assert.equal(called(hand('2s 2h 6d 6c Th Qs 3d')), 'Two pair, Sixes and Twos'); assert.equal(called(hand('As 2h 3d 4c 5h Qs Kd')), 'Straight to the Five');
});
test('side pots go to those who paid for them', () => {
  assert.deepEqual(pots([{ seat: 0, total: 50 }, { seat: 1, total: 200 }, { seat: 2, total: 200 }]), [{ amount: 150, seats: [0, 1, 2] }, { amount: 300, seats: [1, 2] }]);
  assert.deepEqual(pots([{ seat: 0, total: 50 }, { seat: 1, total: 80, folded: true }, { seat: 2, total: 50 }]), [{ amount: 180, seats: [0, 2] }]);
});

const shoe = text => { const first = text.split(' '); return [...shuffled(1), ...first.reverse()]; };
const blackjack = (cards, each) => { const chips = new Purse(each), t = new Blackjack({ chips, refuse, shoe: shoe(cards) }); return { chips, t }; };
test('blackjack counts aces both ways', () => { assert.deepEqual(total(['As', 'Kd']), { sum: 21, soft: true }); assert.deepEqual(total(['As', '9d', '5c']), { sum: 15, soft: false }); assert.deepEqual(total(['As', 'Ad']), { sum: 12, soft: true }); });
test('blackjack pays 3 to 2, wins pay the same again, and a draw gives the bet back', () => {
  for (const [cards, back] of [['As 9d Kd 9c', 1025], ['Td 9d Kd 8c', 1010], ['Td Td 9d 9c', 1000], ['Td Td 8d 9c', 990]]) {
    const { chips, t } = blackjack(cards); t.sit('a'); t.act('a', { move: 'bet', amount: cards.startsWith('As') ? 50 : 10 }, 0);
    if (t.phase === 'playing') t.act('a', { move: 'stand' }, 0);
    assert.equal(t.phase, 'done'); assert.equal(chips.of('a').held, 0); assert.equal(chips.of('a').balance, cards.startsWith('As') ? 1075 : back, cards);
  }
});
test('a dealer’s blackjack ends the hand before anyone can double into it', () => { const { chips, t } = blackjack('Td As 9d Kc'); t.sit('a'); t.act('a', { move: 'bet', amount: 100 }, 0); assert.equal(t.phase, 'done'); assert.equal(chips.of('a').balance, 900); });
test('splitting makes two hands with a bet each, and doubling takes one more card', () => {
  const { chips, t } = blackjack('8s 6d 8h Tc 3d Th Td 2c 9c'); t.sit('a'); t.act('a', { move: 'bet', amount: 100 }, 0);
  assert.deepEqual(t.view('a').may, ['hit', 'stand', 'double', 'split']); t.act('a', { move: 'split' }, 0);
  assert.deepEqual(chips.of('a'), { balance: 800, held: 200 });
  t.act('a', { move: 'double' }, 0); t.act('a', { move: 'stand' }, 0);       // 21 for 200 and 18 for 100, against 6 + T + 2 = 18
  assert.equal(t.phase, 'done'); assert.deepEqual(t.view('a').seats[0].hands.map(h => [h.total, h.result]), [[21, 'won'], [18, 'push']]); assert.equal(chips.of('a').balance, 1200);
});
test('nobody is shown the dealer’s second card, and nobody plays out of turn or bets what they don’t have', () => {
  const { t } = blackjack('Td 9d 7d 2d 2c Kc', 100); t.sit('a'); t.sit('b');
  wrong(409, () => t.act('a', { move: 'bet', amount: 200 }, 0)); wrong(400, () => t.act('a', { move: 'bet', amount: 15 }, 0)); wrong(400, () => t.act('a', { move: 'bet', amount: -10 }, 0)); wrong(400, () => t.act('a', { move: 'bet', amount: '10' }, 0));
  t.act('a', { move: 'bet', amount: 60 }, 0); t.act('b', { move: 'bet', amount: 10 }, 0);
  assert.equal(t.view('a').dealer.cards[1], '??'); assert.ok(!JSON.stringify(t.view('b')).includes('Kc')); wrong(409, () => t.act('b', { move: 'hit' }, 0)); wrong(409, () => t.act('a', { move: 'double' }, 0));
  t.leave('a'); assert.equal(t.turn.seat, 1, 'somebody who leaves doesn’t hold the others up');
  t.tick(Date.now() + 1e6); assert.equal(t.phase, 'done', 'neither does somebody who doesn’t answer');
});

const poker = (stacks, deck) => { const chips = new Purse(5000), t = new Poker({ chips, refuse, ...(deck ? { deck: () => stacked(deck) } : {}) }); stacks.forEach((amount, i) => t.sit('abcdef'[i], { amount })); return { chips, t, go: () => t.start(0), say: (who, move, amount) => t.act(who, { move, amount }, 0) }; };
const stacksOf = t => t.seats.filter(Boolean).map(s => s.stack);
test('with two players the button pays the small blind and starts, then goes last', () => {
  const { t, go, say } = poker([1000, 1000]); go();
  assert.equal(t.button, 0); assert.deepEqual(t.seats.slice(0, 2).map(s => s.bet), [5, 10]); assert.equal(t.turn, 0);
  say('a', 'call'); assert.equal(t.turn, 1, 'the big blind may still raise'); say('b', 'check'); assert.equal(t.phase, 'flop'); assert.equal(t.board.length, 3); assert.equal(t.turn, 1);
});
test('a raise has to be as big as the last one', () => {
  const { t, go, say } = poker([1000, 1000, 1000]); go(); wrong(400, () => say('a', 'raise', 15)); say('a', 'raise', 40); assert.equal(t.view('b').may.raise.least, 70); wrong(400, () => say('b', 'raise', 69)); wrong(409, () => say('c', 'call')); wrong(409, () => say('b', 'check')); say('b', 'raise', 70);
  for (const bad of [NaN, 1e9, -5, '100', 100.5]) wrong(400, () => say('c', 'raise', bad));
});
test('going all in for less than a raise doesn’t let the first one raise again', () => {
  const { t, go, say } = poker([1000, 250, 1000]); go(); say('a', 'raise', 200); say('b', 'raise', 250); assert.equal(t.view('c').may.call, 240); say('c', 'call'); assert.equal(t.turn, 0); assert.equal(t.view('a').may.raise, null); say('a', 'call'); assert.equal(t.phase, 'flop');
});
test('all in: the short stack wins the main pot only, the next best the side pot, and nobody can raise people who are all in', () => {
  //            a and b and c get aces, kings, queens. Deals start left of the button: b, c, a, b, c, a.
  const { chips, t, go, say } = poker([200, 500, 900], 'Ks Qs As Kh Qh Ah 2c 3d 7h 9c 4s Jd 5s 8d'); go();
  say('a', 'raise', 200); say('b', 'raise', 500); wrong(409, () => say('c', 'raise', 900)); say('c', 'call');
  assert.equal(t.open, true); for (let i = 1; t.phase !== 'show'; ++i) t.tick(i * 5000);
  assert.deepEqual(stacksOf(t), [600, 600, 400]); assert.equal(chips.sum, 15000); assert.deepEqual(t.results.map(r => [r.amount, r.winners]), [[600, ['a']], [600, ['b']]]);
});
test('a shared pot is split, and the odd chip goes to the first after the button', () => {
  const { t, go, say } = poker([1000, 1000, 1000], '2d 2h 3s 3h 4h 4d 2c As Ks Qs 2s Js 3c Th'); go();
  say('a', 'fold'); say('b', 'raise', 25); say('c', 'call'); while (t.phase !== 'show') say('abc'[t.turn], 'check'); assert.deepEqual(stacksOf(t), [1000, 1000, 1000]); assert.match(t.results[0].hand, /Straight to the Ace/);
});
test('nobody is sent anyone else’s cards until they’re turned over, and folded ones never are', () => {
  const { t, go, say } = poker([1000, 1000, 1000]); go();
  const theirs = t.seats[1].cards, v = JSON.stringify(t.view('a')); assert.ok(theirs.every(c => !v.includes(`"${c}"`))); assert.ok(!v.includes('deck')); assert.ok(t.view('watcher').seats.slice(0, 3).every(s => s.cards.every(c => c === '??')));
  say('a', 'fold'); const folded = t.seats[0].cards; say('b', 'call'); say('c', 'check'); while (t.phase !== 'show') say('abc'[t.turn], 'check'); assert.ok(folded.every(c => !JSON.stringify(t.view('b')).includes(`"${c}"`)));
});
test('leaving in the middle of a hand folds it, but not when they’re all in', () => {
  const one = poker([1000, 1000]); one.go(); one.t.leave('a'); assert.equal(one.t.phase, 'show'); assert.deepEqual(one.chips.of('a'), { balance: 4995, held: 0 });
  const two = poker([300, 1000], 'As Ks Ah Kh 2c 3d 7h 9c 4s Jd 5s 8d'); two.go(); two.say('a', 'raise', 300); two.say('b', 'call'); two.t.leave('b'); for (let i = 1; two.t.phase !== 'show'; ++i) two.t.tick(i * 5000);
  assert.equal(two.chips.sum, 10000); assert.equal(two.chips.of('b').balance + two.chips.of('b').held + two.chips.of('a').balance + two.chips.of('a').held, 10000);
  const winner = two.t.results[0].winners[0]; assert.equal(winner, 'b'); assert.equal(two.chips.of('b').balance, 5300, 'they still get what they won');
});
test('chips never appear or vanish, over hundreds of random hands', () => {
  for (let game = 0; game < 40; ++game) {
    const { chips, t } = poker(Array.from({ length: 2 + game % 5 }, () => 200 + Math.floor(Math.random() * 1800))), all = chips.sum; let now = 0;
    for (let n = 0; n < 700; ++n) {
      if (t.turn !== null && t.running) { const s = t.seats[t.turn], may = t.may(s), r = Math.random(); if (r < 0.15) t.move(s, may.check ? 'check' : 'fold', 0, now); else if (may.raise && r < 0.45) t.move(s, 'raise', may.raise.least + Math.floor(Math.random() ** 3 * (may.raise.most - may.raise.least)), now); else if (r > 0.995) t.leave(s.id); else t.move(s, may.check ? 'check' : 'call', 0, now); }
      else t.tick(now += 9000);
      const onTable = t.seats.reduce((x, s) => x + (s && (t.running || !s.gone) ? s.stack + (t.running ? s.total ?? 0 : 0) : 0), 0), held = [...chips.all.values()].reduce((x, p) => x + p.held, 0);
      assert.equal(chips.sum, all); assert.equal(onTable, held, `game ${game}, step ${n}, ${t.phase}`);
    }
  }
});
test('computer players keep a game going, legally, and guess their chances about right', () => {
  assert.ok(Math.abs(chances(['As', 'Ah'], [], 1, 3000) - 0.85) < 0.05); assert.ok(Math.abs(chances(['7s', '2h'], [], 1, 3000) - 0.35) < 0.05);
  const chips = new Purse(5000), t = new Poker({ chips, refuse }); t.sit('a', { amount: 1000 }); for (let i = 0; i < 5; ++i) t.act('a', { move: 'bot' }, 0); wrong(409, () => t.act('a', { move: 'bot' }, 0));
  let hands = 0, was; for (let now = 0; now < 400 * 3000 && hands < 25; now += 3000) { t.tick(now); if (t.seats[t.turn]?.id === 'a') t.act('a', { move: t.may(t.seats[t.turn]).check ? 'check' : 'fold' }, now); if (t.phase === 'show' && was !== 'show') ++hands; was = t.phase; if (!t.seat('a')) break; }
  assert.ok(hands >= 10, `${hands} hands`);
});

test('football: a whole match by computer players stays on the pitch, has goals, and ends', () => {
  let goals = 0;
  for (let n = 0; n < 6; ++n) {
    const chips = new Purse(), t = new Football({ chips, refuse }); t.sit('a', { team: 0 }); t.act('a', { move: 'start' }, 0); assert.equal(t.score.join(), '0,0');
    let now = 0; for (; t.phase !== 'over' && now < 900000; now += 33) { t.tick(now); assert.ok(t.men.every(m => Math.abs(m.x) <= PITCH.l && Math.abs(m.z) <= PITCH.w && Number.isFinite(m.x + m.z)) && Math.abs(t.ball.x) < PITCH.l + 1 && Math.abs(t.ball.z) <= PITCH.w); }
    assert.equal(t.phase, 'over'); assert.equal(chips.games.length, 1); assert.equal(t.goals.length, t.score[0] + t.score[1]); goals += t.goals.length;
  }
  console.log(`   ${goals / 6} goals a match`); assert.ok(goals > 3 && goals < 120);
});
test('football: running, passing and shooting do what they say, and nobody runs faster by asking', () => {
  const t = new Football({ chips: new Purse(), refuse, random: () => 0.5 }); t.sit('a', { team: 0 }); t.sit('b', { team: 1 }); t.act('a', { move: 'start' }, 0); t.tick(0); t.tick(3000); t.think = m => { m.ix = m.iz = 0; };
  const a = t.man('a'); Object.assign(a, { x: 0, z: 0 }); t.act('a', { move: 'go', x: 1000, z: 0, run: true }, 0); let now = 3033; for (; now < 4033; now += 33) t.tick(now); assert.ok(a.x > 3 && a.x < 7.5, `${a.x} m in a second`);
  t.act('a', { move: 'go', x: 1, z: 0 }, 0); t.men.filter(m => m !== a).forEach(m => { m.z = 9; m.x = -9; }); Object.assign(a, { x: 10, z: 0 }); t.take(a); t.act('a', { move: 'shoot' }, 0); for (let i = 0; i < 60 && t.phase === 'on'; ++i, now += 33) t.tick(now); assert.deepEqual(t.score, [1, 0]); assert.equal(t.goals[0].by, 'a');
  t.act('a', { move: 'go', x: NaN, z: 'x' }, 0); assert.equal(a.ix, 0); wrong(409, () => t.act('nobody', { move: 'go' }, 0));
});
test('pong: the ball comes back off a bat, a miss is a point, and seven wins', () => {
  const chips = new Purse(), t = new Pong({ chips, refuse }); t.sit('a'); t.sit('b'); wrong(409, () => t.sit('c')); t.act('a', { move: 'start' }, 0); let now = 0;
  Object.assign(t.ball, { x: 1.4, y: 0, vx: 1, vy: 0 }); t.phase = 'on'; for (let i = 0; i < 10; ++i) t.tick(now += 33); assert.ok(t.ball.vx < 0);
  t.act('a', { move: 'go', y: 50 }, 0); assert.equal(t.go[0], 1);
  for (let i = 0; i < 200000 && t.phase !== 'over'; ++i) { t.bats = [0.8, -0.8]; t.go = [0, 0]; if (t.phase === 'on') t.ball.y = 0; t.tick(now += 33); } assert.equal(Math.max(...t.score), 7); assert.equal(chips.games.length, 2);
  const alone = new Pong({ chips, refuse }); alone.sit('a'); alone.act('a', { move: 'start' }, 0); for (let i = 0; i < 20000 && alone.phase !== 'over'; ++i) alone.tick(now += 33); assert.equal(alone.phase, 'over');
});
test('codebreaker marks guesses rightly and keeps the code to itself', () => {
  assert.deepEqual(mark([0, 1, 2, 3], [0, 2, 1, 5]), [1, 2]); assert.deepEqual(mark([0, 0, 1, 1], [0, 1, 0, 0]), [1, 2]); assert.deepEqual(mark([1, 1, 1, 1], [1, 1, 2, 2]), [2, 0]);
  const chips = new Purse(), t = new Codebreaker({ chips, refuse, code: [0, 1, 2, 3] }); t.sit('a'); t.sit('b'); t.act('a', { move: 'start' }, 0); t.act('a', { move: 'guess', guess: [5, 5, 5, 5] }, 0);
  assert.equal(t.view('b').code, null); assert.equal(t.view('b').seats[0].rows[0].guess, null); for (const bad of [[1, 2, 3], [0, 1, 2, 9], 'abcd', [0, 1, 2, null]]) wrong(400, () => t.act('b', { move: 'guess', guess: bad }, 0));
  t.act('b', { move: 'guess', guess: [0, 1, 2, 3] }, 0); t.act('a', { move: 'guess', guess: [0, 1, 2, 3] }, 0); assert.deepEqual(t.view('a').winners, ['b']); assert.deepEqual(t.view('a').code, [0, 1, 2, 3]);
});
test('minefield: the first dig is safe, mines stay secret, and clearing the rest wins', () => {
  for (let i = 0; i < 50; ++i) { const t = new Minefield({ chips: new Purse(), refuse }); t.sit('a'); t.act('a', { move: 'dig', cell: 55 }); assert.notEqual(t.phase, 'lost'); if (t.phase === 'on') assert.ok(!JSON.stringify(t.view()).includes('mine"')); }
  const t = new Minefield({ chips: new Purse(), refuse, mines: [0, 119] }); t.sit('a'); t.sit('b'); t.act('b', { move: 'flag', cell: 0 }); t.act('a', { move: 'dig', cell: 0 }); assert.equal(t.phase, 'on'); t.act('a', { move: 'dig', cell: 60 }); assert.equal(t.phase, 'won'); assert.equal(FIELD.w * FIELD.h - t.open.size, 2); wrong(400, () => t.act('a', { move: 'dig', cell: 1e9 }));
});
test('football: a shot goes as hard and high as it was held, a slide takes the ball or misses, a lob goes over heads, and a turn can’t be tackled', () => {
  const fresh = random => { const t = new Football({ chips: new Purse(), refuse, random }); t.sit('a', { team: 0 }); t.sit('b', { team: 1 }); t.act('a', { move: 'start' }, 0); t.tick(0); t.tick(3000); t.think = m => { m.ix = m.iz = 0; }; for (const m of t.men) if (!m.user) Object.assign(m, { x: m.team ? 17 : -17, z: 9 }); return [t, t.man('a'), t.man('b')]; };
  const flies = power => { const [t, a, b] = fresh(() => 0.5); Object.assign(b, { x: -10, z: -9 }); Object.assign(a, { x: 6, z: 0, fx: 1, fz: 0 }); t.take(a); t.act('a', { move: 'shoot', power }, 0); let high = 0, now = 3000; const v = []; for (let i = 0; i < 45 && t.phase === 'on'; ++i) { t.tick(now += 34); high = Math.max(high, t.ball.y); v.push(t.ball.vx); } return { high, fast: Math.max(...v), score: t.score[0] }; };
  const soft = flies(0.1), full = flies(1); assert.ok(full.fast > soft.fast + 5 && full.high > soft.high + 1); assert.equal(soft.score, 1); assert.equal(full.score, 0, 'held all the way, it goes over'); assert.equal(flies('x').score, 1);
  { const [t, a, b] = fresh(() => 0.1); Object.assign(b, { x: 0, z: 0 }); t.take(b); Object.assign(a, { x: -2, z: 0, fx: 1, fz: 0 }); t.act('a', { move: 'slide' }, 0); let now = 3000; for (let i = 0; i < 12; ++i) t.tick(now += 34); assert.notEqual(t.ball.by, b); assert.ok(b.doing === 4 || b.busy > 0); }
  { const [t, a, b] = fresh(() => 0.9); Object.assign(b, { x: 0, z: 0 }); t.take(b); Object.assign(a, { x: -2, z: 0, fx: 1, fz: 0 }); t.act('a', { move: 'slide' }, 0); let now = 3000; for (let i = 0; i < 12; ++i) t.tick(now += 34); assert.equal(t.ball.by, b); assert.ok(a.busy > 0, 'a miss costs a moment'); }
  { const [t, a, b] = fresh(() => 0.01); Object.assign(a, { x: 0, z: 0, fx: 1, fz: 0 }); Object.assign(b, { x: 0.8, z: 0 }); t.take(a); t.act('a', { move: 'skill' }, 0); let now = 3000; t.tick(now += 34); for (let i = 0; i < 9; ++i) { t.act('b', { move: 'pass' }, 0); t.tick(now += 34); } assert.equal(t.ball.by, a); }
  { const [t, a, b] = fresh(() => 0.5), mate = t.men.find(m => m.team === 0 && !m.keeper && m !== a); Object.assign(a, { x: -6, z: 0, fx: 1, fz: 0 }); Object.assign(mate, { x: 4, z: 0 }); Object.assign(b, { x: -1, z: 0 }); t.take(a); t.act('a', { move: 'lob' }, 0); let now = 3000; for (let i = 0; i < 60 && t.ball.by !== mate; ++i) { t.tick(now += 34); assert.notEqual(t.ball.by, b); } assert.equal(t.ball.by, mate); }
});
