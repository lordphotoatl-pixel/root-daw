// A DAW's sound goes from one page to another while both play the new party games. The DAW is the stand-in from companion.mjs, not a real one. Run it by itself. One game: SOUL_ONLY=karts
import test, { before, after } from 'node:test';
import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { fileURLToPath } from 'node:url';
import { createSoul } from '../server/app.mjs';
import { Companion } from './companion.mjs';
import { launch } from './browser.mjs';

const dist = path.join(path.dirname(fileURLToPath(import.meta.url)), '..', 'dist'), folder = mkdtempSync(path.join(tmpdir(), 'soul-party-sound-')), wait = ms => new Promise(done => setTimeout(done, ms)); let soul, browser, app, a, b;
before(async () => {
  soul = await createSoul({ folder, client: dist, trustProxy: true }); const server = `http://127.0.0.1:${await soul.listen(0, '127.0.0.1')}`; browser = await launch(); app = new Companion(dist);
  const open = async (url, name) => { const page = await browser.page(url, { width: 1000, height: 700 }); await page.until('the page', () => window.soul?.core.state?.stage && soul.core.state.stage !== 'start'); await page.run(async (s, n) => { soul.app.ui.view = 'plan'; if (s) await soul.core.do('server', { url: s }); await soul.core.do('signup', { name: n, password: 'password1', role: 'Artist' }); await soul.core.do('enter', { studio: 'arcade' }); }, name === 'tone' ? server : null, name); return page; };
  a = await open(await app.start() + '?test', 'tone'); b = await open(server + '/?test', 'Mika'); for (const p of [a, b]) await p.until('a line', () => [...soul.core.mesh.lines.values()].some(l => l.pc.connectionState === 'connected' && l.music.readyState === 'open'));
  for (const p of [a, b]) await p.run(() => { window.stall = 0; let last = performance.now(); setInterval(() => { const now = performance.now(); window.stall = Math.max(window.stall, now - last); last = now; }, 5); });
  app.play(200); await a.run(async () => { await soul.core.do('settings', { musicQuality: 'full' }); await soul.core.do('sendDaw', { source: 1 }); }); await b.until('the song', () => Object.values(soul.app.levels).some(l => l.music > 0.02)); await wait(1500);
});
after(async () => { app?.close(); await browser?.close(); await soul?.close(); rmSync(folder, { recursive: true, force: true }); });

const gaps = () => b.run(() => Math.max(0, ...Object.values(soul.app.levels).map(l => l.gaps ?? 0)));
for (const [game, options] of Object.entries({ karts: { players: 8 }, pool: {}, bowling: {}, darts: {}, ceelo: { players: 4 }, sample: { players: 4 }, bars: { players: 4 }, pads: {} }).filter(([g]) => !process.env.SOUL_ONLY || process.env.SOUL_ONLY === g)) test(`DAW sound has no gaps while two people open and play ${game}`, async () => {
  const had = await gaps(); for (const p of [a, b]) { p.problems = []; await p.run(() => { window.stall = 0; }); } await a.run(g => { soul.app.openGames(); return soul.app.play('sit', { game: g, fresh: true }).then(() => 1); }, game); const id = await a.until('a seat', g => soul.core.state.games.table?.game === g && soul.core.state.games.table.id, game); for (const [k, v] of Object.entries(options)) await a.run((n, value) => soul.app.play('act', { move: 'set', name: n, value }).then(() => 1), k, v);
  await b.run((t, g) => { soul.app.openGames(); return soul.app.play('sit', { game: g, table: t }).then(() => 1); }, id, game); await b.until('a seat beside them', () => soul.core.state.games.table?.seated); for (const p of [a, b]) await p.until('the start button', () => { const q = [...document.querySelectorAll('.moves button')].find(o => /^Start/.test(o.innerText)); q?.click(); return !!q; }); await a.until('the game', () => soul.core.state.games.table.view.phase === 'on');
  // Whoever's turn it is throws, shoots or drives, over and over, with the same keys a person has.
  for (const p of [a, b]) await p.run(() => { const send = (type, code) => window.dispatchEvent(new KeyboardEvent(type, { code, bubbles: true })); let on = false; window.keys = setInterval(() => { on = !on; for (const c of ['Space', 'KeyW', 'KeyF', 'KeyJ']) send(on ? 'keydown' : 'keyup', c); }, 350); });
  let quiet = 0; for (let i = 0; i < 35; ++i) { await wait(200); if (!await b.run(() => Object.values(soul.app.levels).some(l => l.music > 0.02))) ++quiet; } for (const p of [a, b]) await p.run(() => { clearInterval(window.keys); for (const code of ['Space', 'KeyW', 'KeyF', 'KeyJ']) window.dispatchEvent(new KeyboardEvent('keyup', { code, bubbles: true })); });
  const lost = await gaps() - had; console.log(`  ${game}: gaps ${lost}, quiet ${quiet}, longest pause ${Math.round(await a.run(() => window.stall))} and ${Math.round(await b.run(() => window.stall))} ms`); assert.equal(lost, 0); assert.equal(quiet, 0); assert.deepEqual([...a.problems, ...b.problems], []); for (const p of [a, b]) await p.run(() => soul.app.play('stand').then(() => 1)); await a.until('up', () => !soul.core.state.games.table);
});
