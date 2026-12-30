// The whole way: the real plugin in a small DAW, the real Soul app, its page, a real server, and someone else in a browser.
// SOUL_BUILD is the folder that native/ was built in. On Linux it needs a display, such as xvfb-run.
import test, { before, after } from 'node:test';
import assert from 'node:assert/strict';
import path from 'node:path';
import { spawn, spawnSync } from 'node:child_process';
import { existsSync, mkdirSync, mkdtempSync, readdirSync, readFileSync, renameSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { lookup, Resolver } from 'node:dns/promises';
import { homedir, tmpdir } from 'node:os';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { createSoul } from '../server/app.mjs';
import { song } from './companion.mjs';
import { steer } from './steer.mjs';
import { Root } from './root.mjs';
import { Site } from './site.mjs';

const { chromium } = createRequire(import.meta.url)('playwright');
const here = path.dirname(fileURLToPath(import.meta.url)), dist = path.join(here, '..', 'dist'), folder = mkdtempSync(path.join(tmpdir(), 'soul-native-')), windows = process.platform === 'win32', mac = process.platform === 'darwin';
const find = name => { const all = readdirSync(process.env.SOUL_BUILD, { recursive: true }).filter(f => path.basename(f) === name && !f.includes('CMakeFiles') && !f.includes('.vst3') && !f.includes('.component') && statSync(path.join(process.env.SOUL_BUILD, f)).isFile()); assert.ok(all.length, `${name} isn’t built`); return path.join(process.env.SOUL_BUILD, all[0]); };
// On Windows and a Mac both programs go by the person's real folder, whatever HOME says, so there Soul has to find Root's note by itself.
const usual = (mac || windows) && !!process.env.SOUL_ROOT;
const note = usual ? path.join(...(mac ? [homedir(), 'Library', 'Application Support'] : [process.env.APPDATA]), 'Shenaniganz', 'Root', 'remote.json') : path.join(folder, ...(process.env.SOUL_ROOT ? ['.config', 'Shenaniganz', 'Root'] : ['root']), 'remote.json');
const site = await new Site().listen(), opened = path.join(folder, 'opened'); site.open = false;      // a stand-in for the website, which offers nothing until its own test
const env = { ...process.env, SOUL_ONCE: '1', SOUL_SITE: site.address, SOUL_BROWSER_TO: opened, SOUL_LINK: `test${process.pid}`, SOUL_FOLDER: path.join(folder, 'settings'), ...(usual ? {} : { SOUL_ROOT_NOTE: note }), HOME: windows ? process.env.HOME : folder, ...(process.env.SOUL_APP_BINARY ? {} : { SOUL_NODE: process.execPath, SOUL_SERVER: path.join(here, '..', 'dist-server', 'soul-server.mjs') }), ...(mac ? { SOUL_STEER: '9334' } : {}) };
/** The program as a Mac installs it, when that's what is being tried. */
const bundle = mac && process.env.SOUL_WEBVIEW && /^(.*\.app)\/Contents\//.exec(process.env.SOUL_APP_BINARY ?? '')?.[1];
let soul, server, browser, app, daw, a, b, inner, now = {};
const heard = [];
const FAR_WAIT = Number(process.env.SOUL_FAR_WAIT) || 120000, wait = ms => new Promise(done => setTimeout(done, ms));
const until = async (what, test_, ms = 20000) => { for (const end = Date.now() + ms; ;) { const v = await test_(); if (v) return v; if (Date.now() > end) throw new Error(`${what} didn’t happen. The DAW says ${JSON.stringify(now)}`); await wait(80); } };
/** Nothing here may wait forever: a question to a page that gets no answer is a failure that says which one it was. */
const within = (what, ms, promise) => { let timer; return Promise.race([promise, new Promise((_, fail) => { timer = setTimeout(() => { look(what); fail(new Error(`No answer within ${ms / 1000} s: ${what}. The DAW says ${JSON.stringify(now)}`)); }, ms); })]).finally(() => clearTimeout(timer)); };
const run = (page, name, args) => page.evaluate(([n, x]) => soul.core.do(n, x).then(v => v ?? null), [name, args]);
/** If something hangs that nobody thought of, what was said until then is still worth having. */
setTimeout(() => { look('This took far too long'); console.log('Stopped after far too long'); app?.kill(); daw?.kill(); process.exit(1); }, 480000 + FAR_WAIT).unref();
let looked = false;
/** Once: a picture of the screen and what is open on it. */
function look(why) {
  if (mac && !looked) { looked = true; const to = path.join(here, '..', '..', 'Soul-window-missing.png'); spawnSync('screencapture', ['-x', to]); console.log(`  ${why}: see ${to}`); }
  if (!windows || looked) return; looked = true;
  const said = spawnSync('pwsh', ['-File', path.join(here, 'screen.ps1'), path.join(here, '..', '..', 'Soul-window-missing.png')], { encoding: 'utf8', timeout: 30000 }); console.log(`  ${why}\n${said.stdout}${said.stderr}`);
}
const startApp = (args = []) => { const p = spawn(process.env.SOUL_APP_BINARY || find(windows ? 'Soul.exe' : 'Soul'), args, { env, stdio: ['ignore', 'pipe', 'pipe'] }); p.stdout.pipe(process.stdout, { end: false }); p.stderr.pipe(process.stderr, { end: false }); return p; };
async function open(url, page) {
  const inside = !!page; page ??= await (await browser.newContext({ permissions: ['microphone'], viewport: { width: 1200, height: 760 } })).newPage();
  const ask = page.evaluate.bind(page); page.evaluate = (f, x) => within(`${inside ? 'the app’s window' : 'a browser'}: ${String(f).slice(0, 160)} ${JSON.stringify(x ?? '').slice(0, 120)}`, 45000, ask(f, x));
  page.problems = []; page.on('pageerror', e => page.problems.push(e.stack));
  if (!inside) await page.goto(url); await until('starting', () => page.evaluate(() => window.soul?.core.state?.stage && soul.core.state.stage !== 'start')); await page.evaluate(() => { soul.app.ui.view = 'plan'; });
  return page;
}

/** The app's own window: with SOUL_WEBVIEW the page inside it, otherwise the same address in a browser. */
async function openApp() {
  let wrong;
  if (!process.env.SOUL_WEBVIEW) return open(`${now.url}?test`);
  // On a Mac nothing can take hold of a page inside an app, so Soul itself runs what the test asks in it.
  if (mac) return open(null, await steer(9334));
  const page = await until('the app’s window', async () => {
    try {
      inner = await chromium.connectOverCDP('http://127.0.0.1:9333', { timeout: 10000 }); const pages = inner.contexts()[0].pages(), found = pages.find(p => p.url().startsWith(now.url));
      if (!found) { wrong = `it shows ${JSON.stringify(pages.map(p => p.url()))}`; await inner.close(); } return found;
    } catch (e) { wrong = e.message; return null; }
  }, 40000).catch(e => {
    look('no window');
    throw new Error(`${e.message}\nLast seen: ${wrong}. The app ${app.exitCode === null ? 'is running' : `ended with ${app.exitCode}`}.`);
  });
  return open(null, page);
}

before(async () => {
  soul = await createSoul({ folder: path.join(folder, 'server'), client: dist }); server = `http://127.0.0.1:${await soul.listen(0, '127.0.0.1')}`;
  daw = spawn(find(windows ? 'SoulTests.exe' : 'SoulTests'), ['--host', `--seconds=${420 + Math.round(FAR_WAIT / 1000)}`, `--rate=${process.env.SOUL_RATE ?? 48000}`, `--block=${process.env.SOUL_BLOCK ?? 512}`], { env });
  let rest = ''; daw.stdout.on('data', d => { rest += d; for (let i; (i = rest.indexOf('\n')) >= 0; rest = rest.slice(i + 1)) try { now = JSON.parse(rest.slice(0, i)); heard.push(now); } catch { /* something else it said */ } }); daw.stderr.on('data', d => process.stderr.write(d));
  await until('the DAW starting', () => 'app' in now); assert.equal(now.app, false);
  app = startApp();
  await until('the app and the plugin finding each other', () => now.app && now.url);
  browser = await chromium.launch({ ...(process.env.SOUL_BROWSER ? { channel: process.env.SOUL_BROWSER } : {}), args: ['--enable-unsafe-swiftshader', '--use-fake-device-for-media-stream', '--use-fake-ui-for-media-stream', '--autoplay-policy=no-user-gesture-required', '--disable-features=WebRtcHideLocalIpsWithMdns'] });
  a = await openApp();
});
after(async () => {
  daw?.kill(); app?.kill();
  for (const [what, close] of [['the app’s window', () => inner?.close()], ['the browser', () => browser?.close()], ['the server', () => soul?.close()]]) await within(`closing ${what}`, 10000, Promise.resolve(close())).catch(e => console.log(`  ${e.message}`));
  await site.close(); await wait(300); try { rmSync(folder, { recursive: true, force: true, maxRetries: 5 }); } catch (e) { console.log(`  ${e.message}`); }
  setTimeout(() => process.exit(), 5000).unref();
});

test('the app answers its own page and nobody else', async () => {
  const u = new URL(now.url), get = (url, headers = {}) => fetch(url, { headers }).then(r => r.status);
  assert.equal(await get(now.url), 200); assert.equal(await get(`${u.origin}/index.html`), 404); assert.equal(await get(`${u.origin}/${'x'.repeat(48)}/index.html`), 404); assert.equal(await get(new URL('../../etc/passwd', now.url)), 404); assert.equal(await get(new URL('out/nothing', now.url)), 404);
  assert.equal((await fetch(new URL('in?project=x&name=y', now.url), { method: 'POST', body: 'x', headers: { origin: 'http://evil.example' } })).status, 403);
  const { WebSocket } = createRequire(import.meta.url)('ws'), knock = (url, origin) => new Promise(done => { const w = new WebSocket(url, { origin }); w.on('open', () => { w.close(); done('open'); }); w.on('error', () => done('refused')); });
  assert.equal(await knock(now.url.replace('http', 'ws').replace('index.html', 'bridge'), 'http://evil.example'), 'refused'); assert.equal(await knock(`ws://${u.host}/wrong/bridge`, u.origin), 'refused');
});
test('the first time: nobody has a server, so Soul asks, and runs one on this computer', async () => {
  const press = name => within(name, 20000, a.getByRole('button', { name, exact: true }).first().click());
  await press('Make my studio'); await until('the question which server', () => a.evaluate(() => soul.app.ui.sheet?.name === 'server')); await press('Start it'); await until('the server being used', () => a.evaluate(() => /:8787$/.test(soul.core.state.settings.server) && !soul.app.ui.sheet)).catch(async e => { throw new Error(`${e.message}\nThe window says: ${await a.evaluate(() => document.querySelector('.sheet')?.innerText)}`); });
});
test('Google or Discord: the browser opens, the app keeps the login to itself, and the server here lets that person in', async () => {
  const press = name => within(name, 20000, a.getByRole('button', { name, exact: true }).first().click()), who = site.someone('Nova'), says = words => until(`“${words}”`, () => a.evaluate(w => document.body.innerText.includes(w), words)), kept = path.join(folder, 'settings', 'site.dat');
  const page = async () => { const url = await until('the browser opening', () => existsSync(opened) && readFileSync(opened, 'utf8')); rmSync(opened); return url; };
  site.open = true; await a.evaluate(() => soul.core.site.look()); await press('Continue with Discord'); const first = await page(), door = new URL(first).searchParams.get('port'); await says('Finish in your browser');
  await press('Go back'); await says('Continue with Google'); await until('its door closing', () => fetch(`http://127.0.0.1:${door}/`).then(() => false, () => true)); assert.equal(existsSync(kept), false);
  await press('Continue with Discord'); const url = await page(), port = new URL(url).searchParams.get('port');
  assert.equal((await fetch(`http://127.0.0.1:${port}/favicon.ico`)).status, 404); assert.match(await (await fetch(`http://127.0.0.1:${port}/?code=${'x'.repeat(32)}`)).text(), /didn't work/, 'a made-up code gets nobody in, and the door stays open for the real one');
  assert.match(await site.browse(url, who), /You're signed in/); await until('being in', () => a.evaluate(() => soul.core.state.stage === 'in')); assert.equal(await a.evaluate(() => soul.core.state.me.name), 'Nova'); assert.equal(await a.evaluate(() => soul.core.state.me.via), 'discord');
  const [token] = [...site.tokens.keys()]; assert.equal(await a.evaluate(t => JSON.stringify([soul.core.state, soul.core.tokens]).includes(t), token), false); assert.ok(existsSync(kept)); if (!windows) assert.equal(statSync(kept).mode & 0o077, 0, 'only this person can read it');
  await until('the list', () => a.evaluate(() => soul.core.state.site.me?.name === 'Nova')); await assert.rejects(a.evaluate(() => soul.core.bridge.ask('site', { do: 'anything' })), /too old/);
  await run(a, 'siteOut'); assert.equal(existsSync(kept), false); await until('the website forgetting it', () => site.tokens.size === 0); await run(a, 'logout'); site.open = false; await a.evaluate(() => soul.core.site.look()); await says('Make my studio');
});
// SOUL_FAR=1 is over the real internet: the link leads out to Cloudflare and back to this computer.
test('a friend from anywhere comes in through the link, is heard, and hears the DAW, also when there’s no direct line', { skip: !process.env.SOUL_FAR }, async () => {
  const press = (page, name) => within(name, 20000, page.getByRole('button', { name, exact: true }).first().click()), signs = page => page.evaluate(() => soul.core.state.room?.people.length === 2);
  const { home } = await run(a, 'signup', { name: 'host', password: 'password1', role: 'Engineer' }); await run(a, 'enter', { studio: home }); await until('being in', () => a.evaluate(() => soul.core.state.room?.people.length === 1 && !!soul.core.state.desk)); assert.equal(await a.evaluate(() => soul.core.state.hosting?.far), true);
  const asked = Date.now(); await press(a, 'Invite'); await press(a, 'Make a link'); const link = await until('the link', () => a.evaluate(() => { const { sheet } = soul.app.ui; if (sheet?.wrong) throw new Error(sheet.wrong); return document.querySelector('.sheet .link')?.textContent; }), 120000);
  assert.match(link, /^https:\/\/[a-z0-9-]+\.trycloudflare\.com\/#pin&join=[\w-]{20}$/); const pin = await a.evaluate(() => document.querySelector('.pinned b').textContent); console.log(`  the link was there after ${((Date.now() - asked) / 1000).toFixed(1)} s, and Soul reached it itself: ${await a.evaluate(() => soul.core.state.hosting.sure)}`); look('the invite'); looked = false; await a.evaluate(() => { soul.app.sheet(null); });
  // This computer may remember that the address wasn't there yet. A friend's doesn't, so theirs is looked up as they would.
  // Cloudflare sometimes takes many minutes to make a new address known. Nobody else is asked for it before Soul has seen it work, because they'd remember that it wasn't there.
  await until('Soul seeing the link work', () => a.evaluate(() => soul.core.state.hosting.sure), FAR_WAIT); console.log(`  Soul saw it work ${((Date.now() - asked) / 1000).toFixed(1)} s after it was asked for`);
  const { host } = new URL(link), names = new Resolver(); names.setServers(['1.1.1.1', '8.8.8.8']); const began = Date.now(); let says; const at = await until('the address being known to everybody', () => names.resolve4(host).then(r => r[0], e => { says = e.code; return wait(2000); }), 120000).catch(e => { throw new Error(`${e.message} Looking it up says ${says}`); }); console.log(`  others know the address ${((Date.now() - began) / 1000).toFixed(1)} s after the link was there; this computer's own names say ${await lookup(host).then(r => r.address, e => e.code)}, others ${at}`);
  const theirs = await chromium.launch({ args: ['--enable-unsafe-swiftshader', '--use-fake-device-for-media-stream', '--use-fake-ui-for-media-stream', '--autoplay-policy=no-user-gesture-required', `--host-resolver-rules=MAP ${host} ${at}`] });
  const friend = await (await theirs.newContext({ permissions: ['microphone'], viewport: { width: 1200, height: 760 } })).newPage(), problems = []; friend.on('pageerror', e => problems.push(e.stack));
  for (let i = 0; ; ++i) try { await friend.goto(link.replace('/#', '/?test#'), { timeout: 30000 }); break; } catch (e) { console.log(`  not yet: ${e.message.split('\n')[0]}`); assert.ok(i < 12); await wait(5000); }
  await until('their page', () => friend.evaluate(() => window.soul?.core.state?.stage && soul.core.state.stage !== 'start')); await friend.evaluate(() => { soul.app.ui.view = 'plan'; }); await friend.fill('.pin input', pin); await friend.fill('input[autocomplete=username]', 'Ana'); await press(friend, 'Go in'); await until('both being there', async () => await signs(friend) && await signs(a));
  const voice = () => Object.entries(soul.app.levels).some(([id, l]) => id !== soul.core.state.me.id && l.voice > 0.02), music = () => Object.values(soul.app.levels).some(l => l.music > 0.02);
  const hear = async how => {
    await run(friend, 'mic', { on: true }); await run(friend, 'talk', { on: true }); await until(`the friend’s voice, ${how}`, () => a.evaluate(voice), 40000); await run(friend, 'talk', { on: false });
    const mix = (await until('the plugins', () => a.evaluate(() => { const s = soul.core.state.music.sources; return s.length === 2 && s; }))).find(s => s.mode === 'send'); await run(a, 'sendDaw', { source: mix.id }); await until(`the DAW’s sound there, ${how}`, () => friend.evaluate(music), 40000);
    const gaps = () => friend.evaluate(() => Math.max(...Object.values(soul.app.levels).map(l => l.gaps ?? 0))); await wait(3000); const was = await gaps(); await wait(8000); console.log(`  ${how}: ${await gaps() - was} gaps in 8 s`); await run(a, 'stopMusic'); await until('silence', () => friend.evaluate(() => Object.values(soul.app.levels).every(l => !(l.music > 0.001))));
  };
  await hear('by a direct line');
  const cutOff = () => { const { mesh } = soul.core, hear = mesh.hear.bind(mesh); mesh.hear = (id, me, d) => hear(id, me, d.candidate ? { ...d, candidate: null } : d.description ? { ...d, description: { ...d.description, sdp: d.description.sdp.replace(/a=candidate.*\r\n/g, '') } } : d); for (const id of mesh.ids) mesh.close(id); soul.core.chooseLines(); };
  await Promise.all([a, friend].map(p => p.evaluate(cutOff))); for (const p of [a, friend]) await until('going round', () => p.evaluate(() => soul.core.mesh.detours.length === 1), 40000); await hear('through the server');
  await a.evaluate(() => { delete soul.core.mesh.hear; }); await theirs.close(); assert.deepEqual(problems, []); await run(a, 'far', { on: false }); await until('the way in closing', () => a.evaluate(() => !soul.core.state.hosting.open));
});
test('signing in, and a guest coming in by link', async () => {
  await run(a, 'server', { url: server }); const { home } = await run(a, 'signup', { name: 'tone', password: 'password1', role: 'Engineer' }); await run(a, 'enter', { studio: home });
  await until('the plugin knowing the studio', () => now.room === 'tone’s Studio');
  const { code } = await until('the invite', () => a.evaluate(() => soul.core.state.desk && soul.core.do('desk', { method: 'POST', where: '/invites', body: { role: 'editor' } })));
  b = await open(`${server}/?test#join=${code}`); await b.fill('input[autocomplete=username]', 'Ana'); await b.click('button.main');
  for (const page of [a, b]) await until('a line', () => page.evaluate(() => [...soul.core.mesh.lines.values()].some(l => l.pc.connectionState === 'connected' && l.music.readyState === 'open')));
  await until('the plugin counting two', () => now.people === 2);
  if (windows) { const busy = () => Number(spawnSync('pwsh', ['-NoProfile', '-Command', '(Get-Process msedgewebview2, Soul -ErrorAction SilentlyContinue | Measure-Object CPU -Sum).Sum'], { encoding: 'utf8', timeout: 30000 }).stdout), was = busy(), at = Date.now(); await wait(6000); console.log(`  Soul’s window in a studio, seen from above: ${((busy() - was) * 100000 / (Date.now() - at)).toFixed(0)}% of one core, without a graphics card`); }
});
test('Root is found when it opens, shows its panels at the desk, does what it’s told, and is missed when it closes', async () => {
  const panels = () => a.evaluate(() => [...document.querySelectorAll('.remote')].map(e => e.getAttribute('aria-label')).join()), root = new Root(note);
  await a.evaluate(() => { soul.app.world.placeNow = () => 'desk'; }); await wait(1500); assert.equal(await panels(), '', 'nothing while Root is closed');
  await root.start(); await until('the panels', async () => await panels() === 'Root,Kiln'); assert.equal(root.wrong, 0);
  const did = what => until(what, () => root.did.some(d => d.do === what)); await a.evaluate(() => document.querySelector('.p-root [aria-label=Play]').click()); await did('play'); await until('the panel playing', () => a.evaluate(() => soul.core.state.programs.state.song.playing));
  await a.evaluate(() => document.querySelector('.p-kiln [aria-label="Slow Burn"]').click()); await did('kiln.on'); assert.equal(root.did.find(d => d.do === 'kiln.on').value, false);
  root.levels({ input: 0, master: [0.2, 0.2], tracks: { a: 0.5 } }); await until('its meters', () => a.evaluate(() => soul.app.programs.levels?.tracks.a === 0.5));
  // Nobody else sees any of it.
  assert.equal(await b.evaluate(() => JSON.stringify(soul.core.state).includes('Late night')), false); assert.ok(!JSON.stringify(await a.evaluate(() => soul.core.state.programs)).includes(root.token), 'the page never gets the key');
  root.close(); await until('the panels going', async () => await panels() === ''); await root.start(); await until('Root opening again', async () => await panels() === 'Root,Kiln');
  // One that closed without tidying up, and a note that makes no sense.
  root.close(); await until('gone again', async () => await panels() === ''); writeFileSync(note, JSON.stringify({ v: 1, port: 9, token: root.token, pid: 1 })); await wait(1500); writeFileSync(note, 'not a note'); await wait(1500); assert.equal(await panels(), ''); assert.equal(app.exitCode, null);
  await a.evaluate(() => { delete soul.app.world.placeNow; }); rmSync(note, { force: true });
});
// SOUL_ROOT is a real Root, and SOUL_ROOT_SONG one of its songs: then the panels are tried with the program itself.
test('the real Root, live in the panels', { skip: !process.env.SOUL_ROOT }, async () => {
  const run_ = (...more) => { const p = spawn(process.env.SOUL_ROOT, more, { env, stdio: 'ignore' }); return p; }, state = () => a.evaluate(() => soul.core.state.programs), press = (what, inside = '.remote') => a.evaluate(([w, i]) => [...document.querySelectorAll(`${i} button`)].find(b => b.getAttribute('aria-label') === w || b.title === w).click(), [what, inside]);
  await a.evaluate(() => { soul.app.world.placeNow = () => 'desk'; }); const song = path.join(mkdtempSync(path.join(folder, 'song-')), 'check.root'); writeFileSync(song, readFileSync(process.env.SOUL_ROOT_SONG)); const real = run_(song);   // a copy, or Root asks about what an earlier test left unsaved
  try {
    const s = await until('Root with its song', async () => { const p = await state(); return p?.open && p.state?.song && p; }, 60000); console.log(`  open: ${JSON.stringify(s.state.open)}, song ${JSON.stringify(s.state.song)}, tracks ${s.state.root.tracks.map(t => t.name).join(', ')}`);
    await until('the panels', () => a.evaluate(() => !!document.querySelector('.p-root'))); const [first] = s.state.root.tracks;
    await a.evaluate(() => { window.said = []; soul.core.on('programs', m => m.error && said.push(m.error)); });
    if (process.env.SOUL_NO_CARD) { await press('Play', '.p-root'); await wait(1000); console.log(`  play without a sound card: ${JSON.stringify(await a.evaluate(() => said))}`); }
    else { await press('Play', '.p-root'); await until('Root playing', async () => (await state()).state.song.playing); await until('its place moving', async () => (await state()).state.song.bar + (await state()).state.song.beat > 2); await press('Stop', '.p-root'); await until('Root stopping', async () => !(await state()).state.song.playing); }
    await press(`Mute ${first.name}`); await until('muted', async () => (await state()).state.root.tracks[0].mute); await press(`Mute ${first.name}`); await until('heard again', async () => !(await state()).state.root.tracks[0].mute); await press(`Choose ${first.name}`);
    await a.evaluate(n => { const el = document.querySelector(`.remote input[aria-label=${JSON.stringify(`${n} volume`)}]`); el.value = 0.4; el.dispatchEvent(new Event('input', { bubbles: true })); el.dispatchEvent(new Event('change', { bubbles: true })); }, first.name); await until('quieter', async () => Math.abs((await state()).state.root.tracks[0].volume - first.volume) > 3);
    for (const [name, place] of [['echo', 'booth'], ['kiln', 'desk'], ['stomp', 'band']]) { await run(a, 'program', { do: 'show', value: name }); await until(`${name} open`, async () => (await state()).state.open[name]); await a.evaluate(p => { soul.app.world.placeNow = () => p; }, place); await until(`${name}’s panel`, () => a.evaluate(n => !!document.querySelector(`.p-${n}`), name)); console.log(`  ${name}: ${JSON.stringify((await state()).state[name])}`); }
    const more = (await state()).state; if (more.kiln?.chain[0]) { const m = more.kiln.chain[0]; await run(a, 'program', { do: 'kiln.on', id: m.id, value: !m.on }); await until('a machine switched', async () => (await state()).state.kiln.chain[0].on === !m.on); } if (more.echo) { await run(a, 'program', { do: 'echo.tune', value: 0.5 }); await until('tuning', async () => Math.abs((await state()).state.echo.tune - 0.5) < 0.02); }
  } finally { real.kill(); }
  await until('the panels going with Root', async () => !(await state())?.open); await a.evaluate(() => { delete soul.app.world.placeNow; });
});
test('recordings and beats go to Root, whole and lined up, and Soul sees that they arrived', async () => {
  const inbox = path.join(path.dirname(note), 'Inbox'), there = () => existsSync(inbox) ? readdirSync(inbox).filter(n => /^soul-[0-9a-f]{32}$/.test(n)) : [], press = name => within(name, 20000, a.getByRole('button', { name, exact: true }).first().click()), marks = () => a.evaluate(() => Object.values(soul.core.state.toRoot).filter(Boolean));
  const one = what => until(what, () => { const [n] = there(); return n && { at: path.join(inbox, n), ...JSON.parse(readFileSync(path.join(inbox, n, 'send.json'), 'utf8')) }; }), take = async s => { rmSync(s.at, { recursive: true }); await until('Soul seeing it arrive', async () => (await marks()).every(m => m === 'in')); };
  const sound = f => { const b = readFileSync(f); assert.equal(b.toString('latin1', 0, 4) + b.toString('latin1', 8, 12), 'RIFFWAVE'); assert.equal(b.readUInt32LE(4), b.length - 8, 'all of it'); return b; };
  // Nothing goes by itself until somebody says so.
  await run(a, 'recordAll', { on: true }); await until('both recording', async () => (await Promise.all([a, b].map(p => p.evaluate(() => soul.core.state.record.on && soul.core.recorder.seconds > 1)))).every(Boolean)); await run(a, 'recordAll', { on: false });
  const files = await until('both sides on the desk', () => a.evaluate(() => { const t = soul.core.state.desk.files.filter(f => f.kind === 'take'); return t.length === 2 && t; })); assert.equal(files[0].meta.take, files[1].meta.take); await wait(800); assert.deepEqual(there(), []);
  // The plugin's window and the app show the same buttons. These are the app's.
  await a.evaluate(id => { soul.app.go('files'); soul.app.ui.file = id; soul.app.ui.right = true; soul.app.change(); }, files.find(f => f.by === 'tone').id); await press('Send to Root'); let s = await one('one side'); assert.equal(s.version, 1); assert.equal(s.from, 'Soul'); assert.equal(path.basename(s.at), `soul-${s.id}`); assert.equal(s.parts.length, 1); assert.equal(s.inSong, undefined); assert.match(s.parts[0].name, /^tone take \d+$/); sound(path.join(s.at, s.parts[0].file));
  await until('the button waiting', () => a.evaluate(() => [...document.querySelectorAll('button')].some(e => e.textContent === 'Waiting for Root to open' && e.disabled))); await take(s); await until('the button saying it’s in', () => a.evaluate(() => [...document.querySelectorAll('button')].some(e => e.textContent === 'In Root. Send it again')));
  await press('Send all 2 of this take'); s = await one('both sides'); assert.equal(s.parts.length, 2); assert.equal(new Set(s.parts.map(p => p.file)).size, 2); for (const p of s.parts) sound(path.join(s.at, p.file)); await take(s);
  // One that Root can't read comes back with its reason.
  await press('In Root. Send it again'); s = await one('one more'); const failed = path.join(inbox, 'Failed', path.basename(s.at)); mkdirSync(path.dirname(failed), { recursive: true }); renameSync(s.at, failed); writeFileSync(path.join(failed, 'error.txt'), 'It is too long.');
  await until('hearing why', () => a.evaluate(() => document.getElementById('toasts').textContent.includes('Root couldn\'t read it. It is too long.'))); await until('being able to try again', () => a.evaluate(() => [...document.querySelectorAll('button')].some(e => e.textContent === 'Send to Root' && !e.disabled)));
  rmSync(path.join(inbox, 'Failed'), { recursive: true });
  // A beat goes part by part.
  await a.evaluate(() => { const n = (step, row, len, vel) => [step, row, len, vel], { core } = soul; core.set({ jam: { ...core.state.jam, name: 'Rain', bpm: 92, swing: 0, key: 9, mode: 'minor', parts: [{ id: '1', kind: 'drums', sound: 0, bars: 1, level: 0.8, mute: false, notes: [n(0, 0, 1, 115), n(8, 1, 1, 115)] }, { id: '2', kind: 'bass', sound: 0, bars: 1, level: 0.8, mute: false, notes: [n(0, 0, 4, 115)] }, { id: '3', kind: 'piano', sound: 0, bars: 1, level: 0.8, mute: true, notes: [n(0, 0, 4, 115)] }] } }); });
  await run(a, 'sendToRoot', { beat: true, name: 'Rain/../ é\n' }); s = await one('the beat'); assert.equal(s.bpm, 92); assert.equal(s.key, 'A minor'); assert.deepEqual(s.parts.map(p => [p.name, p.kind, p.start]), [['Drums', 'drums', 0], ['Bass', 'instrument', 0]]); for (const p of s.parts) { const w = sound(path.join(s.at, p.file)); let loud = 0; for (let i = w.length - 2_000_000; i < w.length - 1_000_000; i += 3) loud = Math.max(loud, Math.abs(w.readIntLE(i, 3))); assert.ok(loud > 100000, `${p.name} can be heard`); } await take(s);
  // With the switch on, a person's own recording goes by itself, and nobody else's does.
  await run(a, 'settings', { toRoot: true }); await run(a, 'recordAll', { on: true }); await until('recording', () => a.evaluate(() => soul.core.state.record.on && soul.core.recorder.seconds > 1)); await run(a, 'recordAll', { on: false }); s = await one('it going by itself'); assert.equal(s.parts.length, 1); assert.equal(s.parts[0].kind, 'vocals'); assert.match(s.parts[0].name, /^tone take/); await take(s); await wait(1500); assert.deepEqual(there(), []); await run(a, 'settings', { toRoot: false });
  // What a page may not do.
  const post = (send, name) => a.evaluate(([x, n]) => fetch(`to-root?${new URLSearchParams({ send: x, name: n })}`, { method: 'POST', body: 'x' }).then(r => r.status), [send, name]), id = 'a'.repeat(32);
  for (const [send, name] of [[id, '../1.wav'], [id, '1..wav'], [id, 'a.wav'], [id, '1 a.exe'], ['../x', '1 a.wav'], [id, '1 a.wav:x.wav']]) assert.equal(await post(send, name), 400, name);
  assert.equal(await b.evaluate(() => soul.core.do('sendToRoot', { files: [] }).then(() => 'sent', e => e.message)), 'This needs the Soul app.'); assert.equal(await b.evaluate(() => JSON.stringify(soul.core.state.toRoot)), '{}');
  assert.deepEqual(readdirSync(inbox).filter(n => n.endsWith('.part')), []); await a.evaluate(() => { soul.core.set({ toRoot: {}, jam: null }); soul.app.go('world'); });
});
test('the real Root takes in a beat and a take, each on tracks of its own at the right place', { skip: !process.env.SOUL_ROOT || !process.env.SOUL_ROOT_INBOX }, async () => {
  const projects = path.join(usual ? homedir() : folder, 'Documents', 'Root Projects'), inbox = path.join(path.dirname(note), 'Inbox'), start = (...more) => spawn(process.env.SOUL_ROOT, more, { env, stdio: 'ignore' }), marks = () => a.evaluate(() => Object.values(soul.core.state.toRoot));
  const songs = () => existsSync(projects) ? readdirSync(projects, { recursive: true }).filter(n => n.endsWith('.root') && !n.includes('Backups')).map(n => path.join(projects, n)) : [], read = at => JSON.parse(readFileSync(at, 'utf8')), names = () => a.evaluate(() => soul.core.state.programs?.state?.root?.tracks.map(t => t.name) ?? []);
  await a.evaluate(() => { const n = (step, row, len, vel) => [step, row, len, vel], { core } = soul; soul.app.world.placeNow = () => 'desk'; core.set({ toRoot: {}, jam: { ...core.state.jam, name: 'Rain', bpm: 92, swing: 0, key: 9, mode: 'minor', parts: [{ id: '1', kind: 'drums', sound: 0, bars: 1, level: 0.8, mute: false, notes: [n(0, 0, 1, 115), n(8, 1, 1, 115)] }, { id: '2', kind: 'bass', sound: 0, bars: 1, level: 0.8, mute: false, notes: [n(0, 0, 4, 115)] }] } }); });
  // Sent while Root is closed: it goes in when Root opens, as a new song.
  await run(a, 'sendToRoot', { beat: true, name: 'Rain' }); await wait(5000); assert.equal(readdirSync(inbox).filter(n => n.startsWith('soul-')).length, 1); let real = start();
  try {
    await until('the beat being in Root', async () => !readdirSync(inbox).some(n => n.startsWith('soul-')), 60000); await until('its tracks in the panel', async () => (await names()).join() === 'Drums,Bass', 20000); assert.equal(await a.evaluate(() => soul.core.state.programs.state.song.bpm), 92);
    // A take made to a song goes to its place in it, and one without a song to where Root is.
    const send = more => a.evaluate(m => { const { core } = soul, c = core.root, n = 48000 * 2, b = new DataView(new ArrayBuffer(44 + n * 2)), T = (at, x) => [...x].forEach((v, i) => b.setUint8(at + i, v.charCodeAt(0))); T(0, 'RIFF'); b.setUint32(4, 36 + n * 2, true); T(8, 'WAVEfmt '); b.setUint32(16, 16, true); b.setUint16(20, 1, true); b.setUint16(22, 1, true); b.setUint32(24, 48000, true); b.setUint32(28, 96000, true); b.setUint16(32, 2, true); b.setUint16(34, 16, true); T(36, 'data'); b.setUint32(40, n * 2, true); for (let i = 0; i < n; ++i) b.setInt16(44 + i * 2, 9000 * Math.sin(i / 20), true); return c.send({ name: m.name, bpm: 92, parts: [{ name: `${m.name}.wav`, blob: new Blob([b]), start: m.start, kind: 'vocals', mark: m.name }] }).then(() => 0); }, more);
    await send({ name: 'Hook', start: 12.5 }); await until('the take', async () => (await names()).includes('Hook')); await until('Soul knowing it', async () => (await marks()).every(m => m === 'in'));
    // Root keeps a copy of what isn't saved yet, which says where everything is.
    const clips = await until('all three in Root’s own copy', () => { const [at] = songs(); if (!at) return; const copy = path.join(path.dirname(at), 'Backups', `${path.basename(at, '.root')} (not saved).root`); for (const f of [at, copy]) try { const t = read(f).tracks; if (t.some(x => x.name === 'Hook')) return Object.fromEntries(t.map(x => [x.name, x.clips.map(c => c.start)])); } catch {} }, 90000);
    console.log(`  in Root: ${JSON.stringify(clips)}`); assert.deepEqual(clips, { Drums: [0], Bass: [0], Hook: [12.5] });
  } finally { real.kill(); }
  await until('Root closing', async () => !(await a.evaluate(() => soul.core.state.programs))?.open);
  assert.equal(songs().length, 1, songs().join());
  assert.ok(!existsSync(path.join(inbox, 'Failed'))); await a.evaluate(() => { delete soul.app.world.placeNow; soul.core.set({ toRoot: {}, jam: null }); });
});
test('a DAW track is heard by someone else, on its place in the song, and stops when told', async () => {
  const sources = await until('the plugins', () => a.evaluate(() => { const s = soul.core.state.music.sources; return s.length === 2 && s; })); const mix = sources.find(s => s.mode === 'send');
  assert.equal(mix.name, 'Mix bus'); assert.equal(mix.send, false); assert.ok(!now.sending);
  await run(a, 'settings', { musicQuality: 'full' }); await run(a, 'sendDaw', { source: mix.id });
  await until('hearing it', () => b.evaluate(() => Object.values(soul.app.levels).some(l => l.music > 0.02))); await until('the plugin saying so', () => now.sending);
  if ((process.env.SOUL_RATE ?? '48000') === '48000') {
    // What the page got from the plugin, compared with what the DAW played at that place.
    const got = await a.evaluate(() => new Promise(done => { const old = soul.core.bridge.on.sound; let n = 0; const all = []; soul.core.bridge.on.sound = (s, at) => { old(s, at); all.push({ seconds: at.seconds, beats: at.beats, bpm: at.bpm, playing: at.playing, left: Array.from(s.filter((_, i) => i % 2 === 0)) }); if (++n === 100) { soul.core.bridge.on.sound = old; done(all); } }; }));
    for (const [i, p] of got.entries()) { const k = Math.round(p.seconds * 48000), want = song(k, 960); if (i) assert.equal(k, Math.round(got[i - 1].seconds * 48000) + 960, 'no gaps'); assert.ok(p.playing && p.bpm === 120 && Math.abs(p.beats - p.seconds * 2) < 1e-6); for (let n = 0; n < 960; ++n) assert.ok(Math.abs(p.left[n] - want[n]) < 1e-6, `piece ${i}, sample ${n}`); }
  }
  await wait(5000); const { gaps, held } = await until('still hearing it', () => b.evaluate(() => Object.values(soul.app.levels).find(l => l.music > 0.001)), 3000); console.log(`  after 5 seconds: ${gaps} gaps, ${Math.round(held * 1000)} ms behind`);
  await run(a, 'stopMusic'); await until('the plugin stopping', () => !now.sending); await until('silence', () => b.evaluate(() => Object.values(soul.app.levels).every(l => !(l.music > 0.001))));
});
test('someone else’s voice comes into the DAW', async () => {
  heard.length = 0; await wait(1200); assert.ok(heard.every(h => h.heard < 0.001), 'quiet before anyone talks');
  await run(b, 'mic', { on: true }); await run(b, 'talk', { on: true }); await until('the DAW hearing them', () => now.heard > 0.01);
  await run(b, 'talk', { on: false }); await run(b, 'mic', { on: false }); await wait(1500); heard.length = 0; await wait(1200); assert.ok(heard.every(h => h.heard < 0.001), 'quiet again');
});
test('the plugin’s own view shows the same session', async () => {
  const view = await open(`${now.url}?view&test`); await until('the view', () => view.evaluate(() => soul.core.state?.room?.people.length === 2));
  await run(view, 'chat', { text: 'from inside the DAW' }); await until('the chat', () => b.evaluate(() => soul.core.state.chat.some(c => c.text === 'from inside the DAW'))); assert.deepEqual(view.problems, []); await view.close();
});
test('every room, every game and the character creator, in the app’s own window, beside the DAW’s sound', { timeout: 200000 }, async () => {
  const press = words => within(`pressing ${words}`, 20000, a.getByRole('button', { name: words, exact: true }).first().click()), text = f => until(String(f).slice(0, 80), () => a.evaluate(f)), home = await a.evaluate(() => soul.core.state.room.studio.id), start = b.problems.length;
  await a.evaluate(() => soul.app.sheet('look')); await text(() => document.querySelector('.creator canvas')?.width > 100); for (const tab of ['Face', 'Hair', 'Clothes', 'Extras', 'Body']) { await within(tab, 20000, a.getByRole('tab', { name: tab }).click()); await wait(200); }
  await press('Surprise me'); await press('Save'); await text(() => !document.querySelector('.creator')); await until('the new look on the other side', () => b.evaluate(() => { const p = soul.core.state.room.people.find(p => p.id !== soul.core.state.me.id); return p?.avatar && JSON.stringify(p.avatar) !== '{}'; }));
  const mix = (await a.evaluate(() => soul.core.state.music.sources)).find(s => s.mode === 'send').id, lost = () => b.evaluate(() => Math.max(0, ...Object.values(soul.app.levels).map(l => l.gaps ?? 0)));
  for (const kind of ['club', 'beats', 'lounge', 'arcade', 'casino', 'lanes', 'karts', 'gym', 'court']) {
    for (const p of [a, b]) await p.evaluate(k => soul.app.enter(soul.core.state.places.find(p => p.kind === k).id), kind); for (const p of [a, b]) await until(`the ${kind}`, () => p.evaluate(k => soul.app.world?.room?.kind === k && soul.core.state.room.people.length === 2, kind));
    await run(a, 'sendDaw', { source: mix }); await until(`music in the ${kind}`, () => b.evaluate(() => Object.values(soul.app.levels).some(l => l.music > 0.02))); await wait(1000); const before = await lost();
    if (kind === 'arcade') { await a.evaluate(() => soul.app.openGames()); const names = await until('the games', () => a.evaluate(() => { const all = [...document.querySelectorAll('.game > b')].map(b => b.innerText); return all.length && all; })); assert.equal(names.length, 20);
      for (const [i, name] of names.entries()) { await a.evaluate(n => [...document.querySelectorAll('.game')][n].querySelector('button').click(), i); await until(name, () => a.evaluate(() => !!soul.core.state.games.table)); await wait(400); await press('Get up'); await until(`getting up from ${name}`, () => a.evaluate(() => !soul.core.state.games.table && !!document.querySelector('.game'))); } await a.evaluate(() => { soul.app.ui.games = false; soul.app.change(); }); }
    if (kind === 'gym') { await press('Squats'); await press('Easy'); await until('a workout', () => a.evaluate(() => !!soul.app.sport.workout)); await wait(1500); await press('Stop'); await wait(200); if (await a.evaluate(() => !!soul.app.ui.sheet)) await within('stopping', 20000, a.locator('.sheet .button.main').click()); await until('the end of it', () => a.evaluate(() => !soul.app.sport.workout)); }
    if (kind === 'court') { await press('Shoot around'); await until('the ball', () => a.evaluate(() => !!soul.app.sport.game?.mine)); await a.keyboard.down('w'); await wait(1500); await a.keyboard.up('w'); await press('Leave game'); await within('leaving', 20000, a.locator('.sheet .button.main').click()); await until('leaving the court', () => a.evaluate(() => !soul.app.sport.active)); }
    assert.ok(await b.evaluate(() => Object.values(soul.app.levels).some(l => l.music > 0.001)), `still heard in the ${kind}`); const more = await lost() - before; console.log(`  ${kind}: ${more} gaps`); await run(a, 'stopMusic');
  }
  for (const p of [a, b]) await p.evaluate(id => soul.app.enter(id), home); await until('being back', async () => await a.evaluate(() => soul.core.state.room?.people.length === 2 && !!soul.core.state.desk) && now.people === 2); assert.deepEqual(a.problems, []); assert.equal(b.problems.length, start);
});
test('full screen in the app’s own window covers the whole screen, taskbar and all, and goes back to where it was', { skip: !process.env.SOUL_WEBVIEW || !(windows || bundle) }, async () => {
  await a.evaluate(() => soul.app.go('world')); const size = () => a.evaluate(() => [innerWidth, innerHeight, screenX, screenY]), was = await size(), screen = await a.evaluate(() => [window.screen.width, window.screen.height]); assert.ok(was[1] < screen[1], `${was} on ${screen}`);
  if (mac) { spawnSync('open', ['-a', bundle]); await wait(1500); await a.evaluate(() => { soul.app.full('screen'); }); } else await a.keyboard.press('F11'); await until('the whole screen', async () => { const now = await size(); return Math.abs(now[0] - screen[0]) < 3 && Math.abs(now[1] - screen[1]) < 3; }).catch(async e => { throw new Error(`${e.message} It’s ${await size()} on ${screen}, and was ${was}`); });
  await a.evaluate(() => { soul.app.clean(true); }); await wait(4000); if (mac) assert.equal(spawnSync('osascript', ['-e', 'tell application "System Events" to tell process "Soul" to get position of window "Soul"'], { encoding: 'utf8' }).stdout.trim(), '0, 0', 'from the very top, over the menu bar'); const picture = path.join(here, '..', '..', 'Soul-full-screen.png'); mac ? spawnSync('screencapture', ['-x', picture]) : spawnSync('pwsh', ['-File', path.join(here, 'screen.ps1'), picture], { encoding: 'utf8', timeout: 30000 });
  if (mac) await a.evaluate(() => { soul.app.clean(false); soul.app.full(null); }); else { await a.keyboard.press('Escape'); await a.keyboard.press('Escape'); } await until('the window as it was', async () => { const now = await size(); return now.every((n, i) => Math.abs(n - was[i]) < 3); }).catch(async e => { throw new Error(`${e.message} It’s ${await size()}, and was ${was}`); });
  assert.equal(await a.evaluate(() => soul.app.ui.fill), null); console.log(`  ${was.slice(0, 2)} in a window, ${screen} in full`);
});
test('sitting down at a 3D card table in the app’s own window while the DAW plays: the sound goes on, and the window answers', { timeout: 200000 }, async () => {
  const home = await a.evaluate(() => soul.core.state.room.studio.id), mix = (await a.evaluate(() => soul.core.state.music.sources)).find(s => s.mode === 'send').id, lost = () => b.evaluate(() => Math.max(0, ...Object.values(soul.app.levels).map(l => l.gaps ?? 0))), start = b.problems.length;
  for (const p of [a, b]) await p.evaluate(() => soul.app.enter(soul.core.state.places.find(p => p.kind === 'arcade').id)); for (const p of [a, b]) await until('the arcade', () => p.evaluate(() => soul.app.world?.room?.kind === 'arcade' && soul.core.state.room.people.length === 2));
  await run(a, 'sendDaw', { source: mix }); await until('music in the arcade', () => b.evaluate(() => Object.values(soul.app.levels).some(l => l.music > 0.02))); await wait(1000);
  // Picked by hand. Without a graphics card Soul stays in the plan while there's sound: trying would hold the window up for up to a minute. With one, it's drawn, or Soul goes back to the plan by itself.
  let before = await lost(); await a.evaluate(() => { soul.app.ui.insists = true; soul.core.state.settings.quality = 'low'; soul.app.setView('world'); soul.app.openGames(); soul.app.play('sit', { game: 'spades', fresh: true }); });
  const how = await until('a table, in 3D or from above', () => a.evaluate(() => { const { app } = soul; if (soul.core.state.games.table?.game !== 'spades') return null; return app.tabletop?.sitters.size && app.world.warm === app.world.room ? '3D' : app.ui.view === 'plan' || app.ui.flatTables ? 'the plan' : null; }), 90000); console.log(`  at the table in ${how}: ${await lost() - before} gaps while sitting down`);
  await a.evaluate(() => soul.app.play('act', { move: 'ready' }).then(() => 1)); await until('cards', () => a.evaluate(() => soul.core.state.games.table.view.phase === 'on'));
  // Time for Soul to notice if it's too much, then eight seconds that have to be clean.
  await wait(9000); before = await lost(); for (let i = 0; i < 16; ++i) { await a.evaluate(() => { const v = soul.core.state.games.table.view; if (v.phase === 'on' && v.turn === v.you) soul.app.play('act', v.stage === 'bid' ? { move: 'bid', bid: 3 } : { move: 'card', card: v.may[0] }); }); await wait(500); }
  const more = await lost() - before, view = await a.evaluate(() => soul.app.tabletop ? '3D' : 'the plan'); console.log(`  playing in ${view}: ${more} gaps`); assert.equal(more, 0, `gaps while playing in ${view}`); assert.ok(await b.evaluate(() => Object.values(soul.app.levels).some(l => l.music > 0.001)), 'still heard');
  await within('getting up', 20000, a.getByRole('button', { name: 'Get up', exact: true }).first().click()); await until('up', () => a.evaluate(() => !soul.core.state.games.table && !soul.app.tabletop)); await a.evaluate(() => { soul.app.ui.games = false; soul.app.setView('plan'); }); await run(a, 'stopMusic');
  for (const p of [a, b]) await p.evaluate(id => soul.app.enter(id), home); await until('being back', async () => await a.evaluate(() => soul.core.state.room?.people.length === 2 && !!soul.core.state.desk && soul.app.world?.flat === true) && now.people === 2); assert.deepEqual(a.problems, []); assert.equal(b.problems.length, start);
});
test('a Root project goes round: opened here, changed, saved as a new version, and a clash is caught', async () => {
  // The smallest zip there is, made by hand: one stored file.
  const crc = d => { let c = ~0; for (const x of d) { c ^= x; for (let k = 0; k < 8; ++k) c = c >>> 1 ^ (c & 1 ? 0xedb88320 : 0); } return ~c >>> 0; }, body = Buffer.from('{"song":1}'), name = Buffer.from('Night Drive.root');
  const local = Buffer.alloc(30), central = Buffer.alloc(46), end = Buffer.alloc(22), sum = crc(body); local.writeUInt32LE(0x04034b50); local.writeUInt16LE(20, 4); local.writeUInt32LE(sum, 14); local.writeUInt32LE(body.length, 18); local.writeUInt32LE(body.length, 22); local.writeUInt16LE(name.length, 26);
  central.writeUInt32LE(0x02014b50); central.writeUInt16LE(20, 4); central.writeUInt16LE(20, 6); central.writeUInt32LE(sum, 16); central.writeUInt32LE(body.length, 20); central.writeUInt32LE(body.length, 24); central.writeUInt16LE(name.length, 28);
  end.writeUInt32LE(0x06054b50); end.writeUInt16LE(1, 8); end.writeUInt16LE(1, 10); end.writeUInt32LE(46 + name.length, 12); end.writeUInt32LE(30 + name.length + body.length, 16); const zip = Buffer.concat([local, name, body, central, name, end]).toString('base64');
  const first = await b.evaluate(async z => { const s = soul.core.state.room.studio.id; return soul.core.api.upload(`/studios/${s}/projects?name=Night%20Drive&message=`, new Blob([Uint8Array.from(atob(z), c => c.charCodeAt(0))])); }, zip);
  const open_ = await run(a, 'openProject', { project: first.project, revision: first.revision, number: 1, name: 'Night Drive' }); assert.match(open_.folder, /Night Drive v1$/); const file = path.join(open_.folder, 'Night Drive.root'); assert.equal(readFileSync(file, 'utf8'), '{"song":1}');
  writeFileSync(file, '{"song":2}'); const second = await run(a, 'shareProject', { project: first.project, name: 'Night Drive', message: 'Louder' }); assert.equal(second.number, 2);
  // Someone else saves version 3; this copy is still version 2.
  await b.evaluate(async ([z, p, parent]) => { const s = soul.core.state.room.studio.id; return soul.core.api.upload(`/studios/${s}/projects?name=Night%20Drive&message=&project=${p}&parent=${parent}`, new Blob([Uint8Array.from(atob(z), c => c.charCodeAt(0))])); }, [zip, first.project, second.revision]);
  await assert.rejects(run(a, 'shareProject', { project: first.project, name: 'Night Drive', message: 'Mine' }), /newer version/);
  const mine = await run(a, 'shareProject', { project: first.project, name: 'Night Drive', message: 'Mine', again: true }); assert.equal(mine.number, 1); assert.notEqual(mine.project, first.project);
  if (!windows) assert.ok(existsSync(path.join(folder, 'settings', 'settings.dat')));
  rmSync(open_.folder, { recursive: true, force: true });
});
test('a server on this computer, which stops with the app', async () => {
  const { url } = await run(a, 'host'); assert.match(url, /:8787$/); assert.equal((await fetch('http://127.0.0.1:8787/api/ice')).status, 401);
});
test('Soul opens once: a second start ends by itself and brings the first window back up', async () => {
  const asked = () => spawnSync('pwsh', ['-File', path.join(here, 'minimised.ps1'), String(app.pid)], { encoding: 'utf8', timeout: 30000 }).stdout.trim();
  if (windows) { await a.evaluate(() => { soul.core.bridge.say({ t: 'window', what: 'min' }); }); await until('the window going down to the taskbar', () => asked().includes('minimised=True')); }
  const second = startApp(); let ended = null; second.on('exit', code => { ended = code ?? 'killed'; });
  try { await until('the second one ending', () => ended !== null, 15000); } finally { if (ended === null) second.kill(); }
  assert.equal(ended, 0); assert.equal(app.exitCode, null, 'the first one is still there');
  if (windows) { let says; await until('the first window coming back up', () => (says = asked()).includes('minimised=False')); console.log(`  after the second start: ${says}`); }
  // While somebody works in another program, which is what Windows guards the front for.
  if (windows) { const r = spawnSync('powershell', ['-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', path.join(here, 'comesup.ps1'), '-id', String(app.pid), '-exe', process.env.SOUL_APP_BINARY || find('Soul.exe')], { env, encoding: 'utf8', timeout: 150000 }); console.log(`  over another program: ${r.stdout.trim()}`); assert.equal(r.status, 0, r.stdout + r.stderr); }
  assert.ok(await a.evaluate(() => !!soul.core.state.me), 'and nothing in it was lost');
  // An invite clicked in a browser starts Soul with it: the one that's open asks, and something that only looks like one is left alone.
  const link = `soulstudio://join/https/some-words.trycloudflare.com/${'Ab_-5678901234567890'}/pin`, click = async what => { const p = startApp([what]); await until('that start ending', () => p.exitCode !== null, 15000); assert.equal(p.exitCode, 0); };
  await click(link); await until('the invite being there', () => a.evaluate(() => soul.app.ui.sheet?.name === 'invited' && !!document.querySelector('.sheet .pin input') && soul.app.ui.sheet.invite)); assert.equal(await a.evaluate(() => soul.app.ui.sheet.invite), 'https://some-words.trycloudflare.com/#pin&join=Ab_-5678901234567890'); await a.evaluate(() => soul.app.sheet(null));
  await click('soulstudio://join/https/a.b/x"><script>'); await click('soulstudio://join/http/evil.example/Ab_-5678901234567890'); await wait(600); assert.equal(await a.evaluate(() => soul.app.ui.sheet), null);
  // A Mac hands a link over in a way of its own, as a browser there does.
  if (bundle) { const r = spawnSync('open', ['-a', bundle, link], { encoding: 'utf8' }); assert.equal(r.status, 0, r.stderr); await until('the link from a browser', () => a.evaluate(() => soul.app.ui.sheet?.name === 'invited' && !!document.querySelector('.sheet .pin input'))); await a.evaluate(() => { soul.app.sheet(null); }); assert.equal(app.exitCode, null); assert.equal(spawnSync('pgrep', ['-x', 'Soul'], { encoding: 'utf8' }).stdout.trim(), String(app.pid), 'still only one Soul'); }
});
test('when the app goes, the DAW plays on and the page says so; when it’s back, so are the settings', async () => {
  app.kill(); await until('the plugin noticing', () => !now.app); await (process.env.SOUL_WEBVIEW || until('the page noticing', () => a.evaluate(() => !soul.core.state.app))); await until('the server going too', () => fetch('http://127.0.0.1:8787/api/ice').then(() => false, () => true));
  assert.deepEqual(a.problems, []); assert.deepEqual(b.problems, []); await within('closing the old window', 10000, a.close()).catch(() => {}); await inner?.close().catch(() => {}); if (process.env.SOUL_WEBVIEW) await wait(3000);
  app = startApp(); await until('the app being back', () => now.app); a = await openApp(); await until('being signed in still', () => a.evaluate(() => soul.core.state.me?.name === 'tone'));
  console.log(`  the slowest block of both plugins: ${Math.max(...heard.map(h => h.worst)).toFixed(2)} ms`);
});
test('when what shows the page crashes, the page comes back in the same window, still signed in', { skip: !process.env.SOUL_WEBVIEW || !windows }, async () => {
  // The process that WebView2 runs the page's own browser in, as an overlay would take it down.
  const shows = () => +spawnSync('powershell', ['-NoProfile', '-Command', "(Get-CimInstance Win32_Process -Filter \"Name='msedgewebview2.exe'\" | Where-Object { $_.CommandLine -match 'webview-exe-name=Soul.exe' -and $_.CommandLine -notmatch '--type=' } | Select-Object -First 1).ProcessId"], { encoding: 'utf8', timeout: 30000 }).stdout.trim();
  const pid = app.pid, old = shows(); assert.ok(old, 'something shows the page'); process.kill(old); within('letting go of the old page', 3000, inner.close()).catch(() => {}); await until('something new showing the page', () => { const now = shows(); return now && now !== old; }, 40000); await wait(2000);
  a = await within('the page being back', 60000, openApp()); await until('being signed in still', () => a.evaluate(() => soul.core.state.me?.name === 'tone'));
  assert.equal(app.pid, pid); assert.equal(app.exitCode, null); assert.ok(now.app, 'the plugin never lost Soul');
});
test('Soul started again while it’s still closing waits for that, and opens', async () => {
  const old = app, pid = app.pid; await within('closing by its own button', 10000, a.evaluate(() => { soul.core.bridge.say({ t: 'window', what: 'close' }); })).catch(() => {}); await inner?.close().catch(() => {});
  app = startApp(); await until('the old one ending', () => old.exitCode !== null); await until('the new one being there', () => now.app); await wait(2500);
  assert.notEqual(app.pid, pid); assert.equal(app.exitCode, null, 'it stayed open'); assert.ok(now.app);
});
test('an invite clicked while Soul is closed starts it, and is there when the page is', { skip: !bundle }, async () => {
  await inner?.close().catch(() => {}); app.kill(); await until('Soul being gone', () => spawnSync('pgrep', ['-x', 'Soul']).status !== 0 && !now.app); await wait(3000);
  const own = Object.entries(env).filter(([k]) => k.startsWith('SOUL_') || k === 'HOME').flatMap(([k, v]) => ['--env', `${k}=${v}`]), r = spawnSync('open', ['-a', bundle, ...own, 'soulstudio://join/https/some-words.trycloudflare.com/Ab_-5678901234567890/pin'], { encoding: 'utf8' }); assert.equal(r.status, 0, r.stderr);
  a = await openApp(); await until('the invite being there', () => a.evaluate(() => soul.app.ui.sheet?.name === 'invited' && soul.app.ui.sheet.invite === 'https://some-words.trycloudflare.com/#pin&join=Ab_-5678901234567890' && !!document.querySelector('.sheet .pin input')));
  spawnSync('screencapture', ['-x', path.join(here, '..', '..', 'Soul-invite.png')]); await within('closing by its own button', 10000, a.evaluate(() => { soul.core.bridge.say({ t: 'window', what: 'close' }); })).catch(() => {}); await until('Soul being gone again', () => spawnSync('pgrep', ['-x', 'Soul']).status !== 0);
});
