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

test('clay people are light from afar, and every spot knows what it is made of', async () => {
  const { stuffOf } = await import('../client/characters/clay.js'), look = lookFor({ wear: 11, style: 24, chain: 4, wrist: 3 }, 'clay'), [near, mid, far] = [0, 1, 2].map(i => build(look, i));
  assert.equal(near.stuff.length, near.position.length); assert.ok(near.stuff.every(Number.isFinite));
  assert.ok(near.triangles < 80000); assert.ok(mid.triangles < 24000, `${mid.triangles} in the middle`); assert.ok(far.triangles < 9000, `${far.triangles} far away`);
  assert.equal(mid.groups.find(g => g.material === 1)?.material, 1); assert.deepEqual(stuffOf('head', 0, 1.6).length, 3);
});

test('clay moves on every frame, or twelve times a second when asked, without touching the look', async () => {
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
