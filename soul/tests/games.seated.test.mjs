// What lies on a 3D table, over whole games on the server: never a card its player may not see, and always every card that should be there.
import test from 'node:test';
import assert from 'node:assert/strict';
import { Spades } from '../server/games/spades.mjs';
import { Dominoes } from '../server/games/dominoes.mjs';
import { Mixdown } from '../server/games/mixdown.mjs';
import { Tonk } from '../server/games/tonk.mjs';
import { Poker } from '../server/games/poker.mjs';
import { Blackjack } from '../server/games/blackjack.mjs';
import { setting, pieces, TOP } from '../client/world/tablelay.js';

const refuse = (status, message) => { throw Object.assign(new Error(message), { status }); }, FACES = ['card', 'strip', 'bone'], T = 1e12;
const chips = () => { const all = new Map(), of = u => { if (!all.has(u)) all.set(u, { balance: 5000, held: 0 }); return all.get(u); }; return { of, hold: (u, n) => { const p = of(u); if (p.balance < n) return false; p.balance -= n; p.held += n; return true; }, settle: (_, list) => { for (const { user, held, now = 0, back = 0 } of list) { const p = of(user); p.held += now - held; p.balance += back; } }, played() {} }; };
const tile = t => t && `${Math.max(...[...t].map(Number))}${Math.min(...[...t].map(Number))}`;
/** One look at the table through somebody's eyes, with what's really in everybody's hands to compare. */
class Eyes {
  constructor(game, id) { this.game = game; this.id = id; this.memory = {}; this.seen = 0; }
  look(table, secret) {
    const v = JSON.parse(JSON.stringify(table.view(this.id))), { ring, you } = setting(this.game, v, this.id), lay = pieces(this.game, v, ring, this.memory, []), keys = new Set(), where = `${this.game}, ${this.id}`;
    for (const p of lay.pieces) {
      assert.ok(!keys.has(p.key), `${where}: two pieces called ${p.key}`); keys.add(p.key);
      assert.ok([p.p.x, p.p.y, p.p.z, ...(p.q ? [p.q.x, p.q.y, p.q.z, p.q.w] : [])].every(Number.isFinite), `${where}: ${p.key} is nowhere`); assert.ok(Math.hypot(p.p.x, p.p.z) < 1.3 && p.p.y > TOP - 0.02 && p.p.y < TOP + 0.45, `${where}: ${p.key} isn’t on the table: ${p.p.toArray()}`);
      if (FACES.includes(p.kind) && p.face) ++this.seen;
    }
    const shown = lay.pieces.filter(p => FACES.includes(p.kind) && p.face), text = JSON.stringify(lay.pieces.map(p => [p.key, p.face, p.tap]));
    for (const [seat, held] of secret(table).entries()) if (seat !== you) {
      assert.ok(!shown.some(p => p.grp === `hand${seat}`), `${where}: sees into hand ${seat}`);
      for (const c of held) assert.ok(!text.includes(`"${c}"`) && !text.includes(`:${c}"`) && !text.includes(`:${c}#`), `${where}: ${c} from hand ${seat} shows`);
    }
    return { lay, v, you };
  }
}
const company = (game, Game, people, options, hands, own) => {
  const t = new Game({ chips: chips(), refuse, pace: 0 }); t.sit(people[0]); for (const [name, value] of Object.entries(options)) t.act(people[0], { move: 'set', name, value }, T); for (const p of people.slice(1)) t.sit(p);
  const eyes = [...people, 'watching'].map(id => new Eyes(game, id)); let now = T, looks = 0; const look = () => { for (const e of eyes) { const { lay, you } = e.look(t, hands); if (t.running && you >= 0) { const mine = lay.pieces.filter(p => p.grp === `hand${you}`).map(p => p.face).sort(); assert.deepEqual(mine, [...own(t.seats[you])].sort(), `${game}: ${e.id}’s own hand`); } } ++looks; };
  look(); for (const p of people) t.act(p, { move: 'ready' }, T); look();
  for (let i = 0; i < 1500 && t.running; ++i) { now += 60000; const s = t.turn === null || t.then ? null : t.seats[t.turn]; if (s && !s.bot) t.auto(s, now); else t.tick(now); look(); }
  assert.ok(looks > 20, `${game}: ${looks} looks`); assert.ok(eyes[0].seen > 0);
};
const nothing = t => t.seats.map(() => []);

test('spades in 3D: nobody sees another hand, for two, three and four', () => { for (const players of [2, 3, 4]) company('spades', Spades, ['a', 'b'], { players, target: 100, stake: 10 }, t => t.running ? t.seats.map(s => s.cards) : nothing(t), s => s.cards); });
test('dominoes in 3D: nobody sees another hand', () => { for (const players of [2, 4]) company('dominoes', Dominoes, ['a', 'b'], { players, target: 50 }, t => t.running ? t.seats.map(s => (s.tiles ?? s.cards).map(tile)) : nothing(t), s => (s.tiles ?? s.cards).map(tile)); });
// Mixdown has two of most cards, so one like it can be on the pile while somebody holds the other: there only the hands are compared.
test('Mixdown in 3D: nobody sees another hand', () => company('mixdown', Mixdown, ['a', 'b'], {}, nothing, s => s.cards));
test('Tonk in 3D: nobody sees another hand', () => { for (let i = 0; i < 6; ++i) company_(i); });
const company_ = () => { const t = new Tonk({ chips: chips(), refuse, pace: 0 }); t.sit('a'); t.sit('b'); const eyes = ['a', 'b', 'watching'].map(id => new Eyes('tonk', id)); let now = T; for (const p of ['a', 'b']) t.act(p, { move: 'ready' }, T); for (let i = 0; i < 400 && t.running; ++i) { for (const e of eyes) e.look(t, x => x.seats.map(s => s.cards)); now += 60000; const s = t.turn === null || t.then ? null : t.seats[t.turn]; if (s && !s.bot) t.auto(s, now); else t.tick(now); } };
const turned = x => x.seats.map(q => q?.cards && !(x.open && !q.folded) ? q.cards : []);
test('poker in 3D: cards show only when they’re turned over', () => {
  const t = new Poker({ chips: chips(), refuse }), eyes = ['a', 'b', 'watching'].map(id => new Eyes('poker', id)); t.sit('a', 'a'); t.sit('b', 'b'); for (let i = 0; i < 3; ++i) t.act('a', { move: 'bot' }, T); for (const p of ['a', 'b']) if (!t.seat(p).stack) t.act(p, { move: 'buy', amount: 1000 }, T);
  let now = T, shows = 0, hidden = 0; for (let i = 0; i < 600; ++i) { now += 1500; const s = t.turn === null || t.turn === undefined ? null : t.seats[t.turn]; if (s && !s.bot) { const may = t.may(s); t.move(s, may.check ? 'check' : 'call', 0, now); } else t.tick(now); for (const e of eyes) e.look(t, turned); if (t.phase === 'show' && t.open) ++shows; else if (t.running) ++hidden; }
  assert.ok(shows > 3 && hidden > 50, `${shows} shown, ${hidden} hidden`);
});
// Somebody all in ends the betting, and the hands still in it are turned over before the last cards come. Until then nobody sees any, and a folded hand is never seen.
test('poker in 3D: all in turns the hands over early, on the table, and not a moment sooner', () => {
  let early = 0, folded = 0; for (let n = 0; n < 60; ++n) {
    const t = new Poker({ chips: chips(), refuse }), eyes = ['a', 'b', 'c', 'watching'].map(id => new Eyes('poker', id)); for (const p of ['a', 'b', 'c']) t.sit(p, p); for (const p of ['a', 'b', 'c']) if (!t.seat(p).stack) t.act(p, { move: 'buy', amount: 1000 }, T); let now = T, acted = 0;
    for (let i = 0; i < 60; ++i) { now += 1500; const s = t.turn === null || t.turn === undefined ? null : t.seats[t.turn]; if (s) { const may = t.may(s); ++acted; if (acted === 1 && n % 2) t.move(s, 'fold', 0, now); else if (may.raise) t.move(s, 'raise', may.raise.most, now); else t.move(s, may.check ? 'check' : 'call', 0, now); assert.ok(!t.open || t.seats.filter(q => q?.cards && !q.folded).every(q => !t.may(q)), 'nobody can still bet once hands are open'); } else t.tick(now);
      for (const e of eyes) { const { lay } = e.look(t, turned); for (const [k, q] of t.seats.entries()) if (t.open && q?.cards && !q.folded) { const up = lay.pieces.filter(p => p.grp === `show${k}`); assert.equal(up.length, 2, `hand ${k} lies open`); assert.deepEqual(up.map(p => p.face).sort(), [...q.cards].sort()); } }
      if (t.open && t.phase !== 'show') { ++early; if (t.seats.some(q => q?.folded)) ++folded; } if (t.phase === 'show') break; }
  }
  assert.ok(early > 20 && folded > 5, `${early} early, ${folded} with somebody folded`);
});
test('blackjack in 3D: the dealer’s second card is face down until the end', () => {
  const t = new Blackjack({ chips: chips(), refuse }), eyes = ['a', 'b', 'watching'].map(id => new Eyes('blackjack', id)); t.sit('a'); t.sit('b'); let now = T, down = 0;
  for (let r = 0; r < 40; ++r) { for (const p of ['a', 'b']) t.act(p, { move: 'bet', amount: 10 }, now); while (t.phase === 'playing') { for (const e of eyes) { const { lay } = e.look(t, nothing), d = lay.pieces.filter(p => p.grp === 'dealer'); assert.equal(d[0].face, t.dealer[0]); assert.ok(d.slice(1).every(p => p.face === null)); ++down; } t.act(t.seats[t.turn.seat].id, { move: 'stand' }, now); } for (const e of eyes) assert.ok(e.look(t, nothing).lay.pieces.filter(p => p.grp === 'dealer').every(p => p.face)); now += 60000; t.tick(now); }
  assert.ok(down > 50);
});
