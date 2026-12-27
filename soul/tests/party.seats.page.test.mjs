// Every number of players each of the ten party games allows, sat down and started on a real page: in 3D where there is 3D (it's drawn by the processor on a computer with no graphics card, so small),
// in the flat view for the others. Everybody has to be there, and nothing on the screen may be cut off, covered or nameless. One game: --test-name-pattern="^pool"
import test, { before, after } from 'node:test';
import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdirSync, mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { fileURLToPath } from 'node:url';
import { createSoul } from '../server/app.mjs';
import { launch } from './browser.mjs';
import { look } from './look.mjs';
import { Karts } from '../server/games/karts.mjs'; import { Pool } from '../server/games/pool.mjs'; import { Bowling } from '../server/games/bowling.mjs'; import { Darts } from '../server/games/darts.mjs'; import { Ceelo } from '../server/games/ceelo.mjs';
import { Ghostwriter } from '../server/games/ghostwriter.mjs'; import { NameSample } from '../server/games/namesample.mjs'; import { FinishBar } from '../server/games/finishbar.mjs'; import { BeatPads } from '../server/games/beatpads.mjs'; import { FlipIt } from '../server/games/flipit.mjs';

const dist = path.join(path.dirname(fileURLToPath(import.meta.url)), '..', 'dist'), folder = mkdtempSync(path.join(tmpdir(), 'soul-seats-')), pictures = process.env.SOUL_PICTURES, wait = ms => new Promise(done => setTimeout(done, ms));
const RULES = { karts: Karts, pool: Pool, bowling: Bowling, darts: Darts, ceelo: Ceelo, ghost: Ghostwriter, sample: NameSample, bars: FinishBar, pads: BeatPads, flip: FlipIt }, GAMES = Object.fromEntries(Object.entries(RULES).map(([id, R]) => [id, [...R.settings.players].sort((a, b) => a - b)])), SOLID = ['karts', 'pool', 'bowling', 'darts', 'ceelo'];
let soul, browser, at, n = 0;
before(async () => { if (pictures) mkdirSync(pictures, { recursive: true }); soul = await createSoul({ folder, client: dist, trustProxy: true }); at = `http://127.0.0.1:${await soul.listen(0, '127.0.0.1')}`; browser = await launch(); });
after(async () => { await browser?.close(); await soul?.close(); rmSync(folder, { recursive: true, force: true }); });

for (const [game, counts] of Object.entries(GAMES)) test(`${game} with ${counts.join(', ')}`, async () => {
  const solid = SOLID.includes(game), p = await browser.page(at + '/?test', { width: 940, height: 620 }), wrong = []; /* one address may only make five people an hour */ await p.say('Network.enable'); await p.say('Network.setExtraHTTPHeaders', { headers: { 'X-Forwarded-For': `10.9.0.${n + 1}` } }); await p.until('the page', () => window.soul?.core.state?.stage === 'sign-in');
  await p.run(async name => { soul.app.ui.view = 'plan'; await soul.core.do('signup', { name, password: 'password1', role: 'Artist' }); await soul.core.do('settings', { quality: 'low' }); await soul.core.do('enter', { studio: 'arcade' }); }, `Seat ${++n}`); await p.until('the arcade', () => soul.app.world?.room && soul.core.state.games?.chips);
  await p.run(three => { soul.app.ui.right = false; if (three) { soul.app.ui.view = 'world'; soul.app.tooSlow = () => null; } soul.app.openGames(); }, solid);
  for (const count of counts) {
    await p.run(g => soul.app.play('sit', { game: g, fresh: true }).then(() => 1), game); await p.until('the table', g => soul.core.state.games.table?.game === g && document.querySelector('.setup'), game); await p.run(k => soul.app.play('act', { move: 'set', name: 'players', value: k }).then(() => 1), count); await p.until(`${count} seats`, k => soul.core.state.games.table.view.options.players === k, count); await wait(150); for (const w of await p.run(look)) wrong.push(`${count}, before: ${w}`);
    await p.until('the start button', () => { const b = [...document.querySelectorAll('.moves button')].find(q => /^Start/.test(q.innerText)); b?.click(); return !!b; }); await p.until('the start', () => soul.core.state.games.table.view.phase === 'on'); const v = await p.run(() => soul.core.state.games.table.view); assert.equal(v.seats.filter(Boolean).length, count);
    if (solid) { await p.until(`${count} people in 3D`, k => { const s = soul.app.live?.scene; return s?.frames > 2 && s.people.filter(q => q?.c).length === k; }, count); await p.run(() => { soul.app.live.scene.show = () => {}; }); } else await wait(900);
    for (const w of await p.run(look)) wrong.push(`${count}: ${w}`); if (pictures) await p.picture(path.join(pictures, `${game}-${count}.png`)); if (solid) await p.run(() => { delete soul.app.live?.scene?.show; }); wrong.push(...p.problems.splice(0).map(q => `${count}: ${q}`)); await p.run(() => soul.app.play('stand').then(() => 1)); await p.until('up', () => !soul.core.state.games.table && !soul.app.live);
  }
  assert.deepEqual(wrong, []);
});
