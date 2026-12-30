// The small panels in the studio: live remotes for Root, Kiln, Echo and Stomp on this person's own computer.
// Each one is there only where it belongs in the room, and only while its program is open. Every order here comes from a click or a drag of whoever sits at this computer.
import { h, icon } from './dom.js';

const MARK = {
  root: ['#12a567', 'M12 2v20M12 13c-5 0-8 3-8 8M12 13c5 0 8 3 8 8'], echo: ['#17a3a3', 'M12 3.500a8.500 8.500 0 100 17 8.500 8.500 0 000-17zM10 8a4 4 0 100 8 4 4 0 000-8z'],
  kiln: ['#d2601f', 'M13 2c1 5 6 7 6 12a7 7 0 01-14 1c0-4 2-5 4-8 0 3 1 4 2 4 2-2 2-5 2-9z'], stomp: ['#17181b', 'M12 3c5 0 9 1 9 4 0 5-5 14-9 14S3 12 3 7c0-3 4-4 9-4zM13.500 7l-4 5.500h4L12 17'] };
const NAME = { root: 'Root', kiln: 'Kiln', echo: 'Echo', stomp: 'Stomp' };
/** Which panels belong to which place in a room. */
export const PLACES = { booth: ['echo'], desk: ['root', 'kiln'], band: ['stomp'] };
export const mark = name => h('span', { class: 'lg', style: `--a:${MARK[name][0]}` }, h('svg', { width: 15, height: 15, viewBox: '0 0 24 24', 'aria-hidden': 'true' }, h('path', { d: MARK[name][1], fill: 'none', stroke: '#fff', 'stroke-width': 2.6, 'stroke-linecap': 'round', 'stroke-linejoin': 'round' })));
const LOWEST = -60, HIGHEST = 6;
/** A fader's place for a volume: most of its way belongs to the loud end, as on a desk. */
export const toFader = db => db <= LOWEST ? 0 : Math.max(0, Math.min(1, ((db - LOWEST) / (HIGHEST - LOWEST)) ** 2.4));
export const fromFader = v => v <= 0 ? LOWEST : LOWEST + (HIGHEST - LOWEST) * Math.min(1, v) ** (1 / 2.4);

/** What the page knows about the programs, and how it asks them for something. */
export class Programs {
  constructor(app) { this.app = app; this.levels = null; this.held = new Map(); this.told = new Map(); }
  get all() { return this.app.state?.programs; }
  /** The panels to show now. */
  get here() { const { app, all } = this; return all?.open && app.room && !app.ui.editing && !app.ui.games && !app.sport.busy && !app.ui.dj && !app.ui.pin && !app.ui.jam ? (PLACES[app.ui.place] ?? []).filter(n => all.state?.open?.[n] && !app.ui.away?.[n]) : []; }
  heard(m) {
    if (m.levels) { this.levels = m.levels; return this.meters(); }
    if (m.error) return this.app.toast(m.error, 'bad');
    const { app } = this, was = this.shape; app.state.programs = m;
    if (!m.open) this.levels = null;
    // The song's place moves all the time, and needs no more than its own number.
    const { bar, beat, ...song } = m.state?.song ?? {}; this.shape = JSON.stringify([m.open, m.state && { ...m.state, song }]);
    if (was !== this.shape) app.change(); else for (const el of app.root.querySelectorAll('[data-bar]')) el.textContent = this.bar();
    return undefined;
  }
  bar() { const s = this.all?.state?.song; return s ? `${s.bar}.${s.beat}` : ''; }
  meters() {
    if (!this.here.length) return;
    const wide = v => v > 0.001 ? Math.max(0, Math.min(100, (20 * Math.log10(v) + 60) / 60 * 100)) : 0;
    for (const el of this.app.root.querySelectorAll('[data-meter]')) { const at = el.dataset.meter; el.style.setProperty('--l', `${wide(at === 'input' ? this.levels.input : this.levels.tracks?.[at])}%`); }
  }
  say(what, id, value) { return this.app.run('program', { do: what, id, value }); }
  /** What a slider shows: under a hand, the hand's own place; otherwise what the program says. */
  value(key, theirs) { const own = this.held.get(key); if (own && (own.down || performance.now() - own.at < 700)) return own.value; this.held.delete(key); return theirs; }
  slide(key, value, send) {
    this.held.set(key, { value, at: performance.now(), down: true });
    const t = this.told.get(key) ?? { at: 0 }; this.told.set(key, t); t.send = () => { t.timer = null; t.at = performance.now(); send(this.held.get(key)?.value ?? value); };
    // Thirty a second is all Root wants to hear, and the last one always arrives.
    const wait = 34 - (performance.now() - t.at); if (wait <= 0) { clearTimeout(t.timer); t.send(); } else t.timer ??= setTimeout(() => t.send(), wait);
    this.app.change();
  }
  drop(key) { const own = this.held.get(key); if (own) { own.down = false; own.at = performance.now(); setTimeout(() => this.app.change(), 720); } }
}

export function programPanels(app) {
  const { programs: p } = app, s = p.all?.state, tap = (what, id, value) => e => { e.currentTarget.blur(); p.say(what, id, value); };
  // A switch looks at how it stands when it's pressed, not when the panel was last drawn: two quick presses are on and off again.
  const flip = (what, id, now) => e => { e.currentTarget.blur(); p.say(what, id, !now(p.all?.state ?? {})?.find(x => x.id === id)?.[what === 'track.mute' ? 'mute' : what === 'track.solo' ? 'solo' : 'on']); };
  const button = (name, i, act, on) => h('button', { class: `b ${on ? 'on' : ''}`, title: name, 'aria-label': name, 'aria-pressed': on === undefined ? null : on ? 'true' : 'false', onClick: act }, i);
  const range = (name, key, now, send, tall) => { const v = p.value(key, now); return h('input', { type: 'range', class: tall ? 'fad' : 'sl', min: 0, max: 1, step: 0.005, value: v, 'aria-label': name, style: `--v:${v * 100}%`, onInput: e => p.slide(key, +e.target.value, send), onChange: e => { p.drop(key); e.target.blur(); } }); };
  const slider = (name, key, now, send) => h('label', { class: 'col' }, h('span', { class: 'line' }, h('span', { class: 'cut' }, name), h('span', { class: 'n' }, Math.round(p.value(key, now) * 100))), range(name, key, now, send));
  const top = (name, words) => h('div', { class: 'line top' }, mark(name), h('b', { class: 'cut' }, words), h('button', { class: 'open', title: `Bring ${NAME[name]} to the front`, 'aria-label': `Open ${NAME[name]}`, onClick: tap('show', undefined, name) }, icon('out', 15)));
  const dot = h('i', { class: 'red-dot' }), sound = (el, what) => h('div', { class: el, 'data-meter': what }, h('i'));
  const panel = {
    echo() {
      const e = s.echo, busy = e?.recording; if (!e?.track) return [top('echo', 'Echo'), h('p', { class: 'hint' }, s.song ? 'Pick a track in Echo to record on.' : 'Open a song in Root to record.')];
      return [h('button', { class: `rec ${busy ? 'go' : ''}`, title: busy ? 'Stop' : 'Record a take', 'aria-label': busy ? 'Stop recording' : 'Record a take', onClick: tap(busy ? 'echo.stop' : 'echo.record') }, h('i')),
        h('div', { class: 'who' }, h('div', { class: 'line top' }, mark('echo'), h('b', { class: 'cut' }, e.track.name)), sound('mt', 'input'), h('div', { class: 'line soft n' }, h('span', null, busy ? 'Recording' : e.takes ? `Take ${e.takes}` : 'No takes yet'), h('span', { 'data-bar': 1 }, p.bar()))),
        button('Take the last one back', icon('turn', 16), tap('echo.undoTake')), button('Hear yourself', icon('mic', 16), tap('echo.monitor', undefined, !e.monitor), e.monitor),
        h('div', { class: 'two' }, slider('Tune', 'tune', e.tune ?? 0, v => p.say('echo.tune', undefined, v)), slider('Space', 'space', e.space ?? 0, v => p.say('echo.space', undefined, v))),
        h('button', { class: 'open', title: 'Bring Echo to the front', 'aria-label': 'Open Echo', onClick: tap('show', undefined, 'echo') }, icon('out', 15))];
    },
    root() {
      const { song } = s, mine = s.echo?.track?.id; if (!song) return [top('root', 'Root'), h('p', { class: 'hint' }, 'Open a song in Root and it shows up here.')];
      return [top('root', song.name), h('div', { class: 'line keys' }, button('Play', icon('play', 16), tap('play'), !!song.playing), button('Stop', icon('stop', 15), tap('stop')), button('Record', dot, tap(song.recording ? 'stop' : 'record'), !!song.recording), h('b', { class: 'n', 'data-bar': 1, style: 'margin-left:auto' }, p.bar()), h('span', { class: 'soft n' }, `${Math.round(song.bpm * 10) / 10} BPM`)),
        h('div', { class: 'desk' }, (s.root?.tracks ?? []).map(t => h('div', { key: t.id, class: `${t.id === mine ? 'mine' : ''} ${t.mute ? 'off' : ''}`, style: `--a:${/^#[0-9a-f]{6}$/i.test(t.colour) ? t.colour : '#12a567'}` }, h('div', { class: 'way', 'data-meter': t.id }, range(`${t.name} volume`, `v${t.id}`, toFader(t.volume), v => p.say('track.volume', t.id, fromFader(v)), true)), h('button', { class: 'cut', title: `Choose ${t.name}`, onClick: tap('track.select', t.id) }, t.name), h('span', { class: 'ms' }, h('button', { class: t.mute ? 'on' : '', title: `Mute ${t.name}`, 'aria-pressed': t.mute ? 'true' : 'false', onClick: flip('track.mute', t.id, n => n.root?.tracks) }, 'M'), h('button', { class: t.solo ? 'on' : '', title: `Solo ${t.name}`, 'aria-pressed': t.solo ? 'true' : 'false', onClick: flip('track.solo', t.id, n => n.root?.tracks) }, 'S')))))];
    },
    kiln() {
      const k = s.kiln; return [top('kiln', k?.track?.name ?? 'Kiln'), k?.chain?.length ? k.chain.map(m => h('div', { class: `unit ${m.on ? '' : 'off'}`, key: m.id }, h('div', { class: 'line' }, h('span', { class: 'cut' }, m.name), h('button', { class: `sw ${m.on ? 'on' : ''}`, role: 'switch', 'aria-checked': m.on ? 'true' : 'false', 'aria-label': m.name, onClick: flip('kiln.on', m.id, n => n.kiln?.chain) })), range(`${m.name} amount`, `k${m.id}`, m.amount, v => p.say('kiln.amount', m.id, v)))) : h('p', { class: 'hint' }, k?.track ? 'No machines on this track yet.' : 'Choose a track in Root.')];
    },
    stomp() {
      const k = s.stomp, any = k?.pedals?.length || k?.amp; if (!any) return [top('stomp', k?.track?.name ?? 'Stomp'), h('p', { class: 'hint' }, k?.track ? 'No pedals or amp on this track yet.' : 'Choose a track in Root.')];
      return [mark('stomp'), (k.pedals ?? []).map(m => h('button', { class: `pedal ${m.on ? 'on' : ''}`, key: m.id, 'aria-pressed': m.on ? 'true' : 'false', onClick: flip('stomp.on', m.id, n => n.stomp?.pedals) }, h('i'), h('span', { class: 'cut' }, m.name))), k.amp && h('div', { class: 'amp' }, slider(`${k.amp.name} gain`, 'gain', k.amp.gain ?? 0, v => p.say('stomp.gain', undefined, v))),
        h('button', { class: 'open', title: 'Bring Stomp to the front', 'aria-label': 'Open Stomp', onClick: tap('show', undefined, 'stomp') }, icon('out', 15))];
    } };
  return p.here.map(name => h('section', { class: `remote p-${name} ${name === 'echo' && s.echo?.track || name === 'stomp' && (s.stomp?.pedals?.length || s.stomp?.amp) ? 'long' : ''}`, key: `p-${name}`, style: `--a:${name === 'stomp' ? '#f2f5f7' : MARK[name][0]}`, 'aria-label': NAME[name] }, panel[name]()));
}
