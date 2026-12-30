// Playing on the page: two people in two browsers' worth of storage, on one server.
import { describe, test } from 'node:test';
import { PAD, assert, person, rest, skip, soul, walkTo, PATIENCE } from './sports.page.mjs';
import { TRUST } from '../server/sports/match.mjs';
/** Listens in on the server for one jump shot. The result says whether the call was the right one for what the page sent and when it came. */
function overhear(page) {
  const { play } = soul.sports.games.in.get(page.id), own = play.act, got = {}; play.act = (id, what, m) => { if (id === page.id && (what === 'shoot' || what === 'release')) got[what] = m; const r = own.call(play, id, what, m); if (id === page.id && what === 'shoot') got.ideal = play.players.get(id).act?.ideal; return r; };
  return (shot, real, near) => { delete play.act; const { ideal } = got, came = (got.release?.at ?? Infinity) - got.shoot.at, held = got.release?.held; if (got.release) assert.ok(Math.abs(held - real) < near, `held ${real} ms, and the page said ${held}`);
    const called = Math.min(came + TRUST, Math.max(came - TRUST, held)) - ideal, forThem = came > ideal + 380 && shot.off >= 330; assert.ok(forThem || Math.abs(shot.off - called) < 3, `held ${held}, came after ${came}, called ${shot.off}`); };
}
const PICTURES = process.env.SOUL_PICTURES, shoot = (page, name) => PICTURES && page.picture(`${PICTURES}/page-${name}.png`);
/** Holds the shoot key for as long as the meter on the page says, as an eye would. */
async function jumper(page) { await page.key('j', true); await page.until('soul.app.sport.game?.meter?.sure', 3000); const asked = Date.now(), left = await page.run('(() => { const m = soul.app.sport.game?.meter; return m ? m.ideal - (performance.now() - m.at) : 0; })()'); await rest(Math.max(0, left - (Date.now() - asked) - 4)); await page.key('j', false); }

describe('on the page', { concurrency: true }, () => {
// Everybody who shoots around shares one court, so these two take turns.
describe('shooting around', { concurrency: 1 }, () => {
test('shooting around: walk, dribble, shoot, and the meter answers', { skip, timeout: 90000 * PATIENCE }, async () => {
  const page = await person('Shooter'); await page.click('Shoot around'); await page.until('soul.app.sport.game?.last?.phase === "live"');
  assert.ok(await page.until('soul.app.sport.game.hasBall || null', 6000).catch(() => null) || await walkTo(page, ...(await page.run('(() => { const b = soul.app.sport.game.last.b[0]; return [b[0], b[2]]; })()'))), 'got to a ball');
  await page.until('soul.app.sport.game.hasBall', 6000); assert.ok(await walkTo(page, 9.5, 0.5), 'walked to the spot');
  await page.run('window.heard = []; soul.core.on("game", m => { if (m.what === "tick") heard.push(...m.e ?? []); })'); await page.tap('u'); await page.until('heard.some(e => e.what === "move" && e.id === soul.app.state.me.id && e.kind === "crossover")', 3000); await rest(500);
  // How long the key was really down, by the page's own clock: a busy computer may let go late, and then late is the right answer.
  await page.run('window.hold = {}; for (const n of ["keydown", "keyup"]) addEventListener(n, e => { if (e.code === "KeyJ" && !e.repeat) hold[n] = performance.now(); }, true)');
  const right = overhear(page); await jumper(page); const shot = await page.until('heard.find(e => e.what === "shot" && e.id === soul.app.state.me.id)', 4000); assert.equal(shot.id, page.id); right(shot, await page.run('hold.keyup - hold.keydown'), 60); await shoot(page, 'around');
  assert.deepEqual(page.errors, []); await page.tap('Escape'); await page.click('Leave', '.sheet button'); await page.until('!soul.app.sport.game', 5000); await page.close();
});

test('a controller plays: stick, shot, right stick dribble, vibration, menus', { skip, timeout: 90000 * PATIENCE }, async () => {
  const page = await person('Pad Player', 'court', { before: PAD }); await page.until('soul.app.sport.input.padId'); await page.run('push(12, true)'); await rest(120); await page.run('push(12, false)');
  await page.click('Shoot around'); await page.until('soul.app.sport.game?.last?.phase === "live"'); await page.run('window.heard = []; soul.core.on("game", m => { if (m.what === "tick") heard.push(...m.e ?? []); })');
  // Steers with the left stick until it holds a ball at the free throw line.
  await page.until(`(() => { const g = soul.app.sport.game, m = g.mine, b = g.last.b[0], [x, z] = g.hasBall ? [8.4, 0] : [b[0], b[2]], d = Math.hypot(x - m[1], z - m[3]); pad.axes[0] = d < 0.4 ? 0 : (x - m[1]) / d; pad.axes[1] = d < 0.4 ? 0 : (z - m[3]) / d; return g.hasBall && d < 0.6; })()`, 15000); await page.run('pad.axes[0] = pad.axes[1] = 0'); await rest(300);
  await page.run('pad.axes[2] = 1'); await page.until('heard.some(e => e.what === "move" && e.id === soul.app.state.me.id && e.kind === "crossover")', 3000); await page.run('pad.axes[2] = 0'); await rest(600); await page.run('pad.axes[3] = 1'); await page.until('heard.some(e => e.what === "move" && e.id === soul.app.state.me.id && e.kind === "stepback")', 3000); await page.run('pad.axes[3] = 0'); await rest(700);
  const right = overhear(page); await page.run('push(2, true)'); await page.until('soul.app.sport.game?.meter?.sure', 3000); await page.run('new Promise(done => { const m = soul.app.sport.game.meter; setTimeout(done, m.ideal - (performance.now() - m.at) - 14); }).then(() => push(2, false))'); const shot = await page.until('heard.find(e => e.what === "shot" && e.id === soul.app.state.me.id)', 4000); right(shot, 0, Infinity);
  const hints = await page.run('document.querySelector(".hud .keys").innerText'); assert.match(hints, /RT/); await page.run('pad.id = "DualSense Wireless Controller (STANDARD GAMEPAD Vendor: 054c Product: 0ce6)"'); await page.until('/R2/.test(document.querySelector(".hud .keys").innerText)', 4000);
  await page.run('soul.app.sport.input.shake(1, 1, 50)'); assert.ok(await page.run('pad.shaken.length') > 0, 'it shook'); await page.run('push(9, true)'); await page.until('soul.app.ui.sheet', 3000); await page.run('push(9, false)'); assert.deepEqual(page.errors, []); await page.close();
});

});

test('two people play a private game to its end, and both see the same score', { skip, timeout: 170000 * PATIENCE }, async () => {
  const [one, two] = await Promise.all([person('Home Side'), person('Away Side')]); await one.click('To 7'); await one.click('Computer players may fill in', 'label'); await one.click('Private'); const code = await one.until('soul.app.sport.lobby?.code');
  await two.fill('.board input[name=code]', code); await two.click('Join'); await Promise.all([one, two].map(p => p.until('soul.app.sport.lobby?.people.length === 2'))); if (await two.run('soul.app.sport.lobby.people.find(p => p.id === soul.app.state.me.id).team') === 0) await two.click('Go here'); await one.until('new Set(soul.app.sport.lobby.people.map(p => p.team)).size === 2'); await shoot(one, 'lobby');
  await one.click('Start'); await Promise.all([one, two].map(p => p.until('soul.app.sport.game?.last?.phase === "live"', 9000)));
  const drift = [], greens = [0, 0]; let pictured = false; for (const p of [one, two]) await p.run('window.heard = []; soul.core.on("game", m => { if (m.what === "tick") heard.push(...m.e ?? []); })');
  const turn = async (page, n) => { while (await page.run('!!soul.app.sport.game')) {
    const s = await page.run('(() => { const g = soul.app.sport.game, s = g?.last, m = g?.mine; if (!m) return null; const p = g.players.get(g.me); return { ball: g.hasBall, clear: s.clear, phase: s.phase, x: m[1], z: m[3], bx: s.b[0][0], bz: s.b[0][2], state: s.b[0][3], off: Math.hypot(p.x - m[1], p.z - m[3]) }; })()'); if (!s) { await rest(50); continue; }
    drift.push(s.off); if (s.phase !== 'live') { await rest(80); continue; }
    if (s.ball && s.clear) await walkTo(page, 4.6, s.z > 0 ? 2 : -2, 0.7, 1500); else if (s.ball) { await walkTo(page, 8.4, s.z > 0 ? 1.6 : -1.6, 0.8, 1300); if (await page.run('soul.app.sport.game?.hasBall && !soul.app.sport.game.last.clear')) { await jumper(page).catch(() => page.key('j', false)); if (!pictured && n === 0) { pictured = true; await shoot(page, 'game'); } } }
    else if (s.state === 'held') { await page.key('l', true); await walkTo(page, s.bx + 1, s.bz * 0.9, 0.5, 250); await page.key('l', false); } else await walkTo(page, s.bx, s.bz, 0.4, 500); } };
  const limit = setTimeout(() => { const g = soul.sports.games.in.get(one.id); if (g?.play) { g.play.score = [6, 6]; limit.forced = true; } }, 85000); await Promise.all([turn(one, 0), turn(two, 1)]); clearTimeout(limit);
  const [a, b] = await Promise.all([one, two].map(p => p.until('soul.app.sport.over && { score: soul.app.sport.over.score, mine: soul.app.sport.over.results[soul.app.state.me.id] }', 5000))); await shoot(one, 'over');
  for (const [i, p] of [one, two].entries()) greens[i] = await p.run('heard.filter(e => e.what === "shot" && e.id === soul.app.state.me.id).map(e => [e.grade, e.off])');
  drift.sort((x, y) => x - y); console.log('score', a.score, limit.forced ? '(moved on to 6 all after 85 s)' : '(played out)', 'shots', JSON.stringify(greens), 'own player ahead of the server by', drift[drift.length >> 1].toFixed(2), 'm in the middle,', drift[Math.floor(drift.length * 0.99)].toFixed(2), 'm at worst but one in a hundred');
  assert.deepEqual(a.score, b.score); assert.notEqual(a.mine.won, b.mine.won); assert.ok(drift[Math.floor(drift.length * 0.95)] < 1.7, 'your own player stays near where the server has them'); assert.deepEqual([...one.errors, ...two.errors], []); await Promise.all([one.close(), two.close()]);
});

test('HORSE, a game with computers, and watching one', { skip, timeout: 90000 * PATIENCE }, async () => {
  const [one, two] = await Promise.all([person('Setter'), person('Watcher')]); await one.click('2v2'); await one.click('Open to all'); await one.until('soul.app.sport.lobby'); await one.click('Start'); await one.until('soul.app.sport.game?.players.size === 4');
  const id = soul.sports.games.in.get(one.id).id; await two.click('Look again'); await two.until(i => !!document.querySelector(`[data-game="${i}"] button`), 6000, id); await two.click('Watch', `[data-game="${id}"] button`); await two.until('soul.app.sport.game?.watching && soul.app.sport.game.players.size === 4 && soul.app.sport.game.last?.phase === "live"', 9000); await rest(6000); await shoot(two, 'watching'); await two.click('Leave game').catch(() => {}); await two.until('!soul.app.sport.game', 5000);
  await one.tap('Escape'); await one.click('Leave', '.sheet button'); await one.until('!soul.app.sport.game', 5000); await one.click('On we go').catch(() => {}); await one.click('HORSE'); await one.click('PIG'); await one.click('Private'); const code = await one.until('soul.app.sport.lobby?.code'); await two.fill('.board input[name=code]', code); await two.click('Join'); await one.until('soul.app.sport.lobby?.people.length === 2'); await one.click('Start');
  await Promise.all([one, two].map(p => p.until('soul.app.sport.game?.last?.horse?.word === "PIG" && soul.app.sport.game.last.phase === "live"', 9000))); const first = await one.run('soul.app.sport.game.last.horse.turn') === one.id ? one : two; await jumper(first); await first.until('soul.app.sport.result || soul.app.sport.game.last.horse.turn !== soul.app.state.me.id', 9000); await shoot(first, 'horse'); assert.deepEqual([...one.errors, ...two.errors], []); await Promise.all([one.close(), two.close()]);
});
});
