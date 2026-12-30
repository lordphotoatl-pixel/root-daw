// The frames switch: what it does on screens of different speeds, and what always comes before it.
import test from 'node:test';
import assert from 'node:assert/strict';
import { Counter, Pace, chosen, rateFor } from '../client/world/pace.js';

/** Pictures a second on a screen that shows `screen` of them, with the small unevenness real ones have. */
const run = (screen, rate, steady) => { const pace = new Pace(); let n = 0; for (let i = 0; i < screen * 10; ++i) if (pace.now(5000 + i * 1000 / screen + (i * 7919 % 10) * 0.04, rate, steady)) ++n; return n / 10; };

test('30 and 60 are 30 and 60 on every screen, and the most is what the screen can', () => {
  for (const screen of [59.94, 60, 75, 120, 144, 165, 240]) {
    for (const rate of [30, 60]) { const n = run(screen, rate, true); assert.ok(n > rate * 0.96 && n < rate * 1.06, `${rate} on a screen of ${screen}: ${n}`); }
    assert.ok(run(screen, Infinity, true) > screen * 0.99);
  }
});
test('left by itself, a view is drawn as it always was', () => {
  const before = (screen, rate) => { let n = 0, drawn = 0; for (let i = 0; i < screen * 10; ++i) { const now = 5000 + i * 1000 / screen; if (now - drawn < 1000 / rate - 3) continue; drawn = now; ++n; } return n / 10; };
  for (const screen of [60, 144]) for (const rate of [20, 24, 30, 40]) assert.ok(Math.abs(run(screen, rate) - before(screen, rate)) < 0.7, `${rate} on ${screen}`);
});
test('sound comes first', () => {
  assert.equal(chosen('auto', false), undefined); assert.equal(chosen(undefined, true), undefined);
  assert.equal(chosen('most', false), Infinity); assert.equal(chosen('most', true), 60);
  assert.equal(rateFor(40, 30, chosen('60', true)), 30, 'a table beside a DAW stays at 30'); assert.equal(rateFor(40, 30, undefined), 30);
  assert.equal(rateFor(40, undefined, 60), 60); assert.equal(rateFor(40, undefined, undefined), 40); assert.equal(rateFor(40, 60, undefined), 60);
});
test('the number shown is the number drawn', () => {
  const c = new Counter(); let told = 0; for (let i = 0; i < 200; ++i) if (c.drew(1000 + i * 1000 / 50)) { ++told; assert.ok(Math.abs(c.value - 50) <= 1, `${c.value}`); } assert.equal(told, 3);
  assert.equal(c.drew(90000), false, 'time away from the room isn’t counted');
});
test('no hitches: on a screen of 60, 30 is every second picture and 60 is every one', () => {
  for (const [rate, step] of [[30, 2], [60, 1]]) for (const screen of [59.9, 60, 60.3]) { const pace = new Pace(), at = []; for (let i = 0; i < 3000; ++i) if (pace.now(5000 + i * 1000 / screen + (i * 7919 % 10) * 0.04, rate, true)) at.push(i); assert.ok(at.every((n, i) => !i || n - at[i - 1] === step), `${rate} on ${screen}`); }
});
