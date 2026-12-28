// The party games on a real server, played by several people's programs at once.
import test, { before, after } from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import path from 'node:path';
import WebSocket from 'ws';
import { createSoul } from '../server/app.mjs';

const folder = mkdtempSync(path.join(tmpdir(), 'soul-party-')), open = new Set(), QUICK = { pace: 0 };
let soul, port, visitor = 1;
before(async () => { soul = await createSoul({ folder, trustProxy: true, grace: 400, games: { ceelo: QUICK, bowling: QUICK, pool: QUICK, darts: QUICK } }); port = await soul.listen(0, '127.0.0.1'); });
after(async () => { for (const c of open) c.socket.terminate(); await soul.close(); rmSync(folder, { recursive: true, force: true }); });
const web = (method, where, token, body) => fetch(`http://127.0.0.1:${port}/api${where}`, { method, headers: { 'x-forwarded-for': `10.0.0.${visitor++}`, ...(token ? { authorization: 'Bearer ' + token } : {}) }, body });
const call = async (...a) => { const res = await web(...a); return { status: res.status, body: await res.json() }; };
const until = async (test_, what, ms = 8000) => { const end = Date.now() + ms; while (!test_()) { if (Date.now() > end) throw new Error('waited for ' + what); await new Promise(done => setTimeout(done, 10)); } };
const SONG = 'RIFF    WAVEfmt the bytes of a song';
class Player {
  constructor(name) { Object.assign(this, { name, errors: [], frames: 0, raws: [], tables: [] }); }
  async open() {
    const { body } = await call('POST', '/signup', null, JSON.stringify({ name: this.name, password: 'correct horse' })); this.token = body.token; this.id = body.you.id; this.socket = new WebSocket(`ws://127.0.0.1:${port}/ws`); open.add(this);
    this.socket.on('message', data => { const m = JSON.parse(data); if (m.t === 'welcome') this.welcome = true; if (m.t === 'room') this.room = m.studio.id; if (m.t === 'error') this.errors.push(m.error); if (m.t !== 'play') return; if (m.chips) this.chips = m.chips; if (m.what === 'tables') this.tables = m.tables; if (m.what === 'table') { this.table = m; this.v = m.view; this.raws.push(String(data)); } if (m.what === 'closed') this.table = null; if (m.what === 'frame') { ++this.frames; this.frame = m.f; } });
    await new Promise(done => this.socket.on('open', done)); this.socket.send(JSON.stringify({ t: 'hello', token: this.token })); await until(() => this.welcome, 'welcome'); this.socket.send(JSON.stringify({ t: 'enter', studio: 'arcade' })); await until(() => this.room === 'arcade', 'arcade'); return this;
  }
  say(what, more) { this.socket.send(JSON.stringify({ t: 'play', do: what, ...more })); }
  act(move, more) { this.say('act', { move, ...more }); }
  async refused(words) { await until(() => this.errors.some(e => words.test(e)), `${this.name} refused ${words}: ${this.errors}`); this.errors = []; }
  async track(name, bytes = SONG) { const { status, body } = await call('POST', `/music/tracks?place=crate&name=${encodeURIComponent(name)}`, this.token, bytes); assert.equal(status, 200, JSON.stringify(body)); return body; }
}
const join = (...names) => Promise.all(names.map(n => new Player(n).open()));
/** Everybody named at one table of a game, set like this. */
const sit = async (game, all, set = {}) => { all[0].say('sit', { game, fresh: true }); await until(() => all[0].table?.game === game, 'a table'); for (const [name, value] of Object.entries(set)) { all[0].act('set', { name, value }); await until(() => all[0].v.options[name] === value, `${name} ${value}: ${all[0].errors}`); } for (const p of all.slice(1)) p.say('sit', { game, table: all[0].table.id }); await until(() => all.every(p => p.table?.id === all[0].table.id && p.v.seats.filter(s => s && !s.bot).length === all.length), 'everybody'); };
const begin = async all => { for (const p of all) p.act('ready'); await until(() => all.every(p => p.v.phase === 'on'), `the start: ${all.map(p => p.errors)}`); };

test('the two new rooms are for apps that know them, and an older app never lands in one', async () => {
  const [a, b] = await join('Pa', 'Paul'), kinds = async where => (await call('GET', where, a.token)).body.places.map(p => p.kind); assert.deepEqual((await kinds('/me?halls=1')).filter(k => ['lanes', 'karts'].includes(k)), ['lanes', 'karts']); assert.ok(!(await kinds('/me')).some(k => ['lanes', 'karts'].includes(k)));
  assert.ok((await call('GET', '/me?halls=1', a.token)).body.places.every(p => p.privacy === 'public')); for (const k of ['lanes', 'karts']) assert.notEqual(soul.store.get('SELECT privacy FROM studios WHERE id = ?', k).privacy, 'public', 'an older server on the same data leaves them out');
  a.socket.send(JSON.stringify({ t: 'enter', studio: 'lanes' })); await until(() => a.errors.length, 'no'); assert.match(a.errors.pop(), /newest Soul/); assert.equal(a.room, 'arcade'); a.socket.close(); await new Promise(done => setTimeout(done, 50));
  const s = new WebSocket(`ws://127.0.0.1:${port}/ws`), said = []; s.on('message', d => said.push(JSON.parse(d))); await new Promise(done => s.on('open', done)); s.send(JSON.stringify({ t: 'hello', token: b.token, halls: true })); await until(() => said.some(m => m.t === 'welcome'), 'welcome'); for (const k of ['lanes', 'karts']) { s.send(JSON.stringify({ t: 'enter', studio: k })); await until(() => said.some(m => m.t === 'room' && m.studio.id === k), k); }
  assert.deepEqual(said.filter(m => m.t === 'play' && m.what === 'tables').at(-1).games.length, 20, 'the server says which games it has'); s.terminate();
});
test('the casino came later still: Soul 0.3.0 knows the halls and isn’t told of it, and can’t get in by its name', async () => {
  const [a] = await join('Pat'), kinds = async where => (await call('GET', where, a.token)).body.places.map(p => p.kind); for (const [where, there] of [['/me', false], ['/me?halls=1', false], ['/me?halls=2', true]]) assert.equal((await kinds(where)).includes('casino'), there, where);
  assert.equal((await kinds('/me?halls=2')).filter(k => ['arcade', 'lanes', 'karts', 'casino'].includes(k)).length, 4); for (const [more, wanted] of [[{ halls: true }, null], [{ halls: true, rooms: 2 }, 'casino']]) {
    const s = new WebSocket(`ws://127.0.0.1:${port}/ws`), said = []; s.on('message', d => said.push(JSON.parse(d))); await new Promise(done => s.on('open', done)); s.send(JSON.stringify({ t: 'hello', token: a.token, ...more })); await until(() => said.some(m => m.t === 'welcome'), 'welcome'); said.length = 0; s.send(JSON.stringify({ t: 'enter', studio: 'casino' }));
    if (wanted) await until(() => said.some(m => m.t === 'room' && m.studio.id === wanted), wanted); else { await until(() => said.some(m => /newest Soul/.test(m.message ?? m.error ?? m.text ?? '')), 'no'); assert.ok(!said.some(m => m.t === 'room')); } s.terminate(); await new Promise(done => setTimeout(done, 50)); }
});
test('three people and a watcher play cee-lo for chips, and nobody’s chips go missing', async () => {
  const all = await join('Ca', 'Cb', 'Cc'), [w] = await join('Cw'); await sit('ceelo', all, { players: 3, target: 1, stake: 50 }); w.say('watch', { table: all[0].table.id }); await until(() => w.table, 'watching'); await begin(all); w.act('roll'); await w.refused(/Sit down/);
  for (let i = 0; i < 400 && all[0].v.phase === 'on'; ++i) { const { v } = all[0], p = all.find(q => q.id === v.seats[v.turn]?.id); if (p) p.act('roll'); await new Promise(done => setTimeout(done, 60)); } assert.equal(all[0].v.phase, 'waiting'); let sum = 0; for (const p of all) { const { chips } = (await call('GET', '/games', p.token)).body; assert.equal(chips.held, 0); sum += chips.balance; } assert.equal(sum, 3000);
});
test('pool, bowling and darts are played by two people, and everybody’s told the same', async () => {
  for (const [game, set, turn] of [['pool', { players: 2 }, p => p.act('shoot', { a: 0, power: 1, top: 0, side: 0 })], ['bowling', { players: 2, frames: 3 }, p => p.act('bowl', { x: 0, a: 0, power: 0.8, spin: 0 })], ['darts', { players: 2 }, p => { p.act('steady'); p.act('throw', { x: 0, y: 103 }); }]]) {
    const all = await join(`${game}a`, `${game}b`); await sit(game, all, set); await begin(all); const before = JSON.stringify(all[0].v.lately); const p = all.find(q => q.id === q.v.seats[q.v.turn].id); turn(p); await until(() => JSON.stringify(all[0].v.lately) !== before && JSON.stringify(all[0].v.lately) === JSON.stringify(all[1].v.lately), `${game}: ${p.errors}`); assert.deepEqual(p.errors, []); for (const q of all) q.say('stand');
  }
});
test('Who’s the Ghostwriter: each program is told its own word and no other', async () => { const all = await join('Ga', 'Gb', 'Gc', 'Gd'), [w] = await join('Gw'); await sit('ghost', all, { players: 4, laps: 1, target: 1 }); w.say('watch', { table: all[0].table.id }); await begin(all); await until(() => w.v?.phase === 'on', 'watching'); const words = [...new Set(all.map(p => p.v.word))]; assert.equal(words.length, 2); for (const p of [...all, w]) for (const word of words) if (word !== p.v.word) for (const raw of p.raws) assert.ok(!raw.includes(word), `${p.name} was told ${word}`); assert.equal(w.v.word, null); });
test('Finish the Bar: whoever watches can vote too', async () => { const all = await join('Ba', 'Bb', 'Bc'), [w] = await join('Bw'); await sit('bars', all, { players: 3, target: 1 }); w.say('watch', { table: all[0].table.id }); await until(() => w.table, 'watching'); await begin(all); w.act('line', { text: 'let me too' }); await w.refused(/nothing to vote/); for (const p of all) p.act('line', { text: `my line, ${p.name}` }); await until(() => w.v.stage === 'vote', 'the vote'); w.act('vote', { line: 1 }); await until(() => w.v.chose === 1, 'their vote'); for (const p of all) p.act('vote', { line: p.v.lines.findIndex(l => !l.mine) }); await until(() => w.v.stage === 'show', 'the result'); assert.equal(w.v.lines.reduce((n, l) => n + l.votes, 0), 4); });
test('Name That Sample: a song from a crate is only heard by who’s there, only while it plays, and never by its name', async () => {
  const [a, b, w, out] = await join('Sa', 'Sb', 'Sw', 'So'), song = await a.track('My Secret Title.wav', SONG); await sit('sample', [a, b], { players: 2, from: 'songs' }); b.act('bring', { track: song.id }); await b.refused(/gone/); a.act('bring', { track: song.id, seconds: 60 }); await until(() => b.v.brought === 1, 'the song'); w.say('watch', { table: a.table.id }); await until(() => w.table, 'watching'); await begin([a, b]); await until(() => b.v.stage === 'play', 'it to play'); const { clip } = b.v.sound;
  for (const p of [b, w]) for (const raw of p.raws) assert.ok(!raw.includes('Secret') && !raw.includes(song.id)); const heard = await web('GET', `/games/clip/${clip}`, b.token); assert.equal(heard.status, 200); assert.equal(await heard.text(), SONG); assert.ok(!/secret/i.test(JSON.stringify([...heard.headers]))); assert.equal((await web('GET', `/games/clip/${clip}`, w.token)).status, 200);
  assert.equal((await web('GET', `/games/clip/${clip}`, out.token)).status, 404); assert.equal((await web('GET', `/games/clip/${song.id}`, b.token)).status, 404); assert.equal((await web('GET', `/games/clip/${clip}`)).status, 401); assert.equal((await web('GET', `/music/tracks/${song.id}`, b.token)).status, 404);
  await until(() => b.v.sound && Date.now() > b.v.sound.start, 'the first note', 9000); b.act('buzz'); await until(() => b.v.stage === 'answer', `the buzz: ${b.errors}`); assert.equal((await web('GET', `/games/clip/${clip}`, b.token)).status, 404, 'and not after it stopped');
});
test('Flip It and Beat Pads start for everybody at once', async () => { const f = await join('Fa', 'Fb'); await sit('flip', f, { players: 3, minutes: 5 }); await begin(f); assert.deepEqual(f[0].v.sample, f[1].v.sample); const p = await join('Ka', 'Kb'); await sit('pads', p, { players: 2 }); await begin(p); assert.equal(p[0].v.start, p[1].v.start); await until(() => p[0].frames > 3 && p[1].frames > 3, 'frames'); });
test('two people race, and everybody sees the same karts', async () => {
  const all = await join('Ra', 'Rb'), [w] = await join('Rw'); await sit('karts', all, { players: 4, laps: 1 }); w.say('watch', { table: all[0].table.id }); await begin(all); const me = all[0].v.you; await until(() => all[0].v.stage === 'race', 'the lights'); const from = all[0].frame.k[me]; all[0].act('go', { n: 1, g: 1, w: 0, d: false }); await until(() => all[0].frame.k[me][12] === 1 && Math.hypot(all[0].frame.k[me][0] - from[0], all[0].frame.k[me][1] - from[1]) > 2, 'driving'); assert.ok(w.frames > 10); for (const m of [{ n: 2, g: 9, w: 0 }, { n: 2, g: null, w: 0 }]) { all[0].act('go', m); await all[0].refused(/make sense/); } all[0].say('stand'); await until(() => !all[0].table, 'up'); assert.equal(all[1].v.phase, 'on');
});
