// The frames switch in Settings, picked as a person would, and what the page then really draws. Drawing itself is left out: these computers have no graphics card, and only the pace is measured here.
import { test } from 'node:test';
import { assert, person, rest, skip } from './sports.page.mjs';

const PICTURES = process.env.SOUL_PICTURES;

test('the frames switch: picked in Settings, kept, seen in the room, and never above 30 at a match beside a DAW', { skip, timeout: 240000 }, async () => {
  const a = await person('Frames', null); await a.run('soul.app.enter(soul.app.state.places.find(p => p.kind === "arcade").id)'); await a.until('soul.app.world?.room?.kind === "arcade"');
  const pick = async value => { await a.run('soul.app.go("settings")'); await a.until('!!document.querySelector(".middle select option[value=most]")'); await a.run(v => { const s = document.querySelector('.middle select option[value=most]').closest('select'); s.value = v; s.dispatchEvent(new Event('change', { bubbles: true })); }, value); assert.equal(await a.run('soul.app.state.settings.frames'), value); };
  const screen = await a.run('new Promise(done => { let n = 0, from; const step = t => { from ??= t; if (t - from >= 2000) done(n / (t - from) * 1000); else { ++n; requestAnimationFrame(step); } }; requestAnimationFrame(step); })');
  const count = (of, ms = 2500) => a.run(([of, ms]) => new Promise(done => { const at = () => of === 'world' ? soul.app.world.frames : soul.app.live.counted; const from = at(), t = performance.now(); setTimeout(() => done((at() - from) / (performance.now() - t) * 1000), ms); }), [of, ms]);
  // Never above what was picked. A busy test computer may draw fewer, so below it only the order counts.
  const most = (n, want, words) => { console.log(`  ${words}: ${n.toFixed(1)}`); assert.ok(n < want * 1.12 && n > want * 0.4, `${words}: ${n}, not ${want} (the screen does ${screen})`); return n; };
  assert.equal(await a.run('soul.app.state.settings.frames'), 'auto'); assert.ok(screen > 38, `this browser draws ${screen} a second`);

  // The room, as if it were 3D: everything but the drawing.
  await pick('30'); await a.run('[...document.querySelectorAll(".middle .check")].find(l => l.textContent.includes("number of frames")).querySelector("input").click()'); if (PICTURES) { await a.run('document.querySelector(".middle select option[value=most]").closest("label").scrollIntoView({ block: "center" })'); await rest(200); await a.picture(`${PICTURES}/frames-settings.png`); }
  await a.run('soul.app.go("world")'); await a.until('!!soul.app.world?.room && !soul.app.world.paused'); most(await count('world'), 20, 'the plan keeps its own'); const shown = await a.run('document.querySelector("[data-frames]").textContent'); assert.match(shown, /^\d+ frames\/s$/); if (PICTURES) await a.picture(`${PICTURES}/frames-room.png`);
  // One view on the whole page needs no 3D and draws as often as it's told to: Pong.
  await a.run('soul.app.openGames()'); await a.run('soul.app.play("sit", { game: "pong", fresh: true }).then(() => 1)'); await a.until('!!soul.app.live?.table', 15000);
  await a.run('(() => { const live = soul.app.live, paint = live.paint; live.counted = 0; live.paint = function (...all) { ++this.counted; return paint.apply(this, all); }; })()');
  const set = v => a.run(v => soul.app.run('settings', { frames: v }), v);
  await set('auto'); most(await count('live'), 30, 'by itself'); await set('60'); const high = most(await count('live'), 60, 'high'); await set('30'); const low = most(await count('live'), 30, 'low'); await set('most'); const all = most(await count('live'), Math.max(60, screen), 'the most'); assert.ok(high > low * 1.2 && all > low * 1.2, `${low}, ${high}, ${all}`);
  // A take or a DAW's sound: a match stays at 30 whatever was picked.
  await a.run('void Object.defineProperty(soul.app, "sounding", { configurable: true, get: () => true })'); most(await count('live'), 30, 'the most, beside a DAW'); await a.run('delete soul.app.sounding');
  assert.deepEqual(a.errors, []);
});
