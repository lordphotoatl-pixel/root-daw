// Every test stands on its own, so parts can run side by side with --test-name-pattern.
// Two real pages playing each other, in plan view, which is what a computer without a graphics card gets. SOUL_PICTURES keeps screenshots there.
import test, { before, after } from 'node:test';
import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { fileURLToPath } from 'node:url';
import { createSoul } from '../server/app.mjs';
import { launch } from './browser.mjs';

const dist = path.join(path.dirname(fileURLToPath(import.meta.url)), '..', 'dist'), folder = mkdtempSync(path.join(tmpdir(), 'soul-page-')), pictures = process.env.SOUL_PICTURES;
let soul, browser, a, b;
const keep = async (page, name) => { if (pictures) await page.picture(path.join(pictures, `${name}.png`)); };
const wait = ms => new Promise(done => setTimeout(done, ms));
const open = async (at, name, size) => { const page = await browser.page(at + '/?test', size); await page.until('the page', () => window.soul?.core.state?.stage === 'sign-in'); await page.run(async n => { soul.app.ui.view = 'plan'; await soul.core.do('signup', { name: n, password: 'password1', role: 'Artist' }); await soul.core.do('enter', { studio: 'arcade' }); }, name); await page.until('the arcade', () => soul.core.state.room?.studio.id === 'arcade' && soul.app.world?.room && soul.core.state.games?.chips); return page; };
const lobby = async p => { await p.run(() => { if (soul.core.state.games?.table) soul.app.play('stand'); if (!soul.app.ui.games) soul.app.openGames(); }); await p.until('the list', () => document.querySelectorAll('.game').length === 10); };
const table = page => page.run(() => soul.core.state.games.table);
before(async () => { soul = await createSoul({ folder, client: dist, trustProxy: true }); const at = `http://127.0.0.1:${await soul.listen(0, '127.0.0.1')}`; browser = await launch(); [a, b] = await Promise.all([open(at, 'tone'), open(at, 'Mika', { width: 900, height: 620 })]); });
after(async () => { await browser?.close(); await soul?.close(); rmSync(folder, { recursive: true, force: true }); });

test('walking up to a table offers its game', async () => {
  await a.run(() => { const d = soul.app.world.room.doors.find(q => q.game === 'poker'); Object.assign(soul.app.world.at, { x: d.x, z: d.z }); }); await a.until('the offer', () => document.querySelector('.near')?.innerText.includes('Play Poker')); await keep(a, 'arcade-plan');
  await a.click('Games'); await a.until('the list', () => document.querySelectorAll('.game').length === 10); await keep(a, 'lobby');
});
test('two people and two computer players play poker with the buttons', async () => {
  await lobby(a); await lobby(b); await a.click('Play', '.game:nth-child(1)'); await b.click('Join', '.game'); await a.until('company', () => soul.core.state.games.table?.view.seats.filter(Boolean).length === 2); await a.until('a computer player', () => { const v = soul.core.state.games.table.view; if (v.seats.filter(s => s?.bot).length >= 2) return true; if (!v.may) soul.app.play('act', { move: 'bot' }); return false; });
  let hands = 0, was, shot = false; const end = Date.now() + 240000;
  for (let i = 0; Date.now() < end && hands < 2; ++i) {
    // Whoever has lost everything brings more, as anyone would. The computer players don't play on by themselves.
    for (const p of [a, b]) { const t = await table(p); if (!t) continue; await p.run(() => [...document.querySelectorAll('.moves button')].find(q => /^(Top up|Add [\d,]+ chips)/.test(q.innerText))?.click()); if (t.view.may) { const raising = i % 5 === 0 && t.view.may.raise; await p.run(m => [...document.querySelectorAll('.moves button')].find(q => q.innerText.startsWith(m))?.click(), raising ? t.view.price ? 'Raise' : 'Bet' : t.view.may.check ? 'Check' : 'Call'); } if (p === a) { if (t.view.may && t.view.board.length >= 3 && !shot) { shot = true; await keep(a, 'poker'); } if (t.view.phase === 'show' && was !== 'show') { ++hands; await wait(150); await keep(a, 'poker-end'); } was = t.view.phase; } }
    await wait(100);
  }
  assert.ok(hands >= 2, `${hands} hands`); await a.click('Get up'); await b.click('Get up'); await a.until('the list', () => !soul.core.state.games.table);
});
const rich = () => soul.games.chips.store.run('UPDATE games_chips SET balance = 1000, held = 0, filled = 0');
test('poker: somebody who lost everything can bring more and play on', async () => {
  await lobby(a); await lobby(b); for (const p of [a, b]) await p.until('the last table to be cleared', () => !soul.core.state.games.tables.length); rich();
  await a.click('Play', '.game:nth-child(1)'); await b.until('their table', () => /Join/.test(document.querySelector('.game')?.innerText)); await b.click('Join', '.game'); await a.until('both', () => soul.core.state.games.table?.view.seats.filter(Boolean).length === 2);
  const t = [...soul.games.tables.values()].find(q => q.game === 'poker'); for (const s of t.seats) if (s) Object.assign(s, { stack: 0, held: 0, cards: null }); Object.assign(t, { phase: 'waiting', turn: null, until: null, board: [], results: null, open: false, dirty: true }); soul.games.chips.store.run('UPDATE games_chips SET balance = 0, held = 0');
  for (const p of [a, b]) { await p.click('Top up to 1,000', '.moves'); await p.click('Add 1,000 chips', '.moves'); } await a.until('the next hand', () => soul.core.state.games.table.view.phase === 'preflop'); assert.deepEqual((await table(b)).view.seats.filter(Boolean).map(s => s.stack + s.bet), [1000, 1000]);
  await a.click('Get up'); await b.click('Get up'); await a.until('the list', () => !soul.core.state.games.table);
});
test('blackjack: a bet and a hand to the end', async () => {
  rich();
  await lobby(a);
  await a.click('Play', '.game:nth-child(2)'); await a.until('the table', () => soul.core.state.games.table?.game === 'blackjack'); await a.click('Bet 50'); await a.until('cards', () => soul.core.state.games.table.view.dealer.cards.length); await wait(300); await keep(a, 'blackjack'); await a.until('the end', () => { const v = soul.core.state.games.table.view; if (v.may.length) [...document.querySelectorAll('.moves button')].find(q => q.innerText === 'Stand')?.click(); return v.phase === 'done'; }); assert.equal((await table(a)).view.dealer.cards.includes('??'), false); await keep(a, 'blackjack-end'); await a.click('Get up');
});
test('football: the keys move your player on both screens', async () => {
  await lobby(a); await lobby(b);   await a.click('Play', '.game:nth-child(3)'); await b.click('Join', '.game:nth-child(3)'); await a.until('both', () => Object.keys(soul.core.state.games.table?.names ?? {}).length === 2); await a.click('Kick off'); await a.until('kick-off', () => soul.core.state.games.table.view.phase === 'on');
  const { view } = await table(a), where = p => p.run(i => soul.app.live.frames.at(-1)?.f.m[i], view.you), before = await b.until('frames', i => soul.app.live.frames.at(-1)?.f.m[i], view.you); await a.key('keyDown', 'KeyS', 's', 83); await wait(900); const there = await where(b); await keep(a, 'football'); await a.key('keyUp', 'KeyS', 's', 83);
  assert.ok(there[1] > before[1] + 1.5, `${before} to ${there}`); await wait(300); const [x, y] = await where(b); await wait(250); if ((await table(a)).view.phase === 'on') assert.ok(Math.hypot((await where(b))[0] - x, (await where(b))[1] - y) < 2.2, 'and stop when the key is up'); await a.click('Get up'); await b.click('Get up');
});
test('Pong, Codebreaker and Minefield work with the mouse', async () => {
  await lobby(a);   await a.click('Play', '.game:nth-child(4)'); await a.click('Start'); await a.until('a rally', () => soul.app.live?.frames.length > 2); await wait(500); await keep(a, 'pong'); await a.click('Get up');
  await a.click('Play', '.game:nth-child(5)'); await a.click('Start'); await a.until('a start', () => soul.core.state.games.table.view.phase === 'on'); for (const guess of [['Red', 'Blue', 'Green', 'White'], ['Amber', 'Amber', 'Violet', 'Red']]) { for (const c of guess) await a.click(c, '.moves'); await a.click('Guess'); } await a.until('two guesses', () => document.querySelectorAll('.coders .row').length === 2); const { view: code } = await table(a); assert.deepEqual(code.seats.find(Boolean).rows.map(r => r.guess), [[0, 3, 2, 5], [1, 1, 4, 0]]); await keep(a, 'code'); await a.click('Get up');
  await a.click('Play', '.game:nth-child(6)'); await a.click('Row 5, column 6: covered'); await a.until('open ground', () => document.querySelectorAll('.mines .open').length > 0); await keep(a, 'mines');
  await a.click('Back to the room'); await a.until('the room', () => !document.querySelector('.games') && soul.app.world.paused === false);
});
test('two people play Pong, Codebreaker and Minefield together', async () => {
  const both = async (n, game) => { await lobby(a); await lobby(b); for (const p of [a, b]) await p.until('the last table to be cleared', () => !soul.core.state.games.tables.length); await a.click('Play', `.game:nth-child(${n})`); await b.until('their table', g => [...document.querySelectorAll('.game')].some(q => /Join/.test(q.innerText) && q.innerText.includes(g)), game); await b.click('Join', `.game:nth-child(${n})`); for (const p of [a, b]) await p.until('both', () => soul.core.state.games.table?.view.seats.filter(Boolean).length === 2).catch(async error => { console.log('  the tables:', ...await Promise.all([a, b].map(q => q.run(() => JSON.stringify([soul.core.state.games.tables, soul.core.state.games.table?.id, document.getElementById('toasts').innerText]))))); throw error; }); };
  const up = async () => { await a.click('Get up'); await b.click('Get up'); await a.until('the list', () => !soul.core.state.games.table); await b.until('the list', () => !soul.core.state.games.table); };
  await both(4, 'Pong'); await a.click('Start'); for (const p of [a, b]) await p.until('a rally', () => soul.app.live?.frames.length > 2); const bats = p => p.run(() => soul.app.live.frames.at(-1).f);
  await Promise.all([a.key('keyDown', 'KeyW', 'w', 87), b.key('keyDown', 'KeyS', 's', 83)]); for (const p of [a, b]) await p.until('both bats to move', () => { const [left, right] = soul.app.live.frames.at(-1).f.p; return left < -0.3 && right > 0.3; }); const [one, two] = await Promise.all([bats(a), bats(b)]); await keep(b, 'pong-two'); await Promise.all([a.key('keyUp', 'KeyW', 'w', 87), b.key('keyUp', 'KeyS', 's', 83)]);
  for (const s of [one, two]) { const [left, right] = s.p; assert.ok(left < -0.3 && right > 0.3, JSON.stringify(s)); } await up();
  await both(5, 'Codebreaker'); await a.click('Start'); for (const p of [a, b]) await p.until('a start', () => soul.core.state.games.table.view.phase === 'on');
  for (const c of ['Red', 'Blue', 'Green', 'White']) await a.click(c, '.moves'); await a.click('Guess'); await b.until('their marks', () => document.querySelectorAll('.coders .row').length === 1); const seen = (await table(b)).view.seats.filter(Boolean).flatMap(s => s.rows); assert.equal(seen.length, 1); assert.equal(seen[0].guess, null, 'but not their guess'); assert.equal((await table(b)).view.code ?? null, null);
  for (const c of ['Amber', 'Amber', 'Violet', 'Red']) await b.click(c, '.moves'); await b.click('Guess'); await a.until('both rows', () => document.querySelectorAll('.coders .row').length === 2); await keep(b, 'code-two'); await up();
  await both(6, 'Minefield'); await a.click('Row 5, column 6: covered'); await b.until('the same ground', () => document.querySelectorAll('.mines .open').length > 0); const hidden = await b.until('somewhere covered', () => [...document.querySelectorAll('.mines button')].find(q => q.getAttribute('aria-label').endsWith('covered'))?.getAttribute('aria-label')); await b.click('Digging'); await b.click(hidden);
  await a.until('their flag', () => document.querySelectorAll('.mines button[aria-label$=flag]').length === 1); await keep(a, 'mines-two'); assert.deepEqual((await table(a)).view.cells, (await table(b)).view.cells); await up();
});
test('football in 3D for one and from above for the other, and back again', async () => {
  if (await a.run(() => !!soul.app.ui.games)) await a.click('Back to the room'); await a.run(async () => { soul.app.ui.insists = true; await soul.core.do('settings', { quality: 'low' }); soul.app.setView('world'); }); await lobby(a); await lobby(b);
  await a.click('Play', '.game:nth-child(3)'); await b.click('Join', '.game:nth-child(3)'); await a.until('both', () => Object.keys(soul.core.state.games.table?.names ?? {}).length === 2); await a.click('Kick off'); await a.until('eight characters', () => soul.app.live?.pitch?.frames > 3 && soul.app.live.pitch.men.every(m => m.c)); await a.until('kick-off', () => soul.core.state.games.table.view.phase === 'on'); assert.equal(await b.run(() => !!soul.app.live.pitch), false);
  const { view } = await table(a), stands = () => a.run(i => { const m = soul.app.live.pitch.men[i]; return [m.c.group.position.x, m.c.group.position.z]; }, view.you), was = await stands(); await a.key('keyDown', 'KeyS', 's', 83); await a.until('them running', (i, z) => soul.app.live.pitch.men[i].c.group.position.z > z + 1.5, view.you, was[1]); await keep(a, 'football-3d'); await keep(b, 'football-above'); await a.key('keyUp', 'KeyS', 's', 83);
  // Drawn by a processor a picture can be a second old, so they're compared once they've stopped.
  let apart; for (const end = Date.now() + 20000; ;) { const [now, [x, z]] = await Promise.all([stands(), b.run(i => soul.app.live.frames.at(-1).f.m[i], view.you)]); apart = Math.hypot(now[0] - x, now[1] - z); if (apart < 2.5) break; assert.ok(Date.now() < end, `the other page has them ${apart} m away`); await wait(200); } assert.deepEqual(await a.run(() => soul.app.live.pitch.men.filter(m => m.words).map(m => m.words).sort()), ['Mika', 'You']);
  await a.click('Plan'); await a.until('the pitch from above', () => soul.app.live && !soul.app.live.pitch && soul.app.live.frames.length > 1); await a.click('3D'); await a.until('3D again', () => soul.app.live?.pitch?.frames > 1);
  // A computer that has no 3D to give.
  await a.click('Plan'); await a.until('above', () => soul.app.live && !soul.app.live.pitch); await a.run(() => { window.real = HTMLCanvasElement.prototype.getContext; HTMLCanvasElement.prototype.getContext = function (kind, ...more) { return /webgl/.test(kind) ? null : window.real.call(this, kind, ...more); }; soul.app.ui.view = 'world'; soul.app.change(); }); await a.until('the pitch from above instead', () => (soul.app.ui.flatPitch || soul.app.ui.view === 'plan') && soul.app.live && !soul.app.live.pitch && soul.app.live.frames.length > 1); await a.run(() => { HTMLCanvasElement.prototype.getContext = window.real; soul.app.setView('plan'); });
  a.problems = a.problems.filter(p => !/WebGL context/.test(p)); await a.click('Get up'); await b.click('Get up');
});
test('the same room in 3D, which rests while a game without a 3D table is open', async () => {
  if (await a.run(() => !!soul.app.ui.games)) await a.click('Back to the room');
  await a.run(() => { soul.app.ui.insists = true; soul.core.state.settings.quality = 'low'; soul.app.setView('world'); }); try { await a.until('3D', () => { const w = soul.app.world; return w?.room && !w.paused && w.frames > 3 && w.renderer; }); } catch (error) { console.log('  the 3D view says:', JSON.stringify(await a.run(() => { const { app } = soul, w = app.world; return { view: app.ui.view, page: app.ui.page, games: app.ui.games, world: !!w, room: !!w?.room, paused: w?.paused, frames: w?.frames, renderer: !!w?.renderer, lost: w?.renderer?.getContext?.().isContextLost(), warm: w?.warm === w?.room, warming: w?.warming === w?.room, real: w?.real, toasts: document.getElementById('toasts').innerText }; }).catch(e => e.message)), a.problems.slice(-3)); throw error; } await a.run(() => { const d = soul.app.world.room.doors.find(q => q.game === 'blackjack'); Object.assign(soul.app.world.at, { x: d.x, z: d.z }); }); await a.until('the offer', () => document.querySelector('.near')?.innerText.includes('Play Blackjack')); await keep(a, 'arcade-3d');
  await a.key('keyDown', 'KeyE', 'e', 69); await a.key('keyUp', 'KeyE', 'e', 69); await a.until('blackjack', () => soul.core.state.games.table?.game === 'blackjack'); await a.until('a chair at the table', () => !!soul.app.tabletop && soul.app.world.paused === false); await a.click('Get up'); await a.until('up', () => !soul.app.tabletop);
  await a.run(() => soul.app.play('sit', { game: 'pong', fresh: true }).then(() => 1)); await a.until('rest', () => soul.app.world.paused === true); await a.click('Get up'); await a.click('Back to the room'); await a.until('the room', () => soul.app.world.paused === false);
});
test('to 3D, to the plan and back to 3D before the page is drawn once', async () => {
  await a.run(() => { soul.app.ui.insists = true; soul.app.setView('world'); }); await a.until('3D', () => !!soul.app.world && !soul.app.world.flat && !!soul.app.world.room); await a.run(() => { soul.app.setView('plan'); soul.app.setView('world'); }); await a.until('3D again', () => !!soul.app.world && !soul.app.world.flat && !!soul.app.world.room); await a.run(() => { soul.app.setView('plan'); soul.app.setView('world'); soul.app.setView('plan'); }); await a.until('the plan', () => soul.app.world?.flat);
});
test('straight from football to another game, without getting up first', async () => {
  await a.run(() => { soul.app.setView('plan'); soul.app.openGames(); return 1; }); for (let i = 0; i < 4; ++i) { await a.run(() => soul.app.play('sit', { game: 'football', fresh: true }).then(() => 1)); await a.until('the pitch', () => soul.core.state.games.table?.game === 'football' && !!soul.app.live); await a.run(async () => { await soul.app.play('sit', { game: 'pong', fresh: true }); for (let n = 0; n < 5; ++n) { soul.app.live?.draw(performance.now() + 100 + n * 100); await new Promise(done => setTimeout(done, 5)); } }); await a.until('the other game', () => soul.core.state.games.table?.game === 'pong'); } await a.click('Get up');
});
test('nothing went wrong on either page', () => assert.deepEqual([...a.problems, ...b.problems], []));
