// Hands at every instrument, the decks and the pinball machine: whoever plays, short, tall, slim or heavy, both hands really get there.
import test from 'node:test';
import assert from 'node:assert/strict';
import http from 'node:http';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';
import { launch } from './browser.mjs';

const soul = path.join(path.dirname(fileURLToPath(import.meta.url)), '..');
test('hands where they belong', { timeout: 300000 }, async t => {
  const { outputFiles } = await build({ stdin: { contents: `
    import { Avatar } from './client/world/avatar.js'; import { PLAYPOSE, spotFor } from './client/world/playing.js'; import { load, lookFor } from './client/characters/character.js'; import * as THREE from 'three';
    const NOTES = { piano: [24, 48, 60, 64, 96], synth: [41, 60, 72], guitar: [[41, 0], [57, 2], [76, 5]], bass: [[28, 0], [35, 1], [55, 3]], drums: [37, 38, 42, 41, 45, 48, 49, 51], dj: [0, 1, 2], pinball: [0] }, KIND = { dj: 'turntable' };
    window.look = async () => { await load(); const found = [], tried = [];
      for (const [who, height, weight] of [['Mira 3', 0, 15], ['Mira 3', 50, 50], ['Dex 4', 50, 95], ['Dex 4', 100, 60]]) for (const [pose, kind] of Object.entries(PLAYPOSE)) for (const k of kind === 'guitar' ? ['guitar', 'bass'] : [kind]) {
        const a = new Avatar({ ...lookFor(undefined, who), height, weight }, 'x'); await new Promise(d => setTimeout(d, 0)); a.pose = +pose; a.band = k; a.group.position.y = spotFor({ k: KIND[k] ?? k, x: 0, z: 0, r: 0 }).y; new THREE.Scene().add(a.group); for (let i = 0; i < 30; ++i) a.update(1 / 60, 1);
        for (const n of NOTES[k]) { const [note, string] = [n].flat(); if (k === 'dj') a.playing.decks = [[1, n === 0], [1, n === 1]]; for (let i = 0; i < 8; ++i) { if (!['dj', 'pinball'].includes(k)) a.played([[note, 90, string]]); for (let j = 0; j < 12; ++j) a.update(1 / 60, 1); a.played([[note, 0, string]]); }
          for (const side of ['L', 'R']) { const m = a.playing.fit.now[side], d = m.real.distanceTo(m.wrist); tried.push(d); if (!(d < 0.025)) found.push(k + ' ' + note + ' ' + side + ' ' + who + ' ' + height + ': ' + Math.round(d * 1000) + ' mm'); } }
        a.dispose(); } return { found, tried: tried.length }; };`, resolveDir: soul }, bundle: true, format: 'esm', write: false });
  const server = http.createServer((q, r) => { const js = q.url === '/hands.js'; r.setHeader('content-type', js ? 'text/javascript' : 'text/html'); r.end(js ? outputFiles[0].text : '<!doctype html><script type="module" src="/hands.js"></script>'); }); await new Promise(d => server.listen(0, '127.0.0.1', d));
  const browser = await launch(), page = await browser.page(`http://127.0.0.1:${server.address().port}/`); t.after(async () => { await browser.close(); server.close(); });
  await page.until('the page', () => !!window.look); const { found, tried } = await page.run(() => window.look()); assert.ok(tried > 100, `${tried} hands`); assert.deepEqual(found, []);
});
