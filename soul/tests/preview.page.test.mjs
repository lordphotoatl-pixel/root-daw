// Your character in the creator's picture, over lines that are slow, break, or lose the graphics card: never just an empty box.
import { test } from 'node:test';
import http from 'node:http'; import path from 'node:path'; import { fileURLToPath } from 'node:url'; import { readdirSync, statSync } from 'node:fs'; import { gunzipSync } from 'node:zlib';
import { assert, person, port, rest, skip } from './sports.page.mjs';

const PICTURES = process.env.SOUL_PICTURES, dist = path.join(path.dirname(fileURLToPath(import.meta.url)), '..', 'dist');
/** The page's own way of fetching, with a tap on the character parts: 'open', 'shut', or bytes at a time. */
const TAP = `window.tap = 'shut'; const real = window.fetch; window.asked = 0; window.fetch = async (u, o) => { if (!/parts-\\w+\\.bin/.test(String(u))) return real(u, o); ++window.asked; if (window.tap === 'shut') throw new TypeError('Failed to fetch'); const r = await real(u, o), all = new Uint8Array(await r.arrayBuffer()); let at = 0; return new Response(new ReadableStream({ async pull(c) { while (window.tap === 'half' && at > all.length / 2) await new Promise(f => setTimeout(f, 30)); if (window.tap === 'cut' && at > all.length / 3) { c.error(new TypeError('cut')); return; } if (at >= all.length) { c.close(); return; } c.enqueue(all.slice(at, at += 500000)); } })); };`;
const words = '(document.querySelector(".getting")?.textContent ?? "")', body = '!!soul.app.ui.sheet?.portrait?.here';
/** How much of the picture somebody fills, counted from what's really on it. */
const filled = `(() => { const c = document.querySelector('.creator .mirror canvas'), d = document.createElement('canvas'); d.width = 80; d.height = 120; const x = d.getContext('2d'); x.drawImage(c, 0, 0, 80, 120); const p = x.getImageData(0, 0, 80, 120).data; let n = 0; for (let i = 3; i < p.length; i += 4) if (p[i] > 128) ++n; return n / 9600; })()`;

test('a slow line shows how far it is, a broken one says so, and both end with somebody in the picture', { skip, timeout: 120000 }, async () => {
  const a = await person('Preview', '', { before: TAP, width: 1360, height: 860 }), shot = async n => { if (PICTURES) { await rest(500); await a.picture(`${PICTURES}/preview-${n}.png`); } };
  await a.run('soul.app.sheet("look")'); await a.until(`/didn’t load/.test(${words})`, 15000); await shot('broken'); const before = await a.run('asked');
  await a.run('window.tap = "half"'); await a.click('Try again', '.creator button'); await a.until(`/5\\d%/.test(${words})`, 15000); assert.ok(await a.run('asked') > before); await shot('halfway');
  await a.run('window.tap = "open"'); await a.until(body, 20000); await a.until(`${words} === ""`); await rest(400); assert.ok(await a.run(filled) > 0.1, 'somebody is there');
  // The sliders move the person, not only the numbers.
  const set = (name, v) => a.run(`(() => { const r = [...document.querySelectorAll('.creator input[type=range]')].find(r => (r.closest('label')?.textContent ?? r.getAttribute('aria-label') ?? '').includes(${JSON.stringify(name)})); r.dispatchEvent(new PointerEvent('pointerdown')); r.value = ${v}; r.dispatchEvent(new Event('input', { bubbles: true })); r.dispatchEvent(new Event('change', { bubbles: true })); return 1; })()`);
  const all = async v => { for (const n of ['Weight', 'Muscle', 'Shoulders', 'Waist', 'Hips', 'Thighs', 'Arms']) await set(n, v); await rest(900); return a.run(filled); };
  const slim = await all(0); await shot('slim'); const big = await all(100); await shot('big'); assert.ok(big > slim * 1.2, `${slim} to ${big}`);
  await a.close();
});
test('a line that breaks halfway is taken up again by itself', { skip, timeout: 60000 }, async () => {
  const a = await person('Cut', '', { before: TAP.replace("'shut'", "'cut'") }); await a.run('soul.app.sheet("look")'); await a.until('asked >= 2', 15000); await a.run('window.tap = "open"'); await a.until(body, 25000); assert.equal(await a.run(words), ''); await a.close();
});
test('the page is sent packed to others, once, and parts are kept', { skip }, async () => {
  const get = (name, headers = {}) => new Promise((ok, no) => http.get({ port, host: '127.0.0.1', path: name, headers: { host: 'some.trycloudflare.com', ...headers } }, r => { const all = []; r.on('data', d => all.push(d)); r.on('end', () => ok({ status: r.statusCode, headers: r.headers, body: Buffer.concat(all) })); }).on('error', no));
  const part = readdirSync(dist).find(f => /^parts-\w{8}\.bin$/.test(f)), one = await get(`/${part}`); assert.equal(one.body.length, statSync(path.join(dist, part)).size); assert.match(one.headers['cache-control'], /immutable/);
  const page = await get('/soul.js', { 'accept-encoding': 'gzip, br' }); assert.equal(page.headers['content-encoding'], 'gzip'); assert.equal(gunzipSync(page.body).length, statSync(path.join(dist, 'soul.js')).size); assert.ok(page.body.length < 1e6, String(page.body.length)); assert.equal(page.headers['cache-control'], 'no-cache');
  const again = await get('/soul.js', { 'accept-encoding': 'gzip, br', 'if-none-match': `W/${page.headers.etag}` }); assert.equal(again.status, 304); assert.equal(again.body.length, 0);
  assert.equal((await get('/soul.js')).headers['content-encoding'], undefined); assert.equal((await get('/soul.js', { host: '127.0.0.1:8787', 'accept-encoding': 'gzip' })).headers['content-encoding'], undefined);
});
test('losing the graphics card leaves the drawn picture', { skip: skip || !PICTURES && 'only with pictures, since it needs the 3D view', timeout: 120000 }, async () => {
  const a = await person('Lost', '', { three: true, view: 'world', width: 1360, height: 860 }); await a.run('soul.app.sheet("look")'); await a.until(body, 40000); await rest(1500); await a.picture(`${PICTURES}/preview-3d.png`);
  await a.run('(() => { const g = soul.app.ui.sheet.portrait.renderer.getContext(); g.getExtension("WEBGL_lose_context").loseContext(); return 1; })()'); await a.until('soul.app.ui.sheet.byHand && !!soul.app.ui.sheet.portrait && !soul.app.ui.sheet.portrait.renderer', 8000); await a.until(body, 8000); await rest(1500); assert.ok(await a.run(filled) > 0.1); await a.picture(`${PICTURES}/preview-lost.png`); await a.close();
});
