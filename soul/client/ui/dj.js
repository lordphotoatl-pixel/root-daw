// The DJ booth: two decks and the mixer between them, on three small panels that are only there while you stand at the turntables.
import { h, icon, clock } from './dom.js';
import { padNow } from './pads.js';
import { placeOf } from '../sound/booth.js';

const { min, max, abs, round } = Math, NAMES = ['A', 'B'], COLOUR = ['#5aa7e8', '#f2606c'], BANDS = ['Low', 'Mid', 'High'], SOUNDS = '.wav,.aif,.aiff,.flac,.ogg,.opus,.mp3,.m4a';
/** What each key does: [what, which deck]. */
export const KEYS = { KeyQ: ['play', 0], KeyA: ['cue', 0], KeyS: ['scratch', 0], KeyW: ['match', 0], KeyP: ['play', 1], KeyL: ['cue', 1], KeyK: ['scratch', 1], KeyO: ['match', 1] };
const HELD = ['cue', 'scratch'], PADKEYS = { 2: ['play', 0], 1: ['play', 1], 4: ['scratch', 0], 5: ['scratch', 1], 14: ['cue', 0], 15: ['cue', 1], 12: ['match'], 11: ['match'] };

export class Dj {
  constructor(app) {
    this.app = app; this.thing = null; this.down = new Set(); this.crate = false; this.mine = null; this.look = [[0, false, 0], [0, false, 0]]; const { core } = app;
    core.on('decks', look => { this.look = look; this.show(); });
    core.on('wantsDecks', who => app.toast(`${who.name} would like a turn on the decks`, 'note', [['Hand over', () => this.do('give', 0, { to: who.id })], ['Not yet', () => {}]]));
    core.on('state', part => { if (!('booth' in part)) return; const is = !!this.booth.dj && this.booth.dj.id === app.state.me?.id; if (!this.thing) { if (is && this.asked) { const { asked } = this; this.asked = null; this.open(asked); } return; } if (this.was && !is) { if (this.booth.dj) app.toast(`${this.booth.dj.name} is on the decks now`); this.close(true); } this.was = is; });
    core.on('entered', where => { if (!where?.same) this.asked = null; if (this.thing && !where?.same) this.close(true); }); addEventListener('blur', () => this.letGo());
  }
  get booth() { return this.app.state.booth; }
  get on() { return !!this.thing; }
  do(what, deck, more = {}) { return this.app.run('dj', { do: what, deck, ...more }); }

  // Stepping up and down -------------------------------------------------------------------------------------------
  async open(thing) {
    const { app } = this, { dj } = this.booth; if (this.thing || !app.world) return; if (app.room.studio.kind === 'studio' && app.rank < 2) return app.toast('Only artists and editors can play music here.');
    if (dj && dj.id !== app.state.me.id) return app.toast(`${dj.name} is on the decks`, 'note', [['Ask for a turn', () => { this.asked = thing; this.do('ask'); }]]);
    this.thing = thing; this.was = false; app.ui.dj = true; app.ui.emoting = false; app.world.perform(thing); app.change(); await this.do('take'); app.run('crate');
    if (!this.booth.decks.some(d => d.track)) this.crate = true; app.change(); return undefined;
  }
  /** The view was made again, so the DJ goes back behind the decks in it. */
  again() { if (!this.thing) return; const one = this.app.world?.room?.things.find(t => t.thing === 'turntable'); if (one) { this.thing = one; this.app.world.perform(one); } else this.close(); }
  close(taken) { if (!this.thing) return; this.letGo(); this.thing = null; this.crate = false; this.app.ui.dj = false; this.app.world?.finish(); if (!taken) this.do('leave'); this.app.change(); }
  camera() { const { app } = this, look = app.state.settings.look === 'eyes' ? 'over' : 'eyes'; if (app.world) { app.world.first = look === 'eyes'; if (this.thing) app.world.perform(this.thing, true); } app.run('settings', { look }); }

  // Hands ----------------------------------------------------------------------------------------------------------
  key(e, down) {
    const { app } = this; if (!this.thing || app.ui.sheet || app.ui.page !== 'world') return false; const act = KEYS[e.code];
    if (!down) { if (!act || !this.down.delete(e.code)) return false; if (HELD.includes(act[0])) this.do(act[0], act[1], { on: false }); return true; } if (e.ctrlKey || e.metaKey || e.altKey) return false;
    if (e.code === 'Escape') { if (this.crate) { this.crate = false; app.change(); } else this.close(); return true; }
    if (e.code === 'KeyV') { if (!e.repeat) this.camera(); return true; } if (e.code === 'ArrowLeft' || e.code === 'ArrowRight') { if (/INPUT/.test(e.target.tagName ?? '')) return false; e.preventDefault(); this.cross(this.booth.mix.cross + (e.code === 'ArrowLeft' ? -0.12 : 0.12)); return true; }
    if (!act) return false; e.preventDefault(); if (e.repeat || this.down.has(e.code)) return true; this.down.add(e.code); this.do(act[0], act[1], HELD.includes(act[0]) ? { on: true } : {}); return true;
  }
  letGo() { for (const c of this.down) { const [what, deck] = KEYS[c] ?? []; if (HELD.includes(what)) this.do(what, deck, { on: false }); } this.down.clear(); if (this.stuck) { this.stuck.forEach((on, n) => on && this.do('let', n)); this.stuck = null; } }
  cross(v) { this.do('mix', 0, { cross: max(-1, min(1, abs(v) < 0.04 ? 0 : v)) }); }
  level(n, v) { this.do('mix', 0, { level: this.booth.mix.level.map((l, i) => i === n ? v : l) }); }
  eq(n, band, v) { this.do('mix', 0, { eq: this.booth.mix.eq.map((e, i) => i === n ? e.map((o, b) => b === band ? max(-1, min(1, abs(v) < 0.05 ? 0 : v)) : o) : e) }); }
  /** A controller: a stick for each record, the shoulders scratch, and the triggers move the crossfader. */
  pad(i, down) {
    if (!this.thing) return; const act = PADKEYS[i]; if (act) { const deck = act[1] ?? (this.booth.mix.cross > 0 ? 0 : 1); if (HELD.includes(act[0])) this.do(act[0], deck, { on: down }); else if (down) this.do(act[0], deck); return; }
    if (!down) return; if (i === 3) this.camera(); else if (i === 13 || i === 0 || i === 9) { this.crate = true; this.app.change(); } else if (i === 8) this.close();
  }
  sticks(left, right, dt) {
    if (!this.thing) return; const pad = padNow(), pull = (pad?.buttons[7]?.value ?? 0) - (pad?.buttons[6]?.value ?? 0); if (abs(pull) > 0.05) this.cross(this.booth.mix.cross + pull * dt * 4); this.stuck ??= [false, false]; this.from ??= [0, 0];
    [left, right].forEach((s, n) => { const on = abs(s.x) > 0.2; if (on && !this.stuck[n]) { if (!this.booth.decks[n].track) return; this.stuck[n] = true; this.from[n] = placeOf(this.booth.decks[n], this.now); this.do('hold', n); } if (this.stuck[n]) { if (on) this.do('drag', n, { pos: this.from[n] + s.x * 0.45 }); else { this.stuck[n] = false; this.do('let', n); } } });
  }
  get now() { return Date.now() + (this.app.core.offset ?? 0); }
  /** On a record's picture: a click goes there, and dragging moves the record by hand. */
  wave(n) {
    return { onPointerDown: e => { if (e.button || !this.booth.decks[n].track) return; e.preventDefault(); e.currentTarget.setPointerCapture(e.pointerId); this.pull = { n, x: e.clientX, from: placeOf(this.booth.decks[n], this.now), moved: false }; },
      onPointerMove: e => { const p = this.pull; if (!p || p.n !== n) return; const dx = e.clientX - p.x; if (!p.moved && abs(dx) < 4) return; if (!p.moved) { p.moved = true; this.do('hold', n); } this.do('drag', n, { pos: p.from + dx * 0.004 }); },
      onPointerUp: e => { const p = this.pull; this.pull = null; if (!p) return; if (p.moved) this.do('let', n); else { const box = e.currentTarget.getBoundingClientRect(); this.do('seek', n, { pos: (e.clientX - box.left) / box.width * (this.booth.decks[n].track?.seconds ?? 0) }); } }, onPointerCancel: () => { const p = this.pull; this.pull = null; if (p?.moved) this.do('let', n); } };
  }

  // Tracks ---------------------------------------------------------------------------------------------------------
  async add(files) {
    const { app } = this, api = await app.api(); for (const file of files) {
      if (!/\.(wav|aif|aiff|flac|ogg|opus|mp3|m4a)$/i.test(file.name)) { app.toast(`${file.name} isn’t a sound file.`, 'bad'); continue; } this.coming = { name: file.name, part: 0 }; app.change();
      try { const t = await api.upload(`/music/tracks?name=${encodeURIComponent(file.name)}`, file, part => { this.coming = { name: file.name, part }; app.change(); }); await app.run('crate'); const free = this.booth.decks.findIndex(d => !d.track); if (free >= 0 && this.thing && !this.loadingTo?.has(free)) { (this.loadingTo ??= new Set()).add(free); setTimeout(() => this.loadingTo.delete(free), 1500); this.load(free, t.id); } } catch (error) { app.toast(`${file.name}: ${error.message}`, 'bad'); }
    } this.coming = null; app.change();
  }
  load(n, track) { const d = this.booth.decks[n]; if (d.playing && d.track && placeOf(d, this.now) < (d.track.seconds ?? Infinity) && this.booth.mix.level[n] > 0.05 && this.sure !== `${n} ${track}`) { this.sure = `${n} ${track}`; this.app.toast(`Deck ${NAMES[n]} is playing. Press ${NAMES[n]} again to change the record.`); return; } this.sure = null; this.do('load', n, { track }); }
  /** Sound files in the studios of whoever's here, so nothing has to be sent twice. */
  async studio() { const { app } = this, own = app.state.studios; if (this.files) { this.files = null; app.change(); return; } const api = await app.api(), out = []; for (const s of own.slice(0, 6)) { const all = await api.get(`/studios/${s.id}`).catch(() => null); for (const f of all?.files ?? []) if (f.kind === 'sound' || f.kind === 'take') out.push({ studio: s.id, file: f.id, name: f.name, where: s.name }); } this.files = out; app.change(); }
  /** What moves all the time skips the rest of the page. */
  show() {
    if (!this.thing) return; this.booth.decks.forEach((d, n) => { const el = this.app.root.querySelector(`.p-deck[data-deck="${n}"]`); if (!el || !d.track) return; const long = d.track.seconds ?? 1, [pos, hand, level] = this.look[n], part = max(0, min(1, pos / long)); el.style.setProperty('--at', `${part * 100}%`); el.style.setProperty('--loud', `${min(100, level * 220)}%`); el.classList.toggle('held', hand); const t = el.querySelector('.time'), text = clock(max(0, pos)); if (t && t.textContent !== text) t.textContent = text; });
  }
}

// The panels -------------------------------------------------------------------------------------------------------
const drawn = new Map();
const shapeOf = list => { if (!drawn.has(list)) { if (drawn.size > 6) drawn.clear(); drawn.set(list, list.map((v, i) => { const y = max(0.05, v) * 24; return `M${i * 3 + 1} ${(25 - y).toFixed(1)}v${(y * 2).toFixed(1)}`; }).join('')); } return drawn.get(list); };
function knob(dj, n, band) {
  const v = dj.booth.mix.eq[n][band], set = to => dj.eq(n, band, to);
  return h('div', { class: 'knob', role: 'slider', tabindex: 0, 'aria-label': `${BANDS[band]}, deck ${NAMES[n]}`, 'aria-valuemin': -100, 'aria-valuemax': 100, 'aria-valuenow': round(v * 100), title: `${BANDS[band]}: drag up or down, double-click for the middle`, style: `--turn:${v * 135}deg`,
    onPointerDown: e => { e.preventDefault(); e.currentTarget.setPointerCapture(e.pointerId); dj.turning = { y: e.clientY, x: e.clientX, v: dj.booth.mix.eq[n][band], n, band }; }, onPointerMove: e => { const t = dj.turning; if (t && t.n === n && t.band === band) set(t.v + (t.y - e.clientY + e.clientX - t.x) / 90); }, onPointerUp: () => { dj.turning = null; }, onPointerCancel: () => { dj.turning = null; }, onDblClick: () => set(0), onWheel: e => { e.preventDefault(); set(v - Math.sign(e.deltaY) * 0.1); },
    onKeyDown: e => { const way = { ArrowUp: 1, ArrowDown: -1 }[e.key]; if (way) { e.preventDefault(); e.stopPropagation(); set(v + way * 0.1); } } }, h('i'), h('span', null, BANDS[band]));
}
export function djPanels(app) {
  const { dj } = app; if (!dj.on || app.ui.editing || app.ui.games) return null; const { decks, mix, shapes, loading } = dj.booth, key = (words, k) => h('span', { class: 'does' }, words, h('kbd', null, k)), padded = app.pads.using, p = i => app.pads.name(i);
  const held = (what, n) => ({ onPointerDown: e => { e.preventDefault(); e.currentTarget.setPointerCapture(e.pointerId); dj.do(what, n, { on: true }); }, onPointerUp: () => dj.do(what, n, { on: false }), onPointerCancel: () => dj.do(what, n, { on: false }) });
  const deck = n => {
    const d = decks[n], t = d.track, keys = padded ? [[p(2), p(14), p(4)], [p(1), p(15), p(5)]][n] : [['Q', 'A', 'S'], ['P', 'L', 'K']][n], shape = shapes[n], ran = d.rate !== 1;
    return h('section', { class: `remote p-deck ${t ? '' : 'bare'}`, key: `deck${n}`, 'data-deck': n, style: `--a:${COLOUR[n]}`, 'aria-label': `Deck ${NAMES[n]}` },
      h('div', { class: 'line' }, h('div', { class: 'cut' }, h('b', { class: 'cut' }, t?.name ?? 'No record on it'), h('small', null, `Deck ${NAMES[n]}`)), t?.bpm && h('button', { class: `bpm n ${ran ? 'ran' : ''}`, title: `Match the other deck’s tempo and beat (${n ? 'O' : 'W'}), double-click for its own`, onClick: e => { e.currentTarget.blur(); dj.do('match', n); }, onDblClick: () => dj.do('rate', n, { rate: 1 }) }, `${round(t.bpm * d.rate * 10) / 10} BPM`)),
      t ? h('div', { class: 'wave', ...dj.wave(n), title: 'Click to go there, drag to scratch' }, loading[n] !== null ? h('span', { class: 'getting' }, `Putting it on, ${round(loading[n] * 100)}%`) : shape && [0, 1].map(k => h('div', { key: k, class: k ? 'past' : '' }, h('svg', { viewBox: `0 0 ${shape.length * 3} 50`, preserveAspectRatio: 'none', 'aria-hidden': 'true' }, h('path', { d: shapeOf(shape) })))), shape && h('i', { class: 'cue', style: `left:${d.cue / (t.seconds ?? 1) * 100}%` }), shape && h('i', { class: 'needle' })) : h('button', { class: 'wave empty', onClick: () => { dj.crate = true; app.change(); } }, 'Pick a track'),
      h('div', { class: 'line foot' }, h('button', { class: `b ${d.playing ? 'on' : ''}`, disabled: !t, 'aria-label': `${d.playing ? 'Pause' : 'Play'} deck ${NAMES[n]}`, onClick: e => { e.currentTarget.blur(); dj.do('play', n); } }, d.playing ? h('svg', { class: 'icon', width: 16, height: 16, viewBox: '0 0 20 20', 'aria-hidden': 'true' }, h('path', { d: 'M7.500 5v10M12.500 5v10', 'stroke-width': 2.6 })) : icon('play', 16)), h('span', { class: 'time n' }, t ? clock(placeOf(d, dj.now)) : '0:00'),
        h('span', { class: 'keys' }, key('Play', keys[0]), h('button', { disabled: !t, 'aria-label': `Cue deck ${NAMES[n]}`, title: 'Playing: back to the cue. Stopped: sets the cue here, or plays from it while held.', ...held('cue', n) }, key('Cue', keys[1])), h('button', { disabled: !t, 'aria-label': `Scratch deck ${NAMES[n]}`, title: 'Tap to scratch, hold to keep going', ...held('scratch', n) }, key('Scratch', keys[2])))));
  };
  const fader = (name, value, set, more) => h('input', { type: 'range', class: 'fad', min: 0, max: 1, step: 0.005, value, 'aria-label': name, style: `--v:${value * 100}%;${more}`, onInput: e => set(+e.target.value), onChange: e => e.target.blur() });
  const mixer = h('section', { class: 'remote p-mixer', key: 'mixer', 'aria-label': 'Mixer' }, h('div', { class: 'row' }, [0, 1, 2].map(b => knob(dj, 0, b)), h('div', { class: 'two' }, [0, 1].map(n => h('label', { key: n }, fader(`Deck ${NAMES[n]} volume`, mix.level[n], v => dj.level(n, v), `--a:${COLOUR[n]}`), h('span', null, NAMES[n])))), [0, 1, 2].map(b => knob(dj, 1, b))),
    h('input', { type: 'range', class: 'crossfade', min: -1, max: 1, step: 0.01, value: mix.cross, 'aria-label': 'Crossfader', title: 'Crossfader (left and right arrows, double-click for the middle)', onInput: e => dj.cross(+e.target.value), onChange: e => e.target.blur(), onDblClick: () => dj.cross(0) }));
  const bar = h('section', { class: 'remote p-foot', key: 'foot' }, h('button', { class: 'add', 'aria-expanded': dj.crate ? 'true' : 'false', onClick: e => { e.currentTarget.blur(); dj.crate = !dj.crate; app.change(); } }, h('span', { class: 'b' }, icon('plus', 16)), 'Add tracks'), h('button', { onClick: () => dj.camera() }, key('Camera', padded ? p(3) : 'V')), h('button', { onClick: () => dj.close() }, key('Leave', padded ? p(8) : 'Esc')));
  return [h('div', { class: 'booth', key: 'booth' }, h('div', { class: 'three' }, deck(0), h('div', { class: 'mid' }, mixer, bar), deck(1))), dj.crate && crate(app)];
}
function crate(app) {
  const { dj, state } = app, list = (state.crate?.tracks ?? []).map(t => dj.booth.decks.find(d => d.track?.id === t.id)?.track ?? t), onDeck = id => dj.booth.decks.findIndex(d => d.track?.id === id), shut = () => { dj.crate = false; app.change(); };
  return h('section', { class: 'remote p-crate', key: 'crate', 'aria-label': 'Your tracks' }, h('div', { class: 'line' }, h('b', { class: 'cut' }, 'Your tracks'), h('button', { class: 'open', 'aria-label': 'Close', onClick: shut }, icon('close', 15))),
    h('div', { class: 'list' }, dj.coming && h('div', { class: 'track soft', key: 'coming' }, h('span', { class: 'cut' }, dj.coming.name), h('span', { class: 'n' }, `${round(dj.coming.part * 100)}%`)),
      list.map(t => h('div', { class: 'track', key: t.id }, h('span', { class: 'cut', title: t.name }, t.name), h('small', { class: 'n' }, [t.seconds && clock(t.seconds), t.bpm && `${round(t.bpm)} BPM`].filter(Boolean).join('  ')), [0, 1].map(n => h('button', { key: n, class: `to ${onDeck(t.id) === n ? 'on' : ''}`, style: `--a:${COLOUR[n]}`, title: `Put it on deck ${NAMES[n]}`, 'aria-label': `Put ${t.name} on deck ${NAMES[n]}`, onClick: () => dj.load(n, t.id) }, NAMES[n])), h('button', { class: 'open', title: 'Take it out', 'aria-label': `Take ${t.name} out`, onClick: () => app.run('crate', { drop: t.id }) }, icon('trash', 14)))),
      !list.length && !dj.coming && h('p', { class: 'hint' }, 'Bring your own music: WAV, MP3, FLAC, OGG, M4A or AIFF. Everyone here hears what you play.'),
      dj.files && h('div', { class: 'files', key: 'files' }, dj.files.length ? dj.files.map(f => h('button', { class: 'track', key: f.file, title: `Add ${f.name}`, onClick: async () => { await app.run('crate', { copy: { studio: f.studio, file: f.file } }); } }, h('span', { class: 'cut' }, f.name), h('small', null, f.where), icon('plus', 14))) : h('p', { class: 'hint' }, 'There’s no sound in your studios’ files yet.'))),
    h('div', { class: 'line' }, h('button', { class: 'from', onClick: async () => dj.add(await app.pick(SOUNDS)) }, icon('plus', 14), 'From this computer'), state.studios.length > 0 && h('button', { class: `from ${dj.files ? 'on' : ''}`, onClick: () => dj.studio() }, icon('folder', 14), 'From my studios')));
}
