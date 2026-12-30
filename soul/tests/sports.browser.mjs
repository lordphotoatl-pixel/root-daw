// Drives a real browser, Edge or Chrome, whichever this computer has. Nothing is downloaded: it only needs `ws`, which Soul has already.
import { spawn } from 'node:child_process';
import { existsSync, mkdtempSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import path from 'node:path';
import WebSocket from 'ws';
import { FLAGS } from './browser.mjs';

const FOUND = [process.env.SOUL_BROWSER, 'C:/Program Files (x86)/Microsoft/Edge/Application/msedge.exe', 'C:/Program Files/Google/Chrome/Application/chrome.exe', '/Applications/Google Chrome.app/Contents/MacOS/Google Chrome', '/usr/bin/google-chrome', '/usr/bin/chromium', '/opt/pw-browsers/chromium'].find(f => f && existsSync(f));
export const hasBrowser = !!FOUND, rest = ms => new Promise(done => setTimeout(done, ms));
/** How many times longer than usual to wait, for slow computers. */
export const PATIENCE = Number(process.env.SOUL_PATIENCE) || 1;
const CODE = { ' ': 'Space', Enter: 'Enter', Escape: 'Escape', Shift: 'ShiftLeft' };

/** plain: no 3D, and much quicker on a computer without a graphics card. */
export async function openBrowser({ plain = false } = {}) {
  const folder = mkdtempSync(path.join(tmpdir(), 'soul-browser-'));
  const child = spawn(FOUND, ['--headless=new', '--remote-debugging-port=0', `--user-data-dir=${folder}`, '--no-first-run', '--no-default-browser-check', '--disable-extensions', '--disable-sync', '--disable-background-networking', '--disable-background-timer-throttling', '--disable-backgrounding-occluded-windows', '--disable-renderer-backgrounding', ...(plain ? ['--disable-gpu'] : FLAGS), '--mute-audio', 'about:blank'], { stdio: ['ignore', 'ignore', 'pipe'], windowsHide: true });
  const url = await new Promise((done, fail) => { let said = ''; const timer = setTimeout(() => fail(new Error('The browser didn’t start: ' + said.slice(-400))), 20000); child.stderr.on('data', d => { said += d; const m = /ws:\/\/\S+/.exec(said); if (m) { clearTimeout(timer); done(m[0]); } }); child.on('exit', () => fail(new Error('The browser closed: ' + said.slice(-400)))); });
  const socket = new WebSocket(url, { perMessageDeflate: false }), waiting = new Map(), pages = new Map(); let n = 0;
  await new Promise((done, fail) => { socket.on('open', done); socket.on('error', fail); });
  const send = (method, params = {}, sessionId) => new Promise((done, fail) => { const id = ++n; waiting.set(id, [done, fail, method]); socket.send(JSON.stringify({ id, method, params, sessionId })); });
  socket.on('message', data => { const m = JSON.parse(data); if (m.id) { const [done, fail, method] = waiting.get(m.id) ?? []; waiting.delete(m.id); if (m.error) fail?.(new Error(`${method}: ${m.error.message}`)); else done?.(m.result); } else pages.get(m.sessionId)?.heard(m); });
  return {
    async page(address, { width = 1280, height = 800, before = '', from = '' } = {}) {
      const { browserContextId } = await send('Target.createBrowserContext'), { targetId } = await send('Target.createTarget', { url: 'about:blank', browserContextId, width, height }), { sessionId } = await send('Target.attachToTarget', { targetId, flatten: true }), to = (method, params) => send(method, params, sessionId);
      const page = { errors: [], heard(m) { if (m.method === 'Runtime.exceptionThrown') page.errors.push(m.params.exceptionDetails.exception?.description ?? m.params.exceptionDetails.text); if (m.method === 'Runtime.consoleAPICalled' && m.params.type === 'error') page.errors.push(m.params.args.map(a => a.value ?? a.description).join(' ')); },
        /** Runs in the page; `code` may be a function, and may wait. */
        async run(code, ...args) { const r = await to('Runtime.evaluate', { expression: typeof code === 'function' ? `(${code})(...${JSON.stringify(args)})` : code, awaitPromise: true, returnByValue: true, userGesture: true }); if (r.exceptionDetails) throw new Error(r.exceptionDetails.exception?.description ?? r.exceptionDetails.text); return r.result.value; },
        async until(code, ms = 15000, ...args) { ms *= PATIENCE; const end = Date.now() + ms; for (;;) { const v = await page.run(code, ...args); if (v) return v; if (Date.now() > end) throw new Error(`Waited ${ms} ms for ${code}; the page says: ${(await page.run('document.body.innerText')).replace(/\s+/g, ' ').replace(/^(.{160}).*(.{420})$/, '$1 … $2')}`); await rest(60); } },
        key(key, down) { const code = CODE[key] ?? (key.length === 1 ? `Key${key.toUpperCase()}` : key); return to('Input.dispatchKeyEvent', { type: down ? 'keyDown' : 'keyUp', key, code, windowsVirtualKeyCode: key.length === 1 ? key.toUpperCase().charCodeAt(0) : { Escape: 27, Enter: 13, Shift: 16 }[key] ?? 0 }); },
        async tap(key, ms = 40) { await page.key(key, true); await rest(ms); await page.key(key, false); },
        mouse(type, x, y, button = 'left') { return to('Input.dispatchMouseEvent', { type, x, y, button, clickCount: 1 }); },
        /** Clicks the button that says this, where a person would, once it has stopped moving. */
        async click(words, where = 'button') { const at = await page.until(async (words, where) => { const el = [...document.querySelectorAll(where)].find(b => (b.innerText.trim() === words || b.getAttribute('aria-label') === words) && !b.disabled && b.getClientRects().length); if (!el) return null; el.scrollIntoView({ block: 'nearest' }); const spot = () => { const r = el.getBoundingClientRect(); return [r.x, r.y, r.width, r.height].join(); }, was = spot(); await new Promise(done => setTimeout(done, 90)); /* what the server says a moment later can still move it */ await new Promise(done => requestAnimationFrame(() => requestAnimationFrame(done))); if (!el.isConnected || spot() !== was) return null; const r = el.getBoundingClientRect(); return { x: r.x + r.width / 2, y: r.y + r.height / 2 }; }, 8000, words, where); await page.mouse('mousePressed', at.x, at.y); await page.mouse('mouseReleased', at.x, at.y); },
        async fill(where, text) { await page.until(w => !!document.querySelector(w), 8000, where); await page.run((where, text) => { const el = document.querySelector(where); Object.getOwnPropertyDescriptor(Object.getPrototypeOf(el), 'value').set.call(el, text); el.dispatchEvent(new Event('input', { bubbles: true })); el.dispatchEvent(new Event('change', { bubbles: true })); }, where, text); },
        async picture(file, type = 'png') { const { data } = await to('Page.captureScreenshot', { format: type, ...(type === 'jpeg' ? { quality: 86 } : {}) }); writeFileSync(file, Buffer.from(data, 'base64')); },
        close: () => send('Target.disposeBrowserContext', { browserContextId }).catch(() => {}) };
      pages.set(sessionId, page); await Promise.all([to('Page.enable'), to('Runtime.enable'), to('Emulation.setFocusEmulationEnabled', { enabled: true }), to('Emulation.setDeviceMetricsOverride', { width, height, deviceScaleFactor: 1, mobile: false })]);
      if (from) await to('Network.enable'); if (from) await to('Network.setExtraHTTPHeaders', { headers: { 'x-forwarded-for': from } });
      if (before) await to('Page.addScriptToEvaluateOnNewDocument', { source: before });
      await to('Page.navigate', { url: address }); return page;
    },
    async close() { const gone = new Promise(done => child.once('exit', done)); await send('Browser.close').catch(() => {}); await Promise.race([gone, rest(5000)]); if (child.exitCode === null) child.kill(); for (let i = 0; i < 10; ++i) { try { rmSync(folder, { recursive: true, force: true }); break; } catch { await rest(200); } } } };
}
