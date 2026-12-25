// People at an instrument: where they stand or sit for it, what's in their hands, and hands that go where the notes are.
import * as THREE from 'three';
import { Kit, guitarBody } from './models.js';
import { plain } from './textures.js';
import { STRINGS, KIT } from '../sound/instruments.js'; import { addMove } from '../characters/character.js'; import { Hands, Torso } from './hands.js';
const { sin, cos, max, min, exp, abs, PI } = Math, V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z);

/** What can be played in a room, and what it says when you walk up to it. at: where you go, in its own measures: across, out, facing, how high, and the pose. */
export const PLAYABLE = {
  piano: { words: 'Play the piano', at: [0, 1.12, PI, 0.05, 12] }, synth: { words: 'Play the synth', at: [0, 0.55, PI, 0, 11] },
  guitar: { words: 'Play the guitar', at: [0, 0.72, 0, 0, 13] }, bass: { words: 'Play the bass', at: [0, 0.72, 0, 0, 13] }, drums: { words: 'Play the drums', at: [0, -0.84, 0, 0.1, 14] },
  turntable: { words: 'Step up to the decks', at: [0, -0.5, 0, 0, 15] } };
export const PLAYPOSE = { 11: 'synth', 12: 'piano', 13: 'guitar', 14: 'drums', 15: 'dj', 16: 'pinball' };
const STANDS = { desk: [0, 0.98, PI, 0.08, 5], pinball: [0, 0.86, PI, 0, 16], mic: [0, -0.4, 0, 0, 0] };
/** Where somebody goes to play this item. */
export function spotFor(item) { let [x, z, a, y, pose] = STANDS[item.k] ?? PLAYABLE[item.k].at; if (item.flip) { z = -z; a += PI; } y += item.y ?? 0; const c = cos(item.r), s = sin(item.r); return { x: item.x + x * c + z * s, z: item.z - x * s + z * c, a: item.r + a, y, pose }; }

/** Where each piece of the kit is, seen from the stool: across (left is plus), up, ahead, and the hand that plays it. The right hand crosses over to the hats, as most drummers do. */
const PIECES = { [KIT.snare]: [0.05, 0.672, 0.43, 'L'], [KIT.rim]: [0.13, 0.685, 0.36, 'L'], [KIT.clap]: [0.02, 0.672, 0.47, 'L'], [KIT.closed]: [0.37, 0.94, 0.56, 'R'], [KIT.open]: [0.35, 0.945, 0.54, 'R'], [KIT.high]: [0.21, 0.835, 0.76, ''], [KIT.mid]: [-0.19, 0.845, 0.76, ''], [KIT.low]: [-0.53, 0.612, 0.42, 'R'], [KIT.crash]: [0.36, 1.13, 0.7, 'L'], [KIT.ride]: [-0.47, 1.06, 0.6, 'R'] };
/** Where the keys are for whoever stands or sits there: how high, how far ahead, and where a note is across. */
const BOARD = { piano: [0.727, 0.395, note => -(note - 64.5) / 87 * 1.24], synth: [0.959, 0.405, note => -max(-0.55, min(0.55, (note - 60) / 52))] };
const REST = { piano: [0.2, 0.73, 0.4], synth: [0.17, 0.96, 0.4], drums: [0.09, 0.672, 0.43], dj: [0.16, 1, 0.42], pinball: [0.37, 0.86, 0.36] }, REACH = 0.3, UP = V(0, 1, 0), PICK = new THREE.Quaternion().setFromUnitVectors(UP, V(0, 0, 1));

/** What the rest of the body does: leans in over the work, looks down at it, sits with knees apart, and keeps time with a foot. */
addMove('at an instrument', (p, t, s) => {
  const w = s.work; if (!w) return; p.turn('spine', w.lean * 0.55, w.turn * 0.4, w.side * 0.5); p.turn('chest', w.lean * 0.45, w.turn * 0.6, w.side * 0.5); p.turn('neck', w.look * 0.45 - w.lean * 0.3 + w.nod * 0.1, w.aside * 0.4, 0); p.turn('head', w.look * 0.55 - w.lean * 0.3 + w.nod * 0.12, w.aside * 0.6, 0);
  const k = w.crouch; p.both('thigh', -k, w.apart, 0); if (k > 0.001) { p.both('shin', k * 2); p.both('foot', -k); p.shift(0, -0.815 * (1 - cos(k)), 0); } p.turn('footL', -w.footL * 0.28); p.turn('footR', -w.footR * 0.28);
});
const LOOKS = { piano: 0.42, synth: 0.34, guitar: 0.24, bass: 0.24, drums: 0.2, dj: 0.32, pinball: 0.36 };

export class Playing {
  constructor(avatar, kind) {
    this.avatar = avatar; this.kind = kind; this.paint = avatar.paint; this.t = 0; this.held = new Map(); this.nod = 0; this.fret = 4; this.strum = 0; this.way = 1; this.hands = { L: this.rest('L'), R: this.rest('R') }; this.parts = []; this.fit = new Hands(avatar);
    this.work = avatar.character.state.work = { lean: 0, crouch: 0, side: 0, turn: 0, look: LOOKS[kind] ?? 0, aside: kind === 'guitar' || kind === 'bass' ? 0.3 : 0, nod: 0, apart: kind === 'drums' ? 0.5 : kind === 'piano' ? 0.1 : 0, footL: 0, footR: 0 }; avatar.character.play('at an instrument', { over: true, fade: 0.3 });
    if (kind === 'guitar' || kind === 'bass') { const kit = new Kit(); this.neck = guitarBody(kit, avatar.paint ?? (kind === 'bass' ? '#b3a077' : '#b3452c'), kind === 'bass'); this.guitar = kit.group; avatar.group.add(this.guitar); this.parts.push(this.guitar);
      if (kind === 'guitar') { const m = this.plectrum = new THREE.Mesh(new THREE.CylinderGeometry(0.0125, 0.002, 0.026, 3), plain('#f0d9a0', 0.35)); m.scale.z = 0.12; avatar.group.add(m); this.parts.push(m); } }
    if (kind === 'drums') this.sticks = ['L', 'R'].map(() => { const m = new THREE.Mesh(new THREE.CylinderGeometry(0.0055, 0.0085, 0.4, 10), plain('#d9b47c', 0.6)); m.castShadow = true; avatar.group.add(m); this.parts.push(m); return m; });
  }
  /** Hangs the guitar on them: its body against theirs by the right hip, the neck up to the left, tipped a little so they can see the strings. */
  place() {
    const c = this.avatar.character, mesh = c.levels[c.shown ?? 1]; if (!mesh) return false; const k = c.scale; const own = !!this.avatar.eyes; if (this.torso?.who === c.joints && this.own === own) return true; this.own = own;
    const body = this.torso = new Torso(c); body.who = c.joints; const g = this.guitar, isBass = this.kind === 'bass', size = max(0.72, min(1.06, k)), up = c.joints[0][1] * k + 0.115 * k, across = (isBass ? -0.17 : -0.12) * k; g.scale.setScalar(size); g.rotation.set(0.1, own ? -0.5 : -0.2, isBass ? -1.02 : -1.12, 'ZYX');
    let front = 0; for (const y of [-0.14, -0.07, 0, 0.07, 0.14]) for (const x of [-0.1, -0.03, 0.04]) front = max(front, body.out(x * k, up + y * k, 1)); g.position.set(0, 0, 0); g.updateMatrix(); const mid = V(0, 0.42, 0).applyMatrix4(g.matrix); g.position.set(across - mid.x, up - mid.y, front + 0.05 * size - mid.z); g.updateMatrix(); this.strap(body); return true;
  }
  /** A strap from the horn, over the left shoulder, across the back and round to the other end. */
  strap(body) {
    this.belt?.removeFromParent(); this.belt?.geometry.dispose(); const k = body.k, g = this.guitar, horn = V(-0.15, 0.645, -0.012).applyMatrix4(g.matrix), pin = V(0, 0.215, -0.004).applyMatrix4(g.matrix), sx = 0.122 * k, top = body.top(sx) + 0.01, points = [[horn, V(0, 0, 1)]];
    for (const t of [0.3, 0.55, 0.78]) { const x = horn.x + (sx - horn.x) * t, y = horn.y + (top - 0.03 - horn.y) * t; points.push([V(x, y, max(body.out(x, y, 1), horn.z * (1 - t) - 0.05) + 0.017), V(0, 0.2 * t, 1)]); }
    points.push([V(sx, top + 0.004, -0.012 * k), V(0, 1, 0)]); const low = V(-0.16 * k, pin.y + 0.07 * k, 0);
    for (const t of [0.15, 0.4, 0.65, 0.9]) { const x = sx + (low.x - sx) * t, y = top - 0.02 + (low.y - top) * t; points.push([V(x, y, body.out(x, y, -1) - 0.014), V(0, 0, -1)]); }
    { let side = 0; for (const s of body.spots) if (abs(s[1] * k - pin.y - 0.03) < 0.04) side = min(side, s[0] * k); points.push([V(side - 0.012, pin.y + 0.03, 0), V(-1, 0, 0)]); } points.push([pin, V(-1, 0, 0.4)]);
    const path = new THREE.CatmullRomCurve3(points.map(p => p[0]), false, 'centripetal'), n = 60, at = [], normal = [], index = []; for (let i = 0; i <= n; ++i) { const u = i / n, p = path.getPoint(u), way = path.getTangent(u), f = u * (points.length - 1), j = min(points.length - 2, Math.floor(f)), out = points[j][1].clone().lerp(points[j + 1][1], f - j).normalize(), s = way.cross(out).normalize().multiplyScalar(0.023); for (const q of [-1, 1]) { at.push(p.x + s.x * q, p.y + s.y * q, p.z + s.z * q); normal.push(out.x, out.y, out.z); } if (i < n) index.push(i * 2, i * 2 + 1, i * 2 + 2, i * 2 + 1, i * 2 + 3, i * 2 + 2); }
    const geometry = new THREE.BufferGeometry(); geometry.setAttribute('position', new THREE.Float32BufferAttribute(at, 3)); geometry.setAttribute('normal', new THREE.Float32BufferAttribute(normal, 3)); geometry.setIndex(index); this.belt = new THREE.Mesh(geometry, plain('#2b211c', 0.85, 0, { side: THREE.DoubleSide })); this.belt.castShadow = true; this.avatar.group.add(this.belt); if (!this.parts.includes(this.belt)) this.parts = [...this.parts.filter(p => p.parent), this.belt];
  }
  rest(side) { const [x, y, z] = REST[this.kind] ?? [0.2, 1, 0.3], s = side === 'L' ? 1 : -1; return { x: s * x, y, z, tx: s * x, ty: y, tz: z, dip: 0, last: -9, finger: 'index' }; }
  /** Notes they've just played. */
  hit(list) {
    const moved = new Set();
    for (const [note, vel, string] of [...list].sort((a, b) => a[0] - b[0])) {
      if (note > 127) continue; if (!vel) { this.held.delete(note); continue; } this.held.set(note, this.t); this.nod = max(this.nod, vel / 127);
      if (this.kind === 'drums') {
        if (note === KIT.kick) this.work.footR = 1; if (note === KIT.foot) this.work.footL = 1; const p = PIECES[note]; if (!p) continue;
        const side = p[3] || (this.hands.L.last < this.hands.R.last ? 'L' : 'R'), other = side === 'L' ? 'R' : 'L', use = moved.has(side) && !moved.has(other) ? other : side; moved.add(use); Object.assign(this.hands[use], { tx: p[0], ty: p[1], tz: p[2], dip: 1, last: this.t, hard: vel / 127 }); continue;
      }
      if (this.guitar) { this.strum = 1; this.way = -this.way; const open = (STRINGS[this.kind][string] ?? note - 5), fret = max(0, min(15, note - open)); this.string = string ?? 0; if (fret) this.fret += (fret - this.fret) * 0.7; continue; }
      if (!BOARD[this.kind]) continue; const x = BOARD[this.kind][2](note), { L, R } = this.hands;
      // Whichever hand has it under its fingers plays it; otherwise the nearer one moves, and hands don't cross.
      const cost = (h, other, s) => max(0, abs(h.tx - x) - 0.07) + (moved.has(h) && abs(h.tx - x) > 0.09 ? 0.5 : 0) + ((x - other.tx) * s < 0 ? 1 : 0), h = cost(L, R, 1) <= cost(R, L, -1) ? L : R, off = x - h.tx, in_ = h === L ? -1 : 1; moved.add(h);
      if (abs(off) > 0.07) h.tx = x - Math.sign(off) * 0.035; const o = (x - h.tx) * in_; h.finger = o > 0.045 ? 'thumb' : o > 0.012 ? 'index' : 'grip'; Object.assign(h, { ty: BOARD[this.kind][0], tz: BOARD[this.kind][1], dip: 1, last: this.t });
    }
  }
  /** Whether a hand is on a record, or just was. */
  get busy() { return this.kind === 'dj' && this.t - max(this.hands.L.last, this.hands.R.last) < 0.9; }
  /** A DJ's hands: fingertips on the record it's working, the other hand on the crossfader, and both on the mixer when the music runs by itself. */
  mixing(dt) {
    const { L, R } = this.hands, decks = this.decks ?? [], quick = 1 - exp(-dt * 18);
    [[L, 0, 1], [R, 1, -1]].forEach(([hand, n, s]) => {
      const [pos = 0, held] = decks[n] ?? [], other = decks[1 - n]?.[1], side = n ? 'R' : 'L'; if (held) hand.last = this.t; const on = this.t - hand.last < 0.6;
      if (on) { const a = -pos * 3.4907, from = hand.from ??= a, turn = max(-1.1, min(1.1, a - from)); hand.tx = s * 0.49 + sin(turn) * -0.09; hand.tz = 0.35 + 0.08 * cos(turn); hand.ty = 0.988; } else { hand.from = null; const idle = sin(this.t * 0.7 + n * 2); hand.tx = other ? 0.012 * s : s * 0.115; hand.tz = other ? 0.338 : 0.535 + 0.003 * idle; hand.ty = other ? 1 : 1.012; }
      hand.x += (hand.tx - hand.x) * quick; hand.y += (hand.ty - hand.y) * quick; hand.z += (hand.tz - hand.z) * quick; const at = V(hand.x, hand.y, hand.z);
      this.fit.put(side, on ? { at, fingers: V(-0.12 * s, -0.2, 1), palm: V(0, -1, -0.2), part: 'grip', index: [0.1, 0.28], grip: [0.14, 0.3], thumb: [0.6, 0.75, 0.05, 0.1] } : { at, fingers: V(-0.3 * s, -0.42, 1), palm: V(-0.25 * s, -1, -0.3), part: 'index', index: [0.62, 0.6], grip: [0.85, 0.9], thumb: [0.8, 0.12, 0.62, 0.25] }, dt, 12);
    });
  }
  update(dt) {
    this.t += dt; const { character: c, group } = this.avatar, w = this.work, quick = 1 - exp(-dt * (this.kind === 'drums' ? 24 : 16)); if (!c.levels[c.shown ?? 1]) return; c.state.work = w; group.updateMatrixWorld(true); this.nod *= exp(-dt * 6); w.nod += (this.nod - w.nod) * (1 - exp(-dt * 20)); w.footL *= exp(-dt * 9); w.footR *= exp(-dt * 9); const low = -group.position.y;
    // Someone who can't reach leans in until they can, and bends their knees for something low.
    { const far = this.fit.far(); const more = max(-0.8, min(3, far * 14)) * dt; w.lean = max(this.kind === 'piano' ? 0.08 : 0, min(0.55, w.lean + more)); if (this.kind === 'pinball' || this.kind === 'dj' || this.kind === 'synth') w.crouch = max(0, min(0.4, w.crouch + (far > 0.06 && w.lean > 0.4 ? dt * 0.8 : far < 0.045 ? -dt * 0.6 : 0))); const { L, R } = this.hands, mid = this.guitar ? 0 : (L.x + R.x) / 2; w.side += (-mid * 0.45 - w.side) * (1 - exp(-dt * 4)); }
    if (this.kind === 'dj') { this.mixing(dt); return; } if (this.guitar) { if (this.place()) { this.strings(dt, quick); this.belt.visible = !this.avatar.eyes; } return; }
    // Fingers along the sides of the cabinet, the first one on the button.
    if (this.kind === 'pinball') { const pressed = this.pressed ?? [0, 0]; ['L', 'R'].forEach((side, i) => { const s = i ? -1 : 1; this.fit.put(side, { at: V(s * (pressed[i] ? 0.338 : 0.346), 0.913, 0.339), fingers: V(0.02 * s, -0.12, 1), palm: V(-s, -0.25, 0), part: 'index', index: pressed[i] ? [0.42, 0.55] : [0.3, 0.42], grip: [0.5, 0.45], thumb: [0.55, 0.4, 0.75, 0.15], elbow: V(s * 0.9, -0.6, -0.4) }, dt); }); return; }
    if (this.sticks) { this.drumming(dt, quick, low); return; }
    this.keys(dt, quick, low);
  }
  /** Palms down, wrists level, fingers curved, each hand over its own keys. */
  keys(dt, quick, low) {
    const { L, R } = this.hands, gap = 0.2 - (L.tx - R.tx); if (gap > 0) { L.tx += gap / 2; R.tx -= gap / 2; }
    for (const side of ['L', 'R']) {
      const h = this.hands[side], s = side === 'L' ? 1 : -1; if (this.t - h.last > 4 && !this.held.size) { const r = this.rest(side); h.tx += (r.tx - h.tx) * dt; } h.ty = BOARD[this.kind][0]; h.tz = BOARD[this.kind][1];
      h.x += (h.tx - h.x) * quick; h.y += (h.ty - h.y) * quick; h.z += (h.tz - h.z) * quick; h.dip *= exp(-dt * 7); const d = h.dip, press = n => h.finger === n ? 0.2 * d : -0.05 * d, hop = min(0.03, abs(h.tx - h.x) * 0.4), out = h.x * s;
      this.fit.put(side, { at: V(h.x, h.y + low + 0.003 + hop, h.z), fingers: V((0.1 - out * 0.45) * -s, -0.08, 1), palm: V(0, -1, -0.08), part: 'grip', index: [0.5 + press('index'), 0.62], grip: [0.52 + press('grip'), 0.66], thumb: [0.72, 0.5, 0.42 + press('thumb'), 0.05], elbow: V(s * 0.6, -0.8, -0.35) }, dt, 20);
    }
  }
  /** The left hand round the neck, thumb behind it and fingertips on the strings; the right over the pickups, with a pick for a guitar and two fingers for a bass. */
  strings(dt, quick) {
    const g = this.guitar, isBass = this.kind === 'bass', long = this.neck + 0.165, along = 0.345 + long * 2 ** (-(max(isBass ? 2.4 : 1.4, this.fret) - 0.35) / 12), way = v => v.applyQuaternion(g.quaternion), at = v => v.applyMatrix4(g.matrix); this.at ??= along; this.at += (along - this.at) * quick; this.strum *= exp(-dt * 9);
    const down = this.held.size ? 0 : 0.06; this.fit.put('L', { at: at(V(-0.014, this.at, 0.049)), fingers: way(V(-0.04, -0.14, 1)), palm: way(V(-1, 0.05, -0.04)), part: 'index', index: [1.22 - down, 0.86], grip: [1.16 - down, 0.88], thumb: [0.12, 0.42, 0.9, 0.3], elbow: V(0.55, -0.9, -0.1) }, dt, 12);
    this.pick ??= 0; this.pick += (this.way * this.strum - this.pick) * (1 - exp(-dt * 30)); const x = this.pick * (isBass ? 0 : 0.042);
    if (isBass) { const n = ((this.string ?? 1) - 1.5) * 0.01, a = this.strum * 0.4, first = this.way > 0; this.fit.put('R', { at: at(V(n, 0.475, 0.05)), fingers: way(V(0.8, 0.16, -0.34)), palm: way(V(-0.36, 0.05, -1)), part: 'index', index: [0.55 + (first ? a : 0), 0.55], grip: [0.6 + (first ? 0 : a), 0.6], thumb: [0.42, 0.7, 0.45, 0.1], elbow: V(-0.9, -0.2, -0.5) }, dt, 24); }
    else this.fit.put('R', { at: at(V(x + 0.004, 0.45, 0.055)), fingers: way(V(0.62, 0.62, -0.2 - this.pick * 0.12)), palm: way(V(-0.1, 0, -1)), part: 'index', index: [0.72, 0.95], grip: [0.55, 0.7], thumb: [0.86, 0.3, 0.4, 0.15], elbow: V(-0.95, -0.1, -0.35) }, dt, 24);
  }
  /** Sticks held between thumb and first finger with the rest closed round them, palms down. The wrist throws the stick; the hand hardly travels. */
  drumming(dt, quick, low) {
    for (const side of ['L', 'R']) {
      const h = this.hands[side], s = side === 'L' ? 1 : -1, resting = this.t - h.last > 1.6; if (resting) { const r = this.rest(side); h.tx = r.tx; h.ty = r.ty; h.tz = r.tz; } h.x += (h.tx - h.x) * quick; h.y += (h.ty - h.y) * quick; h.z += (h.tz - h.z) * quick; h.dip *= exp(-dt * 11);
      const lift = resting ? 0.1 : (1 - h.dip) * (0.34 + 0.2 * (h.hard ?? 0.7)), tip = V(h.x, h.y + low, h.z), from = V(s * (h.x * s < -0.02 ? 0.06 : 0.2) + h.x * 0.28, 0, 0.02), flat = tip.clone().sub(from).setY(0).normalize(), hand = tip.clone().addScaledVector(flat, -REACH).add(V(0, 0.085, 0)), d = flat.clone().multiplyScalar(REACH).add(V(0, -0.085, 0)).normalize(), across = flat.clone().cross(UP).normalize(); d.applyAxisAngle(across, lift);
      const n = UP.clone().negate().addScaledVector(d, d.y).normalize(), f = d.clone().applyAxisAngle(n, 0.62 * -s).normalize(); h.way = d; this.fit.put(side, { at: hand, fingers: f, palm: n, part: [0.088, 0.018, 0.024], index: [0.95, 1.15], grip: [1.15, 1.3], thumb: [0.86, 0.1, 0.42, 0.2], elbow: h.x * s < -0.05 ? V(s * 0.25, -1, -0.1) : V(s * 0.85, -0.7, -0.3) }, dt, 40);
    }
  }
  /** Once the arms are where they go: hands turned, fingers bent, and the sticks in the hands that hold them. */
  after() {
    this.fit.after(); if (this.plectrum && this.fit.now.R) { const q = this.guitar.quaternion; this.plectrum.position.copy(this.fit.point('R', 'index')).add(V(0, 0.004, -0.004).applyQuaternion(q)); this.plectrum.quaternion.copy(q).multiply(PICK); } if (!this.sticks) return;
    ['L', 'R'].forEach((side, i) => { const h = this.hands[side], stick = this.sticks[i]; stick.visible = !!h.way; if (!h.way) return; stick.position.copy(this.fit.where(side, [0.088, 0.018, 0.024])).addScaledVector(h.way, 0.1); stick.quaternion.setFromUnitVectors(UP, h.way); });
  }
  dispose() { const c = this.avatar.character; for (const side of ['L', 'R']) c.reach(side, null, 0); c.stop('at an instrument', 0.2); for (const p of this.parts) { p.removeFromParent(); p.traverse(o => o.geometry?.dispose()); } }
}
