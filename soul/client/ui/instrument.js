// Playing an instrument in the room: its own keys, strings or pads on one slim panel, for the computer keyboard, the mouse, a game controller, and MIDI keyboards and pads.
import { h, icon } from './dom.js';
import { clock } from './dom.js';
import { SOUNDS, KIT, STRINGS, PEDAL, BEND, HUSH } from '../sound/instruments.js';
import { padName } from '../sports/input.js';

const { min, max, round, floor } = Math, clamp = (v, a, b) => min(b, max(a, v)), KEPT = 'soul instruments';
const LETTER = ['C', 'C♯', 'D', 'E♭', 'E', 'F', 'F♯', 'G', 'A♭', 'A', 'B♭', 'B'], TITLE = { piano: 'Piano', synth: 'Synth', guitar: 'Guitar', bass: 'Bass', drums: 'Drums' };
const code = c => ({ Semicolon: ';', Quote: '’', Comma: ',', Period: '.', Slash: '/', Minus: '-', Equal: '=', ArrowUp: '↑', ArrowDown: '↓', ArrowLeft: '←', ArrowRight: '→' })[c] ?? c.replace(/^(Key|Digit)/, '');
/** The computer's letters as piano keys, from C. */
export const PIANO = ['KeyA', 'KeyW', 'KeyS', 'KeyE', 'KeyD', 'KeyF', 'KeyT', 'KeyG', 'KeyY', 'KeyH', 'KeyU', 'KeyJ', 'KeyK', 'KeyO', 'KeyL', 'KeyP', 'Semicolon', 'Quote'];
/** Four rows of the keyboard as four strings, the highest on top. */
const ROWS = [['Digit1', 'Digit2', 'Digit3', 'Digit4', 'Digit5', 'Digit6', 'Digit7', 'Digit8', 'Digit9', 'Digit0'], ['KeyQ', 'KeyW', 'KeyE', 'KeyR', 'KeyT', 'KeyY', 'KeyU', 'KeyI', 'KeyO', 'KeyP'], ['KeyA', 'KeyS', 'KeyD', 'KeyF', 'KeyG', 'KeyH', 'KeyJ', 'KeyK', 'KeyL', 'Semicolon'], ['KeyZ', 'KeyX', 'KeyC', 'KeyV', 'KeyB', 'KeyN', 'KeyM', 'Comma', 'Period', 'Slash']];
/** The kit as it stands: name, note, its keys, and where it sits on the panel (across, down, size). */
export const PADS = [['Crash', KIT.crash, ['KeyA'], 6, 22, 84], ['Hats', KIT.closed, ['KeyJ', 'KeyH'], 7, 76, 74], ['Open hat', KIT.open, ['KeyK'], 19.500, 55, 62], ['Snare', KIT.snare, ['KeyS'], 31, 74, 88], ['Rim', KIT.rim, ['KeyV'], 21.500, 16, 52], ['High tom', KIT.high, ['KeyD'], 38, 21, 72], ['Kick', KIT.kick, ['KeyB', 'KeyX', 'KeyM'], 50, 70, 104], ['Mid tom', KIT.mid, ['KeyF'], 54, 21, 72], ['Low tom', KIT.low, ['KeyG'], 69, 74, 86], ['Ride', KIT.ride, ['KeyL'], 74, 21, 88], ['Clap', KIT.clap, ['KeyC'], 87, 74, 66], ['Foot hat', KIT.foot, ['KeyN'], 93, 22, 56]];
const DRUMKEY = Object.fromEntries(PADS.flatMap(([, note, keys]) => keys.map(k => [k, note])));
/** What drum machines and MIDI drum pads call their notes, as pieces of this kit. */
const GM = { 35: 36, 40: 38, 41: 41, 43: 41, 45: 45, 47: 45, 48: 48, 50: 48, 52: 49, 53: 51, 55: 49, 57: 49, 59: 51, 54: 42, 56: 37 };

// Chords ---------------------------------------------------------------------------------------------------------
const STEPS = { major: [0, 2, 4, 5, 7, 9, 11], minor: [0, 2, 3, 5, 7, 8, 10] };
const CHORDS = { major: [[0, ''], [2, 'm'], [4, 'm'], [5, ''], [7, ''], [9, 'm'], [10, ''], [7, 'sus4']], minor: [[0, 'm'], [3, ''], [5, 'm'], [7, 'm'], [8, ''], [10, ''], [7, ''], [7, 'sus4']] };
export const chordsOf = (key, mode) => CHORDS[mode].map(([up, kind]) => ({ root: (key + up) % 12, kind, name: LETTER[(key + up) % 12] + kind }));
const X = -1, OPEN = { '0': [X, 3, 2, 0, 1, 0], '0sus4': [X, 3, 3, 0, 1, 1], '2': [X, X, 0, 2, 3, 2], '2m': [X, X, 0, 2, 3, 1], '2sus4': [X, X, 0, 2, 3, 3], '7': [3, 2, 0, 0, 0, 3], '7sus4': [3, 3, 0, 0, 1, 3] };
const BARRE = { E: { '': [0, 2, 2, 1, 0, 0], m: [0, 2, 2, 0, 0, 0], sus4: [0, 2, 2, 2, 0, 0] }, A: { '': [X, 0, 2, 2, 2, 0], m: [X, 0, 2, 2, 1, 0], sus4: [X, 0, 2, 2, 3, 0] } };
/** Which fret each string of the guitar is held at for a chord, -1 for a string that isn't played. */
export function frets({ root, kind }) { const open = OPEN[root + kind]; if (open) return open; const e = (root + 8) % 12, a = (root + 3) % 12, [at, shape] = e <= a ? [e, BARRE.E[kind]] : [a, BARRE.A[kind]]; return shape.map(f => f < 0 ? f : f + at); }
/** The three notes a key plays in chord mode. */
export function triad(note, key, mode) { const steps = STEPS[mode], at = steps.indexOf(((note - key) % 12 + 12) % 12); if (at < 0) return [note, note + (mode === 'minor' ? 3 : 4), note + 7]; const up = n => steps[(at + n) % 7] + 12 * floor((at + n) / 7) - steps[at]; return [note, note + up(2), note + up(4)]; }

// The controller -------------------------------------------------------------------------------------------------
/** Which button does what, by kind of instrument. Triggers and sticks are read by how far they go. */
const PADMAP = {
  drums: { 0: KIT.kick, 2: KIT.snare, 3: KIT.closed, 1: KIT.open, 4: KIT.high, 5: KIT.low, 6: KIT.foot, 7: KIT.kick, 12: KIT.crash, 15: KIT.ride, 14: KIT.mid, 13: KIT.clap, 9: KIT.rim },
  guitar: { 0: 'c0', 1: 'c4', 3: 'c5', 2: 'c3', 4: 'c1', 5: 'c2', 10: 'c6', 11: 'c7', 7: 'down', 13: 'down', 6: 'up', 12: 'up', 14: 'mute', 15: 'down' },
  keys: { 14: 'd0', 12: 'd1', 15: 'd2', 13: 'd3', 2: 'd4', 3: 'd5', 1: 'd6', 0: 'd7', 4: 'lower', 5: 'higher', 7: 'pedal', 6: 'chord' } };
const DOES = { down: 'Strum down', up: 'Strum up', mute: 'Mute', lower: 'Octave down', higher: 'Octave up', pedal: 'Pedal, hold', chord: 'Chords, hold' };
const family = kind => kind === 'drums' ? 'drums' : kind === 'guitar' ? 'guitar' : 'keys';
const kept = () => { try { return JSON.parse(localStorage.getItem(KEPT) ?? '{}'); } catch { return {}; } };

export class Band {
  constructor(app) {
    this.app = app; this.set = { key: 9, mode: 'minor', octave: { piano: 60, synth: 60, bass: 36 }, way: { guitar: 'chords', piano: 'notes', synth: 'notes' }, spot: { guitar: 0, bass: 0 }, buttons: {}, midi: {}, ...kept() };
    this.thing = null; this.held = new Map(); this.count = new Map(); this.chord = 0; this.midi = { on: false, names: [] }; this.pads = []; this.learning = null; this.poll = this.poll.bind(this);
    const { core } = app; core.on('played', m => { app.world?.played(m.id, m.e); }); core.on('midi', m => this.heardMidi(m));
    core.on('state', part => { if ('band' in part && !part.band && this.thing) this.drop(); }); core.on('entered', () => { if (this.thing) this.drop(); });
    addEventListener('blur', () => this.letGo());
  }
  get kind() { return this.thing?.thing ?? null; }
  get now() { return this.app.state?.band; }
  keep() { localStorage.setItem(KEPT, JSON.stringify(this.set)); this.app.change(); }

  // Picking up and putting down ------------------------------------------------------------------------------------
  async open(thing) {
    const { app } = this; if (this.thing || !app.world) return;
    if (app.world.occupied(thing)) return app.toast('Somebody’s playing that just now.');
    this.thing = thing; app.ui.playing = thing.thing; app.ui.emoting = false; app.world.perform(thing); app.change();
    if (await app.run('band', { kind: thing.thing }).then(() => !app.state.band)) { this.drop(); return; }
    app.core.do('midi', { on: true }).then(m => this.heardMidi(m ?? {})).catch(() => {}); this.pads = []; if (!this.polling) this.poll();
  }
  async close() { if (!this.thing) return; this.letGo(); if (this.now?.recording) await this.record(); this.drop(); this.app.run('band', { kind: null }); }
  drop() { this.held.clear(); this.count.clear(); this.thing = null; this.learning = null; this.tuning = false; this.app.ui.playing = null; this.app.world?.finish(); this.app.core.do('midi', { on: false }).catch(() => {}); this.app.change(); }
  /** The view was made again, so the player goes back to the instrument in it. */
  again() { if (!this.thing) return; const one = this.app.world?.room?.things.find(t => t.thing === this.kind); if (one) { this.thing = one; this.app.world.perform(one); } else this.close(); }
  record() { return this.app.run('bandRecord', { on: !this.now?.recording }); }

  // Sound ----------------------------------------------------------------------------------------------------------
  /** Plays notes: [note, how hard, string, later in ms]. Shows them on the panel at once. */
  send(list) { if (!this.thing || !list.length) return; this.app.core.do('notes', { e: list }).catch(() => {}); for (const [note, vel, string] of list) if (note < 128) this.light(note, vel, string); }
  light(note, vel, string) {
    for (const el of this.app.root.querySelectorAll(`.p-band [data-note="${note}"]`)) if (string === undefined || el.dataset.string === undefined || +el.dataset.string === string) this.shine(el, vel, this.kind === 'drums' || this.kind === 'guitar');
    if (string !== undefined) for (const el of this.app.root.querySelectorAll(`.p-band .string[data-string="${string}"]`)) if (vel) this.shine(el, vel, true);
  }
  shine(el, vel, brief) { el.classList.toggle('lit', vel > 0); if (vel && brief) { clearTimeout(el.dark); el.dark = setTimeout(() => el.classList.remove('lit'), 130); } }
  /** Something goes down or comes up: a key, a button, a finger. Each remembers what it started, so that's what it ends. */
  down(source, notes) { this.up(source); this.held.set(source, notes); this.send(notes.filter(([n]) => { const c = (this.count.get(n) ?? 0) + 1; this.count.set(n, c); return true; })); }
  up(source) { const notes = this.held.get(source); if (!notes) return; this.held.delete(source); const out = []; for (const [n, , string] of notes) { const c = (this.count.get(n) ?? 1) - 1; if (c > 0) this.count.set(n, c); else { this.count.delete(n); if (this.kind !== 'drums') out.push(string === undefined ? [n, 0] : [n, 0, string]); } } this.send(out); }
  letGo() { for (const source of [...this.held.keys()]) this.up(source); if (this.pedal) this.press(false); this.chording = false; }
  press(on) { if (!!this.pedal === on) return; this.pedal = on; this.send([[PEDAL, on ? 127 : 0]]); this.app.root.querySelector('.p-band .foot')?.classList.toggle('lit', on); }
  /** A key of the piano or the synth, alone or as a chord. */
  keys(note, vel) { const { key, mode, way } = this.set, chord = (way[this.kind] === 'chords') !== !!this.chording; return (chord ? triad(note, key, mode) : [note]).filter(n => n > 11 && n < 120).map(n => [n, vel]); }
  get chords() { return chordsOf(this.set.key, this.set.mode); }
  strum(up, vel = 96) {
    const shape = frets(this.chords[this.chord]), all = shape.map((f, s) => f < 0 ? null : [STRINGS.guitar[s] + f, s]).filter(Boolean), list = up ? all.slice(-4).reverse() : all, gap = up ? 9 : 13;
    this.send([...shape.map((f, s) => f < 0 ? [STRINGS.guitar[s], 0, s] : null).filter(Boolean), ...list.map(([n, s], i) => [n, clamp(round(vel * (up ? 0.8 : 1) - i * 2), 1, 127), s, round(i * gap)])]);
  }
  pluck(string, vel = 92) { const f = frets(this.chords[this.chord])[string]; if (f >= 0) this.send([[STRINGS.guitar[string] + f, vel, string]]); }
  choose(n) { if (n === this.chord) return; this.chord = n; this.app.change(); }
  octave(by) { const { octave } = this.set, k = this.kind; if (k === 'bass' || k === 'guitar') return this.shift(by); if (octave[k] === undefined) return undefined; this.letGo(); octave[k] = clamp(octave[k] + by * 12, 24, 84); return this.keep(); }
  shift(by) { const { spot } = this.set; if (spot[this.kind] === undefined) return; this.letGo(); spot[this.kind] = clamp(spot[this.kind] + by, 0, 12); this.keep(); }
  /** The four strings the letter rows play. */
  get strings() { return this.kind === 'bass' ? [3, 2, 1, 0] : [5, 4, 3, 2]; }
  get neck() { return this.kind === 'bass' || this.set.way.guitar === 'notes'; }

  // The computer's keyboard ----------------------------------------------------------------------------------------
  /** Whether a key was for the instrument. */
  key(e, down) {
    const { app } = this; if (!this.thing || app.ui.sheet || app.ui.page !== 'world') return false;
    if (!down) { const mine = this.held.has(e.code) || e.code.startsWith('Shift') && this.pedal; this.up(e.code); if (e.code.startsWith('Shift')) this.press(false); return mine; }
    if (e.ctrlKey || e.metaKey || e.altKey) return false;
    if (e.code === 'Escape') { if (this.tuning) { this.tuning = false; this.learning = null; app.change(); } else this.close(); return true; }
    if (e.code === 'Enter') { if (e.target.closest?.('button')) return false; e.preventDefault(); if (!e.repeat) this.record(); return true; }
    if (e.code === 'Space' || e.code === 'Tab') return false;
    const own = this.act(e.code, e.repeat); if (own) { e.preventDefault(); if (document.activeElement?.closest?.('.p-band') && document.activeElement.tagName === 'BUTTON') document.activeElement.blur(); } return own;
  }
  act(c, repeat) {
    const k = this.kind, vel = 98;
    if (k === 'drums') { const note = DRUMKEY[c]; if (!note) return false; if (!repeat) this.down(c, [[note, note === KIT.kick ? 112 : 100]]); return true; }
    if (k === 'piano' || k === 'synth') {
      if (c === 'KeyZ' || c === 'ArrowLeft' || c === 'ArrowDown') { if (!repeat) this.octave(-1); return true; } if (c === 'KeyX' || c === 'ArrowRight' || c === 'ArrowUp') { if (!repeat) this.octave(1); return true; }
      if (c.startsWith('Shift')) { if (!repeat) this.press(true); return true; }
      const at = PIANO.indexOf(c); if (at < 0) return false; if (!repeat) this.down(c, this.keys(this.set.octave[k] + at, vel)); return true;
    }
    if (this.neck) {
      if (c === 'ArrowLeft' || c === 'ArrowRight') { this.shift(c === 'ArrowLeft' ? -1 : 1); return true; }
      const row = ROWS.findIndex(r => r.includes(c)); if (row < 0) return false; if (repeat) return true; const string = this.strings[row]; this.down(c, [[STRINGS[k][string] + this.set.spot[k] + ROWS[row].indexOf(c), vel, string]]); return true;
    }
    const n = /^Digit([1-8])$/.exec(c)?.[1]; if (n) { this.choose(n - 1); return true; }
    if (c === 'KeyJ' || c === 'ArrowDown') { if (!repeat) this.strum(false); return true; } if (c === 'KeyK' || c === 'ArrowUp') { if (!repeat) this.strum(true); return true; } if (c === 'KeyL') { if (!repeat) this.send([[HUSH, 0]]); return true; }
    const s = ['KeyA', 'KeyS', 'KeyD', 'KeyF', 'KeyG', 'KeyH'].indexOf(c); if (s < 0) return false; if (!repeat) this.pluck(s); return true;
  }

  // The mouse ------------------------------------------------------------------------------------------------------
  /** Pressing a key, sliding across them, and letting go. Lower on a key is louder, as it's further from the hinge. */
  get mouse() {
    const find = e => { const el = document.elementFromPoint(e.clientX, e.clientY)?.closest?.('.p-band [data-note], .p-band .string'); return el && this.app.root.contains(el) ? el : null; };
    const hard = (el, e) => { const b = el.getBoundingClientRect(); return this.kind === 'drums' ? clamp(round(122 - 60 * min(1, Math.hypot(e.clientX - b.x - b.width / 2, e.clientY - b.y - b.height / 2) / (b.width / 2))), 40, 127) : clamp(round(52 + 70 * (e.clientY - b.y) / b.height), 30, 122); };
    const play = (e, first) => {
      const el = find(e), id = `mouse ${e.pointerId}`, was = this.over; if (el === was && !first) return; this.over = el; if (this.kind === 'drums' && !first) return;
      if (!el) { this.up(id); return; }
      if (el.classList.contains('string')) { const s = +el.dataset.string; this.pluck(s, clamp(80 + Math.abs(e.movementY ?? 0) * 2, 80, 118)); return; }
      const note = +el.dataset.note, s = el.dataset.string; this.down(id, s === undefined ? this.kind === 'drums' ? [[note, hard(el, e)]] : this.keys(note, hard(el, e)) : [[note, 96, +s]]);
    };
    return { onPointerDown: e => { if (e.button) return; e.preventDefault(); this.sliding = e.pointerId; this.over = null; play(e, true); }, onPointerMove: e => { if (this.sliding === e.pointerId && e.buttons) play(e); }, onPointerUp: e => { this.sliding = null; this.up(`mouse ${e.pointerId}`); }, onPointerLeave: e => { this.up(`mouse ${e.pointerId}`); this.over = null; } };
  }

  // Controllers and MIDI -------------------------------------------------------------------------------------------
  get buttons() { const f = family(this.kind); return { ...PADMAP[f], ...this.set.buttons[f] }; }
  poll() {
    if (!this.thing) { this.polling = null; return; } this.polling = requestAnimationFrame(this.poll);
    const pad = [...navigator.getGamepads?.() ?? []].find(p => p?.connected && p.buttons.length >= 4), id = pad?.id ?? null; if (id !== this.padId) { this.padId = id; this.pads = []; this.app.change(); } if (!pad || this.app.ui.sheet || document.hidden) return;
    const map = this.buttons; pad.buttons.forEach((b, i) => {
      const on = b.pressed || b.value > 0.3; if (on === !!this.pads[i]) return; this.pads[i] = on; const vel = i === 6 || i === 7 ? clamp(round(70 + 57 * b.value), 70, 127) : 102;
      if (on && this.learning !== null) { const f = family(this.kind); this.set.buttons[f] = { ...this.set.buttons[f], [i]: this.learning }; this.learning = null; this.keep(); return; }
      this.button(`pad ${i}`, map[i], on, vel);
    });
    const [lx = 0, , , ry = 0] = pad.axes, flick = Math.abs(ry) > 0.6 ? Math.sign(ry) : 0; if (flick !== this.flick) { this.flick = flick; if (flick && this.kind === 'guitar' && !this.neck) this.strum(flick < 0, clamp(round(120 * Math.abs(ry)), 70, 124)); }
    if (this.kind !== 'drums' && this.kind !== 'piano') { const bend = Math.abs(lx) < 0.15 ? 64 : clamp(round(64 + 63 * lx), 0, 127); if (Math.abs(bend - (this.bent ?? 64)) > 1 || bend === 64 && (this.bent ?? 64) !== 64) { this.bent = bend; this.send([[BEND, bend]]); } }
  }
  button(source, what, on, vel) {
    if (what === undefined || what === null) return; const k = this.kind;
    if (typeof what === 'number') { if (on) this.down(source, [[what, vel]]); else this.up(source); return; }
    if (what === 'pedal') { this.press(on); return; } if (what === 'chord') { this.chording = on; return; }
    if (what[0] === 'd' && what !== 'down') {
      if (!on) { this.up(source); return; } const { key, mode, octave } = this.set, n = +what[1], base = k === 'bass' ? 28 + (key + 8) % 12 : (octave[k] ?? 60) + key - (key > 6 ? 12 : 0), note = base + STEPS[mode][n % 7] + 12 * floor(n / 7);
      this.down(source, STRINGS[k] ? this.onNeck(note, vel) : this.keys(note, vel)); return;
    }
    if (!on) return; if (what === 'lower' || what === 'higher') { this.octave(what === 'lower' ? -1 : 1); return; }
    if (what === 'mute') this.send([[HUSH, 0]]); else if (what === 'down' || what === 'up') this.strum(what === 'up', vel); else if (what[0] === 'c') this.choose(+what[1]);
  }
  /** The easiest string for a note that came without one. */
  onNeck(note, vel) { const open = STRINGS[this.kind]; while (note < open[0]) note += 12; while (note > open.at(-1) + 20) note -= 12; let string = 0; open.forEach((o, i) => { if (o <= note) string = i; }); return [[note, vel, string]]; }
  heardMidi(m) {
    if (m.names) { const was = this.midi.names.join(); this.midi = { on: true, names: m.names, ask: m.ask }; if (was !== m.names.join() || m.ask) this.app.change(); }
    if (!this.thing || !m.e || this.app.ui.sheet) return;
    for (const [status, a, b] of m.e) {
      const what = status & 0xf0;
      if (what === 0x90 && b) {
        if (this.kind === 'drums') { if (this.learning !== null) { this.set.midi[a] = this.learning; this.learning = null; this.keep(); continue; } const note = this.set.midi[a] ?? GM[a] ?? (Object.values(KIT).includes(a) ? a : PADS[a % PADS.length][1]); this.down(`midi ${a}`, [[note, b]]); }
        else this.down(`midi ${a}`, STRINGS[this.kind] ? this.onNeck(a, b) : this.keys(a, b));
      } else if (what === 0x80 || what === 0x90) this.up(`midi ${a}`);
      else if (what === 0xb0 && a === 64) this.press(b > 63); else if (what === 0xb0 && a === 123) this.letGo(); else if (what === 0xe0 && this.kind !== 'drums' && this.kind !== 'piano') this.send([[BEND, b]]);
    }
  }
}

// The panel --------------------------------------------------------------------------------------------------------
export function bandPanel(app) {
  const { band } = app, k = band?.kind, now = app.state.band; if (!k || app.ui.editing) return null;
  const { set } = band, tap = run => e => { e.currentTarget.blur?.(); run(); app.change(); }, seg = (list, on, act, name) => h('div', { class: 'seg', role: 'group', 'aria-label': name }, list.map(([id, words]) => h('button', { key: id, class: id === on ? 'on' : '', 'aria-pressed': id === on ? 'true' : 'false', onClick: tap(() => act(id)) }, words)));
  const step = (name, value, less, more) => h('span', { class: 'step' }, h('button', { 'aria-label': `${name} down`, title: `${name} down`, onClick: tap(less) }, '−'), h('span', { class: 'n' }, value), h('button', { 'aria-label': `${name} up`, title: `${name} up`, onClick: tap(more) }, '+'));
  const way = now && set.way[k] && seg(k === 'guitar' ? [['chords', 'Chords'], ['notes', 'Notes']] : [['notes', 'Notes'], ['chords', 'Chords']], set.way[k], w => { band.letGo(); set.way[k] = w; band.keep(); }, 'What a key plays');
  const chorded = set.way[k] === 'chords', key = (chorded || band.tuning && k !== 'drums') && h('select', { class: 'pick', 'aria-label': 'Key of the song', title: 'Key of the song', value: `${set.key} ${set.mode}`, onChange: e => { const [a, b] = e.target.value.split(' '); set.key = +a; set.mode = b; e.target.blur(); band.keep(); } }, ['minor', 'major'].flatMap(m => LETTER.map((l, i) => h('option', { value: `${i} ${m}`, key: `${i} ${m}` }, `${l} ${m}`))));
  const place = k === 'piano' || k === 'synth' ? step('Octave', `C${set.octave[k] / 12 - 1}`, () => band.octave(-1), () => band.octave(1)) : band.neck && k !== 'drums' ? step('Position', set.spot[k] ? `Fret ${set.spot[k]}` : 'Open', () => band.shift(-1), () => band.shift(1)) : null;
  const { recording, counting, seconds, bpm, click } = now ?? {}, device = band.padId ? 'pad' : band.midi.names.length ? 'midi' : null;
  return h('section', { class: `remote p-band is-${k}`, key: 'p-band', style: '--a:#d93848', 'aria-label': TITLE[k] },
    h('div', { class: 'line head' }, h('b', null, TITLE[k]), seg(SOUNDS[k], now?.sound, s => app.run('band', { kind: k, sound: s }), 'Sound'), way, key, place, h('div', { class: 'line ends' },
      h('span', { class: 'step' }, h('button', { class: `click ${click ? 'on' : ''}`, 'aria-pressed': click ? 'true' : 'false', title: 'Click track, only you hear it', 'aria-label': 'Click track', onClick: tap(() => app.run('bandSet', { click: !click })) }, 'Click'), h('button', { 'aria-label': 'Slower', onClick: tap(() => app.run('bandSet', { bpm: bpm - 1 })) }, '−'), h('span', { class: 'n' }, bpm ?? ''), h('button', { 'aria-label': 'Faster', onClick: tap(() => app.run('bandSet', { bpm: bpm + 1 })) }, '+')),
      h('button', { class: `gadget ${device ? 'ready' : ''} ${band.tuning ? 'on' : ''}`, title: device ? 'Your controller is ready' : 'Use a controller or a MIDI keyboard', 'aria-label': 'Controller', 'aria-expanded': band.tuning ? 'true' : 'false', onClick: tap(() => { band.tuning = !band.tuning; band.learning = null; }) }, icon('star', 15), device === 'midi' ? 'MIDI' : 'Controller'),
      h('button', { class: `take ${recording ? 'go' : ''}`, title: recording ? 'Stop and keep it (Enter)' : 'Record what you play (Enter)', 'aria-label': recording ? 'Stop recording' : 'Record', onClick: tap(() => band.record()) }, h('i'), h('span', { class: 'n' }, recording ? counting ? `In ${counting}` : clock(seconds) : 'Record'))),
      h('button', { class: 'open', title: 'Put it down (Esc)', 'aria-label': 'Put it down', onClick: tap(() => band.close()) }, icon('close', 15))),
    h('div', { class: 'stage', key: `${k} ${set.way[k]}`, ...band.mouse }, k === 'drums' ? pads(band) : k === 'piano' || k === 'synth' ? piano(band) : band.neck ? neck(band) : strings(band)),
    band.tuning ? tuning(band, tap) : h('p', { class: 'saying' }, TIP[k === 'bass' ? 'neck' : k === 'guitar' ? band.neck ? 'neck' : 'chords' : k]));
}
const TIP = { piano: 'Play with the letters on the keys. Z and X change the octave, hold Shift for the pedal.', synth: 'Play with the letters on the keys. Z and X change the octave, hold Shift to let notes ring.', drums: 'Play with the letters on the pads.', neck: 'Four rows of letters are four strings. Left and right move your hand along the neck.', chords: '1 to 8 pick the chord. J strums down, K strums up, L mutes. A to H pick single strings.' };
function piano(band) {
  const from = band.set.octave[band.kind], keys = [...Array(25).keys()], black = n => [1, 3, 6, 8, 10].includes(n % 12), whites = keys.filter(n => !black(n)), wide = 100 / whites.length;
  const one = (n, style) => h('button', { key: n, class: black(n) ? 'bk' : 'wk', tabindex: -1, 'data-note': from + n, 'aria-label': `${LETTER[n % 12]}${floor((from + n) / 12) - 1}`, style }, h('span', null, PIANO[n] ? code(PIANO[n]) : ''));
  return h('div', { class: 'piano' }, whites.map((n, i) => one(n, `left:${i * wide}%;width:${wide}%`)), keys.filter(black).map(n => one(n, `left:${whites.filter(w => w < n).length * wide - wide * 0.31}%;width:${wide * 0.62}%`)));
}
function pads(band) {
  const map = band.buttons, on = note => Object.keys(map).filter(b => map[b] === note).map(b => padName(+b, band.padId));
  return h('div', { class: 'kit' }, PADS.map(([name, note, keys, x, y, size]) => h('button', { key: note, tabindex: -1, class: `drum ${[KIT.crash, KIT.ride, KIT.closed, KIT.open, KIT.foot].includes(note) ? 'metal' : ''} ${band.learning === note ? 'learn' : ''}`, 'data-note': note, 'aria-label': name, style: `left:${x}%;top:${y}%;--d:${size}px`, onClick: band.tuning ? () => { band.learning = note; band.app.change(); } : null }, h('b', null, band.padId ? on(note)[0] ?? '–' : code(keys[0])), h('span', null, name))));
}
function neck(band) {
  const k = band.kind, from = band.set.spot[k], dots = [3, 5, 7, 9, 12, 15, 17, 19, 21];
  return h('div', { class: 'neck' }, band.strings.map((s, row) => h('div', { class: 'row', key: s, style: `--w:${1 + (3 - row) * 0.7}px` }, ROWS[row].map((c, i) => { const note = STRINGS[k][s] + from + i; return h('button', { key: i, tabindex: -1, class: `${from + i === 0 ? 'nut' : ''} ${row === 1 && dots.includes(from + i) ? 'inlay' : ''}`, 'data-note': note, 'data-string': s, 'aria-label': `${LETTER[note % 12]}, fret ${from + i}` }, h('b', null, code(c)), h('span', null, LETTER[note % 12])); }))));
}
function strings(band) {
  const shape = frets(band.chords[band.chord]), letters = ['A', 'S', 'D', 'F', 'G', 'H'];
  return h('div', { class: 'strum' }, h('div', { class: 'chords' }, band.chords.map((c, i) => h('button', { key: i, tabindex: -1, class: i === band.chord ? 'on' : '', 'aria-pressed': i === band.chord ? 'true' : 'false', 'aria-label': `${c.name} chord`, onPointerDown: e => { e.stopPropagation(); band.choose(i); band.strum(false); } }, h('b', null, c.name), h('kbd', null, i + 1)))),
    h('div', { class: 'strings', title: 'Drag across the strings to strum' }, letters.map((l, s) => h('div', { key: s, class: `string ${shape[s] < 0 ? 'off' : ''}`, 'data-string': s, style: `--w:${3 - s * 0.4}px` }, h('kbd', null, l), h('i'), h('span', { class: 'n' }, shape[s] < 0 ? '×' : LETTER[(STRINGS.guitar[s] + shape[s]) % 12])))));
}
/** The controller's own line: what's connected, and changing which button does what. */
function tuning(band, tap) {
  const f = family(band.kind), map = band.buttons, id = band.padId, { names, ask } = band.midi, by = what => Object.keys(map).filter(b => map[b] === what).map(b => padName(+b, id)).join(', ') || 'None';
  const list = f === 'guitar' ? [...band.chords.map((c, i) => [`c${i}`, c.name]), ['down', DOES.down], ['up', DOES.up], ['mute', DOES.mute]] : f === 'keys' ? [...Array(8).keys()].map(i => [`d${i}`, `Note ${i + 1}`]).concat(['lower', 'higher', 'pedal', 'chord'].map(w => [w, DOES[w]])) : [];
  return h('div', { class: 'tuning' }, h('p', { class: 'saying' }, h('i', { class: `dot ${id || names.length ? 'on' : ''}` }), id ? `${/054c|playstation|dualsense|dualshock/i.test(id) ? 'PlayStation' : /xbox|xinput|045e/i.test(id) ? 'Xbox' : 'Your'} controller is ready. ` : names.length ? '' : 'Plug a controller in by USB, or pair it in Windows’ Bluetooth settings, then press any button. ', names.length ? `MIDI: ${names.join(', ')}. ` : ask ? '' : 'MIDI keyboards and pads work as soon as they’re plugged in. ', band.learning !== null ? 'Now press the button you want.' : f === 'drums' ? 'Click a drum, then press the button you want for it.' : f === 'guitar' ? 'The right stick strums, the left one bends.' : ''),
    ask && h('button', { class: 'chip', onClick: tap(() => band.app.run('midi', { on: true, ask: true }).then(m => m && band.heardMidi(m))) }, 'Connect a MIDI keyboard'),
    list.length > 0 && h('div', { class: 'maps' }, list.map(([what, words]) => h('button', { key: what, class: `chip ${band.learning === what ? 'learn' : ''}`, onClick: tap(() => { band.learning = what; }) }, words, h('b', null, band.learning === what ? '…' : by(what))))),
    (band.set.buttons[f] || f === 'drums' && Object.keys(band.set.midi).length > 0) && h('button', { class: 'chip', onClick: tap(() => { delete band.set.buttons[f]; if (f === 'drums') band.set.midi = {}; band.learning = null; band.keep(); }) }, 'Back to the usual buttons'));
}
