// Moving about: feet that are on the floor stay where they are, and other people walk evenly however unevenly the news of them comes.
import test from 'node:test';
import assert from 'node:assert/strict';
import { THREE, DT, watch, lookFor } from './steps.help.mjs';
import { Avatar } from '../client/world/avatar.js';
import { player } from '../client/sports/people.js';
import { Game } from '../client/sports/view.js';
import { Trail } from '../client/world/trail.js';

const BODIES = [lookFor({}, 'ana'), lookFor({ height: 0, weight: 90 }, 'bo'), lookFor({ height: 100, legs_: 100 }, 'cy')];
const room = (look, seconds, plan, from) => { const a = new Avatar(look, 'x'), s = { x: 0, z: 0, a: 0, v: 0, pose: 0 }, r = watch(a.character, seconds, (i, t) => { plan(s, t); a.group.position.set(s.x, 0, s.z); a.group.rotation.y = s.a; a.pose = s.pose; a.update(DT, 1); }, { from }); a.dispose(); return r; };
for (const [name, v, most] of [['walking', 1.4, 0.09], ['walking quickly', 2.1, 0.09], ['running', 3.6, 0.05]]) test(`feet hold the floor while ${name}, on any body`, () => {
  for (const look of BODIES) { const r = room(look, 4, s => { s.z += v * DT; s.pose = 1; }, 0.6); assert.ok(r.slid < r.went * most, JSON.stringify(r)); assert.ok(r.deepest > -0.03 && r.down > 0.1, JSON.stringify(r)); } });
test('whoever stops brings their feet together, and stands still after', () => {
  for (const look of BODIES) { const stop = (s, t) => { s.v = t < 1 ? 2.1 : Math.max(0, s.v - 11 * DT); s.z += s.v * DT; s.pose = s.v > 0.05 ? 1 : 0; }; const r = room(look, 5, stop, 3.4); assert.ok(r.slid < 0.05, JSON.stringify(r)); assert.ok(r.jerk < 0.03, JSON.stringify(r)); } });
test('turning on the spot takes steps', () => { for (const look of BODIES) { const r = room(look, 3.5, (s, t) => { s.a = Math.min(Math.PI, Math.max(0, t - 1) * 3); }, 0.9); assert.ok(r.slid < 0.4, JSON.stringify(r)); assert.ok(r.down < 1.95, 'feet were lifted'); } });

const court = (look, vx, vz, doing) => {
  const c = player(look), one = { id: 'x', avatar: c, x: 0, y: 0, z: 0, a: 0, phase: 0, doing, since: performance.now(), energy: 90, number: 1, ball: false, hand: 1, speed: 0 }, game = Object.assign(Object.create(Game.prototype), { me: 'x', world: { camera: { position: new THREE.Vector3() }, flat: false }, clock: 0, court: 'full', players: new Map([['x', one]]), balls: [], pictures: [] });
  return watch(c, 4, (i, t) => { const k = Math.min(1, t * 4); one.x += vx * k * DT; one.z += vz * k * DT; one.speed = Math.hypot(vx, vz) * k; game.clock += DT; game.world.camera.position.set(one.x, 1, one.z + 3); game.pose(one, DT); }, { from: 0.8 });
};
for (const [name, x, z, doing] of [['jogging', 0, 3.3, ''], ['sprinting', 0, 6.5, ''], ['going backwards', 0, -3, ''], ['cutting across', 2, 2, ''], ['sliding across to guard', 2.8, 0, 'guard']]) test(`players' feet hold the floor while ${name}`, () => { for (const look of BODIES) { const r = court(look, x, z, doing); assert.ok(r.slid < r.went * 0.08, JSON.stringify(r)); assert.ok(r.down > 0.1 && r.deepest > -0.03, JSON.stringify(r)); } });

test('other people walk evenly when news of them is late, early or bunched', () => {
  let seed = 7; const random = () => (seed = seed * 16807 % 2147483647) / 2147483647, news = []; for (let i = 0; i < 60; ++i) news.push({ at: i * 100 + random() * 60, z: i * 0.21 });
  const p = { x: 0, y: 0, z: 0, a: 0, pose: 1 }, trail = new Trail(p), speeds = []; let was = 0;
  for (let t = 0; t < 5900; t += 1000 / 60) { while (news[0]?.at <= t) trail.add(news[0].at, { x: 0, y: 0, z: news.shift().z, a: 0, pose: 1 }); trail.follow(t, p, 1 / 60); if (t > 1000) speeds.push((p.z - was) * 60); was = p.z; }
  assert.ok(Math.min(...speeds) > 1.4 && Math.max(...speeds) < 2.9, `${Math.min(...speeds)} to ${Math.max(...speeds)}`);
});
test('somebody who stood still sets off from where they stood, and a jump across the room is a jump', () => {
  const p = { x: 0, y: 0, z: 0, a: 0, pose: 0 }, trail = new Trail(p); trail.follow(5000, p, 1 / 60); trail.add(5000, { x: 0, y: 0, z: 0.2, a: 0, pose: 1 }); trail.follow(5016, p, 1 / 60); assert.equal(p.z, 0); trail.follow(5120, p, 1 / 60); assert.ok(p.z > 0 && p.z < 0.2); assert.equal(p.pose, 1);
  trail.add(5200, { x: 9, y: 0, z: 0, a: 0, pose: 2 }); trail.follow(5201, p, 1 / 60); assert.equal(p.x, 9); assert.equal(p.pose, 2);
});
