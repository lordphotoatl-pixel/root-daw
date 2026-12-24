// The whole way: the real plugin in a small DAW, the real Soul app, its page, a real server, and someone else in a browser.
// SOUL_BUILD is the folder that native/ was built in. On Linux it needs a display, such as xvfb-run.
import test, { before, after } from 'node:test';
import assert from 'node:assert/strict';
import path from 'node:path';
import { spawn, spawnSync } from 'node:child_process';
import { existsSync, mkdtempSync, readdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { createSoul } from '../server/app.mjs';
import { song } from './companion.mjs';

const { chromium } = createRequire(import.meta.url)('playwright');
const here = path.dirname(fileURLToPath(import.meta.url)), dist = path.join(here, '..', 'dist'), folder = mkdtempSync(path.join(tmpdir(), 'soul-native-')), windows = process.platform === 'win32';
const find = name => { const all = readdirSync(process.env.SOUL_BUILD, { recursive: true }).filter(f => path.basename(f) === name && !f.includes('CMakeFiles') && !f.includes('.vst3')); assert.ok(all.length, `${name} isn’t built`); return path.join(process.env.SOUL_BUILD, all[0]); };
const env = { ...process.env, SOUL_LINK: `test${process.pid}`, SOUL_FOLDER: path.join(folder, 'settings'), HOME: windows ? process.env.HOME : folder, SOUL_NODE: process.execPath, SOUL_SERVER: path.join(here, '..', 'dist-server', 'soul-server.mjs') };
let soul, server, browser, app, daw, a, b, inner, now = {};
const heard = [];
const wait = ms => new Promise(done => setTimeout(done, ms));
const until = async (what, test_, ms = 20000) => { for (const end = Date.now() + ms; ;) { const v = await test_(); if (v) return v; if (Date.now() > end) throw new Error(`${what} didn’t happen. The DAW says ${JSON.stringify(now)}`); await wait(80); } };
/** Nothing here may wait forever: a question to a page that gets no answer is a failure that says which one it was. */
const within = (what, ms, promise) => { let timer; return Promise.race([promise, new Promise((_, fail) => { timer = setTimeout(() => { look(what); fail(new Error(`No answer within ${ms / 1000} s: ${what}. The DAW says ${JSON.stringify(now)}`)); }, ms); })]).finally(() => clearTimeout(timer)); };
const run = (page, name, args) => page.evaluate(([n, x]) => soul.core.do(n, x).then(v => v ?? null), [name, args]);
/** If something hangs that nobody thought of, what was said until then is still worth having. */
setTimeout(() => { look('This took far too long'); console.log('Stopped after 8 minutes'); app?.kill(); daw?.kill(); process.exit(1); }, 480000).unref();
let looked = false;
/** Once: a picture of the screen and what is open on it. */
function look(why) {
  if (!windows || looked) return; looked = true;
  const said = spawnSync('pwsh', ['-File', path.join(here, 'screen.ps1'), path.join(here, '..', '..', 'Soul-window-missing.png')], { encoding: 'utf8', timeout: 30000 }); console.log(`  ${why}\n${said.stdout}${said.stderr}`);
}
const startApp = () => { const p = spawn(find(windows ? 'Soul.exe' : 'Soul'), [], { env, stdio: ['ignore', 'pipe', 'pipe'] }); p.stdout.pipe(process.stdout, { end: false }); p.stderr.pipe(process.stderr, { end: false }); return p; };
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
  daw = spawn(find(windows ? 'SoulTests.exe' : 'SoulTests'), ['--host', '--seconds=420', `--rate=${process.env.SOUL_RATE ?? 48000}`, `--block=${process.env.SOUL_BLOCK ?? 512}`], { env });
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
  await wait(300); try { rmSync(folder, { recursive: true, force: true, maxRetries: 5 }); } catch (e) { console.log(`  ${e.message}`); }
  setTimeout(() => process.exit(), 5000).unref();
});

test('the app answers its own page and nobody else', async () => {
  const u = new URL(now.url), get = (url, headers = {}) => fetch(url, { headers }).then(r => r.status);
  assert.equal(await get(now.url), 200); assert.equal(await get(`${u.origin}/index.html`), 404); assert.equal(await get(`${u.origin}/${'x'.repeat(48)}/index.html`), 404); assert.equal(await get(new URL('../../etc/passwd', now.url)), 404); assert.equal(await get(new URL('out/nothing', now.url)), 404);
  assert.equal((await fetch(new URL('in?project=x&name=y', now.url), { method: 'POST', body: 'x', headers: { origin: 'http://evil.example' } })).status, 403);
  const { WebSocket } = createRequire(import.meta.url)('ws'), knock = (url, origin) => new Promise(done => { const w = new WebSocket(url, { origin }); w.on('open', () => { w.close(); done('open'); }); w.on('error', () => done('refused')); });
  assert.equal(await knock(now.url.replace('http', 'ws').replace('index.html', 'bridge'), 'http://evil.example'), 'refused'); assert.equal(await knock(`ws://${u.host}/wrong/bridge`, u.origin), 'refused');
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

// Finds out what keeps Soul's window waiting on Windows. Temporary.
const ps = s => spawnSync('pwsh', ['-NoProfile', '-Command', s], { encoding: 'utf8', timeout: 60000 }).stdout;
const load = () => ps(`$a = @{}; Get-Process | ForEach-Object { $a[$_.Id] = $_.CPU }; $t = Get-Date; Start-Sleep 5; $s = ((Get-Date) - $t).TotalSeconds; $cmd = @{}; Get-CimInstance Win32_Process | ForEach-Object { $cmd[[int]$_.ProcessId] = $_.CommandLine }; Get-Process | ForEach-Object { [pscustomobject]@{ n = $_.ProcessName; p = $_.PriorityClass; id = $_.Id; c = [math]::Round(($_.CPU - $a[$_.Id]) / $s * 100) } } | Where-Object c -gt 2 | Sort-Object c -Descending | Select-Object -First 12 | ForEach-Object { $k = ([regex]::Match([string]$cmd[$_.id], '--type=[\\w-]+( --utility-sub-type=[\\w.]+)?')).Value; "     $($_.c)% $($_.n) $k $($_.p)" }`);
const PAGE = `new Promise(done => { const t0 = performance.now(), out = { seen: document.visibilityState, focus: document.hasFocus(), size: [innerWidth, innerHeight], cores: navigator.hardwareConcurrency, view: soul.app.ui.view, frames: 0, ticks: 0, late: 0, long: 0, longest: 0 }; let on = true, last = t0; const f = () => { if (on) { ++out.frames; requestAnimationFrame(f); } }; requestAnimationFrame(f); const seen = new PerformanceObserver(l => l.getEntries().forEach(e => { out.long += e.duration; out.longest = Math.max(out.longest, e.duration); })); seen.observe({ entryTypes: ['longtask'] }); const tick = () => { const now = performance.now(); out.late = Math.max(out.late, now - last - 20); last = now; ++out.ticks; if (now - t0 < 4000) return setTimeout(tick, 20); on = false; seen.disconnect(); out.took = Math.round(now - t0); out.long = Math.round(out.long); out.late = Math.round(out.late); done(out); }; setTimeout(tick, 20); })`;
async function measure(what) {
  const said = async p => { const t = Date.now(); await p.evaluate(() => 1); const ping = Date.now() - t; return { ping, ...await p.evaluate(PAGE) }; };
  for (const [name, p] of [['Soul’s window', a], ['the browser', b]]) console.log(`  ${what}, ${name}:`, JSON.stringify(await said(p).catch(e => e.message.slice(0, 200))));
  console.log(`  ${what}, work:\n${load()}`);
}
test('what is slow', { timeout: 400000 }, async () => {
  await measure('in the studio');
  const sources = await a.evaluate(() => soul.core.state.music.sources), mix = sources.find(s => s.mode === 'send'); await run(a, 'sendDaw', { source: mix.id });
  await measure('sending DAW sound'); looked = false; look('now');
  await a.evaluate(() => { const s = document.createElement('style'); s.id = 'plain'; s.textContent = '* { backdrop-filter: none !important; }'; document.head.append(s); }); await measure('without frosted glass here');
  await b.evaluate(() => { const s = document.createElement('style'); s.textContent = '* { backdrop-filter: none !important; }'; document.head.append(s); }); await measure('without frosted glass in either');
  await b.evaluate(() => { document.body.style.display = 'none'; }); await measure('with the browser’s page hidden');
  await a.evaluate(() => { document.body.style.display = 'none'; }); await measure('with both hidden');
});
