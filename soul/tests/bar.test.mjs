// The bartenders' strong drinks and what they do, on a real server: who may order, who is told, how it adds up and how it goes away again.
import test from 'node:test';
import assert from 'node:assert/strict';
import { ok, join, wait, Client } from './sports.help.mjs';
import { BARS, createFeelings, HIGHS, LIMITS, POURS } from '../server/street/bar.mjs';
import { MOVES } from '../server/street/goods.mjs';

/** As a new Soul says hello: one that knows the casino. */
const opened = async (who, room) => { const c = new Client(who), say = c.say.bind(c); c.say = m => say(m.t === 'hello' ? { ...m, rooms: 2 } : m); return c.open(room); };
const street = (c, want) => c.next(m => m.t === 'street' && want(m)), wrong = c => c.next(m => m.t === 'error'), order = (c, what) => c.say({ t: 'street', do: 'order', what }), AT = { casino: [0, -5.6], club: [9, -1.2] };
const go = (c, room, far = 0) => c.say({ t: 'move', x: AT[room][0], y: 0, z: AT[room][1] + far, a: 0, pose: 0, zone: 'main' }), grown = async (name, room = 'casino') => { const who = await join(name); await ok('POST', '/street', who, { answer: 'yes' }); const c = await opened(who, room); go(c, room); await wait(120); return c; }, plain = async (name, room = 'casino') => { const c = await opened(await join(name), room); go(c, room); await wait(120); return c; };
const SECRET = /lager|"red"|bubbly|"rye"|"shot"|"blue"|pour:|glass|craving|drunk|feel|weed|blow|percs|lean/i, silent = c => { for (const m of c.got.filter(m => m.t !== 'room').map(m => JSON.stringify(m))) assert.ok(!SECRET.test(m), `${c.who.name} was told ${m.slice(0, 300)}`); };

test('only people who said they’re grown can order, and nobody else is ever told of it', async () => {
  const kid = await plain('BarKid'), a = await grown('BarAna'), b = await grown('BarBen'); for (const what of Object.keys(POURS)) { order(kid, what); assert.equal((await wrong(kid)).error, 'That isn’t for sale.'); await wait(60); }
  order(a, 'rye'); const feel = (await street(a, m => m.feel?.on.length)).feel; assert.equal(feel.on[0].what, 'rye'); assert.ok(feel.drunk > 1.1); assert.equal((await street(b, m => m.glass)).glass.what, 'rye'); await wait(250); assert.ok(!b.got.some(m => m.feel), 'how somebody feels is told to nobody but them'); silent(kid);
  const late = await plain('BarLateKid'), old = await grown('BarLateBen'); assert.equal((await street(old, m => m.glasses?.[a.who.id])).glasses[a.who.id], 'rye'); await wait(150); silent(late);
  assert.ok(!kid.got.some(m => m.t === 'person' && m.person.id === a.who.id && m.person.hold)); for (const c of [kid, a, b, late, old]) c.close();
});
test('turning the answer off takes the glass and every effect away at once', async () => {
  const a = await grown('OffAna'), b = await grown('OffBen'); order(a, 'shot'); await street(b, m => m.glass?.what === 'shot'); await ok('POST', '/street', a.who, { answer: 'off' }); await street(b, m => m.glass?.who === a.who.id && m.glass.what === null); await ok('POST', '/street', a.who, { answer: 'yes' }); a.got.length = 0; a.close(); await wait(100);
  const again = await opened(a.who, 'casino'); await wait(200); assert.ok(!again.got.some(m => m.t === 'street' && m.feel?.drunk), 'nothing is left of it'); again.close(); b.close();
});
test('only at a bar, only what’s on the card, one glass at a time, and free', async () => {
  const a = await grown('CardAna'), chips = (await ok('GET', '/street', a.who)).chips.balance; for (const what of ['constructor', '__proto__', '', null, 7, 'weed', 'cola']) { order(a, what); assert.match((await wrong(a)).error, /make sense/); } go(a, 'casino', 9); await wait(120); order(a, 'red'); assert.match((await wrong(a)).error, /closer/); a.close();
  const s = await opened(a.who, 'alley'); order(s, 'red'); assert.match((await wrong(s)).error, /closer/); s.close(); const b = await opened(a.who, 'club'); go(b, 'club'); await wait(120); order(b, 'red'); await street(b, m => m.glass?.what === 'red'); order(b, 'lager'); await street(b, m => m.glass?.what === 'lager');
  b.say({ t: 'street', do: 'put' }); await street(b, m => m.glass?.what === null); assert.equal((await ok('GET', '/street', a.who)).chips.balance, chips); assert.ok(Object.keys(BARS).length === 2); b.close();
});
test('after enough of it there’s only water, and water helps', async () => {
  const a = await grown('LastAna'); let feel; for (let i = 0; i < 4; ++i) { order(a, 'shot'); feel = (await street(a, m => m.feel?.on.length && (!feel || m.feel.drunk > feel.drunk))).feel; await wait(2600); } assert.ok(feel.drunk >= LIMITS.last, String(feel.drunk)); assert.ok(feel.craving); order(a, 'shot'); assert.match((await wrong(a)).error, /had enough/); const now = (await street(a, m => m.feel && m.feel.drunk < feel.drunk - 1.5)).feel; assert.equal(now.craving, null, 'water ends a craving');
  await a.next(m => m.t === 'person' && m.person.id === a.who.id && m.person.hold === 'water'); a.close();
});
test('how it adds up: every drink and drug has its own time, cravings come after three and go by themselves', async () => {
  const told = [], real = Date.now; let now = 1e12; Date.now = () => now; try {
    const f = createFeelings({ tell: (u, m) => told.push([u, m]), may: u => u !== 'kid' }); for (const what of Object.keys(HIGHS)) assert.ok(MOVES[what], what); f.had('kid', 'rye'); assert.equal(told.length, 0); f.had('me', 'nonsense'); assert.equal(told.length, 0);
    f.had('me', 'weed', 10); assert.deepEqual(f.shown('me').on[0], { what: 'weed', much: 1, in: 10000, left: 80000 }); f.had('me', 'lager'); assert.equal(f.shown('me').craving, null); f.had('me', 'lager'); const s = f.shown('me'); assert.equal(s.on.find(o => o.what === 'lager').much, 2); assert.equal(s.craving.in, 80000, 'it waits until everything has worn off'); now += 81000; assert.equal(f.shown('me').on.length, 0); assert.equal(f.shown('me').craving.in, 0); assert.ok(f.drunk('me') < 1.6 && f.drunk('me') > 0); now += LIMITS.craves * 1000 + 1; assert.equal(f.shown('me').craving, null); now += 200000; assert.equal(f.drunk('me'), 0);
    for (let i = 0; i < 3; ++i) f.had('me', 'percs'); assert.ok(f.shown('me').craving); f.sober('me', 'coffee'); assert.equal(f.shown('me').craving, null); f.clear('me'); assert.equal(f.shown('me'), undefined);
  } finally { Date.now = real; }
});
