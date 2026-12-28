// Characters: what a look may hold, that old looks still work, and that every body and garment can be built.
import test from 'node:test';
import assert from 'node:assert/strict';
import { SETS, PEOPLE, clean, lookFor, anyone, STARTS, CHOICES, COLOURS } from '../client/characters/look.js';
import { load, build } from '../client/characters/build.js';
import { BONES } from '../client/characters/rig.js';

test('only what a look may hold gets through', () => {
  assert.deepEqual(clean({ skin: '#ABCDEF', hair: 'red', style: 99, wear: -1, bottom: 2.5, shoe: 3, height: 400, weight: -5, muscle: NaN, extra: 7, evil: '<b>', __proto__: { top: '#000000' } }), { skin: '#abcdef', shoe: 3, height: 100, weight: 0, top: '#000000' });
  for (const odd of [null, undefined, 5, 'x', []]) assert.deepEqual(clean(odd), {});
  const look = lookFor({}, 'someone'); assert.deepEqual(clean(look), look, 'a complete look comes through unchanged');
  assert.ok(JSON.stringify(look).length < 1200);
});
test('the same person always looks the same, and looks from before still work', () => {
  assert.deepEqual(lookFor({}, 'ana'), lookFor({}, 'ana')); assert.notDeepEqual(lookFor({}, 'ana'), lookFor({}, 'bo'));
  const old = lookFor(clean({ skin: '#9c6540', hair: '#5a49c9', style: 7, wear: 2, build: 2 }), 'ana'); assert.equal(old.weight, 66); assert.equal(old.cans, 1); assert.equal(old.extra, '#5a49c9', 'a hat keeps its colour'); assert.ok(!('build' in old));
});
const check = (look, level) => {
  const b = build(look, level), points = b.position.length / 3, say = `${JSON.stringify(look)} at ${level}`;
  assert.ok(b.position.every(Number.isFinite) && b.normal.every(Number.isFinite) && b.color.every(v => v >= 0), say); assert.ok(b.index.every(i => i < points) && b.skinIndex.every(i => i < BONES.length), say);
  for (let i = 0; i < points; i += 97) assert.ok(Math.abs(b.skinWeight[i * 4] + b.skinWeight[i * 4 + 1] + b.skinWeight[i * 4 + 2] + b.skinWeight[i * 4 + 3] - 1) < 0.02, say);
  assert.ok(b.top > 1.2 && b.top < 2.5, `${b.top} m: ${say}`); assert.ok(b.triangles < [80000, 24000, 7000][level], `${b.triangles} triangles: ${say}`);
};
test('every choice can be built, on both bodies, near and far', async () => {
  await load();
  for (const start of Object.values(STARTS)) for (const kind of Object.keys(CHOICES)) for (let i = 0; i < CHOICES[kind].length; ++i) check({ ...lookFor({}, 'x'), ...start, [kind]: i }, 1 + (i % 2));
  const everything = { ...lookFor({}, 'x'), style: 24, wear: 0, over: 6, bottom: 13, shoe: 9, hat: 6, beard: 4, cans: 1, glasses: 2 }; for (const k in SETS) everything[k] = 2 ** SETS[k].length - 1; for (const level of [0, 1, 2]) check(everything, level);
  let n = 9; const random = () => (n = n * 16807 % 2147483647) / 2147483647; for (let i = 0; i < 12; ++i) check(anyone(random), i % 3);
});
test('the ends of every slider can be built', async () => { await load(); for (const v of [0, 100]) check(Object.fromEntries(Object.entries(lookFor({}, 'x')).map(([k, now]) => [k, k in CHOICES || k in COLOURS ? now : v])), 1); });

test('someone ready-made is kept as a number from the list, and only that', () => {
  for (let who = 0; who < PEOPLE.length; ++who) assert.equal(clean({ who }).who, who);
  for (const who of [-1, PEOPLE.length, 99, 1.5, '1', null]) assert.equal('who' in clean({ who }), false);
});

test('puppets are light from afar, and every spot knows what it is made of', async () => {
  const { stuffOf } = await import('../client/characters/stuff.js'), look = lookFor({ wear: 11, style: 24, chain: 4, wrist: 3 }, 'felt'), [near, mid, far] = [0, 1, 2].map(i => build(look, i));
  assert.equal(near.stuff.length, near.position.length); assert.ok(near.stuff.every(Number.isFinite));
  assert.ok(near.triangles < 80000); assert.ok(mid.triangles < 24000, `${mid.triangles} in the middle`); assert.ok(far.triangles < 9000, `${far.triangles} far away`);
  assert.equal(mid.groups.find(g => g.material === 1)?.material, 1); assert.deepEqual(stuffOf('head', 0, 1.6).length, 3);
});

test('puppets move on every frame, or twelve times a second when asked, without touching the look', async () => {
  await load(); const { Character } = await import('../client/characters/character.js'), look = lookFor({}, 'ana'), before = JSON.stringify(look);
  const moved = c => { c.change('run', { fade: 0.01 }); let n = 0, was = ''; for (let i = 0; i < 60; ++i) { c.state.phase += 0.15; c.update(1 / 60, 5); const now = c.bone('thighL').quaternion.toArray().join(); if (now !== was) ++n; was = now; } return n; };
  const slow = new Character(look, { smooth: false }), quick = new Character(look); assert.ok(moved(slow) <= 13); assert.ok(moved(quick) >= 59); slow.smooth = true; assert.ok(moved(slow) >= 59);
  assert.equal(JSON.stringify(look), before); assert.ok(!('smooth' in clean({ ...look, smooth: true }))); slow.dispose(); quick.dispose();
});

test('raised arms go past the head smoothly, and stay their own length', async () => {
  await load(); const { Character, addMove } = await import('../client/characters/character.js'), THREE = await import('three'); let angle = 0; addMove('testRaise', p => { p.both('arm', -angle); p.both('forearm', -1.2); });
  const c = new Character(lookFor({ head: 50 }, 'ana'), { smooth: true }), at = () => { c.group.updateMatrixWorld(true); return c.palm('R').getWorldPosition(new THREE.Vector3()); }; c.change('testRaise', { fade: 0.001 }); for (let i = 0; i < 30; ++i) c.update(1 / 60, 1);
  let was = at(), most = 0; for (; angle < 3; angle += 0.02) { c.update(1 / 60, 1); const now = at(); most = Math.max(most, now.distanceTo(was)); was = now; } assert.ok(most < 0.05, `${most} m in one step`);
  const head = c.bone('head').getWorldPosition(new THREE.Vector3()); assert.ok(was.y > head.y + 0.2); assert.equal(c.bone('armR').scale.x, 1); angle = 0; c.update(1 / 60, 1); assert.equal(c.bone('armR').scale.x, 1); assert.equal(c.bone('handR').scale.x, 1); c.dispose();
});

test('baby hairs go with every new style, near and far, and a look saved before them has none', async () => {
  await load(); for (const style of [39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53]) for (const edges of [1, 2, 3]) for (const level of [0, 1, 2]) check({ ...lookFor({}, 'edges'), hat: 0, style, edges }, level);
  for (const seed of ['ana', 'bo', 'cy', 'dee']) assert.equal(lookFor(clean({ style: 3 }), seed).edges, 0);
});
test('every outfit can be worn, near and far, and keeps to one app on a garment', async () => {
  await load(); const { OUTFITS } = await import('../client/characters/outfits.js'), { LINES } = await import('../client/characters/lines.js'); assert.equal(LINES.length, 10);
  for (const line of LINES) assert.equal(OUTFITS.filter(o => o.line === line.name).length, 4, line.name);
  for (const [n, o] of OUTFITS.entries()) {
    assert.deepEqual(clean(o.look), o.look, `${o.name} comes through the server unchanged`); const brand = LINES.findIndex(l => l.name === o.line) + 1; for (const k of ['topBrand', 'coatBrand', 'legBrand', 'hatBrand', 'shoeBrand', 'pendant']) assert.ok([0, brand].includes(o.look[k]), `${o.name} ${k}`);
    const look = { ...lookFor({}, o.name), ...o.look }; assert.ok(JSON.stringify(look).length < 1200); for (const level of [0, 1, 2]) check(look, level); assert.ok(n < 40);
  }
});
test('team kits have no prints, masks or jewelry on them', async () => {
  const { OUTFITS } = await import('../client/characters/outfits.js'), { forSport } = await import('../client/characters/look.js');
  for (const o of OUTFITS) { const kit = forSport({ ...lookFor({}, 'x'), ...o.look }); for (const k of ['topBrand', 'coatBrand', 'legBrand', 'hatBrand', 'shoeBrand', 'pendant', 'hands', 'chains', 'hat', 'over']) assert.equal(kit[k], 0, `${o.name} ${k}`); }
});
test('prints also show where there is no graphics card', async () => {
  await load(); const { inkAt } = await import('../client/characters/prints.js'), cloth = [0.02, 0.02, 0.02];
  for (let line = 1; line <= 10; ++line) for (let how = 0; how < 10; ++how) { let n = 0; for (let x = -0.15; x < 0.15; x += 0.004) for (let y = 0.95; y < 1.4; y += 0.004) for (const z of [-0.1, 0.1]) { const ink = inkAt(line, how, 0, 1.22, x, y, z, cloth); if (ink) { ++n; assert.ok(ink.length === 3 && ink.every(Number.isFinite)); } } assert.ok(n > 3, `line ${line}, print ${how}: ${n}`); }
  assert.equal(inkAt(0, 1, 0, 1.22, 0, 1.22, 0.1, cloth), null);
});

test('without a graphics card the creator still shows every stitch and strand', async () => {
  const { work } = await import('../client/characters/fine.js'), { STUFF, stuffOf } = await import('../client/characters/stuff.js'), { paint, finely } = await import('../client/characters/picture.js'), { Character } = await import('../client/characters/character.js');
  for (const kind of Object.values(STUFF)) for (let i = 0; i < 400; ++i) { const c = [0.4, 0.3, 0.2], h = work(kind, 0.9, 0.3, Math.sin(i) * 0.4, i / 220, Math.cos(i * 1.7) * 0.15, Math.sin(i * 3), 0.0006, c); assert.ok(Number.isFinite(h) && Math.abs(h) < 0.02 && c.every(v => Number.isFinite(v) && v >= 0 && v < 3), `stuff ${kind}`); }
  assert.equal(stuffOf('hair.longbraids', 0, 1.2)[0], STUFF.plait); assert.equal(stuffOf('hair.longlocs', 0, 1.2)[0], STUFF.loc); assert.equal(stuffOf('hair.longwaves', 0, 1.2)[0], STUFF.strands);
  const canvas = () => { const c = { width: 200, height: 300, getContext: () => ({ createImageData: (w, h) => ({ data: new Uint8ClampedArray(w * h * 4) }), putImageData: i => { c.shown = i.data; } }) }; return c; }, plain = canvas(), full = canvas();
  const one = new Character({ ...lookFor({}, 'x'), ...STARTS.curvy, style: 48, hat: 0, hair: '#7a4c27' }); for (let i = 0; i < 50 && !one.levels[1]; ++i) await new Promise(r => setTimeout(r, 50)); one.blinkAt = 9; one.shown = 1; one.update(0.05, 9);
  const view = { turn: 0.3, view: { y: 1.6, tall: 0.5 } }; paint(plain, one, view); let turns = 0; for (const it = finely(full, one, view); !it.next().done;) { ++turns; assert.equal(full.shown, undefined, 'nothing half done is shown'); }
  // Fine work means neighbours differ more than on the plain one.
  const rough = d => { let sum = 0, n = 0; for (let i = 0; i + 4 < d.length; i += 4) if (d[i + 3] && d[i + 7]) { sum += Math.abs(d[i] - d[i + 4]); ++n; } return sum / n; }; assert.ok(turns > 0 && rough(full.shown) > rough(plain.shown) * 1.2, `${rough(full.shown)} against ${rough(plain.shown)}`); one.dispose();
});

test('everybody nearby is shown in full, and in a crowd the nearest are', async () => {
  const { Character, DETAIL } = await import('../client/characters/character.js'), look = i => ({ ...lookFor({}, `p${i}`), who: 0 }), wait = t => new Promise(r => setTimeout(r, t)); Character.detail = 'medium';
  const alone = new Character(look(0)); alone.update(0.02, 8); alone.update(0.02, 8); assert.equal(alone.shown, 0, 'eight metres away, every triangle'); alone.dispose(); await wait(300);
  const most = DETAIL.medium[2], many = Array.from({ length: most + 5 }, (_, i) => new Character(look(i))); const end = performance.now() + 4000;
  while (performance.now() < end) { many.forEach((c, i) => c.update(0.02, 2 + i * 0.3)); await wait(15); if (many.filter(c => c.shown === 0).length === most && performance.now() > end - 2500) break; }
  assert.deepEqual(many.map(c => c.shown), many.map((_, i) => i < most ? 0 : 1)); 
  // A computer that can't keep up shows only whoever is closest in full.
  Character.strain = 2; for (let i = 0; i < 40; ++i) { many.forEach((c, k) => c.update(0.02, 2 + k * 0.3)); await wait(15); } Character.strain = 0; assert.deepEqual(many.map(c => c.shown), many.map((_, i) => i < 2 ? 0 : 1)); for (const c of many) c.dispose();
});

test('nothing skin coloured shows between the lips', async () => {
  const { Character } = await import('../client/characters/character.js'), { seam } = await import('../client/characters/rig.js'), one = new Character({ ...lookFor({}, 'pale'), who: 0, skin: '#f3d3bd', beard: 0, grill: 0 }); for (let i = 0; i < 50 && !one.levels[1]; ++i) await new Promise(r => setTimeout(r, 50));
  const { rest, color } = one.levels[1].geometry.attributes, k = rest.itemSize, pale = []; let seen = 0;
  for (let i = 0; i < rest.count; ++i) { const [x, y, z] = [0, 1, 2].map(j => rest.array[i * k + j]), X = Math.abs(x); if (X > 0.07 || z < -0.02 || z > 0.07 || Math.abs(y - seam(X)) > 0.012) continue; ++seen; if (color.getX(i) > 0.3) pale.push([x, y, z]); }
  assert.ok(seen > 20, `${seen} points`); assert.deepEqual(pale, []); one.dispose();
});
