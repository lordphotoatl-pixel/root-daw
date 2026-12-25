// Faces, the beat people nod to, and what they can do on purpose.
import test from 'node:test';
import assert from 'node:assert/strict';
import { Beat } from '../client/world/beat.js';
import { feelingOf, FEELINGS } from '../client/characters/feelings.js';
import { EMOTES, FIRST, LAST, emoteOf } from '../client/characters/emotes.js';
import { MOVES, Pose } from '../client/characters/moves.js';

for (const [bpm, name] of [[84, 'slow'], [96, 'boom bap'], [120, 'house'], [142, 'quick']]) test(`the beat is found in a ${name} song`, () => {
  const b = new Beat(), level = t => { const f = t * bpm / 60 % 1, h = t * bpm / 30 % 1; return 0.05 + 0.5 * Math.exp(-f * 7) + 0.12 * Math.exp(-h * 9); }; let frame = 0;
  for (let t = 0; t < 14; t += frame % 3 ? 0.03 : 0.045, ++frame) b.hear(level(t), t);
  assert.ok(Math.abs(b.bpm - bpm) < 2, `${b.bpm} for ${bpm}`); const at = 14 - 14 % (60 / bpm), off = b.count(at) - Math.round(b.count(at)); assert.ok(Math.abs(off) < 0.16, `off by ${off} beats`);
});
test('silence and a held note have no beat', () => { for (const v of [0, 0.4]) { const b = new Beat(); for (let t = 0; t < 10; t += 0.03) b.hear(v, t); assert.equal(b.now(10), undefined); } });
test('chat shows on faces', () => {
  for (const [text, feeling] of [['lmaooo', 'laugh'], ['THAT IS FIRE', 'hyped'], ['🔥🔥', 'hyped'], ['omg', 'wow'], ['love this one', 'love'], ['so sad', 'sad'], ['nasty bassline', 'stank'], ['hey everyone', 'happy'], ['which key is it?', 'think'], ['the second verse starts at bar nine', null], ['', null], [null, null]]) assert.equal(feelingOf(text), feeling, String(text));
  for (const [, feeling] of [[0, 'cool']]) assert.ok(FEELINGS[feeling]);
});
test('every emote can be played, and nothing about it breaks a joint', () => {
  assert.equal(new Set(EMOTES.map(e => e.name)).size, EMOTES.length); assert.equal(emoteOf(FIRST), EMOTES[0]); assert.equal(emoteOf(LAST), EMOTES.at(-1)); assert.equal(emoteOf(LAST + 1), null); assert.equal(emoteOf(3), null);
  for (const e of EMOTES) { assert.ok(MOVES[e.move], e.move); assert.ok(FEELINGS[e.feel], e.feel); for (const beat of [undefined, 0]) for (let t = 0; t < 6; t += 0.05) { const p = new Pose(); MOVES[e.move](p, t, { seed: 1, phase: 0, beat: beat === undefined ? undefined : t * 2 }); for (const v of p.turns) assert.ok(Number.isFinite(v) && Math.abs(v) < 7, `${e.move} at ${t}`); for (const v of p.at) assert.ok(Math.abs(v) < 0.6, `${e.move} at ${t}`); } }
});
