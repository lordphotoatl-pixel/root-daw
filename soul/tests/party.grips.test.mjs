// Hands that hold things in the party games: on every body, from small to big, what should touch does, and nothing sinks in.
import test from 'node:test'; import assert from 'node:assert/strict'; import * as THREE from 'three';
import { BODIES, lab, touch } from './handlab.mjs'; import { SHAPES, WANTS, onCloth } from './gripshapes.mjs'; import { gripOf, frameOf, wear } from '../client/world/holding.js';
for (const name of Object.keys(WANTS)) test(`${name}: fingers touch it and don't go through it, on every body, near and far`, () => {
  for (const body of Object.keys(BODIES)) for (const level of [0, 1]) {
    const l = lab(body, level), g = gripOf(name, l.size), { near } = touch(l, g, SHAPES[name](g.more, l.size)), say = `${name} ${body} ${level}: ${JSON.stringify(near, (k, v) => typeof v === 'number' ? Math.round(v * 10) / 10 : v)}`;
    for (const [part, [, hi]] of Object.entries(WANTS[name].near)) assert.ok(near[part] < hi + 5 + level * 3, `${part} doesn't reach. ${say}`); for (const [part, d] of Object.entries(near)) assert.ok(d > -9.5, `${part} goes through. ${say}`);
  }
});
test('the bridge hand really lies on the cloth: heel and fingertips, on every body, left and right', () => {
  for (const body of Object.keys(BODIES)) for (const side of ['L', 'R']) { const l = lab(body, 0, side), low = onCloth(l, gripOf('bridge', l.size)); for (const part of ['hand', 'indexTip', 'gripTip']) assert.ok(low[part] > -5 && low[part] < 5, `${body} ${side}: ${part} is ${low[part].toFixed(1)} mm over the cloth`); }
});
test('a hand is turned so the thing it holds lies the way it was asked to, left and right', () => {
  for (const side of ['L', 'R']) for (const name of Object.keys(WANTS)) {
    const l = lab('man', 1, side); let put; const p = { hands: { size: () => l.z, put: (s, o) => { put = o; } }, c: { scale: l.k } }, u = new THREE.Vector3(0.3, 0.2, 1).normalize(), w = new THREE.Vector3(0, 1, 0).addScaledVector(u, -u.y).normalize(); wear(p, side, name, { at: new THREE.Vector3(), u, w }, 0.016);
    const f = put.fingers.clone().normalize(), n = put.palm.clone().normalize(), t = f.clone().cross(n).multiplyScalar(side === 'R' ? 1 : -1), h = frameOf(name, l.size), back = v => f.clone().multiplyScalar(v[0]).addScaledVector(t, v[1]).addScaledVector(n, v[2]);
    assert.ok(Math.abs(f.dot(n)) < 1e-6); assert.ok(back(h.u).distanceTo(u) < 1e-6, `${name} ${side} along`); assert.ok(back(h.w).distanceTo(w) < 1e-6, `${name} ${side} up`);
  }
});
