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
