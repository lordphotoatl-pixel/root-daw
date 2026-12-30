// Drives an installed Chrome or Edge over its own debugging line, for tests and pictures. It gets an empty profile of its own, so nobody's browser is touched.
import { spawn } from 'node:child_process';
import { existsSync, mkdtempSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import path from 'node:path';
import WebSocket from 'ws';

const PLACES = [process.env.SOUL_CHROME, 'C:/Program Files/Google/Chrome/Application/chrome.exe', 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', '/opt/pw-browsers/chromium', '/usr/bin/chromium', '/usr/bin/google-chrome'];
// Without a graphics card, Windows draws pages itself, as in Soul’s own window there. Making Edge draw every page through SwiftShader instead held two pages up for minutes.
export const FLAGS = process.platform === 'win32' ? ['--enable-unsafe-swiftshader'] : ['--use-angle=swiftshader', '--enable-unsafe-swiftshader', '--ignore-gpu-blocklist'];
export async function launch(more = []) {
  if (process.env.SOUL_WEBKIT) return (await import('./webkit.mjs')).launch();
  const file = PLACES.find(p => p && existsSync(p)), profile = mkdtempSync(path.join(tmpdir(), 'soul-browser-'));
  if (!file) throw new Error('No Chrome or Edge here. Set SOUL_CHROME to one.');
  const program = spawn(file, ['--headless=new', '--remote-debugging-port=0', `--user-data-dir=${profile}`, '--no-first-run', '--no-default-browser-check', '--mute-audio', ...(process.env.SOUL_GPU ? ['--use-angle=d3d11', '--ignore-gpu-blocklist', '--enable-gpu'] : FLAGS), '--disable-background-timer-throttling', '--disable-renderer-backgrounding', '--disable-backgrounding-occluded-windows', '--autoplay-policy=no-user-gesture-required', '--disable-features=WebRtcHideLocalIpsWithMdns', ...more, 'about:blank'], { stdio: ['ignore', 'ignore', 'pipe'] });
  const address = await new Promise((done, fail) => { let said = ''; const late = setTimeout(() => fail(new Error('The browser didn’t start: ' + said)), 20000); program.stderr.on('data', d => { said += d; const m = /DevTools listening on (\S+)/.exec(said); if (m) { clearTimeout(late); done(m[1]); } }); });
  const socket = new WebSocket(address, { perMessageDeflate: false }), waiting = new Map(), heard = new Map(); let next = 1;
  await new Promise((done, fail) => { socket.on('open', done); socket.on('error', fail); });
  socket.on('message', data => { const m = JSON.parse(data); if (m.id) { const w = waiting.get(m.id); waiting.delete(m.id); return m.error ? w.fail(new Error(m.error.message)) : w.done(m.result); } return heard.get(m.sessionId)?.(m); });
  const send = (method, params = {}, sessionId) => new Promise((done, fail) => { const id = next++; waiting.set(id, { done, fail }); socket.send(JSON.stringify({ id, method, params, sessionId })); });
  return {
    async page(url, { width = 1360, height = 860, scale = 1 } = {}) {
      const { browserContextId } = await send('Target.createBrowserContext'), { targetId } = await send('Target.createTarget', { url: 'about:blank', browserContextId }), { sessionId } = await send('Target.attachToTarget', { targetId, flatten: true }), problems = [], say = (method, params) => send(method, params, sessionId);
      heard.set(sessionId, m => { if (m.method === 'Runtime.exceptionThrown') problems.push(m.params.exceptionDetails.exception?.description ?? m.params.exceptionDetails.text); if (m.method === 'Runtime.consoleAPICalled' && m.params.type === 'error') problems.push(m.params.args.map(a => a.value ?? a.description).join(' ')); });
      await say('Runtime.enable'); await say('Page.enable'); await say('Emulation.setDeviceMetricsOverride', { width, height, deviceScaleFactor: scale, mobile: false }); await say('Emulation.setFocusEmulationEnabled', { enabled: true }); await say('Emulation.setEmulatedMedia', { features: [{ name: 'prefers-reduced-motion', value: process.env.SOUL_STILL ? 'reduce' : 'no-preference' }] }); await say('Page.navigate', { url });
      const page = { say, get problems() { return problems; }, set problems(list) { problems.splice(0, Infinity, ...list); },
        async run(work, ...args) { const { result, exceptionDetails } = await say('Runtime.evaluate', { expression: `(${work})(...${JSON.stringify(args)})`, awaitPromise: true, returnByValue: true }); if (exceptionDetails) throw new Error(exceptionDetails.exception?.description ?? exceptionDetails.text); return result.value; },
        async until(what, work, ...args) { const end = Date.now() + 90000; for (;;) { const v = await page.run(work, ...args).catch(error => { if (Date.now() > end) throw error; }); if (v) return v; if (Date.now() > end) throw new Error(`waited for ${what}; the page says: ${await page.run(() => document.body.innerText.slice(0, 900))}`); await new Promise(done => setTimeout(done, 60)); } },
        /** Presses the button with these words the way a mouse does, once it has stopped moving, so something lying on top of it would be noticed. */
        async click(words, inside = 'body') { const at = await page.until(`a button “${words}”`, async (w, i) => { const el = [...document.querySelectorAll(`${i} button`)].find(b => !b.disabled && (b.innerText.trim() === w || b.title === w || b.getAttribute('aria-label') === w)); if (!el) return null; el.scrollIntoView({ block: 'nearest' }); const spot = () => { const r = el.getBoundingClientRect(); return [r.x, r.y, r.width, r.height].join(); }, was = spot(); await new Promise(done => setTimeout(done, 90)); /* what the server says a moment later can still move it */ await new Promise(done => requestAnimationFrame(() => requestAnimationFrame(done))); if (!el.isConnected || spot() !== was) return null; const b = el.getBoundingClientRect(), x = b.x + b.width / 2, y = b.y + b.height / 2, top = document.elementFromPoint(x, y); return el === top || el.contains(top) ? { x, y } : null; }, words, inside); for (const type of ['mousePressed', 'mouseReleased']) await say('Input.dispatchMouseEvent', { type, ...at, button: 'left', clickCount: 1 }); },
        key: (type, code, key, keyCode) => say('Input.dispatchKeyEvent', { type, code, key, windowsVirtualKeyCode: keyCode }),
        async picture(to, type = 'png') { const { data } = await say('Page.captureScreenshot', { format: type, ...(type === 'jpeg' ? { quality: 86 } : {}) }); writeFileSync(to, Buffer.from(data, 'base64')); } };
      return page;
    },
    async close() { const gone = new Promise(done => program.once('exit', done)); await send('Browser.close').catch(() => {}); await Promise.race([gone, new Promise(done => setTimeout(done, 4000))]); if (program.exitCode === null) program.kill(); socket.terminate(); try { rmSync(profile, { recursive: true, force: true, maxRetries: 5, retryDelay: 200 }); } catch {} },
  };
}
