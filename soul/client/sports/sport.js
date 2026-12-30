// Joins the gym and the court to Soul's window: what's pressed, what the server says, and what's shown over the room.
import { h, draw, icon } from '../ui/dom.js';
import { Input, keyName, padName } from './input.js';
import { Game, SIDES } from './view.js';
import { STATIONPOSE } from './moves.js';
import { Fights } from '../fights/fight.js';

const KEPT = 'soul sports controls', { min, max, PI, sin, cos } = Math, clamp = (v, a = 0, b = 1) => min(b, max(a, v));
const kept = () => { try { return JSON.parse(localStorage.getItem(KEPT) ?? '{}'); } catch { return {}; } };
const WORD = { green: 'Green', early: 'Early', late: 'Late', 'very early': 'Too early', 'very late': 'Too late', missed: 'Missed' };
const DUNKS = { one: 'One hand', two: 'Two hands', tomahawk: 'Tomahawk', windmill: 'Windmill', reverse: 'Reverse', spin: 'Three-sixty' }, DUNKED = { tomahawk: 'threw down a tomahawk', windmill: 'threw down a windmill', reverse: 'dunked it backwards', spin: 'spun all the way round and dunked it' };
const clock = s => `${Math.floor(s / 60)}:${String(Math.floor(s % 60)).padStart(2, '0')}`;

export class Sport {
  constructor(app) {
    this.app = app; this.page = null; this.game = null; this.lobby = null; this.looking = null; this.over = null; this.workout = null; this.done = null; this.pick = null; this.form = { size: 1, court: 'half', target: 11, minutes: 5, ranked: false, bots: true, kind: 'match', word: 'HORSE' }; this.sent = { at: 0 }; this.feed = [];
    this.input = new Input({ saved: kept(), press: (...a) => this.press(...a), ready: () => this.active && !app.ui.sheet && app.ui.page === 'world' && !document.hidden });
    this.hud = document.createElement('div'); this.hud.className = 'hud'; this.hud.key = 'hud'; this.top = document.createElement('div'); this.canvas = document.createElement('canvas'); this.canvas.className = 'gauge'; this.hud.append(this.top, this.canvas);
    this.fight = new Fights(this); const { core } = app; core.on('game', m => this.heard(m)); core.on('gym', m => this.trained(m)); core.on('sports', m => this.news(m));
    core.on('entered', () => { this.end(); this.lobby = this.looking = this.over = this.pick = this.done = null; if (this.here) this.load(); this.fight.hello(); });
    core.on('state', part => { if ('room' in part && !part.room) { this.end(); this.lobby = this.looking = this.over = null; } if (part.stage === 'in') this.load(); });
  }
  get here() { const k = this.app.room?.studio.kind; return k === 'gym' || k === 'court' || k === 'alley' || k === 'dojo' ? k : null; }
  /** Whether the room's keys belong to a game or a workout just now. */
  get active() { return !!(this.game && !this.game.watching) || !!this.workout || this.fight.mine; }
  get busy() { return !!this.game || !!this.workout || this.fight.mine; }
  get remote() { return this.app.kind === 'view'; }
  say(m) { this.app.core.do('game', m).catch(() => {}); }
  async call(method, where = '', body) { return this.app.core.do('sports', { method, where, body }); }
  async load() { if (this.loading) { this.again = true; return; } this.loading = true; try { this.page = await this.call('GET'); } catch { /* it's asked for again when it matters */ } this.loading = false; if (this.again) { this.again = false; this.load(); } this.app.change(); }
  /** Asks for something, says so if it can't be done, and gets the page again. */
  async ask(method, where, body) { try { const r = await this.call(method, where, body); this.load(); return r; } catch (error) { this.app.toast(error.message, 'bad'); return null; } }
  save(more) { this.input.set({ ...this.input.map, ...more }); localStorage.setItem(KEPT, JSON.stringify(this.input.map)); this.app.change(); }

  // News ---------------------------------------------------------------------------------------------------------
  news(m) {
    const { app } = this;
    if (m.what === 'xp' && m.level) app.toast(`Level ${m.level}`); if (m.what === 'badge') app.toast(`Badge: ${m.badge}, ${m.tier}`); if (m.what === 'challenge') app.toast(`Challenge done: ${m.name}`);
    if (m.what === 'team') app.toast(`${m.from} asked you to join ${m.name}`, 'note', [['Teams', () => { app.ui.sports = 'teams'; app.go('sports'); }]]); if (m.what === 'bracket') { app.toast(`${m.name}: the bracket moved on`, 'note', [['See it', () => { app.ui.sports = 'tournaments'; app.ui.cup = m.tournament; app.go('sports'); this.openCup(m.tournament); }]]); if (app.ui.cup === m.tournament) this.openCup(m.tournament); }
    if (m.what === 'off') app.toast(`${m.name} was called off`); if (m.what === 'champion') app.toast(m.place === 1 ? `You won ${m.name}!` : `${m.champion ?? 'Somebody'} won ${m.name}`);
    clearTimeout(this.soon); this.soon = setTimeout(() => this.load(), 400);
  }
  async openCup(id) { this.app.ui.cup = id; this.cup = id ? await this.call('GET', `/tournaments/${id}`).catch(error => { this.app.toast(error.message, 'bad'); return null; }) : null; this.app.change(); }
  heard(m) {
    const { app } = this; if (m.what === 'fight') { this.fight.heard(m); return; }
    if (m.what === 'tick') { if (!this.game) return; this.game.hear(m); for (const e of m.e ?? []) this.happened(e); return; }
    if (m.what === 'lobby') { this.lobby = m.game; this.looking = null; }
    if (m.what === 'looking') this.looking = m.on ? Date.now() : null;
    if (m.what === 'start') { this.lobby = this.looking = this.over = null; this.begin(m); }
    if (m.what === 'cast') this.game?.cast(m, this.game.mode);
    if (m.what === 'left') { this.end(); this.lobby = null; this.load(); }
    if (m.what === 'over') { this.over = { ...m, team: this.game?.team, watching: this.game?.watching, names: new Map([...this.game?.players.values() ?? []].map(p => [p.id, p.name])), horse: this.game?.last?.horse }; this.end(); this.load(); }
    app.change();
  }
  begin(m) {
    const { app } = this; this.end(); if (!app.world) { this.waiting = m; return; }
    this.info = m.game; this.watching = !!m.watching; this.game = new Game({ me: app.state.me.id, people: app.room.people, world: app.world, watching: !!m.watching, attrs: this.page?.attrs }); this.game.cast(m, m.game.mode === 'shootaround' ? 'free' : m.game.mode);
    this.feed = []; this.big = null; app.world.stand(); app.world.keys.clear(); app.world.path = null; app.world.sport = this; app.world.canvas.focus({ preventScroll: true }); app.change();
  }
  /** The view was made again, in 3D or as a plan: whatever was on goes on in it. */
  attach(world) {
    world.sport = this; this.fight.attach(world);
    if (this.waiting) { const m = this.waiting; this.waiting = null; this.begin(m); return; }
    const g = this.game; if (g) { const players = [...g.players.values()].map(p => ({ id: p.id, name: p.name, team: p.team })); g.players.clear(); g.balls = []; g.world = world; g.eye = null; g.aimed = false; g.cast({ court: g.court, players, looks: g.looks }, g.mode); }
    if (this.workout) this.stepOn(this.workout.spot);
  }
  end() { this.fight.end(); this.game?.dispose(); this.game = null; this.input.letGo(); if (this.workout) this.stopWorkout(); draw(this.top); this.canvas.width = this.canvas.width; this.app.world?.room?.board?.(); }
  happened(e) {
    const g = this.game, me = this.app.state.me.id, who = id => id === me ? 'You' : g.players.get(id)?.name ?? 'Somebody', say = text => { this.feed.push({ text, until: performance.now() + 3600 }); this.feed = this.feed.slice(-4); }, big = (text, kind = '') => { this.big = { text, kind, until: performance.now() + 1100 }; };
    if (e.what === 'shot' && e.id === me) { big(WORD[e.grade] ?? e.grade, e.grade === 'green' ? 'good' : ''); this.result = { grade: e.grade, off: e.off, green: e.green, contest: e.contest }; if (e.contest > 0.3) this.big.more = e.contest > 0.6 ? 'Smothered' : 'Contested'; if (e.grade === 'green') this.input.shake(0.25, 0.7, 90); }
    if (e.what === 'oop' && e.id === me) big('Alley-oop', 'good');
    if (e.what === 'score') { say(`${who(e.id)} ${{ dunk: DUNKED[e.style] ?? 'dunked it', layup: 'laid it in', oop: 'finished the lob' }[e.shot] ?? (e.points === 3 ? 'hit a three' : 'scored')}${e.assist ? `, ${who(e.assist)} with the assist` : ''}`); if (e.id === me && e.shot === 'dunk') big(DUNKS[e.style] ?? 'Dunk', 'good'); if (e.id === me) this.input.shake(e.shot === 'dunk' || e.shot === 'oop' ? 1 : 0.4, 0.5, e.shot === 'dunk' ? 260 : 120); }
    if (e.what === 'block') { say(`${who(e.id)} blocked ${e.on ? who(e.on).toLowerCase() === 'you' ? 'you' : who(e.on) : 'it'}`); if (e.id === me || e.on === me) this.input.shake(0.9, 0.4, 160); if (e.id === me) big('Blocked', 'good'); }
    if (e.what === 'steal') { say(`${who(e.id)} took it away`); if (e.id === me) big('Steal', 'good'); if (e.id === me || e.from === me) this.input.shake(0.5, 0.5, 110); }
    if (e.what === 'shaken') { if (e.by === me) big('Shaken', 'good'); if (e.id === me) { big('Lost your feet', 'bad'); this.input.shake(0.7, 0.2, 200); } }
    if (e.what === 'poster') { say(`${who(e.id)} dunked on ${who(e.on) === 'You' ? 'you' : who(e.on)}`); if (e.id === me) big('Poster', 'good'); if (e.on === me) { big('Dunked on', 'bad'); this.input.shake(1, 0.6, 320); } }
    if (e.what === 'rebound' && e.id === me) say('You got the rebound'); if (e.what === 'shot clock') big('Shot clock', 'bad'); if (e.what === 'clear' && e.id === me) big('Take it out past the arc', 'bad'); if (e.what === 'overtime') big('Overtime');
    if (e.what === 'letter') say(`${who(e.id)}: ${e.letters}`); if (e.what === 'turn' && e.id === me) big(e.set ? 'Your shot to set' : 'Match it'); if (e.what === 'too slow') say(`${who(e.id)} took too long`);
  }

  // What's pressed -----------------------------------------------------------------------------------------------
  press(actions, down, info = {}) {
    if (this.fight.mine) { this.fight.press(actions, down); return; } if (this.workout) { this.rep(actions, down); return; }
    const g = this.game; if (!g || g.watching) return;
    const ball = g.hasBall, lobbed = g.last?.b.some(b => b[3] === 'lob'), act = (what, more = {}) => this.say({ do: 'act', act: what, ...more });
    if (!down) { if (actions.includes('shoot')) { const held = g.letGo(); if (held !== null) act('release', { held }); } return; }
    const has = a => actions.includes(a), side = info.flick ? info.side : this.side();
    if (has('shoot') && (ball || lobbed)) { const lob = g.meter?.shot === 'oop', ready = g.windUp(this.input.on('sprint')); if (ready || g.last?.clear) act('shoot', lob && ready ? { held: g.letGo() } : {}); return; }
    if (ball) {
      if (has('pass') || has('lob')) { const w = info.x !== undefined ? info : this.want(); act(has('pass') ? 'pass' : 'lob', { x: w.x, z: w.z }); return; }
      for (const kind of ['crossover', 'behind', 'spin', 'stepback', 'hesitation']) if (has(kind)) { act('move', { kind, side: this.sideOf(side) }); return; }
      return;
    }
    if (has('jump')) act('jump'); else if (has('steal')) act('steal');
  }
  side() { return this.input.way().x < -0.2 ? -1 : 1; }
  /** Right on the screen is right or left of the player, depending on which way they face. The server's positive side is their left. */
  sideOf(screen) { const g = this.game, one = g.players.get(g.me); if (!one) return screen; const { right } = g.ways(this.camera), dot = (right.x * cos(one.a) - right.z * sin(one.a)) * screen; return dot >= 0 ? 1 : -1; }
  get camera() { return this.input.map.camera === 'side' || (this.info?.court === 'full' && this.input.map.camera !== 'always behind') ? 'side' : 'behind'; }
  want() { const { x, y } = this.input.way(), { up, right } = this.game.ways(this.camera); return { x: up.x * y + right.x * x, z: up.z * y + right.z * x, sprint: this.input.on('sprint'), guard: this.input.on('guard') && !this.game.hasBall }; }
  pointer(e, down) { const g = this.game; let info = {}; if (down && g && !g.watching && this.app.world) { const p = this.app.world.floorAt(e), m = g.mine; if (p && m) info = { x: p.x - m[1], z: p.z - m[3] }; } this.input.mouse(e, down, info); }

  // The room's own frame -----------------------------------------------------------------------------------------
  /** The part of the hall a game is on, for the plan: it fills the view. */
  get part() { return this.fight.part ?? this.court; }
  get court() { return this.game && this.app.world?.flat ? this.game.court === 'half' ? [-2.4, -8.1, 15.6, 8.1] : [-15.6, -8.1, 15.6, 8.1] : null; }
  hides(id, p) { return this.fight.hides(id, p) || !!this.game && (!!this.part || this.game.players.has(id) || (Math.abs(p.x) < 14.3 && Math.abs(p.z) < 7.8)); }
  step(dt) {
    const pad = this.input.poll(), { app } = this; if (pad && this.active && this.input.with === 'pad' && pad.buttons[9]?.pressed && !this.paused) { this.paused = true; app.sheet('leaveGame'); } if (!pad?.buttons[9]?.pressed) this.paused = false;
    // Beside a DAW or a recording, drawing gives way to sound.
    app.world.rate = app.state.music.kind || app.state.record.on ? 30 : undefined;
    if (this.fight.mine) { this.fight.step(dt); return; } if (this.workout) { this.lift(dt); return; }
    const g = this.game; if (!g) return;
    const want = g.watching ? { x: 0, z: 0 } : this.want(), now = performance.now();
    if (!g.watching) { const s = this.sent, moved = Math.abs((s.x ?? 9) - want.x) + Math.abs((s.z ?? 9) - want.z) > 0.04 || s.sprint !== want.sprint || s.guard !== want.guard; if ((moved && now - s.at > 40) || now - s.at > 1000) { this.sent = { ...want, at: now }; this.say({ do: 'input', ...want }); } }
    g.quiet = !this.input.map.sounds; g.step(dt, want); this.show(now);
  }
  /** While you walk about: a fight going on beside you. */
  beside(dt) { this.fight.beside(dt); }
  look(camera, dt) {
    if (this.fight.mine) { this.fight.look(camera, dt); return; }
    if (this.game) { this.game.camera(camera, dt, this.camera); return; }
    const { at } = this.workout.spot, s = sin(at.a), c = cos(at.a), front = this.workout.station === 'treadmill' || this.workout.station === 'bike' ? -1 : 1, side = at.x > 0 ? -1 : 1;
    camera.position.set(at.x + s * 2.1 * front + c * 1.7 * side, 1.75, at.z + c * 2.1 * front - s * 1.7 * side); camera.lookAt(at.x, 0.95, at.z);
  }
  flat(g, X, Y, s) { this.fight.bout?.flat(g, X, Y, s); this.game?.flat(g, X, Y, s); }

  // Over the game ------------------------------------------------------------------------------------------------
  show(now) {
    const g = this.game, s = g.last; if (!s) return;
    this.feed = this.feed.filter(f => f.until > now); if (this.big?.until < now) this.big = null;
    const colours = [0, 1].map(t => g.looks?.[t]?.main ?? SIDES[t].main), me = g.mine, match = g.mode === 'match', key = [s.score, Math.ceil(s.clock), s.shot, s.phase, Math.ceil(s.wait), s.clear, s.off, s.period, me?.[5] >> 2, me?.[8], this.big?.text, this.big?.more, g.meter?.shot === 'oop' && !g.meter.let, this.feed.map(f => f.text), s.horse && [s.horse.letters, s.horse.turn, s.horse.left], this.input.with, this.input.padId].flat(3).map(v => typeof v === 'object' ? JSON.stringify(v) : v).join('|');
    if (key !== this.shown) {
      this.shown = key; const name = id => id === g.me ? 'You' : g.players.get(id)?.name ?? '';
      draw(this.top,
        match && h('div', { class: 'courtscore', key: 'score' }, [0, 1].map(t => h('span', { key: t, class: s.off === t ? 'has' : '', style: `--side:${colours[t]}` }, h('small', null, !g.watching && t === g.team ? 'Your side' : t ? 'Away' : 'Home'), h('b', null, s.score[t]))), h('em', null, h('b', null, clock(s.clock)), h('small', { class: s.shot <= 5 ? 'hot' : '' }, `${s.shot}`))),
        s.horse && h('div', { class: 'courtscore horse', key: 'horse' }, Object.entries(s.horse.letters).map(([id, n]) => h('span', { key: id, class: id === s.horse.turn ? 'has' : '', style: '--side:#d93848' }, h('small', null, name(id)), h('b', null, [...s.horse.word].map((c, i) => h('i', { class: i < n ? 'on' : '' }, c))))), h('em', null, h('b', null, s.horse.left), h('small', null, s.horse.spot ? 'match it' : 'set a shot'))),
        s.phase === 'ready' && h('div', { class: 'big', key: 'wait' }, Math.max(1, Math.ceil(s.wait))), this.big && h('div', { class: `big ${this.big.kind}`, key: 'big' }, this.big.text, this.big.more && h('small', null, this.big.more)), g.meter?.shot === 'oop' && !g.meter.let && h('div', { class: 'note', key: 'oop' }, `Press ${this.input.with === 'pad' ? padName(this.input.map.pad.shoot, this.input.padId) : keyName(this.input.map.keys.shoot)} when the ring closes`),
        s.clear && me?.[8] && h('div', { class: 'note', key: 'clear' }, 'Take it out past the arc'), h('div', { class: 'feed', key: 'feed' }, this.feed.map(f => h('p', { key: f.text + f.until }, f.text))),
        me && !g.watching && h('div', { class: 'wind', key: 'wind' }, h('i', { style: `width:${me[5]}%` })), !g.watching && h('div', { class: 'keys', key: 'keys' }, this.hints(me?.[8]).map(([k, w]) => h('span', null, h('kbd', null, k), w))));
      if (match) this.app.world.room?.board?.(String(s.score[0]), String(s.score[1]), clock(s.clock), colours[0], colours[1]);
    }
    this.gauge(now);
  }
  hints(ball) { const { map, padId } = this.input, pad = this.input.with === 'pad', name = a => pad ? padName(map.pad[a], padId) : keyName(map.keys[a]); return ball ? [[name('shoot'), 'Shoot'], ...(this.info?.size > 1 ? [[name('pass'), 'Pass'], [name('lob'), 'Lob']] : []), [pad && map.flicks ? 'Right stick' : ['crossover', 'behind', 'spin'].map(name).join(' '), 'Dribble'], [name('sprint'), 'Sprint']] : this.game?.mode === 'free' || this.game?.mode === 'horse' ? [[name('sprint'), 'Sprint']] : [[name('jump'), 'Jump'], [name('steal'), 'Steal'], [name('guard'), 'Guard'], [name('sprint'), 'Sprint']]; }
  /** The shot meters. A jump shot is a fader riding up to nought, a layup a needle, a dunk a ring closing. */
  gauge(now) {
    const c = this.canvas, m = this.game?.meter, g = c.getContext('2d'); if (!m) { if (c.drawn) { g.clearRect(0, 0, c.width, c.height); c.drawn = false; } return; }
    const w = 150, t = 210, s = min(devicePixelRatio, 2); if (c.width !== w * s) { c.width = w * s; c.height = t * s; } c.drawn = true; g.setTransform(s, 0, 0, s, 0, 0); g.clearRect(0, 0, w, t);
    const u = clamp(((m.let ?? now) - m.at) / m.ideal, 0, 1.5), win = this.game.green / m.ideal, tone = m.let && this.result ? this.result.grade === 'green' ? '#63d6a2' : '#f0b34a' : '#f2f5f7'; g.lineCap = 'round';
    if (m.shot === 'jump') {
      const y = v => 190 - v * 140, x = 75; g.fillStyle = 'rgba(16,22,27,.78)'; g.beginPath(); g.roundRect(x - 23, 6, 46, 198, 12); g.fill(); g.strokeStyle = 'rgba(226,238,248,.3)'; g.lineWidth = 1; g.stroke();
      for (let i = 0; i <= 10; ++i) { g.fillStyle = 'rgba(226,238,248,.35)'; g.fillRect(x - 17, y(i / 10), 7, 1); g.fillRect(x + 10, y(i / 10), 7, 1); } g.fillStyle = '#0a0d10'; g.fillRect(x - 3, 14, 6, 182);
      g.fillStyle = '#63d6a2'; g.fillRect(x - 19, y(1 + win), 38, max(3, y(1 - win) - y(1 + win))); const k = y(u); g.fillStyle = tone; g.beginPath(); g.roundRect(x - 16, k - 7, 32, 14, 3); g.fill(); g.fillStyle = '#d93848'; g.fillRect(x - 16, k - 1, 32, 2);
    } else if (m.shot === 'layup') {
      const x = 75, y = 130, r = 58, a = v => PI * 1.18 + v / 1.35 * PI * 0.64; g.fillStyle = 'rgba(16,22,27,.78)'; g.beginPath(); g.roundRect(4, 52, 142, 98, 12); g.fill(); g.lineWidth = 7; g.strokeStyle = 'rgba(226,238,248,.25)'; g.beginPath(); g.arc(x, y, r, a(0), a(1.35)); g.stroke(); g.strokeStyle = '#63d6a2'; g.lineCap = 'butt'; g.beginPath(); g.arc(x, y, r, a(1 - win), a(1 + win)); g.stroke();
      const q = a(min(1.35, u)); g.lineCap = 'round'; g.lineWidth = 3; g.strokeStyle = tone; g.beginPath(); g.moveTo(x, y); g.lineTo(x + cos(q) * r, y + sin(q) * r); g.stroke(); g.fillStyle = '#d93848'; g.beginPath(); g.arc(x, y, 5, 0, 7); g.fill();
    } else {
      const x = 75, y = 105, r = 24, from = 68; g.fillStyle = 'rgba(16,22,27,.6)'; g.beginPath(); g.arc(x, y, 72, 0, 7); g.fill(); g.strokeStyle = '#63d6a2'; g.lineWidth = max(4, win * (from - r) * 2); g.beginPath(); g.arc(x, y, r, 0, 7); g.stroke(); g.strokeStyle = tone; g.lineWidth = 4; g.beginPath(); g.arc(x, y, max(4, from - (from - r) * u), 0, 7); g.stroke();
    }
  }

  // The gym ------------------------------------------------------------------------------------------------------
  near(door) { this.pick = this.done = null; const taken = this.app.room.people.some(p => p.id !== this.app.state.me.id && p.pose >= 6 && Math.hypot(p.x - door.at.x, p.z - door.at.z) < 0.7); if (taken) { this.app.toast('Somebody’s on it. There’s another one.'); return; } this.pick = door; this.app.change(); }
  startWorkout(level) { if (!this.pick) return; this.level = level; this.app.core.do('gym', { do: 'start', station: this.pick.station, level }).catch(() => {}); this.done = null; }
  stepOn(spot) { const { world } = this.app; if (!world || !spot) return; world.stand(); world.keys.clear(); world.path = null; Object.assign(world.at, { x: spot.at.x, z: spot.at.z, a: spot.at.a, y: 0 }); world.pose = STATIONPOSE[spot.station]; world.sport = this; world.report(true); }
  trained(m) {
    const { app } = this;
    if (m.what === 'start') { const spot = this.pick ?? this.spot; if (!spot || !app.world) { app.core.do('gym', { do: 'stop' }).catch(() => {}); return; } this.spot = spot; this.pick = null; this.workout = { ...m, spot, t0: performance.now(), next: 0, marks: [], down: 0, phase: 0, target: 0, counts: { perfect: 0, good: 0, missed: 0, wrong: 0 } }; this.stepOn(spot); app.world.canvas.focus({ preventScroll: true }); }
    if (m.what === 'hit' && this.workout) { const w = this.workout; w.word = { text: { perfect: 'Perfect', good: 'Good', early: 'Early', wrong: 'Other one' }[m.grade], kind: m.grade, until: performance.now() + 420 }; if (m.beat !== undefined) { w.marks[m.beat] = m.grade; w.counts[m.grade]++; w.next = max(w.next, m.beat + 1); } else w.counts.wrong++; if (m.grade === 'perfect') this.input.shake(0.15, 0.45, 55); return; }
    if (m.what === 'done') { this.done = { ...m, spot: this.spot, station: this.workout?.station }; this.leaveMachine(); this.load(); }
    app.change();
  }
  rep(actions, down) {
    const w = this.workout, t = performance.now() - w.t0, lift = w.beats[0].key === 'press', hit = key => { this.app.core.do('gym', { do: 'hit', key, at: t }).catch(() => {}); };
    if (lift) { if (!actions.includes('press')) return; w.target = down ? 1 : 0; hit(down ? 'press' : 'let go'); return; }
    if (!down) return; if (actions.includes('stepLeft') || actions.includes('left')) { hit('left'); w.foot = 0; w.target += PI; } else if (actions.includes('stepRight') || actions.includes('right')) { hit('right'); w.foot = 1; w.target += PI; }
  }
  lift(dt) {
    const w = this.workout, now = performance.now(), t = now - w.t0, avatar = this.app.world.people.get(this.app.state.me.id)?.avatar;
    if (w.beats[0].key === 'press') w.down += (w.target - w.down) * (1 - Math.exp(-dt * 6.5)); else { w.target = max(w.target, 0); const behind = w.target - w.phase; w.phase += min(behind, dt * (4 + behind * 5)); }
    if (avatar) avatar.drive = { down: w.down, phase: w.phase, tired: clamp(t / w.ends) };
    while (w.beats[w.next] && t - w.beats[w.next].at > w.window.good + 60) { w.marks[w.next++] ??= 'missed'; w.counts.missed++; }
    if (t > w.ends + 120 && now - (w.asked ?? 0) > 1200) { w.asked = now; w.tries = (w.tries ?? 0) + 1; if (w.tries > 4) this.leaveMachine(); else this.app.core.do('gym', { do: 'finish' }).catch(() => {}); }
    this.tape(t, now);
  }
  /** The moments of a workout run past a playhead, like clips on a timeline. */
  tape(t, now) {
    const c = this.canvas, wide = min(760, (this.hud.clientWidth || 700) - 40), tall = 118, s = min(devicePixelRatio, 2), w = this.workout; if (c.width !== Math.round(wide * s) || c.height !== tall * s) { c.width = Math.round(wide * s); c.height = tall * s; c.style.width = `${wide}px`; } c.classList.add('tape'); c.drawn = true;
    const g = c.getContext('2d'), head = wide * 0.24, px = 0.2, X = at => head + (at - t) * px, lift = w.beats[0].key === 'press', tone = { perfect: '#63d6a2', good: '#c9dbe6', missed: '#5a4046' }; g.setTransform(s, 0, 0, s, 0, 0); g.clearRect(0, 0, wide, tall); g.fillStyle = 'rgba(16,22,27,.8)'; g.beginPath(); g.roundRect(0, 0, wide, tall, 14); g.fill(); g.save(); g.clip();
    g.fillStyle = 'rgba(99,214,162,.13)'; g.fillRect(head - w.window.good * px, 0, w.window.good * 2 * px, tall); g.fillStyle = 'rgba(99,214,162,.3)'; g.fillRect(head - w.window.perfect * px, 0, w.window.perfect * 2 * px, tall);
    w.beats.forEach((b, i) => { const x = X(b.at); if (x < -260 || x > wide + 20) return; const mark = w.marks[i];
      if (lift) { if (b.key === 'press') { const end = X(w.beats[i + 1].at); g.fillStyle = mark ? tone[mark] : '#a82a38'; g.globalAlpha = 0.5; g.beginPath(); g.roundRect(x, 34, end - x, 50, 7); g.fill(); g.globalAlpha = 1; } g.fillStyle = mark ? tone[mark] : '#ff7c88'; g.beginPath(); g.roundRect(x - 3, 28, 6, 62, 3); g.fill(); }
      else { g.fillStyle = mark ? tone[mark] : b.key === 'left' ? '#d93848' : '#a9c4d6'; g.beginPath(); g.roundRect(x - 9, b.key === 'left' ? 20 : 66, 18, 32, 6); g.fill(); } });
    g.fillStyle = '#fff'; g.fillRect(head - 1, 0, 2, tall); g.restore(); g.font = '600 12px Inter, system-ui'; g.textBaseline = 'middle'; g.textAlign = 'left'; g.fillStyle = '#b4bfc8'; const { map, padId } = this.input, pad = this.input.with === 'pad', name = a => pad ? padName(map.pad[a], padId) : keyName(map.keys[a]);
    if (lift) g.fillText(`Hold ${name('press')} through each block`, 12, 14); else { g.fillText(name('stepLeft'), 12, 36); g.fillText(name('stepRight'), 12, 82); }
    g.textAlign = 'right'; g.fillText(`${w.counts.perfect} perfect   ${w.counts.good} good   ${w.counts.missed + w.counts.wrong} off`, wide - 12, tall - 13); if (t < w.beats[0].at - 200) { g.textAlign = 'center'; g.font = '700 30px Inter, system-ui'; g.fillStyle = '#fff'; g.fillText(String(Math.ceil((w.beats[0].at - t) / 1000)), wide / 2, tall / 2); } if (w.word?.until > now) { g.textAlign = 'center'; g.font = '700 22px Inter, system-ui'; g.fillStyle = w.word.kind === 'perfect' ? '#63d6a2' : w.word.kind === 'good' ? '#fff' : '#ff9ba4'; g.fillText(w.word.text, head, lift ? 104 : 59); }
  }
  leaveMachine() { const { world, state } = this.app; this.workout = null; this.canvas.classList.remove('tape'); this.canvas.style.width = ''; const c = this.canvas; c.getContext('2d').clearRect(0, 0, c.width, c.height); c.width = 1; if (world) { const a = world.people.get(state.me.id)?.avatar; if (a) a.drive = null; world.pose = 0; if (this.spot) Object.assign(world.at, { x: this.spot.x, z: this.spot.z }); world.free(world.at); world.report(true); } this.app.change(); }
  stopWorkout() { this.app.core.do('gym', { do: 'stop' }).catch(() => {}); this.leaveMachine(); }
  quit() { if (this.fight.mine) this.fight.quit(); else if (this.workout) this.stopWorkout(); else if (this.game?.watching) { this.say({ do: 'stop watching' }); this.end(); this.app.change(); } else this.say({ do: 'quit' }); }

  // The board: what's on offer in the room -----------------------------------------------------------------------
  board() {
    const { app } = this, go = (words, act, more = '') => h('button', { class: `button ${more}`, key: words, onClick: act }, words);
    if (this.remote) return h('div', { class: 'over board', key: 'board' }, h('b', null, { gym: 'Soul Gym', court: 'Soul Court', alley: 'Back Alley', dojo: 'Training Room' }[this.here]), h('p', { class: 'hint' }, 'Workouts and games open in the Soul window, so this one stays light beside your DAW.'));
    if (this.busy) return null; if (this.here === 'alley' || this.here === 'dojo') return this.fight.board();
    if (this.here === 'gym') return this.gymBoard(go);
    if (this.over) return this.overBoard(go);
    if (this.lobby) return this.lobbyBoard(go);
    if (this.page && !this.page.court.open) return h('div', { class: 'over board', key: 'board' }, h('b', null, 'Soul Court needs premium access'), h('p', { class: 'hint' }, 'It isn’t on sale yet. Whoever runs this server can give it to you. The gym is free for everyone.'), h('button', { class: 'plainlink', key: 'again', onClick: () => this.load() }, 'Look again'));
    const f = this.form, games =[...this.page?.games ?? []].sort((a, b) => (a.mode === 'shootaround') - (b.mode === 'shootaround')), set = (k, v) => () => { f[k] = v; app.change(); }, pick = (k, list) => h('div', { class: 'tabs calm', key: k + list.length }, list.map(([v, n]) => h('button', { key: String(v), class: f[k] === v ? 'on' : '', 'aria-pressed': f[k] === v ? 'true' : 'false', onClick: set(k, v) }, n))), horse = f.kind === 'horse';
    if (this.looking) return h('div', { class: 'over board', key: 'board' }, h('b', null, `Looking for a ${f.size} on ${f.size}`), h('p', { class: 'hint' }, f.bots && !f.ranked ? 'If nobody turns up in 15 seconds, computer players fill in.' : 'It starts as soon as there are enough people near your rating.'), go('Stop looking', () => this.say({ do: 'stop looking' })));
    return h('div', { class: 'over board', key: 'board' }, h('div', { class: 'row' }, h('b', { class: 'grow' }, 'Play'), h('button', { class: 'quiet', title: this.folded ? 'Open' : 'Fold away', 'aria-label': this.folded ? 'Open' : 'Fold away', onClick: () => { this.folded = !this.folded; app.change(); } }, icon(this.folded ? 'next' : 'down', 15))), !this.folded && [
      go('Shoot around', () => this.say({ do: 'shootaround' }), 'wide'), pick('kind', [['match', 'Game'], ['horse', 'HORSE']]),
      horse ? pick('word', [['HORSE', 'HORSE'], ['PIG', 'PIG']]) : [pick('size', [1, 2, 3, 5].map(n => [n, `${n}v${n}`])), pick('court', [['half', 'Half court'], ['full', 'Full court']]), f.court === 'half' ? pick('target', [7, 11, 15, 21].map(n => [n, `To ${n}`])) : pick('minutes', [3, 5, 8, 12].map(n => [n, `${n} min`])),
        h('label', { class: 'check', key: 'bots' }, h('input', { type: 'checkbox', checked: f.bots, onChange: e => { f.bots = e.target.checked; app.change(); } }), h('span', null, 'Computer players may fill in'))],
      !horse && [go('Find a game', () => { f.ranked = false; this.say({ do: 'look', size: f.size, court: f.court, bots: f.bots }); }, 'main wide'), !app.state.me.guest && go('Ranked', () => { f.ranked = true; this.say({ do: 'look', size: f.size, court: f.court, ranked: true }); }, 'wide')],
      h('div', { class: 'pair', key: 'make' }, go('Private', () => this.say({ do: 'make', mode: f.kind, size: f.size, court: f.court, target: f.target, minutes: f.minutes, bots: f.bots, word: f.word })), go('Open to all', () => this.say({ do: 'make', mode: f.kind, size: f.size, court: f.court, target: f.target, minutes: f.minutes, bots: f.bots, word: f.word, open: true }))),
      h('form', { class: 'row', key: 'code', onSubmit: e => { e.preventDefault(); const el = e.target.elements.code; if (el.value.trim()) this.say({ do: 'join', code: el.value.trim() }); el.value = ''; } }, h('input', { name: 'code', placeholder: 'Code from a friend', maxlength: 6, autocomplete: 'off', 'aria-label': 'Code' }), h('button', { class: 'button' }, 'Join')),
      games.length > 0 && h('div', { key: 'on' }, h('p', { class: 'label' }, 'On now'), games.slice(0, 5).map(g => h('div', { class: 'row', key: g.id, 'data-game': g.id, style: 'margin-bottom:6px' }, h('span', { class: 'grow cut' }, g.mode === 'shootaround' ? 'Shooting around' : `${g.mode === 'horse' ? g.word : `${g.size}v${g.size}`}, ${g.people.map(p => p.name).join(', ')}`), g.state === 'lobby' && !g.tournament ? h('button', { class: 'button small', onClick: () => this.say({ do: 'join', id: g.id }) }, 'Join') : g.state === 'playing' && h('button', { class: 'button small', onClick: () => this.say({ do: 'watch', id: g.id }) }, 'Watch')))), h('button', { class: 'plainlink', key: 'again', onClick: () => this.load() }, 'Look again')]);
  }
  lobbyBoard(go) {
    const g = this.lobby, me = this.app.state.me.id, mine = g.people.find(p => p.id === me), horse = g.mode === 'horse', full = g.people.length === g.size * 2, may = g.tournament ? !mine?.ready : g.host === me, side = t => h('div', { key: t }, h('p', { class: 'label' }, t ? 'Away' : 'Home'), g.people.filter(p => p.team === t).map(p => h('p', { key: p.id }, p.name, p.ready && h('span', { class: 'good' }, ' ready'))), !g.tournament && mine?.team !== t && h('button', { class: 'button small', onClick: () => this.say({ do: 'side', team: t }) }, 'Go here'));
    return h('div', { class: 'over board', key: 'board' }, h('b', null, horse ? g.word : `${g.size} on ${g.size}, ${g.court} court`), g.code && [h('p', { class: 'hint', key: 'c1' }, 'Friends join with this code:'), h('div', { class: 'link code', key: 'c2' }, g.code)], horse ? h('div', { key: 'who' }, g.people.map(p => h('p', { key: p.id }, p.name))) : h('div', { class: 'pair', key: 'sides' }, side(0), side(1)),
      may ? go(g.tournament ? 'I’m ready' : 'Start', () => this.say({ do: 'start' }), 'main wide') : h('p', { class: 'hint' }, g.tournament ? 'Waiting for the others.' : 'Whoever made the game starts it.'), !g.tournament && !horse && !full && h('p', { class: 'hint', key: 'fill' }, g.bots ? 'Computer players take the empty places.' : 'Both sides have to be full.'), g.tournament && go('They aren’t here', () => this.ask('POST', `/tournaments/${g.tournament}/claim`)), go('Leave', () => this.say({ do: 'quit' }), 'wide'));
  }
  overBoard(go) {
    const o = this.over, me = this.app.state.me.id, mine = o.results?.[me], name = id => id === me ? 'You' : o.names.get(id) ?? this.app.room?.people.find(p => p.id === id)?.name ?? 'Computer';
    return h('div', { class: 'over board', key: 'board' }, h('b', { class: mine?.won ? 'good' : '' }, o.watching ? 'Final' : mine?.won ? 'You won' : 'You lost'), o.score && h('p', { class: 'final' }, o.score.join(' : ')), h('table', null, h('tr', null, ['', 'Pts', 'Ast', 'Reb', 'Stl', 'Blk'].map(n => h('th', { class: n ? 'num' : '' }, n))), Object.entries(o.results ?? {}).filter(([, r]) => r.line).map(([id, r]) => h('tr', { key: id }, h('td', { class: 'cut' }, name(id)), [r.line.points, r.line.assists, r.line.rebounds, r.line.steals, r.line.blocks].map(n => h('td', { class: 'num' }, n))))),
      mine && h('p', null, mine.xp ? `${mine.xp} XP` : mine.why ?? 'No XP this time', mine.rating !== undefined && `, rating ${mine.rating >= 0 ? '+' : ''}${mine.rating}`), go('On we go', () => { this.over = null; this.app.change(); }, 'main wide'));
  }
  gymBoard(go) {
    const { app } = this;
    if (this.done) { const d = this.done, more = Object.entries(d.gained ?? {}).filter(([, n]) => n > 0); return h('div', { class: 'over board', key: 'board' }, h('b', null, d.record ? 'New personal record' : d.counts === false ? 'That one doesn’t count' : 'Workout done'), h('p', { class: 'final' }, d.score), h('p', null, `${d.perfect} perfect, ${d.good} good, ${d.missed} missed`), more.length > 0 ? h('p', { class: 'good', key: 'more' }, more.map(([k, n]) => `${k} +${n}`).join(', ')) : d.counts && h('p', { class: 'hint', key: 'rest' }, 'Your body’s had enough for today. Tomorrow it grows again.'), d.counts === false && h('p', { class: 'hint', key: 'low' }, d.machine ? 'The timing was steadier than a person’s.' : 'Hit at least a third of the moments for it to count.'), d.xp > 0 && h('p', { key: 'xp' }, `${d.xp} XP`), h('div', { class: 'pair' }, go('Again', () => { this.pick = d.spot; this.startWorkout(this.level); }, 'main'), go('Done', () => { this.done = null; app.change(); }))); }
    if (this.pick) { const p = this.page?.stations.find(s => s.id === this.pick.station), best = this.page?.records.find(r => r.station === this.pick.station); return h('div', { class: 'over board', key: 'board' }, h('b', null, this.pick.words), p && h('p', { class: 'hint' }, `Trains ${Object.keys(p.trains).join(' and ')}. ${p.kind === 'lift' ? 'Hold through each block and let go at its end.' : 'Left, right, left, on the marks.'}`), best && h('p', { key: 'best' }, `Your best: ${best.score}`), [['easy', 'Easy'], ['normal', 'Normal'], ['hard', 'Hard']].map(([id, n]) => go(n, () => this.startWorkout(id), id === 'normal' ? 'main wide' : 'wide')), go('Not now', () => { this.pick = null; app.change(); })); }
    return h('div', { class: 'over board small', key: 'board' }, h('b', null, 'Soul Gym'), h('p', { class: 'hint' }, 'Walk up to a machine and press E, or tap one here. It’s free for everyone.'), h('div', { class: 'adds' }, [...new Map((app.world?.room?.doors ?? []).filter(d => d.station).map(d => [d.station, d])).values()].map(d => go(d.words, () => this.near(d), 'small'))));
  }
}
