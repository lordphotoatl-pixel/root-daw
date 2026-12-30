// Everything that opens when somebody walks up to something, in every room and at the window sizes people have: the instruments, the decks, the desks of the Beat Room,
// the lounge's premieres, the stage of the club, pinball and the small cards. Looks for what a person would call broken.
import { test } from 'node:test';
import { assert, PATIENCE, person, rest, skip } from './sports.page.mjs';
import { ITEMS } from '../server/layout.mjs';
import { look } from './look.mjs';

const PICTURES = process.env.SOUL_PICTURES, SIZES = [[1360, 860, 'full'], [940, 520, 'small'], [420, 800, 'phone']], ONLY = process.env.SOUL_SIZE;

for (const [width, height, size] of SIZES.filter(s => !ONLY || s[2] === ONLY)) test(`everything to walk up to, in a window of ${width} by ${height}`, { skip, timeout: 420000 * Math.min(PATIENCE, 2) }, async () => {
  const a = await person(`Walker ${size}`, null, { width, height }), b = await person(`Other ${size}`, null, { width: 900, height: 600 }), found = [], shown = new Set(); let n = 0, told = 0;
  const see = async (what, wait = 250) => {
    await rest(wait); await a.run('new Promise(done => requestAnimationFrame(() => requestAnimationFrame(done)))'); shown.add(what); for (const w of await a.run(look)) found.push(`${what}: ${w}`);
    for (; told < a.errors.length; ++told) found.push(`${what}: ${a.errors[told]}`); if (PICTURES) await a.picture(`${PICTURES}/${size}-walk-${String(++n).padStart(2, '0')}-${what.replace(/[^\w]+/g, '-')}.png`);
  };
  const enter = async (p, kind) => { await p.run(k => soul.app.enter(k === 'studio' ? soul.app.state.studios.find(s => s.role === 'owner').id : soul.app.state.places.find(s => s.kind === k).id), kind); await p.until(k => soul.app.world?.room?.kind === k && soul.app.room?.studio.kind === k, 15000, kind); };
  /** Stands at something and uses it, by the same way the E key goes. */
  const go = (p, thing, which = 0) => p.run(async (name, i) => {
    const { app } = soul, w = app.world, q = w.room.things.filter(t => t.thing === name)[i], { size } = w.room, [x0, z0, x1, z1] = q.box ?? [q.x, q.z, q.x, q.z], cx = (x0 + x1) / 2, cz = (z0 + z1) / 2;
    for (const far of [0.35, 0.5, 0.2, 0.65, 0.8, 0, 1.2, 1.6]) for (const [x, z] of [[cx, z1 + far], [cx, z0 - far], [x1 + far, cz], [x0 - far, cz], [x1 + far, z1], [x0 - far, z1], [x1 + far, z0], [x0 - far, z0], [x0, z1 + far], [x1, z1 + far], [x0, z0 - far], [x1, z0 - far]]) if (Math.abs(x) < size.w - 0.25 && Math.abs(z) < size.d - 0.25 && !w.blocked(x, z)) { Object.assign(w.at, { x, z }); await new Promise(d => requestAnimationFrame(() => requestAnimationFrame(d))); if (app.ui.near === q) { app.through(q); return; } }
    throw new Error(`no way to the ${name}, only to ${app.ui.near?.thing}`);
  }, thing, which);
  const up = p => p.run(async () => { const { app } = soul; app.through(null); app.props.close(); app.prem.list(false); app.club.close(); app.jam.shelf(false); app.ui.games = false; if (app.state.record.on) await app.core.do('record', { on: false }); if (app.room.people.find(q => q.id === app.state.me.id)?.hold) await app.core.do('prop', { do: 'hold', what: null }); app.ui.right = true; app.ui.panel = false; app.ui.tab = 'session'; if (app.ui.page !== 'world') app.go('world'); app.change(); await new Promise(d => setTimeout(d, 200)); });
  const song = p => p.run(() => { const rate = 8000, len = rate * 8, v = new DataView(new ArrayBuffer(44 + len * 2)), say = (at, s) => [...s].forEach((c, i) => v.setUint8(at + i, c.charCodeAt(0))); say(0, 'RIFF'); v.setUint32(4, 36 + len * 2, true); say(8, 'WAVEfmt '); v.setUint32(16, 16, true); v.setUint16(20, 1, true); v.setUint16(22, 1, true); v.setUint32(24, rate, true); v.setUint32(28, rate * 2, true); v.setUint16(32, 2, true); v.setUint16(34, 16, true); say(36, 'data'); v.setUint32(40, len * 2, true); for (let i = 0; i < len; ++i) v.setInt16(44 + i * 2, Math.sin(i / 4) * 9000 * (1 - i % 4000 / 4000), true); soul.app.pick = async () => [new File([v], 'A song with a really long name that somebody typed in a hurry last night.wav')]; });
  try {
  await song(a); await song(b);

  // The studio, with one of everything that opens something.
  await enter(a, 'studio'); await a.run('soul.app.world.first = false; soul.app.ui.panel = false; soul.app.change()');
  for (const k of ITEMS) {
    const wall = ['neon', 'panel', 'diffuser', 'tv', 'poster'].includes(k), count = await a.run(async item => { const { app, core } = soul; await core.do('changeStudio', { id: app.room.studio.id, layout: { ...JSON.parse(JSON.stringify(app.room.studio.layout)), size: 'medium', items: [item] } }); for (let i = 0; i < 100 && !(app.world.room.items.length === 1 && app.world.room.items[0].item.k === item.k); ++i) await new Promise(d => setTimeout(d, 30)); await new Promise(d => setTimeout(d, 250)); return app.world.room.things.length; }, { k, x: wall ? 1 : 0, z: wall ? 4.4 : 0, r: wall ? Math.PI : 0 });
    if (!count) continue; const thing = await a.run('soul.app.world.room.things[0].thing'); await go(a, thing); await see(`studio ${k}`);
    if (thing === 'turntable') { await a.click('From this computer', '.p-crate button'); await a.until('soul.app.state.crate?.tracks?.length > 0', 30000); await see('the crate with a track'); await a.run('soul.app.dj.load(0, soul.app.state.crate.tracks[0].id)'); await a.until('!!soul.app.dj.booth.decks[0].track', 15000); await see('a track on the deck', 900); await a.click('From my studios', '.p-crate button'); await see('the crate and the studio’s files', 600); await a.run('soul.app.dj.crate = false; soul.app.change()'); await see('the decks alone'); }
    if (['piano', 'synth', 'guitar', 'bass', 'drums'].includes(thing)) { await a.run('soul.app.band.tuning = true; soul.app.change()'); await see(`${thing}, its settings`); await a.run('soul.app.band.tuning = false; soul.app.change()'); for (const way of await a.run('[...document.querySelectorAll(".p-band .seg button")].map((b, i) => i)')) { await a.run(i => document.querySelectorAll('.p-band .seg button')[i]?.click(), way); await rest(60); } await see(`${thing}, played another way`); }
    await up(a);
  }

  // The Beat Room: alone at a desk, with every part, writing, keeping, and the shelf.
  await enter(a, 'beats'); await enter(b, 'beats'); await go(a, 'desk'); /* what the last window left on the desks */ await a.until('!!soul.app.state.jam', 8000); await a.run('soul.app.jam.say("fresh")'); await a.until('!soul.app.state.jam.parts.length', 8000); await see('a desk'); await go(b, 'desk', 1); await b.until('!!soul.app.state.jam', 8000);
  for (const k of ['drums', 'bass', 'piano', 'synth', 'guitar']) { await a.run(kind => soul.app.jam.add(kind), k); await a.until(kind => soul.app.jam.one?.kind === kind, 8000, k); await see(`a jam, ${k}`); }
  await b.run('soul.app.jam.add("drums")'); await a.until('soul.app.state.jam.parts.some(p => p.by.id !== soul.app.state.me.id)', 8000); await a.run('soul.app.jam.choose(soul.app.state.jam.parts.find(p => p.by.id !== soul.app.state.me.id).id)'); await see('a jam, somebody else’s part');
  await a.run('(() => { const { jam } = soul.app; jam.choose(soul.app.state.jam.parts[0].id); jam.say("edit", { part: jam.part, bars: 4 }); jam.put([[0, 0, 1, 100], [4, 1, 1, 100]], []); jam.play(); })()'); await a.until('soul.app.state.jam.playing && soul.app.state.jam.parts[0].notes.length === 2', 8000); await see('a jam, playing', 600); await a.run('soul.app.jam.writing(true)'); await see('a jam, writing'); await a.run('soul.app.jam.writing(false)');
  await a.click('Keep it', '.p-jam button'); await see('keeping a beat'); await a.fill('.p-keep textarea', 'It still needs a bass line, and somebody who can sing the hook a bit higher than I can.'); await a.click('Leave it on the shelf', '.p-keep button'); await a.until('!document.querySelector(".p-keep")', 8000); await a.click('Beats', '.p-jam button'); await a.until('soul.app.state.beats?.shelf.length > 0', 8000); await see('the beats, from the desk'); await up(a); await go(a, 'shelf'); await see('the shelf of beats'); await up(a); await up(b);

  // The lounge: the shelf, the form, a premiere while it runs, and hearing it again.
  await enter(a, 'lounge'); await go(a, 'shelf'); await see('premieres'); await a.run('soul.app.prem.start()'); await see('a new premiere'); await a.click('From this computer', '.remote button'); await see('a new premiere, with its track'); await a.run('document.querySelector(".remote form").requestSubmit()'); await a.until('!!soul.app.prem.next', 30000); await see('a premiere on', 600); await a.until('!soul.app.prem.next', 40000); await a.run('soul.app.prem.list(false)'); await go(a, 'shelf'); await a.run('soul.app.prem.list(true, "past")'); await a.until('soul.app.state.premieres?.past.length > 0', 8000); await see('premieres that were'); await up(a);

  // The club: the board, somebody at the mic, and a battle.
  await enter(a, 'club'); await enter(b, 'club'); await go(a, 'mic'); await see('the open mic'); await a.click('Beat battle', '.p-board button'); await see('beat battles'); await a.click('Start a battle', '.p-board button'); await a.until('!!soul.app.state.club.battle', 8000); await see('a battle to enter'); await a.click('Enter a beat', '.p-board button'); await see('which beat'); await a.click('From this computer', '.p-board button'); await a.until('!!document.querySelector(".p-board [type=range]") || [...document.querySelectorAll(".p-board .from")].some(b => b.textContent === "Enter it")', 30000); await see('where it starts'); await a.click('Enter it', '.p-board button'); await a.until('soul.app.state.club.battle.entered', 15000); await see('entered'); await up(a);
  await go(a, 'turntable'); await see('the club’s decks'); await up(a);

  // The arcade and the gym: pinball and whatever else has a card.
  for (const kind of ['arcade', 'casino', 'gym', 'court', 'club', 'lounge']) { if (await a.run('soul.app.room.studio.kind') !== kind) await enter(a, kind); for (const thing of new Set(await a.run('soul.app.world.room.things.map(t => t.thing)'))) { if (['mic', 'turntable', 'poster'].includes(thing) || (kind === 'lounge' && thing === 'shelf')) continue; await go(a, thing); await see(`${kind} ${thing}`, 400); await up(a); } }
  } finally { console.log(`${size}: ${shown.size} things opened`); for (const f of found) console.log(`  ${f}`); await a.close(); await b.close(); }
  assert.deepEqual(found.filter(e => !/WebGL context/.test(e)), []); assert.deepEqual(b.errors, []);
});
