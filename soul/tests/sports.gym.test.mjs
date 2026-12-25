// The gym, the Gym & court page, a tournament and Soul beside a DAW, all on the real page.
import { describe, test } from 'node:test';
import { assert, person, rest, skip, soul, PATIENCE } from './sports.page.mjs';
const PICTURES = process.env.SOUL_PICTURES, shoot = (page, name) => PICTURES && page.picture(`${PICTURES}/page-${name}.png`);
/** Presses the real key at each moment of a workout, watching the same timeline a person does. */
async function sweat(page, keys) {
  await page.until('soul.app.sport.workout'); const at = Date.now(), now = await page.run('performance.now() - soul.app.sport.workout.t0'), beats = await page.run('soul.app.sport.workout.beats'), zero = at + (Date.now() - at) / 2 - now;
  // A few hundredths early or late, as people are: the gym gives nothing for a machine's timing.
  for (const [i, b] of beats.entries()) { await rest(Math.max(0, zero + b.at + 28 * Math.sin(i * 2.4) - Date.now() - 2)); if (b.key === 'press') await page.key(keys.press, true); else if (b.key === 'let go') await page.key(keys.press, false); else { await page.key(keys[b.key], true); page.key(keys[b.key], false); } }
  return page.until('soul.app.sport.done', 9000);
}
// One after another: four pages drawing at once are too much for a computer without a graphics card, and timing is what's tested.
describe('on the page', { concurrency: false }, () => {
for (const [station, name, keys] of [['bench', 'Bench press', { press: 'j' }], ['treadmill', 'Treadmill', { left: 'a', right: 'd' }]]) test(`${name}: pick it, do it, get stronger`, { skip, timeout: 110000 * PATIENCE }, async () => {
  const page = await person(`On the ${station}`, 'gym'), before = await page.run('soul.app.sport.page.attrs'); await page.click(name); await page.click('Easy'); await page.until('soul.app.sport.workout'); assert.ok(await page.run('soul.app.world.pose') >= 6, 'others see them on it'); setTimeout(() => shoot(page, station)?.catch(() => {}), 6000);
  const done = await sweat(page, keys); console.log(name, JSON.stringify({ perfect: done.perfect, good: done.good, missed: done.missed, wrong: done.wrong, score: done.score, xp: done.xp, gained: done.gained })); assert.ok(done.perfect + done.good > done.missed, 'most were hit'); assert.ok(done.xp > 0); await shoot(page, `${station}-done`);
  await page.click('Done'); await page.until(b => Object.entries(soul.app.sport.page.attrs).some(([k, v]) => v > b[k]), 5000, before); assert.equal(await page.run('soul.app.world.pose'), 0); await page.run('soul.app.ui.sports = "you"; soul.app.go("sports")'); await page.click('Daily reward'); await page.until('soul.app.sport.page.claimed', 4000); assert.deepEqual(page.errors, []); await page.close();
});

test('every tab of the page opens, a control can be changed and stays changed', { skip, timeout: 90000 * PATIENCE }, async () => {
  const page = await person('Reader', null, { height: 900 }); await page.run('soul.app.go("sports")');
  for (const tab of ['You', 'Badges', 'Leaderboards', 'Teams', 'Tournaments', 'Controls']) { await page.click(tab); await rest(350); await shoot(page, `tab-${tab.toLowerCase()}`); assert.ok((await page.run('document.querySelector(".sportpage").innerText')).length > 20, tab); }
  await page.run('document.querySelector("[data-bind=\'keys spin\']").click()'); await page.until('soul.app.sport.input.catching'); await page.tap('g'); await page.until('soul.app.sport.input.map.keys.spin === "KeyG"', 3000); assert.match(await page.run('localStorage.getItem("soul sports controls")'), /KeyG/); await page.click('Put everything back'); await page.until('soul.app.sport.input.map.keys.spin === "KeyO"', 3000);
  await page.click('You'); await page.until('[...document.querySelectorAll("button")].some(b => b.innerText === "Daily reward" && b.disabled)', 4000); await page.click('Teams'); await page.fill('.sportpage form.card input', 'Low End Theory Club'); await page.click('Make the team'); await page.until('soul.app.sport.page.teams.length === 1', 4000); await rest(300); await shoot(page, 'team'); assert.deepEqual(page.errors, []); await page.close();
});

test('a tournament from signing up to the trophy, on the page', { skip, timeout: 120000 * PATIENCE }, async () => {
  const [host, guest] = await Promise.all([person('Host One', null), person('Guest Two', null)]); await host.run('soul.app.ui.sports = "tournaments"; soul.app.go("sports")'); await host.fill('.sportpage form input', 'Tuesday Night Cup'); await host.click('Host it'); const id = await host.until('soul.app.sport.cup?.id', 5000); await host.click('Sign up');
  await guest.run('soul.app.ui.sports = "tournaments"; soul.app.go("sports"); soul.app.sport.load()'); await guest.until('soul.app.sport.page.tournaments.length === 1'); await guest.until('!!document.querySelector("tr.pick")', 4000); await guest.run('document.querySelector("tr.pick").click()'); await guest.click('Sign up'); await guest.until('soul.app.sport.cup.entries.length === 2', 5000);
  soul.sports.tournaments.begin(soul.sports.tournaments.get(id)); await Promise.all([host, guest].map(p => p.until('soul.app.sport.cup?.status === "on"', 5000))); await shoot(host, 'bracket'); await host.click('Play Guest Two'); await guest.click('Play Host One'); await Promise.all([host, guest].map(p => p.until('soul.app.sport.lobby?.people.length === 2', 9000)));
  for (const p of [host, guest]) await p.click('I’m ready'); await Promise.all([host, guest].map(p => p.until('soul.app.sport.game?.last?.phase === "live"', 12000)));
  // The playing itself is the court test's job. Here the host is given ten points of eleven, and the server decides the rest.
  const g = soul.sports.games.in.get(host.id), team = await host.run('soul.app.sport.game.team'); g.play.score[team] = 11; g.play.now += 60000; g.play.finish?.(team); await host.until('soul.app.sport.over', 9000); await host.run(i => { soul.app.ui.sports = 'tournaments'; soul.app.go('sports'); return soul.app.sport.openCup(i); }, id); await host.until('soul.app.sport.cup?.status === "done"', 5000); await host.until('/Host One won it/.test(document.body.innerText)', 4000); await shoot(host, 'champion'); assert.deepEqual([...host.errors, ...guest.errors], []); await Promise.all([host.close(), guest.close()]);
});
});
