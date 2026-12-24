// Opens everything Soul can show: every page, tab, room, side panel and small window, at the sizes people have, and looks for what a person would call broken.
import { test } from 'node:test';
import { readFileSync } from 'node:fs';
import { assert, PATIENCE, person, rest, skip } from './sports.page.mjs';

const PICTURES = process.env.SOUL_PICTURES, SIZES = [[1360, 860, 'full'], [940, 520, 'small'], [420, 800, 'phone']], ONLY = process.env.SOUL_SIZE;
const source = file => readFileSync(new URL(`../client/${file}`, import.meta.url), 'utf8');
const SHEETS = [...source('ui/sheets.js').split('const all = {')[1].matchAll(/^ {2}(\w+)(?:\(app|: \(app)/gm)].map(m => m[1]), PAGES = [.../const NAV = (\[.*\]);/.exec(source('ui/app.js'))[1].matchAll(/\['(\w+)'/g)].map(m => m[1]);

/** What is wrong with what's on the screen now, in words. Runs in the page. What's .unseen is there for the keyboard and for screen readers: the cards themselves lie on the 3D table. */
const look = () => {
  const wrong = [], W = innerWidth, words = el => (el.getAttribute('aria-label') || el.innerText || el.title || el.placeholder || el.className?.baseVal || el.className || el.tagName).trim().replace(/\s+/g, ' ').slice(0, 50), top = document.querySelector('.sheet .panel') ?? document.body;
  if (document.documentElement.scrollWidth > W + 1) wrong.push(`the page is ${document.documentElement.scrollWidth} wide in a window of ${W}`);
  const text = top.innerText; for (const odd of ['undefined', 'NaN', '[object', 'Infinity', 'Invalid Date']) if (text.includes(odd)) wrong.push(`it says ${odd}: …${text.slice(Math.max(0, text.indexOf(odd) - 40), text.indexOf(odd) + 30).replace(/\s+/g, ' ')}…`);
  if (/(^|\n)\s*(null|false|true)\s*(\n|$)/.test(text)) wrong.push('it says null, true or false');
  const seen = el => { const b = el.getBoundingClientRect(); return b.width && b.height && getComputedStyle(el).visibility !== 'hidden' ? b : null; };
  /** How far something can be scrolled into view, so only what nobody can reach counts. */
  const reach = (el, side) => { for (let p = el.parentElement; p; p = p.parentElement) if (/auto|scroll/.test(getComputedStyle(p)[side === 'x' ? 'overflowX' : 'overflowY'])) return true; return false; };
  for (const el of top.querySelectorAll('button, input, select, textarea, a[href]')) {
    const b = seen(el); if (!b || el.closest('[inert], .own, .unseen')) continue; const name = `${el.tagName.toLowerCase()} “${words(el)}”`;
    if (!(el.innerText?.trim() || el.title || el.getAttribute('aria-label') || el.labels?.length || el.placeholder)) wrong.push(`${name} has no name`);
    if (el.type !== 'checkbox' && el.type !== 'radio' && (b.width < 16 || b.height < 11)) wrong.push(`${name} is only ${Math.round(b.width)} by ${Math.round(b.height)}`);
    if ((b.right > W + 1 || b.left < -1) && !reach(el, 'x')) wrong.push(`${name} sticks out of the window`);
    if ((b.bottom > innerHeight + 1 || b.top < -1) && !reach(el, 'y')) wrong.push(`${name} is above or below the window and can’t be scrolled to`);
    if (el.tagName === 'BUTTON' && el.scrollWidth > el.clientWidth + 2 && !el.querySelector('.cut') && getComputedStyle(el).textOverflow !== 'ellipsis') wrong.push(`${name} is wider than its button`);
    const x = b.x + b.width / 2, y = b.y + b.height / 2, box = (() => { let r = { l: 0, t: 0, r: W, b: innerHeight }; for (let p = el.parentElement; p; p = p.parentElement) if (getComputedStyle(p).overflow !== 'visible') { const q = p.getBoundingClientRect(); r = { l: Math.max(r.l, q.left), t: Math.max(r.t, q.top), r: Math.min(r.r, q.right), b: Math.min(r.b, q.bottom) }; } return r; })();
    if (x > box.l && x < box.r && y > box.t && y < box.b && !el.disabled) { const hit = document.elementFromPoint(x, y); if (hit && el !== hit && !el.contains(hit) && !hit.contains(el) && !hit.closest('#toasts, .found, .panel-open .right') && !el.labels?.[0]?.contains(hit)) wrong.push(`${name} lies under ${hit.tagName.toLowerCase()} “${words(hit)}”`); }
  }
  for (const el of top.querySelectorAll('button.tile')) { const b = seen(el); if (b && (b.width < 100 || b.width < b.height)) wrong.push(`the picture “${words(el)}” is ${Math.round(b.width)} by ${Math.round(b.height)}`); }
  for (const el of top.querySelectorAll('h1, h2, h3, p, small, b, label, td')) { const b = seen(el); if (b && b.right > W + 1 && !reach(el, 'x')) wrong.push(`“${words(el)}” runs out of the window`); }
  for (const r of performance.getEntriesByType('resource')) if (r.responseStatus >= 400 && /\.(jpg|png|svg|css|js|woff2?)(\?|$)/.test(r.name)) wrong.push(`missing file ${new URL(r.name).pathname}`);
  return [...new Set(wrong)];
};

for (const [width, height, size] of SIZES.filter(s => !ONLY || s[2] === ONLY)) test(`everything Soul can show, in a window of ${width} by ${height}`, { skip, timeout: 420000 * Math.min(PATIENCE, 2) }, async () => {
  const a = await person(size === 'full' ? 'boss' : `boss ${size}`, null, { width, height }), b = await person(`Mate ${size}`, null, { width: 900, height: 600 }), found = [], shown = new Set(); let n = 0, told = 0;
  const see = async (what, wait = 90) => {
    await a.run('new Promise(done => requestAnimationFrame(() => requestAnimationFrame(done)))'); await rest(wait); shown.add(what); for (const w of await a.run(look)) found.push(`${what}: ${w}`);
    for (; told < a.errors.length; ++told) found.push(`${what}: ${a.errors[told]}`); if (PICTURES) await a.picture(`${PICTURES}/${size}-${String(++n).padStart(3, '0')}-${what.replace(/[^\w]+/g, '-')}.png`);
  }, change = code => a.run(`(async () => { const { app } = soul; ${code}; app.change(); await new Promise(done => requestAnimationFrame(() => requestAnimationFrame(done))); })()`);
  try {
  const own = await a.run('soul.app.state.studios.find(s => s.role === "owner").id');

  // Things to look at: files with a comment, a board, notes, a project with versions, a friend, a team, a tournament and a message.
  await a.run(id => soul.app.enter(id), own); await a.until('soul.app.room?.studio.kind === "studio" && !!soul.app.state.desk');
  await a.run(async () => {
    const { app } = soul, rate = 8000, n = rate * 2, v = new DataView(new ArrayBuffer(44 + n * 2)), say = (at, s) => [...s].forEach((c, i) => v.setUint8(at + i, c.charCodeAt(0)));
    say(0, 'RIFF'); v.setUint32(4, 36 + n * 2, true); say(8, 'WAVEfmt '); v.setUint32(16, 16, true); v.setUint16(20, 1, true); v.setUint16(22, 1, true); v.setUint32(24, rate, true); v.setUint32(28, rate * 2, true); v.setUint16(32, 2, true); v.setUint16(34, 16, true); say(36, 'data'); v.setUint32(40, n * 2, true); for (let i = 0; i < n; ++i) v.setInt16(44 + i * 2, Math.sin(i / 4) * 9000, true);
    const desk = (method, where, body) => app.core.do('desk', { method, where, body });
    await app.upload([new File([v], 'Beat with a really long name that somebody typed in a hurry last night.wav'), new File(['words'], 'Lyrics.txt'), new File([v], 'Hook.wav'), new File([v], 'Hook.wav')]);
    for (const [col, text] of [['ideas', 'Try the hook an octave down'], ['doing', 'Mix the drums'], ['review', 'Second verse'], ['done', 'Tempo']]) await desk('POST', '/cards', { col, text });
    await desk('PUT', '/notes', { notes: 'Verse one\nVerse two', rev: app.state.desk.notesRev }); await desk('POST', '/invites', { role: 'artist', hours: 48, uses: 5 });
  });
  const { code } = await a.run(() => soul.core.do('desk', { method: 'POST', where: '/invites', body: { role: 'artist', hours: 1, uses: 5 } })); await b.run(code => soul.core.do('accept', { code }), code); await b.run(id => soul.app.enter(id), own); await a.until('soul.app.room?.people.length === 2 && soul.app.state.desk.files.length === 4');
  await a.run(async name => { const { app } = soul; await app.core.do('friend', { name }); await app.core.do('chat', { text: 'A long message to see how it wraps when somebody writes a whole sentence, and averyveryverylongwordwithoutanyspacesatallinit too.' }); if (!app.sport.page.teams.length) await app.sport.ask('POST', '/teams', { name: `Night ${name}`.slice(0, 20), look: { main: '#23252e', trim: '#d93848', mark: 'wave', pattern: 'sash' } }); await app.sport.ask('POST', '/tournaments', { name: 'Friday', kind: 'single', size: 1, court: 'half', most: 8, starts: Date.now() + 1800000 }); await app.sport.load(); }, `Mate ${size}`);

  // Every page, in a studio and out of it, with every tab on it.
  for (const page of PAGES) { await a.run(p => { soul.app.go(p); }, page); await a.until(p => soul.app.ui.page === p, 5000, page); await see(`page ${page}`, 250); }
  await change('app.go("files")'); for (const kind of ['take', 'rest', 'all']) { await change(`app.ui.kind = "${kind}"`); await see(`files ${kind}`); }
  for (const i of [0, 1, 2]) { await change(`app.ui.file = app.state.desk.files[${i}].id; app.ui.right = true; app.ui.panel = true`); await see(`file ${i}`, 500); } await change('app.ui.panel = false');
  await change('app.go("sports")'); for (const tab of await a.run('[...document.querySelectorAll(".viewbar .tabs button")].filter(b => b.getClientRects().length).map(b => b.innerText)')) { await a.click(tab, '.viewbar .tabs button'); await see(`sports ${tab}`, 300); }
  await a.click('Tournaments', '.viewbar .tabs button'); await a.run('soul.app.sport.openCup(soul.app.sport.page.tournaments[0].id)'); await a.until('!!soul.app.sport.cup'); await see('a tournament', 200); await change('app.ui.cup = null');
  await change('app.go("world")'); for (const tab of ['session', 'people', 'chat']) { await change(`app.ui.tab = "${tab}"; app.ui.right = true; app.ui.panel = true; app.ui.person = app.room.people.find(p => p.id !== app.state.me.id).id`); await see(`side ${tab}`); } await change('app.ui.panel = false');
  for (const [left, right] of [[false, true], [true, false], [false, false], [true, true]]) { await change(`app.ui.left = ${left}; app.ui.right = ${right}`); await see(`sidebars ${left} ${right}`); }
  await change('app.ui.found = "o"; app.root.querySelector(".search input").focus()'); await see('search'); await change('app.ui.found = ""; document.activeElement.blur()');
  await change('app.startEditing()'); await change('app.ui.panel = true'); await see('rearranging', 200); await change('app.addItem("tv")'); await see('rearranging, something chosen', 200); await change('app.stopEditing(false); app.ui.panel = false');

  // Every small window there is. One that's new has to be added here before this passes.
  const other = 'app.room.people.find(p => p.id !== app.state.me.id)', open = { join: '', new: '', studio: '', closeStudio: 'studio: app.room.studio', invite: '', me: '', look: '', server: '', kick: `person: ${other}`, block: `person: ${other}`, leaveGame: '', endTeam: 'team: app.sport.page.teams[0]', endCup: 'cup: app.sport.page.tournaments[0]', deleteFile: 'file: app.state.desk.files[0]', delete: '', words: 'title: "New version of Song", label: "What changed?"', clash: 'project: "Song", go: () => {}', reports: '' };
  assert.deepEqual(SHEETS.filter(s => !(s in open)), [], 'a small window this test doesn’t know'); assert.ok(SHEETS.length >= 18, `only found ${SHEETS}`);
  for (const [name, more] of Object.entries(open)) { await change(`app.sheet("${name}", { ${more} })`); await a.until('!!document.querySelector(".sheet .panel h2")', 5000).catch(error => { throw new Error(`window ${name}: ${a.errors.at(-1) ?? error.message}`); }); await see(`window ${name}`, name === 'look' ? 1500 : 150); if (name === 'look') for (const tab of ['Face', 'Hair', 'Clothes', 'Extras']) { await a.click(tab, '.creator [role=tab]'); await see(`creator ${tab}`, 250); } await a.tap('Escape'); await a.until('!document.querySelector(".sheet")', 5000); }
  // Two people save a new version of the same project: the second is asked what to do, and nothing is lost.
  await a.run(async () => { const { app } = soul, api = await app.api(), zip = new File(['PK\x03\x04 pretending to be a project'], 'Song.zip'); app.pick = async () => [zip]; soul.save = more => api.upload(`/studios/${app.room.studio.id}/projects?${new URLSearchParams({ name: 'Song', ...more })}`, zip); await soul.save({}); app.go('projects'); }); await a.until('soul.app.state.desk.projects.length === 1'); await see('projects, with one');
  await a.click('Save new version'); await a.until('!!document.querySelector(".sheet input")'); await a.run(async () => { const [p] = soul.app.state.desk.projects; await soul.save({ project: p.id, parent: p.head, message: 'Theirs' }); }); await a.fill('.sheet input', 'Mine'); await a.click('Go on');
  await a.until('document.querySelector(".sheet h2")?.innerText === "There’s a newer version"', 8000); await see('two versions at once'); await a.click('Save mine separately'); await a.until('soul.app.state.desk.projects.length === 2', 8000); await see('projects, with two'); assert.deepEqual(await a.run('soul.app.state.desk.projects.map(p => p.revisions.length).sort()'), [1, 2]);
  await change('app.go("world")'); await change('app.sheet("invite")'); await a.click('Make a link'); await a.until('!!document.querySelector(".sheet .link")', 5000); await see('window invite, with a link'); await a.tap('Escape');

  // Every room, with the games screen in the arcade and every table in it.
  for (const kind of await a.run('soul.app.state.places.map(p => p.kind)')) {
    await a.run(kind => { soul.app.enter(soul.app.state.places.find(p => p.kind === kind).id); }, kind); await a.until(k => soul.app.world?.room?.kind === k, 15000, kind); await see(`room ${kind}`, 500);
    if (kind === 'arcade') { await change('app.openGames()'); await a.until('!!document.querySelector(".game")'); await see('games', 200); for (const [i, name] of (await a.run('[...document.querySelectorAll(".game > b")].map(b => b.innerText)')).entries()) { await a.run(i => { [...document.querySelectorAll('.game')][i].querySelector('button[class~=main], button:last-child').click(); }, i); await a.until('!!soul.app.state.games.table'); await see(`game ${name}`, 700); await a.click('Get up'); await a.until('!soul.app.state.games.table && !!document.querySelector(".game")'); } await change('app.ui.games = false'); }
  }
  // Changing the view and back before the page has drawn once still leaves a room to walk in.
  await a.run('soul.app.setView("world"); soul.app.setView("plan")'); await a.until('!!soul.app.world?.room', 5000); await see('the view changed twice at once');
  // Leaving with a small window about the studio still open closes it, and so does opening one a moment too late.
  for (const name of ['studio', 'invite', 'closeStudio']) { await a.run(id => soul.app.enter(id), own); await a.until('soul.app.room?.studio.kind === "studio"'); await change(`app.sheet("${name}", { studio: app.room.studio })`); await a.until('!!document.querySelector(".sheet")'); await a.run('soul.app.run("leave")'); await a.until('!soul.app.room && !document.querySelector(".sheet")'); await change(`app.sheet("${name}")`); await a.until('!document.querySelector(".sheet")'); await see(`left with ${name} open`); } await change('app.go("home")'); await see('home, in no room', 300);
  await a.run('soul.app.run("logout")'); await a.until('soul.app.state.stage !== "in"'); for (const tab of ['New', 'Sign in', 'Guest']) { await a.click(tab); await see(`welcome ${tab}`); }
  } finally { console.log(`${size}: ${shown.size} things opened`); for (const f of found) console.log(`  ${f}`); }
  assert.deepEqual(found.filter(e => !/WebGL context/.test(e)), []); assert.deepEqual(b.errors, []); await a.close(); await b.close();
});

// The same for the tables in first person, before a game and in the middle of one, from the chair and from above.
for (const [width, height, size] of SIZES.filter(s => !ONLY || s[2] === ONLY)) test(`every 3D table, in a window of ${width} by ${height}`, { skip, timeout: 420000 * Math.min(PATIENCE, 2) }, async t => {
  const a = await person(`Sitter ${size}`, null, { view: 'world', three: true, width, height }), found = []; let n = 0;
  // One picture is drawn for each thing looked at. All the rest goes on as ever, but a processor that draws every frame of it has no time left for the page.
  const spare = () => a.run(() => { const w = soul.app.world, one = w.composer ?? w.renderer, render = one.render.bind(one); if (w.sparing) return; w.sparing = true; w.adapt = false; w.calls.onSlow = () => false; window.wanted = 0; one.render = (...x) => { if (window.wanted < 1) { w.scene.updateMatrixWorld(); return undefined; } --window.wanted; return render(...x); }; });
  const see = async what => { await rest(1200); await a.run('window.wanted = 2'); await a.until('window.wanted === 0', 60000); await a.run('new Promise(done => requestAnimationFrame(() => requestAnimationFrame(done)))'); for (const w of await a.run(look)) found.push(`${what}: ${w}`); ++n; if (PICTURES) await a.picture(`${PICTURES}/${size}-3D-${String(n).padStart(2, '0')}-${what.replace(/[^\w]+/g, '-')}.png`); };
  try {
    if (!await a.run('!!soul.app.world && !soul.app.world.flat')) return t.skip('this browser can’t draw 3D');
    await a.run(() => { soul.app.enter(soul.app.state.places.find(p => p.kind === 'arcade').id); }); await a.until('soul.app.world?.room?.kind === "arcade"', 30000); await a.run(async () => { await soul.core.do('settings', { quality: 'low' }); soul.app.world.setQuality('low'); soul.app.openGames(); }); await a.until('soul.app.world.warm === soul.app.world.room', 60000); await spare();
    for (const game of ['spades', 'dominoes', 'mixdown', 'tonk', 'poker', 'blackjack']) {
      await a.run(g => soul.app.play('sit', { game: g, fresh: true }).then(() => 1), game); await a.until('!!soul.app.tabletop && !!document.querySelector(".games.seated")', 30000); await see(`${game}, sitting down`); if (!await a.run(() => { const t = soul.app.tabletop; return soul.app.world.room.lights.some(l => l.visible && l.intensity > 0 && l.isSpotLight && Math.hypot(l.target.position.x - t.origin.x, l.target.position.z - t.origin.z) < 0.1); })) found.push(`${game}: the lamp over the table is off`);
      if (game === 'poker') await a.run(() => soul.app.play('act', { move: 'bot' }).then(() => 1)); else if (game === 'blackjack') await a.run(() => soul.app.play('act', { move: 'bet', amount: 10 }).then(() => 1)); else await a.run(() => soul.app.play('act', { move: 'ready' }).then(() => 1));
      await a.until(g => { const v = soul.app.state.games.table.view; if (g === 'tonk' && v.phase === 'waiting' && v.last) soul.app.play('act', { move: 'ready' }); /* won on the deal */ return g === 'poker' ? v.seats.some(s => s?.id === soul.app.state.me.id && s.cards?.length) : g === 'blackjack' ? v.seats.some(s => s?.hands?.length) : v.phase === 'on'; }, 30000, game); await see(`${game}, in a game`); await a.click('See the table'); await see(`${game}, from above`); await a.click('Get up'); await a.until('!soul.app.state.games.table && !soul.app.tabletop');
    }
  } finally { console.log(`${size}: ${n} 3D things looked at`); for (const f of [...new Set(found)]) console.log(`  ${f}`); }
  assert.deepEqual(found, []); assert.deepEqual(a.errors, []); await a.close();
});

test('pressing hundreds of things in any order breaks nothing', { skip, timeout: 420000 * Math.min(PATIENCE, 2) }, async () => {
  const seed = Number(process.env.SOUL_SEED ?? 7), a = await person(`Presser ${seed}`, null), b = await person(`Around ${seed}`, 'court');
  try {
  await a.run(() => { soul.app.pick = async () => []; HTMLAnchorElement.prototype.click = () => {}; navigator.mediaDevices.getDisplayMedia = async () => { throw new DOMException('no', 'NotAllowedError'); }; });
  const got = await a.run(async (seed, many) => {
    let r = seed; const chance = () => { r = (r * 1103515245 + 12345) % 2147483648; return r / 2147483648; }, wait = ms => new Promise(done => setTimeout(done, ms)), trail = [], bad = [], not = /^(Sign out|Delete everything|Delete it all|Delete my account)$/;
    addEventListener('error', e => bad.push(`${e.message} after ${trail.slice(-6).join(', ')}`)); addEventListener('unhandledrejection', e => bad.push(`${e.reason?.message ?? e.reason} after ${trail.slice(-6).join(', ')}`));
    for (let i = 0; i < many && bad.length < 5; ++i) {
      const { app } = soul, inside = document.querySelector('.sheet .panel') ?? document.querySelector('.window'), all = [...inside.querySelectorAll('button, select, input[type=checkbox], input[type=range], tr.pick')].filter(e => !e.disabled && e.getClientRects().length && !not.test(e.innerText?.trim()));
      if (!all.length || (inside.matches('.panel') && chance() < 0.12)) { app.sheet(null); trail.push('(closed a window)'); await wait(20); continue; }
      const el = all[Math.floor(chance() * all.length)]; trail.push((el.innerText || el.title || el.getAttribute('aria-label') || el.tagName).trim().replace(/\s+/g, ' ').slice(0, 30));
      if (el.tagName === 'SELECT') { el.selectedIndex = Math.floor(chance() * el.options.length); el.dispatchEvent(new Event('change', { bubbles: true })); } else if (el.type === 'range') { el.value = chance() * 100; el.dispatchEvent(new Event('input', { bubbles: true })); el.dispatchEvent(new Event('change', { bubbles: true })); } else el.click();
      await wait(chance() < 0.1 ? 250 : 30); if (app.ui.view !== 'plan') app.setView('plan'); if (!document.querySelector('.window .head')) { bad.push(`the window is empty after ${trail.slice(-6).join(', ')}`); break; }
    }
    return { bad, pressed: trail.length, different: new Set(trail).size };
  }, seed, Number(process.env.SOUL_PRESSES ?? 400));
  console.log(`  ${got.pressed} presses on ${got.different} different things`); assert.deepEqual(got.bad, []); assert.deepEqual([...a.errors, ...b.errors].filter(e => !/WebGL context/.test(e)), []); assert.ok(got.different > 60);
  } finally { await a.close(); await b.close(); }
});
