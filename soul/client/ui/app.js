// The window: title bar, sidebar, workspace and inspector. It shows the core's state and asks the core to change it.
import { Band } from './instrument.js';
import { emoteKey } from './emotes.js';
import { Dj } from './dj.js';
import { boothBeat } from '../sound/booth.js';
import { REWARDS } from '../../server/layout.mjs';
import { h, draw, icon } from './dom.js';
import { Api, forApp, readInvite } from '../api.js';
import { World } from '../world/world.js';
import { Tabletop } from '../world/tabletop.js';
import { seatedAt, touchOf, hearTable } from './seated.js';
import { clouds } from '../world/textures.js';
import { pages, worldPage } from './pages.js';
import { inspector } from './inspector.js';
import { welcome } from './welcome.js';
import { letIn } from './site.js';
import { OF_A_ROOM, sheets } from './sheets.js';
import { Sport } from '../sports/sport.js';
import { Programs } from './programs.js';
import { Controller } from './controller.js';
import { Props } from './props.js'; import { Street } from './street.js'; import { Bar } from './bar.js';
import { Pin } from './pinball.js';
import { Jam } from './jam.js';
import { Premieres } from './premiere.js';
import { Club } from './club.js';
import { backingBeat } from '../sound/stage.js';
import { premiereBeat, isOn } from '../sound/premiere.js';
import { stepAt } from '../play/beat.js';
import { Counter, chosen } from '../world/pace.js';

const NAV = [['home', 'Home'], ['world', 'Studio', 1], ['sports', 'Gym & court'], ['friends', 'Friends'], ['rewards', 'Rewards'], ['files', 'Files', 2], ['board', 'Board', 2], ['projects', 'Projects', 2], ['notes', 'Notes', 2], ['history', 'History', 2], ['settings', 'Settings']];
const NAVICON = { sports: 'bolt', world: 'world', friends: 'people', rewards: 'star', files: 'folder' };
export const RANK = { visitor: 0, listener: 1, artist: 2, editor: 3, owner: 4 };
const NARROW = 1080;

let graphics;
/** Whether something other than the processor can draw 3D. Drawing it on the processor would hold up the sound. */
const hasGraphics = () => {
  if (graphics === undefined) { const g = document.createElement('canvas').getContext('webgl2', { failIfMajorPerformanceCaveat: true }); graphics = !!g && !/swiftshader|llvmpipe|software|basic render|\bwarp\b/i.test(g.getParameter(g.getExtension('WEBGL_debug_renderer_info')?.UNMASKED_RENDERER_WEBGL ?? g.RENDERER)); g?.getExtension('WEBGL_lose_context')?.loseContext(); }
  return graphics;
};

export class App {
  constructor(core, root, { kind }) {
    this.core = core; this.root = root; this.kind = kind; this.levels = {}; this.waves = new Map(); this.said = [];
    document.body.classList.toggle('plain', !hasGraphics());
    this.ui = { page: 'home', canvas: 0, past: [], ahead: [], view: hasGraphics() ? 'world' : 'plan', tab: 'session', left: true, right: true, folds: {}, sheet: null, found: '', near: null, form: {}, editing: null, busy: {}, lost: false };
    this.sport = new Sport(this); this.band = new Band(this); this.dj = new Dj(this); this.props = new Props(this); this.street = new Street(this); this.bar = new Bar(this); this.pin = new Pin(this); this.jam = new Jam(this); this.prem = new Premieres(this); this.club = new Club(this); this.programs = new Programs(this); this.pads = new Controller(this);
    document.body.classList.toggle('floating', kind === 'browser' && innerWidth > 1150 && innerHeight > 640);
    document.body.style.setProperty('--clouds', `url(${clouds(960, 540).toDataURL('image/jpeg', 0.9)})`);
  }
  get state() { return this.core.state; }
  get room() { return this.state?.room ?? null; }
  /** Whether somebody may change things in this room: anybody in the big places, artists and up in a studio. */
  get mayTouch() { return !!this.room && (this.room.studio.kind !== 'studio' || this.rank >= 2); }
  get rank() { return RANK[this.room?.studio.role] ?? 0; }
  async start() {
    const { core } = this, code = /[#&]join=([\w-]+(?:\.\d{4})?)$/.exec(location.hash)?.[1], pinned = /[#&]pin&/.test(location.hash);
    if (code) { this.ui.form = { join: code, way: 'join', pinned, came: true }; history.replaceState(null, '', location.pathname + location.search); }
    // The room is there a moment before its files are. Whoever opens another page in between stays on it.
    let shown = null, from = null; core.on('state', part => { if ('room' in part && part.room?.studio.id !== shown) { shown = part.room?.studio.id; from = this.ui.page; } });
    core.on('state', part => { if (part.me === null && this.ui.sheet) this.sheet(null); if (part.room && this.world) this.syncWorld(part.room); if ('screen' in part) this.showScreen(); if ('stage' in part && part.stage === 'in' && this.ui.form.join) { const { join, pinned: asks } = this.ui.form; this.ui.form = {}; this.useCode(join, asks); } this.change(); });
    core.on('moves', moves => { for (const m of moves) this.world?.movePerson(...m); });
    core.on('levels', levels => this.showLevels(levels));
    core.on('mouths', m => this.world?.speak(m));
    core.on('state', part => { if (part.props) this.world?.setProps(part.props); if (part.street) { this.street.heard(part.street); this.bar.listen(); } });
    core.on('programs', m => this.programs.heard(m));
    core.on('toast', m => this.toast(m.text, m.kind));
    core.on('spoke', m => this.world?.felt(m.from, m.text));
    core.on('said', m => { this.world?.felt(m.from, m.text); this.said.push({ ...m, until: Date.now() + 7000 }); this.said = this.said.slice(-4); setTimeout(() => { this.said = this.said.filter(s => s.until > Date.now()); this.change(); }, 7100); this.change(); });
    core.on('knock', m => this.toast(`${m.name} is at the door`, 'note', [['Let in', () => this.run('answer', { id: m.id, open: true })], ['Not now', () => this.run('answer', { id: m.id, open: false })]]));
    core.on('atDoor', m => this.toast(`${m.name} wants to come into your studio`, 'note', [['Let in', () => this.run('siteDo', { do: 'letin', id: m.id, yes: true })], ['Not now', () => this.run('siteDo', { do: 'letin', id: m.id, yes: false })]]));
    core.on('letIn', l => this.toast(`${l.name} let you in`, 'note', [['Go in', () => letIn(this, l)], ['Later', () => {}]]));
    core.on('asked', m => this.toast(m.what === 'stop' ? `${m.name} asks you to stop` : `${m.name} asks you to play${m.what === 'start' ? ' from the start' : ''}`));
    core.on('earned', ids => { for (const id of ids) { const r = REWARDS.find(one => one.id === id); if (r) this.toast(`Unlocked: ${r.name}`, 'note', [['See it', () => this.go('rewards')], ['Later', () => {}]]); } }); core.on('entered', where => { if (!where) { if (this.ui.page === 'world') this.go('home'); } else if (!where.same) { this.ui.editing = null; this.ui.games = false; if (this.ui.page === from) this.go('world'); this.enterWorld(); } this.change(); });
    core.on('gone', () => this.toast('The Soul window was closed. Open Soul to go on.', 'bad'));
    addEventListener('keydown', e => this.key(e, true)); addEventListener('keyup', e => this.key(e, false)); addEventListener('blur', () => this.hold(false));
    let rest = 0; addEventListener('pointermove', e => { if (!this.ui.fill || (this.sport.busy && e.clientY > 70)) return; document.body.classList.add('stir'); clearTimeout(rest); rest = setTimeout(() => document.body.classList.remove('stir'), 2600); });
    addEventListener('pointerdown', e => { if (this.ui.views && !e.target.closest?.('.views')) { this.ui.views = false; this.change(); } });
    document.addEventListener('fullscreenchange', () => { if (this.kind === 'browser' && !document.fullscreenElement && this.ui.fill === 'screen') this.full(null); });
    addEventListener('pointerdown', () => core.do('wake').catch(() => {}), { once: true });
    addEventListener('resize', () => { document.body.classList.toggle('floating', this.kind === 'browser' && innerWidth > 1150 && innerHeight > 640); this.change(); });
    document.addEventListener('visibilitychange', () => { if (this.world) this.world.paused = document.hidden || (!!this.ui.games && !this.tabletop); });
    addEventListener('dragover', e => e.preventDefault()); addEventListener('drop', e => { e.preventDefault(); if (e.dataTransfer.files.length) { if (this.dj.on) this.dj.add([...e.dataTransfer.files]); else this.upload([...e.dataTransfer.files]); } });
    if (this.kind === 'browser') addEventListener('beforeunload', e => { if (this.state?.record.on) e.preventDefault(); });
    core.on('invited', ({ link }) => this.sheet('invited', { invite: link, clicked: true }));
    this.change();
    await core.start();
    this.change(); core.lookForInvite?.(); if (code && this.kind === 'browser' && this.state.stage === 'sign-in') this.welcomeGuest(code, pinned);
  }
  /** Somebody opened an invite in their browser. On Windows their own Soul is asked for once; the browser checks with them first, and nothing happens if they don't have it. */
  async welcomeGuest(code, pinned) {
    const f = this.ui.form, agent = navigator.userAgent; f.desk = /Windows NT|Macintosh/.test(agent) && !(navigator.maxTouchPoints > 1 && /Macintosh/.test(agent)); if (/Windows NT/.test(agent)) f.app = forApp(location.origin, code.split('.')[0], pinned);
    try { f.from = await this.core.do('look', { code: code.split('.')[0] }); f.pinned = f.from.pin; } catch (error) { if (!error.offline) { f.wrong = error.message; f.app = null; } }
    this.change(); let first = true; try { first = !sessionStorage.getItem('asked app'); sessionStorage.setItem('asked app', '1'); } catch { /* then it's asked again */ }
    if (f.app && f.from && first && /Chrome\//.test(agent)) location.href = f.app;
  }
  /** Goes in with a code, and asks for its PIN if it has one. */
  async useCode(code, pinned) {
    if (pinned && !code.includes('.')) return this.sheet('invited', { invite: code, pinned });
    try { return await this.core.do('accept', { code }); } catch (error) { if (/PIN/.test(error.message)) this.sheet('invited', { invite: code, pinned: true, wrong: code.includes('.') ? error.message : '' }); else this.toast(error.message, 'bad'); return undefined; }
  }

  // Doing things -------------------------------------------------------------------------------------------------
  /** Asks the core for something and says so when it can't be done. */
  async run(name, args) { try { return await this.core.do(name, args); } catch (error) { if (error.name !== 'NotAllowedError' && error.name !== 'AbortError') this.toast(error.message, 'bad'); return undefined; } }
  go(page) { const { ui } = this; if (page === ui.page) return; ui.past.push(ui.page); ui.ahead = []; ui.page = page; this.change(); }
  step(way) { const { ui } = this, from = way < 0 ? ui.past : ui.ahead, to = way < 0 ? ui.ahead : ui.past; if (from.length) { to.push(ui.page); ui.page = from.pop(); this.change(); } }
  /** Opens a small window, or closes it with null. However one goes away, its 3D picture goes with it and whoever waits for its answer gets none. */
  sheet(name, more = {}) { const old = this.ui.sheet; this.ui.sheet = name && { ...more, name }; if (old) { old.portrait?.dispose(); old.portrait = null; const { done } = old; old.done = null; done?.(null); } this.change(); }
  enter(studio) { if (this.room?.studio.id === studio) this.go('world'); else this.run('enter', { studio }); }
  toast(text, kind = 'note', buttons = []) {
    const box = document.getElementById('toasts'), el = document.createElement('div');
    if (kind === 'bad') el.className = 'bad';
    const end = () => el.remove();
    draw(el, h('div', { class: 'row', style: 'all:unset;display:flex;gap:10px;align-items:center' }, h('span', null, text), buttons.map(([words, act]) => h('button', { class: 'button small', onClick: () => { end(); act(); } }, words))));
    box.append(el); while (box.children.length > 4) box.firstChild.remove();
    setTimeout(end, buttons.length ? 25000 : kind === 'bad' ? 8000 : 4200);
  }
  /** Before the first screen, with an invite already filled in. */
  joinAs(code) { this.ui.form = { join: code, way: 'join', known: true, came: true }; this.change(); }
  async api() { const { base, token } = await this.core.do('access'); const api = new Api(base); api.token = token; return api; }
  async upload(files) {
    if (!this.room) return this.toast('Go into a studio first.', 'bad');
    if (this.rank < 2) return this.toast('Only artists and editors can share files here.', 'bad');
    const id = this.room.studio.id, api = await this.api();
    for (const file of files) {
      this.ui.busy[file.name] = 0; this.change();
      try { await api.upload(`/studios/${id}/files?name=${encodeURIComponent(file.name)}`, file, part => { this.ui.busy[file.name] = part; this.change(); }); } catch (error) { this.toast(`${file.name}: ${error.message}`, 'bad'); }
      delete this.ui.busy[file.name]; this.change();
    }
    return undefined;
  }
  async pick(accept, many = true) { return new Promise(done => { const el = document.createElement('input'); el.type = 'file'; el.multiple = many; el.accept = accept; el.onchange = () => done([...el.files]); el.oncancel = () => done([]); el.click(); }); }
  async fetchFile(f) { const kept = this.waves.get(f.id); if (kept?.blob) return kept.blob; const blob = await (await this.api()).file(`/studios/${this.room.studio.id}/files/${f.id}`); this.waves.set(f.id, { ...this.waves.get(f.id), blob }); return blob; }
  async saveFile(blob, name) { const a = document.createElement('a'); a.href = URL.createObjectURL(blob); a.download = name; a.click(); setTimeout(() => URL.revokeObjectURL(a.href), 60000); }
  async copy(text) { try { await navigator.clipboard.writeText(text); this.toast('Copied'); } catch { this.toast('Select the text and copy it with Ctrl+C.'); } }

  // Talking ------------------------------------------------------------------------------------------------------
  hold(on, whisper = null) { if (this.holding === (on ? whisper ?? true : false)) return; if (!on && !this.holding) return; this.holding = on ? whisper ?? true : false; const { mic, settings } = this.state; if (!mic.on) { if (on) this.toast('Turn your microphone on first.'); return; } if (settings.micMode === 'open' && !whisper && !mic.whisper) return; this.run('talk', on ? { on: true, whisper } : { on: settings.micMode === 'open' }); }
  key(e, down) {
    const typing = /INPUT|TEXTAREA|SELECT/.test(e.target.tagName);
    if (e.code === 'F11' && this.kind !== 'view') { e.preventDefault(); if (down && !e.repeat) this.full(this.ui.fill === 'screen' ? null : 'screen'); return; }
    if (!(typing && down && !((this.dj.on || this.jam.on) && e.target.type === 'range')) && (this.band.key(e, down) || this.dj.key(e, down) || this.pin.key(e, down) || this.jam.key(e, down) || this.prem.key(e, down) || this.club.key(e, down))) return;
    if (down && e.code === 'Escape') { if (this.sport.active && !this.ui.sheet) this.sheet('leaveGame'); else if (this.ui.sheet) this.sheet(null); else if (this.props.open) this.props.close(); else if (this.ui.games) { this.ui.games = false; this.change(); } else if (this.ui.emoting) { this.ui.emoting = false; this.change(); } else if (this.ui.big) { this.ui.big = false; this.change(); } else if (this.ui.views) { this.ui.views = false; this.change(); } else if (this.ui.clean) this.clean(false); else if (this.ui.fill) this.full(null); return; }
    if (down && (e.ctrlKey || e.metaKey) && e.code === 'KeyK') { e.preventDefault(); this.root.querySelector('.search input')?.focus(); return; }
    if (down && !typing && !e.target.isContentEditable && !e.repeat && !e.ctrlKey && !e.metaKey && !e.altKey && !this.ui.sheet && this.filling !== null && (e.code === 'KeyF' || e.code === 'KeyH') && e.code !== this.state.settings.talkKey) { if (e.code === 'KeyH') this.clean(!this.ui.clean); else this.full(this.ui.fill ? null : 'window'); return; }
    if (down && !typing && !e.target.isContentEditable && this.room && emoteKey(this, e)) return;
    if (e.code !== (this.state?.settings.talkKey ?? 'Space') || !this.room || (typing && down) || this.ui.sheet) return;
    if (!typing) e.preventDefault();
    if (!e.repeat) this.hold(down);
  }

  // The world ----------------------------------------------------------------------------------------------------
  /** Gives the world its canvas once the page has one. */
  mount(canvas) {
    this.world?.dispose(); this.world = null;
    const flat = this.ui.view === 'plan';
    if (flat && !hasGraphics() && !this.ui.insists) { this.ui.insists = true; this.toast('No graphics card here, so this is the plan view. You can still pick 3D.'); }
    try {
      this.world = new World(canvas, {
        onMove: at => this.core.do('move', at), may: near => !!this.props.words(near), onDoor: door => this.through(door), onNear: near => { this.ui.near = near; this.props.near(near); this.jam.near(near); this.prem.near(near); this.club.near(near); this.change(); }, onPlace: place => { this.ui.place = place; this.change(); }, onPerson: id => { this.ui.person = id; this.details('people'); },
        onChoose: () => this.change(), onItem: () => { this.ui.touched = true; this.change(); }, onRemove: () => this.removeItem(), onLost: () => { this.toast('The graphics card dropped out, so here’s the plan view.', 'bad'); this.setView('plan'); },
        sounding: () => this.sounding, frames: () => this.picked, drew: now => this.drew(now), beat: () => this.beatNow(), playing: () => this.nowPlaying(), pins: (dt, near) => this.pin.step(dt, near), decks: () => this.state.booth.decks.some(d => d.track) ? this.dj.look : null, onSlow: () => { const words = this.tooSlow('here’s the plan view'); if (words) { this.toast(words); this.setView('plan'); } return !!words; } }, { flat });
      if (!flat) { this.world.setQuality(this.state.settings.quality); this.world.first = this.state.settings.look === 'eyes'; }
      this.world.sport = this.sport; this.enterWorld(); this.standAgain(); this.band.again(); this.dj.again(); this.pin.again(); this.jam.again(); this.club.again(); if (this.ui.editing) this.world.startEditing(this.ui.editing); this.sport.attach(this.world); if (this.ui.games) this.change();
    } catch (error) { if (flat) throw error; console.warn(error); this.toast('This computer can’t draw the 3D view, so here’s the plan.', 'bad'); setTimeout(() => this.setView('plan')); }
  }
  /** Whether a DAW's sound or a take is running here. */
  get sounding() { return !!this.state.music.kind || this.state.record.on || Object.values(this.levels ?? {}).some(l => l.music > 0.001); }
  /** How many pictures a second were picked in Settings, or nothing. */
  get picked() { return chosen(this.state.settings.frames, this.sounding); }
  /** A 3D view was drawn. The number in the bar is written straight there, so counting doesn't draw the page again. */
  drew(now) { if (!(this.counter ??= new Counter()).drew(now) || !this.state.settings.showFrames) return; const at = this.root.querySelector('[data-frames]'); if (at) at.textContent = this.framesText(); }
  framesText() { const n = this.counter?.value; return n ? `${n} frames/s` : ''; }
  /** Drawing too slowly makes sound stutter too. Whoever picks 3D again gets it, unless there's sound to protect: that always comes first. */
  tooSlow(instead) { const { ui, sounding } = this; if (ui.insists && !sounding) return ''; ui.insists = true; return `3D is too much for this computer${sounding ? ' while sound is running' : ''}, so ${instead}.`; }
  /** Without a graphics card, building anything in 3D can hold the whole window up for most of a minute, sound included. So with sound running it isn't even tried. */
  get tooMuch() { return !hasGraphics() && this.sounding; }
  /** Every switch gets a canvas of its own. There and back before the page is drawn again would otherwise keep the old one, and nothing would start on it. */
  setView(view) { if (view === this.ui.view && this.world) return; if (view === 'world' && !hasGraphics()) { if (this.sounding) this.toast('3D needs a graphics card while sound is running, so this stays the plan view.'); else this.toast('No graphics card here, so 3D can take a minute to open.'); if (this.sounding) { if (this.world?.flat) return; view = 'plan'; } } this.ui.view = view; ++this.ui.canvas; this.ui.flatPitch = false; this.tabletop?.dispose(); this.tabletop = null; this.world?.dispose(); this.world = null; this.change(); }
  /** Draws the room again from nothing, on a new canvas, in case the picture went wrong. You stay in your place; sound, the call and games go on. */
  refresh() {
    const { world, ui } = this, now = performance.now(); if (!world || !this.room || now - (this.refreshed ?? -9e9) < 1500) return; this.refreshed = now;
    if (!world.flat && this.tooMuch) { this.toast('Without a graphics card the room can’t be drawn again while sound is running.'); return; }
    if (world.room) { const { at, yaw, pitch, zoom, seat } = world; this.stood = { studio: this.worldOf, at: { ...at }, yaw, pitch, zoom, seat: !!seat }; }
    ++ui.canvas; ui.flatPitch = false; this.tabletop?.dispose(); this.tabletop = null; this.world.dispose(); this.world = null; this.toast('Screen refreshed.'); this.change();
  }
  /** Back to where you were before the room was drawn again. */
  standAgain() { const was = this.stood, w = this.world; this.stood = null; if (!was || !w?.room || was.studio !== this.worldOf) return; Object.assign(w.at, was.at); w.yaw = was.yaw; w.pitch = was.pitch; w.zoom = was.zoom; if (was.seat) w.use(true); else w.free(w.at); w.report(true); }
  /** What of the window the room fills: false for the usual page around it, 'window', or 'screen', and null where there's no room to show. */
  get filling() { return !this.room || this.ui.page !== 'world' || this.ui.editing ? null : this.ui.fill || false; }
  /** The room over the whole Soul window ('window') or the whole screen ('screen'), or the page as usual (null). */
  full(way) {
    const { ui } = this, was = ui.fill === 'screen'; ui.fill = way; ui.views = false; ui.side = false; if (!way) { ui.clean = false; document.body.classList.remove('stir'); }
    if (was !== (way === 'screen')) { if (this.kind === 'main') this.core.bridge?.say({ t: 'window', what: way === 'screen' ? 'full' : 'unfull' }); else if (this.kind === 'browser') (way === 'screen' ? document.documentElement.requestFullscreen?.() : document.fullscreenElement && document.exitFullscreen())?.catch(() => {}); }
    document.activeElement?.blur?.(); this.change();
  }
  /** Hides everything but the room and what you're playing. From the usual page and back to it, or from a full view and back to that. */
  clean(on) { const { ui } = this; if (on) { ui.before = ui.fill || null; if (!ui.fill) this.full('window'); ui.clean = true; ui.views = false; this.toast('Press H or Esc to bring the buttons back.'); } else { ui.clean = false; if (!ui.before) return this.full(null); } document.activeElement?.blur?.(); return this.change(); }
  /** Opens the side with this on it, also over a full view. */
  details(tab) { const { ui } = this, again = this.filling && ui.side && ui.tab === tab && tab === 'chat'; ui.tab = tab; if (this.filling) ui.side = !again; else ui.right = true; if (innerWidth <= 760) ui.panel = true; this.change(); }
  enterWorld() { if (!this.world || !this.room) return; const { studio } = this.room; this.world.enter(studio.kind, studio.layout); this.worldOf = studio.id; this.layoutOf = JSON.stringify(studio.layout); this.world.setPeople(this.room.people, this.state.me.id); this.world.setProps(this.state.props); this.street.came(); this.showScreen(); }
  syncWorld(room) { if (this.worldOf !== room.studio.id) return; const layout = JSON.stringify(room.studio.layout); if (layout !== this.layoutOf && !this.ui.editing) { this.layoutOf = layout; this.world.enter(room.studio.kind, room.studio.layout, false); this.world.free(this.world.at); } this.world.setPeople(room.people, this.state.me.id); }
  /** Asks the server for something in a game. */
  play(what, more = {}) { return this.run('play', { ...more, do: what }); }
  openGames(game) { this.ui.games = true; this.play('list'); if (game && this.state.games?.table?.game !== game) this.play('sit', { game }); this.change(); }
  /** Sits down at the 3D table when there's one to sit at, and gets up again. */
  seatTable(here) {
    const on = here && seatedAt(this) ? this.state.games.table : null, was = this.tabletop; if (was && (was.gone || was.world !== this.world || was.of !== on?.id)) { was.dispose(); this.tabletop = null; }
    if (!on || this.tabletop) return; if (this.tooMuch) { this.toast('3D needs a graphics card while sound is running, so here’s the table from above.'); this.setView('plan'); return; }
    try { this.tabletop = new Tabletop(this.world, on.game, on.view, this.state.me.id, touchOf(this)); this.tabletop.of = on.id; } catch (error) { console.warn(error); this.ui.flatTables = true; this.toast('This computer can’t draw the 3D table, so here it is from above.'); this.change(); }
  }
  through(door) { if (door && !this.room) return; if (!door) { this.band.close(); this.dj.close(); this.pin.close(); this.jam.close(); this.club.down(); } else if (door.use) this.props.use(door); else if (door.thing === 'turntable') this.dj.open(door); else if (door.thing) this.band.open(door); else if (door.game) this.openGames(door.game); else if (door.station) this.sport.near(door); else if (!door.to) { this.run('leave'); this.go('home'); } else if (door.to === 'home') { const own = this.state.studios.find(s => s.role === 'owner'); if (own) this.enter(own.id); else this.toast('Make an account to have a studio of your own.'); } else { const to = this.state.places.find(p => p.kind === door.to); if (to) this.enter(to.id); else this.toast(`This server doesn’t have ${door.words ?? 'that room'} yet.`); } }
  showScreen() { const track = this.core.screenTrack(); if (track === this.shown) return; this.shown = track; if (this.video) { this.video.pause(); this.video.srcObject = null; this.video = null; } if (track) { this.video = Object.assign(document.createElement('video'), { muted: true, autoplay: true, playsInline: true, srcObject: new MediaStream([track]) }); this.video.play().catch(() => {}); } this.world?.showVideo(this.video ?? null); this.change(); }
  startEditing() { if (!this.world) return; this.band.close(); this.dj.close(); this.pin.close(); this.jam.close(); this.ui.editing = structuredClone(this.room.studio.layout); this.ui.touched = false; this.ui.right = true; this.world.startEditing(this.ui.editing); this.change(); }
  async stopEditing(keep) { const { editing } = this.ui; if (keep) { const ok = await this.core.do('changeStudio', { id: this.room.studio.id, layout: editing }).then(() => true, error => { this.toast(error.message, 'bad'); return false; }); if (!ok) return undefined; } this.ui.editing = null; if (!this.world || !this.room) return this.change(); const layout = keep ? editing : this.room.studio.layout; this.layoutOf = JSON.stringify(layout); this.world.stopEditing(layout); this.world.setPeople(this.room.people, this.state.me.id); return this.change(); }
  redraw(change) { Object.assign(this.ui.editing, change); this.ui.touched = true; this.world?.redraw(this.ui.editing); this.change(); }
  addItem(k, f) { const { items } = this.ui.editing; if (items.length >= 120) return this.toast('That’s as much as fits.'); items.push({ k, ...(f ? { f } : {}), x: 0, z: 0.6, r: 0 }); this.redraw({}); this.world?.choose(items.length - 1); return this.change(); }
  removeItem() { const at = this.world.editing?.chosen ?? -1; if (at < 0) return; this.ui.editing.items.splice(at, 1); this.world.editing.chosen = -1; this.redraw({}); }

  /** Meters move many times a second, so they skip the rest of the page. */
  showLevels(levels) {
    this.levels = levels;
    let music = 0;
    for (const [id, l] of Object.entries(levels)) { this.world?.levels.set(id, l.voice); music = Math.max(music, l.music); }
    if (this.world) this.world.music = music;
    const wide = v => v > 0.0005 ? Math.max(0, Math.min(100, (20 * Math.log10(v) + 60) / 60 * 100)) : 0;
    for (const el of this.root.querySelectorAll('[data-level]')) { const [id, what] = el.dataset.level.split(' '), l = levels[id] ?? (id === 'me' ? levels[this.state.me?.id] : null); el.style.width = `${wide((l?.[what] ?? 0) * (what === 'voice' ? 3 : 1))}%`; }
    for (const el of this.root.querySelectorAll('[data-voice]')) el.style.boxShadow = (levels[el.dataset.voice]?.voice ?? 0) > 0.012 ? '0 0 0 2.5px var(--good)' : '';
    const at = this.root.querySelector('[data-song]'); if (at) at.textContent = this.songText();
  }
  /** Where the beat is, when something here knows: a jam, or a DAW that's playing. Otherwise the world listens for it. */
  beatNow() { const { jam } = this.state; if (jam?.playing) return stepAt(jam, Date.now() + (this.core.offset ?? 0)) / 4; const on = premiereBeat(this.state.premiere?.next, Date.now() + (this.core.offset ?? 0)); if (on !== undefined) return on; const under = this.state.club?.mic.on?.backing, late = this.club.performing ? 0 : 180, kept = under && backingBeat(under, Date.now() + (this.core.offset ?? 0) - late); if (kept !== undefined && kept !== null) return kept; const s = this.songNow(); return s?.playing && s.bpm > 30 ? s.beats : boothBeat(this.state.booth, Date.now() + (this.core.offset ?? 0) - (this.dj.on ? 0 : 250)); }
  /** What's on in this room, for the television: a name, and who or what it's from. */
  nowPlaying() { const { booth, jam, premiere } = this.state; if (isOn(premiere?.next, Date.now() + (this.core.offset ?? 0))) return [premiere.next.title, premiere.next.by.name]; if (jam?.playing) return [jam.name || 'A new beat', [...new Set(jam.parts.map(p => p.by?.name).filter(Boolean))].join(', ') || 'The Beat Room']; const on = booth.decks.filter(d => d.playing && d.track); if (on.length) return [on.map(d => d.track.name).join(' / '), booth.dj ? booth.dj.name : 'The decks']; const p = this.room?.people.find(o => o.media.daw); if (p) return [p.media.dawName || 'Music', p.name]; const b = this.room?.people.find(o => o.band); return b ? [b.name, `on the ${b.band.kind}`] : null; }
  songNow() { const t = this.room?.transport; if (!t) return null; const s = t.seconds + (t.playing ? Math.max(0, (Date.now() + (this.core.offset ?? 0) - t.at) / 1000) : 0); return { ...t, seconds: s, beats: t.beats + (s - t.seconds) * t.bpm / 60 }; }
  songText() { const s = this.songNow(); if (!s) return ''; const b = Math.max(0, s.beats); return `${s.playing ? '▶' : '■'}  ${Math.floor(b / 4) + 1}.${Math.floor(b % 4) + 1}   ${Math.floor(s.seconds / 60)}:${(s.seconds % 60).toFixed(1).padStart(4, '0')}   ${s.bpm.toFixed(1)} BPM`; }

  // Drawing the window -------------------------------------------------------------------------------------------
  change() { const near = this.ui.page === 'friends' && !!this.state?.site?.in; if (near !== !!this.watching) { this.watching = near; this.core.do('siteDo', { do: 'watch', on: near }).catch(() => {}); } if (!this.due) { this.due = true; requestAnimationFrame(() => { this.due = false; this.render(); }); } }
  render() {
    const { state, ui } = this;
    if (!state) return draw(this.root, h('div', { class: 'window' }, h('div', { class: 'empty', style: 'grid-row:3' }, h('b', null, 'Waiting for the Soul window'), 'It holds your session, and this view shows it.')));
    if (state.stage !== 'in') { this.world?.dispose(); this.world = null; return draw(this.root, h('div', { class: 'window', key: 'out', style: 'display:block' }, this.kind === 'main' && this.frameBar(), welcome(this)), ui.sheet && sheets(this)); }
    if (ui.sheet && !this.room && OF_A_ROOM.includes(ui.sheet.name)) this.sheet(null);
    const page = (NAV.find(n => n[0] === ui.page)?.[2] ?? 0) > (this.room ? this.rank >= 1 ? 2 : 1 : 0) ? 'home' : ui.page;
    const inWorld = page === 'world', fill = inWorld && !!this.filling, right = fill ? ui.side && !ui.clean : ui.right && (inWorld || page === 'files' || !!this.room);
    if (this.world) { this.seatTable(inWorld); this.world.paused = document.hidden || !inWorld || (!!ui.games && !this.tabletop); if (this.world.paused) this.world.report?.(); }
    const drawn = draw(this.root, h('div', { class: `window ${ui.left ? '' : 'no-left'} ${right ? '' : 'no-right'} ${ui.panel ? 'panel-open' : ''} ${fill ? 'fill' : ''} ${fill && ui.clean ? 'clean' : ''}`, key: 'in' },
      !fill && this.titleBar(), !fill && this.head(), !fill && h('nav', { class: 'left', key: 'left', 'aria-label': 'Soul' }, this.nav(page), this.tree()),
      h('main', { class: 'middle', key: 'middle' }, h('div', { key: 'world', style: inWorld ? 'display:contents' : 'display:none' }, this.room && worldPage(this)), !inWorld && h('div', { key: page, style: 'display:contents' }, pages[page](this))),
      h('aside', { class: 'right', key: 'right', 'aria-label': 'Details' }, right && inspector(this, page))), ui.sheet && sheets(this));
    hearTable(this); return drawn;
  }
  /** What a window needs that has no frame of its own: something to take hold of, and its three buttons. */
  handle() { const win = what => e => { if (this.kind === 'main' && !e.target.closest('button,input,.found')) this.core.bridge?.say({ t: 'window', what }); }; return { onPointerDown: win('drag'), onDblClick: win('max') }; }
  dots() { const win = what => () => this.core.bridge?.say({ t: 'window', what }); return h('div', { class: 'dots' }, h('button', { title: 'Close', 'aria-label': 'Close', onClick: win('close') }), h('button', { title: 'Minimise', 'aria-label': 'Minimise', onClick: win('min') }), h('button', { title: 'Maximise', 'aria-label': 'Maximise', onClick: win('max') })); }
  frameBar() { return h('header', { class: 'bar bare', key: 'frame', ...this.handle() }, this.dots()); }
  titleBar() {
    const { ui } = this;
    return h('header', { class: 'bar', key: 'bar', ...this.handle() },
      this.kind === 'main' && this.dots(),
      h('button', { class: 'quiet', title: 'Sidebar', onClick: () => { ui.left = !ui.left; this.change(); } }, icon('side')), h('button', { class: 'quiet', title: 'Back', disabled: !ui.past.length, onClick: () => this.step(-1) }, icon('back')), h('button', { class: 'quiet', title: 'Forward', disabled: !ui.ahead.length, onClick: () => this.step(1) }, icon('next')),
      h('div', { class: 'search' }, icon('search', 16), h('input', { placeholder: 'Search studios, people and files, or paste an invite', value: ui.found, 'aria-label': 'Search', onInput: e => { ui.found = e.target.value; this.change(); }, onKeyDown: e => { if (e.key === 'Escape') { ui.found = ''; e.target.value = ''; e.target.blur(); this.change(); } if (e.key === 'Enter') { const f = this.finds()[0]; if (f) { f[2](); ui.found = ''; e.target.value = ''; e.target.blur(); this.change(); } } } }), ui.found && this.found()),
      this.room && h('button', { class: 'quiet', title: 'Details', onClick: () => { if (innerWidth <= 760) ui.panel = !ui.panel; else ui.right = !ui.right; this.change(); } }, icon('side')),
      h('button', { class: `quiet padbutton ${this.pads.on ? 'on' : ''}`, title: this.pads.on ? 'Your controller' : 'Add a controller', 'aria-label': this.pads.on ? 'Your controller' : 'Add a controller', onClick: () => this.pads.open() }, icon('pad', 20)),
      h('button', { class: 'quiet', title: 'Your account', onClick: () => this.sheet('me') }, h('span', { class: 'face', style: `width:28px;height:28px;${faceStyle(this.state.me)}` }, this.state.me.name[0].toUpperCase())),
      this.kind === 'view' && h('button', { class: 'quiet', title: 'Open in the Soul window', onClick: () => this.core.bridge.say({ t: 'show' }) }, icon('out')));
  }
  finds() {
    const { state, ui } = this, q = ui.found.trim().toLowerCase(), has = name => name?.toLowerCase().includes(q), out = [];
    if (!q) return out;
    if (readInvite(ui.found)) { const invite = ui.found; out.push(['door', 'Join with this invite', () => this.sheet('invited', { invite })]); }
    for (const s of [...state.studios, ...state.places, ...state.open]) if (has(s.name)) out.push(['world', s.name, () => this.enter(s.id), s.here ? `${s.here} here` : '']);
    for (const f of state.friends) if (has(f.name)) out.push(['people', f.name, () => this.go('friends'), f.online ? f.status : 'Offline']);
    for (const f of state.desk?.files ?? []) if (has(f.name)) out.push(['file', f.name, () => { ui.file = f.id; this.go('files'); }, `v${f.version}`]);
    return out.slice(0, 12);
  }
  found() { const list = this.finds(); return h('div', { class: 'found tree' }, list.length ? list.map(([i, name, act, more]) => h('button', { onMouseDown: e => { e.preventDefault(); this.ui.found = ''; const input = this.root.querySelector('.search input'); input.value = ''; input.blur(); act(); this.change(); } }, h('span', { class: 'red', style: 'display:flex' }, icon(i, 16)), h('span', { class: 'cut' }, name), more && h('small', null, more))) : h('p', { class: 'hint', style: 'padding:8px' }, 'Nothing by that name.')); }
  head() {
    const { state, room } = this, { record, screen } = state, own = room?.studio.kind === 'studio';
    return h('div', { class: 'bar head', key: 'head' }, h('img', { class: 'logo', src: 'logo.svg', alt: '' }),
      h('div', { class: 'grow' }, h('b', { class: 'cut' }, room ? `Soul: ${room.studio.name}` : 'Soul'), h('small', null, h('i', { class: `dot ${state.online ? 'on' : 'busy'}` }), state.online ? room ? `Connected, ${room.people.length} ${room.people.length === 1 ? 'person' : 'people'} here` : 'Connected' : 'Reconnecting…')),
      record.on && h('b', { class: 'red' }, h('i', { class: 'dot rec' }), `Recording ${Math.floor(record.seconds / 60)}:${String(Math.floor(record.seconds % 60)).padStart(2, '0')}`),
      this.ui.editing ? [h('button', { class: 'button', key: 'x', onClick: () => this.stopEditing(false) }, 'Cancel'), h('button', { class: 'button main', key: 's', onClick: () => this.stopEditing(true) }, icon('check', 16), 'Save studio')] : room ? [
        own && this.rank >= 3 && h('button', { class: 'button', key: 'i', onClick: () => this.sheet('invite') }, icon('link', 16), 'Invite'),
        (this.rank >= 2 || !own) && h('button', { class: `button extra ${screen.mine ? 'on' : ''}`, key: 'sc', onClick: () => this.kind === 'view' ? (this.toast('Share your screen from the Soul window.'), this.core.bridge.say({ t: 'show' })) : this.run(screen.mine ? 'stopScreen' : 'shareScreen') }, icon('screen', 16), screen.mine ? 'Stop sharing' : 'Share screen'),
        this.rank >= 4 && own && this.ui.page === 'world' && h('button', { class: 'button extra', key: 'e', onClick: () => this.startEditing() }, icon('couch', 16), 'Rearrange'),
        h('button', { class: 'button main', key: 'l', onClick: () => { this.run('leave'); this.go('home'); } }, icon('door', 16), 'Leave'),
      ] : [h('button', { class: 'button', key: 'j', onClick: () => this.sheet('join') }, icon('link', 16), 'Use an invite'), !state.me.guest && h('button', { class: 'button main', key: 'n', onClick: () => this.sheet('new') }, icon('plus', 16), 'New studio')]);
  }
  nav(page) {
    const { state } = this, level = this.room ? this.rank >= 1 ? 2 : 1 : 0, asked = state.friends.filter(f => !f.accepted && !f.asked).length + (state.site?.in ? state.site.asks.length + state.site.knocks.length + state.site.let.length : 0);
    return h('div', { class: 'nav' }, NAV.filter(n => (n[2] ?? 0) <= level && (n[0] !== 'history' || this.rank >= 3) && (!['friends', 'rewards'].includes(n[0]) || !state.me.guest)).map(([id, name]) => [id === 'settings' && h('hr', { key: 'line' }), h('button', { key: id, title: name, class: page === id ? 'on' : '', 'aria-current': page === id ? 'page' : null, onClick: () => this.go(id) }, icon(NAVICON[id] ?? (id === 'projects' ? 'project' : id)), h('span', null, name), id === 'friends' && asked > 0 && h('i', { class: 'badge', style: 'font-style:normal' }, asked))]));
  }
  fold(id, name, more, ...inside) { const shut = this.ui.folds[id]; return [h('button', { key: 'f' + id, class: `fold ${shut ? 'shut' : ''}`, 'aria-expanded': shut ? 'false' : 'true', onClick: () => { this.ui.folds[id] = !shut; this.change(); } }, icon('down', 13), h('span', { class: 'cut' }, name), h('small', null, more)), !shut && h('div', { class: 'in', key: 'i' + id }, inside)]; }
  tree() {
    const { state, room, ui } = this;
    if (!room) return h('div', { class: 'tree' }, h('hr', { style: 'border:0;border-top:1px solid var(--line);margin:12px 4px' }), this.fold('mine', 'My studios', state.studios.length, state.studios.map(s => h('button', { key: s.id, onClick: () => this.enter(s.id) }, icon('door', 15), h('span', { class: 'cut' }, s.name), s.here > 0 && h('small', null, s.here)))), this.fold('places', 'Places', state.places.length, state.places.map(s => h('button', { key: s.id, onClick: () => this.enter(s.id) }, icon('world', 15), h('span', { class: 'cut' }, s.name), s.here > 0 && h('small', null, s.here)))));
    const files = newest(state.desk?.files ?? []), show = f => h('button', { key: f.id, class: ui.file === f.id && ui.page === 'files' ? 'chosen' : '', onClick: () => { ui.file = f.id; this.go('files'); this.change(); } }, icon(f.kind === 'take' ? 'mic' : f.kind === 'other' ? 'file' : 'sound', 15), h('span', { class: 'cut' }, f.name)), of = kind => files.filter(f => kind.includes(f.kind));
    return h('div', { class: 'tree' }, h('hr', { style: 'border:0;border-top:1px solid var(--line);margin:12px 4px' }),
      this.fold('here', 'Here now', room.people.length, room.people.map(p => h('button', { key: p.id, onClick: () => { ui.tab = 'people'; ui.person = p.id; ui.right = true; this.change(); } }, h('i', { class: `dot ${p.status === 'Do not disturb' ? 'rec' : p.status === 'Available' ? 'on' : 'busy'}`, style: 'margin:0 3px' }), h('span', { class: 'cut' }, p.name), p.media.mic && h('span', { style: 'margin-left:auto;display:flex' }, icon('mic', 13)), p.media.daw && h('span', { style: 'display:flex' }, icon('wave', 13))))),
      this.rank >= 1 && [['takes', 'Takes', ['take']], ['sounds', 'Sounds', ['sound', 'midi']], ['others', 'Other files', ['other']]].map(([id, name, kind]) => this.fold(id, name, of(kind).length, of(kind).slice(0, 30).map(show))));
  }
}
/** The newest version of each file. */
export function newest(files) { const seen = new Set(); return files.filter(f => !seen.has(f.name) && seen.add(f.name)); }
export const faceStyle = p => { const c = p?.avatar?.top ?? ['#d93848', '#4f8f86', '#7a6bd0', '#c98a3c', '#4c78b5', '#a35478'][[...p?.id ?? 'x'].reduce((n, x) => n + x.charCodeAt(0), 0) % 6]; const n = parseInt(c.slice(1), 16), light = ((n >> 16) * 299 + ((n >> 8) & 255) * 587 + (n & 255) * 114) / 1000; return `background:${c};color:${light > 150 ? '#1c242a' : '#fff'}`; };
export const face = p => h('span', { class: 'face', style: faceStyle(p), 'data-voice': p.id }, p.name[0].toUpperCase());
