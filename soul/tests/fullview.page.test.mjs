// The room over the whole Soul window and the whole screen, and everything but the room put away, by the buttons and keys people use.
import { test } from 'node:test';
import { assert, person, rest, skip } from './sports.page.mjs';

const PICTURES = process.env.SOUL_PICTURES;

test('full window, full screen and hiding the buttons: by mouse and by key, and always a way back', { skip, timeout: 240000 }, async () => {
  const a = await person('Full', 'alley', { width: 1440, height: 900, ...(PICTURES && { view: 'world', three: true }) });
  const shot = async name => { if (PICTURES) { await rest(1500); await a.picture(`${PICTURES}/full-${name}.png`); } };
  const press = words => a.run(w => { const b = [...document.querySelectorAll('button')].find(o => o.textContent.includes(w) && o.offsetParent); if (!b) throw new Error(`no button ${w}`); b.click(); return 1; }, words);
  const key = async k => { await a.key(k, true); await a.key(k, false); await rest(150); };
  // What's on the page now: how much of the window the room has, and which parts are there.
  const now = () => a.run(() => { const r = document.querySelector('.world canvas').getBoundingClientRect(), has = s => !!document.querySelector(s); return { room: Math.round(r.width * r.height / innerWidth / innerHeight * 100), side: has('.left'), bar: has('.viewbar'), dock: has('.dock'), board: /Got next/.test(document.querySelector('.world').textContent), screen: !!document.fullscreenElement, canvas: soul.app.ui.canvas }; });
  // Asking for the whole screen needs a real click, so the page's own request is noted instead, and answered as a browser does.
  await a.run(() => { let on = false; const say = v => { on = v; document.dispatchEvent(new Event('fullscreenchange')); return Promise.resolve(); }; Object.defineProperty(document, 'fullscreenElement', { configurable: true, get: () => on ? document.documentElement : null }); document.documentElement.requestFullscreen = () => say(true); document.exitFullscreen = () => say(false); window.leaveByBrowser = () => say(false); });
  const usual = await now(); assert.ok(usual.side && usual.bar && usual.dock && usual.board && usual.room < 60, JSON.stringify(usual));

  await press('Full view'); await rest(150); await shot('menu'); await press('Full window'); await rest(200); let on = await now();
  assert.deepEqual(on, { ...usual, room: 100, side: false, bar: false }); await shot('window');       // the same canvas, so nothing is loaded again
  await a.run('soul.app.details("chat")'); await rest(150); assert.ok(await a.run('document.querySelector(".right").offsetWidth > 200')); await a.run('soul.app.details("chat")'); await rest(150); assert.equal(await a.run('document.querySelector(".right").offsetWidth'), 0);
  await a.run('dispatchEvent(new PointerEvent("pointermove", { clientX: 500, clientY: 300 }))'); assert.ok(await a.run('document.body.classList.contains("stir")')); await a.until('getComputedStyle(document.querySelector(".fullbar")).opacity > 0.9', 9000); if (PICTURES) await a.run('dispatchEvent(new PointerEvent("pointermove", { clientX: 500, clientY: 300 }))'); await shot('window-strip');

  await key('h'); on = await now(); assert.ok(on.room === 100 && !on.dock && !on.board, JSON.stringify(on)); await a.until('!document.body.classList.contains("stir")', 9000); await a.until('getComputedStyle(document.querySelector(".fullbar")).opacity < 0.05', 9000); await rest(PICTURES ? 3000 : 0); await shot('hidden');
  await key('h'); on = await now(); assert.ok(on.dock && on.room === 100); await key('Escape'); assert.deepEqual(await now(), usual);
  // From the usual page H hides everything at once, and Esc gives it all back.
  await key('h'); on = await now(); assert.ok(on.room === 100 && !on.dock); await key('Escape'); assert.deepEqual(await now(), usual);
  // The whole screen, and back by its key, by Esc, and by the browser itself.
  await key('F11'); on = await now(); assert.ok(on.screen && on.room === 100 && on.dock, JSON.stringify(on)); await key('F11'); assert.deepEqual(await now(), usual);
  await press('Full view'); await rest(150); await press('Full screen'); await rest(150); assert.ok((await now()).screen); await key('Escape'); assert.deepEqual(await now(), usual);
  await key('F11'); await a.run('leaveByBrowser().then(() => 1)'); await rest(150); assert.deepEqual(await now(), usual);
  // Typing an f or an h into the chat is only typing; another page has all its buttons.
  await a.run('soul.app.details("chat")'); await rest(150); await a.run('document.querySelector(".right input, .right textarea").focus()'); await key('f'); await key('h'); assert.deepEqual(await now(), usual); await a.run('document.activeElement.blur()');
  await key('f'); assert.equal((await now()).room, 100); await a.run('soul.app.go("settings")'); await rest(200); assert.ok(await a.run('!!document.querySelector(".left") && !!document.querySelector(".head")'));
  assert.deepEqual(a.errors, []);
});
