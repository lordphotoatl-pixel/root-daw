// The mouse, a dropped line, and the administrator's box with the premium lock, on the real page.
import { describe, test } from 'node:test';
import { assert, person, rest, skip, soul, walkTo, PATIENCE } from './sports.page.mjs';
const PICTURES = process.env.SOUL_PICTURES, shoot = (page, name) => PICTURES && page.picture(`${PICTURES}/page-${name}.png`);
const says = (page, words) => page.until(w => document.body.innerText.includes(w), 6000, words);
// One after the other: closing the court closes it for everybody on this server.
describe('on the page', () => {
test('the mouse shoots: hold the left button, let go in the green', { skip, timeout: 60000 * PATIENCE }, async () => {
  const page = await person('Mouse Player'); await page.click('Shoot around'); await page.until('soul.app.sport.game?.last?.phase === "live"');
  if (!await page.until('soul.app.sport.game.hasBall || null', 3000).catch(() => null)) await walkTo(page, ...(await page.run('(() => { const b = soul.app.sport.game.last.b[0]; return [b[0], b[2]]; })()')));
  await page.until('soul.app.sport.game.hasBall', 6000); assert.ok(await walkTo(page, 9.5, 0.5)); await rest(400);
  await page.run('window.heard = []; soul.core.on("game", m => { if (m.what === "tick") heard.push(...m.e ?? []); })'); const at = await page.run('(() => { const r = soul.app.world.canvas.getBoundingClientRect(); return [r.x + r.width * 0.3, r.y + r.height * 0.6]; })()');
  await page.mouse('mousePressed', ...at); await page.until('soul.app.sport.game?.meter?.sure', 3000); const asked = Date.now(), left = await page.run('(() => { const m = soul.app.sport.game.meter; return m.ideal - (performance.now() - m.at); })()'); await rest(Math.max(0, left - (Date.now() - asked) - 4)); await page.mouse('mouseReleased', ...at);
  const shot = await page.until('heard.find(e => e.what === "shot" && e.id === soul.app.state.me.id)', 4000); console.log('mouse shot', shot.grade, shot.off, 'ms'); assert.equal(shot.id, page.id); assert.ok(Math.abs(shot.off) < 150); assert.deepEqual(page.errors, []); await page.close();
});
test('somebody joining a shootaround doesn’t interrupt whoever is there', { skip, timeout: 60000 * PATIENCE }, async () => {
  const [here, late] = await Promise.all([person('Was Here'), person('Comes Later')]); await here.click('Shoot around'); await here.until('soul.app.sport.game?.last?.phase === "live"'); await here.run('window.mine = soul.app.sport.game; 0'); await here.key('w', true); await here.until('soul.app.sport.input.held.has("KeyW")', 3000);
  await late.click('Shoot around'); await here.until('soul.app.sport.game.players.size === 2', 6000); assert.ok(await here.run('soul.app.sport.game === window.mine'), 'the same game goes on'); assert.ok(await here.run('soul.app.sport.input.held.has("KeyW")'), 'the key is still down'); await here.key('w', false);
  await late.until('soul.app.sport.game?.players.size === 2', 6000); await late.run('soul.app.sport.quit()'); await here.until('soul.app.sport.game.players.size === 1', 6000); assert.deepEqual([...here.errors, ...late.errors], []); await Promise.all([here.close(), late.close()]);
});
test('a press still counts when the page changes under it', { skip, timeout: 60000 * PATIENCE }, async () => {
  const page = await person('Quick Hands'), at = await page.until(() => { const b = [...document.querySelectorAll('.board button')].find(b => b.innerText === 'Private'); if (!b) return null; const r = b.getBoundingClientRect(); return [r.x + r.width / 2, r.y + r.height / 2]; });
  await page.mouse('mousePressed', ...at); await page.run('soul.app.sport.form.court = "full"; soul.app.change()'); await page.until('/12 min/.test(document.querySelector(".board").innerText)', 4000); await page.mouse('mouseReleased', ...at); await page.until('soul.app.sport.lobby?.court === "full"', 4000); assert.deepEqual(page.errors, []); await page.close();
});
test('a line that drops in a game comes back into the same game', { skip, timeout: 60000 * PATIENCE }, async () => {
  const page = await person('Bad Line'); await page.click('Private'); await page.until('soul.app.sport.lobby'); await page.click('Start'); await page.until('soul.app.sport.game?.last?.phase === "live"', 12000);
  const g = soul.sports.games.in.get(page.id); await page.run('soul.core.socket.close()'); await page.until('!soul.app.state.online', 4000).catch(() => {}); await page.until('soul.app.state.online && soul.app.sport.game?.last?.phase === "live"', 15000);
  assert.equal(soul.sports.games.in.get(page.id), g, 'the same game'); assert.equal(g.people.get(page.id).gone, 0); const before = await page.until('soul.app.sport.game?.last?.clock', 15000); await page.until(b => soul.app.sport.game?.last?.clock < b, 4000, before); assert.deepEqual(page.errors.filter(e => !/WebSocket/.test(e)), []); await page.close();
});
test('an administrator closes the court, lets one person in, and opens it again', { skip, timeout: 60000 * PATIENCE }, async () => {
  const [boss, player] = await Promise.all([person('boss', null), person('Locked Out')]), order = async line => { await boss.fill('.sportpage input[name=line]', line); await boss.run('document.querySelector(".sportpage input[name=line]").form.requestSubmit()'); await boss.until(l => (soul.app.ui.said ?? '').startsWith(`${l}\n`), 5000, line); return boss.run('soul.app.ui.said'); };
  await boss.run('soul.app.ui.sports = "admin"; soul.app.go("sports")'); assert.match(await order('access premium'), /premium/); await player.run('soul.app.sport.load()'); await player.until('soul.app.sport.page.court.open === false', 5000);
  await says(player, 'premium'); await shoot(player, 'locked'); assert.ok(!(await player.run('document.body.innerText')).includes('Find a game'), 'nothing is offered that can’t be had'); await player.run('soul.app.sport.say({ do: "shootaround" })'); await rest(600); assert.ok(!await player.run('!!soul.app.sport.game'), 'asking anyway doesn’t help');
  assert.match(await order('grant "Locked Out" 30'), /30 days/); await shoot(boss, 'admin'); await player.run('soul.app.sport.load()'); await player.click('Shoot around'); await player.until('soul.app.sport.game?.last', 8000); await player.run('soul.app.sport.quit()');
  await order('revoke "Locked Out"'); assert.match(await order('nonsense'), /help/); await order('access free'); assert.ok(!await player.run('soul.app.state.me.admin')); assert.deepEqual([...boss.errors, ...player.errors].filter(e => !/40[03]/.test(e)), []); await Promise.all([boss.close(), player.close()]);
});
});
