// Two real pages at one table, playing spades, dominoes, Mixdown and Tonk to the end with the buttons people press. Needs `node build.mjs` first. SOUL_PICTURES keeps screenshots there.
import test, { before, after } from 'node:test';
import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { fileURLToPath } from 'node:url';
import { createSoul } from '../server/app.mjs';
import { launch } from './browser.mjs';

const dist = path.join(path.dirname(fileURLToPath(import.meta.url)), '..', 'dist'), folder = mkdtempSync(path.join(tmpdir(), 'soul-tables-')), pictures = process.env.SOUL_PICTURES, wait = ms => new Promise(done => setTimeout(done, ms)), quick = { pace: 0.05 };
let soul, browser, a, b;
const keep = async (page, name) => { if (pictures) await page.picture(path.join(pictures, `${name}.png`)); };
const open = async (at, name, size) => { const page = await browser.page(at + '/?test', size); await page.until('the page', () => window.soul?.core.state?.stage === 'sign-in'); await page.run(async n => { soul.app.ui.view = 'plan'; await soul.core.do('signup', { name: n, password: 'password1', role: 'Artist' }); await soul.core.do('enter', { studio: 'arcade' }); }, name); await page.until('the arcade', () => soul.core.state.room?.studio.id === 'arcade' && soul.app.world?.room && soul.core.state.games?.chips); return page; };
const table = page => page.run(() => soul.core.state.games.table);
const together = async (n, name) => { for (const p of [a, b]) { await p.run(() => { if (soul.core.state.games?.table) soul.app.play('stand'); if (!soul.app.ui.games) soul.app.openGames(); }); await p.until('the list', () => document.querySelectorAll('.game').length === 10); } await a.click('Play', `.game:nth-child(${n})`); await b.until('their table', g => [...document.querySelectorAll('.game')].some(q => /Join/.test(q.innerText) && q.innerText.includes(g)), name); await b.click('Join', `.game:nth-child(${n})`); for (const p of [a, b]) await p.until('both', () => soul.core.state.games.table?.view.seats.filter(s => s && !s.bot).length === 2); };
/** Presses what a person could, on both pages, until the game's over. Runs in the page, so it can't do anything the page doesn't offer. */
const press = () => { const v = soul.core.state.games.table?.view, q = s => [...document.querySelectorAll(s)].filter(e => !e.disabled && e.offsetParent), find = t => q('.moves button').find(e => e.innerText.startsWith(t)); if (!v || v.phase !== 'on' || v.turn !== v.you) return; const go = find('Bid 3') ?? q('.bids button')[3] ?? find('Solo') ?? find('Red') ?? find('Left') ?? find('Take from the deck') ?? find('Throw') ?? q('.hand.mine .pick').at(-1) ?? find('Keep') ?? find('Take'); go?.click(); };
const playOn = async (name, shots = () => false, ms = 150000, enough = v => v.phase !== 'on') => { const end = Date.now() + ms, taken = new Set(); while (Date.now() < end) { const t = await table(a); if (enough(t.view)) return t; for (const p of [a, b]) { const { view } = await table(p), shot = shots(view, p === a ? 'a' : 'b'); if (shot && !taken.has(shot)) { taken.add(shot); await wait(120); await keep(p, `${name}-${shot}`); } await p.run(press); } await wait(5); } throw new Error(`${name} didn’t end: ${JSON.stringify((await table(a)).view).slice(0, 500)}`); };
/** Both say they're ready, once both see these settings. */
const deal = async (words, options = {}) => { for (const p of [a, b]) await p.until('the settings', o => { const v = soul.core.state.games.table.view; return v.phase === 'waiting' && Object.entries(o).every(([k, x]) => v.options[k] === x); }, options).catch(async error => { const { view } = await table(p); throw new Error(`the settings were ${view.phase} ${JSON.stringify(view.options)}; ${error.message.slice(0, 1500)}`); }); const before = await a.run(() => { const v = soul.core.state.games.table.view; window.wasLast = JSON.stringify(v.last); return true; }); assert.ok(before); await a.click(words); await b.click(words); await a.until('a start', () => { const v = soul.core.state.games.table.view; return v.phase === 'on' || JSON.stringify(v.last) !== window.wasLast; }); };
/** Presses a setting, and waits until the table shows it: the number of seats moves everything below it. */
const set = async words => { await a.click(words, '.setup'); await a.until(`the setting “${words}”`, w => [...document.querySelectorAll('.setup button')].some(q => q.innerText.trim() === w && q.getAttribute('aria-pressed') === 'true'), words); };
const same = async () => { for (const p of [a, b]) await p.until('the end', () => soul.core.state.games.table.view.last && document.querySelector('.result')); const [x, y] = [await table(a), await table(b)]; assert.deepEqual(x.view.last, y.view.last); };
before(async () => { soul = await createSoul({ folder, client: dist, trustProxy: true, games: { spades: quick, dominoes: quick, mixdown: quick, tonk: quick } }); const at = `http://127.0.0.1:${await soul.listen(0, '127.0.0.1')}`; browser = await launch(); [a, b] = await Promise.all([open(at, 'tone'), open(at, 'Mika', { width: 900, height: 620 })]); });
after(async () => { await browser?.close(); await soul?.close(); rmSync(folder, { recursive: true, force: true }); });

test('spades: partners, a stake, and a whole game', async () => {
  await together(7, 'Spades'); await b.click('Sit here', '.around .place:nth-child(3)'); await a.until('partners', () => soul.core.state.games.table.view.seats[2] && !soul.core.state.games.table.view.seats[2].bot); await set('100'); await set('50 chips'); await b.until('the stake', () => soul.core.state.games.table.view.options.stake === 50 && soul.core.state.games.table.view.options.target === 100); await keep(a, 'spades-setup');
  await a.click('Deal, for 50 chips'); await b.until('asked too', () => /Ready/.test(document.querySelector('.around').innerText)); assert.equal((await table(b)).view.phase, 'waiting'); await b.click('Deal, for 50 chips'); await a.until('cards', () => document.querySelectorAll('.hand.mine .pick').length === 13);
  const end = await playOn('spades', (v, p) => p === 'a' && v.stage === 'bid' && v.turn === v.you ? 'bid' : v.trick?.length === 3 && v.turn === v.you ? `play-${p}` : v.summary ? 'summary' : null); await same(); await keep(a, 'spades-end'); assert.equal(end.view.last.winners.length, 2); const change = end.view.last.change[0]; assert.equal(Math.abs(change), 50); assert.equal(end.chips.balance + 0, 1000 + change);
});
test('spades for three and for two, everyone for themselves', async () => {
  for (const players of [3, 2]) { await together(7, 'Spades'); await set(String(players)); await set('100'); await deal('Deal', { players, target: 100 }); await a.until('cards', n => document.querySelectorAll('.hand.mine .pick').length === n, players === 3 ? 17 : 13); const end = await playOn(`spades${players}`, (v, p) => p === 'b' && v.stage === 'bid' && v.turn === v.you ? 'bid-b' : v.trick?.length === players - 1 && v.turn === v.you ? `play-${p}` : null, 90000, v => v.summary || v.last); assert.equal((end.view.last ?? end.view).scores.length, players); }
});
test('dominoes: a whole game', async () => {
  await together(8, 'Dominoes'); await set('3'); await set('Fives'); await set('50'); await b.until('the settings', () => soul.core.state.games.table.view.options.target === 50); await keep(b, 'dominoes-setup'); await deal('Deal', { players: 3, rules: 'fives', target: 50 }); await playOn('dominoes', (v, p) => v.line?.length === 7 ? `start-${p}` : v.line?.length > 13 ? `long-${p}` : v.summary ? `summary-${p}` : null); await same(); await keep(a, 'dominoes-end');
});
test('Mixdown: a whole round', async () => {
  await together(9, 'Mixdown'); await deal('Deal'); await playOn('mixdown', (v, p) => v.turn === v.you && v.seats.some(s => s.left < 5) ? `play-${p}` : v.owed ? 'owed' : v.quiet !== null && v.quiet !== undefined ? 'quiet' : null); await same(); await keep(a, 'mixdown-end');
});
test('Tonk: three games', async () => {
  await together(10, 'Tonk'); await set('10 chips'); for (let i = 0; i < 3; ++i) { await deal(`${i ? 'Play again' : 'Deal'}, for 10 chips`, { stake: 10 }); await playOn('tonk', (v, p) => v.drew ? `throw-${p}` : v.down?.length ? `down-${p}` : null); await same(); await keep(a, 'tonk-end'); }
});
test('tables in the room, and what somebody watching sees', async () => {
  await together(7, 'Spades'); await b.click('Get up'); await a.click('Deal'); await a.until('cards', () => document.querySelectorAll('.hand.mine .pick').length === 13); await b.click('Watch', '.game:nth-child(7)'); await b.until('the table', () => document.querySelector('.felt.cross')); assert.equal(await b.run(() => document.querySelectorAll('.hand.mine').length), 0); await keep(b, 'spades-watch'); await b.click('Take a seat'); await b.until('a hand', () => document.querySelectorAll('.hand.mine .pick').length > 0);
  for (const p of [a, b]) { await p.click('Get up'); await p.until('the list', () => !soul.core.state.games.table); } await a.click('Back to the room'); for (const game of ['spades', 'dominoes', 'mixdown', 'tonk']) { await a.run(g => { const d = soul.app.world.room.doors.find(q => q.game === g); Object.assign(soul.app.world.at, { x: d.x, z: d.z }); }, game); await a.until(game, g => document.querySelector('.near')?.innerText.toLowerCase().includes(`play ${g}`), game); } await keep(a, 'arcade-plan');
});
test('nothing went wrong on either page', () => assert.deepEqual([...a.problems, ...b.problems], []));
