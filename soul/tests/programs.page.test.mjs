// The small panels for Echo, Root, Kiln and Stomp: where they show up, that every one of their controls reaches Root and answers, and that they go when their program does.
import test from 'node:test';
import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { fileURLToPath } from 'node:url';
import { createSoul } from '../server/app.mjs';
import { Companion } from './companion.mjs';
import { Root } from './root.mjs';
import { launch } from './browser.mjs';

const dist = path.join(path.dirname(fileURLToPath(import.meta.url)), '..', 'dist'), PICTURES = process.env.SOUL_PICTURES, wait = ms => new Promise(done => setTimeout(done, ms));

test('the panels for the other programs', { timeout: 240000 }, async t => {
  const folder = mkdtempSync(path.join(tmpdir(), 'soul-panels-')), soul = await createSoul({ folder, client: dist }), server = `http://127.0.0.1:${await soul.listen(0, '127.0.0.1')}`, app = new Companion(dist), browser = await launch();
  // Root's half without the app between them: the page's line is the same.
  const root = new Root(path.join(folder, 'remote.json')); let on = false; root.put = m => { if (on) app.say({ t: 'programs', open: true, ...(m.state && { state: m.state }), ...(m.levels && { levels: m.levels }), ...(m.error && { error: m.error, did: m.do }) }); };
  const push = app.asked.push.bind(app.asked); app.asked.push = m => { if (m.t === 'programs') { on = m.on; if (on) root.tell(); } if (m.t === 'program') root.act(m); return push(m); };
  const page = await browser.page(`${await app.start()}?test`, { width: 1360, height: 860 }), errors = page.problems;
  const go = place => page.run(p => { const { app } = soul, w = app.world; w.placeNow = () => p; }, place), panels = () => page.run(() => [...document.querySelectorAll('.remote')].map(e => e.getAttribute('aria-label')));
  const shows = (what, names) => page.until(what, n => JSON.stringify([...document.querySelectorAll('.remote')].map(e => e.getAttribute('aria-label'))) === n, JSON.stringify(names));
  const did = async (what, more) => { for (let i = 0; i < 100; ++i) { const m = root.did.at(-1); if (m?.do === what && (!more || more(m))) return m; await wait(30); } throw new Error(`Root never heard ${what}: ${JSON.stringify(root.did.slice(-4))}`); };
  const slide = (label, v) => page.run((l, value) => { const el = document.querySelector(`.remote input[aria-label="${l}"]`); el.focus(); el.value = value; el.dispatchEvent(new Event('input', { bubbles: true })); el.dispatchEvent(new Event('change', { bubbles: true })); }, label, v);
  const picture = async name => { if (PICTURES) { await wait(500); await page.picture(`${PICTURES}/panels-${name}.png`); } };
  t.after(async () => { app.close(); await browser.close(); await soul.close(); rmSync(folder, { recursive: true, force: true }); });

  await page.until('the page', () => window.soul?.core.state?.stage && soul.core.state.stage !== 'start');
  await page.run(async url => { const { core } = soul; await core.do('server', { url }); const { home } = await core.do('signup', { name: 'tone', password: 'password1', role: 'Engineer' }); soul.app.ui.insists = true; await soul.app.enter(home); }, server);
  await page.until('the room', () => !!soul.app.world?.room && !!soul.app.room);
  await go(null); await wait(300); assert.deepEqual(await panels(), [], 'nothing in the middle of the room'); assert.ok(on, 'the app was asked to look for the programs');

  await go('booth'); await shows('Echo in the booth', ['Echo']); await picture('echo');
  await page.click('Record a take', '.remote'); await did('echo.record'); await page.click('Stop recording', '.remote'); await did('echo.stop'); await page.until('take 3', () => document.querySelector('.remote').innerText.includes('Take 3'));
  await page.click('Take the last one back', '.remote'); await did('echo.undoTake'); await page.click('Hear yourself', '.remote'); await did('echo.monitor', m => m.value === true);
  await slide('Tune', 0.8); await did('echo.tune', m => m.value === 0.8); await slide('Space', 0.1); await did('echo.space', m => m.value === 0.1); await page.click('Open Echo', '.remote'); await did('show', m => m.value === 'echo');
  root.levels({ input: 0.5, master: [0.1, 0.1], tracks: {} }); await page.until('the meter', () => parseFloat(document.querySelector('.remote .mt').style.getPropertyValue('--l')) > 80);

  await go('desk'); await shows('Root and Kiln at the desk', ['Root', 'Kiln']); root.levels({ input: 0, master: [0.3, 0.3], tracks: { a: 0.6, b: 0.4, c: 0.2, d: 0.7 } }); await picture('root-kiln');
  await page.click('Play', '.p-root'); await did('play'); await page.click('Stop', '.p-root'); await did('stop'); await page.click('Record', '.p-root'); await did('record'); await page.click('Record', '.p-root'); await did('stop');
  await page.click('Mute Bass', '.remote'); await did('track.mute', m => m.id === 'b' && m.value === true); await page.click('Mute Bass', '.remote'); await did('track.mute', m => m.value === false); 
  // Pressed again before the panel is drawn anew, a switch still goes back.
  await page.until('Bass heard again', () => document.querySelector('.remote [title="Mute Bass"]').getAttribute('aria-pressed') === 'false' && !soul.core.state.programs.state.root.tracks.find(t => t.id === 'b').mute);
  await page.run(async () => { const b = document.querySelector('.remote [title="Mute Bass"]'), muted = () => soul.core.state.programs.state.root.tracks.find(t => t.id === 'b').mute, draw = soul.app.render, end = Date.now() + 5000; soul.app.render = () => {}; b.click(); while (!muted() && Date.now() < end) await new Promise(r => setTimeout(r, 20)); b.click(); soul.app.render = draw; soul.app.change(); return 1; }); await did('track.mute', m => m.value === false); assert.deepEqual(root.did.slice(-2).map(m => m.value), [true, false]);
  await page.click('Solo Keys', '.remote'); await did('track.solo', m => m.id === 'c'); await page.click('Choose Drums', '.remote'); await did('track.select', m => m.id === 'a');
  await page.until('Kiln on the chosen track', () => document.querySelector('.p-kiln').innerText.includes('Drums'));
  await slide('Drums volume', 1); assert.equal(Math.round((await did('track.volume', m => m.id === 'a')).value), 6); await slide('Drums volume', 0); assert.equal((await did('track.volume', m => m.value < 0)).value, -60);
  await page.click('Slow Burn', '.p-kiln'); await did('kiln.on', m => m.id === '1' && m.value === false); await slide('Ember EQ amount', 0.25); await did('kiln.amount', m => m.id === '0' && m.value === 0.25);
  await page.click('Open Root', '.remote'); await did('show', m => m.value === 'root'); await page.click('Open Kiln', '.remote'); await did('show', m => m.value === 'kiln');
  // The song's place goes by without the page drawing itself again.
  root.state.song.bar = 9; root.state.song.beat = 3; root.tell(); await page.until('bar 9', () => document.querySelector('[data-bar]').textContent === '9.3');

  await go('band'); await shows('Stomp by the instruments', ['Stomp']); await picture('stomp');
  await page.click('Ripple', '.remote'); await did('stomp.on', m => m.id === '1' && m.value === true); await slide('Blackjack 50 gain', 0.9); await did('stomp.gain', m => m.value === 0.9); await page.click('Open Stomp', '.remote'); await did('show', m => m.value === 'stomp');

  // Only what's open, and nothing once Root is gone.
  await go('desk'); await shows('both again', ['Root', 'Kiln']); root.state.open.kiln = false; root.tell(); await shows('Kiln closing', ['Root']); await wait(100);
  const name = '<img src=x onerror=boom()>'; root.state.root.tracks[0].name = name; root.state.song = { ...root.state.song, name }; root.tell(); await page.until('a strange name as plain words', n => document.querySelector('.p-root b.cut').textContent === n, name);
  root.state.song = null; root.state.root = { tracks: [] }; root.state.echo = root.state.kiln = root.state.stomp = null; root.tell(); await page.until('no song', () => document.querySelector('.p-root').innerText.includes('Open a song in Root')); root.state.open.kiln = true; root.tell(); await shows('Kiln without a song', ['Root', 'Kiln']); await go('booth'); await shows('Echo without a song', ['Echo']); await go('band'); await shows('Stomp without a song', ['Stomp']);
  app.say({ t: 'programs', open: false }); await shows('Root closing', []);
  for (const [w, h] of [[940, 520], [700, 640]]) { await page.say('Emulation.setDeviceMetricsOverride', { width: w, height: h, deviceScaleFactor: 1, mobile: false }); root.state = (await import('./root.mjs')).state(); root.tell(); for (const p of ['booth', 'desk', 'band']) { await go(p); await wait(350); await page.until('the panels to stop moving', () => [...document.querySelectorAll('.remote')].every(e => e.getAnimations().every(one => one.playState !== 'running'))); const out = await page.run(() => [...document.querySelectorAll('.remote')].filter(e => { const b = e.getBoundingClientRect(), v = document.querySelector('.world').getBoundingClientRect(); return b.left < v.left - 1 || b.right > v.right + 1 || b.top < v.top - 1; }).map(e => { const b = e.getBoundingClientRect(), v = document.querySelector('.world').getBoundingClientRect(); return [e.className, ...[b.left, b.right, b.top, v.left, v.right, v.top].map(Math.round)].join(' '); })); assert.deepEqual(out, [], `${p} at ${w}`); await picture(`${p}-${w}`); } }
  assert.deepEqual(errors, []);
});
