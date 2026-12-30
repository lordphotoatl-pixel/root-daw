// Friends who are somewhere else: the way in, who may open it, what it lets through, big files in parts, and sound that goes through the server.
import test, { before, after } from 'node:test';
import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { spawn } from 'node:child_process';
import { fileURLToPath } from 'node:url';
import WebSocket from 'ws';
import { createSoul } from '../server/app.mjs';
import { Far, Names } from '../server/far.mjs';
import { numberOf } from '../server/passes.mjs';
import { Site } from './site.mjs';
import { Api, readInvite, withPin, forApp, fromApp } from '../client/api.js';

const here = path.dirname(fileURLToPath(import.meta.url)), folder = mkdtempSync(path.join(tmpdir(), 'soul-far-')), log = path.join(folder, 'log'), KEY = 'k'.repeat(32);
process.env.FAKE_TUNNEL_LOG = log; writeFileSync(log, '');
const options = { program: path.join(here, 'tunnel.mjs'), folder: path.join(folder, 'own'), mark: 'm', check: async () => true };
let soul, near, far, owner;
const wait = ms => new Promise(done => setTimeout(done, ms)), until = async (what, test_, ms = 8000) => { for (const end = Date.now() + ms; ;) { const v = await test_(); if (v) return v; assert.ok(Date.now() < end, `waited for ${what}`); await wait(25); } };
const alive = pid => { try { process.kill(pid, 0); return true; } catch { return false; } }, pids = () => readFileSync(log, 'utf8').trim().split('\n').filter(Boolean).map(l => Number(l.split(' ')[0]));
const ask = async (port, method, where, { token, body, headers } = {}) => { const res = await fetch(`http://127.0.0.1:${port}/api${where}`, { method, headers: { ...(token && { authorization: `Bearer ${token}` }), ...headers }, body: body === undefined ? undefined : body instanceof Uint8Array ? body : JSON.stringify(body) }); return { status: res.status, body: await res.json().catch(() => null) }; };
const sign = (port, name, more = {}, headers) => ask(port, 'POST', '/signup', { body: { name, password: 'correct horse', ...more }, headers });
const site = new Site();
before(async () => {
  await site.listen(); soul = await createSoul({ folder, passes: { site: site.address }, tunnel: options.program, hostKey: KEY, far: { check: options.check }, maxFile: 100e6, client: path.join(here, '..', 'client') });
  near = await soul.listen(0, '127.0.0.1'); far = await soul.farPort(); owner = (await sign(near, 'Host')).body;
});
after(async () => { await soul.close(); await site.close(); await until('every program ending', () => pids().every(p => !alive(p))); rmSync(folder, { recursive: true, force: true }); });
const invite = async (role = 'artist') => (await ask(near, 'POST', `/studios/${owner.home}/invites`, { token: owner.token, body: { role } })).body.code;

test('only the person at this computer can open the way in, and never from outside', async () => {
  const host = { 'x-soul-host': KEY };
  assert.equal((await ask(near, 'POST', '/far', { body: { on: true } })).status, 404); assert.equal((await ask(near, 'POST', '/far', { body: { on: true }, headers: { 'x-soul-host': 'k'.repeat(31) + 'x' } })).status, 404);
  assert.equal((await ask(near, 'POST', '/far', { body: { on: true }, token: owner.token })).status, 404); assert.equal((await ask(far, 'POST', '/far', { body: { on: true }, headers: host })).status, 404);
  assert.deepEqual((await ask(near, 'GET', '/ice', { token: owner.token })).body, { iceServers: [] });
  assert.equal((await ask(near, 'POST', '/far', { body: {}, headers: host })).body.state, 'off'); assert.equal((await ask(near, 'POST', '/far', { body: { on: true }, headers: host })).body.state, 'opening');
  const now = await until('the address', async () => { const r = (await ask(near, 'POST', '/far', { body: {}, headers: host })).body; return r.state === 'on' && r; });
  assert.match(now.url, /^https:\/\/made-up-\d+\.trycloudflare\.com$/); assert.equal(now.sure, true);
  const said = readFileSync(log, 'utf8'); assert.match(said, new RegExp(`--url http://127.0.0.1:${far} `), 'it leads to the door for people from outside'); assert.match(said, /--config \S*far\.yml/); assert.ok(said.includes(`HOME=${path.join(folder, 'far')}`));
  assert.match((await ask(near, 'GET', '/ice', { token: owner.token })).body.iceServers[0].urls[0], /^stun:/);
  assert.equal((await ask(near, 'POST', '/far', { body: { on: true }, headers: host })).body.url, now.url, 'asking again gives the same one');
  assert.equal((await ask(near, 'POST', '/far', { body: { on: false }, headers: host })).body.state, 'off'); await until('it ending', () => pids().every(p => !alive(p)));
});
test('from outside, nobody makes an account without an invite', async () => {
  assert.equal((await sign(far, 'Stranger')).status, 403); assert.equal((await sign(far, 'Stranger', { join: 'A'.repeat(20) })).status, 410);
  const code = await invite(), friend = await sign(far, 'Friend', { join: code }); assert.equal(friend.status, 200); assert.equal((await ask(far, 'POST', '/invites/accept', { token: friend.body.token, body: { code } })).status, 200);
  assert.equal((await ask(far, 'POST', '/guest', { body: { name: 'Ana', code } })).status, 200); assert.equal((await ask(far, 'GET', '/hello')).body.invited, true); assert.equal((await ask(near, 'GET', '/hello')).body.invited, undefined);
  const page = await fetch(`http://127.0.0.1:${far}/`); assert.equal(page.status, 200); assert.match(await page.text(), /<title>Soul/);
});
test('with Google or Discord from outside: new people need an invite, and a pass is only good for the link it was made for', async () => {
  const host = { 'x-soul-host': KEY }, p = site.someone('Farah'), last = { exp: Math.floor(Date.now() / 1000) + 300 }, pass = to => site.pass(p, to, { exp: --last.exp }), go = (port, pass, more, ip = '203.0.113.99') => ask(port, 'POST', '/pass', { body: { pass, ...more }, headers: { 'cf-connecting-ip': ip, host: 'made-up-9.trycloudflare.com', 'x-forwarded-host': 'made-up-9.trycloudflare.com' } });
  assert.equal((await go(far, pass(numberOf('https://made-up-9.trycloudflare.com')))).status, 401, 'while there is no link, nobody can have used one');
  await ask(near, 'POST', '/far', { body: { on: true }, headers: host }); const { url } = await until('the address', async () => { const r = (await ask(near, 'POST', '/far', { body: {}, headers: host })).body; return r.state === 'on' && r; }), good = numberOf(url);
  assert.equal((await go(far, pass(numberOf(`http://127.0.0.1:${near}`)))).status, 401, 'one made for this computer itself'); assert.equal((await go(near, pass(good))).status, 401, 'one made for the link, used inside');
  assert.equal((await go(far, pass(numberOf('https://made-up-9.trycloudflare.com')))).status, 401, 'what a request says about its own address means nothing');
  assert.equal((await go(far, pass(good))).status, 403); assert.equal((await go(far, pass(good), { join: 'A'.repeat(20) })).status, 410);
  const code = await invite(), into = await go(far, pass(good), { join: code }); assert.equal(into.status, 200); assert.equal(into.body.you.name, 'Farah'); assert.equal((await ask(far, 'POST', '/invites/accept', { token: into.body.token, body: { code } })).status, 200);
  const again = await go(far, pass(good)); assert.equal(again.status, 200, 'whoever has an account here needs no new invite'); assert.equal(again.body.you.id, into.body.you.id);
  await ask(near, 'POST', '/far', { body: { on: false }, headers: host }); await until('it ending', () => pids().every(x => !alive(x)));
});
test('people from outside are told apart by the address Cloudflare gives, and nobody nearer can pretend', async () => {
  const code = await invite(), from = ip => ({ 'cf-connecting-ip': ip }); let last;
  for (let i = 0; i < 8; ++i) last = await sign(far, `Far ${i}`, { join: code }, from('203.0.113.7')); assert.equal(last.status, 429);
  assert.equal((await sign(far, 'Somebody', { join: code }, from('203.0.113.8'))).status, 200);
  for (let i = 0; i < 8; ++i) last = await sign(near, `Near ${i}`, {}, from(`203.0.113.${20 + i}`)); assert.equal(last.status, 429, 'inside, that header means nothing');
});
test('when the program ends by itself the way in opens again; when it can’t, it says why', async () => {
  const one = new Far(options); one.on(1); await until('on', () => one.state === 'on'); const { url } = one, before_ = pids().length;
  process.kill(pids().at(-1)); await until('another address', () => one.state === 'on' && one.url !== url, 15000); assert.ok(pids().length > before_); one.off(); assert.equal(one.state, 'off');
  process.env.FAKE_TUNNEL = 'refused'; const two = new Far(options); two.on(1); await until('refused', () => two.state === 'off'); assert.match(two.error, /Too many links/);
  process.env.FAKE_TUNNEL = 'silent'; const three = new Far({ ...options, wait: 900 }); three.on(1); await until('giving up', () => three.state === 'off'); assert.match(three.error, /firewall/);
  delete process.env.FAKE_TUNNEL; const four = new Far({ ...options, program: path.join(here, 'nothing-here') }); four.on(1); await until('nothing there', () => four.state === 'off'); assert.ok(four.error);
});
test('an address that takes long to be found is given out with a warning, until it works', async () => {
  let works = false; const one = new Far({ ...options, pace: 20, check: async () => works }); one.on(1); await until('on', () => one.state === 'on'); const { url } = one; assert.equal(one.now.sure, false); assert.equal(one.now.looking, true);
  await wait(150); assert.equal(one.now.looking, true); await wait(5200); assert.equal(one.now.looking, true, 'it doesn’t give up'); works = true; await until('it being found', () => one.now.sure); assert.equal(one.now.looking, false); assert.equal(one.url, url); one.off();
  works = false; one.on(1); await until('on', () => one.state === 'on'); one.off(); works = true; await wait(100); assert.deepEqual(one.now, { state: 'off', url: null, error: null, sure: false, looking: false });
});
test('the servers that keep the addresses are asked first, and everybody else only where those can’t be asked', async () => {
  // Two name servers in one: what a question gets depends on who it was sent to.
  const { createSocket } = await import('node:dgram'), host = 'a-b.trycloudflare.com', asked = []; let there = false, dead = false, keeps = true;
  const words = n => Buffer.concat([...n.split('.').map(w => Buffer.concat([Buffer.from([w.length]), Buffer.from(w)])), Buffer.from([0])]), serve = async who => {
    const s = createSocket('udp4'); s.on('message', (q, from) => {
      let at = 12; const name = []; while (q[at]) { name.push(q.toString('latin1', at + 1, at + 1 + q[at])); at += q[at] + 1; } const type = q.readUInt16BE(at + 1), n = name.join('.').toLowerCase(); asked.push(`${who} ${n}`);
      if (who === 'keeper' && dead) return void s.send(Buffer.concat([q.subarray(0, 2), Buffer.from([0x81, 0x85, 0, 1, 0, 0, 0, 0, 0, 0]), q.subarray(12, at + 5)]), from.port, from.address);
      const data = type === 2 ? keeps && words('ns.keeper.test') : n === 'ns.keeper.test' ? Buffer.from([127, 0, 0, 1]) : (there || who === 'public') && Buffer.from([203, 0, 113, who === 'public' ? 8 : 9]);
      const head = Buffer.from([q[0], q[1], 0x81, data ? 0x80 : 0x83, 0, 1, 0, data ? 1 : 0, 0, 0, 0, 0]), more = data ? Buffer.concat([Buffer.from([0xc0, 12, 0, type, 0, 1, 0, 0, 0, 0, 0, data.length]), data]) : Buffer.alloc(0); s.send(Buffer.concat([head, q.subarray(12, at + 5), more]), from.port, from.address);
    }); await new Promise(done => s.bind(0, '127.0.0.1', done)); return s;
  };
  const one = await serve('public'), two = await serve('keeper'), names = () => new Names([`127.0.0.1:${one.address().port}`], two.address().port);
  try {
    const n = names(); assert.equal(await n.find(host), null); assert.ok(!asked.includes(`public ${host}`), 'nobody else hears of it before it is there'); there = true; assert.equal(await n.find(host), '203.0.113.9'); assert.ok(!asked.includes(`public ${host}`));
    dead = true; assert.equal(await n.find(host), '203.0.113.8', 'the keepers refuse'); keeps = false; assert.equal(await names().find(host), '203.0.113.8', 'the keepers are unknown');
  } finally { one.close(); two.close(); }
});
test('an address that stopped working while the computer slept is noticed when the next link is made', async () => {
  let works = true; const one = new Far({ ...options, fresh: 0, check: async () => works }); one.on(1); await until('on', () => one.state === 'on'); const { url } = one; await wait(5);
  one.on(1); await until('still on', () => one.state === 'on'); assert.equal(one.url, url); await wait(5); works = false; one.on(1); setTimeout(() => { works = true; }, 2700); await until('a new address', () => one.state === 'on' && one.url !== url, 12000); one.off();
});
test('when the server is killed, the way in closes with it', async () => {
  const data = path.join(folder, 'killed'), server = spawn(process.execPath, [path.join(here, '..', 'dist-server', 'soul-server.mjs'), '--port=0', '--client=none', `--data=${data}`, `--tunnel=${options.program}`], { stdio: ['ignore', 'pipe', 'inherit'] }); let said = ''; server.stdout.on('data', d => { said += d; });
  const port = await until('its port', () => /port (\d+)/.exec(said)?.[1]), key = readFileSync(path.join(data, 'host.key'), 'utf8'), before_ = pids().length; assert.equal((await ask(port, 'POST', '/far', { body: { on: true }, headers: { 'x-soul-host': key } })).body.state, 'opening');
  const pid = await until('the program', () => pids()[before_]); assert.ok(alive(pid)); server.kill('SIGKILL'); await until('the program ending', () => !alive(pid));
});
test('a big file goes in parts, and a part that breaks off is sent again', async () => {
  const code = await invite(), friend = (await ask(far, 'POST', '/guest', { body: { name: 'Big', code }, headers: { 'cf-connecting-ip': '198.51.100.1' } })).body; await ask(far, 'POST', '/invites/accept', { token: friend.token, body: { code } });
  const bytes = new Uint8Array(70e6).map((_, i) => i * 7 + (i >> 9)); bytes.set(Buffer.from('RIFF\0\0\0\0WAVE'));
  const api = new Api(`http://127.0.0.1:${far}`), sizes = [], steps = []; let broke = 0; api.token = friend.token;
  api.send = async (where, blob, progress) => { sizes.push(blob.size); if (sizes.length === 2 && !broke++) { await fetch(`${api.base}/api${where}`, { method: 'POST', headers: { authorization: `Bearer ${api.token}` }, body: await blob.arrayBuffer() }); throw Object.assign(new Error('gone'), { offline: true }); } progress?.(1); const r = await ask(far, 'POST', where, { token: api.token, body: new Uint8Array(await blob.arrayBuffer()) }); if (r.status !== 200) throw Object.assign(new Error(r.body.error), { status: r.status, more: r.body }); return r.body; };
  const made = await api.upload(`/studios/${owner.home}/files?name=long.wav`, new Blob([bytes]), p => steps.push(p)); assert.ok(sizes.every(s => s <= 32 * 1024 * 1024)); assert.equal(steps.at(-1), 1); assert.ok(steps.every((s, i) => !i || s >= steps[i - 1]));
  const back = new Uint8Array(await (await fetch(`${api.base}/api/studios/${owner.home}/files/${made.id}`, { headers: { authorization: `Bearer ${api.token}` } })).arrayBuffer()); assert.equal(Buffer.compare(back, bytes), 0);
  assert.equal((await ask(near, 'POST', '/parcels', { token: owner.token, body: { size: 200e6 } })).status, 413);
  const p = (await ask(near, 'POST', '/parcels', { token: owner.token, body: { size: 1000 } })).body; assert.equal((await ask(near, 'POST', `/parcels/${p.id}/parts?from=0`, { token: api.token, body: new Uint8Array(10) })).status, 404, 'somebody else’s');
  assert.equal((await ask(near, 'POST', `/parcels/${p.id}/parts?from=0`, { token: owner.token, body: new Uint8Array(500) })).body.got, 500); assert.equal((await ask(near, 'POST', `/studios/${owner.home}/files?name=a.wav&parcel=${p.id}`, { token: owner.token })).status, 400, 'not all of it is there');
});
test('sound goes through the server only between people in the same room who may hear each other', async () => {
  const people = [owner]; for (const name of ['One', 'Two', 'Three']) { const code = await invite(name === 'Three' ? 'listener' : 'artist'), g = (await ask(far, 'POST', '/guest', { body: { name, code }, headers: { 'cf-connecting-ip': `198.51.100.${10 + people.length}` } })).body; await ask(far, 'POST', '/invites/accept', { token: g.token, body: { code } }); people.push(g); }
  const lines = await Promise.all(people.map(async (p, i) => { const s = new WebSocket(`ws://127.0.0.1:${i ? far : near}/ws`), one = { s, id: p.you.id, sounds: [], said: [] }; s.on('message', (d, binary) => binary ? one.sounds.push(d) : one.said.push(JSON.parse(d))); await new Promise(done => s.on('open', done)); s.send(JSON.stringify({ t: 'hello', token: p.token })); await until('hello', () => one.said.some(m => m.t === 'welcome')); if (i !== 3) { s.send(JSON.stringify({ t: 'enter', studio: owner.home })); await until('in', () => one.said.some(m => m.t === 'room')); } return one; }));
  const [host, one, two, out] = lines, pack = (kind, ids, body) => Buffer.concat([Buffer.from([kind, ids.length]), Buffer.from(ids.join('')), Buffer.from(body)]), all = [one.id, two.id, out.id, host.id, one.id];
  host.s.send(pack(1, all, 'quiet')); await wait(150); assert.equal(one.sounds.length, 0, 'the microphone is off'); host.s.send(JSON.stringify({ t: 'media', mic: true })); host.s.send(pack(1, all, 'hello')); host.s.send(pack(2, all, 'music'));
  await until('the voice', () => one.sounds.length && two.sounds.length); await wait(150); assert.deepEqual([one, two, out, host].map(l => l.sounds.length), [1, 1, 0, 0], 'once each, nobody outside, and no music without sharing any'); assert.equal(one.sounds[0].toString('latin1'), '\x01' + host.id + 'hello');
  host.s.send(JSON.stringify({ t: 'media', mic: true, daw: true })); host.s.send(pack(2, [two.id], 'music')); await until('music', () => two.sounds.length === 2); assert.equal(one.sounds.length, 1);
  await ask(near, 'PUT', `/blocks/${one.id}`, { token: owner.token, body: {} }); host.s.send(pack(1, [one.id], 'blocked')); await wait(150); assert.equal(one.sounds.length, 1);
  for (let i = 0; i < 3000; ++i) host.s.send(pack(1, [two.id], 'x'.repeat(200))); await wait(300); assert.ok(two.sounds.length < 700, `a flood gets cut down: ${two.sounds.length}`); assert.equal(host.s.readyState, 1);
  for (const junk of [[], [1], [9, 1], [1, 200, 3], [1, 0, 5]]) host.s.send(Buffer.from(junk)); host.s.send(pack(1, [two.id], 'x'.repeat(13000))); await wait(100); assert.equal(host.s.readyState, 1); for (const l of lines) l.s.close();
});
test('with a PIN the link alone opens nothing, wrong ones are counted, and the tenth ends it', async () => {
  const make = async () => (await ask(near, 'POST', `/studios/${owner.home}/invites`, { token: owner.token, body: { role: 'artist', pin: true } })).body, from = n => ({ 'cf-connecting-ip': `203.0.113.${n}` });
  const one = await make(); assert.match(one.pin, /^\d{4}$/); const wrong = String((Number(one.pin) + 1) % 10000).padStart(4, '0'), guest = (code, n) => ask(far, 'POST', '/guest', { body: { name: 'Pin', code }, headers: from(n) });
  const seen = await ask(far, 'POST', '/invites/look', { body: { code: one.code }, headers: from(1) }); assert.equal(seen.status, 200); assert.equal(seen.body.pin, true); assert.ok(!JSON.stringify(seen.body).includes(one.pin), 'and it doesn’t say which');
  for (const code of [one.code, `${one.code}.`, `${one.code}.${wrong}`]) { const r = await guest(code, 2); assert.equal(r.status, 403, code); assert.match(r.body.error, /PIN/); }
  assert.equal((await sign(far, 'Pinless', { join: one.code })).status, 403); const into = await guest(`${one.code}.${one.pin}`, 3); assert.equal(into.status, 200);
  assert.equal((await ask(far, 'POST', '/invites/accept', { token: into.body.token, body: { code: one.code } })).status, 403); assert.equal((await ask(far, 'POST', '/invites/accept', { token: into.body.token, body: { code: `${one.code}.${one.pin}` } })).status, 200); assert.equal((await ask(far, 'POST', '/invites/accept', { token: into.body.token, body: { code: one.code } })).status, 200, 'a member isn’t asked again');
  const two = await make(), no = String((Number(two.pin) + 1) % 10000).padStart(4, '0'), said = []; for (let i = 0; i < 10; ++i) said.push(await guest(`${two.code}.${no}`, 10 + i)); assert.deepEqual(said.map(r => r.status), [...Array(9).fill(403), 410]); assert.match(said[8].body.error, /1 try left/);
  assert.equal((await guest(`${two.code}.${two.pin}`, 30)).status, 410, 'the right one is too late now');
});
test('an invite for the Soul app says the same as its link, and nothing else gets through', () => {
  const code = 'Ab_-5678901234567890', link = `https://a-b.trycloudflare.com/#pin&join=${code}`; assert.deepEqual(readInvite(link), { code, server: 'https://a-b.trycloudflare.com', pin: true }); assert.equal(fromApp(forApp('https://a-b.trycloudflare.com', code, true)), link); assert.equal(withPin(link, ' 0042 '), `${link}.0042`); assert.equal(readInvite(withPin(`${link}.1111`, '0042')).code, `${code}.0042`); assert.throws(() => withPin(link, '12'), /4 numbers/);
  assert.equal(fromApp(forApp('http://192.168.1.4:8787', code)), `http://192.168.1.4:8787/#join=${code}`);
  for (const bad of ['', null, `soulstudio://join/http/evil.example/${code}`, `soulstudio://join/file/x/${code}`, `soulstudio://join/https/a@b/${code}`, `soulstudio://join/https/a.b/../${code}`, `soulstudio://join/https/a.b/${code}?x=1`, 'soulstudio://join/https/a.b/short', `https://a.b/#join=${code}`]) assert.equal(fromApp(bad), null, String(bad));
});
test('an invite is read from a code or a whole link, and only then', () => {
  const code = 'Ab_-5678901234567890'; assert.deepEqual(readInvite(` ${code} `), { code, server: null, pin: false }); assert.deepEqual(readInvite(`https://a-b.trycloudflare.com/#join=${code}`), { code, server: 'https://a-b.trycloudflare.com', pin: false }); assert.deepEqual(readInvite(`http://192.168.1.4:8787/#join=${code}`), { code, server: 'http://192.168.1.4:8787', pin: false });
  assert.equal(readInvite(''), null); assert.equal(readInvite('https://example.com/'), null); assert.equal(readInvite('hello there'), null); assert.equal(readInvite(`javascript:alert(1)//#join=${code}`).server, null);
});
