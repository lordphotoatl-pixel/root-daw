// The games on a real server, played by several people's programs at once.
import test, { before, after } from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import path from 'node:path';
import WebSocket from 'ws';
import { createSoul } from '../server/app.mjs';

const folder = mkdtempSync(path.join(tmpdir(), 'soul-games-')), open = new Set();
let soul, port, visitor = 1;
const start = async () => { soul = await createSoul({ folder, trustProxy: true, grace: 400 }); port = await soul.listen(0, '127.0.0.1'); };
before(start);
after(async () => { for (const c of open) c.socket.terminate(); await soul.close(); rmSync(folder, { recursive: true, force: true }); });

const call = async (method, where, token, body) => { const res = await fetch(`http://127.0.0.1:${port}/api${where}`, { method, headers: { 'x-forwarded-for': `10.0.0.${visitor++}`, ...(token ? { authorization: 'Bearer ' + token } : {}) }, body: body && JSON.stringify(body) }); return { status: res.status, body: await res.json() }; };
class Player {
  constructor(name) { this.name = name; this.tables = []; this.errors = []; this.frames = 0; this.table = null; }
  async open() {
    this.token ??= await call('POST', '/signup', null, { name: this.name, password: 'correct horse' }).then(({ body }) => { this.id = body.you.id; this.home = body.home; return body.token; });
    this.socket = new WebSocket(`ws://127.0.0.1:${port}/ws`); open.add(this);
    this.socket.on('message', data => { const m = JSON.parse(data); if (m.t === 'welcome') this.welcome = true; if (m.t === 'room') this.room = m.studio.id; if (m.t === 'error') this.errors.push(m.error); if (m.t !== 'play') return; if (m.chips) this.chips = m.chips; if (m.what === 'tables') this.tables = m.tables; if (m.what === 'table') { this.table = m; this.raw = String(data); } if (m.what === 'closed') this.table = null; if (m.what === 'frame') { ++this.frames; this.frame = m.f; } });
    await new Promise(done => this.socket.on('open', done)); this.socket.send(JSON.stringify({ t: 'hello', token: this.token })); await until(() => this.welcome, 'welcome'); return this;
  }
  say(what, more) { this.socket.send(JSON.stringify({ t: 'play', do: what, ...more })); }
  act(move, more) { this.say('act', { move, ...more }); }
  async enter(room = 'arcade') { this.socket.send(JSON.stringify({ t: 'enter', studio: room })); await until(() => this.room === room, `${this.name} in ${room}`); return this; }
  async refused(words) { await until(() => this.errors.some(e => words.test(e)), `${this.name} refused: ${words}`); this.errors = []; }
}
const until = async (test_, what, ms = 4000) => { const end = Date.now() + ms; while (!test_()) { if (Date.now() > end) throw new Error('waited for ' + what); await new Promise(done => setTimeout(done, 10)); } };
const join = async (...names) => Promise.all(names.map(async n => (await new Player(n).open()).enter()));

test('the arcade is one of Soul’s places, and everyone starts with 1,000 play chips', async () => {
  const [a] = await join('Ana'); const { body } = await call('GET', '/me', a.token); assert.ok(body.places.some(p => p.kind === 'arcade'));
  await until(() => a.chips, 'chips'); assert.equal(a.chips.balance, 1000); a.say('refill'); await a.refused(/once a day/);
  for (const m of [{ do: 'constructor' }, { do: 'sit', game: '__proto__' }, { do: 'sit' }, { do: {} }, { do: 'act', move: 'bet' }]) a.socket.send(JSON.stringify({ t: 'play', ...m })); await until(() => a.errors.length === 5, 'five refusals'); assert.ok(!a.errors.some(e => /went wrong/.test(e)), a.errors.join()); a.errors = [];
});
test('three people play blackjack and their chips are kept', async () => {
  const [a, b, c] = await join('Bo', 'Cy', 'Di'); a.say('sit', { game: 'blackjack' }); await until(() => a.table, 'a table'); b.say('sit', { game: 'blackjack' }); c.say('sit', { game: 'blackjack' }); await until(() => c.table && a.table.view.seats.filter(Boolean).length === 3, 'three seats');
  assert.equal(a.table.id, c.table.id); for (const p of [a, b, c]) p.act('bet', { amount: 100 });
  await until(() => a.table.view.phase !== 'betting', 'cards'); for (let i = 0; i < 40 && a.table.view.phase !== 'done'; ++i) { const p = [a, b, c].find(q => q.table.view.may.length); if (p) { assert.equal(p.table.view.dealer.cards[1], '??'); p.act('stand'); } await new Promise(done => setTimeout(done, 40)); }
  await until(() => [a, b, c].every(p => p.table.view.phase === 'done'), 'the end');
  for (const p of [a, b, c]) { const s = p.table.view.seats.find(q => q?.id === p.id), kept = (await call('GET', '/games', p.token)).body; assert.equal(kept.chips.balance, 1000 + s.change); assert.equal(kept.chips.held, 0); assert.equal(kept.record.blackjack.played, 1); }
});
test('four people play a hand of poker, and no program is sent somebody else’s cards', async () => {
  const all = await join('P1', 'P2', 'P3', 'P4'), [w] = await join('Watcher'); all[0].say('sit', { game: 'poker', amount: 500 }); await until(() => all[0].table, 'table'); for (const p of all.slice(1)) p.say('sit', { game: 'poker', table: all[0].table.id, amount: 500 });
  await until(() => w.tables.some(t => t.game === 'poker'), 'the list'); w.say('watch', { table: all[0].table.id }); await until(() => all.every(p => p.table?.view.phase === 'preflop') && w.table, 'a hand');
  const cards = all.map(p => p.table.view.seats.find(s => s?.id === p.id).cards); assert.ok(cards.flat().every(x => x !== '??')); assert.equal(new Set(cards.flat()).size, 8); all.forEach((p, i) => cards.forEach((theirs, k) => { if (i !== k) for (const card of theirs) assert.ok(!p.raw.includes(`"${card}"`)); })); for (const card of cards.flat()) assert.ok(!w.raw.includes(`"${card}"`));
  w.act('fold'); await w.refused(/Sit down/); all[0].say('sit', { game: 'blackjack', table: all[0].table.id }); await all[0].refused(/gone/);
  for (let i = 0; i < 200 && all[0].table.view.phase !== 'show'; ++i) { const p = all.find(q => q.table.view.may); if (p) { const v = p.table.view, s = `${v.phase} ${v.turn} ${v.price}`; p.act(v.may.check ? 'check' : 'call'); await until(() => { const n = p.table.view; return `${n.phase} ${n.turn} ${n.price}` !== s; }, 'the move'); } else await new Promise(done => setTimeout(done, 10)); }
  await until(() => all.every(p => p.table.view.phase === 'show'), 'the end'); assert.equal(all[0].table.view.seats.reduce((n, s) => n + (s?.stack ?? 0), 0), 2000);
  for (const p of all) p.say('stand'); await until(() => all.every(p => !p.table), 'up'); let sum = 0; for (const p of all) { const { chips } = (await call('GET', '/games', p.token)).body; assert.equal(chips.held, 0); sum += chips.balance; } assert.equal(sum, 4000);
});
test('two people play football against each other, and everybody sees the same match', async () => {
  const [a, b, w] = await join('Kit', 'Lou', 'Max'); a.say('sit', { game: 'football', team: 0 }); await until(() => a.table, 'pitch'); b.say('sit', { game: 'football', team: 1 }); await until(() => b.table, 'pitch'); w.say('watch', { table: a.table.id }); await until(() => w.table, 'watching');
  assert.equal(a.table.id, b.table.id); a.act('start'); await until(() => a.table.view.phase === 'on', 'kick-off', 6000); const you = a.table.view.you, before = a.frame.m[you][0]; a.act('go', { x: -1, z: 0, run: true }); await new Promise(done => setTimeout(done, 700));
  assert.ok(a.frame.m[you][0] < before - 1.5, 'they ran'); assert.ok(a.frames > 15 && w.frames > 15); assert.equal(a.table.view.men[b.table.view.you].team, 1);
});
test('a broken connection keeps the seat for a while, and leaving gives it up', async () => {
  const [a, b] = await join('Ned', 'Ola'); a.say('sit', { game: 'poker', amount: 300, fresh: true }); await until(() => a.table, 'table'); const { id } = a.table; a.socket.terminate(); a.table = a.room = null; a.welcome = false; await a.open(); await a.enter(); await until(() => a.table?.id === id && a.table.seated, 'the same seat');
  a.table = null; a.socket.terminate(); await until(() => !soul.games.tables.has(id), 'giving it up', 2000); assert.equal((await call('GET', '/games', a.token)).body.chips.balance, 1000);
  b.say('sit', { game: 'mines' }); await until(() => b.table, 'field'); await b.enter('club'); assert.equal((await call('GET', '/me', b.token)).status, 200); await until(() => ![...soul.games.tables.values()].some(t => t.game === 'mines'), 'nobody left');
});
test('friends can play in their own studio, and others can’t reach that table', async () => {
  const a = await new Player('Pia').open(), [b] = await join('Quin'); await a.enter(a.home); a.say('sit', { game: 'code' }); await until(() => a.table, 'table'); b.say('watch', { table: a.table.id }); await b.refused(/gone/); b.say('sit', { game: 'code', table: a.table.id }); await b.refused(/gone/); assert.ok(!b.tables.some(t => t.id === a.table.id));
});
test('chips on a table come back after the server stops in the middle of a hand, and only the poor can top up', async () => {
  const [a] = await join('Rae'); a.say('sit', { game: 'poker', amount: 600, fresh: true }); await until(() => a.table, 'table'); a.act('bot'); await until(() => a.table.view.phase === 'preflop', 'a hand', 6000); assert.equal((await call('GET', '/games', a.token)).body.chips.held, 600);
  // Stopped as a crash would, with nobody getting up first.
  await soul.close(); await start(); assert.deepEqual([(await call('GET', '/games', a.token)).body.chips].map(c => [c.balance, c.held]), [[1000, 0]]);
  soul.store.run('UPDATE games_chips SET balance = 30 WHERE user = ?', a.id); a.welcome = false; a.room = null; await a.open(); await a.enter(); a.say('refill'); await until(() => a.chips.balance === 1000, 'chips'); soul.store.run('UPDATE games_chips SET balance = 30 WHERE user = ?', a.id); a.say('refill'); await a.refused(/once a day/);
});
test('friends share a table of each new game, and nobody’s program is sent another hand', async () => {
  const [a, b, w] = await join('Sol', 'Tia', 'Uma');
  for (const game of ['spades', 'dominoes', 'mixdown', 'tonk']) {
    a.say('sit', { game, fresh: true }); await until(() => a.table?.game === game, game); assert.deepEqual([a.table.view.last, a.table.view.open], [null, true]); await until(() => b.tables.some(t => t.game === game && t.open), 'the list'); b.say('sit', { game, table: a.table.id }); await until(() => b.table?.game === game && a.table.view.seats.filter(Boolean).length === 2, 'both');
    b.act('set', { name: 'stake', value: 10 }); await until(() => a.table.view.options.stake === 10, 'the stake'); a.act('ready'); await until(() => b.table.view.seats.some(s => s?.ready), 'one ready'); assert.equal(b.table.view.phase, 'waiting'); w.say('watch', { table: a.table.id }); await until(() => w.table?.game === game, 'watching'); b.act('ready'); await until(() => [a, b, w].every(p => p.table.view.phase === 'on' || p.table.view.last), 'a start');
    if (a.table.view.phase === 'on') { const mine = a.table.view.cards ?? a.table.view.tiles; assert.ok(mine.length >= 5); assert.equal(w.table.view.cards ?? w.table.view.tiles ?? null, null); if (game !== 'mixdown') { const theirs = b.table.view.cards ?? b.table.view.tiles; for (const c of theirs) assert.ok(!mine.includes(c)); for (const c of theirs) assert.ok(!a.raw.includes(`"${c}"`) || Object.values(a.table.view).some(v => v === c) || JSON.stringify([a.table.view.trick, a.table.view.pile, a.table.view.down, a.table.view.lately, a.table.view.must]).includes(c), `${game}: ${c}`); } w.say('sit', { game, table: a.table.id }); await w.refused(/playing for chips|full/); }
    for (const p of [a, b, w]) p.say('stand'); await until(() => [a, b, w].every(p => !p.table), 'up'); assert.equal((await call('GET', '/games', a.token)).body.chips.held, 0);
  }
});
