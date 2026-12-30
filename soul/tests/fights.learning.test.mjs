// Learning to fight: three styles at a time, moves that open, and no way to farm it.
import test from 'node:test';
import assert from 'node:assert/strict';
import { DatabaseSync } from 'node:sqlite';
import { DAILY, GRADES, gradeOf, Learning, opened, SAME, SLOTS } from '../server/fights/learning.mjs';

function make(more) {
  const db = new DatabaseSync(':memory:'); db.exec("PRAGMA foreign_keys = ON; CREATE TABLE users (id TEXT PRIMARY KEY); INSERT INTO users VALUES ('a'), ('b'), ('guest')");
  const store = { script: s => db.exec(s), run: (s, ...v) => db.prepare(s).run(...v), get: (s, ...v) => db.prepare(s).get(...v), all: (s, ...v) => db.prepare(s).all(...v), together: f => { db.exec('BEGIN'); try { const r = f(); db.exec('COMMIT'); return r; } catch (e) { db.exec('ROLLBACK'); throw e; } } };
  const clock = { at: Date.UTC(2026, 0, 1) }; return { store, clock, learn: new Learning(store, { now: () => clock.at, keeps: u => u !== 'guest', ...more }) };
}
const many = { jab: 8, front: 8, upper: 8 };
test('somebody new has street, and three moves of it', () => { const { learn } = make(), a = learn.of('a'); assert.deepEqual(a.picked, ['street']); assert.deepEqual(opened(a.points.street ?? 0), []); });
test('three styles at most, each once, and only real ones', () => { const { learn } = make(); assert.deepEqual(learn.pick('a', ['boxing', 'boxing', '__proto__', 7, 'wrestling', 'street', 'kickboxing']).picked, ['boxing', 'wrestling', 'street']); assert.equal(SLOTS, 3); for (const odd of [[], null, 'boxing', {}, ['constructor']]) assert.equal(learn.pick('a', odd).picked.length, 3); });
test('a style put away keeps what was learned', () => { const { learn } = make(); learn.pick('a', ['boxing']); learn.taught('a', { boxing: { jab: 5 } }, 'normal'); learn.pick('a', ['street']); assert.equal(learn.of('a').points.boxing, 10); assert.deepEqual(learn.pick('a', ['boxing']).picked, ['boxing']); assert.equal(learn.of('a').points.boxing, 10); });
test('each grade opens one more move', () => { assert.deepEqual(GRADES.map(g => opened(g.needs)), [[], ['punch'], ['punch', 'kick'], ['punch', 'kick', 'heavy'], ['punch', 'kick', 'heavy']]); assert.equal(gradeOf(39), 0); assert.equal(gradeOf(1e6), 4); });
test('one move over and over soon teaches nothing', () => { const { learn } = make(); assert.equal(learn.taught('a', { street: { jab: 500 } }, 'normal').street.more, SAME * 2); });
test('nothing landed teaches nothing, even with a win', () => { const { learn } = make(); assert.deepEqual(learn.taught('a', {}, 'person', true), {}); assert.deepEqual(learn.taught('a', { street: {} }, 'person', true), {}); assert.equal(learn.taught('a', { street: { jab: 1 } }, 'person', true).street.more, 3); });
test('a day only teaches so much, and the next one starts again', () => { const { learn, clock } = make(); for (let i = 0; i < 20; ++i) learn.taught('a', { street: many }, 'hard', true); assert.equal(learn.of('a').points.street, DAILY); assert.deepEqual(learn.taught('a', { boxing: many }, 'hard'), {}); clock.at += 86400000; assert.ok(learn.taught('a', { boxing: many }, 'hard').boxing.more > 0); assert.equal(learn.of('b').points.street, undefined); });
test('it says when a grade is reached, once', () => { const { learn } = make(); assert.equal(learn.taught('a', { street: many }, 'normal').street.up, true); assert.equal(learn.taught('a', { street: { jab: 1 } }, 'normal').street.up, false); });
test('a guest learns until they leave, and nothing is written down', () => { const { learn, store } = make(); learn.pick('guest', ['boxing', 'street']); learn.taught('guest', { boxing: many }, 'normal'); assert.equal(learn.of('guest').points.boxing, 48); assert.equal(store.all('SELECT * FROM fight_styles').length + store.all('SELECT * FROM fight_days').length, 0); learn.left('guest'); assert.deepEqual(learn.of('guest').picked, ['street']); });
test('odd names and opponents teach nothing', () => { const { learn } = make(); assert.deepEqual(learn.taught('a', { constructor: { jab: 3 }, nothing: { jab: 3 } }, 'person'), {}); assert.deepEqual(learn.taught('a', { street: { jab: 3 } }, 'toString'), {}); });
test('what somebody learned goes when their account does, and is still there after a restart', () => { const { learn, store } = make(); learn.taught('a', { street: { jab: 3 } }, 'person'); assert.equal(new Learning(store).of('a').points.street, 9); store.run("DELETE FROM users WHERE id = 'a'"); assert.equal(store.all('SELECT * FROM fight_styles').length, 0); });
