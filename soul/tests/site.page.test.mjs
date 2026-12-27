// Google and Discord sign-in on the screens, with a stand-in for the website: getting in, joining it to an account that was there, requests, and being let into a friend's studio far away.
import test, { before, after } from 'node:test';
import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { fileURLToPath } from 'node:url';
import { createSoul } from '../server/app.mjs';
import { Companion } from './companion.mjs';
import { launch } from './browser.mjs';
import { look } from './look.mjs';
import { Site, appSide } from './site.mjs';

const here = path.dirname(fileURLToPath(import.meta.url)), dist = path.join(here, '..', 'dist'), root = mkdtempSync(path.join(tmpdir(), 'soul-site-')), KEY = 'k'.repeat(32), PICTURES = process.env.SOUL_PICTURES, site = new Site(), open = [], rest = ms => new Promise(done => setTimeout(done, ms)); let browser;
const until = async (what, check, ms = 12000) => { for (const end = Date.now() + ms; ;) { const v = await check(); if (v) return v; if (Date.now() > end) { for (const o of open) console.log(o.name, JSON.stringify(await o.page.run(() => ({ me: soul.app.state.me, stage: soul.app.state.stage, busy: soul.app.ui?.busy, text: document.body.innerText.slice(0, 500), fields: [...document.querySelectorAll('input')].map(i => [i.name, i.type, i.value.length, i.validity.valid]) }))), o.page.problems); if (PICTURES) for (const o of open) await o.page.picture(`${PICTURES}/stuck-${o.who.name}.png`); assert.fail(`waited for ${what}`); } await rest(60); } };
before(async () => { await site.listen(); browser = await launch(); });
after(async () => { await browser.close(); for (const o of open) { o.app.close(); await o.soul.close(); } await site.close(); rmSync(root, { recursive: true, force: true }); });

/** Somebody's computer: the Soul app, with a server of its own that it starts when it's asked to. */
async function computer(name, via = 'discord') {
  const soul = await createSoul({ folder: path.join(root, name), passes: { site: site.address }, client: dist, tunnel: path.join(here, 'tunnel.mjs'), hostKey: KEY, far: { check: async () => true } }), local = `http://127.0.0.1:${await soul.listen(0, '127.0.0.1')}`, app = new Companion(dist), who = site.someone(name, via);
  app.host = () => ({ local, url: local, key: KEY }); app.site = appSide(site, who); const page = await browser.page(`${await app.start()}?test`, { width: 1360, height: 860 }), c = { name, soul, local, far: await soul.farPort(), app, who, page }; open.push(c);
  c.run = (code, ...a) => page.run(typeof code === 'string' ? new Function(`return ${code}`) : code, ...a); /* the window's own three dots are small on purpose */ c.press = words => until(`${name} being able to press “${words}”`, () => page.run(w => { const all = [...document.querySelectorAll('button')].filter(b => b.offsetParent && b.textContent.trim() === w); return all.length === 1 && !all[0].disabled; }, words)).then(() => page.run(w => { const all = [...document.querySelectorAll('button')].filter(b => b.offsetParent && b.textContent.trim() === w); if (all.length !== 1) throw new Error(`${all.length} buttons say ${w}: ${[...document.querySelectorAll('button')].filter(b => b.offsetParent).map(b => b.textContent).join('|')}`); all[0].click(); }, words));
  c.says = words => until(`${name} seeing “${words}”`, () => page.run(w => document.body?.innerText.includes(w), words)); c.picture = async n => { for (const w of (await page.run(look)).filter(w => !/13 by 13/.test(w))) assert.fail(`${n}: ${w}`); if (PICTURES) await page.picture(`${PICTURES}/${n}.png`); };
  c.type = (name_, value) => until(`${name} having a field ${name_}`, () => page.run((n, v) => { const el = document.querySelector(`input[name="${n}"]`) ?? [...document.querySelectorAll('label.field')].find(l => l.textContent.trim().startsWith(n))?.querySelector('input'); if (!el) return false; el.value = v; el.dispatchEvent(new Event('input', { bubbles: true })); el.dispatchEvent(new Event('change', { bubbles: true })); return true; }, name_, value));
  await c.says('Welcome to Soul'); await c.run('void setInterval(() => soul.core.site.now.in && soul.core.site.list(), 700)'); return c;
}
const finish = c => until('the app waiting for the browser', () => c.app.site.finish).then(f => { c.app.site.finish = null; f(); });
/** The made-up link leads to that friend's door for people from outside. */
const reach = (c, url, to) => c.run((url, to) => { const go = u => String(u).replace(url, `http://127.0.0.1:${to}`).replace(url.replace('https', 'wss'), `ws://127.0.0.1:${to}`), ask = window.fetch, Socket = window.WebSocket; window.fetch = (u, o) => ask(go(u), o); window.WebSocket = class extends Socket { constructor(u) { super(go(u)); } }; }, url, to);
let ana, nova;

test('one press, and there is a studio on this computer', async () => {
  ana = await computer('Ana'); await ana.says('Continue with Google'); await ana.picture('sign-in'); await ana.press('Continue with Discord'); await ana.says('Finish in your browser'); await ana.picture('waiting');
  await ana.press('Go back'); await ana.says('Continue with Google'); assert.equal(await ana.run('soul.app.state.me'), null);
  await ana.press('Continue with Discord'); await finish(ana); await until('being in', () => ana.run('soul.app.state.stage === "in" && soul.app.room?.studio.name === "Ana’s Studio"')); assert.equal(await ana.run('soul.app.state.me.via'), 'discord');
  await ana.run('soul.app.go("settings")'); await ana.says('Signed in with Discord'); await ana.picture('settings');
  // Another page opened while a room is still loading its files stays open.
  await ana.run(async () => { const { app, core } = soul, id = app.room.studio.id; await core.do('leave'); while (app.room) await new Promise(r => setTimeout(r, 20)); app.go('home'); const real = core.loadDesk, there = new Promise(done => core.on('entered', w => w && done())); core.loadDesk = async function () { app.go('settings'); await new Promise(r => setTimeout(r, 300)); return real.call(this); }; app.enter(id); await there; core.loadDesk = real; });
  assert.equal(await ana.run('soul.app.ui.page'), 'settings'); await ana.run('soul.app.go("home")'); await ana.run('soul.app.go("settings")');
  assert.ok(!JSON.stringify(await ana.run('soul.app.state')).includes([...site.tokens.keys()][0]), 'the page never has the login');
});
test('a name from Google can be picked, and a studio that was there before is joined to it', async () => {
  nova = await computer('Player 3691', 'google'); await nova.press('Name and password'); await nova.says('Make my studio'); await nova.run(async url => { await soul.core.do('server', { url }); }, nova.local); await nova.type('Name', 'Nova'); await nova.type('Password', 'correct horse'); await nova.press('Make my studio');
  await until('an account the old way', () => nova.run('soul.app.state.stage === "in"')); const id = await nova.run('soul.app.state.me.id'); await nova.run('soul.core.do("logout")');
  await nova.says('Continue with Google'); await nova.press('Continue with Google'); await finish(nova); await nova.says('What do people call you?'); await nova.picture('new-here');
  await nova.press('Sign in with its password'); await nova.type('Name', 'Nova'); await nova.type('Password', 'correct horse'); await nova.run(() => document.querySelector('.welcome form').requestSubmit()); await until('the same account', () => nova.run(id => soul.app.state.me?.id === id && soul.app.state.me.via === 'google', id));
  await nova.run('soul.core.do("logout")'); await nova.says('Continue as Player 3691'); await nova.press('Continue as Player 3691'); await until('in with one press', () => nova.run(id => soul.app.state.me?.id === id, id));
  await nova.run('soul.app.go("settings")'); await nova.says('The name your friends see'); await nova.type('The name your friends see', 'Ana'); await nova.says('Somebody already has that name.'); await nova.type('The name your friends see', 'Nova'); await until('the new name', () => nova.who.name === 'Nova');
});
test('a request, a friend, a knock, and in', async () => {
  await nova.run('soul.app.go("friends")'); await nova.says('Find somebody'); await nova.type('who', 'ana'); await nova.press('Send request'); await nova.says('Asked: ana');
  await ana.run('soul.app.go("friends")'); await ana.says('Wants to be friends'); await ana.picture('request'); await ana.press('Accept'); await until('friends', () => nova.run('soul.app.state.site.friends.length === 1'));
  assert.equal(await nova.run('soul.app.state.site.friends[0].place'), null, 'nobody sees where Ana is before Ana wants that');
  await ana.run(() => document.querySelector('.known-all input[type=checkbox]').click()); await until('the way in', () => ana.run('soul.app.state.site.shared && !!soul.app.state.hosting.open')); const url = await ana.run('soul.app.state.hosting.open'); await reach(nova, url, ana.far);
  await nova.says('In Ana’s Studio'); assert.ok(!JSON.stringify(await nova.run('soul.app.state')).includes(url), 'and nobody has the address before being let in'); await nova.picture('friends');
  await nova.press('Ask to join'); await ana.says('Nova wants to come into your studio'); await ana.says('Wants to come into your studio'); await ana.picture('knock'); await ana.run(() => [...document.querySelectorAll('.known-all button')].find(b => b.textContent === 'Let in').click());
  await nova.says('Ana let you in'); await nova.picture('let-in'); await nova.run(() => [...document.querySelectorAll('.known-all button')].find(b => b.textContent === 'Go in').click()); await until('both in one room', () => nova.run('soul.app.room?.studio.name === "Ana’s Studio" && soul.app.room.people.length === 2'));
  assert.equal(await nova.run('soul.app.state.me.name'), 'Nova'); assert.equal(await nova.run('soul.app.state.me.guest ?? false'), false); assert.equal(site.asked.filter(a => a.do === 'pass').every(a => /^[0-9a-f]{64}$/.test(a.server)), true);
  await nova.run(url => soul.core.do('server', { url }), nova.local); await until('home again', () => nova.run('soul.app.state.stage === "in" && soul.app.state.studios.some(s => s.name === "Nova’s Studio")'));
});
test('not now, blocked, requests off, and signed out', async () => {
  await nova.run('soul.app.go("friends")'); await nova.press('Remove'); await until('no longer friends', () => site.ties.length === 0); await nova.type('who', 'Ana'); await nova.press('Send request'); await ana.says('Wants to be friends'); await ana.press('Block'); await ana.says('Unblock'); await nova.type('who', 'Ana'); await nova.press('Send request'); await rest(500); assert.equal(site.ties.filter(t => t.what === 'ask').length, 0);
  await ana.press('Unblock'); await until('unblocked', () => site.ties.length === 0); await ana.run('soul.app.go("settings")'); await ana.run('soul.core.do("siteDo", { do: "settings", asks: "off" })'); assert.equal(ana.who.asks, 'off');
  await nova.run('soul.app.go("settings")'); await nova.press('Sign out of Google'); await nova.says('Add Google'); assert.equal(await nova.run('soul.app.state.stage'), 'in', 'the account here stays open'); assert.equal([...site.tokens.values()].includes(nova.who), false);
  assert.deepEqual([...nova.page.problems, ...ana.page.problems], []);
});
test('before the website offers it, everything is as it was; and whoever isn’t a member is told', async () => {
  site.open = false; const c = await computer('Cy'); await c.says('Make my studio'); assert.equal(await c.run(() => document.body.innerText.includes('Google')), false); await c.picture('without');
  site.open = true; site.member = false; const d = await computer('Dee'); await d.press('Continue with Google'); await finish(d); await d.says('members who signed the agreement'); await d.picture('not-a-member'); site.member = true;
});
