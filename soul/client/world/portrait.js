// One person, for choosing how you look. Drag to turn them. Uses the graphics card if there is one, and draws by hand if there isn't.
import * as THREE from 'three';
import { Character, ready } from '../characters/character.js';
import { PARTS } from '../characters/look.js';
import { paint, finely, headHeight, headSize } from '../characters/picture.js';

const now = () => performance.now();
export class Portrait {
  constructor(canvas, { drawn = false } = {}) {
    this.canvas = canvas; this.turn = 0.35; this.spin = 0; this.close = 0; this.want = 0; this.one = null; this.next = null;
    if (!drawn) try {
      this.renderer = new THREE.WebGLRenderer({ canvas, antialias: true, alpha: true }); this.renderer.toneMapping = THREE.ACESFilmicToneMapping; this.renderer.toneMappingExposure = 1.1;
      this.scene = new THREE.Scene(); this.camera = new THREE.PerspectiveCamera(20, 1, 0.1, 30);
      const key = new THREE.DirectionalLight('#fff1e4', 2.5), rim = new THREE.DirectionalLight('#ff8f98', 2.2), fill = new THREE.DirectionalLight('#cfe0f0', 0.7); key.position.set(-2.2, 3.2, 3.4); rim.position.set(2.8, 2.2, -2.6); fill.position.set(3, 1, 3);
      this.scene.add(new THREE.HemisphereLight('#dbe7f1', '#5c5049', 1.5), key, rim, fill);
    } catch { this.renderer = null; }
    if (this.renderer) canvas.addEventListener('webglcontextlost', () => { if (!this.gone) this.lost?.(); });
    const off = this.off = new AbortController(), on = (name, f) => canvas.addEventListener(name, f, { signal: off.signal });
    on('pointerdown', e => { this.held = e.clientX; canvas.setPointerCapture(e.pointerId); }); on('pointermove', e => { if (this.held === undefined) return; this.turn += (e.clientX - this.held) * 0.011; this.held = e.clientX; this.stale = true; }); for (const n of ['pointerup', 'pointercancel']) on(n, () => { this.held = undefined; });
    on('keydown', e => { const d = { ArrowLeft: -0.3, ArrowRight: 0.3 }[e.key]; if (d) { this.turn += d; this.stale = true; e.preventDefault(); } });
    const step = now => { this.running = requestAnimationFrame(step); if (now - (this.last ?? 0) < (this.renderer || this.fine ? 30 : 90) || !canvas.clientWidth) return; const dt = Math.min(0.1, (now - (this.last ?? now)) / 1000); this.last = now; this.draw(dt); };
    this.running = requestAnimationFrame(step);
  }
  /** Shows this look from the next picture on, however fast the changes come. */
  wear(look) { const key = JSON.stringify(look); if (key !== this.key) { this.key = key; this.next = { ...look }; } }
  /** 1 for the face, 0 for the whole body. */
  look(close) { this.want = close; }
  play(name) { this.one?.play(name, { once: 2.2, fade: 0.25 }); }
  draw(dt) {
    if (this.next && this.one && (this.next.stance ?? 0) !== (this.stood ?? 0) || this.next && !this.one) { this.stood = this.next.stance ?? 0; this.fresh = true; }
    if (this.next) { if (this.one) this.one.dress(this.next); else { this.one = new Character(this.next); const near = this.renderer ? 0 : 1; if (ready(this.next)) this.one.show(near); else this.one.shown = near; this.scene?.add(this.one.group); } this.next = null; this.stale = true; }
    const { one, canvas } = this; if (!one) return; if (this.fresh) { this.fresh = false; one.change(PARTS.stance[this.stood] ?? 'idle'); } const w = canvas.clientWidth, h = canvas.clientHeight;
    if (Math.abs(this.want - this.close) > 0.002) { this.close += (this.want - this.close) * (1 - Math.exp(-dt * 7)); this.stale = true; }
    const face = headHeight(one), y = 0.94 + (face - 0.94) * this.close, tall = 2.12 + (0.56 * headSize(one) - 2.12) * this.close;
    if (!this.renderer) {      // by hand: only when something changed
      if (!one.levels[one.shown ?? 1]) { this.stale = true; return; }
      // Quick and plain while something changes; every stitch and strand as soon as it holds still.
      if (!this.stale) { if (this.fine && now() - this.changed > 140) { const until = now() + 24; while (now() < until) if (this.fine.next().done) { this.fine = null; break; } } return; } this.stale = false; this.changed = now();
      const k = devicePixelRatio > 1.4 ? 1.5 : 2; if (canvas.width !== Math.round(w * k)) { canvas.width = Math.round(w * k); canvas.height = Math.round(h * k); } one.blinkAt = 9; for (let i = 0; i < 6; ++i) one.update(0.1, 20); const view = { turn: this.turn, view: { y, tall } }; paint(canvas, one, view); this.fine = one.look.who ? null : finely(canvas, one, view); return;
    }
    if (this.w !== w || this.h !== h) { this.w = w; this.h = h; this.renderer.setPixelRatio(Math.min(2, devicePixelRatio)); this.renderer.setSize(w, h, false); this.camera.aspect = w / h; this.camera.updateProjectionMatrix(); }
    one.group.rotation.y = this.turn; one.update(dt, 0); this.camera.position.set(0, y + 0.06, tall / 2 / Math.tan(Math.PI / 18)); this.camera.lookAt(0, y, 0); this.renderer.render(this.scene, this.camera);
  }
  /** Whether there's somebody to see yet. */
  get here() { return !!this.one?.levels[this.one.shown ?? 1]; }
  dispose() { this.gone = true; cancelAnimationFrame(this.running); this.off.abort(); this.one?.dispose(); if (this.renderer) { this.renderer.dispose(); this.renderer.forceContextLoss(); } }
}
