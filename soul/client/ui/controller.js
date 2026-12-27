// A controller for all of Soul: it walks, looks round, plays, and goes through every screen, and one small window sets it up.
// The court, the gym and the instruments have their own buttons; whatever they don't take comes here.
import { h } from './dom.js';
import { padName, isPlayStation } from '../sports/input.js';
import { atRest, isHat, keepMap, known, listening, mapOf, PARTS, pressed, rawPad, rumble } from './pads.js';

const { abs, hypot, sign } = Math, MET = 'soul met controllers', ARROWS = { 12: [0, -1], 13: [0, 1], 14: [-1, 0], 15: [1, 0] };
const USABLE = 'button:not(:disabled):not([tabindex="-1"]), input:not(:disabled), select:not(:disabled), textarea, a[href], [role="slider"]';
const FOOT = { 0: 'pass', 1: 'shoot', 2: 'lob', 3: 'skill' };
/** What the buttons do, for the setup window. Numbers are buttons, so each controller's own names are shown. */
const DOES = {
  walk: ['Walking', [['Left stick', 'Walk. Press it in to run'], ['Right stick', 'Look round'], [0, 'Use what’s in front of you'], [1, 'Sit down, stand up, or close'], [2, 'Games'], [3, 'Emotes'], [4, 'First person or follow'], [5, 'Hold to talk'], ['D-pad', 'Go through the buttons on the screen'], [9, 'The menu on the left'], [8, 'This window']]],
  court: ['Basketball', [['Left stick', 'Move'], ['Right stick', 'Dribble moves'], ['shoot', 'Shoot: hold and let go. Tap for a fake'], ['pass', 'Pass'], ['lob', 'Lob, or jump without the ball'], ['steal', 'Steal, without the ball'], ['sprint', 'Sprint. With it held near the rim, a shot is a dunk'], ['guard', 'Guard'], ['spin', 'Spin'], ['behind', 'Behind the back'], [9, 'Leave the game']]],
  fight: ['Fighting', [['Left stick', 'Move'], ['punch', 'Punch. Again and again for a combo'], ['kick', 'Kick'], ['heavy', 'Your style’s big hit, or a grab'], ['block', 'Hold to block. With a button: three more moves of your style'], ['dodge', 'Dodge, which way you push'], [9, 'Leave the fight']]],
  foot: ['Football', [['Left stick', 'Run'], [7, 'Sprint'], [0, 'Pass, or tackle'], [1, 'Shoot: hold for power. Without the ball, slide or head it'], [2, 'Lob'], [3, 'Turn past somebody'], [9, 'Go to the buttons']]],
  table: ['Tables', [['D-pad', 'Go through your cards and choices'], [0, 'Play it'], ['Right stick', 'Look round the table'], [4, 'See the table from above'], [1, 'Back to the room']]],
  lanes: ['Pool and lanes', [['Left stick', 'Aim. In bowling it moves you across the lane'], ['Right stick', 'Spin on the white ball, or where the bowling ball goes'], [0, 'Hold for how hard or how steady, then let go'], ['D-pad', 'Move the white ball, when it’s in your hand'], [2, 'Curve the bowling ball left'], [3, 'Curve the bowling ball right'], [4, 'See the pool table from above'], [1, 'Back to the room']]],
  karts: ['Karts', [['Left stick', 'Steer'], [7, 'Go'], [6, 'Brake, or back up'], [0, 'Hold to drift'], [2, 'Use a can'], [3, 'Back on the road'], [9, 'Go to the buttons']]],
  pads: ['Beat Pads', [[2, 'Kick'], [0, 'Snare, and the buzzer in Name That Sample'], [3, 'Hat'], [1, 'Perc'], [9, 'Go to the buttons']]],
  play: ['Music', [['Any button', 'Plays. The panel shows which one plays what, and you can change them'], [8, 'Put it down']]] };

export class Controller {
  constructor(app) {
    this.app = app; this.input = app.sport.input; this.moved = 0; this.setup = null;
    // The Soul window and its view inside a DAW are both open sometimes. Only the one in front listens.
    listening.on = () => app.kind === 'browser' || document.hasFocus();
    this.input.onFree = (i, down) => this.button(i, down);
    this.input.onPad = id => { if (id && this.told !== id) { this.told = id; this.greet(id); } app.change(); };
    this.loop = this.loop.bind(this); addEventListener('gamepadconnected', () => this.wake()); this.watch = setInterval(() => { if (rawPad()) this.wake(); }, 700);
    for (const name of ['pointerdown', 'keydown']) addEventListener(name, () => this.mode(false), { capture: true });
    this.wake();
  }
  get on() { return !!rawPad(); }
  get using() { return this.input.with === 'pad' && this.on; }
  name(button) { return typeof button === 'number' ? padName(button, rawPad()?.id) : ['Left stick', 'Right stick', 'D-pad', 'Any button'].includes(button) ? button : padName(this.input.map.pad[button], rawPad()?.id); }
  greet(id) {
    const { app } = this, raw = rawPad(); if (raw && !known(raw)) { app.toast('Soul doesn’t know this controller yet.', 'note', [['Show it the buttons', () => this.open(true)]]); return; }
    let met = []; try { met = JSON.parse(localStorage.getItem(MET)) ?? []; } catch { /* the first one */ }
    app.toast('Controller ready', 'note', met.includes(id) ? [] : [['See what it does', () => this.open()]]); if (!met.includes(id)) try { localStorage.setItem(MET, JSON.stringify([...met, id].slice(-12))); } catch { /* it's said again next time */ }
  }
  wake() { if (!this.running && rawPad()) this.running = requestAnimationFrame(this.loop); }
  mode(on) { document.body.classList.toggle('padding', on); }
  loop(now) {
    if (!rawPad()) { this.running = null; this.input.poll(); this.rest(); this.app.change(); return; }
    this.running = requestAnimationFrame(this.loop); const dt = Math.min(0.1, (now - (this.then ?? now)) / 1000); this.then = now;
    if (document.hidden || !this.app.state) { this.rest(); return; }
    if (this.setup) this.teach(); else this.input.poll();
    if (this.used !== this.using) { this.used = this.using; this.app.change(); }
    this.show(); this.steer(now, dt);
  }
  rest() { const w = this.app.world; if (w) w.stick = null; const { live } = this.app; if (live?.stick) { live.stick = live.look = null; live.gas = live.brake = false; live.sprint = false; live.steer(); } }

  // Where the buttons go -----------------------------------------------------------------------------------------
  /** What the controller is for just now. */
  get place() {
    const { app } = this, { ui, state } = app; if (!state || state.stage !== 'in' || ui.sheet) return 'menu';
    if (ui.page !== 'world' || !app.room) return 'menu'; if (ui.playing) return 'band'; if (ui.dj) return app.dj.crate ? 'menu' : 'dj'; if (ui.pin) return 'pinball'; if (ui.jam || app.jam.open_ || app.prem.open_ || app.prem.again || app.club.open_ || app.club.picking || ui.editing) return 'menu';
    if (app.sport.active) return app.sport.fight.mine ? 'fight' : 'court'; const table = state.games?.table;
    if (ui.games) { if (table?.seated && app.live && ['on', 'ready', 'goal'].includes(table.view.phase) && ['football', 'pong'].includes(table.game)) return table.game; if (table?.seated && app.live?.pad && table.view.phase === 'on') return 'party'; return app.tabletop ? 'table' : 'menu'; }
    return 'walk';
  }
  button(i, down) {
    const { app } = this, { ui } = app, { place } = this; if (i === 5 && !down) app.hold(false); if (place === 'football' && i === 1 && !down) app.live?.letFly?.(); if (place === 'dj') { app.dj?.pad(i, down); return; } if (place === 'pinball') { app.pin.pad(i, down); return; } if (place === 'party' && !(i === 0 && down && this.chosen()) && app.live.pad(i, down)) return; if (!down) return;
    if (place === 'band') { if (i === 8 && app.band.learning === null && app.band.buttons[8] === undefined) app.through(null); return; } if (place === 'court' || place === 'fight') return;
    if (place === 'football' && FOOT[i] !== undefined) { app.live.does(FOOT[i]); return; }
    if (i === 8 && ui.sheet?.name !== 'controller') { if (!ui.sheet) this.open(); return; }
    if (ARROWS[i]) { this.go(...ARROWS[i]); return; }
    if (place === 'walk' || place === 'table' || place === 'football' || place === 'pong' || place === 'party') {
      if (i === 5) { app.hold(true); return; } if (i === 9) { this.focus((place === 'walk' ? app.root.querySelector('.nav button.on, .nav button') : app.root.querySelector('.gamesbar button')) ?? this.list()[0]); return; }
    }
    if (place === 'table' && i === 4) { app.tabletop.key({ code: 'KeyC' }); return; }
    const chosen = this.chosen();
    if (i === 0) {
      if (place === 'walk' && !chosen) { const board = app.sport.here && app.root.querySelector('.board button:not(:disabled)'); if (board && !ui.near) this.focus(board); else { app.world?.use(); app.change(); } return; }
      if (!chosen) { this.focus(this.first()); return; } this.press(chosen); return;
    }
    if (i === 1) { this.back(place); return; }
    if (place === 'walk') {
      if (i === 2) app.openGames(); if (i === 3) { ui.emoting = !ui.emoting; app.change(); if (ui.emoting) setTimeout(() => this.focus(app.root.querySelector('.emotegrid button')), 60); }
      if (i === 4 && app.world && !app.world.flat) { const look = app.world.first ? 'over' : 'eyes'; app.world.first = look === 'eyes'; app.run('settings', { look }); } if (i === 10 && app.world) app.world.running2 = !app.world.running2; if (i === 11 && app.world) app.world.pitch = 0.16;
    }
  }
  back(place) {
    const { app } = this, { ui } = app; this.adjusting = false;
    if (ui.sheet) { if (ui.sheet.name !== 'controller') app.sheet(null); return; }
    if (this.chosen() && place !== 'menu') { document.activeElement.blur(); this.mode(false); if (ui.emoting) { ui.emoting = false; app.change(); } return; }
    if (ui.emoting) { ui.emoting = false; app.change(); return; } if (app.club.open_ || app.club.picking) { app.club.key({ code: 'Escape' }, true); return; } if (app.prem.open_ || app.prem.again) { app.prem.key({ code: 'Escape' }, true); return; } if (app.jam.open_ || ui.jam) { app.jam.key({ code: 'Escape', target: {} }, true); return; } if (ui.games) { ui.games = false; app.change(); return; }
    if (place === 'walk') { app.world?.use(true); app.change(); return; } if (app.room && ui.page !== 'world') app.go('world'); else if (ui.past.length) app.step(-1);
  }

  // Going through a screen ---------------------------------------------------------------------------------------
  list() {
    const { app } = this, scope = app.ui.sheet ? app.root.querySelector('.sheet .panel') : app.tabletop && app.ui.games ? app.root.querySelector('.games') : app.root; if (!scope) return [];
    return [...scope.querySelectorAll(USABLE)].filter(el => { const r = el.getBoundingClientRect(); return (r.width > 0 && r.height > 0 || el.closest('.unseen')) && getComputedStyle(el).visibility !== 'hidden' && !el.closest('.dots'); });
  }
  chosen() { const el = document.activeElement; return el && el !== document.body && el.matches?.(USABLE) && document.body.classList.contains('padding') ? el : null; }
  first() { const { app } = this, all = this.list(), { root } = app, of = q => all.find(el => el.closest(q)); return app.ui.sheet ? all.find(el => el.matches('.main')) ?? all[0] : all.find(el => el.closest('.unseen')) ?? of('.moves') ?? of('.board') ?? of('.dock') ?? all.find(el => el.closest('.middle') && !root.querySelector('.viewbar')?.contains(el)) ?? of('.middle') ?? all[0]; }
  focus(el) { if (!el) return; this.mode(true); el.focus({ preventScroll: true }); el.scrollIntoView?.({ block: 'nearest', inline: 'nearest' }); const r = el.getBoundingClientRect(); this.was = [r.left + r.width / 2, r.top + r.height / 2]; }
  /** Goes to whatever is nearest that way. */
  go(x, y) {
    const now = this.chosen(); if (!now) { this.focus(this.near() ?? this.first()); return; } if (this.adjusting || (x && now.type === 'range')) { if (this.adjust(now, x || -y)) return; }
    const all = this.list();
    // Cards in a hand and the choices under them: along each row, and from one row to the other.
    if (now.closest('.unseen, .bottomline')) { const row = q => all.filter(el => el.closest(q)), cards = row('.unseen'), moves = row('.moves'), own = now.closest('.unseen') ? cards : moves, i = own.indexOf(now); if (x) { this.focus(own[(i + x + own.length) % own.length]); return; } const other = own === cards ? moves : cards; if (other.length && (y > 0) === (own === cards)) { this.focus(other[Math.min(other.length - 1, Math.round(i / Math.max(1, own.length - 1) * (other.length - 1)))]); return; } }
    const a = now.getBoundingClientRect(); let best = null, least = Infinity;
    for (const el of all) { if (el === now || el.closest('.unseen')) continue; const b = el.getBoundingClientRect(), gap = x ? x > 0 ? b.left - a.right : a.left - b.right : y > 0 ? b.top - a.bottom : a.top - b.bottom, on = x ? (b.left + b.right - a.left - a.right) / 2 * x : (b.top + b.bottom - a.top - a.bottom) / 2 * y; if (on <= 1 || gap < -Math.min(12, (x ? a.width : a.height) * 0.6)) continue;
      const off = x ? Math.max(0, b.top - a.bottom, a.top - b.bottom) : Math.max(0, b.left - a.right, a.left - b.right), aside = x ? abs(b.top + b.bottom - a.top - a.bottom) / 2 : abs(b.left + b.right - a.left - a.right) / 2, cost = Math.max(0, gap) + off * 3 + aside * 0.15; if (cost < least) { least = cost; best = el; } }
    if (best) this.focus(best);
  }
  /** Redrawing can take the chosen button away. What's nearest to where it was comes next. */
  near() { if (!this.was || !document.body.classList.contains('padding')) return null; let best = null, least = 160; for (const el of this.list()) { const r = el.getBoundingClientRect(), d = hypot(r.left + r.width / 2 - this.was[0], r.top + r.height / 2 - this.was[1]); if (d < least) { least = d; best = el; } } return best; }
  press(el) { if (el.matches('select')) { this.adjusting = !this.adjusting; el.classList.toggle('adjusting', this.adjusting); return; } if (el.matches('input:not([type=checkbox]):not([type=range]), textarea')) { this.app.toast('Type this on the keyboard.'); return; }
    // Some buttons act as they're pressed, not as they're let go.
    const box = el.getBoundingClientRect(), at = { bubbles: true, clientX: box.left + box.width / 2, clientY: box.top + box.height / 2, pointerId: 99, button: 0 }; if (el.closest('.games .moves') && this.app.live) { el.dispatchEvent(new PointerEvent('pointerdown', at)); el.dispatchEvent(new PointerEvent('pointerup', at)); } el.click(); this.mode(true); }
  adjust(el, way) {
    if (el.type === 'range') { const step = Number(el.step) || 1, wide = Number(el.max) - Number(el.min); el.value = Number(el.value) + way * Math.max(step, Math.round(wide / 20 / step) * step); el.dispatchEvent(new Event('input', { bubbles: true })); el.dispatchEvent(new Event('change', { bubbles: true })); return true; }
    if (!el.matches('select')) { this.adjusting = false; return false; } const to = el.selectedIndex - way * (this.adjusting ? 1 : -1); if (to < 0 || to >= el.options.length) return true; el.selectedIndex = to; el.dispatchEvent(new Event('change', { bubbles: true })); return true;
  }
  steer(now, dt) {
    const { app, input, place } = this, { stick, look } = input, w = app.world;
    if (w) { w.stick = place === 'walk' && !this.setup ? { ...stick, run: !!input.buttons[10] || !!w.running2 || input.buttons[7] } : null; if (!stick.x && !stick.y) w.running2 = false; if (place === 'walk' && (stick.x || stick.y) && document.body.classList.contains('padding')) { document.activeElement?.blur?.(); this.mode(false); } }
    if (place === 'walk' && w && !w.flat && (look.x || look.y)) w.turnBy(look.x * dt * 2.7, look.y * dt * 1.5);
    if (place === 'table' && app.tabletop && (look.x || look.y)) app.tabletop.turnBy(look.x * dt * 1.8, look.y * dt * 1.3);
    const { live } = app; if (live && (place === 'football' || place === 'pong')) { live.stick = stick; live.sprint = !!input.buttons[7]; live.steer(); } else if (live && place === 'party') { live.stick = stick; live.look = look; live.gas = !!input.buttons[7]; live.brake = !!input.buttons[6]; } else if (live?.stick) this.rest();
    if (place === 'dj') app.dj?.sticks(stick, look, dt);
    // In menus the left stick does what the D-pad does, one step at a time, and the right one scrolls.
    if ((place === 'menu' && app.ui.sheet?.name !== 'controller') || place === 'table') {
      const far = hypot(stick.x, stick.y); if (far < 0.35) this.next = 0; else if (now > (this.next ?? 0)) { this.next = now + (this.next ? 130 : 330); if (abs(stick.x) > abs(stick.y)) this.go(sign(stick.x), 0); else this.go(0, -sign(stick.y)); }
      if (place === 'menu' && look.y) { let el = document.activeElement?.closest?.('.page, .panel, .in, .tree') ?? app.root.querySelector(app.ui.sheet ? '.sheet .panel' : '.middle .page'); while (el && el.scrollHeight <= el.clientHeight + 1) el = el.parentElement; el?.scrollBy(0, -look.y * dt * 1100); }
    }
  }

  // Setting it up ------------------------------------------------------------------------------------------------
  open(teach = false) { this.app.sheet('controller'); if (teach) this.begin(); }
  begin() { const raw = rawPad(); if (!raw) return; this.setup = { id: raw.id, step: 0, map: {}, rest: atRest(raw), free: true }; this.app.change(); }
  stop() { this.setup = null; this.input.buttons = []; this.app.change(); }
  /** One part after another: it's shown on the picture, pressed, and let go again. */
  teach() {
    const s = this.setup, raw = rawPad(); if (!this.app.ui.sheet || this.app.ui.sheet.name !== 'controller' || raw?.id !== s.id) { this.stop(); return; }
    const hit = pressed(raw, s.rest); if (!s.free) { if (!hit) s.free = true; return; } if (!hit) return; s.free = false; this.learned(hit);
  }
  learned(hit) { const s = this.setup; if (hit && Object.values(s.map).some(o => o && o.b === hit.b && o.a === hit.a && (o.b !== undefined || (isHat(o) ? abs(o.to - hit.to) < 0.1 : sign(o.to - o.from) === sign(hit.to - hit.from))))) { this.app.toast('That one is taken already. Press another, or skip this one.'); return; } s.map[s.step] = hit; if (++s.step >= PARTS.length) { keepMap(s.id, s.map); this.stop(); this.app.toast('Your controller is ready'); } this.app.change(); }
  /** The picture in the setup window follows the controller itself. */
  show() {
    const box = this.app.ui.sheet?.name === 'controller' && document.querySelector('.padpicture'); if (!box) return; const { buttons, stick, look } = this.input;
    for (const el of box.querySelectorAll('[data-b]')) el.classList.toggle('on', this.setup ? this.setup.step === +el.dataset.b : !!buttons[el.dataset.b]);
    for (const [k, s] of [['l', stick], ['r', look]]) { const el = box.querySelector(`[data-stick=${k}]`), want = this.setup ? { l: { 16: [1, 0], 17: [0, 1] }, r: { 18: [1, 0], 19: [0, 1] } }[k][this.setup.step] : null; if (el) { el.setAttribute('transform', `translate(${(want ? want[0] : s.x ?? 0) * 7} ${(want ? want[1] : -(s.y ?? 0)) * 7})`); el.classList.toggle('on', !!want || hypot(s.x ?? 0, s.y ?? 0) > 0.05 && !this.setup); } }
  }
}

/** The picture: a plain controller, with the names its maker uses on it. */
function picture(id) {
  const play = isPlayStation(id), b = (n, shape) => h(shape[0], { key: n, 'data-b': n, ...shape[1] }), sym = play ? ['✕', '○', '□', '△'] : ['A', 'B', 'X', 'Y'], L = play ? [70, 98] : [52, 62], D = play ? [52, 62] : [70, 98];
  const stick = (k, n, [x, y]) => h('g', { key: k }, h('circle', { class: 'well', cx: x, cy: y, r: 15 }), h('g', { 'data-stick': k }, b(n, ['circle', { cx: x, cy: y, r: 10.5 }]))), face = [[0, 0, 13], [1, 13, 0], [2, -13, 0], [3, 0, -13]];
  return h('svg', { class: 'padpicture', viewBox: '0 0 240 150', role: 'img', 'aria-label': 'Your controller, live' },
    b(6, ['rect', { x: 36, y: 3, width: 34, height: 12, rx: 5 }]), b(7, ['rect', { x: 170, y: 3, width: 34, height: 12, rx: 5 }]), b(4, ['rect', { x: 32, y: 18, width: 44, height: 9, rx: 4 }]), b(5, ['rect', { x: 164, y: 18, width: 44, height: 9, rx: 4 }]),
    h('path', { class: 'shell', key: 'shell', d: 'M52 30h136c22 0 32 18 38 48 6 32 8 62-10 66-17 4-27-26-42-26H66c-15 0-25 30-42 26C6 140 8 110 14 78c6-30 16-48 38-48z' }),
    stick('l', 10, L), stick('r', 11, [170, 98]), h('g', { key: 'dpad' }, [[12, 0, -10], [13, 0, 10], [14, -10, 0], [15, 10, 0]].map(([n, x, y]) => b(n, ['rect', { x: D[0] + x - 4.5, y: D[1] + y - 4.5, width: 9, height: 9, rx: 2 }]))),
    b(8, ['rect', { x: 100, y: 55, width: 12, height: 7, rx: 3 }]), b(9, ['rect', { x: 128, y: 55, width: 12, height: 7, rx: 3 }]),
    h('g', { key: 'faces' }, face.map(([n, x, y]) => h('g', { key: n }, b(n, ['circle', { cx: 188 + x, cy: 62 + y, r: 7 }]), h('text', { x: 188 + x, y: 62 + y + 2.6 }, sym[n])))));
}

const mac = /mac/i.test(navigator.platform ?? '');
/** The window that adds a controller: how to connect it, a live picture to try it on, and what every button does. */
export function controllerSheet(app, s, close) {
  const c = app.pads, raw = rawPad(), { map } = c.input, kind = s.kind ?? 'xbox', does = s.does ?? 'walk', seg = (list, now, act) => h('div', { class: 'tabs calm' }, list.map(([id, name]) => h('button', { key: id, class: now === id ? 'on' : '', 'aria-pressed': now === id ? 'true' : 'false', onClick: () => { act(id); app.change(); } }, name)));
  const done = h('div', { class: 'ends', key: 'ends' }, h('button', { class: 'button main', onClick: () => { c.setup = null; close(); } }, 'Done'));
  if (!raw) {
    const blue = mac ? 'open System Settings, then Bluetooth' : 'open Settings, then Bluetooth & devices, then Add device, then Bluetooth', steps = {
      xbox: [['With a cable', 'Plug it into a USB port. It’s ready right away.'], ['Without a cable', `Hold the small round button on the top edge until the Xbox logo blinks fast. On the computer, ${blue}, and pick Xbox Wireless Controller.`]],
      play: [['With a cable', 'Plug it into a USB port. It’s ready right away.'], ['Without a cable', `Hold Create and the PS button together until the light blinks fast (Share and PS on a PS4 controller). On the computer, ${blue}, and pick Wireless Controller or DualSense.`]],
      other: [['Plug it in or pair it', `Use its cable or its own USB stick, or ${blue}. If it has a switch for X and D, X works best.`], ['Buttons mixed up?', 'Soul asks you to press each one once, and remembers it.']] }[kind];
    return [h('h2', { key: 't' }, 'Add a controller'), h('div', { key: 'k', style: 'margin-bottom:14px' }, seg([['xbox', 'Xbox'], ['play', 'PlayStation'], ['other', 'Another one']], kind, id => { s.kind = id; })), h('ol', { class: 'steps', key: 'steps' }, steps.map(([a, b]) => h('li', { key: a }, h('b', null, a), h('p', null, b)))),
      h('div', { class: 'waiting', key: 'wait', role: 'status' }, h('i', { class: 'dot busy' }), h('span', null, h('b', null, 'Then press any button on it.'), ' Soul finds it by itself.')), done];
  }
  const t = c.setup; if (t) return [h('h2', { key: 't' }, 'Show Soul the buttons'), picture(raw.id), h('p', { class: 'ask', key: 'ask', role: 'status' }, t.step < 16 ? 'Press the ' : 'Push the ', h('b', null, PARTS[t.step])), h('p', { class: 'hint', key: 'n' }, `${t.step + 1} of ${PARTS.length}`), h('div', { class: 'ends', key: 'ends' }, h('button', { class: 'button', onClick: () => c.stop() }, 'Stop'), t.step > 0 && h('button', { class: 'button', key: 'b', onClick: () => { delete t.map[--t.step]; app.change(); } }, 'One back'), h('button', { class: 'button', key: 's', onClick: () => c.learned(null) }, 'It doesn’t have this one'))];
  const sure = known(raw), all = DOES[does];
  return [h('h2', { key: 't' }, 'Your controller'), h('div', { class: 'waiting', key: 'on', role: 'status' }, h('i', { class: `dot ${sure ? 'on' : 'busy'}` }), h('span', { class: 'grow' }, h('b', null, isPlayStation(raw.id) ? 'PlayStation controller' : /xbox|xinput|045e/i.test(raw.id) ? 'Xbox controller' : 'Controller'), sure ? ' is connected. Try the buttons.' : ' is connected, but Soul doesn’t know its buttons.')),
    h('div', { class: 'padsheet', key: 'both' }, h('div', { key: 'left' }, picture(raw.id), !sure && h('button', { class: 'button main wide', key: 'teach', onClick: () => c.begin() }, 'Show Soul the buttons'),
    h('div', { class: 'row', key: 'try', style: 'margin:10px 0 14px' }, h('button', { class: 'button small', onClick: async () => { const ok = await rumble(0.8, 0.8, 350); if (!ok) app.toast('This controller can’t vibrate here.'); } }, 'Test vibration'), sure && h('button', { class: 'button small', key: 'wrong', onClick: () => c.begin() }, 'Buttons are mixed up'), mapOf(raw.id) && h('button', { class: 'button small', key: 'reset', onClick: () => { keepMap(raw.id, null); app.change(); } }, 'Forget my buttons')),
    h('label', { class: 'field', key: 'dead' }, h('span', { class: 'row' }, h('span', { class: 'grow' }, 'How far a stick moves before it counts'), `${Math.round(map.dead * 100)}%`), h('input', { type: 'range', min: 0.05, max: 0.4, step: 0.01, value: map.dead, onInput: e => app.sport.save({ dead: Number(e.target.value) }) })), h('label', { class: 'check', key: 'shake' }, h('input', { type: 'checkbox', checked: map.vibration, onChange: e => app.sport.save({ vibration: e.target.checked }) }), h('span', null, 'Vibrate in games'))),
    h('div', { key: 'right' }, h('div', { key: 'which', style: 'margin:14px 0 12px' }, seg(Object.entries(DOES).map(([id, [n]]) => [id, n]), does, id => { s.does = id; })), h('dl', { class: 'does', key: does }, all[1].map(([k, words]) => [h('dt', { key: `t${k}` }, c.name(k)), h('dd', { key: `d${k}` }, words)])), ['court', 'fight'].includes(does) && h('button', { class: 'plainlink', key: 'change', onClick: () => { close(); app.ui.sports = 'controls'; app.go('sports'); } }, 'Change the court, gym and fight buttons'))), done];
}
