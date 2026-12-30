// Keyboard, mouse and controllers, all turned into the same few actions. Every button can be changed.
// One button may mean two things: with the ball it's the first, without it the second.
import { padNow, rumble } from '../ui/pads.js';
export const ACTIONS = {
  shoot: ['Shoot, hold and let go', 'ball'], pass: ['Pass', 'ball'], lob: ['Lob for an alley-oop', 'ball'], crossover: ['Crossover', 'ball'], behind: ['Behind the back', 'ball'], spin: ['Spin', 'ball'], stepback: ['Stepback', 'ball'], hesitation: ['Hesitation', 'ball'],
  steal: ['Steal', 'free'], jump: ['Jump, block, rebound', 'free'], guard: ['Guard, hold', 'free'], sprint: ['Sprint, hold', 'both'],
  up: ['Move up', 'both'], down: ['Move down', 'both'], left: ['Move left', 'both'], right: ['Move right', 'both'] };
export const GYM = { press: ['Lift: press and let go', 'gym'], stepLeft: ['Left foot', 'gym'], stepRight: ['Right foot', 'gym'] };
export const FIGHT = { punch: ['Punch. Again and again for a combo', 'fight'], kick: ['Kick', 'fight'], heavy: ['Heavy hit or grab', 'fight'], block: ['Block, hold. With a button: three more moves', 'fight'], dodge: ['Dodge, which way you push', 'fight'], switch: ['Switch to your next style', 'fight'] };
export const DEFAULTS = {
  keys: { up: 'KeyW', down: 'KeyS', left: 'KeyA', right: 'KeyD', sprint: 'ShiftLeft', shoot: 'KeyJ', pass: 'KeyK', lob: 'KeyL', crossover: 'KeyU', behind: 'KeyI', spin: 'KeyO', stepback: 'KeyM', hesitation: 'KeyN', jump: 'KeyJ', steal: 'KeyK', guard: 'KeyL', press: 'KeyJ', stepLeft: 'KeyA', stepRight: 'KeyD', punch: 'KeyJ', kick: 'KeyK', heavy: 'KeyL', block: 'ShiftLeft', dodge: 'Space', switch: 'KeyI' },
  mouse: { shoot: 0, pass: 2, lob: 1, jump: 0, steal: 2, press: 0, punch: 0, kick: 2, heavy: 1 },
  pad: { shoot: 2, pass: 0, lob: 3, jump: 3, steal: 2, guard: 6, sprint: 7, behind: 4, spin: 5, crossover: null, stepback: null, hesitation: null, press: 0, stepLeft: 4, stepRight: 5, punch: 2, kick: 1, heavy: 3, block: 7, dodge: 0, switch: 5 },
  flicks: true, dead: 0.18, vibration: true, sounds: true, camera: 'behind' };
const XBOX = ['A', 'B', 'X', 'Y', 'LB', 'RB', 'LT', 'RT', 'View', 'Menu', 'Left stick', 'Right stick', 'D-pad up', 'D-pad down', 'D-pad left', 'D-pad right', 'Xbox'], PLAY = ['Cross', 'Circle', 'Square', 'Triangle', 'L1', 'R1', 'L2', 'R2', 'Create', 'Options', 'L3', 'R3', 'D-pad up', 'D-pad down', 'D-pad left', 'D-pad right', 'PS', 'Touchpad'];
export const isPlayStation = id => /054c|playstation|dualsense|dualshock|^wireless controller/i.test(id ?? '');
export const padName = (button, id) => button === null || button === undefined ? 'None' : (isPlayStation(id) ? PLAY : XBOX)[button] ?? `Button ${button + 1}`;
export const mouseName = b => b === undefined || b === null ? 'None' : ['Left button', 'Middle button', 'Right button'][b] ?? `Button ${b + 1}`;
export const keyName = code => !code ? 'None' : { ShiftLeft: 'Left Shift', ShiftRight: 'Right Shift', Space: 'Space', ArrowUp: 'Up', ArrowDown: 'Down', ArrowLeft: 'Left', ArrowRight: 'Right' }[code] ?? code.replace(/^(Key|Digit)/, '').replace(/([a-z])([A-Z])/g, '$1 $2');
const LETTERS = { ArrowUp: 'up', ArrowDown: 'down', ArrowLeft: 'left', ArrowRight: 'right' };

export class Input {
  /** press(action, down, info): called once for each press and once for each letting go. ready(): whether anything should listen. */
  constructor({ press, ready, saved = {} }) {
    this.press = press; this.ready = ready; this.set(saved); this.held = new Map(); this.stick = { x: 0, y: 0 }; this.look = { x: 0, y: 0 }; this.buttons = []; this.flicked = false; this.padId = null; this.catching = null; this.with = 'keys';
    this.off = new AbortController(); const on = (name, run) => addEventListener(name, run, { signal: this.off.signal, capture: true });
    on('keydown', e => {
      if (this.catching?.kind === 'keys') { e.preventDefault(); e.stopPropagation(); const done = this.catching.done; this.catching = null; done(e.code === 'Escape' ? undefined : e.code); return; }
      if (!this.ready() || e.ctrlKey || e.metaKey || e.altKey || /INPUT|TEXTAREA|SELECT/.test(e.target.tagName)) return;
      const actions = this.find('keys', e.code); if (!actions.length && !LETTERS[e.code]) return;
      e.preventDefault(); if (!e.repeat) { this.with = 'keys'; this.change(e.code, LETTERS[e.code] ? [...actions, LETTERS[e.code]] : actions, true); } });
    on('keyup', e => { if (this.held.has(e.code)) this.change(e.code, this.held.get(e.code), false); });
    on('blur', () => this.letGo());
    on('gamepadconnected', e => { this.padId = e.gamepad.id; this.onPad?.(e.gamepad.id); }); on('gamepaddisconnected', () => { this.padId = null; this.buttons = []; this.stick = { x: 0, y: 0 }; this.letGo(); this.onPad?.(null); });
  }
  set(saved = {}) { this.map = { ...DEFAULTS, ...saved, keys: { ...DEFAULTS.keys, ...saved.keys }, mouse: { ...DEFAULTS.mouse, ...saved.mouse }, pad: { ...DEFAULTS.pad, ...saved.pad } }; }
  find(kind, code) { return Object.keys(this.map[kind]).filter(a => this.map[kind][a] === code); }
  change(code, actions, down, info) { if (down) this.held.set(code, actions); else this.held.delete(code); if (actions.length) this.press(actions, down, info); }
  letGo() { for (const [code, actions] of [...this.held]) this.change(code, actions, false); }
  mouse(e, down, info) { const code = `mouse ${e.button}`, actions = down ? this.find('mouse', e.button) : this.held.get(code); if (this.catching?.kind === 'mouse' && down) { const { done } = this.catching; this.catching = null; done(e.button); return; } if (actions?.length) { this.with = 'keys'; this.change(code, actions, down, info); } }
  on(action) { for (const list of this.held.values()) if (list.includes(action)) return true; return false; }
  /** Which way someone's pushing: x right, y up, no longer than 1. */
  way() { let x = (this.on('right') ? 1 : 0) - (this.on('left') ? 1 : 0), y = (this.on('up') ? 1 : 0) - (this.on('down') ? 1 : 0); if (!x && !y) ({ x, y } = this.stick); const l = Math.hypot(x, y); return l > 1 ? { x: x / l, y: y / l } : { x, y }; }
  /** Controllers don't say when something happens, so they're looked at every frame. */
  poll() {
    const pad = padNow(); if (!pad || pad.buttons.length < 10) { if (this.buttons.length) { this.buttons.forEach((on, i) => { if (on) this.onFree?.(i, false); }); this.buttons = []; this.stick = { x: 0, y: 0 }; this.look = { x: 0, y: 0 }; for (const [code, actions] of [...this.held]) if (`${code}`.startsWith('pad ')) this.change(code, actions, false); } return null; }
    if (pad.id !== this.padId) { this.padId = pad.id; this.onPad?.(pad.id); }
    const { dead } = this.map, curve = (a, b) => { const l = Math.hypot(a, b); if (l < dead) return { x: 0, y: 0 }; const k = Math.min(1, (l - dead) / (0.95 - dead)) / l; return { x: a * k, y: -b * k }; };
    this.stick = curve(pad.axes[0] ?? 0, pad.axes[1] ?? 0); this.look = curve(pad.axes[2] ?? 0, pad.axes[3] ?? 0); if (this.stick.x || this.stick.y) this.with = 'pad';
    if (!this.stick.x && !this.stick.y && this.ready()) this.stick = { x: (pad.buttons[15]?.pressed ? 1 : 0) - (pad.buttons[14]?.pressed ? 1 : 0), y: (pad.buttons[12]?.pressed ? 1 : 0) - (pad.buttons[13]?.pressed ? 1 : 0) };
    pad.buttons.forEach((b, i) => {
      const down = b.pressed || b.value > 0.45, was = this.buttons[i];
      if (down === !!was) return;
      this.buttons[i] = down; this.with = 'pad';
      if (down && this.catching?.kind === 'pad') { const { done } = this.catching; this.catching = null; done(i); return; }
      const code = `pad ${i}`, actions = down ? this.find('pad', i) : this.held.get(code) ?? [];
      if (down && !this.ready()) { this.onFree?.(i, true); return; }
      if (down) this.change(code, actions, true); else if (this.held.has(code)) this.change(code, actions, false); else this.onFree?.(i, false);
    });
    // The right stick dribbles: sideways, back, or a touch forwards.
    const rx = pad.axes[2] ?? 0, ry = pad.axes[3] ?? 0, far = Math.hypot(rx, ry);
    if (this.map.flicks && far > 0.7 && !this.flicked && this.ready()) { this.flicked = true; this.with = 'pad'; this.press([Math.abs(rx) > Math.abs(ry) ? 'crossover' : ry > 0 ? 'stepback' : 'hesitation'], true, { side: Math.sign(rx) || 1, flick: true }); }
    if (far < 0.35) this.flicked = false;
    return pad;
  }
  shake(strong, weak, ms) { if (this.map.vibration && this.with === 'pad') rumble(strong, weak, ms); }
  /** Waits for the next button of one kind, for changing the controls. */
  next(kind) { return new Promise(done => { this.catching = { kind, done }; }); }
  close() { this.off.abort(); }
}
