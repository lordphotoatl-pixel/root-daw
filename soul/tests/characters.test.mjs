// Characters: what a look may hold, that old looks still work, and that every body and garment can be built.
import test from 'node:test';
import assert from 'node:assert/strict';
import { clean, lookFor, anyone, STARTS, CHOICES, COLOURS } from '../client/characters/look.js';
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
  let n = 9; const random = () => (n = n * 16807 % 2147483647) / 2147483647; for (let i = 0; i < 12; ++i) check(anyone(random), i % 3);
});
test('the ends of every slider can be built', async () => { await load(); for (const v of [0, 100]) check(Object.fromEntries(Object.entries(lookFor({}, 'x')).map(([k, now]) => [k, k in CHOICES || k in COLOURS ? now : v])), 1); });

test('someone ready-made is kept as a number from the list, and only that', () => {
  assert.equal(clean({ who: 2 }).who, 2);
  for (const who of [-1, 99, 1.5, '1', null]) assert.equal('who' in clean({ who }), false);
});

test('clay people are light from afar, and every spot knows what it is made of', async () => {
  const { stuffOf } = await import('../client/characters/clay.js'), look = lookFor({ wear: 11, style: 24, chain: 4, wrist: 3 }, 'clay'), [near, mid, far] = [0, 1, 2].map(i => build(look, i));
  assert.equal(near.stuff.length, near.position.length); assert.ok(near.stuff.every(Number.isFinite));
  assert.ok(near.triangles < 80000); assert.ok(mid.triangles < 24000, `${mid.triangles} in the middle`); assert.ok(far.triangles < 9000, `${far.triangles} far away`);
  assert.equal(mid.groups.find(g => g.material === 1)?.material, 1); assert.deepEqual(stuffOf('head', 0, 1.6).length, 3);
});
