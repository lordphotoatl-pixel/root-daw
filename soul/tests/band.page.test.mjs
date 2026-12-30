// The instruments in a studio: walking up, playing with keys, mouse, controller and MIDI, being heard by somebody else, and recording into Files.
import test from 'node:test';
import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { fileURLToPath } from 'node:url';
import { createSoul } from '../server/app.mjs';
import { launch } from './browser.mjs';

const dist = path.join(path.dirname(fileURLToPath(import.meta.url)), '..', 'dist'), PICTURES = process.env.SOUL_PICTURES, wait = ms => new Promise(done => setTimeout(done, ms));

test('playing the instruments in a studio', { timeout: 400000 }, async t => {
  const folder = mkdtempSync(path.join(tmpdir(), 'soul-band-')), soul = await createSoul({ folder, client: dist }), server = `http://127.0.0.1:${await soul.listen(0, '127.0.0.1')}`, browser = await launch();
  const page = await browser.page(`${server}?test`, { width: 1360, height: 860 }), other = await browser.page(`${server}?test`, { width: 900, height: 700 });
  t.after(async () => { await browser.close(); await soul.close(); rmSync(folder, { recursive: true, force: true }); });
  const join = async (p, name) => { await p.until('the page', () => window.soul?.core.state?.stage && soul.core.state.stage !== 'start'); return p.run(async (url, who) => { const { core } = soul; await core.do('server', { url }); const r = await core.do('signup', { name: who, password: 'password1', role: 'Producer' }); soul.app.ui.insists = true; return r.home; }, server, name); };
  const home = await join(page, 'tone'); await join(other, 'guest');
  await page.run(id => soul.app.enter(id), home); await page.until('the room', () => !!soul.app.world?.room && !!soul.app.room);
  // Everything that can be played, in one room.
  await page.run(async id => { const l = structuredClone(soul.app.room.studio.layout), { w = 5, d = 4 } = soul.app.world.room.size; l.items = l.items.filter(i => !['piano', 'synth', 'guitar', 'bass', 'drums', 'amp', 'plant', 'turntable'].includes(i.k)); l.items.push({ k: 'piano', x: -w + 1.2, z: -d + 1.4, r: 0 }, { k: 'synth', x: w - 1, z: -0.2, r: -Math.PI / 2 }, { k: 'guitar', x: -w + 0.5, z: 1, r: Math.PI / 2 }, { k: 'bass', x: -w + 0.5, z: 2, r: Math.PI / 2 }, { k: 'drums', x: w - 1.3, z: d - 1.3, r: Math.PI }); await soul.core.do('changeStudio', { id, layout: l }); }, home);
  await page.until('the instruments', () => soul.app.world.room.things.filter(t => !t.use).length === 5);
  await page.run(async () => { await soul.core.do('settings', { quality: 'low' }); window.played = []; soul.core.on('played', m => window.played.push(...m.e)); });
  const open = async thing => { await page.run(k => { const { app } = soul, w = app.world, q = w.room.things.find(t => t.thing === k), [x0, z0, x1, z1] = q.box; Object.assign(w.at, { x: q.item.x + Math.sin(q.item.r) * ((k === 'piano' ? 1.4 : 0.7)), z: q.item.z + Math.cos(q.item.r) * (k === 'piano' ? 1.4 : 0.7) }); void [x0, z0, x1, z1]; }, thing); await page.until(`${thing} close by`, k => soul.app.ui.near?.thing === k, thing); await page.run(() => soul.app.through(soul.app.ui.near)); await page.until(`${thing} in hand`, k => soul.core.state.band?.kind === k && !!document.querySelector(`.p-band.is-${k}`), thing); await page.run(() => { window.played.length = 0; }); };
  const press = async (code, ms = 40) => { await page.run(c => dispatchEvent(new KeyboardEvent('keydown', { code: c, bubbles: true })), code).catch(e => { throw new Error(`${code}: ${e.message}`); }); await wait(ms); await page.run(c => dispatchEvent(new KeyboardEvent('keyup', { code: c, bubbles: true })), code); };
  const notes = () => page.run(() => { const n = window.played.filter(([, v]) => v); window.played.length = 0; return n; }), picture = async name => { if (PICTURES) { await wait(900); await page.picture(`${PICTURES}/band-${name}.png`); } };

  await t.test('piano', async () => {
    await open('piano'); await press('KeyA'); await press('KeyW'); assert.deepEqual((await notes()).map(n => n[0]), [60, 61]); await press('KeyX'); await press('KeyA'); assert.deepEqual((await notes()).map(n => n[0]), [72]); await press('KeyZ');
    await page.click('Chords', '.p-band'); await press('KeyA'); assert.deepEqual((await notes()).map(n => n[0]), [60, 64, 67], 'C in A minor is C major'); await press('KeyD'); assert.deepEqual((await notes()).map(n => n[0]), [64, 67, 71], 'E minor'); await page.click('Notes', '.p-band');
    // Sliding along the keys with the mouse, and nothing left ringing.
    const at = await page.run(() => ['60', '62', '64'].map(n => { const b = document.querySelector(`.p-band [data-note="${n}"]`).getBoundingClientRect(); return [b.x + b.width / 2, b.y + b.height * 0.85]; }));
    const mouse = (type, [x, y], buttons) => page.say('Input.dispatchMouseEvent', { type, x, y, button: 'left', buttons, clickCount: 1 }); await mouse('mousePressed', at[0], 1); await mouse('mouseMoved', at[1], 1); await mouse('mouseMoved', at[2], 1); await mouse('mouseReleased', at[2], 0);
    assert.deepEqual((await notes()).map(n => n[0]), [60, 62, 64]); assert.equal(await page.run(() => soul.app.band.held.size), 0);
    await page.run(() => { for (const c of ['KeyA', 'KeyD', 'KeyG']) dispatchEvent(new KeyboardEvent('keydown', { code: c })); }); await picture('piano'); assert.equal(await page.run(() => document.querySelectorAll('.p-band .lit').length), 3); await page.run(() => dispatchEvent(new Event('blur'))); assert.equal(await page.run(() => document.querySelectorAll('.p-band .lit').length), 0);
    assert.equal(await page.run(() => soul.app.world.pose), 12); const was = await page.run(() => ({ ...soul.app.world.at })); await press('KeyD', 300); const is = await page.run(() => ({ ...soul.app.world.at })); assert.deepEqual([is.x, is.z], [was.x, was.z], 'letters play and don’t walk'); await press('Escape'); await page.until('the piano left', () => !document.querySelector('.p-band') && !soul.core.state.band && soul.app.world.pose === 0);
  });
  await t.test('synth and guitar', async () => {
    await open('synth'); await page.click('Pad', '.p-band'); await page.until('the pad', () => soul.core.state.band.sound === 'pad'); await page.run(() => { for (const c of ['KeyA', 'KeyD', 'KeyG']) dispatchEvent(new KeyboardEvent('keydown', { code: c })); }); await picture('synth'); await press('Escape');
    await open('guitar'); await press('Digit1'); await press('KeyJ'); assert.deepEqual((await notes()).map(n => n[0]), [45, 52, 57, 60, 64], 'A minor'); await press('Digit7'); await press('KeyK'); assert.deepEqual((await notes()).map(n => n[0]), [64, 59, 56, 52], 'E going up'); await press('KeyA'); assert.deepEqual((await notes()).map(n => [n[0], n[2]]), [[40, 0]]);
    await page.run(() => soul.app.band.strum(false)); await picture('guitar'); await page.click('Notes', '.p-band'); await notes(); await press('Digit1'); await press('KeyZ'); await press('ArrowRight'); await press('KeyQ'); assert.deepEqual((await notes()).map(n => n[0]), [64, 50, 60]); await picture('guitar-notes'); await press('Escape');
    await open('bass'); await press('KeyZ'); await press('KeyD'); assert.deepEqual((await notes()).map(n => n[0]), [28, 35]); await picture('bass'); await press('Escape');
  });
  await t.test('drums with keys, a controller and MIDI, recorded into Files', async () => {
    await open('drums'); await press('KeyB'); await press('KeyS'); await press('KeyJ'); assert.deepEqual((await notes()).map(n => n[0]), [36, 38, 42]);
    await page.run(() => { window.pad = { id: 'Xbox Wireless Controller (STANDARD GAMEPAD Vendor: 045e Product: 0b13)', connected: true, mapping: 'standard', axes: [0, 0, 0, 0], buttons: Array.from({ length: 17 }, () => ({ pressed: false, value: 0 })) }; navigator.getGamepads = () => [window.pad]; });
    const button = async i => { const had = await page.run(() => window.played.length); await page.run(n => { window.pad.buttons[n] = { pressed: true, value: 1 }; }, i); await page.until('a hit', n => window.played.length > n, had); await page.run(n => { window.pad.buttons[n] = { pressed: false, value: 0 }; }, i); await wait(120); };
    await page.until('the controller', () => soul.app.band.padId); await button(0); await button(2); assert.deepEqual((await notes()).map(n => n[0]), [36, 38]);
    // Another button for the clap.
    await page.click('Controller', '.p-band'); await picture('drums-controller'); await page.click('Clap', '.p-band'); await page.until('waiting', () => soul.app.band.learning === 39); await page.run(() => { window.played.length = 0; window.pad.buttons[8] = { pressed: true, value: 1 }; }); await page.until('learned', () => soul.app.band.learning === null); await page.run(() => { window.pad.buttons[8] = { pressed: false, value: 0 }; }); await wait(120); await button(8); assert.deepEqual((await notes()).map(n => n[0]), [39]); await page.click('Controller', '.p-band');
    await page.run(() => soul.core.emit('midi', { names: ['Test pads'], e: [[0x99, 38, 90], [0x89, 38, 0], [0x99, 50, 70]] })); assert.deepEqual((await notes()).map(n => n.slice(0, 2)), [[38, 90], [48, 70]]);
    await page.click('Record', '.p-band'); await page.until('recording', () => soul.core.state.band.recording); await wait(500); for (let i = 0; i < 4; ++i) { await press('KeyB'); await press('KeyJ', 120); await press('KeyS'); await press('KeyJ', 120); } await picture('drums'); await wait(1200); await page.click('Stop recording', '.p-band');
    await page.until('both files in Files', () => soul.core.state.desk?.files.filter(f => /tone drums/.test(f.name)).length === 2, undefined, 30000); const names = await page.run(() => soul.core.state.desk.files.map(f => f.name).sort()); assert.ok(names.some(n => n.endsWith('.wav')) && names.some(n => n.endsWith('.mid')), names.join());
    const loud = await page.run(async () => { const f = soul.core.state.desk.files.find(x => x.name.endsWith('.wav')), blob = await soul.core.api.file(`/studios/${soul.app.room.studio.id}/files/${f.id}`), b = await soul.core.mixer.context.decodeAudioData(await blob.arrayBuffer()); let peak = 0; for (const v of b.getChannelData(0)) peak = Math.max(peak, Math.abs(v)); return [peak, b.duration]; }); assert.ok(loud[0] > 0.05 && loud[0] <= 1 && loud[1] > 1.5, JSON.stringify(loud)); await press('Escape');
  });
  await t.test('somebody else hears it and sees it', async () => {
    const lounge = await page.run(() => soul.app.state.places.find(p => p.kind === 'lounge').id); for (const p of [page, other]) { await p.run(id => { soul.app.ui.insists = true; return soul.app.enter(id); }, lounge); await p.until('the lounge', id => soul.app.room?.studio.id === id && soul.app.world?.room?.things.length > 0, lounge); }
    await other.run(() => { window.played = []; soul.core.on('played', m => window.played.push(m)); return soul.core.mixer.wake(); }); await page.run(() => soul.app.through(soul.app.world.room.things.find(q => q.thing === 'piano'))); await page.until('the lounge’s piano', () => soul.core.state.band?.kind === 'piano');
    await other.until('the piano in the other window', () => soul.app.room.people.some(p => p.band?.kind === 'piano' && p.pose === 12)); await page.run(() => dispatchEvent(new KeyboardEvent('keydown', { code: 'KeyA' }))); await other.until('the note', () => window.played.some(m => m.e.some(([n, v]) => n === 60 && v)));
    await other.until('its sound', () => Object.entries(soul.app.levels ?? {}).some(([id, l]) => id !== soul.app.state.me.id && l.band > 0.003), undefined, 8000); await other.until('them drawn at the piano', () => soul.app.world.occupied(soul.app.world.room.things.find(q => q.thing === 'piano'))); await other.run(() => soul.app.through(soul.app.world.room.things.find(q => q.thing === 'piano'))); assert.equal(await other.run(() => soul.core.state.band), null, 'one at a time');
    await page.run(() => soul.core.do('leave')); await other.until('quiet again', () => !soul.app.room.people.some(p => p.band)); assert.equal(await page.run(() => soul.app.ui.playing ?? null), null);
  });
  assert.deepEqual([...page.problems, ...other.problems], []);
});
