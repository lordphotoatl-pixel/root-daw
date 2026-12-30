// The party games with a picture that moves. Each one is drawn flat here, and in 3D by the scene in its `solid` where there's a graphics card for it.
// Pages only say where somebody aims and how long they held; what comes of it is the server's, and is played back from what it says.
import { LiveView } from './play.js';
import { quietGames } from './seated.js';
import { sound, engine } from '../world/tablesounds.js';
import { TABLE, POCKETS, HEAD, Roll, free } from '../play/cue.js';
import { LANE, SPOTS, Throw } from '../play/lane.js';
import { at as spot, spread } from '../play/board.js';
import { KartsScene } from '../world/race.js';
import { PoolScene, BowlingScene, DartsScene, CeeloScene } from '../world/venue.js';
import { TRACKS, STEP, drive } from '../play/drive.js';
import { drawBoard, drawDie, ballInk, PAINT } from '../play/ink.js';
import { flight, DIE, WALL, LASTS, KNOCKS } from '../play/dice.js';

const { sin, cos, PI, hypot, atan2, max, min, abs, round, exp, sign } = Math, clamp = (v, a, b) => max(a, min(b, v)), mix = (a, b, t) => a + (b - a) * t, turnTo = (a, b, t) => a + atan2(sin(b - a), cos(b - a)) * t, FONT = 'Inter, system-ui, sans-serif';
const typing = e => /INPUT|TEXTAREA|SELECT/.test(e.target?.tagName);

/** What they share: hold and let go, with the mouse, Space or the controller, and a mouse that points without being pressed. */
class Venue extends LiveView {
  constructor(canvas, app, solid) {
    super(canvas, app); this.solid = solid; this.down = new Set(); this.since = performance.now(); const on = (target, name, run) => target.addEventListener(name, run, { signal: this.off.signal }), here = e => { const r = canvas.getBoundingClientRect(); return [e.clientX - r.left, e.clientY - r.top]; }, busy = e => !app.ui.games || app.ui.sheet || e.ctrlKey || e.metaKey || e.altKey || typing(e);
    // Before anything on the page hears of it, so Space never presses a button as well.
    window.addEventListener('keydown', e => { if (busy(e) || !this.on) return; if (e.code === 'Space') { e.preventDefault(); e.stopPropagation(); } if (!e.repeat && !this.down.has(e.code)) { this.down.add(e.code); this.key(e.code, true); } }, { capture: true, signal: this.off.signal });
    window.addEventListener('keyup', e => { if (e.code === 'Space' && !typing(e) && this.down.has('Space')) e.preventDefault(); if (this.down.delete(e.code)) this.key(e.code, false); }, { capture: true, signal: this.off.signal });
    on(window, 'blur', () => { this.down.clear(); this.held = null; });
    on(canvas, 'pointermove', e => { this.point(...here(e), !!e.buttons); }); on(canvas, 'pointerdown', e => { if (e.button) return; canvas.focus({ preventScroll: true }); const p = here(e); this.point(...p, true); this.press_(...p); }); on(canvas, 'pointerup', () => this.lift()); on(canvas, 'pointercancel', () => { this.held = null; });
    if (solid) canvas.addEventListener('webglcontextlost', () => { if (this.scene) this.giveUp('The graphics card dropped out, so here it is from above.'); }, { signal: this.off.signal });
  }
  get view() { return this.table?.view; }
  get on() { return this.view?.phase === 'on'; }
  /** Whether it's your turn, and nothing you did is still on its way to the server. */
  get mine() { const v = this.view; return !!v && v.phase === 'on' && v.you >= 0 && v.turn === v.you && performance.now() > (this.wait ?? 0); }
  /** This computer's idea of the server's clock. */
  get clock_() { return Date.now() + (this.app.state.offset ?? 0); }
  has(...names) { return names.some(n => this.keys.has(n) || this.down.has(n)); }
  steer() {}
  key(code, down) { if (code === 'Space') { if (down) this.begin(); else this.let(); } }
  /** A button on the controller, true when it was for the game. */
  pad(i, down) { if (i !== 0) return false; if (down) this.begin(); else this.let(); return true; }
  point() {}
  press_() { this.begin(); }
  lift() { this.let(); }
  begin() { if (this.mine && !this.held) { this.held = performance.now(); this.started?.(); } }
  let() { const { held } = this; this.held = null; if (held && this.mine) this.fire((performance.now() - held) / 1000); }
  /** Asks the server for something once, and not again before it has had time to answer. */
  ask(move, more) { this.wait = performance.now() + 450; this.app.play('act', { move, ...more }); }
  tell(move, more, every = 200) { const now = performance.now(); if (now - (this.toldAt ?? 0) < every) return; const words = JSON.stringify(more); if (words === this.saidLast) return; this.toldAt = now; this.saidLast = words; this.app.play('act', { move, ...more }); }
  hear(name, loud, side) { if (!quietGames(this.app) && loud > 0.02) sound(name, min(1, loud), side); }
  /** How hard, going up and down again for as long as it's held. */
  get power() { if (!this.held) return 0; const t = (performance.now() - this.held) / 1150 % 2; return t < 1 ? t : 2 - t; }
  bar(p) { const box = this.canvas.parentElement; if (!box) return; let bar = box.querySelector('.charge'); if (!bar) { bar = document.createElement('div'); bar.className = 'charge'; bar.key = 'charge'; bar.append(document.createElement('i')); box.append(bar); } bar.hidden = p === null; if (p !== null) { bar.firstChild.style.width = `${p * 100}%`; bar.classList.toggle('hot', p > 0.84); } }
  /** From one picture to the next: what keys and sticks do, and what's still rolling. */
  live(dt) { const v = this.view; if (this.held && (v.turn !== v.you)) this.held = null; if (this.powered) this.bar(this.held ? this.power : null); }
  step(now) { const dt = min(0.1, (now - (this.before ?? now)) / 1000); this.before = now; this.live(dt, now); return dt; }
  paint(g, w, h, a, b, t, v) { const dt = this.step(this.drawn); g.lineJoin = g.lineCap = 'round'; this.flat(g, w, h, v, dt, a, b, t); }
  giveUp(words) { this.app.ui.flatPitch = true; this.app.toast(words); this.app.change(); }
  paint3(now, w, h, s, a, b, t, v) {
    const { app } = this, Scene = this.constructor.solid; if (!this.scene) try { this.scene = new Scene(this.canvas, this, app.state.settings.quality, [w, h, s]); return; } catch (error) { console.warn(error); this.end(); this.giveUp('This computer can’t draw this in 3D, so here it is from above.'); return; }
    const dt = this.step(now); this.scene.fit(w, h, s); this.scene.draw(now, dt, v, a, b, t); this.canvas.parentElement.classList.toggle('loading', !this.scene.frames); if (!this.scene.frames) { this.since = now; this.slow = 0; return; }
    this.slow = (this.slow ?? 0) * 0.8 + dt * 0.2; if (this.slow > 0.095 && now - this.since > 5000) { this.since = now; const words = app.tooSlow('here it is from above'); if (words) this.giveUp(words); }
  }
  end() { const { scene } = this; this.scene = null; this.bar(null); super.end(); scene?.dispose(); }
}

/** A flat picture in metres: it turns on its side when the page is taller than it's wide. */
function lay(view, g, w, h, wide, deep) { const turned = h > w * 1.1, s = turned ? min(w / deep, h / wide) : min(w / wide, h / deep); g.translate(w / 2, h / 2); if (turned) g.rotate(PI / 2); g.scale(s, s); view.where = (x, z) => turned ? [w / 2 - z * s, h / 2 + x * s] : [w / 2 + x * s, h / 2 + z * s]; view.back = (px, py) => turned ? [(py - h / 2) / s, -(px - w / 2) / s] : [(px - w / 2) / s, (py - h / 2) / s]; return s; }
const disc = (g, x, y, r) => { g.beginPath(); g.arc(x, y, r, 0, 7); }, line = (g, ...p) => { g.beginPath(); g.moveTo(p[0], p[1]); for (let i = 2; i < p.length; i += 2) g.lineTo(p[i], p[i + 1]); g.stroke(); };

// Pool ------------------------------------------------------------------------------------------------------------------------
export const STROKE = 0.34;
export class PoolView extends Venue {
  static solid = PoolScene;
  powered = true;
  angle = 0;
  /** The balls as they lie at this moment, with yours where you're holding it. */
  get balls() { const v = this.view; if (this.roll) return this.roll.sim.balls; if (!this.put) return v.balls; return v.balls.map(b => b.n ? b : { n: 0, ...this.put }); }
  get white() { return this.balls.find(b => b.n === 0); }
  get spin() { return this.app.ui.spin ?? { top: 0, side: 0 }; }
  get placing() { return this.mine && this.view.hand; }
  point(x, y, pressed) { if (!this.back || !this.mine) return; const [px, pz] = this.back(x, y); if (this.dragging && pressed) { this.move(px, pz); return; } if (this.held) return; const { white } = this; if (white && hypot(px - white.x, pz - white.z) > 0.03) this.angle = atan2(pz - white.z, px - white.x); }
  press_(x, y) { if (!this.back) return; const [px, pz] = this.back(x, y), { white } = this; if (this.placing && white && hypot(px - white.x, pz - white.z) < 0.09) { this.dragging = true; return; } this.begin(); }
  key(code, down) { if (code === 'KeyC' && down) this.above = !this.above; super.key(code, down); }
  lift() { if (this.dragging) { this.dragging = false; this.told_ = null; this.tellPlace(); return; } this.let(); }
  move(x, z) { const v = this.view, to = { x: clamp(x, TABLE.R - TABLE.L, v.broke ? TABLE.L - TABLE.R : HEAD.x), z: clamp(z, TABLE.R - TABLE.W, TABLE.W - TABLE.R) }; if (free(v.balls, to.x, to.z)) { this.put = to; this.tellPlace(); } }
  tellPlace() { const { put } = this, now = performance.now(); if (!put || !this.mine) return; clearTimeout(this.later); const send = () => { const words = JSON.stringify(this.put); if (this.put && words !== this.told_) { this.told_ = words; this.placed = performance.now(); this.app.play('act', { move: 'place', ...this.put }); } }; if (now - (this.placed ?? 0) > 160) send(); else this.later = setTimeout(send, 160); }
  fire() { const power = this.last_ ?? 0; if (power < 0.03) return; if (this.put) { this.told_ = null; clearTimeout(this.later); this.app.play('act', { move: 'place', ...this.put }); } const { top, side } = this.spin; this.ask('shoot', { a: this.angle, power, top, side }); this.app.ui.spin = { top: 0, side: 0 }; }
  live(dt, now) {
    const v = this.view; if (this.held) this.last_ = round(this.power * 1000) / 1000; super.live(dt);
    if (!v.hand || !this.mine && performance.now() > (this.wait ?? 0)) this.put = null;
    if (this.mine) {
      const slow = this.has('ShiftLeft', 'ShiftRight') ? 0.12 : 0.75, s = this.stick; if (!this.held) { this.angle += ((this.has('ArrowRight') ? 1 : 0) - (this.has('ArrowLeft') ? 1 : 0) + (v.hand ? 0 : (this.has('KeyD') ? 1 : 0) - (this.has('KeyA') ? 1 : 0))) * slow * dt; if (s && abs(s.x) > 0.05) this.angle += s.x * abs(s.x) * dt * 1.3; if (s && abs(s.y) > 0.5 && abs(s.x) < 0.2) this.angle += s.y * dt * 0.05; }
      const l = this.look; if (l && hypot(l.x, l.y) > 0.25) { this.app.ui.spin = { side: l.x * 0.85, top: l.y * 0.85 }; this.showSpin(); }
      if (v.hand && !this.held) { const x = (this.has('KeyD', 'pad15') ? 1 : 0) - (this.has('KeyA', 'pad14') ? 1 : 0), z = (this.has('KeyS', 'pad13') ? 1 : 0) - (this.has('KeyW', 'pad12') ? 1 : 0); if (x || z) { const { white } = this; this.move(white.x + x * dt * 0.5, white.z + z * dt * 0.5); } }
      this.tell('aim', { a: round(this.angle * 1000) / 1000 }, 240);
    } else if (v.aim !== null && !v.shot) this.angle = turnTo(this.angle, v.aim, 1 - exp(-dt * 9));
    this.rolls(v);
  }
  showSpin() { const { top, side } = this.spin, i = this.canvas.closest('.gametable')?.querySelector('.cueball i'); if (i) i.style.cssText = `left:${50 + side * 42}%;top:${50 - top * 42}%`; }
  pad(i, down) { if (i === 4) { if (down) this.above = !this.above; return true; } if (i >= 12 && this.placing) { const k = `pad${i}`; if (down) this.down.add(k); else this.down.delete(k); return true; } return super.pad(i, down); }
  /** Plays the shot as the server worked it out, at the moment it's at now. */
  rolls(v) {
    const { shot } = v; if (!shot) { this.roll = null; return; } const t = (this.clock_ - shot.at) / 1000 - STROKE;
    if (this.roll?.n !== shot.n) { this.roll = { n: shot.n, sim: new Roll(v.balls, shot), late: t > 1.5, struck: false }; this.angle = shot.a; this.put = null; }
    const { sim } = this.roll; if (t >= 0 && !this.roll.struck) { this.roll.struck = true; if (!this.roll.late) this.hear('cue', 0.3 + shot.power * 0.7); }
    let loud = {}; for (let i = 0; i < 1800 && !sim.over && sim.time < t; ++i) { sim.step(); for (const k of sim.hits) if (!loud[k.kind] || loud[k.kind].loud < k.loud) loud[k.kind] = { ...k }; }
    if (sim.time > t - 0.2) for (const [kind, k] of Object.entries(loud)) this.hear({ ball: 'ballhit', cushion: 'cushion', pocket: 'pocket' }[kind], kind === 'pocket' ? 0.8 : k.loud / 3.5, k.x);
    if (sim.over) this.last = sim.balls;
  }
  /** Where the white ball would go: what it meets first, and which way that one goes. */
  sight(from, a) { const dx = cos(a), dz = sin(a), { R, L, W } = TABLE; let far = min(dx > 0 ? (L - R - from.x) / dx : dx < 0 ? (R - L - from.x) / dx : 9, dz > 0 ? (W - R - from.z) / dz : dz < 0 ? (R - W - from.z) / dz : 9), hit = null; for (const b of this.balls) { if (!b.n) continue; const x = b.x - from.x, z = b.z - from.z, on = x * dx + z * dz, off2 = x * x + z * z - on * on; if (on <= 0 || off2 >= R * R * 4) continue; const d = on - Math.sqrt(R * R * 4 - off2); if (d < far) { far = d; hit = b; } } const x = from.x + dx * far, z = from.z + dz * far; return { x, z, hit, way: hit ? [(hit.x - x) / (2 * R), (hit.z - z) / (2 * R)] : null }; }
  flat(g, w, h, v) {
    const { L, W, R } = TABLE; lay(this, g, w, h, L * 2 + 0.34, W * 2 + 0.34);
    g.fillStyle = '#4a3024'; g.beginPath(); g.roundRect(-L - 0.13, -W - 0.13, L * 2 + 0.26, W * 2 + 0.26, 0.07); g.fill(); g.fillStyle = '#7a2230'; g.fillRect(-L - 0.045, -W - 0.045, L * 2 + 0.09, W * 2 + 0.09); g.fillStyle = '#93303f'; g.fillRect(-L, -W, L * 2, W * 2);
    g.fillStyle = '#0c0f12'; for (const p of POCKETS) { disc(g, p.x, p.z, p.r * 0.98); g.fill(); } g.strokeStyle = 'rgba(255,255,255,.22)'; g.lineWidth = 0.004; line(g, HEAD.x, -W, HEAD.x, W); g.fillStyle = 'rgba(255,255,255,.4)'; disc(g, L / 2, 0, 0.008); g.fill(); for (let i = -3; i <= 3; ++i) if (i) for (const z of [-1, 1]) { disc(g, i * L / 4, z * (W + 0.09), 0.007); g.fill(); }
    const { white, balls } = this, aims = white && !this.roll && (this.mine || v.aim !== null);
    if (aims) { const s = this.sight(white, this.angle), strong = this.mine; g.strokeStyle = `rgba(255,255,255,${strong ? 0.75 : 0.3})`; g.lineWidth = 0.0055; g.setLineDash([0.02, 0.016]); line(g, white.x, white.z, s.x, s.z); g.setLineDash([]); if (strong) { disc(g, s.x, s.z, R); g.stroke(); if (s.hit) line(g, s.hit.x, s.hit.z, s.hit.x + s.way[0] * 0.2, s.hit.z + s.way[1] * 0.2); } }
    if (this.placing) { g.strokeStyle = 'rgba(255,255,255,.8)'; g.lineWidth = 0.006; disc(g, white.x, white.z, R * 1.75); g.stroke(); }
    for (const b of balls) {
      g.fillStyle = 'rgba(20,4,8,.35)'; disc(g, b.x + 0.006, b.z + 0.009, R); g.fill(); g.fillStyle = b.n > 8 ? '#f6f4ee' : ballInk(b.n); disc(g, b.x, b.z, R); g.fill();
      if (b.n > 8) { g.save(); disc(g, b.x, b.z, R); g.clip(); g.fillStyle = ballInk(b.n); g.fillRect(b.x - R, b.z - R * 0.58, R * 2, R * 1.16); g.restore(); } if (b.n) { g.fillStyle = '#fff'; disc(g, b.x, b.z, R * 0.5); g.fill(); g.fillStyle = '#15181b'; g.save(); g.translate(b.x, b.z); g.scale(0.001, 0.001); g.font = `700 ${b.n > 9 ? 16 : 20}px ${FONT}`; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText(b.n, 0, 1); g.restore(); } g.fillStyle = 'rgba(255,255,255,.5)'; disc(g, b.x - R * 0.35, b.z - R * 0.4, R * 0.18); g.fill();
    }
    if (aims || this.roll && !this.roll.struck) { const from = this.roll ? this.view.balls.find(b => !b.n) : white, back = this.pull, dx = cos(this.angle), dz = sin(this.angle), p = d => [from.x - dx * d, from.z - dz * d]; g.lineWidth = 0.017; g.strokeStyle = '#2a1a14'; line(g, ...p(back + 0.55), ...p(back + 1.3)); g.lineWidth = 0.012; g.strokeStyle = '#d9b98c'; line(g, ...p(back + 0.02), ...p(back + 0.56)); g.lineWidth = 0.011; g.strokeStyle = '#5aa9e6'; line(g, ...p(back), ...p(back + 0.012)); }
  }
  /** How far the cue is from the ball: drawn back while it's held, and through it as it's played. */
  get pull() { const { shot } = this.view, rest = TABLE.R + 0.03; if (this.roll && shot) { const t = clamp(((this.clock_ - shot.at) / 1000) / STROKE, 0, 1); return rest + (t < 0.6 ? 0.05 + 0.24 * shot.power * (t / 0.6) : (0.05 + 0.24 * shot.power) * (1 - (t - 0.6) / 0.4)) - (t > 0.98 ? 0.03 : 0); } return rest + (this.held ? 0.03 + this.power * 0.26 : 0); }
}

// Bowling ---------------------------------------------------------------------------------------------------------------------
export const RUNUP = 0.8;
export class BowlingView extends Venue {
  static solid = BowlingScene;
  powered = true;
  stand = 0;
  aim = 0;
  turn = 0;
  point(x, y, pressed) { if (!this.mine) return; const wide = this.canvas.clientWidth; if (pressed && this.from !== undefined) { this.aim = clamp((x - this.from) / (wide * 0.22), -1, 1); return; } if (this.back) this.stand = clamp(this.back(x, y)[0] / 0.4, -1, 1); }
  press_(x) { this.from = x; this.begin(); }
  lift() { this.let(); this.from = undefined; }
  fire() { const power = this.last_ ?? 0; this.ask('bowl', { x: this.stand, a: this.aim, power, spin: this.turn }); }
  pad(i, down) { if (i === 2 || i === 3) { const k = i === 2 ? 'KeyQ' : 'KeyE'; if (down) this.down.add(k); else this.down.delete(k); return true; } return super.pad(i, down); }
  live(dt) {
    const v = this.view, way = (a, b) => (this.has(b) ? 1 : 0) - (this.has(a) ? 1 : 0); if (this.held) this.last_ = round(this.power * 1000) / 1000; super.live(dt);
    if (this.mine) { this.stand = clamp(this.stand + (way('KeyA', 'KeyD') + (this.stick?.x ?? 0)) * dt * 0.8, -1, 1); this.aim = clamp(this.aim + (way('ArrowLeft', 'ArrowRight') + (this.look?.x ?? 0)) * dt * 0.8, -1, 1); this.turn = clamp(this.turn + way('KeyQ', 'KeyE') * dt * 1.2, -1, 1); }
    const { shot } = v; if (!shot) { if (this.roll) { this.roll = null; this.turn = 0; } return; } const t = (this.clock_ - shot.at) / 1000 - RUNUP;
    if (this.roll?.n !== shot.n) this.roll = { n: shot.n, seat: shot.seat, sim: new Throw(shot), late: t > 1.2, let: false }; const { sim } = this.roll; this.roll.t = t; if (t >= 0 && !this.roll.let) { this.roll.let = true; if (!this.roll.late) this.hear('lanedrop', 0.7); }
    let pin = 0, gutter = 0; for (let i = 0; i < 1500 && !sim.over && sim.time < t; ++i) { sim.step(); for (const k of sim.hits) if (k.kind === 'pin') pin += k.loud; else gutter = 1; } if (sim.time > t - 0.25) { if (pin > 0.05 && t - (this.crash ?? -1) > 0.09) { this.crash = t; this.hear('pins', 0.25 + pin * 0.5); } if (gutter) this.hear('gutter', 0.6); } if (t < 0) this.crash = -1;
  }
  /** The pins as they are now: `down` is how long ago each one was knocked over. */
  get pins() { const v = this.view; if (this.roll) return this.roll.sim.pins.map(p => ({ ...p, since: p.down ? this.roll.sim.time - p.down : 0 })); return v.pins.map(i => ({ i, ...SPOTS[i], down: 0, since: 0 })); }
  flat(g, w, h, v) {
    // Seen from behind whoever throws, drawn with nothing but lines.
    const f = min(w * 0.95, h * 1.15), eye = 1.75, back = 2.7, top = h * 0.14, P = (x, z, y = 0) => { const s = f / (z + back); return [w / 2 + x * s, top + (eye - y) * s, s]; }, quad = (x1, z1, x2, z2) => { g.beginPath(); for (const p of [P(x1, z1), P(x2, z1), P(x2, z2), P(x1, z2)]) g.lineTo(p[0], p[1]); g.closePath(); g.fill(); }; this.where = (x, z) => P(x, z).slice(0, 2); this.back = px => [(px - w / 2) / (f / (back + 0.3)), 0];
    g.fillStyle = '#20292f'; g.fillRect(0, 0, w, h); g.fillStyle = '#2b363d'; g.fillRect(0, 0, w, P(0, 21)[1]);
    for (const x of [-1.75, 0, 1.75]) { g.fillStyle = '#171d21'; quad(x - 0.82, -1.6, x + 0.82, 20.5); g.fillStyle = x ? '#8a6f4f' : '#c79a63'; quad(x - LANE.w, -0.02, x + LANE.w, 20); if (x) { g.fillStyle = 'rgba(23,29,33,.45)'; quad(x - LANE.w, 0, x + LANE.w, 20); } }
    g.strokeStyle = 'rgba(90,60,30,.35)'; g.lineWidth = 1; for (let i = -6; i <= 6; ++i) { const p = P(i * 0.08, 0), q = P(i * 0.08, 20); line(g, p[0], p[1], q[0], q[1]); } g.strokeStyle = '#d93848'; g.lineWidth = 3; { const p = P(-LANE.w, 0), q = P(LANE.w, 0); line(g, p[0], p[1], q[0], q[1]); } g.fillStyle = 'rgba(60,34,16,.75)'; for (let i = -3; i <= 3; ++i) { const z = 4.6 - abs(i) * 0.24, a = P(i * 0.13, z + 0.36), b = P(i * 0.13 - 0.03, z), c = P(i * 0.13 + 0.03, z); g.beginPath(); g.moveTo(a[0], a[1]); g.lineTo(b[0], b[1]); g.lineTo(c[0], c[1]); g.fill(); }
    if (this.mine) { const x = this.stand * 0.4, end = x + this.aim * 0.075 * 9, a = P(x, 0.2), b = P(end, 9); g.strokeStyle = 'rgba(255,255,255,.8)'; g.lineWidth = 2.5; g.setLineDash([9, 7]); line(g, a[0], a[1], b[0], b[1]); g.setLineDash([]); }
    const pins = [...this.pins].filter(p => !p.gone).sort((p, q) => q.z - p.z), ball = this.roll?.sim.ball, thrown = this.roll?.let, pin = p => { const [x, y, s] = P(p.x, p.z), k = min(1, p.since * 5); g.save(); g.translate(x, y); g.rotate(k * PI / 2 * (p.x + p.i % 2 * 0.01 >= 0 ? 1 : -1)); g.fillStyle = '#f4f1ea'; g.beginPath(); g.ellipse(0, -0.12 * s, 0.06 * s, 0.12 * s, 0, 0, 7); g.fill(); g.beginPath(); g.ellipse(0, -0.31 * s, 0.032 * s, 0.075 * s, 0, 0, 7); g.fill(); g.fillStyle = '#d93848'; g.fillRect(-0.034 * s, -0.255 * s, 0.068 * s, max(1, 0.02 * s)); g.restore(); }, bowl = (x, z, drop) => { const [px, py, s] = P(x, z); g.fillStyle = 'rgba(0,0,0,.35)'; g.beginPath(); g.ellipse(px, py, 0.12 * s, 0.03 * s, 0, 0, 7); g.fill(); const l = g.createRadialGradient(px - 0.04 * s, py - 0.16 * s, 0.01 * s, px, py - 0.108 * s, 0.12 * s); l.addColorStop(0, '#ef8a94'); l.addColorStop(0.4, '#b5202f'); l.addColorStop(1, '#4c0c14'); g.fillStyle = l; disc(g, px, py - (drop ? 0.02 : 0.108) * s, 0.108 * s); g.fill(); };
    let done = !thrown || ball.z > 20; for (const p of pins) { if (!done && ball.z > p.z) { bowl(ball.x, ball.z, this.roll.sim.gutter); done = true; } pin(p); } if (!done) bowl(ball.x, ball.z, this.roll.sim.gutter); else if (!thrown) { const { shot } = v; bowl(shot ? shot.x : this.mine ? this.stand * 0.4 : 0, 0.15); }
    // The pins from above, closer.
    const s = clamp(w * 0.13, 84, 150), x0 = w - s - 12, y0 = 12, k = s / 1.35, X = x => x0 + s / 2 + x * k, Y = z => y0 + s - 12 - (z - LANE.l + 0.18) * k; g.fillStyle = 'rgba(16,22,27,.72)'; g.beginPath(); g.roundRect(x0, y0, s, s, 12); g.fill(); for (const p of this.pins) { if (p.gone) continue; g.fillStyle = p.down ? 'rgba(244,241,234,.28)' : '#f4f1ea'; disc(g, X(p.x), Y(p.z), 0.06 * k); g.fill(); } if (thrown && ball.z > LANE.l - 0.3 && ball.z < LANE.l + 1) { g.fillStyle = '#d93848'; disc(g, X(ball.x), Y(ball.z), 0.108 * k); g.fill(); }
    if (this.mine) this.gauge(g, 16, h - 26, v);
  }
  gauge(g, x, y) { g.fillStyle = 'rgba(16,22,27,.72)'; g.beginPath(); g.roundRect(x - 6, y - 14, 150, 32, 10); g.fill(); g.fillStyle = '#dfe7ec'; g.font = `600 12px ${FONT}`; g.textAlign = 'left'; g.textBaseline = 'middle'; g.fillText('Turn', x + 2, y + 2); g.fillStyle = 'rgba(255,255,255,.2)'; g.fillRect(x + 42, y, 92, 4); g.fillStyle = '#d93848'; disc(g, x + 88 + this.turn * 44, y + 2, 6); g.fill(); }
}

// Darts -----------------------------------------------------------------------------------------------------------------------
export class DartsView extends Venue {
  static solid = DartsScene;
  aim = [0, 40];
  point(x, y) { if (this.back && this.mine) { const [a, b] = this.back(x, y), d = hypot(a, b), k = min(1, 215 / (d || 1)); this.aim = [a * k, b * k]; } }
  started() { this.app.play('act', { move: 'steady' }); }
  fire() { this.ask('throw', { x: round(this.aim[0] * 10) / 10, y: round(this.aim[1] * 10) / 10 }); }
  live(dt) {
    super.live(dt); const v = this.view; if (this.mine) { const fast = this.has('ShiftLeft', 'ShiftRight') ? 26 : 120, s = this.stick, x = (this.has('ArrowRight', 'KeyD') ? 1 : 0) - (this.has('ArrowLeft', 'KeyA') ? 1 : 0) + (s?.x ?? 0) * abs(s?.x ?? 0), y = (this.has('ArrowUp', 'KeyW') ? 1 : 0) - (this.has('ArrowDown', 'KeyS') ? 1 : 0) + (s?.y ?? 0) * abs(s?.y ?? 0); if (x || y) { const a = [this.aim[0] + x * fast * dt, this.aim[1] + y * fast * dt], k = min(1, 215 / (hypot(...a) || 1)); this.aim = [a[0] * k, a[1] * k]; } }
    const l = v.lately; if (this.seen === undefined) this.seen = l?.id ?? 0; if (l && l.id !== this.seen) { this.seen = l.id; this.flew = performance.now(); this.hit = false; } if (this.flew && !this.hit && performance.now() - this.flew > 260) { this.hit = true; this.hear(l?.times || hypot(l?.x ?? 0, l?.y ?? 0) < 225 ? 'dart' : 'thud', 0.7, (l?.x ?? 0) / 400); }
  }
  /** How far off a dart might land if it were let go now, in millimetres. */
  get off_() { return this.held ? spread((performance.now() - this.held) / 1000) : spread(0); }
  /** How far the newest dart has come, 0 to 1. */
  get flown() { return this.flew ? min(1, (performance.now() - this.flew) / 260) : 1; }
  flat(g, w, h, v) {
    const s = min(w, h) / 480, X = x => w / 2 + x * s, Y = y => h / 2 - y * s; this.where = (x, y) => [X(x), Y(y)]; this.back = (px, py) => [(px - w / 2) / s, (h / 2 - py) / s];
    const l = g.createRadialGradient(w / 2, h / 2, 60 * s, w / 2, h / 2, max(w, h) * 0.6); l.addColorStop(0, '#4a565f'); l.addColorStop(1, '#232c32'); g.fillStyle = l; g.fillRect(0, 0, w, h); g.fillStyle = '#14181b'; disc(g, X(0), Y(0), 226 * s); g.fill(); drawBoard(g, X(0), Y(0), s);
    if (this.mine) { const r = max(5, this.off_ * s), [x, y] = this.aim, a = spot(x, y); g.strokeStyle = '#fff'; g.lineWidth = 2.5; g.shadowColor = 'rgba(0,0,0,.8)'; g.shadowBlur = 4; disc(g, X(x), Y(y), r); g.stroke(); disc(g, X(x), Y(y), 2.5); g.fillStyle = '#fff'; g.fill(); g.font = `600 13px ${FONT}`; g.textAlign = 'center'; g.fillText(a.points ? `${a.times === 3 ? 'Treble ' : a.times === 2 && a.n !== 25 ? 'Double ' : ''}${a.n === 25 ? a.times === 2 ? 'Bull’s-eye' : 'Outer bull' : a.n}` : 'Outside', X(x), Y(y) - r - 9); g.shadowBlur = 0; }
    v.darts.forEach((d, i) => { const k = i === v.darts.length - 1 ? this.flown : 1, x = X(d.x), y = Y(d.y) + (1 - k) * 120 * s, big = 1 + (1 - k) * 3; g.save(); g.translate(x, y); g.scale(big, big); g.strokeStyle = 'rgba(0,0,0,.35)'; g.lineWidth = 3; line(g, 3, 4, 17, 26); g.strokeStyle = '#cfd6db'; g.lineWidth = 2.5; line(g, 0, 0, 8, 13); g.strokeStyle = '#d93848'; g.lineWidth = 6; line(g, 10, 16, 15, 24); g.restore(); });
  }
}
// Cee-lo ----------------------------------------------------------------------------------------------------------------------
export class CeeloView extends Venue {
  static solid = CeeloScene;
  shake() { this.begin(); }
  roll() { if (!this.held) this.begin(); this.let(); }
  started() { this.hear('shake', 0.5); }
  fire() { this.ask('roll'); }
  live(dt) { super.live(dt); const l = this.view.lately, now = performance.now(); if (this.seen === undefined) this.seen = l?.n ?? 0; if (l && l.n !== this.seen) { this.seen = l.n; this.left = now; this.told = 0; } if (this.held && now - (this.shook ?? 0) > 260) { this.shook = now; this.hear('shake', 0.45); } const t = this.age; while (this.left && this.told < KNOCKS.length && KNOCKS[this.told][0] <= t) { const [, name, loud] = KNOCKS[this.told++]; this.hear(name, loud); } }
  /** Seconds since the dice left the hand. */
  get age() { return this.left ? (performance.now() - this.left) / 1000 : 9; }
  flat(g, w, h, v) {
    const s = min(w / 2.4, h / 2.35), X = x => w / 2 + x * s, Y = z => h * 0.72 + (z + 0.02) * s, y0 = Y(WALL), big = 1.75; g.fillStyle = '#3a444b'; g.fillRect(0, 0, w, h); g.fillStyle = 'rgba(255,255,255,.035)'; for (let i = 0; i < 260; ++i) g.fillRect((i * 97.3) % w, y0 + (i * 61.7) % max(1, h - y0), 2, 2);
    g.fillStyle = '#5b2a2c'; g.fillRect(0, 0, w, y0); g.strokeStyle = 'rgba(20,10,12,.5)'; g.lineWidth = 2; const bh = 0.12 * s, bw = 0.34 * s; for (let r = 0; y0 - r * bh > -bh; ++r) { line(g, 0, y0 - r * bh, w, y0 - r * bh); for (let x = r % 2 * bw / 2; x < w; x += bw) line(g, x, y0 - r * bh, x, y0 - (r + 1) * bh); } const l = g.createLinearGradient(0, y0, 0, y0 + 40); l.addColorStop(0, 'rgba(0,0,0,.4)'); l.addColorStop(1, 'rgba(0,0,0,0)'); g.fillStyle = l; g.fillRect(0, y0, w, 40);
    const { lately } = v, holding = this.held || !lately; if (!holding || this.left && this.age < LASTS) lately.dice.forEach((n, i) => { const f = flight(lately.n, i, this.age), moving = f.left > 0.15, face = moving ? 1 + Math.floor(abs(sin(f.left * 3 + i)) * 5.99) : n, r = DIE * big * s; g.fillStyle = 'rgba(0,0,0,.35)'; g.beginPath(); g.ellipse(X(f.x * 1.9) + f.y * 30, Y(f.z) + 6, r * 0.75, r * 0.6, 0, 0, 7); g.fill(); g.save(); g.translate(X(f.x * 1.9), Y(f.z) - (f.y - DIE / 2) * s * 0.6); g.rotate(f.yaw * 0.12 + f.left * 2.2); drawDie(g, face, r); g.restore(); });
    if (this.held) { const j = performance.now() / 34; [-1, 0, 1].forEach(i => { g.save(); g.translate(X(i * 0.1) + sin(j + i) * 7, h - 54 + cos(j * 1.3 + i) * 7); g.rotate(sin(j + i * 2) * 0.6); drawDie(g, 1 + Math.floor(abs(sin(j + i)) * 5.9), DIE * big * s * 0.9); g.restore(); }); }
  }
}
// Karts -----------------------------------------------------------------------------------------------------------------------
const NTH = ['1st', '2nd', '3rd', '4th', '5th', '6th', '7th', '8th'];
const pathOf = track => track.path ??= (() => { const p = new Path2D(); track.points.forEach((q, i) => i ? p.lineTo(q.x, q.z) : p.moveTo(q.x, q.z)); p.closePath(); return p; })();
const kartOf = ([x, z, a, vx, vz, wheel, drift, charge, boost, at, lap, can]) => ({ x, z, a, vx, vz, v: vx * sin(a) + vz * cos(a), wheel, drift, charge, boost, at, lap, can, best: 1 }), STILL = { g: 0, t: 0, d: false };
export class KartsView extends Venue {
  static solid = KartsScene;
  sent = 0;
  said = [{ n: 0, input: STILL, steps: 0 }];
  steps = 0;
  key(code, down) { if (!down) return; if (code === 'KeyE') this.turbo(); if (code === 'KeyR') this.app.play('act', { move: 'reset' }); }
  pad(i, down) { if (i >= 12 || i === 9 || i === 8 || i === 5) return false; if (down && i === 2) this.turbo(); if (down && i === 3) this.app.play('act', { move: 'reset' }); if (i === 0 || i === 1) this.slide = down; return true; }
  press_() {}
  lift() {}
  begin() {}
  turbo() { if (this.me?.can) this.app.play('act', { move: 'turbo' }); }
  /** What's pressed now. To the left is above zero. */
  get wants() {
    const s = this.stick; let t = (this.has('KeyA', 'ArrowLeft') ? 1 : 0) - (this.has('KeyD', 'ArrowRight') ? 1 : 0), g = (this.has('KeyW', 'ArrowUp') ? 1 : 0) - (this.has('KeyS', 'ArrowDown') ? 1 : 0), d = this.has('ShiftLeft', 'ShiftRight', 'Space') || !!this.slide;
    if (s && !t && abs(s.x) > 0.08) t = -round(s.x * 10) / 10; if (this.gas && !g) g = 1; if (this.brake) g = -1; if (this.finger && !t && !g) { const off = (this.finger[0] / this.canvas.clientWidth - 0.5) * 2; g = 1; t = abs(off) < 0.06 ? 0 : -round(clamp(off * 1.5, -1, 1) * 10) / 10; } return { g, t, d };
  }
  live(dt) {
    const v = this.view, track = TRACKS[v.options.track], f = this.frames.at(-1)?.f ?? v.frame, i = v.you, own = i >= 0 && f && !v.seats[i].time; if (this.of_ !== v.start) { this.of_ = v.start; this.me = null; this.sent = 0; this.said = [{ n: 0, input: STILL, steps: 0 }]; this.steps = 0; this.err = [0, 0, 0]; }
    if (!own) { this.me = null; this.still(); this.dash(v, f); return; }
    const w = this.wants, last = this.said.at(-1), now = performance.now(); if ((w.g !== last.input.g || w.t !== last.input.t || w.d !== last.input.d) && now - (this.spoke ?? 0) > 45) { this.spoke = now; const n = ++this.sent; this.said.push({ n, input: w, steps: 0 }); this.app.play('act', { move: 'go', n, g: w.g, w: w.t, d: w.d }); }
    // A new word from the server: start from there, and do again what it hasn't heard yet.
    if (f !== this.heard) { this.heard = f; const k = f.k[i], n = k[12], e = k[13], was = this.me, next = kartOf(k), at = this.said.findIndex(q => q.n === n); if (at >= 0) { this.said.splice(0, at); let left = min(30, max(0, this.said[0].steps - e)); while (left-- > 0) drive(next, this.said[0].input, track); for (const q of this.said.slice(1)) for (let s = min(30, q.steps); s > 0; --s) drive(next, q.input, track); } else if (was) return; if (was) { const ex = was.x + this.err[0] - next.x, ez = was.z + this.err[1] - next.z; this.err = hypot(ex, ez) > 4 ? [0, 0, 0] : [ex, ez, atan2(sin(was.a + this.err[2] - next.a), cos(was.a + this.err[2] - next.a))]; } this.me = next; }
    if (!this.me) return; const t = (this.clock_ - v.start) / 1000 / STEP; if (this.steps < t - 40) this.steps = Math.floor(t) - 1; const knock = this.me.hit; for (; this.steps < t && t > 0; ++this.steps) { drive(this.me, this.said.at(-1).input, track); ++this.said.at(-1).steps; if (this.me.hit > 3 && !knock) this.hear('bump', this.me.hit / 14); }
    const fade = exp(-dt * 9); this.err = this.err.map(n => n * fade); if (this.me.can > (this.cans ?? 0)) this.hear('can', 0.5); this.cans = this.me.can; if (this.me.boost > (this.boosted ?? 0) + 0.3) this.hear('boost', 0.6); this.boosted = this.me.boost; this.hum(); this.dash(v, f);
  }
  /** Your own engine. It starts with a race you sat down for, and stops with it. */
  hum() { const { me } = this; if (!me || quietGames(this.app) || document.hidden || this.view.phase !== 'on') { this.still(); return; } this.humming = true; engine(min(1, abs(me.v) / 25), me.boost > 0 ? 1 : this.wants.g > 0 ? 0.3 : 0); }
  still() { if (this.humming) { this.humming = false; engine(null); } }
  end() { this.still(); super.end(); }
  /** In 3D the small map lies over the picture. */
  paint3(now, w, h, s, a, b, t, v) { super.paint3(now, w, h, s, a, b, t, v); if (!this.scene?.frames || !b?.k) return; const box = this.canvas.parentElement; let c = box?.querySelector('.trackmap'); if (!box) return; if (!c) { c = document.createElement('canvas'); c.className = 'trackmap'; c.key = 'trackmap'; box.append(c); } if (now - (this.mapped ?? 0) < 90) return; this.mapped = now; const W = 170, H = 130; if (c.width !== W * 2) { c.width = W * 2; c.height = H * 2; } const g = c.getContext('2d'); g.setTransform(2, 0, 0, 2, 0, 0); g.clearRect(0, 0, W, H); this.map(g, W, H, TRACKS[v.options.track], this.all(a, b, t), 1); }
  /** Everybody as they're drawn: yours from here, the others a moment ago. */
  all(a, b, t) { const v = this.view; return b.k.map((k, i) => { const o = a.k[i]; if (i === v.you && this.me) { const { me, err } = this; return { ...me, x: me.x + err[0], z: me.z + err[1], a: me.a + err[2], own: true }; } const far = hypot(k[0] - o[0], k[1] - o[1]) > 6; return { ...kartOf(k), x: far ? k[0] : mix(o[0], k[0], t), z: far ? k[1] : mix(o[1], k[1], t), a: turnTo(o[2], k[2], t) }; }); }
  dash(v, f) {
    const box = this.canvas.parentElement, put = (q, words) => { const el = box?.querySelector(q); if (el && el.textContent !== words) el.textContent = words; }; if (!f) return; const at = f.o?.indexOf(v.you) ?? -1; put('[data-place]', at < 0 ? '' : NTH[at]); put('[data-lap]', v.you < 0 ? '' : `Lap ${clamp((this.me?.lap ?? f.k[v.you][10]) + 1, 1, v.options.laps)} of ${v.options.laps}`); put('[data-can]', this.me?.can ? this.me.can > 1 ? 'Two cans' : 'A can' : '');
    const ol = box?.querySelector('[data-order]'), words = (f.o ?? []).map(i => `${i} ${v.seats[i].time ? 1 : 0}`).join(); if (ol && f.o && (ol.dataset.now !== words || ol.childElementCount !== f.o.length)) { ol.dataset.now = words; ol.replaceChildren(...f.o.map((i, n) => { const li = document.createElement('li'), dot = document.createElement('i'), s = v.seats[i]; dot.style.background = PAINT[i]; li.className = i === v.you ? 'you' : ''; li.append(dot, `${n + 1}  ${i === v.you ? 'You' : s.name}${s.time ? ' ✓' : ''}`); return li; })); }
  }
  flat(g, w, h, v, dt, a, b, t) {
    if (!b?.k) return; const track = TRACKS[v.options.track], all = this.all(a, b, t), lead = all[v.you >= 0 ? v.you : b.o?.[0] ?? 0]; this.look_ = this.look_ === undefined ? lead.a : turnTo(this.look_, lead.a, 1 - exp(-dt * 5)); const s = min(w, h * 1.4) / 44, night = v.options.track === 'heights';
    g.fillStyle = night ? '#1d2b2a' : '#3f5a4a'; g.fillRect(0, 0, w, h); g.save(); g.translate(w / 2, h * 0.68); g.scale(s, s); g.rotate(this.look_ + PI); g.scale(1, 1); g.translate(-lead.x, -lead.z); const near = p => hypot(p.x - lead.x, p.z - lead.z) < 46;
    g.fillStyle = 'rgba(255,255,255,.05)'; for (let x = -100; x < 100; x += 12) for (let z = -72; z < 72; z += 12) if ((x + z) / 12 % 2 === 0 && near({ x, z })) g.fillRect(x, z, 12, 12);
    const path = pathOf(track); g.strokeStyle = '#20272c'; g.lineWidth = track.half * 2 + 5.4; g.stroke(path); g.strokeStyle = night ? '#2c4038' : '#557562'; g.lineWidth = track.half * 2 + 5; g.stroke(path); g.lineCap = 'butt'; g.strokeStyle = '#e8ecee'; g.lineWidth = track.half * 2 + 0.7; g.stroke(path); g.strokeStyle = '#d93848'; g.setLineDash([1.6, 1.6]); g.stroke(path); g.setLineDash([]); g.strokeStyle = night ? '#39424b' : '#59636b'; g.lineWidth = track.half * 2; g.stroke(path); g.strokeStyle = 'rgba(255,255,255,.28)'; g.lineWidth = 0.16; g.setLineDash([2.4, 3.2]); g.stroke(path); g.setLineDash([]);
    const p0 = track.points[0], size = 0.75; g.save(); g.translate(p0.x, p0.z); g.rotate(-atan2(p0.tx, p0.tz)); for (let r = 0; r < 2; ++r) for (let i = 0; i * size < track.half * 2; ++i) { g.fillStyle = (i + r) % 2 ? '#f2f5f7' : '#15191c'; g.fillRect(-track.half + i * size, r * size, size, size); } g.restore();
    for (const o of track.pads) if (near(o)) { g.save(); g.translate(o.x, o.z); g.rotate(-o.a); g.fillStyle = 'rgba(240,179,74,.9)'; for (let i = 0; i < 3; ++i) { g.beginPath(); g.moveTo(-1.2, i * 1.1 - 1.6); g.lineTo(0, i * 1.1 - 0.7); g.lineTo(1.2, i * 1.1 - 1.6); g.lineTo(0, i * 1.1 - 1.1); g.fill(); } g.restore(); } track.cans.forEach((o, i) => { if (!b.c[i] || !near(o)) return; g.fillStyle = '#d93848'; disc(g, o.x, o.z, 0.55); g.fill(); g.strokeStyle = '#fff'; g.lineWidth = 0.14; g.stroke(); });
    all.forEach((k, i) => { if (!near(k)) return; g.save(); g.translate(k.x, k.z); g.rotate(-k.a); g.fillStyle = 'rgba(0,0,0,.3)'; g.fillRect(-0.66, -1, 1.5, 2.2); if (k.boost > 0) { g.fillStyle = '#f0b34a'; g.beginPath(); g.moveTo(-0.35, -1.1); g.lineTo(0, -2.1 - Math.random() * 0.7); g.lineTo(0.35, -1.1); g.fill(); } g.fillStyle = '#15191c'; for (const x of [-0.72, 0.72]) for (const z of [-0.7, 0.68]) { g.save(); g.translate(x, z); if (z > 0) g.rotate(-k.wheel * 0.45); g.fillRect(-0.16, -0.3, 0.32, 0.6); g.restore(); } g.fillStyle = PAINT[i]; g.beginPath(); g.moveTo(-0.55, -0.95); g.lineTo(0.55, -0.95); g.lineTo(0.5, 0.45); g.lineTo(0.28, 1.15); g.lineTo(-0.28, 1.15); g.lineTo(-0.5, 0.45); g.fill(); g.fillStyle = '#f3e7dc'; disc(g, 0, -0.2, 0.33); g.fill(); g.strokeStyle = '#15191c'; g.lineWidth = 0.12; g.stroke(); if (k.charge > 0.75) { g.fillStyle = k.charge > 1.6 ? '#d93848' : '#7fc4ff'; for (const x of [-0.75, 0.75]) { disc(g, x, -1.1 - Math.random() * 0.4, 0.22); g.fill(); } } g.restore(); });
    g.restore(); g.font = `600 12px ${FONT}`; g.textAlign = 'center'; const turn = this.look_ + PI; all.forEach((k, i) => { if (k.own || !near(k)) return; const dx = (k.x - lead.x) * s, dz = (k.z - lead.z) * s, x = w / 2 + dx * cos(turn) - dz * sin(turn), y = h * 0.68 + dx * sin(turn) + dz * cos(turn); g.fillStyle = 'rgba(16,22,27,.7)'; const words = v.seats[i].name, l = g.measureText(words).width; g.fillRect(x - l / 2 - 5, y - 1.7 * s - 13, l + 10, 17); g.fillStyle = '#fff'; g.fillText(words, x, y - 1.7 * s); }); this.map(g, w, h, track, all);
  }
  /** The whole track, small, in the corner. */
  map(g, w, h, track, all, s = min(w, h) * 0.0016) { const x = w - 78 * s - (s === 1 ? 7 : 14), y = h - 58 * s - (s === 1 ? 5 : 14); pathOf(track); g.save(); g.translate(x, y); g.scale(s, s); g.lineJoin = 'round'; g.strokeStyle = 'rgba(16,22,27,.75)'; g.lineWidth = 13; g.stroke(track.path); g.strokeStyle = '#dfe7ec'; g.lineWidth = 5; g.stroke(track.path); [...all.keys()].sort((p, q) => (all[p].own ? 1 : 0) - (all[q].own ? 1 : 0)).forEach(i => { g.fillStyle = PAINT[i]; g.strokeStyle = all[i].own ? '#fff' : '#15191c'; g.lineWidth = 2; disc(g, all[i].x, all[i].z, all[i].own ? 7 : 5); g.fill(); g.stroke(); }); g.restore(); }
}

// Beat Pads -------------------------------------------------------------------------------------------------------------------
export const PADS = [{ name: 'Kick', key: 'D', colour: '#d93848', pad: 2 }, { name: 'Snare', key: 'F', colour: '#f0b34a', pad: 0 }, { name: 'Hat', key: 'J', colour: '#63d6a2', pad: 3 }, { name: 'Perc', key: 'K', colour: '#5aa9e6', pad: 1 }];
const KEYS = { KeyD: 0, KeyF: 1, KeyJ: 2, KeyK: 3, ArrowLeft: 0, ArrowDown: 1, ArrowUp: 2, ArrowRight: 3 }, BUTTONS = { 2: 0, 0: 1, 3: 2, 1: 3, 14: 0, 13: 1, 12: 2, 15: 3 }, COMES = 1500;
export class PadsView extends Venue {
  got = new Set();
  lit = [0, 0, 0, 0];
  key(code, down) { if (down && KEYS[code] !== undefined) this.hit(KEYS[code]); }
  pad(i, down) { if (BUTTONS[i] === undefined) return false; if (down) this.hit(BUTTONS[i]); return true; }
  press_(x) { this.hit(clamp(Math.floor((x - this.left_) / this.wide_), 0, 3)); }
  lift() {}
  hit(pad) {
    const v = this.view; if (!v || v.you < 0 || v.phase !== 'on' || !(pad >= 0)) return; const now = performance.now(), ms = round(this.clock_ - v.start); this.lit[pad] = now; this.app.play('act', { move: 'hit', pad, ms }); if (this.of_ !== v.start) { this.of_ = v.start; this.got.clear(); }
    let best = -1; v.chart.forEach(([at, p], i) => { if (p === pad && !this.got.has(i) && abs(at - ms) <= 145 && (best < 0 || abs(at - ms) < abs(v.chart[best][0] - ms))) best = i; }); const off = best < 0 ? 999 : abs(v.chart[best][0] - ms); if (best >= 0) this.got.add(best); this.word = { at: now, pad, words: off <= 45 ? 'Right on it' : off <= 95 ? 'Good' : off <= 145 ? 'Just' : 'Miss', good: off <= 145 };
  }
  flat(g, w, h, v, dt, a, b) {
    if (this.of_ !== v.start) { this.of_ = v.start; this.got.clear(); } const wide = this.wide_ = min(110, w / 4.4), x0 = this.left_ = w / 2 - wide * 2, line_ = h - 74, now = performance.now(), ms = this.clock_ - v.start; g.fillStyle = '#1a2227'; g.fillRect(0, 0, w, h);
    PADS.forEach((p, i) => { const x = x0 + i * wide, glow = max(0, 1 - (now - this.lit[i]) / 220); g.fillStyle = i % 2 ? '#232d34' : '#273239'; g.fillRect(x, 0, wide, h); if (glow) { const l = g.createLinearGradient(0, line_, 0, line_ - 260); l.addColorStop(0, p.colour); l.addColorStop(1, 'rgba(0,0,0,0)'); g.globalAlpha = glow * 0.45; g.fillStyle = l; g.fillRect(x, line_ - 260, wide, 260); g.globalAlpha = 1; } g.strokeStyle = p.colour; g.lineWidth = 3; g.beginPath(); g.roundRect(x + 7, line_ - 15, wide - 14, 30, 9); g.stroke(); if (glow) { g.globalAlpha = glow * 0.6; g.fillStyle = p.colour; g.fill(); g.globalAlpha = 1; } g.fillStyle = 'rgba(255,255,255,.75)'; g.font = `600 14px ${FONT}`; g.textAlign = 'center'; g.fillText(this.app.pads.using ? this.app.pads.name(p.pad) : p.key, x + wide / 2, h - 20); });
    v.chart.forEach(([at, pad], i) => { const off = at - ms; if (off > COMES || off < -260 || this.got.has(i)) return; const y = line_ - off / COMES * line_, x = x0 + pad * wide, late = off < -145; g.globalAlpha = late ? 0.25 : 1; g.fillStyle = PADS[pad].colour; g.beginPath(); g.roundRect(x + 9, y - 11, wide - 18, 22, 8); g.fill(); g.fillStyle = 'rgba(255,255,255,.35)'; g.fillRect(x + 16, y - 7, wide - 32, 3); g.globalAlpha = 1; });
    if (ms < 0) { g.fillStyle = '#fff'; g.font = `700 64px ${FONT}`; g.textAlign = 'center'; g.fillText(Math.ceil(-ms / 1000), w / 2, h * 0.42); } const { word } = this; if (word && now - word.at < 500) { g.globalAlpha = 1 - (now - word.at) / 500; g.fillStyle = word.good ? '#fff' : '#9fb0bb'; g.font = `700 22px ${FONT}`; g.textAlign = 'center'; g.fillText(word.words, w / 2, h * 0.3 - (now - word.at) / 25); g.globalAlpha = 1; }
    v.seats.forEach((s, i) => { const combo = b?.c?.[i] ?? 0, left = v.seats.length > 1 && i === 0, x = v.seats.length < 2 ? x0 - 24 : left ? x0 - 24 : x0 + wide * 4 + 24; if (x0 > 90 && combo > 1) { g.textAlign = v.seats.length < 2 || left ? 'right' : 'left'; g.fillStyle = '#fff'; g.font = `700 34px ${FONT}`; g.fillText(combo, x, h * 0.4); g.fillStyle = '#9fb0bb'; g.font = `500 13px ${FONT}`; g.fillText('in a row', x, h * 0.4 + 20); if (combo > 10) { g.fillStyle = '#f0b34a'; g.fillText(`${1 + Math.floor(min(combo - 1, 40) / 10)} times the points`, x, h * 0.4 + 40); } } const el = this.canvas.closest('.gametable')?.querySelector(`[data-points="${i}"]`), words = (b?.p?.[i] ?? 0).toLocaleString('en-US'); if (el && el.textContent !== words) el.textContent = words; });
    if (v.ms) { g.fillStyle = 'rgba(255,255,255,.15)'; g.fillRect(0, 0, w, 4); g.fillStyle = '#d93848'; g.fillRect(0, 0, w * clamp(ms / v.ms, 0, 1), 4); }
  }
}

// A record, for the games that are listened to --------------------------------------------------------------------------------
export class RecordView extends Venue {
  spin_ = 0;
  get may() { const v = this.view; return this.table?.game === 'sample' && v.phase === 'on' && v.stage === 'play' && v.you >= 0 && v.wait.includes(v.you) && this.clock_ >= v.sound.start && performance.now() > (this.wait ?? 0); }
  key(code, down) { if (!down) return; if (code === 'Space') this.buzz(); const n = /^Digit([1-9])$/.exec(code)?.[1], v = this.view; if (n && v.stage === 'answer' && v.titles?.[n - 1]) this.ask('answer', { pick: n - 1 }); }
  pad(i, down) { if (i !== 0 || !this.may) return false; if (down) this.buzz(); return true; }
  press_() { this.buzz(); }
  lift() {}
  buzz() { if (this.may) { this.hear('ding', 0.6); this.ask('buzz'); } }
  flat(g, w, h, v, dt) {
    const plays = v.stage === 'play' && (!v.sound || this.clock_ >= v.sound.start); this.fast = (this.fast ?? 0) + ((plays ? 1 : 0) - (this.fast ?? 0)) * (1 - exp(-dt * 5)); this.spin_ += this.fast * dt * 3.5; const r = min(w * 0.3, h * 0.42), x = w / 2 - r * 0.12, y = h / 2; g.fillStyle = '#20292f'; g.fillRect(0, 0, w, h);
    g.fillStyle = '#2d383f'; g.beginPath(); g.roundRect(x - r * 1.18, y - r * 1.1, r * 2.72, r * 2.2, 18); g.fill(); g.fillStyle = '#0e1113'; disc(g, x, y, r); g.fill(); g.strokeStyle = 'rgba(255,255,255,.05)'; g.lineWidth = 1; for (let k = 0.42; k < 0.98; k += 0.045) { disc(g, x, y, r * k); g.stroke(); } g.save(); g.translate(x, y); g.rotate(this.spin_); g.fillStyle = 'rgba(255,255,255,.06)'; for (const a of [0, PI]) { g.beginPath(); g.moveTo(0, 0); g.arc(0, 0, r * 0.98, a, a + 0.35); g.fill(); } g.fillStyle = '#d93848'; disc(g, 0, 0, r * 0.34); g.fill(); g.fillStyle = '#fff'; g.font = `700 ${r * 0.17}px ${FONT}`; g.textAlign = 'center'; g.fillText('SOUL', 0, -r * 0.09); g.font = `600 ${r * 0.12}px ${FONT}`; g.fillText(v.stage === 'show' && v.answer ? 'SIDE A' : this.table.game === 'sample' ? '?' : 'FLIP IT', 0, r * 0.2); g.fillStyle = '#0e1113'; disc(g, 0, 0, r * 0.03); g.fill(); g.restore();
    const px = x + r * 1.33, py = y - r * 0.8, turn = 0.28 + 0.24 * this.fast; g.strokeStyle = '#c9d1d6'; g.lineWidth = max(4, r * 0.035); g.save(); g.translate(px, py); g.rotate(turn); line(g, 0, 0, 0, r * 1.12); g.fillStyle = '#c9d1d6'; g.fillRect(-r * 0.05, r * 1.06, r * 0.1, r * 0.17); disc(g, 0, 0, r * 0.1); g.fill(); g.restore();
  }
}
