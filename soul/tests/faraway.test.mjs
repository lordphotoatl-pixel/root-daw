// From a click on Invite to hearing each other, for a friend who is somewhere else: the real server and two real pages.
// The program that makes the address is a stand-in here, so the friend comes in by the door it leads to. faraway.net.mjs does it over the real internet.
import test, { before, after } from 'node:test';
import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdirSync, mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { createSoul } from '../server/app.mjs';
import { Companion } from './companion.mjs';

const { chromium } = createRequire(import.meta.url)('playwright'), here = path.dirname(fileURLToPath(import.meta.url)), dist = path.join(here, '..', 'dist'), folder = mkdtempSync(path.join(tmpdir(), 'soul-faraway-')), KEY = 'k'.repeat(32), pictures = process.env.PIC;
if (pictures) mkdirSync(pictures, { recursive: true });
const wait = ms => new Promise(done => setTimeout(done, ms)); let found = true, soul, browser, app, other, a, b, c, link, pin, outside;
const until = async (what, page, work, arg, ms = 20000) => { for (const end = Date.now() + ms; ;) { const v = await page.evaluate(work, arg); if (v) return v; assert.ok(Date.now() < end, `waited for ${what}: ${await page.evaluate(() => document.body.innerText.slice(0, 600))}`); await wait(60); } };
async function open(url) { const context = await browser.newContext({ permissions: ['microphone'], viewport: { width: 1360, height: 860 }, deviceScaleFactor: pictures ? 2 : 1 }), page = await context.newPage(); page.problems = []; page.on('pageerror', e => page.problems.push(e.stack)); await page.goto(url); await until('starting', page, () => window.soul?.core.state?.stage && soul.core.state.stage !== 'start'); await page.evaluate(() => { soul.app.ui.view = 'plan'; }); return page; }
const press = (page, words) => page.getByRole('button', { name: words, exact: true }).click(), see = (page, name) => pictures && page.screenshot({ path: path.join(pictures, `${name}.png`) });
/** As if two networks didn't let the computers find each other: nothing one says about a way to it ever arrives. */
const cutOff = page => page.evaluate(() => { const { mesh } = soul.core, hear = mesh.hear.bind(mesh); mesh.hear = (id, me, d) => hear(id, me, d.candidate ? { ...d, candidate: null } : d.description ? { ...d, description: { ...d.description, sdp: d.description.sdp.replace(/a=candidate.*\r\n/g, '') } } : d); });
before(async () => {
  soul = await createSoul({ folder, client: dist, tunnel: path.join(here, 'tunnel.mjs'), hostKey: KEY, far: { check: async () => found, pace: 60 } }); await soul.listen(8787, '127.0.0.1');
  browser = await chromium.launch({ ...(process.env.SOUL_BROWSER ? { channel: process.env.SOUL_BROWSER } : {}), args: ['--enable-unsafe-swiftshader', '--use-fake-device-for-media-stream', '--use-fake-ui-for-media-stream', '--autoplay-policy=no-user-gesture-required', '--disable-features=WebRtcHideLocalIpsWithMdns'] });
  app = new Companion(dist); app.host = m => m.only && !/^(127\.0\.0\.1|localhost|192\.168\.7\.7)$/.test(m.only) ? {} : { url: 'http://192.168.7.7:8787', local: 'http://127.0.0.1:8787', key: KEY }; a = await open(await app.start() + '?test');
});
after(async () => { app?.close(); other?.close(); await browser?.close(); await soul?.close(); rmSync(folder, { recursive: true, force: true }); });

test('hosting is one click, and Soul remembers it', async () => {
  await press(a, 'Make my studio'); await until('the question which server', a, () => soul.app.ui.sheet?.name === 'server'); await a.waitForTimeout(400); await see(a, '1-server'); await press(a, 'Start it');
  await until('it being used', a, () => !soul.app.ui.sheet && soul.core.state.settings.server === 'http://127.0.0.1:8787' && soul.core.state.hosting?.far);
  assert.ok(!JSON.stringify(await a.evaluate(() => soul.core.state)).includes(KEY), 'the key stays out of what other windows get');
  await a.fill('input[autocomplete=username]', 'tone'); await a.fill('input[type=password]', 'password1'); await press(a, 'Make my studio'); await until('being in', a, () => soul.core.state.room?.people.length === 1);
});
test('an invite works from anywhere unless it’s for the same network', async () => {
  await press(a, 'Invite'); await a.waitForTimeout(500); await see(a, '2-invite'); found = false; await press(a, 'Make a link'); await a.waitForTimeout(150); await see(a, '3-opening');
  link = await until('the link', a, () => document.querySelector('.sheet .link')?.textContent); assert.match(link, /^https:\/\/made-up-\d+\.trycloudflare\.com\/#pin&join=[\w-]{20}$/); pin = await a.evaluate(() => document.querySelector('.pinned b').textContent); assert.match(pin, /^\d{4}$/);
  assert.match(await a.evaluate(() => document.querySelector('.sheet').innerText), /Wait a moment before you send it/); await a.waitForTimeout(300); await see(a, '3-wait'); found = true;
  await until('it being found', a, () => /Works anywhere in the world/.test(document.querySelector('.sheet').innerText) && !/Wait a moment/.test(document.querySelector('.sheet').innerText)); await a.waitForTimeout(300); await see(a, '4-link');
  await a.selectOption('.sheet select', 'near'); await press(a, 'Make a link'); assert.match(await until('the other link', a, () => document.querySelector('.sheet .link')?.textContent), /^http:\/\/192\.168\.7\.7:8787\/#pin&join=/); await a.keyboard.press('Escape');
  outside = `http://127.0.0.1:${await soul.farPort()}`; link = `${outside}/${link.slice(link.indexOf('#'))}`;
});
test('a friend opens it in a browser, gives a name, and is in the studio', async () => {
  b = await open(link.replace('/#', '/?test#')); await see(b, '5-friend'); await until('who invited', b, () => /tone invited you to tone’s Studio/.test(document.body.innerText)); assert.equal(await b.getByText('Open in the Soul app').count(), await b.evaluate(() => /Windows NT|Macintosh/.test(navigator.userAgent)) ? 1 : 0, 'only where the app is made for');
  await b.fill('input[autocomplete=username]', 'Ana'); await press(b, 'Go in'); await until('being asked for the PIN', b, () => /has a PIN/.test(document.querySelector('[role=alert]')?.textContent)); await b.fill('.pin input', pin === '0000' ? '1111' : '0000'); await press(b, 'Go in'); await until('the wrong PIN', b, () => /not the PIN\. 9 tries left/.test(document.querySelector('[role=alert]')?.textContent)); await see(b, '5-wrong-pin');
  await b.fill('.pin input', pin); await press(b, 'Go in'); await until('both being there', b, () => soul.core.state.room?.people.length === 2);
  assert.match((await b.evaluate(() => soul.core.mesh.servers[0].urls[0])), /^stun:/); assert.match(await until('the host knowing it too', a, () => soul.core.mesh.servers[0]?.urls[0]), /^stun:/);
  for (const page of [a, b]) await until('a direct line', page, () => soul.core.mesh.ids.some(id => soul.core.mesh.direct(id))); assert.deepEqual(await a.evaluate(() => soul.core.mesh.detours), []);
});
const others = () => Math.max(0, ...Object.entries(soul.app.levels).filter(([id]) => id !== soul.core.state.me.id).map(([, l]) => l.voice));
test('when their networks keep them apart, voices go through the server, and only while they talk', async () => {
  for (const page of [a, b]) { await cutOff(page); await page.evaluate(() => { const real = navigator.mediaDevices.getUserMedia.bind(navigator.mediaDevices); navigator.mediaDevices.getUserMedia = () => real({ audio: { echoCancellation: false, noiseSuppression: false, autoGainControl: false } }); }); }
  await Promise.all([a, b].map(page => page.evaluate(() => { for (const id of soul.core.mesh.ids) soul.core.mesh.close(id); soul.core.chooseLines(); }))); const before_ = Date.now();
  for (const page of [a, b]) await until('going round', page, () => soul.core.mesh.detours.length === 1); console.log(`  after ${((Date.now() - before_) / 1000).toFixed(1)} s`);
  await a.evaluate(() => soul.core.do('mic', { on: true })); await wait(700); assert.ok(await b.evaluate(others) < 0.001, 'not before talking'); await a.evaluate(() => soul.core.do('talk', { on: true })); await until('hearing the host', b, others.toString().replace(/^/, '(') + ')() > 0.02');
  await until('their mouth moving', b, () => [...soul.app.world?.mouths ?? []].some(([id, m]) => id !== soul.core.state.me.id && m.some(v => v > 0.15)));
  await wait(3000); const s = Object.values(await b.evaluate(() => soul.core.do('stats')))[0], held = await b.evaluate(() => [...soul.core.mixer.people.values()].map(p => p.speech && [p.speech.held, p.speech.gaps]).find(Boolean)); console.log(`  ${s.state}, waits ${(held[0] * 1000).toFixed(0)} ms here, ${held[1]} gaps`); assert.equal(s.state, 'around'); assert.ok(held[0] < 0.4);
  await a.evaluate(() => soul.core.do('talk', { on: false })); await wait(700); let most = 0; for (let i = 0; i < 20; ++i) { most = Math.max(most, await b.evaluate(others)); await wait(60); } assert.ok(most < 0.002, `quiet after letting go: ${most}`);
  // A whisper is for one person: nothing leaves for anyone else.
  await b.evaluate(() => { window.pieces = 0; const f = soul.core.mixer.speech.bind(soul.core.mixer); soul.core.mixer.speech = (...x) => { ++window.pieces; f(...x); }; }); await a.evaluate(() => soul.core.do('talk', { on: true, whisper: 'somebody-els' })); await wait(700); assert.equal(await b.evaluate(() => window.pieces), 0); await a.evaluate(() => soul.core.do('talk', { on: false }));
});
test('the song from the DAW goes round the same way, whole and in its place', async () => {
  app.play(30); await a.evaluate(() => soul.core.do('settings', { musicQuality: 'high' })); await a.evaluate(() => soul.core.do('sendDaw', { source: 1 })); await until('hearing the song', b, () => Object.values(soul.app.levels).some(l => l.music > 0.02));
  await wait(1500); const gaps = () => b.evaluate(() => Math.max(...Object.values(soul.app.levels).map(l => l.gaps ?? 0))), was = await gaps(); await wait(4000); assert.equal(await gaps(), was, 'no gaps'); assert.ok(await b.evaluate(() => Object.values(soul.app.levels).some(l => l.song?.bpm === 120 && l.song.seconds > 30)));
  await a.evaluate(() => soul.core.do('stopMusic')); await until('silence', b, () => Object.values(soul.app.levels).every(l => !l.music));
});
test('when a direct way opens after all, it’s taken, and nobody is heard twice', async () => {
  for (const page of [a, b]) await page.evaluate(() => { delete soul.core.mesh.hear; }); await Promise.all([a, b].map(page => page.evaluate(() => { for (const id of soul.core.mesh.ids) soul.core.mesh.close(id); soul.core.chooseLines(); })));
  for (const page of [a, b]) await until('a direct line', page, () => soul.core.mesh.ids.some(id => soul.core.mesh.direct(id)) && !soul.core.mesh.detours.length); await a.evaluate(() => soul.core.do('talk', { on: true })); await until('hearing them', b, others.toString().replace(/^/, '(') + ')() > 0.02');
  assert.ok(await b.evaluate(() => [...soul.core.mixer.people.values()].some(p => p.voice?.source instanceof MediaStreamTrack))); await a.evaluate(() => soul.core.do('mic', { on: false }));
});
test('a friend with the Soul app pastes the whole link, and can go back to their own server after', async () => {
  other = new Companion(dist); other.settings = { settings: { server: 'http://192.168.9.9:8787' } }; other.host = () => ({}); c = await open(await other.start() + '?test'); assert.equal(await c.evaluate(() => soul.core.state.stage), 'sign-in');
  await press(c, 'Guest'); await c.getByLabel('Invite link or code').fill(link); await c.fill('.pin input', pin); await c.fill('input[autocomplete=username]', 'Ben'); await press(c, 'Go in'); await until('being there', c, () => soul.core.state.room?.people.length === 3); assert.equal(await c.evaluate(() => soul.core.state.settings.server), outside); assert.equal(await c.evaluate(() => soul.core.state.settings.before), 'http://192.168.9.9:8787');
  await c.evaluate(() => soul.app.sheet('server')); await c.waitForTimeout(300); await see(c, '6-back'); assert.ok(await c.getByRole('button', { name: 'Back to 192.168.9.9:8787' }).isVisible());
});
test('an invite clicked in the browser opens Soul with it filled in, and Soul asks before it goes there', async () => {
  // The browser's side, as on Windows: the page asks for the app by itself, once, and leaves the other two ways open.
  const context = await browser.newContext({ viewport: { width: 1360, height: 860 }, deviceScaleFactor: pictures ? 2 : 1, userAgent: 'Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/140.0.0.0 Safari/537.36' }), door = await context.newPage(), cdp = await context.newCDPSession(door), went = []; await cdp.send('Page.enable'); cdp.on('Page.frameRequestedNavigation', e => went.push(e.url)); cdp.on('Page.frameScheduledNavigation', e => went.push(e.url));
  await door.goto(link.replace('/#', '/?test#')); await door.getByText('Open in the Soul app').waitFor(); await door.waitForTimeout(600); await see(door, '7-browser'); const click = await door.getByText('Open in the Soul app').getAttribute('href'); assert.equal(click, `soulstudio://join/${outside.replace('://', '/')}/${link.slice(-20)}/pin`); assert.ok(went.includes(click), `asked for by itself: ${went}`);
  assert.equal(await door.getByText('Get Soul').getAttribute('href'), 'https://shenaiganz.com/soul'); assert.ok(await door.getByRole('button', { name: 'Go in', exact: true }).isVisible()); const once = went.filter(u => u === click).length; await door.goto(link.replace('/#', '/?test&again#')); await door.getByText('Open in the Soul app').waitFor(); await door.waitForTimeout(500); assert.equal(went.filter(u => u === click).length, once, 'not a second time'); await context.close();
  // A Mac offers it too. An iPad says it's a Mac, but has no Soul.
  for (const [touches, buttons] of [[0, 1], [5, 0]]) { const mac = await browser.newContext({ userAgent: 'Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/18.0 Safari/605.1.15' }), at = await mac.newPage(); await at.addInitScript(n => Object.defineProperty(navigator, 'maxTouchPoints', { get: () => n }), touches); await at.goto(link.replace('/#', '/?test#')); await at.getByRole('button', { name: 'Go in', exact: true }).waitFor(); assert.equal(await at.getByText('Open in the Soul app').count(), buttons, `${touches} fingers`); await mac.close(); }
  // The app's side: closed until then, so the invite waits for the page.
  const d = new Companion(dist); d.settings = { settings: { server: 'http://192.168.9.9:8787' } }; d.host = () => ({}); d.invited = click; const e = await open(await d.start() + '?test'), asked = []; e.on('request', r => r.url().startsWith(outside) && asked.push(r.url()));
  await until('the question', e, () => soul.app.ui.sheet?.name === 'invited'); await e.waitForTimeout(500); await see(e, '8-app'); assert.deepEqual(asked, [], 'nothing goes there before a click'); assert.match(await e.evaluate(() => document.querySelector('.sheet').innerText), /Only go in if you know who sent it/);
  await e.fill('.pin input', pin === '0000' ? '1111' : '0000'); await e.locator('.sheet').getByRole('button', { name: 'Go in' }).click(); await until('the wrong PIN', e, () => /not the PIN/.test(document.querySelector('.sheet [role=alert]')?.textContent)); await see(e, '9-app-wrong'); await e.fill('.pin input', pin); await e.locator('.sheet').getByRole('button', { name: 'Go in' }).click();
  await until('only a name being left to give', e, () => !soul.app.ui.sheet && document.querySelector('input[autocomplete=username]') && !document.querySelector('.pin')); await see(e, '10-app-name'); await e.fill('input[autocomplete=username]', 'Cleo'); await press(e, 'Go in'); await until('being in', e, () => soul.core.state.room?.studio.name === 'tone’s Studio'); await see(e, '11-app-in');
  // While Soul is open: the same question, over whatever is there. Something else is left alone.
  d.invite(click.replace('/pin', '')); await until('the question again', e, () => soul.app.ui.sheet?.name === 'invited'); await e.keyboard.press('Escape'); await e.evaluate(() => soul.app.sheet(null)); d.invite('soulstudio://join/http/evil.example/' + 'a'.repeat(20)); await wait(500); assert.equal(await e.evaluate(() => soul.app.ui.sheet), null); assert.deepEqual(e.problems, []); await e.context().close(); d.close();
});
test('going to a friend’s studio and back keeps you signed in at both; Soul opens with the server running', async () => {
  const home = 'http://127.0.0.1:8787'; await a.evaluate(url => soul.core.do('server', { url }), outside); await until('the first screen', a, () => soul.core.state.stage === 'sign-in'); await a.evaluate(url => soul.core.do('server', { url }), home); assert.equal(await until('being back', a, () => soul.core.state.me?.name), 'tone');
  // An older Soul kept the address in the network, and that had the account too.
  const { tokens, settings } = app.settings; app.settings = { token: tokens[home], settings: { ...settings, server: 'http://192.168.7.7:8787' } }; await a.close(); a = await open(app.url + '?test'); assert.equal(await until('being signed in', a, () => soul.core.state.me?.name), 'tone'); assert.equal(await a.evaluate(() => soul.core.state.settings.server), home); assert.equal(await a.evaluate(() => soul.core.state.hosting.far), true);
  await until('it being saved', a, () => true); for (const page of [a, b, c]) assert.deepEqual(page.problems, []);
});
