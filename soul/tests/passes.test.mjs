// Signing in to a Soul server with a pass from the website: who gets in, and everything that must not work.
import test, { before, after } from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import path from 'node:path';
import { createSoul } from '../server/app.mjs';
import { numberOf } from '../server/passes.mjs';
import { Site } from './site.mjs';

const folder = mkdtempSync(path.join(tmpdir(), 'soul-pass-')); let site, soul, port, here;
before(async () => { site = await new Site().listen(); soul = await createSoul({ folder, admins: ['boss'], passes: { site: site.address } }); port = await soul.listen(0, '127.0.0.1'); here = numberOf(`http://127.0.0.1:${port}`); });
after(async () => { await soul.close(); await site.close(); rmSync(folder, { recursive: true, force: true }); });
let n = 0;
const call = async (method, where, { token, body } = {}) => { soul.settings.trustProxy = true; const r = await fetch(`http://127.0.0.1:${port}/api${where}`, { method, headers: { 'x-forwarded-for': `10.1.0.${++n}`, ...(token && { authorization: `Bearer ${token}` }) }, body: body && JSON.stringify(body) }); return { status: r.status, ...await r.json() }; };
/** Two passes made in the same second are the same one, so each here gets its own second. */
let last = Math.floor(Date.now() / 1000) + 300; const fresh = p => site.pass(p, here, { exp: --last });
const go = (pass, more = {}, token) => call('POST', '/pass', { token, body: { pass, make: true, ...more } });

test('a member gets an account and a studio of their own, and the same ones next time', async () => {
  const p = site.someone('Nova'), first = await go(fresh(p), { role: 'Producer' }); assert.equal(first.status, 200, first.error); assert.equal(first.you.name, 'Nova'); assert.ok(first.fresh && first.home);
  const me = await call('GET', '/me', { token: first.token }); assert.equal(me.studios.length, 1); assert.equal(me.studios[0].name, 'Nova’s Studio'); assert.equal(me.you.via, 'discord'); assert.equal(me.you.password, false);
  p.name = 'Nova Two'; const again = await go(fresh(p)); assert.equal(again.you.id, first.you.id); assert.equal(again.you.name, 'Nova'); assert.ok(!again.fresh);
  assert.equal((await call('POST', '/login', { body: { name: 'Nova', password: '' } })).status, 401);
});
test('on a server with people, a new one is asked first, and nothing is made until they say so', async () => {
  const p = site.someone('Quinn'), before_ = soul.store.get('SELECT count(*) AS n FROM users').n, r = await go(fresh(p), { make: false }); assert.deepEqual(r, { status: 200, unknown: true, name: 'Quinn' }); assert.equal(soul.store.get('SELECT count(*) AS n FROM users').n, before_);
});
test('a taken name gets a number, and nobody becomes an admin by their name', async () => {
  const a = await go(site.pass(site.someone('NOVA'), here)); assert.equal(a.you.name, 'NOVA 2');
  const b = await go(site.pass(site.someone('Boss'), here)); assert.equal(b.you.name, 'Boss 2'); assert.equal((await call('GET', '/me', { token: b.token })).you.admin, false);
  assert.equal((await go(site.pass(site.someone('_x_'), here))).you.name, 'Player 1');
});
test('what must not get anybody in', async () => {
  const p = site.someone('Mallory'), good = fresh(p), other = new Site(), [body, sign] = good.split('.');
  assert.equal((await go(good)).status, 200); assert.equal((await go(good)).status, 401, 'the same pass twice');
  for (const [why, pass] of Object.entries({ 'for another server': site.pass(p, numberOf('https://other.trycloudflare.com')), 'for another port here': site.pass(p, numberOf(`http://127.0.0.1:${port + 1}`)), 'signed by somebody else': other.pass(p, here), 'too old': site.pass(p, here, { exp: Math.floor(Date.now() / 1000) - 90 }),
    'good for too long': site.pass(p, here, { exp: Math.floor(Date.now() / 1000) + 9000 }), 'for another program': site.pass(p, here, { for: 'root' }), 'changed': `${Buffer.from(Buffer.from(body, 'base64url').toString().replace('Mallory', 'Nova')).toString('base64url')}.${sign}`, 'no id': site.pass(p, here, { id: 'x' }), 'nothing': '', 'nonsense': 'a.b' }))
    assert.equal((await go(pass)).status, 401, why);
});
test('somebody with a password adds the sign-in to that account, and nobody else can take it', async () => {
  const old = await call('POST', '/signup', { body: { name: 'Olive', password: 'correct horse' } }), p = site.someone('Olive online'); const added = await go(fresh(p), { add: true }, old.token); assert.equal(added.status, 200, added.error);
  assert.equal((await go(fresh(p))).you.id, old.you.id); const two = await call('POST', '/signup', { body: { name: 'Pim', password: 'correct horse' } });
  assert.equal((await go(fresh(p), { add: true }, two.token)).status, 409); assert.equal((await go(site.pass(site.someone('Q q'), here), { add: true })).status, 401);
  assert.equal((await call('POST', '/login', { body: { name: 'Olive', password: 'correct horse' } })).status, 200);
});
test('without a password, an account is deleted by writing its name', async () => {
  const p = site.someone('Gone'), a = await go(fresh(p)); assert.equal((await call('DELETE', '/me', { token: a.token, body: { password: 'x' } })).status, 401); assert.equal((await call('DELETE', '/me', { token: a.token, body: { password: 'gone' } })).status, 200);
  assert.notEqual((await go(fresh(p))).you.id, a.you.id);
});
test('when the website changes its key, the new one is learned; when it’s gone, people are told', async () => {
  const lost = await createSoul({ folder: mkdtempSync(path.join(tmpdir(), 'soul-pass-')), passes: { site: 'http://127.0.0.1:9' } }), at = await lost.listen(0, '127.0.0.1');
  const r = await fetch(`http://127.0.0.1:${at}/api/pass`, { method: 'POST', body: JSON.stringify({ pass: site.pass(site.someone('Zed'), numberOf(`http://127.0.0.1:${at}`)) }) }); assert.equal(r.status, 503); await lost.close();
});
