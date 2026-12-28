// Playing pinball: the buttons, the clock, and telling the server what was pressed. Other people's games run here too, a moment behind.
import { h, icon } from './dom.js';
import { Pinball, CODE } from '../play/pinball.js';
import { happened, drawFlat } from '../world/pinball.js';
import { sound } from '../world/tablesounds.js';
import { thing } from './props.js';
import { rumble } from './pads.js';

const RATE = 480, KEYS = { ArrowLeft: 'left', KeyZ: 'left', KeyA: 'left', ShiftLeft: 'left', ArrowRight: 'right', Slash: 'right', KeyD: 'right', ShiftRight: 'right', Space: 'plunger', ArrowDown: 'plunger', ArrowUp: 'nudge', KeyN: 'nudge' }, HOW = { left: [CODE.leftDown, CODE.leftUp], right: [CODE.rightDown, CODE.rightUp], plunger: [CODE.pull, CODE.launch], nudge: [CODE.nudge] }, PAD = { 4: 'left', 6: 'left', 14: 'left', 5: 'right', 7: 'right', 15: 'right', 0: 'plunger', 13: 'plunger', 12: 'nudge', 2: 'nudge' };
const HEARD = { flip: ['flipper', 0.5], bumper: ['bumper', 0.8], sling: ['bumper', 0.55], drop: ['target', 0.7], post: ['target', 0.45], lane: ['ding', 0.5], times: ['chime', 0.8], soul: ['chime', 0.9], jackpot: ['jackpot', 1], extra: ['chime', 1], hole: ['ding', 0.8], out: ['launch', 0.4], launch: ['launch', 0.8], drain: ['drain', 0.7], saved: ['chime', 0.6], nudge: ['thud', 0.6], tilt: ['drain', 1], over: ['chime', 0.5] };

export class Pin {
  constructor(app) {
    this.app = app; this.thing = null; this.games = new Map(); this.top = []; this.down = new Map(); const { core } = app; core.on('pin', m => this.heard(m)); core.on('entered', where => { if (!where?.same) { this.games.clear(); if (this.thing) this.close(true); } else if (this.thing) this.close(); }); addEventListener('blur', () => this.letGo());
    thing('pinball', { words: (a, q) => { const one = this.games.get(q.key); return one && one.by !== a.state.me.id ? `${one.name} is playing` : 'Play pinball'; }, run: (a, q) => this.open(q) });
  }
  get on() { return !!this.thing; }
  get mine() { const one = this.thing && this.games.get(this.thing.key); return one?.by === this.app.state.me?.id ? one : null; }
  say(m) { return this.app.core.do('pin', m); }
  heard(m) {
    const me = this.app.state.me?.id; if (m.top) this.top = m.top;
    if (m.do === 'on') { const game = new Pinball(m.seed), own = m.by.id === me; if (own && !this.thing) { this.say({ do: 'end' }); return; } this.games.set(m.key, { by: m.by.id, name: m.by.name, game, list: own ? [] : m.e, used: 0, until: own ? 0 : m.tick, sent: 0, fresh: [], own, spare: 0 }); if (own) this.over = null; this.app.change(); }
    else if (m.do === 'off') { const one = this.games.get(m.key); this.games.delete(m.key); if (one?.own && this.thing) this.over ??= { score: one.game.score }; this.app.change(); } else if (m.do === 'e') { const one = this.games.get(m.key); if (one && !one.own) { one.list.push(...m.e); one.until = m.tick; } }
    else if (m.do === 'over') { const one = this.games.get(m.key); if (one) one.final = m.score; if (m.by.id === me && this.thing) { this.over = { score: m.score, best: m.top.findIndex(t => t.name === m.by.name && t.score === m.score) }; this.app.change(); } }
  }

  // Stepping up and down -------------------------------------------------------------------------------------------
  open(q) { const { app } = this, one = this.games.get(q.key); if (this.thing || !app.world) return; if (one && one.by !== app.state.me.id) { app.toast(`${one.name} is playing this one`); return; } this.thing = q; this.over = null; app.ui.pin = true; app.ui.emoting = false; app.world.perform(q); this.pace(); this.start(); app.change(); }
  pace() { const { world } = this.app; if (world) world.rate = this.thing && !this.app.sounding && !this.app.picked ? 60 : undefined; }
  start() { this.over = null; this.letGo(); this.say({ do: 'start', key: this.thing.key }); }
  again() { if (!this.games.size) this.say({ do: 'look' }); if (!this.thing) return; const one = this.app.world?.room?.things.find(t => t.key === this.thing.key); if (one) { this.thing = one; this.app.world.perform(one); this.pace(); } else this.close(); }
  close(gone) { if (!this.thing) return; this.letGo(); this.thing = null; this.over = null; this.app.ui.pin = false; this.app.world?.finish(); this.pace(); if (!gone) this.say({ do: 'end' }); this.app.change(); }
  camera() { const { app } = this, look = app.state.settings.look === 'eyes' ? 'over' : 'eyes'; if (app.world) app.world.first = look === 'eyes'; app.run('settings', { look }); }

  // Hands ----------------------------------------------------------------------------------------------------------
  press(what, down, from = what) {
    if (down) { if (this.down.has(from)) return; const already = [...this.down.values()].includes(what); this.down.set(from, what); if (already) return; } else { if (!this.down.delete(from) || [...this.down.values()].includes(what)) return; }
    const one = this.mine, code = HOW[what][down ? 0 : 1]; if (!one || !code) return; if (one.game.over) { if (down && what === 'plunger') this.start(); return; } one.game.input(code); one.fresh.push([one.game.tick, code]);
  }
  letGo() { for (const [from, what] of [...this.down]) this.press(what, false, from); }
  key(e, down) {
    const { app } = this; if (!this.thing || app.ui.sheet || app.ui.page !== 'world') return false; if (down && (e.ctrlKey || e.metaKey || e.altKey)) return false; if (down && e.code === 'Escape') { this.close(); return true; } if (down && e.code === 'KeyV') { if (!e.repeat) this.camera(); return true; } if (down && e.code === 'Enter' && !this.playing) { if (/BUTTON/.test(e.target.tagName ?? '')) return false; this.start(); return true; }
    const what = KEYS[e.code]; if (!what) return false; e.preventDefault(); if (!e.repeat) this.press(what, down, e.code); return true;
  }
  pad(i, down) { if (!this.thing) return; if (PAD[i]) { if (i === 0 && down && !this.playing) this.start(); else this.press(PAD[i], down, 'pad' + i); return; } if (!down) return; if (i === 3) this.camera(); else if (i === 1 || i === 8) this.close(); else if (i === 9 && !this.playing) this.start(); }
  get playing() { const one = this.mine; return !!one && !one.game.over; }

  // Time -----------------------------------------------------------------------------------------------------------
  /** Every frame: this computer's own game goes by the clock, everybody else's as far as is known. */
  step(dt, near) {
    const now = performance.now() / 1000; for (const [key, one] of this.games) {
      const { game } = one; if (game.over) { this.show(one, happened(one, now), key, near); continue; } one.spare += dt * RATE; const ticks = Math.floor(one.spare); one.spare -= ticks;
      if (one.own) { game.run([], game.tick + ticks); if (this.app.ui.sheet) this.letGo(); if (now - one.sent > 0.08 || game.over) { one.sent = now; this.say({ do: 'e', key, tick: game.tick, e: one.fresh.splice(0) }); } }
      else { const behind = one.until - game.tick; one.used = game.run(one.list, Math.min(one.until, game.tick + (behind > RATE * 2 ? 6000 : behind > RATE * 0.35 ? Math.ceil(ticks * 1.15) : ticks)), one.used); if (behind > RATE * 2) { game.events.length = 0; one.spare = 0; } if (one.used > 4000) { one.list.splice(0, one.used); one.used = 0; } }
      this.show(one, happened(one, now), key, near);
    }
    return this;
  }
  show(one, list, key, near) {
    const loud = one.own ? 1 : near?.(key) ?? 0; for (const [what, n, x] of list) { const s = HEARD[what]; if (s && loud > 0.03) sound(s[0], s[1] * loud, (x - 25) / 40); else if (what === 'wall' && loud > 0.03) sound('tick', n * 0.5 * loud, (x - 25) / 40); if (one.own && this.app.pads.using && ['bumper', 'sling', 'drain', 'jackpot'].includes(what)) rumble(what === 'bumper' ? 0.3 : 0.6, 0.4, 90); }
    if (!one.own || !this.thing) return; const { game } = one, el = this.app.root.querySelector('.p-pin'); if (!el) return; const said = `${game.score}|${game.ball}|${game.times}|${one.words}`; if (said !== this.said || el !== this.el) { this.said = said; this.el = el; el.querySelector('.score').textContent = game.score.toLocaleString('en-US'); el.querySelector('.ball').textContent = one.words ?? `Ball ${Math.min(3, game.ball)} of 3${game.times > 1 ? `, ${game.times}×` : ''}`; } if (game.over !== this.wasOver) { this.wasOver = game.over; this.app.change(); }
    const c = this.app.root.querySelector('.p-pinflat canvas'); if (c) drawFlat(c, one, this.thing.item.c?.accent ?? this.thing.item.accent);
  }
}

export function pinPanel(app) {
  const { pin } = app; if (!pin.on || app.ui.editing || app.ui.games) return null; const { over } = pin, one = pin.mine, padded = app.pads.using, p = i => app.pads.name(i), best = pin.top[0], key = (words, k) => h('span', { class: 'does' }, words, h('kbd', null, k)), done = over || one?.game.over;
  const held = what => ({ onPointerDown: e => { e.preventDefault(); e.currentTarget.setPointerCapture(e.pointerId); pin.press(what, true, 'touch' + what); }, onPointerUp: () => pin.press(what, false, 'touch' + what), onPointerCancel: () => pin.press(what, false, 'touch' + what) });
  return [app.world?.flat && one && h('div', { class: 'remote p-pinflat', key: 'pinflat' }, h('canvas', { width: 400, height: 800, 'aria-label': 'The pinball table' })),
    h('section', { class: 'remote long p-pin', key: 'pin', 'aria-label': 'Pinball' }, h('div', { class: 'cut' }, h('b', { class: 'score n' }, (over?.score ?? one?.game.score ?? 0).toLocaleString('en-US')), h('small', { class: 'ball' }, done ? over?.best === 0 ? 'The best score here!' : 'Game over' : 'Ball 1 of 3')), best && h('div', { class: 'cut best', key: 'best' }, h('small', null, 'Best'), h('small', { class: 'n' }, `${best.score.toLocaleString('en-US')}, ${best.name}`)),
      done ? h('button', { key: 'more', class: 'more', onClick: e => { e.currentTarget.blur(); pin.start(); } }, key('Play again', padded ? p(0) : 'Space')) : h('span', { class: 'keys', key: 'keys' }, h('button', { 'aria-label': 'Left flipper', ...held('left') }, key('Left', padded ? p(4) : '←')), h('button', { 'aria-label': 'Right flipper', ...held('right') }, key('Right', padded ? p(5) : '→')), h('button', { title: 'Hold longer for a harder shot', 'aria-label': 'Plunger', ...held('plunger') }, key('Launch', padded ? p(0) : 'Space')), h('button', { title: 'A push. Too many in a row and the machine tilts.', 'aria-label': 'Nudge', ...held('nudge') }, key('Nudge', padded ? p(12) : '↑'))),
      !app.world?.flat && h('button', { key: 'cam', onClick: e => { e.currentTarget.blur(); pin.camera(); } }, key('Camera', padded ? p(3) : 'V')), h('button', { onClick: () => pin.close() }, key('Leave', padded ? p(1) : 'Esc')))];
}
