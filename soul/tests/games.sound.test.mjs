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

const gaps = () => b.run(() => Math.max(0, ...Object.values(soul.app.levels).map(l => l.gaps ?? 0)));
const listen = async seconds => { const start = await b.run(() => { window.stall = 0; return Math.max(0, ...Object.values(soul.app.levels).map(l => l.gaps ?? 0)); }); await a.run(() => { window.stall = 0; }); let quiet = 0; for (let i = 0; i < seconds * 5; ++i) { await wait(200); if (!await b.run(() => Object.values(soul.app.levels).some(l => l.music > 0.02))) ++quiet; } return { gaps: await b.run(() => Math.max(0, ...Object.values(soul.app.levels).map(l => l.gaps ?? 0))) - start, quiet, sender: Math.round(await a.run(() => window.stall)), listener: Math.round(await b.run(() => window.stall)) }; };
for (const solid of [false, true]) test(`DAW sound has no gaps while both people play football${solid ? ', one of them in 3D' : ''}`, async () => {
  // The room comes first and gets time to settle, so that only the game is measured.
  if (solid) { await a.run(async () => { soul.app.ui.insists = true; await soul.core.do('settings', { quality: 'low' }); soul.app.setView('world'); }); await a.until('the room in 3D', () => !!soul.app.world?.warm && soul.app.world.warm === soul.app.world.room); await wait(2000); }
  app.play(30); await a.run(async () => { await soul.core.do('settings', { musicQuality: 'full' }); await soul.core.do('sendDaw', { source: 1 }); }); await b.until('the song', () => Object.values(soul.app.levels).some(l => l.music > 0.02)); await wait(1500);
  const before = await listen(5); console.log('  no game:', JSON.stringify(before));
  const had = await gaps(); await a.run(() => { window.stall = 0; soul.app.openGames('football'); }); await a.until('a seat', () => soul.core.state.games.table?.seated); await b.run(() => soul.app.openGames('football')); await a.until('both', () => Object.keys(soul.core.state.games.table.names).length === 2); await a.click('Kick off'); await b.until('kick-off', () => soul.core.state.games.table.view.phase === 'on');
  if (solid) {
    await a.until('3D', () => soul.app.live?.pitch?.frames > 1 || soul.app.ui.view === 'plan' || soul.app.ui.flatPitch); await wait(2500);
    // A computer that can't draw it fast enough beside the sound has to give 3D up by itself, and soon. Then the sound is judged as ever.
    if (await a.run(() => soul.app.live.pitch?.frames && soul.app.live.slow > 0.095)) { await a.until('3D to make way for the sound', () => soul.app.ui.flatPitch || soul.app.live.slow < 0.08); await wait(3000); }
    console.log('  drawn in 3D:', await a.run(() => !!soul.app.live.pitch));
  }
  await a.key('keyDown', 'KeyD', 'd', 68); const starting = Math.round(await a.run(() => window.stall)), gapsBefore = await gaps() - had, during = await listen(solid ? 15 : 8); await a.key('keyUp', 'KeyD', 'd', 68); console.log(`  football${solid ? ' in 3D' : ''}:`, JSON.stringify(during), 'longest pause while it opened:', starting, 'gaps while it opened:', gapsBefore);
  assert.equal(during.gaps, 0); 
  // Without a graphics card, opening anything in 3D holds the page up, the room as much as the pitch. So that is only written down here, not judged.
  if (!solid) assert.equal(gapsBefore, 0, 'gaps while the game opened'); assert.equal(during.quiet, 0); assert.ok(await b.run(() => soul.app.live.frames.length > 2)); assert.deepEqual([...a.problems, ...b.problems], []);
  await a.click('Get up'); await b.click('Get up'); await a.run(() => soul.core.do('stopMusic'));
});
