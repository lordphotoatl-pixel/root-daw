// What a game costs. A DAW's sound passes through this page's one thread, so a game may never hold it up for long.
import { describe, test } from 'node:test';
import { assert, person, rest, skip, soul } from './sports.page.mjs';
/** How late a 5 ms timer comes, which is how long sound would have had to wait. In milliseconds: the middle, one in a hundred, the worst. */
const waits = (page, ms) => page.run(async ms => { const late = []; let last = performance.now(); await new Promise(done => { const t = setInterval(() => { const now = performance.now(); late.push(Math.max(0, now - last - 5)); last = now; }, 5); setTimeout(() => { clearInterval(t); done(); }, ms); }); late.sort((a, b) => a - b); return [0.5, 0.99, 1].map(q => Math.round(late[Math.min(late.length - 1, Math.floor(late.length * q))] * 10) / 10); }, ms);
// One at a time: 3D drawn by the processor would spoil the timing of the others.
describe('what it costs', { concurrency: 1 }, () => {
test('5 on 5 on a full court leaves the page free for sound', { skip, timeout: 60000 }, async () => {
  const page = await person('Ten Players'), before = await waits(page, 4000); await page.click('5v5'); await page.click('Full court'); await page.click('Private'); await page.until('soul.app.sport.lobby'); await page.click('Start'); await page.until('soul.app.sport.game?.last?.phase === "live" && soul.app.sport.game.players.size === 10', 12000);
  const during = await waits(page, 10000), work = await page.run(async () => { const s = soul.app.sport, own = s.step, took = []; s.step = dt => { const t = performance.now(); own.call(s, dt); took.push(performance.now() - t); }; await new Promise(r => setTimeout(r, 4000)); delete s.step; took.sort((a, b) => a - b); return { frames: took.length, middle: took[took.length >> 1].toFixed(2), most: took[Math.floor(took.length * 0.99)].toFixed(2) }; });
  console.log('score waits before', before, 'during', during, 'ms; the game’s own work each frame', JSON.stringify(work)); assert.ok(during[1] < 25, `one in a hundred waits ${during[1]} ms`); assert.deepEqual(page.errors, []); await page.close();
});
test('while a take is recorded or DAW sound runs, drawing slows to 30 a second', { skip, timeout: 60000 }, async () => {
  const page = await person('Recorder'); await page.click('Shoot around'); await page.until('soul.app.sport.game?.last'); await rest(200); assert.notEqual(await page.run('soul.app.world.rate'), 30); await page.run('soul.app.state.record = { ...soul.app.state.record, on: true }'); await page.until('soul.app.world.rate === 30', 3000); await page.run('soul.app.state.record = { ...soul.app.state.record, on: false }'); await page.until('soul.app.world.rate !== 30', 3000); await page.close();
});
test('a game in 3D: new people, shirts, ball and camera, in and out twice', { skip, timeout: 110000 }, async () => {
  const page = await person('In 3D', 'court', { view: '3d', three: true, width: 900, height: 640 });
  // Somebody leaves just as the room is being got ready: the picture must still come.
  await page.until('soul.app.world.warm === soul.app.world.room', 30000);
  await page.run(() => { const w = soul.app.world, r = w.renderer, own = r.compile; let mesh; w.scene.traverse(o => { if (!mesh && o.isMesh && o.material?.isMaterial && o.visible) mesh = o; }); const extra = mesh.clone(); extra.material = mesh.material.clone(); w.scene.add(extra); r.compile = (...a) => { const all = own.apply(r, a); r.compile = own; window.leftWaiting = all.has(extra.material); extra.removeFromParent(); extra.material.dispose(); return all; }; w.warm = w.warming = null; });
  await page.until('soul.app.world.warm === soul.app.world.room', 30000); assert.ok(await page.run('window.leftWaiting'), 'it was being waited for'); assert.deepEqual(page.errors, []);
  for (let i = 0; i < 2; ++i) { await page.run('soul.app.sport.say({ do: "make", mode: "match", size: 1, court: "half", target: 7, minutes: 3, bots: true })'); await page.until('soul.app.sport.lobby', 9000); await page.run('soul.app.sport.say({ do: "start" })'); await page.until('soul.app.sport.game?.last && [...soul.app.sport.game.players.values()].every(p => p.avatar.shirt?.length === 2)', 30000); await page.until('soul.app.sport.game?.last?.phase === "live"', 15000); if (process.env.SOUL_PICTURES && !i) { await rest(1500); await page.picture(`${process.env.SOUL_PICTURES}/page-3d.png`); } await page.run('soul.app.sport.quit()'); await page.until('!soul.app.sport.game', 9000); await page.run('soul.app.sport.over = null; soul.app.change()'); }
  assert.deepEqual(page.errors, []); await page.close();
});
});
