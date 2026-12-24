// Soul's own page in a real browser, for the tests of the gym and the court. People press real keys; the server is the real one.
import assert from 'node:assert/strict';
import { after, before } from 'node:test';
import { existsSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { hasBrowser, openBrowser, rest, PATIENCE } from './sports.browser.mjs';
import { createSoul } from '../server/app.mjs';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';

const here = path.dirname(fileURLToPath(import.meta.url)), dist = path.join(here, '..', 'dist'), folder = mkdtempSync(path.join(tmpdir(), 'soul-page-'));
export const skip = !hasBrowser ? 'no Edge or Chrome here' : !existsSync(path.join(dist, 'soul.js')) ? 'run node build.mjs first' : false;
export let soul, port, browser; let people = 0, deep = null;
before(async () => { if (skip) return; soul = await createSoul({ folder, client: dist, admins: ['boss', 'boss small', 'boss phone'], trustProxy: true, sports: { court: 'free' } }); port = await soul.listen(0, '127.0.0.1'); browser = await openBrowser({ plain: true }); });
after(async () => { await browser?.close(); await (await deep)?.close(); await soul?.close(); rmSync(folder, { recursive: true, force: true }); });
/** A pretend controller, as the browser would report it: an Xbox layout unless told otherwise. Real ones are read through the same call. */
export const PAD = `window.pad = { id: 'Xbox Wireless Controller (STANDARD GAMEPAD Vendor: 045e Product: 0b13)', index: 0, connected: true, mapping: 'standard', axes: [0, 0, 0, 0], buttons: Array.from({ length: 17 }, () => ({ pressed: false, value: 0 })), shaken: [], vibrationActuator: { playEffect: (kind, o) => { window.pad.shaken.push(o); return Promise.resolve('complete'); } } }; navigator.getGamepads = () => [window.pad]; window.push = (i, down) => { window.pad.buttons[i] = { pressed: down, value: down ? 1 : 0 }; };`;
/** Signs somebody up on the page itself and walks them into a room. The view is the floor plan unless asked, since test computers have no graphics card. */
export async function person(name, room = 'court', { view = 'plan', before = '', width = 1280, height = 800, three = false } = {}) {
  const page = await (three ? await (deep ??= openBrowser()) : browser).page(`http://127.0.0.1:${port}/?test`, { before, width, height, from: `10.0.2.${++people}` });
  await page.until('!!window.soul && !!document.querySelector("form input")'); await page.fill('form input', name); await page.fill('form input[type=password]', 'correct horse'); await page.run('document.querySelector("form").requestSubmit()');
  await page.until('soul.app.state.stage === "in" && !!soul.app.state.me && !!soul.app.sport.page'); await page.run(v => { soul.app.ui.insists = true; soul.app.setView(v); }, view); await page.until('!!soul.app.world?.room');
  if (room) { await page.run(kind => { soul.app.enter(soul.app.state.places.find(p => p.kind === kind).id); }, room); await page.until(kind => soul.app.world?.room?.kind === kind && soul.app.sport.here === kind, 15000, room); }
  page.name = name; page.id = await page.run('soul.app.state.me.id'); return page;
}
/** Presses real keys to walk to a place on the floor, by the plan's directions, then lets go. */
export async function walkTo(page, x, z, near = 0.6, ms = 8000) {
  const down = new Set(), keys = async want => { for (const k of ['w', 'a', 's', 'd']) if (want.has(k) !== down.has(k)) { await page.key(k, want.has(k)); if (want.has(k)) down.add(k); else down.delete(k); } }, end = Date.now() + ms;
  try { for (;;) { const p = await page.run('(() => { const m = soul.app.sport.game?.mine; return m && [m[1], m[3]]; })()'); if (!p) return false; const dx = x - p[0], dz = z - p[1]; if (Math.hypot(dx, dz) < near) return true; if (Date.now() > end) { console.log('walking stopped short', JSON.stringify({ at: p, to: [x, z], down: [...down], page: await page.run('({ want: soul.app.sport.game && soul.app.sport.want(), doing: soul.app.sport.game?.mine?.[6], active: soul.app.sport.active, ready: soul.app.sport.input.ready(), focus: document.activeElement?.tagName, held: [...soul.app.sport.input.held.keys()] })') })); return false; } await keys(new Set([Math.abs(dx) > 0.25 && (dx > 0 ? 'd' : 'a'), Math.abs(dz) > 0.25 && (dz > 0 ? 's' : 'w')].filter(Boolean))); await rest(25); } } finally { await keys(new Set()); }
}
export { assert, rest, PATIENCE };
