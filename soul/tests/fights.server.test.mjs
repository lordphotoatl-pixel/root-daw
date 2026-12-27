// Fights on a real server, with real connections: who's paired with whom, who sees what, and what a page may not decide.
import test from 'node:test';
import assert from 'node:assert/strict';
import { Client, join, ok, soul, wait } from './sports.help.mjs';

/** Somebody in the alley who remembers the last picture of the fight they're shown. */
class Fighter extends Client {
  async open(room = 'alley') { await super.open(room); this.ticks = 0; this.happened = []; this.socket.on('message', data => { const m = JSON.parse(data); if (m.t === 'game' && m.f === 'tick') { this.shown = m; this.ticks++; this.happened.push(...m.e ?? []); } }); return this; }
  fight(what, more = {}) { this.say({ t: 'game', do: 'fight', what, ...more }); }
  heard(f, ms) { return this.next(m => m.t === 'game' && m.what === 'fight' && m.f === f, ms); }
  get me() { return this.shown?.s.p.find(p => p[0] === this.who.id); }
}
const come = async (...names) => { const all = []; for (const n of names) all.push(await new Fighter(await join(n)).open()); return all; }, until = async (what, check, ms = 6000) => { const end = Date.now() + ms; while (!check()) { if (Date.now() > end) throw new Error(`waited for ${what}`); await wait(15); } };
const state = () => soul.sports.fights.state, begun = () => { state().ring.play.wait = 0; }, close = async (...all) => { for (const c of all) c.close(); await wait(60); };

test('the alley is a place everybody can go', async () => { const [a] = await come('alley cat'); assert.ok(a.entered); await close(a); });
test('one asks, the other says yes, and both and whoever stands there see the same fight', async () => {
  const [a, b, c] = await come('ann', 'ben', 'cat'); a.fight('call', { to: b.who.id }); await b.next(m => m.f === 'news' && m.calls.some(k => k.id === a.who.id)); assert.equal(state().ring, null); b.fight('answer', { from: a.who.id, yes: true });
  const [x, y, z] = await Promise.all([a, b, c].map(k => k.heard('start'))); assert.equal(x.fight.id, y.fight.id); assert.equal(z.fight.id, x.fight.id); assert.deepEqual([x, y, z].map(m => m.fight.watching), [false, false, true]);
  begun(); await until('it to start', () => a.shown?.s.phase === 'live'); const { play } = state().ring; play.of(a.who.id).x = -0.45; play.of(b.who.id).x = 0.45; a.fight('act', { act: 'punch' }); await until('the punch', () => b.me[4] < 100 && c.shown.s.p.some(p => p[4] < 100)); assert.ok(b.happened.some(e => e.what === 'hit' && e.by === a.who.id)); assert.equal(a.shown.s.p.find(p => p[0] === b.who.id)[4], b.me[4]); assert.ok(a.ticks > c.ticks, 'fighters hear more often');
  c.fight('act', { act: 'punch' }); c.fight('input', { x: 1, z: 0 }); c.fight('quit'); await wait(80); assert.ok(state().ring, 'somebody watching can’t touch it');
  a.fight('quit'); const [o1, o2] = await Promise.all([a.heard('over'), b.heard('over')]); assert.equal(o1.winner, b.who.id); assert.equal(o2.how, 'left'); assert.equal(o2.lines[a.who.id].landed, 1); await close(a, b, c);
});
test('saying no is no', async () => { const [a, b] = await come('dot', 'eli'); a.fight('call', { to: b.who.id }); await b.next(m => m.f === 'news' && m.calls.length); b.fight('answer', { from: a.who.id, yes: false }); await a.heard('no'); assert.equal(state().ring, null); assert.equal(state().calls.size, 0); a.fight('answer', { from: b.who.id, yes: true }); await a.next(m => m.t === 'error'); await close(a, b); });
test('the line pairs people in order, and never two who blocked each other', async () => {
  const [a, b, c] = await come('fay', 'gus', 'hal'); await wait(3600); await ok('POST', `/people/${b.who.id}/block`, a.who, {}).catch(() => soul.store.run('INSERT INTO blocks (user, other) VALUES (?, ?)', a.who.id, b.who.id));
  a.fight('line'); b.fight('line'); await wait(300); assert.equal(state().ring, null); a.fight('call', { to: b.who.id }); await a.next(m => m.t === 'error'); c.fight('line'); const s = await a.heard('start'); assert.deepEqual(s.fight.players.map(p => p.id), [a.who.id, c.who.id]); assert.equal(state().line.length, 1); a.fight('line'); await a.next(m => m.t === 'error'); await close(a, b, c); await wait(50); assert.equal(state().line.length, 0);
});
test('sparring is private, needs nobody, and the computer fights back', async () => {
  const [a, b] = await come('ida', 'jon'); a.fight('spar', { level: 'hard' }); const s = await a.heard('start'); assert.equal(s.fight.spar, 'hard'); assert.ok(s.fight.players[1].bot); const g = state().spars.get(a.who.id); g.play.wait = 0; await until('the computer to land one', () => a.me?.[4] < 100, 20000); assert.equal(b.ticks, 0); a.fight('quit'); const o = await a.heard('over'); assert.equal(o.spar, 'hard'); assert.equal(state().spars.size, 0); a.fight('spar', { level: '__proto__' }); assert.equal((await a.heard('start')).fight.spar, 'normal'); await close(a, b); await wait(40); assert.equal(state().spars.size, 0);
});
test('a dropped line has a while to come back, and walking out loses', async () => {
  const [a, b] = await come('kim', 'lou'); await wait(3600); a.fight('line'); b.fight('line'); await b.heard('start'); a.socket.terminate(); await until('the server to notice', () => state().ring.people.get(a.who.id).gone > 0); const again = await new Fighter(a.who).open(); again.fight('hello'); assert.equal((await again.heard('start')).fight.watching, false); assert.equal(state().ring.people.get(a.who.id).gone, 0);
  b.say({ t: 'enter', studio: 'club' }); assert.equal((await again.heard('over')).winner, a.who.id); assert.equal(state().ring, null); await close(again, b);
});
test('nonsense is refused and changes nothing', async () => {
  const [a] = await come('mia'); for (const m of [{ what: 'constructor' }, { what: 'win' }, { what: 7 }, {}]) { a.say({ t: 'game', do: 'fight', ...m }); await a.next(o => o.t === 'error'); } a.fight('call', { to: a.who.id }); await a.next(o => o.t === 'error'); a.fight('call', { to: { x: 1 } }); await a.next(o => o.t === 'error'); a.fight('spar', { level: 'easy' }); await a.heard('start'); const { play } = state().spars.get(a.who.id); play.wait = 0; await until('live', () => a.shown?.s.phase === 'live');
  a.fight('input', { x: 1e9, z: 'up', guard: 1, health: 900 }); a.fight('act', { act: { toString: 1 } }); a.fight('act', { act: 'out' }); await wait(100); const p = play.of(a.who.id); assert.ok(Math.hypot(p.vx, p.vz) < 2.2); assert.equal(p.input.guard, false); assert.ok(p.health <= 100); await close(a);
});
test('somebody outside the alley can’t join in, and the court still works', async () => { const c = await new Fighter(await join('nora')).open('club'); c.fight('line'); await c.next(m => m.t === 'error'); c.fight('spar', {}); await c.next(m => m.t === 'error'); c.close(); const d = await new Client(await join('oli')).open('court'); d.game('shootaround'); await d.news('start'); d.close(); });
test('nothing runs when nobody fights', async () => { await wait(200); const s = state(); assert.equal(s.ring, null); assert.equal(s.spars.size + s.calls.size + s.line.length, 0); });
const known = c => c.heard('known'), points = c => soul.store.all('SELECT style, points FROM fight_styles WHERE user = ? AND points > 0', c.who.id).map(r => ({ ...r }));
test('three styles at most are kept, and they’re there the next time', async () => {
  const [a] = await come('pia'); a.fight('pick', { styles: ['boxing', 'wrestling', 'street', 'kickboxing'] }); await a.next(m => m.f === 'known' && m.picked.length === 3); await close(a); const again = await new Fighter(a.who).open('dojo'); again.fight('hello'); assert.deepEqual((await known(again)).picked, ['boxing', 'wrestling', 'street']);
  for (const styles of ['boxing', null, [{}], ['__proto__']]) again.fight('pick', { styles }); await wait(80); assert.deepEqual(soul.store.all('SELECT style FROM fight_styles WHERE user = ? AND slot IS NOT NULL ORDER BY slot', a.who.id).map(r => r.style), ['boxing', 'wrestling', 'street']); await close(again);
});
test('what lands is learned, in the style it was thrown in, and the page can’t say so itself', async () => {
  const [a] = await come('quin'); a.fight('pick', { styles: ['boxing', 'street'] }); a.fight('spar', { level: 'normal', taught: { boxing: { jab: 99 } } }); const s = await a.heard('start'); assert.deepEqual(s.fight.players[0].styles, ['boxing', 'street']); assert.deepEqual(s.fight.players[0].open, { boxing: [], street: [] });
  const { play } = state().spars.get(a.who.id), me = play.of(a.who.id); me.taught = { boxing: { jab: 4 }, street: { front: 2 } }; a.fight('quit'); const o = await a.heard('over'); assert.equal(o.learned.boxing.more, 8); assert.equal(o.learned.street.more, 4); assert.deepEqual(points(a), [{ style: 'boxing', points: 8 }, { style: 'street', points: 4 }]); await close(a);
});
test('a style is changed in the middle of a fight, and only to one they brought', async () => {
  const [a] = await come('rae'); a.fight('pick', { styles: ['boxing', 'wrestling'] }); a.fight('spar', { level: 'dummy' }); await a.heard('start'); state().spars.get(a.who.id).play.wait = 0; await until('live', () => a.shown?.s.phase === 'live'); assert.equal(a.me[14], 'boxing'); a.fight('act', { act: 'switch', style: 'street' }); await until('the change', () => a.me[14] === 'wrestling'); await wait(700); a.fight('act', { act: 'switch' }); await until('back again', () => a.me[14] === 'boxing'); await close(a);
});
test('practice never ends by itself, and teaches the basics and no more', async () => {
  const [a] = await come('sol'); a.fight('spar', { level: 'dummy' }); const s = await a.heard('start'); assert.equal(s.fight.practice, true); const g = state().spars.get(a.who.id); g.play.wait = 0; await until('live', () => a.shown?.s.phase === 'live'); g.play.p[1].health = 5; await until('it to stand again', () => g.play.p[1].health === 100); assert.equal(g.play.clock, 60);
  soul.store.run("INSERT INTO fight_styles (user, style, points) VALUES (?, 'street', 108) ON CONFLICT DO UPDATE SET points = 108", a.who.id); g.play.of(a.who.id).taught = { street: { jab: 8, front: 8 } }; a.fight('quit'); assert.equal((await a.heard('over')).learned.street.points, 110); await close(a);
});
test('a run goes on until somebody loses, in the training room and unseen by the alley', async () => {
  const a = await new Fighter(await join('tess')).open('dojo'), [b] = await come('uma'); a.fight('line'); await a.next(m => m.t === 'error'); a.fight('run'); const one = await a.heard('start'); assert.deepEqual(one.fight.run, { beaten: 0 }); let g = state().spars.get(a.who.id); g.play.of(a.who.id).health = 30; g.play.finish(g.play.of(a.who.id));
  const won = await a.heard('won'); assert.equal(won.beaten, 1); const two = await a.heard('start'); assert.notEqual(two.fight.id, one.fight.id); g = state().spars.get(a.who.id); assert.equal(g.play.of(a.who.id).health, 75); g.play.finish(g.play.p[1]); const o = await a.heard('over'); assert.equal(o.run.beaten, 1); assert.equal(b.ticks, 0); assert.equal(state().spars.size, 0); await close(a, b);
});
