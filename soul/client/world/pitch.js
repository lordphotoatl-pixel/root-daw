// Football in 3D: the cage, eight characters and a ball, put where the server says they are. It decides nothing: who has the ball,
// how fast anyone is and whether it's a goal all come from the match. Characters are used only as client/characters/README.md describes.
import * as THREE from 'three';
import { Character, load, lookFor, addMove } from '../characters/character.js'; import { stride } from '../characters/steps.js';
import { forSport } from '../characters/look.js';
import { picture, plain, glow, clouds } from './textures.js';
import { sound } from './tablesounds.js';

const DOES = ['', 'slide', 'dive', 'header', 'floored', 'skill'], LASTS = [0, 0.62, 0.75, 0.45, 0.9, 0.42];
const TEAMS = ['#d93848', '#7fb0dc'], KEEPERS = ['#f0b34a', '#63d6a2'], BALL = 0.15;
const { sin, cos, PI, hypot, max, min, exp, abs } = Math, rise = (t, a, b) => { const k = min(1, max(0, (t - a) / (b - a))); return k * k * (3 - 2 * k); };

// Right leg back, through the ball, and down again, on top of whatever the legs were doing.
addMove('kick', (p, t) => {
  const back = rise(t, 0, 0.07) * (1 - rise(t, 0.07, 0.17)), through = rise(t, 0.07, 0.17) * (1 - rise(t, 0.26, 0.46));
  p.turn('spine', 0.1 * through - 0.08 * back, 0.2 * through); p.turn('chest', 0.08 * through, 0.22 * through - 0.15 * back); p.turn('thighR', 0.65 * back - 1.25 * through); p.turn('shinR', 1.3 * back + 0.2 * through); p.turn('footR', 0.35 * through);
  p.turn('thighL', -0.16); p.turn('shinL', 0.3); p.turn('armL', -0.7 * through, 0, 0.75); p.turn('forearmL', -0.5); p.turn('armR', 0.6 * through, 0, -0.45); p.turn('forearmR', -0.6);
});
// Low, with one leg reaching for the ball.
addMove('tackle', (p, t) => {
  const k = rise(t, 0, 0.12) * (1 - rise(t, 0.3, 0.55)); p.shift(0, -0.18 * k * k, 0); p.turn('spine', 0.28 * k); p.turn('head', -0.25 * k);
  p.turn('thighR', -1.35 * k, 0, -0.1 * k); p.turn('shinR', 0.35 * k); p.turn('footR', -0.2 * k); p.turn('thighL', -0.75 * k); p.turn('shinL', 1.8 * k); p.turn('footL', -0.2 * k); p.turn('armL', 0.4 * k, 0, 0.8 * k); p.turn('armR', -0.3 * k, 0, -0.8 * k); p.both('forearm', -0.5 * k);
});
// Feet first along the grass. The body's own lean is put on in draw().
addMove('slide', (p, t) => { const k = rise(t, 0, 0.1); p.turn('spine', 0.35 * k); p.turn('head', 0.5 * k); p.turn('thighR', -0.3 * k); p.turn('shinR', 0.12 * k); p.turn('footR', -0.3 * k); p.turn('thighL', -0.95 * k); p.turn('shinL', 1.75 * k); p.turn('armR', 0.75 * k, 0, -0.5 * k); p.turn('armL', -0.5 * k, 0, 0.9 * k); p.both('forearm', -0.35 * k); });
// Full length, both hands to it.
addMove('dive', (p, t) => { const k = rise(t, 0, 0.13); p.turn('chest', -0.12 * k); p.both('arm', -2.75 * k, 0, 0.12 * k); p.both('forearm', -0.18 * k); p.turn('thighR', -0.45 * k); p.turn('shinR', 0.9 * k); p.turn('thighL', 0.12 * k); p.turn('shinL', 0.35 * k); p.both('foot', 0.5 * k); });
addMove('header', (p, t) => { const back = rise(t, 0, 0.09) * (1 - rise(t, 0.09, 0.18)), on = rise(t, 0.09, 0.18) * (1 - rise(t, 0.28, 0.45)); p.turn('spine', -0.3 * back + 0.35 * on); p.turn('chest', -0.2 * back + 0.25 * on); p.turn('head', -0.35 * back + 0.35 * on); p.both('arm', -0.5 * on + 0.3 * back, 0, 0.75); p.both('forearm', -1.0); p.both('thigh', 0.25); p.both('shin', 1.0); p.both('foot', 0.5); });
addMove('floored', (p, t) => { const k = rise(t, 0, 0.12) * (1 - rise(t, 0.62, 0.9)); p.both('arm', -2.2 * k, 0, 0.5 * k); p.both('forearm', -0.5 * k); p.turn('head', -0.4 * k); p.turn('thighR', 0.2 * k); p.both('shin', 0.5 * k); });
// Head down, hands on knees, for the side that let one in.
addMove('beaten', (p, t) => { const b = sin(t * 2.6) * 0.02; p.shift(0, -0.06, -0.05); p.turn('spine', 0.42 + b); p.turn('chest', 0.28); p.turn('head', 0.2); p.both('thigh', -0.42, 0.05, 0.06); p.both('shin', 0.5); p.both('foot', -0.1); p.both('arm', -0.62, 0, 0.06); p.both('forearm', -0.25); });

const flat = (geometry, material, x, y, z) => { const m = new THREE.Mesh(geometry, material); m.position.set(x, y, z); return m; };
export function sign(words, own) {
  const canvas = document.createElement('canvas'), g = canvas.getContext('2d'), font = '600 40px Inter, "Segoe UI", system-ui, sans-serif'; g.font = font; const w = canvas.width = Math.ceil(g.measureText(words).width) + 48; canvas.height = 64;
  g.font = font; g.textBaseline = 'middle'; g.fillStyle = own ? 'rgba(217,56,72,.9)' : 'rgba(20,27,33,.7)'; g.beginPath(); g.roundRect(1, 1, w - 2, 62, 31); g.fill(); g.fillStyle = '#fff'; g.fillText(words, 24, 34);
  const map = new THREE.CanvasTexture(canvas); map.colorSpace = THREE.SRGBColorSpace; const s = new THREE.Sprite(new THREE.SpriteMaterial({ map, depthWrite: false, depthTest: false, toneMapped: false, fog: false })); s.scale.set(w / 64 * 0.6, 0.6, 1); s.renderOrder = 5; return s;
}

export class Pitch {
  /** Throws if this computer has no 3D to give. */
  constructor(canvas, size, quality, [w, h, ratio]) {
    this.size = size; this.quality = quality; this.men = []; this.ready = false; this.cheering = 0;
    // The canvas gets its size first: changing it afterwards makes the page wait until the graphics card has finished everything else, and sound waits with it.
    const s = this.sharp(ratio); canvas.width = Math.round(w * s); canvas.height = Math.round(h * s);
    this.renderer = new THREE.WebGLRenderer({ canvas, antialias: quality !== 'low', powerPreference: 'high-performance' });
    this.renderer.debug.checkShaderErrors = false;      // asking for them makes the page wait for the graphics card
    this.renderer.toneMapping = THREE.ACESFilmicToneMapping; this.renderer.toneMappingExposure = 1.12; this.renderer.shadowMap.enabled = quality !== 'low'; this.renderer.shadowMap.type = THREE.PCFSoftShadowMap;
    this.scene = new THREE.Scene(); this.scene.fog = new THREE.Fog('#6d7982', 30, 62); this.camera = new THREE.PerspectiveCamera(34, 1, 0.5, 140); this.look = new THREE.Vector3(0, 0, 0); this.at = new THREE.Vector3(0, 12, 26);
    this.scene.add(new THREE.HemisphereLight('#dfe8ee', '#4c5a50', 2.1));
    const sun = this.sun = new THREE.DirectionalLight('#fff6ec', 2.2); sun.position.set(-9, 20, 11); sun.castShadow = quality !== 'low'; sun.shadow.mapSize.setScalar(quality === 'high' ? 2048 : 1024); Object.assign(sun.shadow.camera, { left: -21, right: 21, top: 16, bottom: -16, near: 2, far: 52 }); sun.shadow.bias = -0.0008; sun.shadow.normalBias = 0.03; this.scene.add(sun);
    this.build(); this.gone = false;
    load().then(() => { this.loaded = true; }, () => {});
  }
  build() {
    const { l, w, goal } = this.size, own = this.own = [], add = m => { this.scene.add(m); own.push(m.geometry); return m; }, bar = (x1, y1, z1, x2, y2, z2, r, material) => { const a = new THREE.Vector3(x1, y1, z1), b = new THREE.Vector3(x2, y2, z2), m = flat(new THREE.CylinderGeometry(r, r, a.distanceTo(b), 10), material, 0, 0, 0); m.position.copy(a).lerp(b, 0.5); m.quaternion.setFromUnitVectors(new THREE.Vector3(0, 1, 0), b.sub(a).normalize()); m.castShadow = true; return add(m); };
    const sky = picture('football sky', 1024, 256, (g, W, H) => { const s = g.createLinearGradient(0, 0, 0, H); s.addColorStop(0, 'rgba(109,121,130,0)'); s.addColorStop(0.72, '#6d7982'); g.fillStyle = '#59656e'; g.fillRect(0, 0, W, H); g.globalAlpha = 0.5; g.drawImage(clouds(256, 64), 0, 0, W, H); g.globalAlpha = 1; g.fillStyle = s; g.fillRect(0, 0, W, H); });
    this.scene.background = new THREE.Color('#6d7982'); add(flat(new THREE.CylinderGeometry(70, 70, 60, 40, 1, true), new THREE.MeshBasicMaterial({ map: sky, side: THREE.BackSide, fog: false }), 0, 18, 0));
    // Grass and its lines are one picture. The grain is part of it, so it costs nothing to draw.
    const grass = picture('football grass', 2048, 1280, (g, W, H) => {
      const sx = W / (l * 2 + 4), sz = H / (w * 2 + 2.5), X = x => W / 2 + x * sx, Z = z => H / 2 + z * sz; g.fillStyle = '#2f3b35'; g.fillRect(0, 0, W, H);
      for (let i = 0; i < 12; ++i) { g.fillStyle = i % 2 ? '#2b5a43' : '#32674c'; g.fillRect(X(-l + i * l / 6), Z(-w), l / 6 * sx + 1, w * 2 * sz); }
      for (let i = 0; i < 26000; ++i) { g.fillStyle = i % 2 ? 'rgba(255,255,255,.045)' : 'rgba(0,20,8,.09)'; g.fillRect(Math.random() * W, Math.random() * H, 2, 5); }
      g.strokeStyle = 'rgba(244,247,248,.85)'; g.lineWidth = 6; const box = (x, z, a, b) => g.strokeRect(X(x), Z(z), a * sx, b * sz); box(-l + 0.06, -w + 0.06, l * 2 - 0.12, w * 2 - 0.12); box(-l, -4.6, 4, 9.2); box(l - 4, -4.6, 4, 9.2); g.beginPath(); g.moveTo(X(0), Z(-w)); g.lineTo(X(0), Z(w)); g.stroke(); g.beginPath(); g.ellipse(X(0), Z(0), 3 * sx, 3 * sz, 0, 0, 7); g.stroke(); });
    grass.anisotropy = 8; const ground = add(flat(new THREE.PlaneGeometry(l * 2 + 4, w * 2 + 2.5), new THREE.MeshStandardMaterial({ map: grass, roughness: 0.95 }), 0, 0, 0)); ground.rotation.x = -PI / 2; ground.receiveShadow = true;
    const yard = add(flat(new THREE.CircleGeometry(70, 40), plain('#4b555c', 0.95), 0, -0.02, 0)); yard.rotation.x = -PI / 2;
    // Boards of smoky glass, a crimson line along the top, and netting above. The near side is only a line, so nothing hides behind it.
    const board = new THREE.MeshStandardMaterial({ color: '#2b353d', roughness: 0.25, metalness: 0.2, transparent: true, opacity: 0.86 }), low = new THREE.MeshStandardMaterial({ color: '#2b353d', roughness: 0.3, transparent: true, opacity: 0.3, depthWrite: false }), red = glow('#d93848', 1.6), steel = plain('#aeb8bf', 0.35, 0.8), white = plain('#f3f5f6', 0.4);
    const net = picture('football net', 64, 64, (g, W, H) => { g.clearRect(0, 0, W, H); g.strokeStyle = 'rgba(235,240,243,.85)'; g.lineWidth = 3; g.strokeRect(0, 0, W, H); }), mesh = (a, b, strength) => { const map = net.clone(); map.wrapS = map.wrapT = THREE.RepeatWrapping; map.repeat.set(a * 5, b * 5); map.needsUpdate = true; own.push(map); return new THREE.MeshBasicMaterial({ map, transparent: true, opacity: strength, side: THREE.DoubleSide, depthWrite: false }); };
    const far = -w - 0.1; add(flat(new THREE.BoxGeometry(l * 2 + 0.2, 1.1, 0.08), board, 0, 0.55, far)); add(flat(new THREE.BoxGeometry(l * 2 + 0.2, 0.05, 0.1), red, 0, 1.12, far)); add(flat(new THREE.PlaneGeometry(l * 2, 2.4), mesh(l, 1.2, 0.16), 0, 2.35, far)); add(flat(new THREE.BoxGeometry(l * 2 + 0.2, 0.5, 0.06), low, 0, 0.25, w + 0.1)); add(flat(new THREE.BoxGeometry(l * 2 + 0.2, 0.04, 0.08), red, 0, 0.52, w + 0.1));
    for (const s of [-1, 1]) {
      const deep = w - goal, middle = goal + deep / 2; for (const z of [-middle, middle]) { add(flat(new THREE.BoxGeometry(0.08, 1.1, deep), board, s * (l + 0.1), 0.55, z)); add(flat(new THREE.BoxGeometry(0.1, 0.05, deep), red, s * (l + 0.1), 1.12, z)); }
      const x = s * l, back = s * (l + 1.2), h = 2.1; for (const z of [-goal, goal]) { bar(x, 0, z, x, h, z, 0.06, white); bar(back, 0, z, back, h * 0.75, z, 0.03, steel); bar(x, h, z, back, h * 0.75, z, 0.03, steel); const side = add(flat(new THREE.PlaneGeometry(1.2, h * 0.86), mesh(1, 1, 0.5), s * (l + 0.6), h * 0.43, z)); side.renderOrder = 1; }
      bar(x, h, -goal, x, h, goal, 0.06, white); bar(back, h * 0.75, -goal, back, h * 0.75, goal, 0.03, steel); const behind = add(flat(new THREE.PlaneGeometry(goal * 2, h * 0.75), mesh(2, 1, 0.5), back, h * 0.375, 0)); behind.rotation.y = PI / 2;
    }
    for (let i = 0; i <= 6; ++i) bar(-l + i * l / 3, 0, far - 0.05, -l + i * l / 3, 3.55, far - 0.05, 0.035, steel); bar(-l, 3.55, far - 0.05, l, 3.55, far - 0.05, 0.03, steel);
    const leather = picture('football ball', 256, 128, (g, W, H) => { g.fillStyle = '#f6f7f7'; g.fillRect(0, 0, W, H); g.fillStyle = '#1c242a'; for (let y = 0; y < 3; ++y) for (let x = 0; x < 5; ++x) { g.beginPath(); for (let k = 0; k < 5; ++k) g.lineTo((x + (y % 2) / 2 + 0.25) * W / 5 + cos(k * 1.2566) * 13, (y + 0.5) * H / 3 + sin(k * 1.2566) * 11); g.fill(); } });
    this.ball = add(flat(new THREE.SphereGeometry(BALL, 24, 16), new THREE.MeshStandardMaterial({ map: leather, roughness: 0.45 }), 0, BALL, 0)); this.ball.castShadow = true;
    // Who you are, and how much breath you have: a ring that empties.
    this.ring = add(flat(new THREE.RingGeometry(0.52, 0.62, 64, 1, 0, PI * 2), new THREE.MeshBasicMaterial({ color: '#fff', transparent: true, opacity: 0.95, depthWrite: false, toneMapped: false }), 0, 0.02, 0)); this.ring.rotation.x = -PI / 2; this.ring.visible = false;
  }
  /** Who plays where. One person is made at a time, so that making them never holds up the sound. */
  dress(view, names, people, me) {
    view.men.forEach((m, i) => {
      const was = this.men[i], person = m.id && people.find(p => p.id === m.id), own = lookFor(person?.avatar, m.id ?? `football ${i}`), kit = m.keeper ? { wear: 4, top: KEEPERS[m.team] } : { wear: 5, top: TEAMS[m.team] };
      const look = { ...forSport(own), ...kit, bottom: 4, shoe: 1, shoes: '#f1f1f3', legs: m.keeper ? '#23252e' : TEAMS[m.team] }, key = JSON.stringify(look), words = m.id ? m.id === me ? 'You' : names[m.id] ?? '' : '', man = this.men[i] ??= { x: 0, z: 0, v: 0 };
      if (man.key !== key) { man.key = key; man.look = look; man.due = true; } man.team = m.team; man.keeper = m.keeper;
      if (man.words !== words || !was) { this.drop(man.sign); man.words = words; man.sign = words ? sign(words, m.id === me) : null; if (man.sign) this.scene.add(man.sign); }
    });
  }
  drop(s) { if (!s) return; s.removeFromParent(); s.material.map.dispose(); s.material.dispose(); }
  make(now) {
    if (!this.loaded || now - (this.made ?? 0) < 120) return; const man = this.men.find(m => m.due); if (!man) { this.ready = this.men.length > 0; return; }
    const t = performance.now(); man.due = false; if (man.c) man.c.dress(man.look); else { man.c = new Character(man.look, { alive: false }); man.c.update(0, 100); this.scene.add(man.c.group); man.c.group.position.set(man.x, 0, man.z); } this.made = performance.now(); this.longest = max(this.longest ?? 0, this.made - t);
  }
  sharp(ratio) { return ratio * (this.quality === 'low' ? 0.75 : 1); }
  fit(w, h, ratio) { const s = this.sharp(ratio), key = `${w} ${h} ${s}`; if (key === this.fitted) return; this.fitted = key; const W = Math.round(w * s), H = Math.round(h * s), c = this.renderer.domElement; if (c.width !== W || c.height !== H) this.renderer.setDrawingBufferSize(W, H, 1); this.camera.aspect = w / h; this.camera.fov = min(52, 34 * max(1, 1.5 / this.camera.aspect)); this.camera.updateProjectionMatrix(); }

  /** Draws one moment: between frames a and b, t of the way. Returns where `you` are on the canvas, for the mouse. */
  draw(now, dt, a, b, t, view, w, h) {
    this.make(now); const mix = (x, y) => x + (y - x) * t, ball = [mix(a.b[0], b.b[0]), mix(a.b[1], b.b[1])], high = mix(a.b[3] ?? 0, b.b[3] ?? 0), holder = b.b[2], on = view.phase === 'on';
    // Somebody had the ball and now nobody does: they kicked it. The other side has it: it was taken.
    if (on && this.holder !== undefined && holder !== this.holder) { const from = this.men[this.holder], to = this.men[holder]; const act = (man, move, seconds) => { man.c.change(move, { once: seconds, fade: 0.05 }); man.acting = now + seconds * 1000 - 40; }; if (holder < 0 && from?.c && !(b.s?.[this.holder])) act(from, 'kick', 0.42); else if (from && to?.c && from.team !== to.team && !(b.s?.[holder])) act(to, 'tackle', 0.5); }
    this.hear(view, ball, high, holder, on); this.holder = on ? holder : undefined;
    const goal = view.phase === 'goal' ? view.goals.at(-1) : null, over = view.phase === 'over' && view.score[0] !== view.score[1] ? { team: view.score[0] > view.score[1] ? 0 : 1 } : null, won = goal ?? over;
    this.men.forEach((man, i) => {
      const x = mix(a.m[i][0], b.m[i][0]), z = mix(a.m[i][1], b.m[i][1]), jump = hypot(x - man.x, z - man.z), speed = dt > 0 && jump < 1.5 ? jump / dt : 0; man.v += (speed - man.v) * (1 - exp(-dt * 10)); man.x = x; man.z = z;
      if (man.sign) man.sign.position.set(x, (man.c?.height ?? 1.8) + 0.5, z);
      if (!man.c) return; const c = man.c, turn = Math.atan2(sin(b.m[i][2] - c.group.rotation.y), cos(b.m[i][2] - c.group.rotation.y)); c.group.position.set(x, 0, z); c.group.rotation.y += turn * (1 - exp(-dt * 14));
      const does = won ? 0 : b.s?.[i] ?? 0, what = Math.abs(does); if (what !== man.does) { man.does = what; man.from = now; man.way = does < 0 ? -1 : 1; if (what) c.change(what === 5 ? 'run' : DOES[what], what === 5 ? undefined : { once: LASTS[what] + 0.1, fade: 0.06 }); }
      this.lean(man, what, (now - (man.from ?? 0)) / 1000, dt);
      if (what && what !== 5) { /* the whole body's busy */ } else if (won) c.change(won.team === man.team ? 'cheer' : 'beaten');
      // A kick or a tackle has the whole body for its moment. Running on top would hide it.
      else if (now < man.acting) c.state.phase += dt * 6; else { const kind = stride(c, man.v, dt, { moving: man.v > 0.5 }); c.change(man.v > 0.5 ? kind : man.keeper || on ? 'ready' : 'idle'); }
      c.ground = !what && !won && now >= (man.acting ?? 0); c.flying = c.state.ran ? 1 : 0;
      c.feel(won ? won.team === man.team ? 'hyped' : 'sad' : 'focus');
      // The lens is long, so people look nearer than they are.
      c.update(dt, this.camera.position.distanceTo(c.group.position) * 0.55);
    });
    const dx = ball[0] - this.ball.position.x, dz = ball[1] - this.ball.position.z, moved = hypot(dx, dz); if (moved > 0.0005 && moved < 3) this.ball.quaternion.premultiply(new THREE.Quaternion().setFromAxisAngle(new THREE.Vector3(dz / moved, 0, -dx / moved), moved / BALL)); this.ball.position.set(ball[0], BALL + high, ball[1]);
    const you = this.men[view.you]; this.ring.visible = !!you; if (you) { this.ring.position.set(you.x, 0.025, you.z); this.ring.geometry.setDrawRange(0, Math.ceil(64 * max(0.03, b.p[view.you])) * 6); }
    // Along the side, following the ball, and leaning towards you so you're never out of the picture.
    const { l } = this.size, between = you ? ball[0] * 0.65 + you.x * 0.35 : ball[0], fx = you ? max(you.x - 7.5, min(you.x + 7.5, between)) : between, fz = you ? ball[1] * 0.5 + you.z * 0.5 : ball[1], ease = 1 - exp(-dt * 2.6), apart = you ? hypot(ball[0] - you.x, (ball[1] - you.z) * 1.4) : 8, away = 1 + min(0.5, max(0, apart - 9) * 0.03);
    this.away = (this.away ?? away) + (away - (this.away ?? away)) * ease; this.look.lerp(new THREE.Vector3(max(-l * 0.62, min(l * 0.62, fx)), 0.4, fz * 0.45), this.placed ? ease : 1); this.at.set(this.look.x * 0.94, 8.2 * this.away, this.look.z + 16.5 * this.away); this.placed = true; this.camera.position.copy(this.at); this.camera.lookAt(this.look);
    if (!this.warm) { if (!this.warming && this.ready) { this.warming = true; const go = () => { this.warm = true; }; this.renderer.compileAsync(this.scene, this.camera).then(go, go); } this.camera.updateMatrixWorld(); return null; }
    this.renderer.render(this.scene, this.camera); this.frames = (this.frames ?? 0) + 1;
    if (!you) return null; const p = new THREE.Vector3(you.x, 0, you.z).project(this.camera); return [(p.x + 1) / 2 * w, (1 - p.y) / 2 * h];
  }
  /** Bodies that leave their feet: sliding on one hip, a keeper at full stretch, a jump for a header, a tumble, a turn past somebody. */
  lean(man, what, t, dt) {
    const { body } = man.c, side = man.way * (man.team ? -1 : 1), up = LASTS[what] ? 1 - rise(t, LASTS[what] - 0.2, LASTS[what]) : 0, k = rise(t, 0, 0.12) * up, e = 1 - exp(-dt * 26), go = (o, key, v) => { o[key] += (v - o[key]) * e; };
    go(body.rotation, 'x', what === 1 ? -1.18 * k : what === 4 ? 1.3 * k : 0); go(body.rotation, 'z', what === 2 ? 1.25 * side * rise(t, 0, 0.22) * up : 0); if (what === 5) body.rotation.y = PI * 2 * rise(t, 0, 0.4); else body.rotation.y = 0;
    go(body.position, 'y', what === 1 ? 0.1 * k : what === 4 ? 0.14 * k : what === 2 ? 0.55 * sin(min(1, t / 0.55) * PI) + 0.12 * k : what === 3 ? 0.42 * sin(min(1, t / 0.42) * PI) : 0);
  }
  /** What the ball and the match sound like. The browser's sound is its own, apart from voices and music. */
  hear(view, ball, high, holder, on) {
    const was = this.heard ??= { x: ball[0], z: ball[1], vx: 0, vz: 0, y: 0, holder, phase: view.phase }, vx = ball[0] - was.x, vz = ball[1] - was.z, side = ball[0] / 24, much = hypot(vx, vz), say = (name, loud) => { if (!this.quiet) sound(name, loud, side); };
    if (on && holder !== was.holder) { if (holder < 0) say('kick', min(1, 0.3 + much * 1.1)); else if (was.holder < 0) say('kick', 0.16); }
    else if (on && holder < 0 && much < 3) { if ((vx * was.vx < 0 && abs(was.vx) > 0.08) || (vz * was.vz < 0 && abs(was.vz) > 0.08)) say(Math.abs(ball[0]) > this.size.l - 0.4 && Math.abs(ball[1]) < this.size.goal + 0.3 ? 'post' : 'board', min(1, 0.25 + hypot(was.vx, was.vz) * 1.2)); else if (was.y > 0.12 && high <= was.y && high < 0.08 && !was.low) say('kick', 0.12); }
    if (view.phase !== was.phase) { if (view.phase === 'on' || view.phase === 'over') say('whistle', 0.45); if (view.phase === 'goal') { say('net', 0.6); say('crowd', 0.7); } }
    Object.assign(was, { x: ball[0], z: ball[1], vx: much < 3 ? vx : 0, vz: much < 3 ? vz : 0, low: high < 0.08, y: high, holder, phase: view.phase });
  }
  dispose() {
    this.gone = true; for (const m of this.men) { m.c?.dispose(); this.drop(m.sign); } for (const o of this.own) o.dispose(); this.scene.traverse(o => { if (o.isMesh && o.material.isMeshBasicMaterial) o.material.dispose(); }); this.sun.shadow.map?.dispose(); this.renderer.dispose(); this.renderer.forceContextLoss();
  }
}
