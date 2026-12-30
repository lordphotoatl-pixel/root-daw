// The real thing: two computers in different places, the real program that makes the link, and the real internet between them.
// One runs `node tests/faraway.net.mjs host`, the other `node tests/faraway.net.mjs friend`. The link goes from one to the other through FAR_PASS, a command: `<command> put <file>` and `<command> get <file>`.
// The host is the installed Soul app when SOUL_APP_BINARY says where it is, and otherwise the page with a stand-in for the app. FAR_TUNNEL is cloudflared for that stand-in.
import assert from 'node:assert/strict';
import path from 'node:path';
import { spawn, spawnSync } from 'node:child_process';
import { mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { Companion } from './companion.mjs';

const { chromium } = createRequire(import.meta.url)('playwright'), here = path.dirname(fileURLToPath(import.meta.url)), dist = path.join(here, '..', 'dist'), folder = mkdtempSync(path.join(tmpdir(), 'soul-net-')), who = process.argv[2], real = process.env.SOUL_APP_BINARY, pictures = process.env.PIC;
if (pictures) mkdirSync(pictures, { recursive: true });
const wait = ms => new Promise(done => setTimeout(done, ms)), started = Date.now(), tell = (...x) => console.log(`${((Date.now() - started) / 1000).toFixed(1).padStart(6)} s  ${x.join(' ')}`);
const pass = (how, file) => { const [run, ...rest] = process.env.FAR_PASS.split(' '), r = spawnSync(run, [...rest, how, file], { encoding: 'utf8' }); if (r.status && how === 'put') console.log(r.stdout, r.stderr); return r.status === 0; };
const until = async (what, page, work, arg, ms = 60000) => { for (const end = Date.now() + ms; ;) { const v = await page.evaluate(work, arg).catch(e => { if (Date.now() > end) throw e; }); if (v) return v; if (Date.now() > end) { await see(page, `${who}-stuck`); throw new Error(`waited for ${what}: ${await page.evaluate(() => document.body.innerText.slice(0, 700))}`); } await wait(80); } };
const see = async (page, name) => pictures && page.screenshot({ path: path.join(pictures, `${name}.png`), timeout: 20000 }).catch(e => tell('no picture:', e.message.split('\n')[0]));
const press = (page, words) => page.getByRole('button', { name: words, exact: true }).first().click({ timeout: 30000 }), run = (page, name, args) => page.evaluate(([n, x]) => soul.core.do(n, x).then(v => v ?? null), [name, args]);
const FLAGS = ['--enable-unsafe-swiftshader', '--use-fake-device-for-media-stream', '--use-fake-ui-for-media-stream', '--autoplay-policy=no-user-gesture-required'];
const ready = async page => { await until('starting', page, () => window.soul?.core.state?.stage && soul.core.state.stage !== 'start'); await page.evaluate(() => { soul.app.ui.view = 'plan'; const real = navigator.mediaDevices.getUserMedia.bind(navigator.mediaDevices); navigator.mediaDevices.getUserMedia = () => real({ audio: { echoCancellation: false, noiseSuppression: false, autoGainControl: false } }); }); return page; };
/** As if their networks didn't let them find each other. */
const cutOff = page => page.evaluate(() => { const { mesh } = soul.core, hear = mesh.hear.bind(mesh); mesh.hear = (id, me, d) => hear(id, me, d.candidate ? { ...d, candidate: null } : d.description ? { ...d, description: { ...d.description, sdp: d.description.sdp.replace(/a=candidate.*\r\n/g, '') } } : d); for (const id of mesh.ids) mesh.close(id); soul.core.chooseLines(); });
const loud = () => { const id = soul.core.state.room.people.find(p => p.id !== soul.core.state.me.id)?.id, l = soul.app.levels[id]; return l?.voice > 0.02 ? l.voice : 0; };
const say = (page, text) => run(page, 'chat', { text }), told = (page, text, ms) => until(`“${text}”`, page, t => soul.core.state.chat.some(m => m.text === t && m.from !== soul.core.state.me.id), text, ms);
const lines = page => page.evaluate(async () => { const kinds = new Set(); for (const l of soul.core.mesh.lines.values()) (await l.pc.getStats()).forEach(r => { if (/-candidate$/.test(r.type)) kinds.add(`${r.type.split('-')[0]} ${r.candidateType}`); }); return `${JSON.stringify(Object.values(await soul.core.do('stats')))} ways known: ${[...kinds].sort().join(', ')}`; });
let browser, stop = () => {};
const late = setTimeout(() => { console.log('This took far too long'); stop(); process.exit(1); }, 900000);
const share = page => page.evaluate(() => { const { core } = soul; core.startMusic('file', 'A test tone'); let n = 0; const from = performance.now(); window.playing = setInterval(() => { while (n * 20 < performance.now() - from) { const s = new Float32Array(1920); for (let i = 0; i < 960; ++i) s[i * 2] = s[i * 2 + 1] = 0.3 * Math.sin((n * 960 + i) * 2 * Math.PI * 440 / 48000); core.sender.piece(s, { seconds: n / 50, beats: n / 25, bpm: 120, playing: true }); ++n; } }, 5); });
const hush = page => page.evaluate(() => { clearInterval(window.playing); return soul.core.do('stopMusic').then(() => null); });
/** Music from the other side: how long it holds out without a gap. */
async function listen(page, how) { await until('their music', page, () => Object.values(soul.app.levels).some(l => l.music > 0.1)); await wait(3000); const gaps = () => page.evaluate(() => Math.max(...Object.values(soul.app.levels).map(l => l.gaps ?? 0))), was = await gaps(); await wait(15000); tell(`music ${how}: ${await gaps() - was} gaps in 15 s, held ${await page.evaluate(() => Math.round(Math.max(...Object.values(soul.app.levels).map(l => l.held ?? 0)) * 1000))} ms`); }

/** Google and Discord come first once the website offers them, which it says a moment after the start; this test goes in by name. */
const byName = async page => { for (const end = Date.now() + 15000; Date.now() < end && !await page.evaluate(() => soul.core.state.site.open); await wait(200)); if (await page.getByRole('button', { name: 'Name and password', exact: true }).count()) await press(page, 'Name and password'); };

async function host() {
  let page;
  if (real) {
    const app = spawn(real, [], { env: { ...process.env, SOUL_FOLDER: path.join(folder, 'settings') }, stdio: 'inherit' }); stop = () => app.kill();
    for (const end = Date.now() + 90000; !page;) { try { browser ??= await chromium.connectOverCDP('http://127.0.0.1:9333'); page = browser.contexts().flatMap(c => c.pages()).find(p => /\/index\.html/.test(p.url())); } catch { /* not there yet */ } if (Date.now() > end) throw new Error('Soul’s window didn’t come'); await wait(500); }
    await until('the page', page, () => document.readyState === 'complete' && document.querySelector('form'));      // it's the page people get, so the test only reaches in from here
    if (!await page.evaluate(() => !!window.soul)) { const u = new URL(page.url()); u.searchParams.set('test', ''); await page.goto(u.href); }
  } else {
    const app = new Companion(dist), server = spawn(process.execPath, [path.join(here, '..', 'dist-server', 'soul-server.mjs'), '--port=8787', `--client=${dist}`, `--data=${folder}`, `--tunnel=${process.env.FAR_TUNNEL}`], { stdio: ['ignore', 'pipe', 'inherit'] }); await new Promise(done => server.stdout.once('data', done)); stop = () => { app.close(); server.kill(); };
    app.host = () => ({ url: 'http://192.168.7.7:8787', local: 'http://127.0.0.1:8787', key: readFileSync(path.join(folder, 'host.key'), 'utf8') }); browser = await chromium.launch({ args: FLAGS, ...(process.env.SOUL_BROWSER && { channel: process.env.SOUL_BROWSER }) }); page = await (await browser.newContext({ permissions: ['microphone'], viewport: { width: 1360, height: 860 } })).newPage(); await page.goto(await app.start() + '?test');
  }
  await ready(page); await byName(page); await press(page, 'Make my studio'); await until('the question which server', page, () => soul.app.ui.sheet?.name === 'server'); await press(page, 'Start it'); await until('the server', page, () => !soul.app.ui.sheet && soul.core.state.hosting); assert.equal(await page.evaluate(() => soul.core.state.hosting.far), true);
  await byName(page); await page.fill('input[autocomplete=username]', 'tone'); await page.fill('input[type=password]', 'password1'); await press(page, 'Make my studio'); await until('being in', page, () => soul.core.state.room?.people.length === 1 && soul.core.state.desk);
  await press(page, 'Invite'); const asked = Date.now(); await press(page, 'Make a link'); const link = await until('the link', page, () => { if (soul.app.ui.sheet?.wrong) throw new Error(soul.app.ui.sheet.wrong); return document.querySelector('.sheet .link')?.textContent; }, null, 120000);
  assert.match(link, /^https:\/\/[a-z0-9-]+\.trycloudflare\.com\/#pin&join=[\w-]{20}$/); const pin = await page.evaluate(() => document.querySelector('.pinned b').textContent); tell(`the link was there after ${((Date.now() - asked) / 1000).toFixed(1)} s; Soul reached it itself: ${await page.evaluate(() => soul.core.state.hosting.sure)}`); if (await page.evaluate(() => soul.core.state.hosting.looking)) { await see(page, 'host-wait'); await page.waitForFunction(() => !soul.core.state.hosting.looking, null, { timeout: 320000 }); tell(`Soul said to wait, until ${((Date.now() - asked) / 1000).toFixed(1)} s`); }
  await see(page, 'host-link');
  writeFileSync(path.join(folder, 'link.txt'), `${link}\n${pin}`); assert.ok(pass('put', path.join(folder, 'link.txt'))); await page.keyboard.press('Escape');
  await until('a friend', page, () => soul.core.state.room.people.length === 2, null, 600000); tell('a friend came in'); await run(page, 'mic', { on: true }); await run(page, 'talk', { on: true });
  await until('hearing the friend', page, loud); await wait(4000); tell('voice, first way:', await lines(page)); await see(page, 'host-together');
  await share(page); await told(page, 'heard the music'); await hush(page);
  await cutOff(page); await say(page, 'cut'); await until('going round', page, () => soul.core.mesh.detours.length === 1); await until('hearing the friend through the server', page, loud); await wait(5000); tell('voice, through the server:', await lines(page), JSON.stringify(await page.evaluate(() => [...soul.core.mixer.people.values()].map(p => p.speech && { held: p.speech.held, gaps: p.speech.gaps }).filter(Boolean))));
  await share(page); await told(page, 'heard the music again'); await hush(page);
  const name = (await told(page, 'sent', 240000)) && await until('the file', page, () => soul.core.state.desk?.files.find(f => f.name === 'big.wav')); assert.equal(name.size, 120e6); tell('the friend’s 120 MB file arrived'); await say(page, 'bye'); await wait(1500);
}
async function friend() {
  const file = path.join(folder, 'link.txt'); for (const end = Date.now() + Number(process.env.FAR_PATIENCE ?? 600) * 1000; !pass('get', file); await wait(5000)) assert.ok(Date.now() < end, 'no link came');
  const [link, pin] = readFileSync(file, 'utf8').trim().split('\n'); tell('got the link'); browser = await chromium.launch({ args: FLAGS }); const page = await (await browser.newContext({ permissions: ['microphone'], viewport: { width: 1360, height: 860 } })).newPage(), problems = []; page.on('pageerror', e => problems.push(e.stack));
  const at = Date.now(); for (let i = 0; ; ++i) { try { await page.goto(link.replace('/#', '/?test#'), { timeout: 30000 }); break; } catch (e) { tell('not yet:', e.message.split('\n')[0]); assert.ok(i < 12); await wait(5000); } } await ready(page); tell(`the page was there after ${((Date.now() - at) / 1000).toFixed(1)} s`); await see(page, 'friend-door');
  await page.fill('.pin input', pin); await page.fill('input[autocomplete=username]', 'Ana'); await press(page, 'Go in'); await until('being in the studio', page, () => soul.core.state.room?.people.length === 2); await run(page, 'mic', { on: true }); await run(page, 'talk', { on: true });
  await until('hearing the host', page, loud); await wait(3000); tell('voice, first way:', await lines(page)); await see(page, 'friend-studio');
  await listen(page, 'first way'); await say(page, 'heard the music'); await told(page, 'cut'); await cutOff(page); await until('going round', page, () => soul.core.mesh.detours.length === 1); await until('hearing the host through the server', page, loud); await wait(4000); tell('voice, through the server:', await lines(page), JSON.stringify(await page.evaluate(() => [...soul.core.mixer.people.values()].map(p => p.speech && { held: p.speech.held, gaps: p.speech.gaps }).filter(Boolean))));
  await listen(page, 'through the server'); await say(page, 'heard the music again');
  const sent = Date.now(); await page.evaluate(async () => { const b = new Uint8Array(120e6); for (let i = 0; i < b.length; i += 60000) crypto.getRandomValues(b.subarray(i, i + 60000)); b.set(new TextEncoder().encode('RIFF0000WAVE')); await soul.core.do('upload', { blob: new Blob([b]), name: 'big.wav' }); }); tell(`120 MB sent in ${((Date.now() - sent) / 1000).toFixed(0)} s`); await say(page, 'sent'); await told(page, 'bye'); assert.deepEqual(problems, []);
}
let failed = false;
try { await (who === 'host' ? host() : friend()); tell('Everything worked.'); } catch (error) { failed = true; console.error(error); }
clearTimeout(late); await Promise.race([browser?.close().catch(() => {}), wait(5000)]); stop(); await wait(800); try { rmSync(folder, { recursive: true, force: true, maxRetries: 5 }); } catch { /* it's a borrowed computer */ } process.exit(failed ? 1 : 0);
