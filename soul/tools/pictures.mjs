// Renders the little pictures of each room from the world itself. Run again after changing how rooms look.
import { build } from 'esbuild';
import http from 'node:http';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
const { chromium } = createRequire(import.meta.url)('playwright');
const soul = path.join(path.dirname(fileURLToPath(import.meta.url)), '..'), only = process.argv.slice(2);
const { outputFiles } = await build({ stdin: { contents: `
  import { World } from './client/world/world.js'; import { startingLayout } from './server/layout.mjs'; import { load, lookFor } from './client/characters/character.js'; load();
  const w = window.w = new World(document.querySelector('canvas'), {}); w.adapt = false; w.setQuality('high');
  const CAST = { 'Dex 4': { weight: 34 }, 'Mira 3': { weight: 74 }, 'Otis 2': { weight: 82, muscle: 66 } };
  const who = (id, name, x, z, a, pose, avatar) => ({ id, name, x, y: 0, z, a, pose, zone: 'main', avatar: typeof avatar === 'string' ? { ...lookFor(undefined, avatar), ...CAST[avatar] } : avatar, media: {} });
  window.go = (kind, style, light, cam, people) => { w.enter(kind, { ...startingLayout(style), light }); w.setPeople([who('me', '', 0, 0, 0, 0, {}), ...people.map((p, i) => who('p' + i, '', ...p))], 'me'); for (const p of w.people.values()) p.avatar.tag.visible = false; Object.assign(w.at, { x: cam.x, z: cam.z, a: 0, y: 0 }); w.free = () => {}; w.yaw = cam.yaw; w.pitch = cam.pitch ?? 0.1; w.first = true; w.camera.fov = cam.fov ?? 62; w.camera.updateProjectionMatrix(); w.frames = 0; };`, resolveDir: soul }, bundle: true, format: 'esm', write: false });
const server = http.createServer((q, r) => { if (q.url === '/w.js') { r.setHeader('content-type', 'text/javascript'); return r.end(outputFiles[0].text); } if (q.url !== '/') try { r.setHeader('content-type', q.url.endsWith('.jpg') ? 'image/jpeg' : 'text/plain'); return r.end(readFileSync(path.join(soul, 'client', 'pictures', path.basename(q.url)))); } catch { r.statusCode = 404; return r.end(); } r.setHeader('content-type', 'text/html'); return r.end('<!doctype html><style>*{margin:0}canvas{width:100vw;height:100vh;display:block}</style><canvas></canvas><script type=module src=/w.js></script>'); }).listen(0);
const browser = await chromium.launch({ args: ['--use-angle=swiftshader', '--enable-unsafe-swiftshader', '--ignore-gpu-blocklist'] });
// The same people who sit at the card tables.
const A = 'Dex 4', B = 'Otis 2', C = 'Mira 3';
const studio = { x: -0.9, z: 3.1, yaw: -0.1, pitch: 0.12 }, at = { width: 560, height: 460 };
const shots = [
  ...['overcast', 'day', 'golden', 'night', 'neon', 'focus'].map(l => ({ n: `studio-${l}`, a: ['studio', l === 'neon' ? 'producer' : 'engineer', l, studio, [[-0.55, -1.5, 2.7, 0, C]]], at })),
  { n: 'club', a: ['club', '', 'neon', { x: 0, z: 4.5, yaw: 0, pitch: 0.04 }, [[-1.6, 0.2, 0.5, 4, A], [1.2, 0.8, -0.7, 4, B], [0, -0.9, 2.6, 4, C]]], at },
  { n: 'beats', a: ['beats', '', 'neon', { x: 0, z: 3.2, yaw: 0.1, pitch: 0.1 }, [[0.9, -0.6, 2.8, 4, B]]], at }, { n: 'lounge', a: ['lounge', '', 'golden', { x: 0.4, z: 4.2, yaw: 0, pitch: 0.12 }, []], at },
  { n: 'arcade', a: ['arcade', '', 'neon', { x: -1.6, z: 3.6, yaw: 0.55, pitch: 0.2, fov: 66 }, [[-5.6, -0.75, 0.75, 0, B], [-3.0, -0.7, -0.75, 0, C], [-6.1, 1.3, 1.9, 0, A]]], at },
  { n: 'casino', a: ['casino', '', 'neon', { x: 2.0, z: 3.6, yaw: 0.3, pitch: 0.02, fov: 70 }, [[0.9, -2.0, 2.9, 0, C], [-1.3, -2.1, -2.7, 0, A]]], at },
  { n: 'welcome', a: ['studio', 'engineer', 'overcast', { x: -1.1, z: 3.0, yaw: -0.13, pitch: 0.09, fov: 66 }, [[-0.7, -1.2, 2.5, 0, C], [0.95, -0.7, -2.2, 0, B]]], at: { width: 1000, height: 1040 } }].filter(s => !only.length || only.includes(s.n));
await Promise.all([0, 1, 2].map(async k => { const page = await browser.newPage(); page.on('pageerror', e => console.log(e.stack)); await page.goto(`http://127.0.0.1:${server.address().port}`); await page.waitForFunction('window.go'); await page.waitForTimeout(1500);
  // Nothing is drawn while the light is worked out, which takes long enough here already.
  await page.evaluate(() => { w.bounced.hurry = true; const step = w.bounced.step; w.bounced.step = function (ms, h) { step.call(this, 700, h, 1); }; const draw = w.composer.render, mirror = w.bounced.mirror; window.drawing = on => { w.composer.render = on ? draw : () => {}; w.bounced.mirror = on ? mirror : () => {}; }; });
  for (const s of shots.filter((_, i) => i % 3 === k)) { await page.setViewportSize(s.at); await page.evaluate(a => { drawing(false); window.go(...a); }, s.a); await page.waitForFunction('w.frames >= 4', null, { timeout: 240000 }); await page.waitForFunction('[...w.people].every(([id, p]) => id === "me" || p.avatar.group.children.length > 1)', null, { timeout: 60000 }).catch(() => console.log('nobody yet')); await page.waitForFunction('w.bounced.uniforms.roomMuch.value === 1 && !w.bounced.job && w.bounced.uniforms.roomTraced.value === 1', null, { timeout: 420000 }).catch(() => console.log('no light yet', s.n)); const drawn = await page.evaluate(() => { drawing(true); return w.frames; }); await page.waitForFunction(n => w.frames > n + 4, drawn, { timeout: 120000 }); await page.screenshot({ path: path.join(soul, 'client', 'pictures', `${s.n}.jpg`), type: 'jpeg', quality: 86 }); console.log(s.n); } }));
await browser.close(); server.close();
