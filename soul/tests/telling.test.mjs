// Tico Rico and Dapper Dayo talking: lips that meet on every m, b and p, and hands that do what the words say, when they say it.
import test from 'node:test';
import assert from 'node:assert/strict';
import { lips, Telling, SHAPES } from '../client/street/telling.js';
import { LINES, DAYO, ROUGH } from '../client/street/lines.js';
import * as tico from '../client/street/voice.js'; import * as dayo from '../client/street/dayo-voice.js'; import * as rough from '../client/street/rough-voice.js';
const ALL = [[LINES, tico], [DAYO, dayo], [ROUGH, rough]].flatMap(([lines, v]) => Object.entries(lines).map(([id, words]) => ({ id, words, secs: v.SPOTS[id][1], times: v.CUES[id][0] }))), F = { base: 1.2, head: 1.6, chest: 1.3, front: 0.25, k: 1 }, tell = (l, free) => new Telling(l.words, l.times, l.secs, null, free);

test('the lips meet where they have to, and move with the sound', () => {
  const RATE = 24000, wave = Float32Array.from({ length: RATE * 2 }, (_, i) => i < RATE * 1.5 ? 0.3 * Math.sin(i / RATE * 2 * Math.PI * 140) + 0.25 * Math.sin(i / RATE * 2 * Math.PI * 800) : 0), mouth = lips(wave, RATE, 0.1, 1.8, [0.6]);
  assert.ok(mouth(0.4)[0] > 0.3, `open while it sounds: ${mouth(0.4)}`); assert.ok(mouth(0.57)[0] < 0.02, `shut for the m: ${mouth(0.57)}`); assert.ok(mouth(0.8)[0] > 0.3); assert.ok(mouth(1.7)[0] < 0.05, `shut when it's quiet: ${mouth(1.7)}`); assert.deepEqual(mouth(2), [0, 0, 0]); assert.ok(mouth(0.4)[0] > 0.3, 'and it can be asked again');
});
test('the hands say what the words say, on the word', () => {
  const deed = (words, times, secs) => new Telling(words, times, secs).done.filter(d => d.what !== 'beat').map(d => [d.what, d.t]);
  assert.deepEqual(deed('Hello chips', [0, 1], 2), [['money', 1]]); assert.deepEqual(deed('Hello no', [0, 1], 2), [['no', 1]]); assert.deepEqual(deed('Hello you', [0, 1], 2), [['you', 1]]); assert.deepEqual(deed('Are they late?', [0, 0.4, 0.8], 2), [['shrug', 0.8]]);
  const t = new Telling('Hello you', [0, 1], 2), side = t.done.find(d => d.what === 'you').side, h = t.hand(side, 1.02, F); assert.ok(h.fingers.z > 0.9, 'it points at you'); assert.ok(h.index[0] < 0.2 && h.grip[0] > 1.1, 'with one finger');
});
test('every line keeps the hands busy, in front of the body, and never jumping', () => {
  let busy = 0; for (const l of ALL) for (const free of [['L', 'R'], ['L']]) {
    const t = tell(l, free); if (free.length === 2) busy += t.done.length / l.secs; assert.ok(t.done.length, `${l.id} does something`); for (const d of t.done) { assert.ok(d.t >= 0 && d.t < l.secs, l.id); assert.ok([...d.side].every(q => free.includes(q)), `${l.id}: a hand that holds something stays still`); }
    for (const q of free) { const x = q === 'L' ? 1 : -1; let was = null; for (let s = 0; s < l.secs; s += 1 / 60) { const h = t.hand(q, s, F); assert.ok([...h.at.toArray(), ...h.fingers.toArray(), ...h.palm.toArray(), ...h.index, ...h.grip].every(Number.isFinite), l.id); assert.ok(h.at.x * x > -0.03, `${l.id} ${q} ${s.toFixed(2)}: hands don't cross`); assert.ok(h.at.y > 1.12 && h.at.y < 1.75 && h.at.z > 0.1, `${l.id} ${q} ${s.toFixed(2)} ${h.at.toArray()}`); if (was) assert.ok(h.at.distanceTo(was) < 0.09, `${l.id} ${q} ${s.toFixed(2)}: ${h.at.distanceTo(was)} m in a sixtieth of a second`); was = h.at; } }
    for (let s = 0; s < l.secs; s += 0.05) { const h = t.head(s); assert.ok(Math.abs(h.nod) < 0.4 && Math.abs(h.turn) < 0.4 && Math.abs(h.lean) < 0.3, l.id); }
  }
  assert.ok(busy / ALL.length > 0.8, `${(busy / ALL.length).toFixed(2)} a second`); for (const f of Object.values(SHAPES)) assert.equal(f(F, 1, 0).length, 17);
});
