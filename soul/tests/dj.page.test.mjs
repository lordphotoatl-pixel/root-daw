// The DJ booth in the Soul Club: walking up, bringing tracks, playing, cueing, scratching, mixing, and what everybody else hears.
import test from 'node:test';
import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { fileURLToPath } from 'node:url';
import { createSoul } from '../server/app.mjs';
import { launch } from './browser.mjs';
import { beat, wav } from './beats.mjs';

const dist = path.join(path.dirname(fileURLToPath(import.meta.url)), '..', 'dist'), PICTURES = process.env.SOUL_PICTURES, wait = ms => new Promise(done => setTimeout(done, ms));

test('the DJ booth', { timeout: 400000 }, async t => {
  const folder = mkdtempSync(path.join(tmpdir(), 'soul-dj-')), soul = await createSoul({ folder, client: dist }), server = `http://127.0.0.1:${await soul.listen(0, '127.0.0.1')}`, browser = await launch();
  const page = await browser.page(`${server}?test`, { width: 1360, height: 860, scale: PICTURES ? 2 : 1 }), other = await browser.page(`${server}?test`, { width: 1100, height: 760 });
  t.after(async () => { await browser.close(); await soul.close(); rmSync(folder, { recursive: true, force: true }); });
  const join = async (p, name) => { await p.until('the page', () => window.soul?.core.state?.stage && soul.core.state.stage !== 'start'); await p.run(async (url, who) => { const { core } = soul; await core.do('server', { url }); await core.do('signup', { name: who, password: 'password1', role: 'DJ' }); await core.do('settings', { quality: 'low' }); soul.app.ui.insists = true; soul.app.enter('club'); }, server, name); await p.until('the club', () => soul.app.world?.room?.kind === 'club'); };
  await join(page, 'tone'); await join(other, 'guest'); for (const p of [page, other]) await p.run(() => soul.core.mixer.wake());
  const press = async (code, ms = 40) => { await page.run(c => dispatchEvent(new KeyboardEvent('keydown', { code: c, bubbles: true })), code); await wait(ms); await page.run(c => dispatchEvent(new KeyboardEvent('keyup', { code: c, bubbles: true })), code); };
  const send = (name, bytes) => page.run(async (file, b64) => { const raw = Uint8Array.from(atob(b64), c => c.charCodeAt(0)); await soul.app.dj.add([new File([raw], file)]); }, name, Buffer.from(bytes).toString('base64'));
  const deck = n => page.run(i => { const d = soul.core.state.booth.decks[i], l = soul.core.booth.look()[i]; return { ...d, now: l[0], hand: l[1], loud: l[2] }; }, n), picture = async name => { if (PICTURES) { await wait(700); await page.picture(`${PICTURES}/dj-${name}.png`); } };

  await t.test('only at the turntables', async () => {
    assert.equal(await page.run(() => !!document.querySelector('.p-deck')), false); await page.run(() => Object.assign(soul.app.world.at, { x: 0, z: -5.1 })); await page.until('the turntables close by', () => soul.app.ui.near?.thing === 'turntable'); await page.until('what it says', () => /decks/.test(document.querySelector('.near')?.textContent));
    await page.run(() => soul.app.through(soul.app.ui.near)); await page.until('the panels', () => document.querySelectorAll('.p-deck').length === 2 && !!document.querySelector('.p-mixer') && soul.core.booth.mine); assert.equal(await page.run(() => soul.app.world.pose), 15); assert.ok(await page.run(() => !!document.querySelector('.p-crate')), 'the crate opens when nothing’s on');
    await other.until('who is on', () => soul.core.state.booth.dj?.name === 'tone'); await other.until('seen there', () => soul.app.room.people.some(p => p.pose === 15));
  });
  await t.test('own tracks, played for everybody', async () => {
    await send('Corner Store.wav', wav(beat(92, 40, 0.3))); await send('Brick by Brick.wav', wav(beat(94, 30, 0.1, 65))); await page.until('both on the decks', () => soul.core.state.booth.decks.every(d => d.track?.bpm && d.track.seconds) && soul.core.state.booth.shapes.every(Boolean), undefined, 20000);
    const a = await deck(0), b = await deck(1); assert.deepEqual([a.track.name, b.track.name], ['Corner Store', 'Brick by Brick']); assert.ok(Math.abs(a.track.bpm - 92) < 0.1 && Math.abs(b.track.bpm - 94) < 0.1, `${a.track.bpm} ${b.track.bpm}`); assert.ok(Math.abs(a.track.seconds - 40) < 0.1);
    await page.until('the crate', () => !!document.querySelector('.p-crate')); await press('Escape'); await page.until('Escape shuts the crate', () => !document.querySelector('.p-crate')); assert.ok(await page.run(() => soul.app.dj.on), 'and only the crate'); await press('KeyQ'); await wait(1500); const on = await deck(0); assert.ok(on.playing && on.now > 1 && on.now < 2.6 && on.loud > 0.01, JSON.stringify(on));
    await other.until('its sound there', () => soul.core.booth.look()[0][2] > 0.01 && soul.app.world.music > 0.005, undefined, 20000); const gap = await other.run(() => { const d = soul.core.state.booth.decks[0]; return (Date.now() + soul.core.offset - d.at) / 1000 + d.pos - soul.core.booth.look()[0][0]; }); assert.ok(gap > 0.1 && gap < 0.5, `a quarter of a second behind: ${gap}`);
    assert.ok(await other.run(() => /tone is on the decks: Corner Store/.test(document.querySelector('.spinning')?.textContent)), 'it says whose music it is'); assert.equal(typeof await other.run(() => soul.app.beatNow()), 'number', 'people have a beat to move to'); await picture('playing');
  });
  await t.test('scratching with two keys', async () => {
    await page.run(() => { window.places = [[], []]; soul.core.on('decks', l => l.forEach((d, i) => window.places[i].push(d[0]))); }); await other.run(() => { window.places = []; soul.core.on('decks', l => window.places.push(l[0][0])); });
    const before = (await deck(0)).now, t0 = Date.now(); for (let i = 0; i < 4; ++i) { await press('KeyS', 90); await wait(70); } await wait(400); const after = await deck(0), ran = (Date.now() - t0) / 1000; assert.ok(!after.hand && Math.abs(after.now - before - ran) < 0.25, `back in time: ${after.now - before} after ${ran}`);
    const back = l => { let n = 0; for (let i = 1; i < l.length; ++i) if (l[i] < l[i - 1] - 0.01) ++n; return n; }; assert.ok(back(await page.run(() => window.places[0])) >= 3, 'the record goes backwards too'); assert.ok(back(await other.run(() => window.places)) >= 2, 'and for the others');
    const still = await deck(1); await page.run(() => { window.places[1].length = 0; }); await page.run(() => dispatchEvent(new KeyboardEvent('keydown', { code: 'KeyK' }))); await wait(900); await picture('scratching'); assert.ok((await deck(1)).hand); await page.run(() => dispatchEvent(new KeyboardEvent('keyup', { code: 'KeyK' }))); await wait(500); assert.ok(back(await page.run(() => window.places[1])) >= 3, 'held, it goes on by itself'); const rest = await deck(1); assert.ok(!rest.hand && Math.abs(rest.now - still.now) < 0.03 && !rest.playing, 'a stopped record goes back to where it was');
  });
  await t.test('cue, seek, match and the mixer', async () => {
    const wave = await page.run(() => { const b = document.querySelector('.p-deck[data-deck="1"] .wave').getBoundingClientRect(); return [b.x + b.width / 2, b.y + b.height / 2]; }), mouse = (type, x, y, buttons) => page.say('Input.dispatchMouseEvent', { type, x, y, button: 'left', buttons, clickCount: 1 });
    await mouse('mousePressed', ...wave, 1); await mouse('mouseReleased', ...wave, 0); await page.until('half way', () => Math.abs(soul.core.state.booth.decks[1].pos - 15) < 0.3); await press('KeyL'); assert.ok(Math.abs((await deck(1)).cue - 15) < 0.3, 'the cue is set where it stopped');
    await page.run(() => dispatchEvent(new KeyboardEvent('keydown', { code: 'KeyL' }))); await wait(500); assert.ok((await deck(1)).playing); await page.run(() => dispatchEvent(new KeyboardEvent('keyup', { code: 'KeyL' }))); await wait(100); const cued = await deck(1); assert.ok(!cued.playing && Math.abs(cued.pos - cued.cue) < 0.001, 'plays while it’s held');
    await press('KeyP'); await wait(200); await press('KeyO'); await wait(300); const both = await page.run(() => { const { decks } = soul.core.state.booth, now = Date.now() + soul.core.offset; return decks.map(d => [d.track.bpm * d.rate, ((d.pos + (now - d.at) / 1000 * d.rate - d.track.first) * d.track.bpm / 60) % 1]); }); assert.ok(Math.abs(both[0][0] - both[1][0]) < 0.05, JSON.stringify(both)); const off = Math.abs(both[0][1] - both[1][1]); assert.ok(Math.min(off, 1 - off) < 0.03, `beat on beat: ${JSON.stringify(both)}`);
    // Dragging the record by hand with the mouse.
    await mouse('mousePressed', ...wave, 1); for (let i = 1; i < 12; ++i) { await mouse('mouseMoved', wave[0] + Math.sin(i) * 40, wave[1], 1); await wait(20); } assert.ok((await deck(1)).hand); await mouse('mouseReleased', ...wave, 0); await wait(80); assert.ok(!(await deck(1)).hand);
    for (let i = 0; i < 9; ++i) await press('ArrowRight', 5); await other.until('the crossfader there', () => soul.core.state.booth.mix.cross === 1); await wait(400); assert.ok((await deck(0)).loud < 0.001, 'A is gone'); assert.ok((await deck(1)).loud > 0.005); await page.run(() => soul.app.dj.cross(0));
    await page.run(() => { const k = document.querySelector('.knob[aria-label="Low, deck A"]'); k.dispatchEvent(new WheelEvent('wheel', { deltaY: 100, bubbles: true, cancelable: true })); }); await other.until('the knob there', () => Math.abs(soul.core.state.booth.mix.eq[0][0] + 0.1) < 0.001);
  });
  await t.test('with a controller', async () => {
    await page.run(() => { window.pad = { id: 'Xbox Wireless Controller (STANDARD GAMEPAD Vendor: 045e Product: 0b13)', index: 0, connected: true, mapping: 'standard', axes: [0, 0, 0, 0], buttons: Array.from({ length: 17 }, () => ({ pressed: false, value: 0 })) }; navigator.getGamepads = () => [window.pad]; dispatchEvent(Object.assign(new Event('gamepadconnected'), { gamepad: window.pad })); window.push = (i, on) => { window.pad.buttons[i] = { pressed: on, value: on ? 1 : 0 }; }; }); await page.until('the controller', () => soul.app.pads.on);
    const was = (await deck(0)).playing; await page.run(() => window.push(2, true)); await page.until('play or pause', p => soul.core.state.booth.decks[0].playing === !p, was); await page.run(() => window.push(2, false)); await wait(80); await page.run(() => window.push(5, true)); await page.until('a hand on B', () => soul.core.booth.look()[1][1]); await page.run(() => window.push(5, false)); await page.until('off again', () => !soul.core.booth.look()[1][1]);
    await page.run(() => { window.pad.axes = [0.8, 0, 0, 0]; }); await page.until('a hand on A', () => soul.core.booth.look()[0][1]); await page.run(() => { window.pad.axes = [0, 0, 0, 0]; }); await page.until('off A', () => !soul.core.booth.look()[0][1]); await page.run(() => { window.pad.buttons[6] = { pressed: true, value: 1 }; }); await page.until('all the way to A', () => soul.core.state.booth.mix.cross === -1); await page.run(() => { window.pad.buttons[6] = { pressed: false, value: 0 }; });
  });
  await t.test('asking for a turn, handing over, and the music going on', async () => {
    await page.run(() => { soul.app.dj.cross(0); if (!soul.core.state.booth.decks[0].playing) return soul.app.dj.do('play', 0); return undefined; }); await other.run(() => Object.assign(soul.app.world.at, { x: 0.4, z: -5.1 })); await other.until('the turntables there', () => soul.app.ui.near?.thing === 'turntable'); await other.run(() => soul.app.through(soul.app.ui.near)); assert.equal(await other.run(() => soul.app.dj.on), false); await other.click('Ask for a turn', '#toasts');
    await page.until('the question', () => /would like a turn/.test(document.querySelector('#toasts')?.textContent)); await page.click('Hand over', '#toasts'); await other.until('the other one is on', () => soul.core.booth.mine && soul.app.dj.on && !!document.querySelector('.p-mixer')); await page.until('and this one isn’t', () => !soul.app.dj.on && !document.querySelector('.p-deck')); assert.ok(await other.run(() => soul.core.state.booth.decks[0].playing), 'the record keeps turning');
    await other.run(() => dispatchEvent(new KeyboardEvent('keydown', { code: 'Escape' }))); await page.until('nobody’s on', () => !soul.core.state.booth.dj); assert.ok(await page.run(() => soul.core.state.booth.decks[0].playing)); assert.equal(await other.run(() => soul.app.world.pose), 0); assert.deepEqual(page.problems.concat(other.problems), []);
  });
});
