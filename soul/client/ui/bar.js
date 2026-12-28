// The bars in the window: what can be ordered, what it's doing to you, how to sober up, and how much of it you want to see.
// Everybody gets the ordinary drinks. The strong ones, and what they and Tico Rico's things do, are only here for people who told the server they are 18 or older (app.street.on).
import { h, icon } from './dom.js';
import { thing } from './props.js';
import { DRINK } from '../world/props.js'; import { STRONG } from '../street/pours.js'; import { drunkNow, drunkWords, FEELS, goingOn, modeOf } from '../street/effects.js'; import { LIMITS } from '../../server/street/bar.mjs';
const KEEPER = { casino: 'Odessa', club: 'Bishop' }, WAYS = [['full', 'All of it'], ['colours', 'Only colours'], ['off', 'Nothing']];

export class Bar {
  constructor(app) { this.app = app; this.was = ''; this.timer = setInterval(() => this.listen(), 500); }
  get street() { return this.app.state.street; }
  get feel() { return this.app.street.on ? this.street?.feel ?? null : null; }
  get mode() { return modeOf(this.app.state.settings); }
  /** Tells the room what to do with the view, and writes the card again while time passes. */
  listen() {
    if (!this.app.state) return; // the window inside a DAW is told a little later
    const { app, feel, mode } = this, now = goingOn(feel), words = `${now.on.map(o => o.what + Math.ceil(o.left)).join()} ${drunkWords(now.drunk)} ${Math.ceil(now.craving)}`; app.world?.effects?.set(feel, mode); if (words === this.was) return; const shown = this.words(now); this.was = words;
    if (now.craving && !this.told) { this.told = true; app.toast('There’s a monkey on your back. It lets go by itself in a minute, or sooner with a water or a coffee.'); } if (!now.craving) this.told = false; if (shown !== this.shown || app.props.open?.thing === 'feel') { this.shown = shown; app.change(); }
  }
  words(now = goingOn(this.feel)) { return now.craving ? 'Craving' : drunkWords(now.drunk) ?? FEELS[now.on[0]?.what]?.name ?? null; }
  order(what) { this.app.run('street', { do: 'order', what }); this.app.props.close(); }
  take(what) { this.app.run('prop', { do: 'hold', what }); this.app.props.close(); }
  card() {
    const { app } = this, me = app.state.me.id, on = app.street.on, glass = on ? this.street.glasses?.[me] : null, hold = app.room?.people.find(p => p.id === me)?.hold ?? null, name = KEEPER[app.room?.studio.kind], enough = on && drunkNow(this.feel) >= LIMITS.last;
    return [h('b', { key: 't' }, name ? `${name}: “What’ll it be?”` : 'What’ll it be?'), on && [h('div', { class: 'wares', key: 'strong' }, Object.entries(STRONG).map(([id, d]) => h('div', { class: 'line ware', key: id }, h('span', { class: 'cut' }, h('b', null, d.name), h('small', null, `${d.kind}. ${d.does}`)), h('button', { class: `buy${glass === id ? ' on' : ''}`, 'aria-label': `Order: ${d.name}`, disabled: enough, onClick: () => this.order(id) }, glass === id ? 'Another' : 'Order')))), h('p', { class: 'hint', key: 'soft' }, enough ? 'You’ve had enough. Water or coffee sobers you up.' : 'Easy on the head. Water and coffee sober you up.')],
      h('div', { class: 'picks', key: 'p' }, Object.entries(DRINK).map(([id, words]) => h('button', { key: id, class: hold === id ? 'on' : '', onClick: () => this.take(id) }, words)), (hold || glass) && h('button', { key: 'back', onClick: () => this.take(null) }, 'Hand it back')),
      app.street.me && !app.street.me.answer && h('p', { class: 'hint', key: 'more' }, 'Part of the menu is only for people 18 or older. It’s off, and you’ll find it in ', h('button', { class: 'plainlink', onClick: () => { app.props.close(); app.go('settings'); } }, 'Settings'), '.')];
  }
  /** Beside the other buttons, for as long as something's going on. */
  button() { const { app } = this, words = this.words(); if (!words || app.sport.busy) return null; const open = app.props.open?.thing === 'feel'; return h('button', { key: 'feel', class: open ? 'ready' : '', 'aria-expanded': open ? 'true' : 'false', title: 'How you feel, and how to turn it down', onClick: () => { app.props.open = open ? null : { thing: 'feel', key: 'feel', stays: true }; app.change(); } }, icon('star'), words); }
  ways() { const { app, mode } = this; return h('div', { class: 'picks', key: 'ways', role: 'group', 'aria-label': 'Effects on your screen' }, WAYS.map(([id, words]) => h('button', { type: 'button', key: id, class: mode === id ? 'on' : '', 'aria-pressed': mode === id ? 'true' : 'false', onClick: () => { app.run('settings', { feels: id }); this.listen(); app.change(); } }, words))); }
  feelcard() {
    const now = goingOn(this.feel), secs = s => `${Math.ceil(s)} s`, drunk = drunkWords(now.drunk), row = (key, name, small) => h('div', { class: 'line ware', key }, h('span', { class: 'cut' }, h('b', null, name), h('small', null, small)));
    return [h('b', { key: 't' }, 'How you feel'), h('div', { class: 'wares', key: 'w' }, drunk && row('drunk', drunk, 'Wears off by itself'), now.on.map(o => row(o.what, FEELS[o.what].name, `${FEELS[o.what].how}, ${secs(o.left)}`)), now.craving > 0 && row('craving', 'A monkey on your back', `Wears off by itself, ${secs(now.craving)}`)), !drunk && !now.on.length && !now.craving && h('p', { class: 'hint', key: 'none' }, 'Clear as a bell.'), h('p', { class: 'hint', key: 'help' }, 'Water or coffee clears your head, at any bar or coffee machine.'), h('p', { class: 'hint', key: 'q' }, 'Show on my screen'), this.ways()];
  }
  settings() { const { app } = this; return app.street.on ? [h('p', { class: 'hint', key: 'feelwords', style: 'margin:12px 0 6px' }, 'What drinks and Tico Rico’s things do to your view and your walk'), h('select', { key: 'feelways', class: 'input', 'aria-label': 'Effects on your screen', value: this.mode, onChange: e => { app.run('settings', { feels: e.target.value }); this.listen(); } }, WAYS.map(([id, words]) => h('option', { key: id, value: id, selected: this.mode === id }, words)))] : null; }
}
thing('bar', { words: () => 'Get a drink', card: app => app.bar.card() });
thing('feel', { words: () => 'How you feel', card: app => app.bar.feelcard() });
