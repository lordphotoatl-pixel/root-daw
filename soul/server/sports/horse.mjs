// HORSE and PIG: someone makes a shot, everyone else has to make it from the same spot or take a letter.
import { Match, TICK } from './match.mjs';

const TURN = 25;

export class Horse {
  constructor({ word = 'HORSE', players, random = Math.random }) {
    this.word = word; this.match = new Match({ mode: 'turns', players, random }); this.order = players.map(p => p.id); this.letters = Object.fromEntries(this.order.map(id => [id, 0]));
    this.setter = this.order[0]; this.spot = null; this.waiting = []; this.left = TURN; this.pause = 0; this.next = null; this.winner = null;
    this.match.onShot = shot => this.shot(shot);
    this.give(this.setter);
  }
  get now() { return this.match.now; }
  get phase() { return this.winner ? 'over' : 'live'; }
  alive() { return this.order.filter(id => this.letters[id] < this.word.length); }
  after(id) { const at = this.order.indexOf(id); return [...this.order.slice(at + 1), ...this.order.slice(0, at)].filter(o => this.letters[o] < this.word.length); }
  /** Puts the ball in someone's hands, on the spot if there's one to match. */
  give(id) {
    const { match } = this, [ball] = match.balls;
    for (const p of match.players.values()) Object.assign(p, { ball: null, act: null });
    match.turn = id; this.left = TURN; this.next = null;
    const p = match.players.get(id);
    this.order.filter(o => o !== id).forEach((o, i) => { const q = match.players.get(o); if (q) Object.assign(q, { x: 4, z: -4 + i * 1.6, vx: 0, vz: 0, y: 0, vy: 0, energy: 100, wind: 100 }); });
    Object.assign(p, { energy: 100, wind: 100, vx: 0, vz: 0, y: 0, vy: 0, stun: 0, ...(this.spot ? { x: this.spot.x, z: this.spot.z } : { x: 6, z: 0 }) });
    p.a = Math.atan2(match.hoop(p).x - p.x, -p.z);
    match.hold(p, ball);
    match.say('turn', { id, spot: this.spot, set: !this.spot });
  }
  input(id, want) { if (id === this.match.turn) this.match.input(id, want); }
  act(id, what, more) { return id === this.match.turn && !this.next && !['pass', 'lob', 'steal'].includes(what) && this.match.act(id, what, more); }
  shot({ id, made, from }) {
    if (this.next || id !== this.match.turn) return;
    if (!this.spot) {
      if (made) { this.spot = { x: from.x, z: from.z }; this.waiting = this.after(id); this.then(this.waiting.shift()); }
      else { [this.setter] = this.after(id); this.then(this.setter); }
      return;
    }
    if (!made) { this.letters[id]++; this.match.say('letter', { id, letters: this.word.slice(0, this.letters[id]) }); }
    const alive = this.alive();
    if (alive.length === 1) { this.end(alive[0]); return; }
    const next = this.waiting.shift();
    if (next) { this.then(next); return; }
    this.spot = null; if (this.letters[this.setter] >= this.word.length || !this.match.players.has(this.setter)) [this.setter] = this.after(this.setter); this.then(this.setter);
  }
  then(id) { this.next = id; this.pause = 1.2; }
  end(winner) { this.winner = winner; this.match.say('over', { winner, letters: this.letters }); }
  leave(id) {
    if (!this.match.players.has(id) || this.winner) return;
    const turn = this.match.turn === id;
    this.letters[id] = this.word.length; this.waiting = this.waiting.filter(o => o !== id);
    const alive = this.alive(), next = this.waiting[0];
    if (alive.length <= 1) this.end(alive[0] ?? null);
    else if (turn || this.next === id || this.setter === id) {
      if (this.spot && next && turn) this.then(this.waiting.shift());
      else if (turn || this.next === id) { this.spot = null; [this.setter] = this.after(id); this.then(this.setter); }
    }
  }
  step(dt = TICK) {
    if (this.winner) return;
    const { match } = this;
    match.step(dt);
    if (this.winner) return;
    if (this.next) { this.pause -= dt; if (this.pause <= 0) this.give(this.next); return; }
    const p = match.players.get(match.turn);
    // Matching a shot means matching where it was taken from.
    if (this.spot && p.ball && !p.act) { const d = Math.hypot(p.x - this.spot.x, p.z - this.spot.z); if (d > 0.5) { p.x = this.spot.x + (p.x - this.spot.x) / d * 0.5; p.z = this.spot.z + (p.z - this.spot.z) / d * 0.5; } }
    if (p.ball && !p.act?.shot && (this.left -= dt) <= 0) { match.say('too slow', { id: p.id }); this.shot({ id: p.id, made: false }); }
  }
  take() { return this.match.take(); }
  picture() { return { ...this.match.picture(), horse: { word: this.word, letters: this.letters, turn: this.match.turn, spot: this.spot, left: Math.ceil(this.left) } }; }
}
