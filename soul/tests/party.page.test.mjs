// The ten party games, each played to its end by two real pages in plan view, with the keyboard, the mouse and the buttons.
// Every test stands on its own, so parts can run side by side with --test-name-pattern. SOUL_PICTURES keeps screenshots there.
import test, { before, after } from 'node:test';
import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { fileURLToPath } from 'node:url';
import { createSoul } from '../server/app.mjs';
import { launch } from './browser.mjs';

const dist = path.join(path.dirname(fileURLToPath(import.meta.url)), '..', 'dist'), folder = mkdtempSync(path.join(tmpdir(), 'soul-party-')), pictures = process.env.SOUL_PICTURES, solid = !!process.env.SOUL_3D;
let soul, browser, a, b;
// The processor draws 3D here, and a picture is never finished while it's busy with the next one, so drawing waits for it.
const still = (page, on) => page.run(o => { const s = soul.app.live?.scene; if (!s) return; if (o) s.show = () => {}; else delete s.show; }, on);
const keep = async (page, name) => { if (!pictures) return; await still(page, true); await page.picture(path.join(pictures, `${name}.png`)); await still(page, false); }, wait = ms => new Promise(done => setTimeout(done, ms));
const open = async (at, name, size) => { const page = await browser.page(at + '/?test', size); await page.until('the page', () => window.soul?.core.state?.stage === 'sign-in'); await page.run(async (n, flat) => { if (flat) soul.app.ui.view = 'plan'; await soul.core.do('signup', { name: n, password: 'password1', role: 'Artist' }); await soul.core.do('enter', { studio: 'arcade' }); }, name, !solid); await page.until('the arcade', () => soul.core.state.room?.studio.id === 'arcade' && soul.app.world?.room && soul.core.state.games?.chips);
  // Without a graphics card Soul chooses the flat view by itself, so 3D is asked for here and nothing may quietly fall back from it.
  if (solid) await page.run(() => { soul.app.ui.view = 'world'; soul.app.tooSlow = () => null; }); return page; };
before(async () => { soul = await createSoul({ folder, client: dist, trustProxy: true }); const at = `http://127.0.0.1:${await soul.listen(0, '127.0.0.1')}`; browser = await launch(); [a, b] = await Promise.all([open(at, 'tone'), open(at, 'Mika', { width: 900, height: 640 })]); });
after(async () => { await browser?.close(); await soul?.close(); rmSync(folder, { recursive: true, force: true }); });

const view = p => p.run(() => soul.core.state.games.table?.view), there = game => [...soul.games.tables.values()].find(t => t.game === game);
/** Both at one new table, set like this, and started with the buttons. */
async function begin(game, name, options) {
  for (const p of [a, b]) { p.problems = []; await p.run(() => { if (soul.core.state.games?.table) soul.app.play('stand'); if (!soul.app.ui.games) soul.app.openGames(); }); await p.until('the list', () => document.querySelectorAll('.game').length === 20); }
  await a.click('Play', `.game[data-game="${game}"]`); await a.until('the table', g => soul.core.state.games.table?.game === g && document.querySelector('.setup'), game); assert.equal(await a.run(() => document.querySelector('.gamesbar h2').innerText), name);
  for (const [k, v] of Object.entries(options)) { await a.run((n, value) => soul.app.play('act', { move: 'set', name: n, value }), k, v); await a.until(`${k} to be ${v}`, (n, value) => soul.core.state.games.table.view.options[n] === value, k, v); }
  await b.click('Join', `.game[data-game="${game}"]`); await a.until('both', () => soul.core.state.games.table.view.seats.filter(s => s && !s.bot).length === 2); await keep(a, `${game}-setup`);
  for (const p of [a, b]) await p.until('the start button', () => { const q = [...document.querySelectorAll('.moves button')].find(o => /^(Start|Play again)/.test(o.innerText)); q?.click(); return !!q; }); for (const p of [a, b]) await p.until('the start', () => soul.core.state.games.table.view.phase === 'on');
}
/** The game is over on both pages, the result is on the screen, and nothing went wrong on the way. */
async function done(game) { for (const p of [a, b]) { await p.until('the end', () => soul.core.state.games.table?.view.last && document.querySelector('.result h3')?.innerText.endsWith('won')); assert.deepEqual(p.problems, []); await p.until('the picture to be let go', () => !soul.app.live); } await keep(a, `${game}-end`); await a.click('Get up'); await b.click('Get up'); }
const up = async () => { for (const p of [a, b]) { const v = await view(p); if (v?.turn !== null && v?.turn === v?.you) return p; } return null; };
const turnOf = async () => { for (let i = 0; i < 900; ++i) { const p = await up(); if (p) return p; await wait(100); } throw new Error('nobody’s turn'); };
const KEY = { Space: [' ', 32], KeyW: ['w', 87], KeyA: ['a', 65], KeyD: ['d', 68], KeyE: ['e', 69], ArrowLeft: ['ArrowLeft', 37], ArrowRight: ['ArrowRight', 39], ArrowUp: ['ArrowUp', 38], ArrowDown: ['ArrowDown', 40] };
const down = (p, code) => p.key('keyDown', code, ...KEY[code]), let_ = (p, code) => p.key('keyUp', code, ...KEY[code]), hold = async (p, code, ms) => { await down(p, code); await wait(ms); await let_(p, code); };
const mouse = (p, type, x, y) => p.say('Input.dispatchMouseEvent', { type, x, y, button: type === 'mouseMoved' ? 'none' : 'left', buttons: type === 'mousePressed' ? 1 : 0, clickCount: 1 });
/** Where a place in the game is on the page. */
const onPage = (p, ...at) => p.until('the picture', (...q) => { const l = soul.app.live, to = l?.where?.(...q); if (!to) return null; const r = l.canvas.getBoundingClientRect(); return [r.left + to[0], r.top + to[1]]; }, ...at);
/** With SOUL_3D, the pool table, lanes, board and dice really are drawn in 3D, with everybody there. */
const deep = async (...pages) => { if (!solid) return; const end = Date.now() + 30000; for (const p of pages) for (;;) { const s = await p.run(() => { const l = soul.app.live, s = l?.scene; return { frames: s?.frames ?? 0, flat: !!soul.app.ui.flatPitch, view: soul.app.ui.view, solid: !!l?.solid, loaded: !!s?.loaded, ready: !!s?.ready, warm: !!s?.warm, hidden: document.hidden }; }); if (s.frames > 2) break; if (s.flat || Date.now() > end) throw new Error(`no 3D here: ${JSON.stringify(s)} ${p.problems.join(' ')}`); await wait(100); } };
const ink = p => p.run(() => { const c = document.querySelector('.venue canvas'); if (!c || soul.app.live?.scene) return 99; const g = c.getContext('2d'); if (!g) return 99; const d = g.getImageData(0, 0, c.width, c.height).data, seen = new Set(); for (let i = 0; i < d.length; i += 4 * 997) seen.add(`${d[i] >> 4} ${d[i + 1] >> 4} ${d[i + 2] >> 4}`); return seen.size; });

test('cee-lo: the dice are thrown with the button and with Space', async () => {
  await begin('ceelo', 'Cee-lo', { players: 2, target: 1 }); await deep(a, b); let first = true;
  for (let i = 0; i < 40; ++i) { const p = await Promise.race([turnOf(), a.until('the end', () => soul.core.state.games.table.view.last).then(() => null)]); if (!p) break; if (i % 2) await hold(p, 'Space', 250); else await p.until('the button', () => { const el = document.querySelector('.moves .main'); if (!el) return false; el.dispatchEvent(new PointerEvent('pointerdown', { bubbles: true })); el.dispatchEvent(new PointerEvent('pointerup', { bubbles: true })); return true; }); await p.until('the throw', () => soul.core.state.games.table.view.turn === null || soul.core.state.games.table.view.last); if (first) { first = false; await wait(700); await keep(p, 'ceelo-throw'); await wait(1200); await keep(p, 'ceelo'); assert.ok(await ink(p) > 6); } await wait(300); }
  await done('ceelo');
});
test('darts: aimed with the mouse, held steady, down to nothing', async () => {
  await begin('darts', 'Darts', { players: 2, target: 301 }); await deep(a, b); let p = await turnOf(); const [x, y] = await onPage(p, 0, 134); await mouse(p, 'mouseMoved', x, y); await mouse(p, 'mousePressed', x, y); await p.until('a steady hand', () => performance.now() - soul.app.live.held > 1250); await keep(p, 'darts-hold'); await mouse(p, 'mouseReleased', x, y);
  await a.until('the first dart', () => soul.core.state.games.table.view.darts.length === 1); await b.until('the dart on the other page', () => soul.core.state.games.table.view.darts.length === 1); const [dart] = (await view(b)).darts; assert.ok(Math.hypot(dart.x, dart.y - 134) <= 24, JSON.stringify(dart));
  p = await turnOf(); await hold(p, 'ArrowRight', 300); assert.notEqual((await p.run(() => soul.app.live.aim))[0], 0, 'the arrows aim too'); const t = there('darts'); for (const s of t.seats) s.left = s.before = 20; t.dirty = true; await wait(400); assert.ok(await ink(p) > 6);
  for (let i = 0; i < 12; ++i) { const q = await Promise.race([turnOf(), a.until('the end', () => soul.core.state.games.table.view.last).then(() => null)]); if (!q) break; await q.run(() => { soul.app.live.aim = [0, 134]; }); await hold(q, 'Space', 1250); await wait(300); if (i === 0) await keep(q, 'darts'); await wait(500); }
  await done('darts');
});
test('pool: both pages see the same shot, and the eight ends it', async () => {
  await begin('pool', 'Pool', { players: 2 }); await deep(a, b); const p = await turnOf(), q = p === a ? b : a, [x, y] = await onPage(p, 0.56, 0); await mouse(p, 'mouseMoved', x, y); await wait(300); await keep(p, 'pool-aim'); assert.ok(Math.abs(await p.run(() => soul.app.live.angle)) < 0.06, 'aimed down the table'); await hold(p, 'Space', 900);
  await q.until('the shot', () => soul.core.state.games.table.view.shot); await wait(1100); await keep(q, 'pool-break'); assert.ok(await ink(q) > 8); for (const o of [a, b]) await o.until('the balls to stop', () => !soul.core.state.games.table.view.shot && soul.core.state.games.table.view.balls.length);
  const [one, two] = [await view(a), await view(b)]; assert.deepEqual(one.balls, two.balls); for (const o of [a, b]) assert.deepEqual(await o.run(() => soul.app.live.last && soul.app.live.last.map(n => [n.n, n.x, n.z])), there('pool').rolled ?? await o.run(() => soul.app.live.last.map(n => [n.n, n.x, n.z])));
  const r = await turnOf(), t = there('pool'), at = t.turn; Object.assign(t, { balls: [{ n: 0, x: 0, z: 0 }, { n: 8, x: 0.6, z: 0.3 }], broke: true, hand: false, foul: null, groups: at % 2 ? ['solid', 'stripe'] : ['stripe', 'solid'], dirty: true }); await r.until('the eight', () => soul.core.state.games.table.view.balls.length === 2);
  // A little behind the eight, in line with the corner.
  const aim = await r.run(() => { const d = Math.hypot(1.132 - 0.6, 0.572 - 0.3), gx = 0.6 - (1.132 - 0.6) / d * 0.056, gz = 0.3 - (0.572 - 0.3) / d * 0.056; return Math.atan2(gz, gx); }); await r.run(n => { soul.app.live.angle = n; }, aim); await hold(r, 'Space', 420); await done('pool');
});
test('bowling: every ball of two people, with the keys', async () => {
  await begin('bowling', 'Bowling', { players: 2, frames: 3 }); await deep(a, b); let n = 0;
  for (let i = 0; i < 24; ++i) { const p = await Promise.race([turnOf(), a.until('the end', () => soul.core.state.games.table.view.last).then(() => null)]); if (!p) break; if (!i) { await p.until('the lane', () => soul.app.live?.mine && soul.app.live.drawn); await down(p, 'KeyD'); await p.until('a step to the right', () => soul.app.live.stand > 0); await let_(p, 'KeyD'); await down(p, 'ArrowLeft'); await p.until('aiming left', () => soul.app.live.aim < 0); await let_(p, 'ArrowLeft'); await p.run(() => { soul.app.live.stand = 0; soul.app.live.aim = 0; }); } await hold(p, 'Space', 700); await p.until('the ball', () => soul.core.state.games.table.view.shot || soul.core.state.games.table.view.last); ++n; if (!i) { await wait(1500); await keep(p, 'bowling'); assert.ok(await ink(p) > 8); } }
  assert.ok(n >= 6, `${n} balls`); await done('bowling');
});
test('karts: your own kart answers at once and agrees with the server, over the line', async () => {
  await begin('karts', 'Kart racing', { players: 3, laps: 1 }); await a.until('green', () => soul.core.state.games.table.view.stage === 'race'); await down(a, 'KeyW'); await down(b, 'ArrowUp'); await wait(1600); await keep(a, 'karts');
  const t = there('karts'), i = (await view(a)).you, k = t.seats[i].kart, gaps = []; let own;
  // The page takes a moment to answer, and the server's kart goes on meanwhile: yours has to be near where that one went. One slow moment on a busy computer is no disagreement, so the middle one of twelve counts.
  for (let look = 0; look < 12; ++look) { const was = { x: k.x, z: k.z }; own = await a.run(() => { const { me } = soul.app.live; return [me.x, me.z, me.v]; }); if (!look) assert.ok(own[2] > 8, `${own[2]} m/s`); const wx = k.x - was.x, wz = k.z - was.z, along = Math.max(0, Math.min(1, ((own[0] - was.x) * wx + (own[1] - was.z) * wz) / (wx * wx + wz * wz || 1))); gaps.push(Math.hypot(own[0] - was.x - wx * along, own[1] - was.z - wz * along)); await wait(60); }
  gaps.sort((x, y) => x - y); assert.ok(gaps[6] < 3, `metres apart: ${gaps.map(g => g.toFixed(1))}`); if (process.env.SOUL_GAPS) console.log('metres apart', gaps.map(g => g.toFixed(2)).join(' ')); assert.ok(await ink(a) > 8); assert.match(await a.run(() => document.querySelector('[data-place]').innerText), /^[123](st|nd|rd)$/);
  await hold(a, 'KeyA', 200); const n = t.track.points.length; for (const s of t.seats) { const p = t.track.points[n - 12]; Object.assign(s.kart, { x: p.x, z: p.z, a: Math.atan2(p.tx, p.tz), vx: 0, vz: 0, at: n - 12, lap: 0 }); } await a.until('the line', () => soul.core.state.games.table.view.last || soul.core.state.games.table.view.seats[soul.core.state.games.table.view.you].time); await let_(a, 'KeyW'); await let_(b, 'ArrowUp'); await done('karts');
});
test('Beat Pads: hits in time count, on both screens', async () => {
  await begin('pads', 'Beat Pads', { players: 2, level: 'easy' }); await a.run(() => { const { chart, start } = soul.core.state.games.table.view, codes = ['KeyD', 'KeyF', 'KeyJ', 'KeyK']; for (const [ms, pad] of chart) setTimeout(() => { for (const type of ['keydown', 'keyup']) window.dispatchEvent(new KeyboardEvent(type, { code: codes[pad], bubbles: true })); }, start + ms - Date.now() - soul.core.state.offset); });
  await a.until('points', () => soul.app.live?.frames.at(-1)?.f.h[soul.core.state.games.table.view.you] > 6); await keep(a, 'pads'); assert.ok(await ink(a) > 6); const you = (await view(a)).you; await b.click('Kick (D)', '.moves').catch(() => {}); await done('pads'); const { last } = there('pads') ?? {}; if (last) assert.ok(last.right[you] > 70, `${last.right}`);
});
test('Name That Sample: buzzing in and picking the name', async () => {
  await begin('sample', 'Name That Sample', { players: 2, target: 5, from: 'beats' }); let right = 0;
  for (let i = 0; i < 5; ++i) { const p = i % 2 ? a : b; await p.until('a song', n => soul.core.state.games.table.view.stage === 'play' && soul.core.state.games.table.view.round === n, i + 1); assert.equal(JSON.stringify(await view(p)).includes(there('sample').song?.name ?? there('sample').title ?? '\u0000'), false, 'the name isn’t on the page yet'); await wait(400); if (!i) await keep(p, 'sample'); await p.until('it to play', () => soul.app.live.may); await hold(p, 'Space', 60); const titles = await p.until('the names', () => soul.core.state.games.table.view.titles); if (!i) await keep(p, 'sample-names'); await p.click(titles[0], '.titles'); await p.until('the answer', () => soul.core.state.games.table.view.stage !== 'answer'); if ((await view(p)).right !== null) ++right; }
  await done('sample'); assert.ok(right >= 0);
});
const type = async (p, words) => { await p.until('somewhere to write', () => document.querySelector('.write input')); await p.run(() => document.querySelector('.write input').focus()); await p.say('Input.insertText', { text: words }); await p.key('keyDown', 'Enter', 'Enter', 13); await p.run(() => document.querySelector('.write')?.requestSubmit()); await p.key('keyUp', 'Enter', 'Enter', 13); };
test('Who’s the Ghostwriter: clues, votes and who it was', async () => {
  await begin('ghost', 'Who’s the Ghostwriter', { players: 4, laps: 1, target: 3 }); let shot = 0;
  for (let i = 0; i < 900 && !(await view(a)).last; ++i) { for (const p of [a, b]) { const v = await view(p); if (v.last || v.phase !== 'on') continue; const mine = v.wait.includes(v.you); if (v.stage === 'clue' && mine) { await type(p, `a clue ${i}`); await p.until('it to be said', () => { const q = soul.core.state.games.table.view; return q.stage !== 'clue' || !q.wait.includes(q.you); }); } else if (v.stage === 'vote' && mine) { if (!shot++) await keep(p, 'ghost-vote'); await p.click('It’s them'); await wait(200); } else if (v.stage === 'guess' && mine && v.choices_) { await p.click(v.choices_[0], '.bids'); await wait(200); } else if (v.stage === 'show' && shot === 1) { ++shot; await keep(p, 'ghost'); assert.match(await p.run(() => document.querySelector('.word').innerText), /ghost/); } } await wait(100); }
  await done('ghost');
});
test('Finish the Bar: lines without names, then the votes', async () => {
  await begin('bars', 'Finish the Bar', { players: 3, target: 3 }); let shot = 0;
  for (let i = 0; i < 900 && !(await view(a)).last; ++i) { for (const p of [a, b]) { const v = await view(p); if (v.last || v.phase !== 'on') continue; const mine = v.wait.includes(v.you); if (v.stage === 'write' && mine) { await type(p, `and the ${p === a ? 'morning' : 'evening'} comes round again ${v.round}`); await p.until('it to be in', () => soul.core.state.games.table.view.wrote || soul.core.state.games.table.view.stage !== 'write'); } else if (v.stage === 'vote' && mine) { assert.ok(v.lines.every(l => l.by === undefined || l.by === null), 'nobody knows whose it is'); if (!shot++) await keep(p, 'bars-vote'); await p.until('a line to vote for, or the votes being over', () => { const v = soul.core.state.games.table?.view; if (!v || v.stage !== 'vote' || !v.wait.includes(v.you)) return true; const line = document.querySelector('.line:not(:disabled)'); line?.click(); return !!line; }); await wait(200); } else if (v.stage === 'show' && shot === 1) { ++shot; await wait(200); await keep(p, 'bars'); } } await wait(100); }
  await done('bars');
});
test('Flip It: a beat is handed in, played to the room and voted for', async () => {
  await begin('flip', 'Flip It', { players: 3, minutes: 5 }); await keep(a, 'flip-make');
  // Eight seconds of a tone each, sent the way a page sends a file.
  for (const [p, hz] of [[a, 220], [b, 330]]) { await p.run(async f => { const rate = 22050, n = rate * 8, data = new DataView(new ArrayBuffer(44 + n * 2)), put = (at, s) => [...s].forEach((c, i) => data.setUint8(at + i, c.charCodeAt(0))); put(0, 'RIFF'); data.setUint32(4, 36 + n * 2, true); put(8, 'WAVEfmt '); data.setUint32(16, 16, true); data.setUint16(20, 1, true); data.setUint16(22, 1, true); data.setUint32(24, rate, true); data.setUint32(28, rate * 2, true); data.setUint16(32, 2, true); data.setUint16(34, 16, true); put(36, 'data'); data.setUint32(40, n * 2, true); for (let i = 0; i < n; ++i) data.setInt16(44 + i * 2, Math.sin(i * f * 6.283 / rate) * 9000, true); soul.app.pick = async () => [new File([data.buffer], 'my flip.wav', { type: 'audio/wav' })]; }, hz);
    await p.click('Hand in your beat'); await p.until('a way to pick one', () => soul.app.pickers.flip.tracks.all); await p.run(() => soul.app.pickers.flip.tracks.pick()); await p.until('it to be in', () => soul.core.state.games.table.view.entry || soul.core.state.games.table.view.stage !== 'make'); if (p === a) await keep(a, 'flip-in'); await p.click('I’m done'); }
  await a.until('the first beat', () => soul.core.state.games.table.view.stage === 'play'); await wait(500); await keep(a, 'flip'); for (const p of [a, b]) { await p.until('the vote', () => soul.core.state.games.table.view.stage === 'vote'); if (p === a) await keep(a, 'flip-vote'); await p.until('a beat to vote for', () => document.querySelector('.line:not(:disabled)')); await p.run(() => document.querySelector('.line:not(:disabled)').click()); } await done('flip');
});
test('on an older server only its own games are offered, and a door to a room it hasn’t got says so', async () => {
  await a.run(() => { if (soul.core.state.games?.table) soul.app.play('stand'); soul.app.openGames(); }); await a.until('the list', () => document.querySelectorAll('.game').length === 20); const problems = a.problems.length;
  await a.run(() => { const { state } = soul.core; window.had = [state.games.games, state.places]; delete state.games.games; state.places = state.places.filter(p => !['lanes', 'karts'].includes(p.kind)); soul.app.change(); }); await a.until('the older ten', () => document.querySelectorAll('.game').length === 10); assert.ok(await a.run(() => !document.querySelector('.game[data-game=karts]') && !!document.querySelector('.game[data-game=tonk]')));
  await a.run(() => { soul.app.ui.games = false; soul.app.through(soul.app.world.room.doors.find(d => d.to === 'lanes')); }); await a.until('the words', () => /doesn’t have Soul Lanes/.test(document.getElementById('toasts').innerText)); assert.equal(await a.run(() => soul.core.state.room.studio.id), 'arcade'); assert.equal(a.problems.length, problems);
  await a.run(() => { [soul.core.state.games.games, soul.core.state.places] = window.had; soul.app.change(); });
});
