// A controller on Soul's own pages, pretended as the browser would report it: added, tried, shown, walked with, played with, and taken through the screens.
import { test } from 'node:test';
import { assert, person, rest, skip, PAD } from './sports.page.mjs';

/** Until the page has looked at the controller, which it does once for every picture it draws: a slow computer can take longer over one than a tap lasts. */
const seen = page => page.run('new Promise(done => requestAnimationFrame(() => requestAnimationFrame(() => done(1))))');
const plug = page => page.run(PAD), tap = async (page, i, ms = 60) => { await page.run(n => { window.push(n, true); }, i); await rest(ms); await seen(page); await page.run(n => { window.push(n, false); }, i); await seen(page); await rest(60); };
const words = page => page.run('document.activeElement?.innerText || document.activeElement?.getAttribute("aria-label") || document.activeElement?.title || ""'), enter = async (page, kind) => { await page.run(k => { soul.app.enter(soul.app.state.places.find(p => p.kind === k).id); }, kind); await page.until(k => soul.app.world?.room?.kind === k && soul.app.ui.page === 'world', 15000, kind); };
const picture = async (page, name) => { if (process.env.SOUL_PICTURES) await page.picture(`${process.env.SOUL_PICTURES}/pad-${name}.png`); };

test('A controller is easy to add, and shows what it does', { skip, timeout: 90000 }, async () => {
  const page = await person('Pad Adder', null); await page.run('document.querySelector(".padbutton").click()'); await page.until('/press any button/i.test(document.querySelector(".panel")?.innerText ?? "")');
  assert.match(await page.run('document.querySelector(".panel").innerText'), /USB port[\s\S]*Bluetooth/); await picture(page, 'add'); await page.run('[...document.querySelectorAll(".panel button")].find(b => b.innerText === "PlayStation").click()'); await page.until('/Create and the PS button/.test(document.querySelector(".panel").innerText)');
  await plug(page); await page.until('!!document.querySelector(".padpicture")', 5000); assert.match(await page.run('document.querySelector(".panel").innerText'), /Xbox controller is connected/);
  await page.run('push(3, true); pad.axes[0] = 1'); await page.until('document.querySelector(".padpicture [data-b=\\"3\\"]").classList.contains("on") && /translate\\(7/.test(document.querySelector("[data-stick=l]").getAttribute("transform"))', 3000); await picture(page, 'live'); await page.run('push(3, false); pad.axes[0] = 0'); await page.until('!document.querySelector(".padpicture .on")', 3000);
  await page.run('[...document.querySelectorAll(".panel button")].find(b => b.innerText === "Test vibration").click()'); await page.until('pad.shaken.length === 1', 3000);
  await page.run('[...document.querySelectorAll(".panel button")].find(b => b.innerText === "Football").click()'); await page.until('/Turn past somebody/.test(document.querySelector(".panel").innerText)'); assert.deepEqual(page.errors, []); await page.close();
});

test('It goes through every screen, walks, and uses what’s there', { skip, timeout: 120000 }, async () => {
  const page = await person('Pad Walker', null); await plug(page); await page.until('soul.app.pads.on'); await page.run('soul.app.go("home")'); await rest(300);
  await tap(page, 13); const first = await words(page); assert.ok(first, 'something is chosen'); await tap(page, 15); await tap(page, 13); assert.notEqual(await words(page), first);
  await page.run('soul.app.go("settings")'); await rest(200); await page.run('window.list = [...document.querySelectorAll(".middle select")].find(s => /Medium/.test(s.innerText)); list.focus(); document.body.classList.add("padding")'); const was = await page.run('document.activeElement.selectedIndex'), many = await page.run('document.activeElement.options.length');
  await tap(page, 0); await tap(page, was < many - 1 ? 13 : 12); assert.notEqual(await page.run('list.selectedIndex'), was, 'a list can be changed'); await tap(page, 0);
  await enter(page, 'lounge'); const from = await page.run('[soul.app.world.at.x, soul.app.world.at.z]'); await page.run('pad.axes[1] = -1'); await rest(700); await page.run('pad.axes[1] = 0'); await rest(200); const to = await page.run('[soul.app.world.at.x, soul.app.world.at.z]'); assert.ok(Math.hypot(to[0] - from[0], to[1] - from[1]) > 0.5, 'the stick walks');
  await page.run('(() => { const w = soul.app.world, d = w.room.doors.find(d => d.to === "home" || d.to); w.at.x = d.x; w.at.z = d.z; window.went = null; soul.app.through = door => { window.went = door; }; })()'); await page.until('/\\(A\\)/.test(document.querySelector(".near")?.innerText ?? "")', 4000); await tap(page, 0); assert.ok(await page.run('!!window.went'), 'A uses what’s in front');
  await page.run('delete soul.app.through; soul.app.world.at.z -= 2'); await rest(200); await tap(page, 3); await page.until('!!document.querySelector(".emotegrid")', 3000); await rest(150); await tap(page, 0); await page.until('soul.app.world.pose >= 3', 3000); await tap(page, 1); await page.until('!document.querySelector(".emotegrid")', 3000);
  await tap(page, 8); await page.until('soul.app.ui.sheet?.name === "controller"', 3000); await page.run('soul.app.sheet(null)'); assert.deepEqual(page.errors, []); await page.close();
});

test('Football and Pong play with it', { skip, timeout: 120000 }, async () => {
  const page = await person('Pad Kicker', null); await plug(page); await enter(page, 'arcade'); await page.run('soul.app.openGames("football")'); await page.until('soul.app.state.games?.table?.game === "football" && !!soul.app.live', 8000);
  await page.run('[...document.querySelectorAll(".overfield button")].find(b => /Kick off/.test(b.innerText)).click()'); await page.until('soul.app.state.games.table.view.phase === "on"', 8000);
  await page.run('window.sent = []; const play = soul.app.play.bind(soul.app); soul.app.play = (what, more) => { window.sent.push({ what, ...more }); return play(what, more); }'); await page.run('pad.axes[0] = 1; push(7, true)'); await page.until('sent.some(s => s.move === "go" && s.x > 0.8 && s.run)', 3000); await page.run('pad.axes[0] = 0; push(7, false)');
  await page.until('sent.at(-1)?.move === "go" && !sent.at(-1).x', 3000); await tap(page, 0); await page.until('sent.some(s => s.move === "pass")', 2000); await tap(page, 3); await page.until('sent.some(s => s.move === "skill")', 2000); await tap(page, 1, 300); await page.until('sent.some(s => ["shoot", "slide"].includes(s.move))', 2000); await picture(page, 'football');
  await page.run('soul.app.play("stand")'); await page.until('!soul.app.state.games.table', 5000); await page.run('soul.app.openGames("pong")'); await page.until('soul.app.state.games?.table?.game === "pong"', 8000); await rest(300); await tap(page, 13); await page.run('document.querySelector(".overfield button").focus()'); await tap(page, 0); await page.until('soul.app.state.games.table.view.phase === "on"', 8000);
  await page.run('sent.length = 0; pad.axes[1] = -1'); await page.until('sent.some(s => s.move === "go" && s.y === -1)', 3000); await page.run('pad.axes[1] = 0'); assert.deepEqual(page.errors, []); await page.close();
});

test('A controller nobody knows is shown its buttons once, and remembered', { skip, timeout: 90000 }, async () => {
  const page = await person('Pad Teacher', null); await plug(page); await page.run('pad.id = "Odd Pad (Vendor: 1234 Product: 5678)"; pad.mapping = ""; pad.axes = [0, 0, 0, 0, 1.28]'); await page.until('/doesn’t know this controller/.test(document.getElementById("toasts").innerText)', 4000);
  await page.run('[...document.querySelectorAll("#toasts button")].at(-1).click()'); await page.until('!!soul.app.pads.setup', 3000); await picture(page, 'teach');
  // This one has its face buttons in another order and its D-pad on an axis.
  let step = 0; for (const b of [2, 1, 3, 0, 4, 5, 6, 7, 8, 9, 10, 11]) { await page.run(n => { window.push(n, true); }, b); await page.until(n => soul.app.pads.setup?.step === n, 3000, ++step); await page.run(n => { window.push(n, false); }, b); await page.until('soul.app.pads.setup.free', 3000); }
  assert.equal(await page.run('soul.app.pads.setup.step'), 12); for (const v of [-1, 0.14, 0.71, -0.43]) { await page.run(x => { pad.axes[4] = x; }, v); await rest(80); await page.run('pad.axes[4] = 1.28'); await rest(80); }
  for (const a of [0, 1, 2, 3]) { await page.run(i => { pad.axes[i] = 1; }, a); await rest(80); await page.run(i => { pad.axes[i] = 0; }, a); await rest(80); }
  await page.until('!soul.app.pads.setup && /is connected\\. Try/.test(document.querySelector(".panel").innerText)', 3000); await page.run('push(2, true)'); await page.until('document.querySelector("[data-b=\\"0\\"]").classList.contains("on")', 3000); await page.run('push(2, false)');
  assert.ok(await page.run('localStorage.getItem("soul controllers").includes("Odd Pad")')); assert.deepEqual(page.errors, []); await page.close();
});
