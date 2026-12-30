// What the graphics card has to get ready for a room. On a computer that has never shown Soul, every program it needs takes seconds, so rooms share them.
import { test } from 'node:test';
import { assert, person, skip } from './sports.page.mjs';

test('the first room gets the graphics card ready for the others, and says so while it does', { skip, timeout: 240000 }, async () => {
  const a = await person('In 3D', null, { view: '3d', three: true, width: 900, height: 640 }), there = kind => a.until(`soul.app.world?.room?.kind === "${kind}" && soul.app.world.warm === soul.app.world.room`, 90000);
  await a.run('soul.app.enter(soul.app.state.places.find(p => p.kind === "club").id)'); await there('club'); await a.until('!soul.app.world.canvas.parentElement.classList.contains("loading")', 20000);
  const lit = () => a.run('soul.app.world.renderer.info.programs.filter(p => /numPoint|room true|room false/.test(p.cacheKey) || /Standard|Physical/.test(p.type ?? p.name)).length'), first = await lit();
  assert.equal(await a.run('soul.app.world.renderer.info.programs.filter(p => !p.isReady()).length'), 0);
  // The same number of lamps of each kind, whatever hangs in the room.
  const lamps = () => a.run('(() => { const n = [0, 0, 0]; soul.app.world.scene.traverseVisible(l => { if (l.isPointLight) ++n[0]; else if (l.isSpotLight) ++n[l.castShadow ? 1 : 2]; }); return n.join(); })()'), club = await lamps();
  await a.run('soul.app.enter(soul.app.state.places.find(p => p.kind === "arcade").id)'); await a.until('soul.app.world.room.kind === "arcade" && soul.app.world.canvas.parentElement.classList.contains("loading")', 60000); await there('arcade');
  assert.equal(await lamps(), club); const more = await lit() - first; console.log(`  the club: ${first}, the arcade: ${more} more`); assert.ok(more <= 8, `${more} more`);
  // Another setting is got ready before it's drawn, too.
  await a.run('soul.app.world.setQuality("low"), 1'); assert.ok(await a.run('soul.app.world.warm !== soul.app.world.room')); await there('arcade'); assert.deepEqual(a.errors, []); await a.close();
});

test('a room looks the same after going to low detail and back, and so do the rooms after it', { skip, timeout: 240000 }, async () => {
  const a = await person('There and back', null, { view: '3d', three: true, width: 900, height: 640 }), warm = () => a.until('soul.app.world?.warm === soul.app.world.room', 90000);
  // How much of the picture is black, in percent.
  const black = async () => { await warm(); await new Promise(done => setTimeout(done, 4000)); return a.run('new Promise(done => { const w = soul.app.world, was = w.calls.drew; w.calls.drew = (...a) => { w.calls.drew = was; was?.(...a); const c = Object.assign(document.createElement("canvas"), { width: 64, height: 64 }), g = c.getContext("2d"); g.drawImage(w.canvas, 0, 0, 64, 64); const d = g.getImageData(0, 0, 64, 64).data; let dark = 0; for (let i = 0; i < d.length; i += 4) if (Math.max(d[i], d[i + 1], d[i + 2]) < 6) ++dark; done(Math.round(dark / 40.96)); }; })'); };
  const go = async kind => { await a.run(`soul.app.enter(soul.app.state.places.find(p => p.kind === "${kind}").id)`); await a.until(`soul.app.world?.room?.kind === "${kind}"`, 60000); return black(); }, set = async q => { await a.run(`soul.app.world.setQuality("${q}"), 1`); return black(); }, change = async q => { await a.run(`(() => { const w = soul.app.world, from = performance.now(); window.shown = { drawn: 0, empty: 0 }; const was = w.calls.drew; w.calls.drew = (...x) => { if (w.qualityName !== "${q}") ++shown.drawn; was?.(...x); }; w.real = 0; if (!w.change("${q}")) shown.held = true; })()`); await a.until(`soul.app.world.qualityName === "${q}"`, 90000); shownBefore.push(await a.run('shown')); const more = await a.run('soul.app.world.renderer.info.programs.length'); const seen = await black(); late.push(await a.run('soul.app.world.renderer.info.programs.length') - more); return seen; }, shownBefore = [], late = [];
  await a.until('!!soul.app.world?.room'); await a.run('soul.app.world.adapt = false, soul.app.tooSlow = () => "", 1'); await set('medium');
  const club = await go('club'), low = await change('low'), back = await change('medium'), next = await go('casino'), again = await go('club'); console.log(`  black in the club ${club}%, on low ${low}%, back again ${back}%, in the casino ${next}%, in the club once more ${again}%`);
  console.log(`  drawn while it waited: ${JSON.stringify(shownBefore)}, programs that came late: ${late}`); for (const s of shownBefore) assert.ok(!s.held, 'the old picture stays on meanwhile'); assert.ok(late[0] <= 3 && late[1] <= 8, `${late}`); for (const seen of [low, back, again]) assert.ok(seen < club + 15, `${seen}% of the club is black, ${club}% before`); assert.ok(next < 70, `${next}% of the casino is black`); assert.deepEqual(a.errors, []); await a.close();
});

test('Refresh screen draws everything again: where you stood, where you sat, at a card table and in the plan', { skip, timeout: 240000 }, async () => {
  const a = await person('Fresh', null, { view: '3d', three: true, width: 1100, height: 640 }), warm = () => a.until('!!soul.app.world && soul.app.world.warm === soul.app.world.room', 90000);
  const again = async () => { await a.run('window.old = soul.app.world, soul.app.refreshed = -9e9, 1'); await a.click('Refresh'); await a.until('!!soul.app.world && soul.app.world !== old && !!soul.app.world.room', 60000); };
  await a.run('soul.app.enter(soul.app.state.places.find(p => p.kind === "club").id)'); await a.until('soul.app.world?.room?.kind === "club"', 60000); await warm();
  await a.run('(w => { Object.assign(w.at, { x: 3, z: 3.4, a: 1 }); w.yaw = 0.7; w.report(true); })(soul.app.world), 1'); await again(); await warm();
  const now = await a.run('(({ at, yaw, renderer }) => ({ x: at.x, z: at.z, yaw, old: renderer === old.renderer, lost: old.renderer.getContext().isContextLost() }))(soul.app.world)'); assert.ok(Math.hypot(now.x - 3, now.z - 3.4) < 0.5, JSON.stringify(now)); assert.ok(Math.abs(now.yaw - 0.7) < 0.05); assert.ok(!now.old && now.lost);
  await a.run('(w => { const s = w.room.seats[0]; Object.assign(w.at, { x: s.x, z: s.z }); w.use(true); })(soul.app.world), 1'); await a.until('!!soul.app.world.seat', 5000); await again(); await a.until('!!soul.app.world.seat', 5000); await warm();
  await a.run('soul.app.openGames(), soul.app.play("sit", { game: "blackjack", fresh: true }).then(() => 1)'); await a.until('!!soul.app.tabletop', 60000); await a.run('window.table_ = soul.app.tabletop, 1'); await again(); await a.until('!!soul.app.tabletop && soul.app.tabletop !== table_ && !!soul.app.state.games.table', 60000); await a.run('soul.app.play("stand").then(() => 1)');
  await a.run('soul.app.ui.games = false, soul.app.ui.insists = true, soul.app.setView("plan"), 1'); await a.until('!!soul.app.world?.flat', 10000); await again(); assert.ok(await a.run('soul.app.world.flat')); assert.deepEqual(a.errors, []); await a.close();
});
