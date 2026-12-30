// Draws the games that move, from the positions the server sends, 30 times a second at most, so the sound beside it isn't disturbed.
// Plain 2D drawing, except football where there's a graphics card for it.
import { Pitch } from '../world/pitch.js';
import { quietGames } from './seated.js';
import { Pace, rateFor } from '../world/pace.js';

const DELAY = 90;       // draws a little in the past, so there's always a next position to move towards
const OWN = 1000 / 33;  // pictures a second, unless Settings say otherwise
const mix = (a, b, t) => a + (b - a) * t;

export class LiveView {
  constructor(canvas, app) {
    this.canvas = canvas; this.app = app; this.of = app.state.games?.table?.id; this.frames = []; this.keys = new Set(); this.off = new AbortController();
    app.live?.end();
    const on = (target, name, run) => target.addEventListener(name, run, { signal: this.off.signal });
    this.stop = app.core.on('frame', m => { if (m.id === this.table?.id) { this.frames.push({ at: performance.now(), f: m.f }); if (this.frames.length > 6) this.frames.shift(); } });
    on(window, 'keydown', e => { if (!app.ui.games || app.ui.sheet || e.ctrlKey || e.metaKey || e.altKey || /INPUT|TEXTAREA|SELECT/.test(e.target.tagName)) return; if (/^(Key[WASD]|Arrow|Shift)/.test(e.code)) { this.keys.add(e.code); if (e.code.startsWith('Arrow')) e.preventDefault(); this.steer(); } else if (!e.repeat) this.press(e.code); });
    on(window, 'keyup', e => { this.keys.delete(e.code); this.release(e.code); this.steer(); });
    on(window, 'blur', () => { this.keys.clear(); this.finger = null; this.steer(); });
    const point = e => { const box = canvas.getBoundingClientRect(); this.finger = [e.clientX - box.left, e.clientY - box.top]; this.steer(); };
    on(canvas, 'pointerdown', e => { canvas.setPointerCapture(e.pointerId); point(e); }); on(canvas, 'pointermove', e => { if (this.finger) point(e); });
    for (const name of ['pointerup', 'pointercancel']) on(canvas, name, () => { this.finger = null; this.steer(); });
    this.draw = this.draw.bind(this); requestAnimationFrame(this.draw);
  }
  /** The table this belongs to. There's none any more once somebody has gone straight to another game, until the page is drawn again. */
  get table() { const t = this.app.state.games?.table; return t?.id === this.of ? t : undefined; }
  has(...names) { return names.some(n => this.keys.has(n)); }
  press() {}
  release() {}
  /** Says where to go, but only when that changed. */
  go(more) { const now = JSON.stringify(more), t = performance.now(); if (now === this.told) return; clearTimeout(this.later); if (t - (this.sent ?? 0) < 60) { this.later = setTimeout(() => this.steer(), 60); return; } this.told = now; this.sent = t; if (this.table?.seated) this.app.play('act', { move: 'go', ...more }); }
  now() {
    const want = performance.now() - DELAY, list = this.frames, i = list.findIndex(f => f.at > want);
    if (!list.length) return [this.table.view.frame, this.table.view.frame, 0];
    if (i <= 0) { const f = i === 0 ? list[0].f : list.at(-1).f; return [f, f, 0]; }
    return [list[i - 1].f, list[i].f, (want - list[i - 1].at) / (list[i].at - list[i - 1].at || 1)];
  }
  draw(t) {
    if (this.over) return undefined;
    if (!this.canvas.isConnected) return this.end();
    requestAnimationFrame(this.draw);
    if (document.hidden || !this.table || !(this.pace ??= new Pace()).now(t, rateFor(OWN, this.app.sounding ? OWN : undefined, this.app.picked), !!this.app.picked)) return undefined;
    this.app.drew(t);
    this.drawn = t; if (this.charge) { this.meter(); if (!this.mine && t - this.charge > 250) { this.charge = null; this.meter(); } }
    // Between points the table says where everything is, and older positions don't count.
    if (!['on', 'ready'].includes(this.table.view.phase)) this.frames = [];
    const c = this.canvas, w = c.clientWidth, h = c.clientHeight, s = Math.min(devicePixelRatio, 2);
    if (!w || !h) return undefined;
    if (this.solid) { if (this.finger) this.steer(); return this.paint3(t, w, h, s, ...this.now(), this.table.view); }
    if (c.width !== Math.round(w * s) || c.height !== Math.round(h * s)) { c.width = Math.round(w * s); c.height = Math.round(h * s); }
    const g = c.getContext('2d'); g.setTransform(s, 0, 0, s, 0, 0); g.clearRect(0, 0, w, h);
    if (this.finger) this.steer();
    return this.paint(g, w, h, ...this.now(), this.table.view);
  }
  end() { this.over = true; clearTimeout(this.later); this.stop(); this.off.abort(); if (this.app.live === this) this.app.live = null; }
}

export class PitchView extends LiveView {
  /** With the ball: J is held for how hard, K passes, L lofts it, I turns past somebody. Without it J slides in or heads it, and K tackles. */
  press(code) { const what = { KeyJ: 'shoot', KeyK: 'pass', KeyL: 'lob', KeyI: 'skill' }[code]; if (what) this.does(what); }
  release(code) { if (code === 'KeyJ') this.letFly(); }
  get mine() { const v = this.table?.view, f = this.frames.at(-1)?.f ?? v?.frame; return !!v && v.you >= 0 && f?.b[2] === v.you; }
  /** Whether the ball's in the air nearby, to be met with the head. */
  get above() { const v = this.table?.view, f = this.frames.at(-1)?.f; const m = f?.m[v?.you]; return !!m && f.b[2] < 0 && (f.b[3] ?? 0) > 0.7 && Math.hypot(f.b[0] - m[0], f.b[1] - m[1]) < 4; }
  does(what) {
    if (what === 'shoot') { if (this.mine) { this.charge = performance.now(); this.meter(); return; } what = this.above ? 'shoot' : 'slide'; }
    this.app.play('act', { move: what });
  }
  letFly() { if (!this.charge) return; const power = Math.min(1, (performance.now() - this.charge) / 850); this.charge = null; this.meter(); this.app.play('act', { move: 'shoot', power: Math.round(power * 100) / 100 }); }
  meter() { const box = this.canvas.parentElement; if (!box) return; let bar = box.querySelector('.charge'); if (!bar) { bar = document.createElement('div'); bar.className = 'charge'; bar.key = 'charge'; bar.append(document.createElement('i')); box.append(bar); } bar.hidden = !this.charge; if (this.charge) { const p = Math.min(1, (performance.now() - this.charge) / 850); bar.firstChild.style.width = `${p * 100}%`; bar.classList.toggle('hot', p > 0.84); } }
  steer() {
    let x = (this.has('KeyD', 'ArrowRight') ? 1 : 0) - (this.has('KeyA', 'ArrowLeft') ? 1 : 0), z = (this.has('KeyS', 'ArrowDown') ? 1 : 0) - (this.has('KeyW', 'ArrowUp') ? 1 : 0), run = this.has('ShiftLeft', 'ShiftRight');
    if (!x && !z && this.finger && this.you) { const dx = this.finger[0] - this.you[0], dz = this.finger[1] - this.you[1], d = Math.hypot(dx, dz); if (d > 14) { x = Math.round(dx / d * 8) / 8; z = Math.round(dz / d * 8) / 8; run = d > 130; } }
    const s = this.stick; if (!x && !z && s && (s.x || s.y)) { x = Math.round(s.x * 16) / 16; z = Math.round(-s.y * 16) / 16; run = !!this.sprint; }
    this.go({ x, z, run });
  }
  paint(g, w, h, a, b, t, v) {
    const { l, w: wide, goal } = v.pitch, s = Math.min(w / (l * 2 + 3.4), h / (wide * 2 + 1.2)), X = x => w / 2 + x * s, Y = z => h / 2 + z * s, box = (x, z, bw, bh) => g.strokeRect(X(x), Y(z), bw * s, bh * s);
    for (let i = 0; i < 12; ++i) { g.fillStyle = i % 2 ? '#2b5f45' : '#306a4d'; g.fillRect(X(-l + i * l / 6), Y(-wide), l / 6 * s + 1, wide * 2 * s); }
    g.strokeStyle = 'rgba(242,245,247,.6)'; g.lineWidth = 2; box(-l, -wide, l * 2, wide * 2); g.beginPath(); g.moveTo(X(0), Y(-wide)); g.lineTo(X(0), Y(wide)); g.moveTo(X(3), Y(0)); g.arc(X(0), Y(0), 3 * s, 0, 7); g.stroke(); box(-l, -4.6, 4, 9.2); box(l - 4, -4.6, 4, 9.2);
    for (const side of [-1, 1]) { g.fillStyle = 'rgba(242,245,247,.16)'; g.fillRect(side < 0 ? X(-l - 1.2) : X(l), Y(-goal), 1.2 * s, goal * 2 * s); g.strokeStyle = '#f2f5f7'; g.lineWidth = 3; box(side < 0 ? -l - 1.2 : l, -goal, 1.2, goal * 2); }
    const names = this.table.names, size = Math.max(6, 0.46 * s); this.you = null;
    v.men.forEach((m, i) => {
      const x = X(mix(a.m[i][0], b.m[i][0], t)), y = Y(mix(a.m[i][1], b.m[i][1], t)), turn = b.m[i][2], self = i === v.you;
      if (self) { this.you = [x, y]; g.strokeStyle = '#fff'; g.lineWidth = 2.5; g.beginPath(); g.arc(x, y, size + 5, -Math.PI / 2, -Math.PI / 2 + Math.PI * 2 * Math.max(0.02, b.p[i])); g.stroke(); }
      g.fillStyle = 'rgba(8,14,12,.35)'; g.beginPath(); g.ellipse(x + 2, y + 3, size, size * 0.8, 0, 0, 7); g.fill();
      g.fillStyle = m.team ? '#7fb0dc' : '#d93848'; g.strokeStyle = m.keeper ? '#f0b34a' : 'rgba(255,255,255,.8)'; g.lineWidth = m.keeper ? 3 : 1.5; g.beginPath(); g.arc(x, y, size, 0, 7); g.fill(); g.stroke();
      g.strokeStyle = '#fff'; g.lineWidth = 2; g.beginPath(); g.moveTo(x + Math.sin(turn) * size * 0.35, y + Math.cos(turn) * size * 0.35); g.lineTo(x + Math.sin(turn) * size * 0.95, y + Math.cos(turn) * size * 0.95); g.stroke();
      if (m.id) { g.fillStyle = '#fff'; g.font = '600 12px Inter, system-ui, sans-serif'; g.textAlign = 'center'; g.fillText(self ? 'You' : names[m.id] ?? '', x, y - size - 8); }
    });
    const high = mix(a.b[3] ?? 0, b.b[3] ?? 0, t); if (high > 0.05) { g.fillStyle = 'rgba(8,14,12,.4)'; g.beginPath(); g.arc(X(mix(a.b[0], b.b[0], t)), Y(mix(a.b[1], b.b[1], t)) + 2, Math.max(4, 0.2 * s), 0, 7); g.fill(); }
    g.fillStyle = '#fff'; g.strokeStyle = '#1c242a'; g.lineWidth = 1.5; g.beginPath(); g.arc(X(mix(a.b[0], b.b[0], t)), Y(mix(a.b[1], b.b[1], t)) - high * s * 0.5, Math.max(4, 0.2 * s) * (1 + high * 0.16), 0, 7); g.fill(); g.stroke();
    this.clock(b);
  }
  clock(b) {
    const left = this.canvas.closest('.gametable')?.querySelector('[data-left]'), words = `${Math.floor(b.l / 60)}:${String(b.l % 60).padStart(2, '0')}`; if (left && left.textContent !== words) left.textContent = words;
  }
}

/** The same match in 3D. If it can't be drawn, or not fast enough to leave the sound alone, the pitch from above comes back. */
export class PitchView3D extends PitchView {
  constructor(canvas, app) { super(canvas, app); this.solid = true; canvas.addEventListener('webglcontextlost', () => { if (this.pitch) this.giveUp('The graphics card dropped out, so here’s the pitch from above.'); }, { signal: this.off.signal }); }
  giveUp(words) { this.app.ui.flatPitch = true; this.app.toast(words); this.app.change(); }
  paint3(now, w, h, s, a, b, t, v) {
    if (!this.pitch) try { this.pitch = new Pitch(this.canvas, v.pitch, this.app.state.settings.quality, [w, h, s]); return; } catch (error) { console.warn(error); this.end(); this.giveUp('This computer can’t draw the 3D pitch, so here it is from above.'); return; }
    const dt = Math.min(0.1, (now - (this.before ?? now)) / 1000), { app } = this; this.before = now; this.clock(b);
    this.pitch.quiet = quietGames(app); this.pitch.fit(w, h, s); this.pitch.dress(v, this.table.names, app.state.room?.people ?? [], app.state.me.id); const drawn = this.pitch.frames; this.you = this.pitch.draw(now, dt, a, b, t, v, w, h) ?? null;
    this.canvas.parentElement.classList.toggle('loading', !this.pitch.frames);
    if (!drawn) { this.since = now; this.slow = 0; return; }
    this.slow = this.slow * 0.8 + dt * 0.2; if (this.slow > 0.095 && now - this.since > 5000) { this.since = now; const words = app.tooSlow('here’s the pitch from above'); if (words) this.giveUp(words); }
  }
  end() { const { pitch } = this; this.pitch = null; super.end(); pitch?.dispose(); }
}

export class PongView extends LiveView {
  steer() { let y = (this.has('KeyS', 'ArrowDown') ? 1 : 0) - (this.has('KeyW', 'ArrowUp') ? 1 : 0); if (!y && this.finger && this.bat !== undefined) { const d = this.finger[1] - this.bat; y = Math.abs(d) < 10 ? 0 : Math.sign(d); } if (!y && this.stick && Math.abs(this.stick.y) > 0.3) y = -Math.sign(this.stick.y); this.go({ y }); }
  paint(g, w, h, a, b, t, v) {
    const s = Math.min(w / 3.3, h / 2.05), X = x => w / 2 + x * s, Y = y => h / 2 + y * s;
    g.fillStyle = '#121a20'; g.fillRect(X(-1.6), Y(-1), 3.2 * s, 2 * s); g.fillStyle = 'rgba(214,228,240,.25)'; for (let y = -0.95; y < 1; y += 0.13) g.fillRect(X(0) - 1.5, Y(y), 3, 0.07 * s);
    [0, 1].forEach(i => { const y = Y(mix(a.p[i], b.p[i], t)); if (i === v.you) this.bat = y; g.fillStyle = i === v.you ? '#d93848' : '#dfe7ec'; g.beginPath(); g.roundRect(X(i ? 1.5 : -1.5) - 5, y - 0.18 * s, 10, 0.36 * s, 4); g.fill(); });
    g.fillStyle = '#fff'; g.beginPath(); g.arc(X(mix(a.b[0], b.b[0], t)), Y(mix(a.b[1], b.b[1], t)), 0.032 * s, 0, 7); g.fill();
  }
}
