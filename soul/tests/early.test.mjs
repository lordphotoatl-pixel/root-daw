// Somebody who is drawn before their parts have come in is a stand-in for a moment, then a whole person. A file of its own: nothing here may load the parts first.
import test from 'node:test';
import assert from 'node:assert/strict';
import { loaded, load } from '../client/characters/build.js';
import { lookFor } from '../client/characters/look.js';

test('a person drawn before their parts are here is seen once they are', async t => {
  globalThis.document ??= { createElement: () => ({ getContext: () => new Proxy({}, { get: (o, k) => o[k] ?? (() => ({ width: 10, addColorStop() {} })), set: (o, k, v) => { o[k] = v; return true; } }) }) };
  const { Avatar } = await import('../client/world/avatar.js'); assert.ok(!loaded(), 'the parts must not be here yet');
  const a = new Avatar(lookFor({}, 'ana'), 'x'), c = a.character, right = when => { a.group.updateMatrixWorld(true); for (const b of c.bones) assert.ok(b.matrixWorld.elements.every(Number.isFinite), `${b.name} ${when}`); assert.ok(Number.isFinite(a.body.position.y) && Number.isFinite(c.state.big ?? 1), when); };
  for (let i = 0; i < 20; ++i) { a.pose = i > 10 ? 1 : 0; a.group.position.z = i * 0.02; a.update(1 / 60, 1); } right('before');
  await load(); await new Promise(done => setTimeout(done, 50)); assert.ok(c.levels.some(Boolean), 'the person is built');
  for (let i = 0; i < 20; ++i) a.update(1 / 60, 1); right('after'); a.dispose();
});
