// What the things in a room do when somebody walks up to them, and the small card for the ones that offer a choice.
import { h, icon } from './dom.js';
import { DRINK } from '../world/props.js';

const holding = app => app.room?.people.find(p => p.id === app.state.me.id)?.hold ?? null, public_ = app => app.room?.studio.kind !== 'studio', off = (app, q) => app.state.props.off.includes(q.key);
const SHOWS = [['picture', 'Picture'], ['waves', 'Waves'], ['playing', 'Now playing'], ['clock', 'Clock'], ['off', 'Off']];
/** For each thing: what it says when you're beside it (nothing, when it isn't for you), and what it does. */
const THINGS = {
  lamp: { words: (app, q) => app.mayTouch && `Turn the lamp ${off(app, q) ? 'on' : 'off'}`, run: (app, q) => app.run('prop', { do: 'switch', key: q.key, on: off(app, q) }) },
  neon: { words: (app, q) => app.mayTouch && `Turn the sign ${off(app, q) ? 'on' : 'off'}`, run: (app, q) => app.run('prop', { do: 'switch', key: q.key, on: off(app, q) }) },
  coffee: { words: app => holding(app) === 'coffee' ? 'Put the mug back' : 'Pour a coffee', run: app => app.run('prop', { do: 'hold', what: holding(app) === 'coffee' ? null : 'coffee' }) },
  bar: { words: () => 'Get a drink', card: app => [h('b', null, 'What’ll it be?'), h('div', { class: 'picks' }, Object.entries(DRINK).map(([id, name]) => h('button', { key: id, class: holding(app) === id ? 'on' : '', onClick: () => { app.run('prop', { do: 'hold', what: id }); app.props.close(); } }, name)), holding(app) && h('button', { key: 'back', onClick: () => { app.run('prop', { do: 'hold', what: null }); app.props.close(); } }, 'Hand it back'))] },
  tv: { words: app => app.mayTouch && 'Use the TV', card: (app, q) => { const now = app.state.props.tv[q.key] ?? 'picture', { mine } = app.state.screen; return [h('b', null, 'On the TV'), h('div', { class: 'picks' }, SHOWS.map(([id, name]) => h('button', { key: id, class: now === id ? 'on' : '', onClick: () => app.run('prop', { do: 'tv', key: q.key, show: id }) }, name)), h('button', { key: 'screen', class: mine ? 'on' : '', onClick: () => { if (app.kind === 'view') { app.toast('Share your screen from the Soul window.'); app.core.bridge.say({ t: 'show' }); } else app.run(mine ? 'stopScreen' : 'shareScreen'); app.props.close(); } }, mine ? 'Stop my screen' : 'Share my screen'))]; } },
  monitor: { words: () => 'Set the speakers', card: app => { const { settings } = app.state, one = (key, name) => h('label', { class: 'col', key }, h('span', { class: 'line' }, h('span', { class: 'cut' }, name), h('span', { class: 'n' }, `${Math.round(settings[key] * 100)}%`)), h('input', { type: 'range', class: 'sl', min: 0, max: 1.5, step: 0.01, value: settings[key], 'aria-label': name, style: `--v:${settings[key] / 1.5 * 100}%`, onInput: e => app.run('settings', { [key]: +e.target.value }) })); return [h('b', null, 'What you hear'), h('div', { class: 'two' }, one('musicVolume', 'Music'), one('voiceVolume', 'Voices'))]; } },
  amp: { words: () => 'Plug in a guitar', run: (app, q) => app.band.open({ ...q, use: false, thing: 'guitar', item: { ...q.item, k: 'guitar' } }, 'crunch') },
  mic: { words: app => app.rank >= 2 && (app.state.record.on ? 'Stop recording' : 'Record a take'), run: app => app.run('record', { on: !app.state.record.on }) },
  console: { words: app => !public_(app) && 'Work the desk', run: app => { app.ui.tab = 'session'; app.ui.right = true; if (innerWidth <= 760) app.ui.panel = true; app.change(); } },
  rack: { words: app => !public_(app) && 'Set up your sound', run: app => app.go('settings') },
  shelf: { words: app => !public_(app) && app.rank >= 1 && 'Look through the files', run: app => app.go('files') },
  whiteboard: { words: app => !public_(app) && app.rank >= 1 && 'Write on the board', run: app => app.go('board') },
  officedesk: { words: app => !public_(app) && app.rank >= 1 && 'Open the projects', run: app => app.go('projects') },
};

export class Props {
  constructor(app) { this.app = app; this.open = null; }
  /** What to write beside whatever is close by, or nothing. */
  words(q) { return THINGS[q.thing]?.words(this.app, q) || null; }
  use(q) { const { app } = this, one = THINGS[q.thing]; if (!one || !this.words(q)) return; if (one.card) { this.open = this.open?.key === q.key ? null : q; if (this.open) one.open?.(app); app.change(); } else one.run(app, q); }
  close() { if (this.open) { this.open = null; this.app.change(); } }
  /** Walking off puts the card away. */
  near(q) { if (this.open && !this.open.stays && q?.key !== this.open.key) this.open = null; }
  card() { const { app, open } = this; return open && !app.ui.playing && !app.ui.dj && !app.ui.pin && !app.ui.jam && !app.ui.editing && !app.ui.games && !app.sport.busy && h('div', { class: `remote p-prop long ${THINGS[open.thing].aside ? 'aside' : ''}`, key: 'prop' }, h('div', { class: 'inside' }, THINGS[open.thing].card(app, open)), h('button', { class: 'open', title: 'Close', 'aria-label': 'Close', onClick: () => this.close() }, icon('close', 15))); }
}
/** Other rooms' things are added where they're made. */
export const thing = (name, what) => { if (what) THINGS[name] = { ...THINGS[name], ...what }; return THINGS[name]; };
