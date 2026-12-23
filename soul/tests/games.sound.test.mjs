// A DAW's sound goes from one page to another while both play football. The DAW is the stand-in from companion.mjs, not a real one.
import test, { before, after } from 'node:test';
import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { fileURLToPath } from 'node:url';
import { createSoul } from '../server/app.mjs';
import { Companion } from './companion.mjs';
import { launch } from './browser.mjs';

const dist = path.join(path.dirname(fileURLToPath(import.meta.url)), '..', 'dist'), folder = mkdtempSync(path.join(tmpdir(), 'soul-games-sound-')), wait = ms => new Promise(done => setTimeout(done, ms));
let soul, browser, app, a, b;
before(async () => {
  soul = await createSoul({ folder, client: dist, trustProxy: true }); const server = `http://127.0.0.1:${await soul.listen(0, '127.0.0.1')}`; browser = await launch(); app = new Companion(dist);
  const open = async (url, name) => { const page = await browser.page(url, { width: 1000, height: 700 }); await page.until('the page', () => window.soul?.core.state?.stage && soul.core.state.stage !== 'start'); await page.run(async (s, n) => { soul.app.ui.view = 'plan'; if (s) await soul.core.do('server', { url: s }); await soul.core.do('signup', { name: n, password: 'password1', role: 'Artist' }); await soul.core.do('enter', { studio: 'arcade' }); }, name === 'tone' ? server : null, name); return page; };
  a = await open(await app.start() + '?test', 'tone'); b = await open(server + '/?test', 'Mika');
  for (const p of [a, b]) await p.until('a line', () => [...soul.core.mesh.lines.values()].some(l => l.pc.connectionState === 'connected' && l.music.readyState === 'open'));
  // Notes the longest time the page was too busy to answer, which is what would hold sound up.
  for (const p of [a, b]) await p.run(() => { window.stall = 0; let last = performance.now(); setInterval(() => { const now = performance.now(); window.stall = Math.max(window.stall, now - last); last = now; }, 5); });
});
after(async () => { app?.close(); await browser?.close(); await soul?.close(); rmSync(folder, { recursive: true, force: true }); });

const listen = async seconds => { const start = await b.run(() => { window.stall = 0; return Math.max(0, ...Object.values(soul.app.levels).map(l => l.gaps ?? 0)); }); await a.run(() => { window.stall = 0; }); let quiet = 0; for (let i = 0; i < seconds * 5; ++i) { await wait(200); if (!await b.run(() => Object.values(soul.app.levels).some(l => l.music > 0.02))) ++quiet; } return { gaps: await b.run(() => Math.max(0, ...Object.values(soul.app.levels).map(l => l.gaps ?? 0))) - start, quiet, sender: Math.round(await a.run(() => window.stall)), listener: Math.round(await b.run(() => window.stall)) }; };
test('DAW sound has no gaps while both people play football', async () => {
  app.play(30); await a.run(async () => { await soul.core.do('settings', { musicQuality: 'full' }); await soul.core.do('sendDaw', { source: 1 }); }); await b.until('the song', () => Object.values(soul.app.levels).some(l => l.music > 0.02)); await wait(1500);
  const before = await listen(8); console.log('  no game:', JSON.stringify(before));
  await a.run(() => soul.app.openGames('football')); await a.until('a seat', () => soul.core.state.games.table?.seated); await b.run(() => soul.app.openGames('football')); await a.until('both', () => Object.keys(soul.core.state.games.table.names).length === 2); await a.click('Kick off'); await b.until('kick-off', () => soul.core.state.games.table.view.phase === 'on');
  await a.key('keyDown', 'KeyD', 'd', 68); const during = await listen(12); await a.key('keyUp', 'KeyD', 'd', 68); console.log('  football:', JSON.stringify(during));
  assert.equal(during.gaps, 0); assert.equal(during.quiet, 0); assert.ok(await b.run(() => soul.app.live.frames.length > 2)); assert.deepEqual([...a.problems, ...b.problems], []);
});
