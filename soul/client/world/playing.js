// People at an instrument: where they stand or sit for it, what's in their hands, and hands that go where the notes are.
import * as THREE from 'three';
import { Kit, guitarBody } from './models.js';
import { plain } from './textures.js';
import { STRINGS, KIT } from '../sound/instruments.js';
const { sin, cos, max, min, exp, PI } = Math, V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z);

/** What can be played in a room, and what it says when you walk up to it. at: where you go, in its own measures: across, out, facing, how high, and the pose. */
export const PLAYABLE = {
  piano: { words: 'Play the piano', at: [0, 1.12, PI, 0.05, 12] }, synth: { words: 'Play the synth', at: [0, 0.6, PI, 0, 11] },
  guitar: { words: 'Play the guitar', at: [0, 0.72, 0, 0, 13] }, bass: { words: 'Play the bass', at: [0, 0.72, 0, 0, 13] }, drums: { words: 'Play the drums', at: [0, -0.84, 0, 0.1, 14] },
  turntable: { words: 'Step up to the decks', at: [0, -0.56, 0, 0, 15] } };
export const PLAYPOSE = { 11: 'synth', 12: 'piano', 13: 'guitar', 14: 'drums', 15: 'dj', 16: 'pinball' };
const STANDS = { pinball: [0, 0.98, PI, 0, 16] };
/** Where somebody goes to play this item. */
export function spotFor(item) { let [x, z, a, y, pose] = STANDS[item.k] ?? PLAYABLE[item.k].at; if (item.flip) { z = -z; a += PI; } y += item.y ?? 0; const c = cos(item.r), s = sin(item.r); return { x: item.x + x * c + z * s, z: item.z - x * s + z * c, a: item.r + a, y, pose }; }

/** Where each piece of the kit is, seen from the stool: across (left is plus), up, ahead. */
const PIECES = { [KIT.kick]: null, [KIT.foot]: null, [KIT.snare]: [0.5, 0.7, 0.42], [KIT.rim]: [0.6, 0.71, 0.42], [KIT.clap]: [0.44, 0.7, 0.5], [KIT.closed]: [0.8, 0.94, 0.55], [KIT.open]: [0.84, 0.95, 0.55], [KIT.high]: [0.22, 0.84, 0.8], [KIT.mid]: [-0.2, 0.84, 0.8], [KIT.low]: [-0.6, 0.62, 0.45], [KIT.crash]: [0.56, 1.22, 0.8], [KIT.ride]: [-0.6, 1.14, 0.68] };
const REST = { piano: [0.26, 0.76, 0.42], synth: [0.2, 0.86, 0.42], drums: [0.24, 0.86, 0.36], dj: [0.16, 1, 0.42], pinball: [0.37, 0.86, 0.36] };

export class Playing {
  constructor(avatar, kind) {
    this.avatar = avatar; this.kind = kind; this.t = 0; this.held = new Map(); this.nod = 0; this.fret = 3; this.strum = 0; this.way = 1; this.hands = { L: this.rest('L'), R: this.rest('R') }; this.parts = [];
    if (kind === 'guitar' || kind === 'bass') { const kit = new Kit(); this.neck = guitarBody(kit, kind === 'bass' ? '#d8c7a0' : '#b3452c', kind === 'bass'); this.guitar = kit.group; this.guitar.rotation.set(-0.12, 0.1, -1.2, 'ZYX'); this.place(); avatar.group.add(this.guitar); this.parts.push(this.guitar); }
    if (kind === 'drums') this.sticks = ['L', 'R'].map(() => { const m = new THREE.Mesh(new THREE.CylinderGeometry(0.006, 0.009, 0.4, 8), plain('#d9b47c', 0.6)); m.castShadow = true; avatar.group.add(m); this.parts.push(m); return m; });
  }
  place() { const c = this.avatar.character, k = c.scale, chest = c.joints?.[0]?.[1] ?? 0.93; this.guitar.position.set(-0.33 * k, chest * k + 0.02, 0.2 * k + 0.02); }
  rest(side) { const [x, y, z] = REST[this.kind] ?? [0.2, 1, 0.3]; return { x: side === 'L' ? x : -x, y, z, tx: side === 'L' ? x : -x, ty: y, tz: z, dip: 0, last: -9 }; }
  /** Notes they've just played. */
  hit(list) {
    for (const [note, vel, string] of list) {
      if (note > 127) continue; if (!vel) { this.held.delete(note); continue; } this.held.set(note, this.t); this.nod = max(this.nod, vel / 127);
      if (this.kind === 'drums') { const p = PIECES[note]; if (!p) continue; const side = p[0] > 0.3 && note !== KIT.closed && note !== KIT.open ? 'L' : p[0] < -0.3 ? 'R' : (note === KIT.closed || note === KIT.open) ? 'R' : this.hands.L.last < this.hands.R.last ? 'L' : 'R', h = this.hands[side]; Object.assign(h, { tx: p[0], ty: p[1], tz: p[2], dip: 1, last: this.t }); continue; }
      if (this.guitar) { this.strum = 1; this.way = -this.way; const open = (STRINGS[this.kind][string] ?? note - 5), fret = max(0, min(15, note - open)); if (fret) this.fret += (fret - this.fret) * 0.7; continue; }
      const x = this.kind === 'piano' ? -(note - 64.5) / 87 * 1.24 : -max(-0.55, min(0.55, (note - 60) / 52)); const h = this.hands[x > 0 !== (this.held.size > 1 && Math.abs(this.hands.L.tx - x) > Math.abs(this.hands.R.tx - x) && x > 0) ? 'L' : 'R']; Object.assign(h, { tx: x, ty: this.kind === 'piano' ? 0.73 : 0.86, tz: this.kind === 'piano' ? 0.42 : 0.42, dip: 1, last: this.t });
    }
  }
  /** A DJ's hands: one on the record it's working, the other by the mixer, and both over the mixer when the music runs by itself. */
  mixing(dt) {
    const { L, R } = this.hands, decks = this.decks ?? [], c = this.avatar.character, { group } = this.avatar, quick = 1 - exp(-dt * 18); group.updateMatrixWorld(true);
    [[L, 0, 1], [R, 1, -1]].forEach(([hand, n, s]) => {
      const [pos = 0, held] = decks[n] ?? [], other = decks[1 - n]?.[1]; if (held) hand.last = this.t; const on = this.t - hand.last < 0.6;
      if (on) { const a = -pos * 3.4907; const from = hand.from ??= a, turn = max(-1.1, min(1.1, a - from)); hand.tx = s * 0.49 + sin(turn) * -0.1; hand.tz = 0.5 - 0.02 + 0.08 * cos(turn); hand.ty = 0.99; } else { hand.from = null; const idle = sin(this.t * 0.7 + n * 2); hand.tx = other ? 0.02 * s : s * (0.12 + 0.05 * idle); hand.tz = 0.42 + 0.02 * idle; hand.ty = 0.99; }
      hand.x += (hand.tx - hand.x) * quick; hand.y += (hand.ty - hand.y) * quick; hand.z += (hand.tz - hand.z) * quick; c.reach(n ? 'R' : 'L', group.localToWorld(V(hand.x, hand.y + 0.03, hand.z - 0.05)), 1);
    });
  }
  update(dt) {
    this.t += dt; if (this.kind === 'dj') { this.mixing(dt); return; } this.nod *= exp(-dt * 6); const { character: c, group } = this.avatar, quick = 1 - exp(-dt * (this.kind === 'drums' ? 26 : 16)); group.updateMatrixWorld(true); const low = -group.position.y;
    if (this.guitar) {
      this.place(); this.strum *= exp(-dt * 9); const long = this.neck + 0.165, along = 0.345 + long * 2 ** (-max(1, this.fret) / 12); this.at ??= along; this.at += (along - this.at) * quick; group.updateMatrixWorld(true);
      c.reach('L', this.guitar.localToWorld(V(0.012, this.at, -0.035)), 1); c.reach('R', this.guitar.localToWorld(V(0.02 + this.way * 0.06 * this.strum, 0.47, 0.075)), 1); return;
    }
    // Fingers on the two buttons, and a little push when they press.
    if (this.kind === 'pinball') { const pressed = this.pressed ?? [0, 0]; ['L', 'R'].forEach((side, i) => { const h = this.hands[side], s = i ? -1 : 1, x = s * (pressed[i] ? 0.352 : 0.37); h.x += (x - h.x) * quick; c.reach(side, group.localToWorld(V(h.x, 0.865, 0.33)), 1); }); return; }
    // Two hands on neighbouring notes stay beside each other.
    if (!this.sticks) { const { L, R } = this.hands, gap = 0.17 - (L.tx - R.tx); if (gap > 0) { L.tx += gap / 2; R.tx -= gap / 2; } }
    for (const side of ['L', 'R']) {
      const h = this.hands[side]; if (this.t - h.last > 1.6) { const r = this.rest(side); if (this.kind === 'drums' || !this.held.size) { h.tx = r.tx; h.ty = r.ty; h.tz = r.tz; } }
      h.x += (h.tx - h.x) * quick; h.y += (h.ty - h.y) * quick; h.z += (h.tz - h.z) * quick; h.dip *= exp(-dt * (this.kind === 'drums' ? 13 : 8));
      if (this.sticks) {
        const s = side === 'L' ? 1 : -1, resting = this.t - h.last > 1.6, tip = V(h.x, h.y + low + (resting ? 0.04 : 0.16 * (1 - h.dip)), h.z), hand = V(h.x * 0.62 + s * 0.05, h.y * 0.82 + 0.17 + low, max(0.2, h.z - 0.33)); group.updateMatrixWorld(true);
        h.tip = tip; c.reach(side, group.localToWorld(hand), 1);
      } else c.reach(side, group.localToWorld(V(h.x, h.y + low + 0.055 - 0.03 * h.dip, h.z - 0.07)), 1);
    }
  }
  /** Once the arms are where they go: the sticks sit in the hands that hold them. */
  after() {
    if (!this.sticks) return; const { character: c, group } = this.avatar; group.updateMatrixWorld(true);
    ['L', 'R'].forEach((side, i) => { const hand = c.bone('hand' + side), palm = group.worldToLocal(hand.localToWorld(V(side === 'L' ? 0.06 : -0.06, -0.015, 0.02))), way = this.hands[side].tip.clone().sub(palm).normalize(); this.sticks[i].position.copy(palm).addScaledVector(way, 0.14); this.sticks[i].quaternion.setFromUnitVectors(V(0, 1, 0), way); });
  }
  dispose() { for (const side of ['L', 'R']) this.avatar.character.reach(side, null, 0); for (const p of this.parts) { p.removeFromParent(); p.traverse(o => o.geometry?.dispose()); } }
}
