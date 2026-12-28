// Every thing in every room: somebody can walk up to it, it says what it does, and doing it really does something.
import test from 'node:test';
import assert from 'node:assert/strict';
import { launch } from './browser.mjs';
import { ITEMS, REWARDS } from '../server/layout.mjs';
import { soul, port } from './sports.help.mjs';

/** Things that are there to be looked at or sat on, and nothing else. Whatever isn't here has to do something. */
const FURNITURE = ['couch', 'armchair', 'stool', 'table', 'rug', 'plant', 'panel', 'diffuser', 'booth', 'poster'], SEATS = ['couch', 'armchair', 'stool'];

test('every thing in every room', { timeout: 560000 }, async t => {
  const browser = await launch(); t.after(() => browser.close()); const page = await browser.page(`http://127.0.0.1:${port}?test`, { width: 1360, height: 860 }); await page.until('the page', () => window.soul?.core.state?.stage && soul.core.state.stage !== 'start');
  const me = await page.run(async () => {
    const { core, app } = soul; app.tooSlow = () => ''; const r = await core.do('signup', { name: 'tone', password: 'password1', role: 'Producer' }); await app.enter(r.home); const c = new AudioContext(), o = c.createOscillator(), to = c.createMediaStreamDestination(); o.connect(to); o.start(); navigator.mediaDevices.getUserMedia = async () => to.stream; await core.do('mic', { on: true });
    const frame = () => new Promise(d => requestAnimationFrame(() => requestAnimationFrame(d))), wait = ms => new Promise(d => setTimeout(d, ms)); window.wait = wait;
    /** What can be seen of what's going on, in one line. */
    const now = () => { const { ui, state, props } = app; return JSON.stringify([ui.page, ui.tab, ui.right, ui.games, app.room?.studio.id, state.props, state.record.on, app.room?.people.find(p => p.id === state.me.id)?.hold, app.world?.performing?.thing.key ?? !!app.world?.performing, props.open?.key, app.prem.open_, app.club.open_, !!ui.playing, !!ui.dj, !!ui.pin, !!ui.jam, app.sport.pick, app.sport.busy, document.querySelectorAll('.remote').length, document.querySelector('.p-prop')?.textContent, !!state.games?.table]); };
    /** Walks to where it can be reached: a free spot on the floor, next to it. */
    window.reach = async q => { const w = app.world, { size } = w.room, [x0, z0, x1, z1] = q.box ?? [q.x, q.z, q.x, q.z], spots = []; for (const far of [0.35, 0.5, 0.2, 0.65, 0.8, 0, 1.2, 1.6]) for (const [x, z] of [[(x0 + x1) / 2, z1 + far], [(x0 + x1) / 2, z0 - far], [x1 + far, (z0 + z1) / 2], [x0 - far, (z0 + z1) / 2], [x1 + far, z1], [x0 - far, z1], [x1 + far, z0], [x0 - far, z0], [x0, z1 + far], [x1, z1 + far], [x0, z0 - far], [x1, z0 - far]]) if (Math.abs(x) < size.w - 0.25 && Math.abs(z) < size.d - 0.25 && !w.blocked(x, z)) spots.push([x, z]); for (const [x, z] of spots) { Object.assign(w.at, { x, z }); for (let i = 0; i < 12; ++i) { await frame(); if (app.ui.near === q) return true; if (app.ui.near && i > 4) break; } /* the room looks around twenty times a second, or fewer on a busy computer */ } return spots.length ? `something else is always closer (${app.ui.near?.thing ?? app.ui.near?.words}, at ${[w.at.x, w.at.z].map(v => v.toFixed(1))}, ${spots.length} spots, box ${q.box?.map(v => v.toFixed(1))})` : 'no way to it'; };
    /** Uses it, and says what's wrong with that, if anything. */
    window.use = async q => { const got = await window.reach(q); if (got !== true) return got; await frame(); const label = document.querySelector('.near')?.textContent; if (!label?.trim()) return q.thing === 'poster' ? '' : 'it says nothing'; if (/undefined|null|NaN/.test(label)) return `it says ${label}`; const was = now(); app.through(app.ui.near); for (let i = 0; i < 60 && now() === was; ++i) await wait(50); return now() === was ? `“${label}” does nothing` : ''; };
    window.back = async () => { app.through(null); app.props.close(); app.prem.list?.(false); app.club.close(); app.jam.shelf(false); app.pin.close(); if (app.ui.games) { app.ui.games = false; app.ui.game = null; } app.sport.pick = null; if (app.state.record.on) await core.do('record', { on: false }); if (app.room?.people.find(p => p.id === core.state.me.id)?.hold) await core.do('prop', { do: 'hold', what: null }); app.ui.right = false; app.ui.tab = 'people'; if (app.ui.page !== 'world') app.go('world'); app.change(); await wait(150); };
    return { home: r.home, id: core.state.me.id };
  });

  await t.test('everything a studio can have', async () => {
    for (const r of REWARDS) soul.store.run('INSERT OR IGNORE INTO music_rewards (user, reward, at) VALUES (?, ?, 1)', me.id, r.id); const { layout } = JSON.parse(JSON.stringify(await page.until('the studio', () => soul.app.room?.studio))), wrong = [];
    await page.run(() => window.back()); for (const item of [...ITEMS.map(k => ({ k })), ...REWARDS.map(r => ({ k: r.k, f: r.f }))]) {
      const wall = ['neon', 'panel', 'diffuser', 'tv', 'poster', 'record', 'halo'].includes(item.k), name = [item.f, item.k].filter(Boolean).join(' '); await page.run(l => soul.core.do('changeStudio', { id: soul.app.room.studio.id, layout: l }), { ...layout, size: 'medium', items: [{ ...item, x: wall ? 1 : 0, z: wall ? 4.4 : 0, r: wall ? Math.PI : 0 }] }); await page.until(name, ([k, f]) => soul.app.world.room.items.length === 1 && soul.app.world.room.items[0].item.k === k && (soul.app.world.room.items[0].item.f ?? null) === f, [item.k, item.f ?? null]);
      if (FURNITURE.includes(item.k)) { if (SEATS.includes(item.k) && !await page.run(() => soul.app.world.room.seats.length > 0)) wrong.push(`${name}: nowhere to sit`); continue; }
      const said = await page.run(async () => { const q = soul.app.world.room.things[0]; return q ? await window.use(q) : 'it does nothing'; }); if (said) wrong.push(`${name}: ${said}`); await page.run(() => window.back());
    }
    assert.deepEqual(wrong, []);
  });
  for (const kind of ['studio', 'club', 'beats', 'lounge', 'arcade', 'casino', 'lanes', 'karts', 'gym', 'court', 'alley', 'dojo']) await t.test(`the ${kind}`, async () => {
    if (kind === 'studio') { const made = await page.run(async () => { const r = await soul.core.api.post('/studios', { name: 'Second', style: 'engineer' }); await soul.app.enter(r.id); return r.id; }); await page.until('the second studio', id => soul.app.room?.studio.id === id && soul.app.world.room.items.length > 10, made); } else await page.run(k => soul.app.enter(soul.app.state.places.find(p => p.kind === k).id), kind); await page.until('the room', k => soul.app.world?.room?.kind === k, kind); await page.run(() => window.back());
    const count = await page.run(() => [soul.app.world.room.things.length, soul.app.world.room.doors.length]), wrong = [];
    for (let i = 0; i < count[0]; ++i) { const [name, said] = await page.run(async n => { const q = soul.app.world.room.things[n]; return [`${q.thing} ${q.key ?? ''}`, await window.use(q)]; }, i); if (said) wrong.push(`${name}: ${said}`); await page.run(() => window.back()); }
    // Doors lead somewhere, games open and machines start; whoever goes through a door comes back for the next one.
    for (let i = 0; i < count[1]; ++i) { const [name, said] = await page.run(async n => { const q = soul.app.world.room.doors[n]; return [q.words, await window.use(q)]; }, i); if (said) wrong.push(`${name}: ${said}`); await page.run(() => window.back()); if (await page.run(k => soul.app.world?.room?.kind !== k || soul.app.room?.studio.kind !== k, kind)) { if (kind === 'studio') break; await page.run(k => soul.app.enter(soul.app.state.places.find(p => p.kind === k).id), kind); await page.until('back again', k => soul.app.world?.room?.kind === k && soul.app.room?.studio.kind === k, kind); await page.run(() => window.back()); } }
    assert.deepEqual(wrong, []); assert.ok(count[0] + count[1] > 0);
  });
  assert.deepEqual(page.problems, []);
});
