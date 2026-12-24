// The rules by themselves: whole games, brackets and turns, played without a server or a clock.
import test from 'node:test';
import assert from 'node:assert/strict';
import { Match } from '../server/sports/match.mjs';
import { Bot } from '../server/sports/bots.mjs';
import { Horse } from '../server/sports/horse.mjs';
import { makeBracket, ready, report } from '../server/sports/bracket.mjs';
import { Workout, STATIONS } from '../server/sports/gym.mjs';
import { BADGES, MAX_LEVEL, levelOf, rankOf, greenWindow } from '../server/sports/rules.mjs';

const dice = seed => () => { seed = seed + 0x6D2B79F5 | 0; let t = Math.imul(seed ^ seed >>> 15, 1 | seed); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) / 4294967296; };
const attrs = n => ({ strength: n, stamina: n, speed: n, agility: n, jumping: n });
const steps = (m, n) => { for (let i = 0; i < n; ++i) m.step(); };
const duel = random => { const m = new Match({ target: 11, random, players: [{ id: 'a', team: 0, attrs: attrs(50) }, { id: 'b', team: 1, attrs: attrs(50) }] }); steps(m, 95); return [m, [...m.players.values()].find(p => p.ball), [...m.players.values()].find(p => !p.ball)]; };

for (const [size, court] of [[1, 'half'], [2, 'half'], [3, 'half'], [5, 'half'], [1, 'full'], [2, 'full'], [3, 'full'], [5, 'full']]) test(`whole games of ${size} on ${size} on a ${court} court end with a score that adds up`, () => {
  for (let s = 1; s <= 6; ++s) {
    const random = dice(s * 97 + size), players = Array.from({ length: size * 2 }, (_, i) => ({ id: `p${i}`, team: i % 2, attrs: attrs(55) })), m = new Match({ court, target: court === 'half' ? 11 : 0, seconds: 240, players, random }), bots = players.map(p => new Bot(p.id, 0.6));
    for (let n = 0; m.phase !== 'over'; ++n) {
      assert.ok(n < 40000, 'it ends');
      bots.forEach(b => b.think(m)); m.step();
      const holders = [...m.players.values()].filter(p => p.ball);
      assert.ok(holders.length <= 1 && (m.balls[0].state !== 'held' || holders[0]?.id === m.balls[0].holder));
      for (const p of holders.length ? m.players.values() : []) assert.ok(Math.abs(p.x) <= 14 && Math.abs(p.z) <= 7.5 && p.energy >= 0 && p.energy <= 100);
    }
    const sum = [0, 0]; for (const p of m.players.values()) sum[p.team] += p.line.points;
    assert.deepEqual(sum, m.score); assert.ok(m.score[m.winner] > m.score[1 - m.winner]);
  }
});
test('a perfectly timed open shot goes in, and a bad one mostly doesn’t', () => {
  const tries = off => { let made = 0; for (let s = 0; s < 200; ++s) { const [m, p, o] = duel(dice(s)); o.x = 1; o.z = 7; m.act(p.id, 'shoot'); const { ideal } = p.act, t = m.now; steps(m, Math.max(1, Math.ceil((ideal + off) / 33.4))); m.act(p.id, 'release', { at: t + ideal + off, held: ideal + off }); steps(m, 45); made += m.score[p.team] > 0; } return made; };
  assert.equal(tries(0), 200); assert.ok(tries(-250) < 60);
});
test('a hiccup on the line doesn’t spoil a well timed shot', () => {
  for (const late of [-140, -80, 80, 140]) { const [m, p] = duel(dice(4)); m.act(p.id, 'shoot'); const { ideal } = p.act, t = m.now; steps(m, Math.ceil((ideal + late) / 33.4)); let said = null; m.onShot = e => { said = e; }; const events = m.events?.length ?? 0; m.act(p.id, 'release', { at: t + ideal + late, held: ideal }); const shot = said ?? m.events.slice(events).find(e => e.what === 'shot'); assert.equal(shot.grade, 'green', `${late} ms`); }
});
test('claiming to have let go at the right moment doesn’t help', () => {
  const [m, p] = duel(dice(4)); m.act(p.id, 'shoot'); const { ideal } = p.act; steps(m, 6); m.act(p.id, 'release', { held: ideal });
  assert.equal(m.take().find(e => e.what === 'shot').grade, 'very early');
});
test('a contest, tiredness and training change how wide green is', () => {
  const fresh = { attrs: attrs(50), energy: 100 };
  assert.ok(greenWindow('jump', 5, fresh, 0.8) < greenWindow('jump', 5, fresh)); assert.ok(greenWindow('jump', 5, { ...fresh, energy: 10 }) < greenWindow('jump', 5, fresh)); assert.ok(greenWindow('jump', 5, { attrs: attrs(90), energy: 100 }) > greenWindow('jump', 5, fresh));
});
test('layups and dunks have meters of their own', () => {
  const kind = (sprint, jumping) => { const [m, p, o] = duel(dice(9)); o.x = 1; p.x = 10.2; p.z = 0; p.attrs.jumping = jumping; m.input(p.id, { x: 1, z: 0, sprint }); steps(m, 4); p.x = 10.2; m.act(p.id, 'shoot'); return p.act.shot; };
  assert.equal(kind(true, 80), 'dunk'); assert.equal(kind(true, 25), 'layup'); assert.equal(kind(false, 80), 'layup');
});
test('dribble moves shake defenders, and tricks in a row do it more', () => {
  const shaken = combo => { let n = 0; for (let s = 0; s < 600; ++s) { const [m, p, o] = duel(dice(s)); if (combo) { p.combo = 2; p.lastMove = 'spin'; p.lastMoveAt = m.now; } o.x = p.x + 1; o.z = p.z; m.act(p.id, 'move', { kind: 'crossover', side: 1 }); n += o.stun > 0; } return n; };
  const once = shaken(false), third = shaken(true); assert.ok(once > 40 && third > once * 1.5, `${once} ${third}`);
});
test('passes, lobs, steals, blocks and rebounds all happen, and count', () => {
  const total = {};
  for (let s = 0; s < 8; ++s) { const players = Array.from({ length: 6 }, (_, i) => ({ id: `p${i}`, team: i % 2, attrs: attrs(65) })), m = new Match({ court: 'full', seconds: 300, players, random: dice(s + 500) }), bots = players.map(p => new Bot(p.id, 0.7)); while (m.phase !== 'over') { bots.forEach(b => b.think(m)); m.step(); } for (const p of m.players.values()) for (const [k, v] of Object.entries(p.line)) total[k] = (total[k] ?? 0) + v; }
  for (const k of ['assists', 'rebounds', 'steals', 'blocks', 'oops', 'lobs', 'dunks', 'layups', 'threes', 'shakes', 'stops', 'greens', 'turnovers']) assert.ok(total[k] > 0, k);
});
test('brackets of any size end with one champion, and nobody goes out too soon', () => {
  for (const kind of ['single', 'double']) for (let n = 2; n <= 33; ++n) for (let s = 0; s < 5; ++s) {
    const random = dice(n * 31 + s), ids = Array.from({ length: n }, (_, i) => `e${i}`), b = makeBracket(ids, kind), lost = {}, most = kind === 'single' ? 1 : 2;
    for (let g; (g = ready(b)[0]);) { const w = random() < 0.5 ? g.a : g.b, l = w === g.a ? g.b : g.a; lost[l] = (lost[l] ?? 0) + 1; report(b, g.id, w); }
    assert.ok(b.champion && (lost[b.champion] ?? 0) < most); for (const e of ids) if (e !== b.champion) assert.equal(lost[e], most, `${kind} ${n} ${e}`);
  }
  assert.throws(() => makeBracket(['a']));
  const b = makeBracket(['a', 'b', 'c', 'd']); assert.throws(() => report(b, 'W2.0', 'a')); assert.throws(() => report(b, 'W1.0', 'b'));
});
test('HORSE and PIG: match the shot or take a letter, until one is left', () => {
  for (const [word, count] of [['PIG', 2], ['PIG', 4], ['HORSE', 3]]) for (let s = 0; s < 6; ++s) {
    const random = dice(s + 70), h = new Horse({ word, random, players: Array.from({ length: count }, (_, i) => ({ id: `p${i}`, attrs: attrs(60) })) }), m = h.match, letters = [];
    let from = 0, held = 0, n = 0;
    for (; h.phase !== 'over' && n < 200000; ++n) {
      const p = m.players.get(m.turn);
      if (p?.ball && !p.act && !h.next) { if (h.spot) assert.ok(Math.hypot(p.x - h.spot.x, p.z - h.spot.z) < 0.6, 'on the spot'); if (h.act(p.id, 'shoot')) { from = m.now; held = p.act.ideal + (random() - 0.5) * 160; } }
      if (p?.act?.shot && m.now - from >= held) h.act(p.id, 'release', { at: from + held, held });
      h.step(); for (const e of h.take()) if (e.what === 'letter') letters.push(e.id);
    }
    assert.ok(h.winner, `${word} ${count} ${s}`); assert.equal(letters.length, Object.values(h.letters).reduce((a, b) => a + b, 0)); assert.equal(Object.values(h.letters).filter(l => l === word.length).length, count - 1);
  }
});
test('HORSE goes on when someone leaves, whoever’s turn it is', () => {
  for (const who of ['p0', 'p1', 'p2']) { const h = new Horse({ word: 'PIG', players: ['p0', 'p1', 'p2'].map(id => ({ id, attrs: attrs(50) })) }); for (let i = 0; i < 20; ++i) h.step(); h.leave(who); for (let i = 0; i < 100; ++i) h.step(); assert.ok(h.match.turn !== who && h.phase === 'live'); h.leave(h.match.turn); assert.equal(h.phase, 'over'); }
});
test('workouts: doing it well counts, idling, mashing and machines don’t', () => {
  for (const station of Object.keys(STATIONS)) {
    const go = play => { const w = new Workout({ station, now: 0, random: dice(3) }); play(w); return w.finish(w.ends); }, r = dice(8);
    assert.ok(go(w => w.beats.forEach(b => w.hit(b.key, b.at + (r() - 0.5) * 100))).counts, station);
    assert.ok(!go(() => {}).counts); assert.ok(go(w => w.beats.forEach(b => w.hit(b.key, b.at))).machine); assert.ok(!go(w => { for (let t = 0; t < w.ends; t += 40) w.hit(w.beats[0].key, t); }).counts, `${station} mashed`);
    const early = new Workout({ station, now: 0 }); assert.equal(early.finish(5000), null);
  }
});
test('a hit can’t be moved to a better moment afterwards', () => { const w = new Workout({ station: 'bench', now: 0, random: dice(1) }), [b] = w.beats; assert.equal(w.hit('press', b.at + 120, b.at + 400).off, 120); });
test('at least 100 levels, ranks in order, and badges in every category', () => {
  assert.ok(MAX_LEVEL >= 100); let total = 0; for (let l = 1; l < MAX_LEVEL; ++l) total += levelOf(0).level && 100 + 25 * (l - 1);
  assert.equal(levelOf(total).level, MAX_LEVEL); assert.equal(levelOf(total - 1).level, MAX_LEVEL - 1); assert.equal(levelOf(1e9).level, MAX_LEVEL);
  assert.equal(rankOf(1000, 2).name, 'Unranked'); assert.equal(rankOf(1000, 9).name, 'Single'); assert.equal(rankOf(2500, 9).name, 'Icon');
  for (const c of ['shooting', 'finishing', 'playmaking', 'defense', 'athleticism', 'music production', 'engineering']) assert.ok(BADGES.some(b => b.category === c), c);
});
