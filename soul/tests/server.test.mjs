// Runs a real server on a free port and talks to it the way people's programs do.
import test, { before, after } from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync, readdirSync } from 'node:fs';
import { tmpdir } from 'node:os';
import path from 'node:path';
import WebSocket from 'ws';
import { createSoul } from '../server/app.mjs';

const folder = mkdtempSync(path.join(tmpdir(), 'soul-test-'));
let soul, port;
const start = async () => { soul = await createSoul({ folder, admins: ['boss'], maxFile: 300000, maxStudio: 700000, roomSize: 4, turn: ['turn:relay.example:3478'], turnSecret: 'shh', heartbeat: 100 }); port = await soul.listen(0, '127.0.0.1'); };
before(start);
after(async () => { await soul.close(); rmSync(folder, { recursive: true, force: true }); });

let visitor = 1;
async function call(method, where, { token, body, raw, headers } = {}) {
  const res = await fetch(`http://127.0.0.1:${port}/api${where}`, { method, headers: { ...(token ? { authorization: 'Bearer ' + token } : {}), ...headers }, body: raw ?? (body === undefined ? undefined : JSON.stringify(body)) });
  const type = res.headers.get('content-type');
  return { status: res.status, headers: res.headers, body: type === 'application/json' ? await res.json() : Buffer.from(await res.arrayBuffer()) };
}
const ok = async (...args) => { const r = await call(...args); assert.equal(r.status, 200, `${args[0]} ${args[1]}: ${JSON.stringify(r.body)}`); return r.body; };
const denied = async (status, ...args) => { const r = await call(...args); assert.equal(r.status, status, `${args[0]} ${args[1]}: ${JSON.stringify(r.body)}`); return r.body; };

// Sign-ups are limited per address, which these tests would run into, so people are put in through the store's own doors.
async function join(name, role = 'Engineer') {
  soul.settings.trustProxy = true;
  const res = await ok('POST', '/signup', { body: { name, password: 'correct horse', role }, headers: { 'x-forwarded-for': `10.0.0.${visitor++}` } });
  soul.settings.trustProxy = false;
  return { ...res, id: res.you.id, name };
}
class Client {
  constructor(who) { this.who = who; this.got = []; this.waiting = []; }
  async open() {
    this.socket = new WebSocket(`ws://127.0.0.1:${port}/ws`);
    this.closed = new Promise(done => this.socket.on('close', done));
    this.socket.on('message', data => { const m = JSON.parse(data); this.got.push(m); this.waiting = this.waiting.filter(w => !w(m)); });
    await new Promise((done, fail) => { this.socket.on('open', done); this.socket.on('error', fail); });
    this.say({ t: 'hello', token: this.who.token });
    await this.next(m => m.t === 'welcome');
    return this;
  }
  say(m) { this.socket.send(JSON.stringify(m)); }
  /** The first matching message that hasn't been looked at. */
  next(want, ms = 2000) {
    const at = this.got.findIndex(want);
    if (at >= 0) return Promise.resolve(this.got.splice(at, 1)[0]);
    return new Promise((done, fail) => {
      const timer = setTimeout(() => fail(new Error(`${this.who.name} waited for ${want}`)), ms);
      this.waiting.push(m => { if (!want(m)) return false; clearTimeout(timer); this.got.splice(this.got.indexOf(m), 1); done(m); return true; });
    });
  }
  async never(want, ms = 250) { await new Promise(done => setTimeout(done, ms)); assert.ok(!this.got.some(want), `${this.who.name} got what they shouldn't: ${want}`); }
  async enter(studio) { this.say({ t: 'enter', studio }); return this.next(m => m.t === 'room' || (m.t === 'error' && m.of === 'enter')); }
}
const wav = (seed, size = 2000) => { const b = Buffer.alloc(size, seed); b.write('RIFF', 0); b.write('WAVE', 8); return b; };
const invite = async (owner, role, more = {}) => ok('POST', `/studios/${owner.home}/invites`, { token: owner.token, body: { role, ...more } });

test('accounts: signing up, in and out', async () => {
  const ana = await join('Ana');
  assert.equal((await ok('GET', '/me', { token: ana.token })).studios[0].name, 'Ana’s Studio');
  await denied(409, 'POST', '/signup', { body: { name: 'ANA', password: 'another one' } });
  await denied(400, 'POST', '/signup', { body: { name: 'Short', password: '1234567' } });
  await denied(401, 'POST', '/login', { body: { name: 'Ana', password: 'wrong horse' } });
  await denied(401, 'POST', '/login', { body: { name: 'Nobody', password: 'correct horse' } });
  const second = await ok('POST', '/login', { body: { name: 'ana', password: 'correct horse' } });
  await ok('POST', '/logout', { token: second.token });
  await denied(401, 'GET', '/me', { token: second.token });
  await denied(401, 'GET', '/me');
  assert.ok(!JSON.stringify(soul.store.all('SELECT * FROM tokens')).includes(ana.token), 'tokens are kept as fingerprints only');
});

test('guessing passwords gets slowed down', async () => {
  await join('Target');
  let last;
  for (let i = 0; i < 12; ++i) last = await call('POST', '/login', { body: { name: 'Target', password: 'guess number ' + i } });
  assert.equal(last.status, 429);
});

test('a private studio is invisible to strangers', async () => {
  const [own, other] = [await join('Owner1'), await join('Stranger1')];
  await denied(404, 'GET', `/studios/${own.home}`, { token: other.token });
  await denied(404, 'POST', `/studios/${own.home}/files?name=a.wav`, { token: other.token, raw: wav(1) });
  await denied(404, 'PATCH', `/studios/${own.home}`, { token: other.token, body: { privacy: 'public' } });
  const c = await new Client(other).open();
  assert.equal((await c.enter(own.home)).t, 'error');
  c.say({ t: 'knock', studio: own.home });
  assert.equal((await c.next(m => m.t === 'error')).of, 'knock');
  c.socket.close();
});

test('invites: role, number of uses, taking back, running out', async () => {
  const [own, a, b, c] = [await join('Owner2'), await join('Guest2a'), await join('Guest2b'), await join('Guest2c')];
  const one = await invite(own, 'listener', { uses: 1 });
  assert.equal((await ok('POST', '/invites/look', { body: { code: one.code } })).studio, 'Owner2’s Studio');
  assert.equal((await ok('POST', '/invites/accept', { token: a.token, body: { code: one.code } })).role, 'listener');
  await denied(410, 'POST', '/invites/accept', { token: b.token, body: { code: one.code } });
  const two = await invite(own, 'editor');
  await ok('DELETE', `/studios/${own.home}/invites/${two.id}`, { token: own.token });
  await denied(410, 'POST', '/invites/accept', { token: b.token, body: { code: two.code } });
  const three = await invite(own, 'artist');
  soul.store.run('UPDATE invites SET expires = ? WHERE id = ?', Date.now() - 1, three.id);
  await denied(410, 'POST', '/invites/accept', { token: c.token, body: { code: three.code } });
  await denied(403, 'POST', `/studios/${own.home}/invites`, { token: a.token, body: { role: 'artist' } });
  assert.ok(!JSON.stringify(soul.store.all('SELECT * FROM invites')).includes(three.code));
  // An editor can't make more editors, and an invite never lowers a role.
  await ok('POST', '/invites/accept', { token: b.token, body: { code: (await invite(own, 'editor')).code } });
  await denied(403, 'POST', `/studios/${own.home}/invites`, { token: b.token, body: { role: 'editor' } });
  assert.equal((await ok('POST', '/invites/accept', { token: b.token, body: { code: (await invite(own, 'listener')).code } })).role, 'editor');
});

test('guests come in for a day with an invite and nothing else', async () => {
  const own = await join('Owner3'), { code } = await invite(own, 'artist');
  await denied(410, 'POST', '/guest', { body: { code: 'nope', name: 'Vee' } });
  const guest = await ok('POST', '/guest', { body: { code, name: 'Vee' } });
  await ok('POST', '/invites/accept', { token: guest.token, body: { code } });
  await denied(403, 'POST', '/studios', { token: guest.token, body: { name: 'Mine' } });
  await ok('POST', `/studios/${own.home}/files?name=${encodeURIComponent('take.wav')}&meta=${encodeURIComponent(JSON.stringify({ take: 't1', startBeats: 8, evil: 'x' }))}`, { token: guest.token, raw: wav(5) });
  const desk = await ok('GET', `/studios/${own.home}`, { token: own.token });
  assert.deepEqual(desk.files[0].meta, { take: 't1', startBeats: 8 });
  assert.equal(desk.files[0].kind, 'take');
  soul.store.run('UPDATE tokens SET expires = ? WHERE user = ?', Date.now() - 1, guest.you.id);
  await denied(401, 'GET', '/me', { token: guest.token });
});

test('each role can do what it should and no more', async () => {
  const [own, listener, artist, editor] = [await join('Owner4'), await join('Lis4'), await join('Art4'), await join('Edi4')];
  for (const [who, role] of [[listener, 'listener'], [artist, 'artist'], [editor, 'editor']]) await ok('POST', '/invites/accept', { token: who.token, body: { code: (await invite(own, role)).code } });
  const at = `/studios/${own.home}`;
  await denied(403, 'POST', `${at}/files?name=a.wav`, { token: listener.token, raw: wav(1) });
  const { id } = await ok('POST', `${at}/files?name=a.wav`, { token: artist.token, raw: wav(1) });
  assert.ok((await ok('GET', `${at}/files/${id}`, { token: listener.token })).equals(wav(1)));
  await denied(403, 'DELETE', `${at}/files/${id}`, { token: listener.token });
  await denied(403, 'PUT', `${at}/notes`, { token: artist.token, body: { rev: 0, notes: 'x' } });
  await denied(403, 'POST', `${at}/projects?name=Song`, { token: artist.token, raw: Buffer.from('PK\x03\x04 zip zip zip zip') });
  await denied(403, 'PATCH', at, { token: editor.token, body: { privacy: 'public' } });
  await denied(403, 'DELETE', at, { token: editor.token });
  await denied(403, 'PUT', `${at}/members/${editor.id}`, { token: editor.token, body: { role: 'editor' } });
  await denied(400, 'PUT', `${at}/members/${artist.id}`, { token: own.token, body: { role: 'owner' } });
  await ok('POST', `${at}/comments`, { token: listener.token, body: { file: id, seconds: 12.5, text: 'Louder here' } });
  assert.equal((await ok('GET', at, { token: own.token })).comments[0].seconds, 12.5);
  assert.equal((await ok('GET', at, { token: listener.token })).history, undefined);
  // Live: only editors may start a recording or lead, and listeners can't send music.
  const [l, o] = [await new Client(listener).open(), await new Client(own).open()];
  await o.enter(own.home); await l.enter(own.home);
  l.say({ t: 'media', daw: true });
  assert.match((await l.next(m => m.t === 'error')).error, /Listeners/);
  l.say({ t: 'record', on: true });
  assert.equal((await l.next(m => m.t === 'error')).of, 'record');
  l.say({ t: 'transport', lead: true });
  assert.equal((await l.next(m => m.t === 'error')).of, 'transport');
  // Raised to artist while inside, it works at once; taken out, they're out at once.
  await ok('PUT', `${at}/members/${listener.id}`, { token: own.token, body: { role: 'artist' } });
  await l.next(m => m.t === 'person' && m.person.id === listener.id && m.person.member === 'artist');
  l.say({ t: 'media', daw: true, dawName: 'Drums' });
  assert.equal((await o.next(m => m.t === 'person' && m.person.media.daw)).person.media.dawName, 'Drums');
  await ok('DELETE', `${at}/members/${listener.id}`, { token: own.token });
  await l.next(m => m.t === 'out');
  await o.next(m => m.t === 'left' && m.id === listener.id);
  l.say({ t: 'chat', text: 'still here?' });
  await o.never(m => m.t === 'chat');
  await denied(404, 'GET', `${at}/files/${id}`, { token: listener.token });
  l.socket.close(); o.socket.close();
});

test('nothing crosses from one studio to another', async () => {
  const [a, b] = [await join('RoomA'), await join('RoomB')];
  const { id } = await ok('POST', `/studios/${a.home}/files?name=secret.wav`, { token: a.token, raw: wav(9) });
  await denied(404, 'GET', `/studios/${b.home}/files/${id}`, { token: b.token });
  await denied(404, 'DELETE', `/studios/${b.home}/files/${id}`, { token: b.token });
  await denied(404, 'POST', `/studios/${b.home}/comments`, { token: b.token, body: { file: id, text: 'hi' } });
  const [ca, cb] = [await new Client(a).open(), await new Client(b).open()];
  await ca.enter(a.home); await cb.enter(b.home);
  cb.say({ t: 'signal', to: a.id, data: { hello: 1 } });
  cb.say({ t: 'chat', text: 'psst' });
  await ca.never(m => m.t === 'signal' || m.t === 'chat');
  ca.socket.close(); cb.socket.close();
});

test('uploads that aren’t what they say are turned away', async () => {
  const own = await join('Owner5'), at = `/studios/${own.home}/files`;
  await denied(415, 'POST', `${at}?name=run.exe`, { token: own.token, raw: Buffer.from('MZ' + 'x'.repeat(100)) });
  await denied(415, 'POST', `${at}?name=song.wav`, { token: own.token, raw: Buffer.from('MZ' + 'x'.repeat(100)) });
  await denied(415, 'POST', `${at}?name=page.html`, { token: own.token, raw: Buffer.from('<script>') });
  await denied(415, 'POST', `${at}?name=constructor`, { token: own.token, raw: Buffer.from('x') });
  await denied(400, 'POST', `${at}?name=empty.wav`, { token: own.token, raw: Buffer.alloc(0) });
  await denied(413, 'POST', `${at}?name=big.wav`, { token: own.token, raw: wav(1, 300001) });
  await ok('POST', `${at}?name=${encodeURIComponent('../../etc/one.wav')}`, { token: own.token, raw: wav(1, 290000) });
  await ok('POST', `${at}?name=two.wav`, { token: own.token, raw: wav(2, 290000) });
  await denied(413, 'POST', `${at}?name=three.wav`, { token: own.token, raw: wav(3, 290000) });
  const files = (await ok('GET', `/studios/${own.home}`, { token: own.token })).files;
  assert.ok(files.every(f => !/[/\\]/.test(f.name)), 'no folders in names');
  const got = await call('GET', `${at}/${files[0].id}`, { token: own.token, headers: { range: 'bytes=0-3' } });
  assert.equal(got.status, 206);
  assert.equal(got.body.toString(), 'RIFF');
  assert.match(got.headers.get('content-disposition'), /^attachment/);
  assert.equal(readdirSync(path.join(folder, 'uploading')).length, 0, 'nothing half-finished is left behind');
});

test('the same file twice becomes two versions but takes one place, and goes when both do', async () => {
  const own = await join('Owner6'), at = `/studios/${own.home}/files`;
  const one = await ok('POST', `${at}?name=mix.wav`, { token: own.token, raw: wav(77) }), two = await ok('POST', `${at}?name=mix.wav`, { token: own.token, raw: wav(77) });
  assert.deepEqual([one.version, two.version], [1, 2]);
  assert.equal(one.sha, two.sha);
  await ok('DELETE', `${at}/${one.id}`, { token: own.token });
  assert.ok(readdirSync(path.join(folder, 'blobs')).includes(one.sha));
  await ok('DELETE', `${at}/${two.id}`, { token: own.token });
  assert.ok(!readdirSync(path.join(folder, 'blobs')).includes(one.sha));
});

test('project versions: conflicts are caught, old ones come back, nothing is lost', async () => {
  const [own, ed] = [await join('Owner7'), await join('Edi7')];
  await ok('POST', '/invites/accept', { token: ed.token, body: { code: (await invite(own, 'editor')).code } });
  const at = `/studios/${own.home}/projects`, zip = text => Buffer.from('PK\x03\x04' + text.padEnd(40));
  const first = await ok('POST', `${at}?name=Song&message=Start`, { token: own.token, raw: zip('one') });
  const second = await ok('POST', `${at}?name=Song&project=${first.project}&parent=${first.revision}`, { token: own.token, raw: zip('two') });
  const conflict = await denied(409, 'POST', `${at}?name=Song&project=${first.project}&parent=${first.revision}`, { token: ed.token, raw: zip('three') });
  assert.equal(conflict.head.number, 2);
  const both = await Promise.all([0, 1].map(i => call('POST', `${at}?name=Song&project=${first.project}&parent=${second.revision}`, { token: [own, ed][i].token, raw: zip('race' + i) })));
  assert.deepEqual(both.map(r => r.status).sort(), [200, 409], 'only one of two at the same moment');
  await ok('POST', `${at}/${first.project}/restore`, { token: ed.token, body: { revision: first.revision } });
  const project = (await ok('GET', `/studios/${own.home}`, { token: own.token })).projects[0];
  assert.deepEqual(project.revisions.map(r => r.number), [4, 3, 2, 1]);
  assert.ok((await ok('GET', `${at}/${first.project}/${project.head}`, { token: ed.token })).equals(zip('one')));
  const mine = await ok('POST', `${at}?name=${encodeURIComponent('Song (Edi7)')}&fork=1&parent=${first.revision}`, { token: ed.token, raw: zip('three') });
  assert.notEqual(mine.project, first.project);
});

test('notes changed by two people at once don’t overwrite each other', async () => {
  const own = await join('Owner8'), at = `/studios/${own.home}/notes`;
  assert.equal((await ok('PUT', at, { token: own.token, body: { rev: 0, notes: 'first' } })).notesRev, 1);
  assert.equal((await denied(409, 'PUT', at, { token: own.token, body: { rev: 0, notes: 'second' } })).notes, 'first');
});

test('walking, chat, whispers, blocking', async () => {
  const people = [await join('Walk1'), await join('Walk2'), await join('Walk3')];
  const [a, b, c] = await Promise.all(people.map(p => new Client(p).open()));
  for (const x of [a, b, c]) await x.enter('club');
  a.say({ t: 'move', x: 3, y: 0, z: 1e9, a: 1, pose: 1, zone: 'bar' });
  assert.deepEqual((await b.next(m => m.t === 'moves')).moves[0].slice(0, 4), [people[0].id, 3, 0, 40]);
  a.say({ t: 'chat', text: 'hello <b>all</b>' });
  assert.equal((await b.next(m => m.t === 'chat')).text, 'hello <b>all</b>');
  a.say({ t: 'chat', text: 'just you', to: people[1].id });
  assert.equal((await b.next(m => m.t === 'chat')).to, people[1].id);
  await c.never(m => m.t === 'chat' && m.to);
  await ok('PUT', `/blocks/${people[0].id}`, { token: people[2].token });
  await c.next(m => m.t === 'apart');
  a.say({ t: 'chat', text: 'after' });
  a.say({ t: 'signal', to: people[2].id, data: {} });
  await b.next(m => m.text === 'after');
  await c.never(m => m.text === 'after' || m.t === 'signal');
  for (const x of [a, b, c]) x.socket.close();
});

test('knocking on an unlisted studio', async () => {
  const [own, other] = [await join('Owner9'), await join('Knock9')];
  await ok('PATCH', `/studios/${own.home}`, { token: own.token, body: { privacy: 'unlisted' } });
  const [o, k] = [await new Client(own).open(), await new Client(other).open()];
  k.say({ t: 'knock', studio: own.home });
  assert.match((await k.next(m => m.t === 'error')).error, /Nobody/);
  await o.enter(own.home);
  k.say({ t: 'knock', studio: own.home });
  assert.equal((await o.next(m => m.t === 'knock')).name, 'Knock9');
  o.say({ t: 'answer', id: other.id, open: true });
  assert.equal((await k.next(m => m.t === 'answered')).open, true);
  assert.equal((await k.enter(own.home)).t, 'room');
  o.say({ t: 'kick', id: other.id, ban: true });
  await k.next(m => m.t === 'out');
  assert.equal((await k.enter(own.home)).t, 'error');
  o.socket.close(); k.socket.close();
});

test('a full studio, a second window, and the same person twice', async () => {
  const people = [];
  const own = await join('Owner10');
  await ok('PATCH', `/studios/${own.home}`, { token: own.token, body: { privacy: 'public' } });
  for (let i = 0; i < 5; ++i) people.push(await new Client(i ? await join('Full' + i) : own).open());
  for (let i = 0; i < 4; ++i) assert.equal((await people[i].enter(own.home)).t, 'room');
  assert.match((await people[4].enter(own.home)).error, /full/);
  const again = await new Client(own).open();
  assert.equal((await again.enter(own.home)).people.length, 4);
  await people[0].next(m => m.t === 'moved');
  // Asking to come in twice isn't leaving: the others would hang up.
  people[2].got = []; assert.equal((await people[3].enter(own.home)).people.length, 4);
  await people[2].never(m => ['left', 'joined'].includes(m.t));
  // A visitor in someone's public studio can talk, but not play music or see the desk.
  people[1].say({ t: 'media', mic: true, daw: true });
  assert.match((await people[1].next(m => m.t === 'error')).error, /can’t share/);
  assert.equal((await ok('GET', `/studios/${own.home}`, { token: people[1].who.token })).files, undefined);
  // Closing the studio to the public puts visitors outside.
  await ok('PATCH', `/studios/${own.home}`, { token: own.token, body: { privacy: 'private' } });
  await people[1].next(m => m.t === 'out');
  for (const x of [...people, again]) x.socket.close();
});

test('the transport: one leader, others may ask', async () => {
  const [own, ed] = [await join('Owner11'), await join('Edi11')];
  await ok('POST', '/invites/accept', { token: ed.token, body: { code: (await invite(own, 'editor')).code } });
  const [o, e] = [await new Client(own).open(), await new Client(ed).open()];
  await o.enter(own.home); await e.enter(own.home);
  o.say({ t: 'transport', lead: true, playing: true, seconds: 10, bpm: 93, at: Date.now() });
  assert.equal((await e.next(m => m.t === 'transport')).transport.bpm, 93);
  e.say({ t: 'transport', playing: false });
  assert.equal((await e.next(m => m.t === 'error')).of, 'transport');
  e.say({ t: 'ask', what: 'stop' });
  assert.equal((await o.next(m => m.t === 'ask')).what, 'stop');
  o.socket.close();
  assert.equal((await e.next(m => m.t === 'transport' && !m.transport)).transport, null);
  e.socket.close();
});

test('friends see where friends are, unless it’s private', async () => {
  const [a, b] = [await join('Fr1'), await join('Fr2')];
  await ok('POST', '/friends', { token: a.token, body: { name: 'fr2' } });
  assert.equal((await ok('GET', '/friends', { token: b.token }))[0].accepted, false);
  await ok('POST', '/friends', { token: b.token, body: { id: a.id } });
  const [ca, cb] = [await new Client(a).open(), await new Client(b).open()];
  await ca.enter('club');
  assert.equal((await cb.next(m => m.t === 'friend' && m.studio)).studio, 'club');
  await ca.enter(a.home);
  const now = await cb.next(m => m.t === 'friend');
  assert.equal(now.online, true);
  assert.equal(now.studio, undefined);
  ca.socket.close(); cb.socket.close();
});

test('reports and closing an account', async () => {
  const [a, bad, boss] = [await join('Good'), await join('Bad'), await join('Boss')];
  await ok('POST', '/reports', { token: a.token, body: { about: bad.id, reason: 'Rude' } });
  await denied(404, 'GET', '/reports', { token: a.token });
  const c = await new Client(bad).open();
  const [report] = await ok('GET', '/reports', { token: boss.token });
  assert.equal(report.aboutName, 'Bad');
  await ok('POST', `/reports/${report.id}`, { token: boss.token, body: { ban: true } });
  assert.equal(await c.closed, 4001);
  await denied(401, 'GET', '/me', { token: bad.token });
  await denied(403, 'POST', '/login', { body: { name: 'Bad', password: 'correct horse' } });
});

test('a session that ends closes the connection', async () => {
  const a = await join('Ends'), c = await new Client(a).open();
  soul.store.run('UPDATE tokens SET expires = 0 WHERE user = ?', a.id);
  assert.equal(await c.closed, 4001);
  const nobody = new WebSocket(`ws://127.0.0.1:${port}/ws`);
  nobody.on('open', () => nobody.send(JSON.stringify({ t: 'hello', token: 'x'.repeat(43) })));
  assert.equal(await new Promise(done => nobody.on('close', done)), 4001);
});

test('somebody too slow to say hello is asked to try again, not signed out', async () => {
  const slow = await createSoul({ folder: mkdtempSync(path.join(tmpdir(), 'soul-slow-')), hello: 50 }), line = new WebSocket(`ws://127.0.0.1:${await slow.listen(0, '127.0.0.1')}/ws`);
  assert.equal(await new Promise(done => line.on('close', done)), 4008);
  await slow.close();
});

test('odd and hostile messages don’t hurt', async () => {
  const c = await new Client(await join('Odd')).open();
  await c.enter('club');
  for (const m of [{ t: 'constructor' }, { t: '__proto__' }, { t: 'move', x: 'no', z: null }, { t: 'chat', text: { a: 1 } }, { t: 'status', status: 7 }, { t: 'media', dawName: [] }, {}]) c.say(m);
  c.say({ t: 'time', sent: 5 });
  assert.equal((await c.next(m => m.t === 'time')).sent, 5);
  for (let i = 0; i < 400; ++i) c.say({ t: 'chat', text: 'spam' });
  assert.match((await c.next(m => m.t === 'error' && /Too fast/.test(m.error))).error, /Too fast/);
  c.socket.close();
  await denied(400, 'POST', '/login', { raw: '[1' });
  await denied(400, 'POST', '/login', { raw: '[1]' });
  await denied(413, 'POST', '/login', { raw: '"' + 'x'.repeat(200000) + '"' });
});

test('relay passwords are made fresh and run out', async () => {
  const a = await join('Relay'), { iceServers } = await ok('GET', '/ice', { token: a.token });
  assert.ok(Number(iceServers[0].username.split(':')[0]) > Date.now() / 1000 + 3600);
  assert.ok(!JSON.stringify(iceServers).includes('shh'));
});

test('everything is still there after a restart', async () => {
  const a = await join('Keep');
  await ok('PATCH', `/studios/${a.home}`, { token: a.token, body: { layout: { size: 'large', light: 'neon', items: [{ k: 'couch', x: 1, z: 99, r: 0 }, { k: 'bomb', x: 0, z: 0 }] } } });
  const { id } = await ok('POST', `/studios/${a.home}/files?name=keep.wav`, { token: a.token, raw: wav(3) });
  await soul.close();
  await start();
  const studio = await ok('GET', `/studios/${a.home}`, { token: a.token });
  assert.equal(studio.layout.size, 'large');
  assert.deepEqual(studio.layout.items, [{ k: 'couch', x: 1, z: 12, r: 0 }]);
  assert.ok((await ok('GET', `/studios/${a.home}/files/${id}`, { token: a.token })).equals(wav(3)));
});

test('leaving for good takes the account, its studios and its files', async () => {
  const a = await join('Gone'), { sha } = await ok('POST', `/studios/${a.home}/files?name=gone.wav`, { token: a.token, raw: wav(200) });
  await denied(401, 'DELETE', '/me', { token: a.token, body: { password: 'wrong' } });
  await ok('DELETE', '/me', { token: a.token, body: { password: 'correct horse' } });
  await denied(401, 'GET', '/me', { token: a.token });
  assert.ok(!readdirSync(path.join(folder, 'blobs')).includes(sha));
});
