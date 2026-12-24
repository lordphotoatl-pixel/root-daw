// A game as you see it: the server's pictures, smoothed, with your own player moving at once and put right as news comes in.
// It only draws and guesses. Nothing worked out here changes what happened.
import * as THREE from 'three';
import { nobody } from '../world/plan.js';
import { Character } from '../characters/character.js';
import { gone, handAt, kitted, lookFor, player } from './people.js';
import { BALL, makeBall, playing, take, wearShirt } from './moves.js';
import { COURT, greenWindow } from '../../server/sports/rules.mjs';

const { PI, sin, cos, min, max, hypot, abs, atan2 } = Math, clamp = (v, a = 0, b = 1) => min(b, max(a, v)), mix = (a, b, t) => a + (b - a) * t;
const turnTo = (from, to) => { let d = (to - from) % (PI * 2); if (d > PI) d -= PI * 2; if (d < -PI) d += PI * 2; return d; };
export const SIDES = [{ main: '#a82a38', trim: '#f2f5f7' }, { main: '#dfe7ec', trim: '#26313a' }];
const BEHIND = 110;      // how far in the past other people are shown, in milliseconds, so there's always a next picture to go to
const SHOTS = ['jump', 'layup', 'dunk'];

export class Game {
  constructor({ me, people, world, watching, attrs }) { Object.assign(this, { me, people, world, watching, attrs }); this.players = new Map(); this.balls = []; this.pictures = []; this.ahead = null; this.v = { x: 0, z: 0 }; this.clock = 0; this.aim = new THREE.Vector3(); this.eye = null; this.focus = { x: 6, z: 0 }; this.meter = null; }
  get last() { return this.pictures.at(-1)?.s; }
  get mine() { return this.last?.p.find(p => p[0] === this.me) ?? null; }
  get hasBall() { return this.mine?.[8] === 1; }
  /** Who's playing, and what they wear. */
  cast({ court, players, looks }, mode) {
    this.court = court; this.mode = mode; this.looks = looks;
    const here = new Set(players.map(p => p.id));
    for (const [id, one] of this.players) if (!here.has(id)) { this.gone(one); this.players.delete(id); }
    const count = [0, 0];
    for (const p of players) {
      const number = ++count[p.team]; if (this.players.has(p.id)) continue;
      const look = lookFor(this.people.find(o => o.id === p.id)?.avatar, p.id), team = mode === 'match' ? looks?.[p.team] ?? SIDES[p.team] : null, one = { id: p.id, name: p.name, team: p.team, number, phase: Math.random() * 6, doing: '', since: 0, after: null, x: 6, y: 0, z: 0, a: 0, speed: 0 };
      if (this.world.flat) one.avatar = nobody();
      else { Character.detail = this.world.qualityName === 'high' ? 'high' : this.world.qualityName === 'low' ? 'low' : 'medium'; one.avatar = player(team ? kitted(look, team) : { ...look, cans: 0 }, p.id === this.me ? '' : p.name); if (team) wearShirt(one.avatar, team, number); this.world.scene.add(one.avatar.group); }
      this.players.set(p.id, one);
    }
  }
  gone(one) { if (one.avatar.bones) gone(one.avatar); else one.avatar.dispose(); }
  hear({ s, e = [] }) {
    const at = performance.now();
    this.pictures.push({ at, s }); if (this.pictures.length > 12) this.pictures.shift();
    // The quickest message so far says best how the two clocks lie; drift is let in slowly.
    const lag = at - s.n; this.lag = this.lag === undefined || abs(lag - this.lag) > 1500 ? lag : lag < this.lag ? lag : this.lag + (lag - this.lag) * 0.01;
    for (const one of e) this.event(one);
    this.nets(e);
  }
  event(e) {
    const p = this.players.get(e.id), now = performance.now(), after = what => { if (p) p.after = { what, at: now }; };
    if (e.what === 'windup' && e.id === this.me && this.meter) Object.assign(this.meter, { shot: e.shot, ideal: e.ideal, sure: true });
    if (e.what === 'shot') after(e.shot); if (e.what === 'oop') after('oop'); if (e.what === 'pass' || e.what === 'lob' || e.what === 'reach' || e.what === 'score') after(e.what);
    if (e.what === 'move' && p) p.side = e.side;
  }
  nets(events) { const { room } = this.world; for (const e of events) if (e.what === 'score' && room?.nets) { const p = this.players.get(e.id), m = this.court === 'half' || !p || p.team === 0 ? 1 : -1; setTimeout(() => { if (room.nets[m]) room.nets[m].hit = 1; }, BEHIND); } }

  // Your own shot ------------------------------------------------------------------------------------------------
  /** The meter starts when the button goes down; the server says a moment later how fast it runs. */
  windUp() {
    const m = this.mine, s = this.last; if (!m || s.phase !== 'live' || s.clear) return false;
    const lob = s.b.find(b => b[3] === 'lob'); if (!m[8]) return !!lob;
    const d = hypot(COURT.hoopX * (this.court === 'half' || this.team === 0 ? 1 : -1) - m[1], m[3]);
    this.meter = { shot: d < 2.9 ? 'layup' : 'jump', ideal: d < 2.9 ? 440 : 620, at: performance.now(), sure: false, d }; return true;
  }
  /** How long it was held, or null if there was nothing to let go. */
  letGo() { if (!this.meter || this.meter.let) return null; this.meter.let = performance.now(); return this.meter.let - this.meter.at; }
  get team() { return this.players.get(this.me)?.team ?? 0; }
  /** Where green is, as well as it can be known here. The server has the last word. */
  get green() {
    if (!this.meter || !this.attrs) return 25;
    const m = this.mine, near = m && this.mode === 'match' ? min(...this.last.p.filter(p => this.players.get(p[0])?.team !== this.team).map(p => hypot(p[1] - m[1], p[3] - m[3])), 9) : 9;
    return greenWindow(this.meter.shot, this.meter.d ?? 5, { attrs: this.attrs, energy: m?.[5] ?? 100 }, clamp((1.95 - near) / 1.35) * 0.5);
  }

  // Every frame --------------------------------------------------------------------------------------------------
  step(dt, want) {
    this.clock += dt;
    const { pictures, last } = this; if (!last) return;
    const now = performance.now(), then = now - this.lag - BEHIND;
    let i = pictures.length - 1; while (i > 0 && pictures[i].s.n > then) --i;
    const a = pictures[i].s, b = pictures[i + 1]?.s ?? a, t = b === a ? 0 : clamp((then - a.n) / (b.n - a.n || 1)), far = (p, q) => hypot(p[1] - q[1], p[3] - q[3]) > 2.2;
    for (const one of this.players.values()) {
      const p = a.p.find(o => o[0] === one.id), q = b.p.find(o => o[0] === one.id) ?? p; if (!p) continue;
      const jump = far(p, q), k = jump ? 1 : t, x = mix(p[1], q[1], k), z = mix(p[3], q[3], k);
      Object.assign(one, { x, z, y: mix(p[2], q[2], k), a: p[4] + turnTo(p[4], q[4]) * k, energy: q[5], speed: mix(p[7], q[7], k), ball: (t < 0.5 ? p : q)[8] === 1 });
      this.does(one, (t < 0.5 ? p : q)[6]);
    }
    const own = !this.watching && this.players.get(this.me); if (own) this.lead(own, dt, want);
    for (const one of this.players.values()) this.pose(one, dt);
    this.throwBalls(a, b, t, dt);
    if (this.meter?.let && now - this.meter.let > 750) this.meter = null; if (this.meter && !this.meter.let && now - this.meter.at > this.meter.ideal + 700) this.meter = null;
  }
  does(one, doing) { if (doing !== one.doing) { one.doing = doing; one.since = performance.now(); } }
  /** Your own player goes where you push at once, by the same rules as the server's, and is drawn back to where the server has them. */
  lead(one, dt, want) {
    const m = this.mine, s = this.last; if (!m) return;
    const [, sx, sy, sz, sa, energy, doing] = m, free = s.phase === 'live' && (doing === '' || doing === 'guard') && sy === 0 && !(this.meter && !this.meter.let), run = want.sprint && energy > 3, a = this.attrs ?? { speed: 25, agility: 25 };
    this.ahead ??= { x: sx, z: sz, a: sa }; const at = this.ahead, off = hypot(at.x - sx, at.z - sz);
    if (off > 1.7 || !free) { const e = off > 1.7 ? 1 : 1 - Math.exp(-dt * 16); at.x = mix(at.x, sx, e); at.z = mix(at.z, sz, e); at.a += turnTo(at.a, sa) * e; this.v = { x: 0, z: 0 }; Object.assign(one, { x: at.x, z: at.z, y: sy, a: at.a, speed: m[7] }); }
    else {
      const top = (3.3 + a.speed * 0.021) * (run ? 1.36 : 1) * (0.8 + energy / 500) * (m[8] ? 0.93 : 1) * (want.guard ? 0.86 : 1), grip = (15 + a.agility * 0.13) * dt, dx = want.x * top - this.v.x, dz = want.z * top - this.v.z, d = hypot(dx, dz), k = d > grip ? grip / d : 1;
      this.v.x += dx * k; this.v.z += dz * k; at.x += this.v.x * dt; at.z += this.v.z * dt;
      const age = min(0.18, (performance.now() - this.pictures.at(-1).at) / 1000 + 0.05), e = 1 - Math.exp(-dt * 4.5); at.x += (sx + this.v.x * age - at.x) * e; at.z += (sz + this.v.z * age - at.z) * e;
      const speed = hypot(this.v.x, this.v.z); at.a += turnTo(at.a, speed > 0.4 && !want.guard ? atan2(this.v.x, this.v.z) : sa) * min(1, dt * 11);
      Object.assign(one, { x: at.x, z: at.z, y: 0, a: at.a, speed });
    }
    one.ball = !!m[8]; one.guarding = want.guard && !m[8]; this.does(one, this.meter && !this.meter.let && m[8] ? this.meter.shot : doing); if (this.meter && !this.meter.let) one.since = min(one.since, this.meter.at);
  }
  pose(one, dt) {
    const { avatar } = one; one.phase += dt * (3.2 + one.speed * 1.75) * (one.speed > 0.35 ? 1 : 0); if (this.world.flat) return;
    avatar.group.position.set(one.x, one.y, one.z); avatar.group.rotation.y = one.a;
    const shooting = SHOTS.includes(one.doing), ideal = (one.id === this.me && this.meter ? this.meter.ideal : { jump: 620, layup: 440, dunk: 540 }[one.doing] ?? 620) / 1000;
    if (one.after && performance.now() - one.after.at > 700) one.after = null;
    take(avatar, playing({ doing: one.doing, t: (performance.now() - one.since) / 1000, ideal, speed: one.speed, ball: one.ball && !shooting, y: one.y, guard: one.guarding ?? one.doing === 'guard', side: one.side ?? 1, phase: one.phase, clock: this.clock + one.number, after: one.after && !shooting ? { what: one.after.what, t: (performance.now() - one.after.at) / 1000 } : null }), dt, shooting || one.after ? 24 : 15, this.world.camera.position.distanceTo(avatar.group.position));
  }
  throwBalls(a, b, t) {
    while (this.balls.length < b.b.length) { const mesh = this.world.flat ? null : makeBall(); if (mesh) this.world.scene.add(mesh); this.balls.push({ mesh, x: 0, y: 1, z: 0 }); }
    while (this.balls.length > b.b.length) this.balls.pop().mesh?.removeFromParent();
    b.b.forEach((q, i) => {
      const p = a.b[i] ?? q, ball = this.balls[i], was = { x: ball.x, y: ball.y, z: ball.z }, self = this.hasBall && this.last.b[i]?.[4] === this.me, holder = self ? this.players.get(this.me) : t < 0.5 && p[3] === 'held' ? this.players.get(p[4]) : q[3] === 'held' && t >= 0.5 ? this.players.get(q[4]) : null;
      if (holder && !holder.avatar.bones) Object.assign(ball, { x: holder.x + sin(holder.a) * 0.4, z: holder.z + cos(holder.a) * 0.4, y: 1 });
      else if (holder) this.inHand(holder, ball);
      else { const k = hypot(p[0] - q[0], p[2] - q[2]) > 3 ? 1 : t; ball.x = mix(p[0], q[0], k); ball.y = max(BALL, mix(p[1], q[1], k)); ball.z = mix(p[2], q[2], k); }
      if (!ball.mesh) return;
      // It changes hands over a moment, not in one frame.
      if (ball.holder !== holder) { ball.holder = holder; ball.from = was; ball.ease = 0; } ball.ease = min(1, (ball.ease ?? 1) + 0.22); const e = ball.ease, near = ball.from && hypot(ball.from.x - ball.x, ball.from.z - ball.z) < 2.5;
      ball.mesh.position.set(near ? mix(ball.from.x, ball.x, e) : ball.x, near ? mix(ball.from.y, ball.y, e) : ball.y, near ? mix(ball.from.z, ball.z, e) : ball.z); ball.mesh.rotation.x += (ball.z - was.z) * 7; ball.mesh.rotation.z -= (ball.x - was.x) * 7;
    });
  }
  inHand(p, ball) {
    const { avatar, doing } = p, s = sin(p.a), c = cos(p.a);
    if (SHOTS.includes(doing)) { const r = handAt(avatar, 0), l = handAt(avatar, 1); const both = doing === 'jump' || (performance.now() - p.since) < 200; if (both) r.lerp(l, 0.5); Object.assign(ball, { x: r.x + s * 0.03, y: r.y + 0.1, z: r.z + c * 0.03 }); return; }
    // The dribble: down to the floor and back into whichever hand it's in.
    const t = (performance.now() - p.since) / 1000, side = p.side ?? 1, cross = doing === 'crossover' ? clamp(t / 0.26) : 0, across = doing === 'crossover' ? mix(-side, side, cross) * 0.3 : doing === 'behind' ? mix(-side, side, clamp(t / 0.32)) * 0.3 : -0.26, ahead = doing === 'behind' ? -0.28 : doing === 'spin' ? 0.12 : 0.34 + min(0.2, p.speed * 0.03), high = doing === 'crossover' || doing === 'behind' ? 0.5 : 0.82, beat = abs(cos((this.clock + p.number) * 4.75 - 0.4));
    Object.assign(ball, { x: p.x + s * ahead + c * across, z: p.z + c * ahead - s * across, y: BALL + (doing === 'crossover' || doing === 'behind' ? abs(cos(clamp(t / 0.28) * PI)) : beat) * high + p.y });
  }

  // Where it's seen from -----------------------------------------------------------------------------------------
  /** Up on the stick, as a direction on the floor. */
  ways(camera) { if (this.world.flat || camera === 'side') return { up: { x: 0, z: -1 }, right: { x: 1, z: 0 } }; const m = this.facing(); return { up: { x: m, z: 0 }, right: { x: 0, z: m } }; }
  facing() { return this.court === 'half' || this.team === 0 ? 1 : -1; }
  camera(c, dt, kind) {
    const own = this.players.get(this.me) ?? this.balls[0] ?? { x: 7, z: 0 }, ball = this.balls[0] ?? own, m = this.facing(), e = 1 - Math.exp(-dt * 5);
    const at = this.mode === 'match' ? { x: own.x * 0.62 + ball.x * 0.38, z: own.z * 0.62 + ball.z * 0.38 } : own; this.focus.x += (at.x - this.focus.x) * e; this.focus.z += (at.z - this.focus.z) * e;
    const f = this.focus, eye = kind === 'side' || this.watching ? new THREE.Vector3(clamp(f.x * 0.82, -9, 9), 6.0, 10.2) : new THREE.Vector3(clamp(f.x - m * 6.6, -16.4, 16.4), 3.9, clamp(f.z * 0.72, -6, 6)), look = kind === 'side' || this.watching ? new THREE.Vector3(f.x * 0.94, 1.1, f.z * 0.5 - 0.6) : new THREE.Vector3(f.x + m * 3.4, 1.35, f.z * 0.78);
    this.eye ??= eye.clone(); this.eye.lerp(eye, e); c.position.copy(this.eye); this.aim.lerp(look, this.aimed ? e : 1); this.aimed = true; c.lookAt(this.aim);
  }
  /** The same game on the floor plan. */
  flat(g, X, Y, s) {
    for (const one of this.players.values()) {
      const x = X(one.x), y = Y(one.z), self = one.id === this.me, team = this.mode === 'match' ? this.looks?.[one.team] ?? SIDES[one.team] : { main: self ? '#d93848' : '#dfe7ec', trim: '#26313a' }, r = max(8, 0.36 * s) * (1 + one.y * 0.35);
      g.fillStyle = 'rgba(0,0,0,.3)'; g.beginPath(); g.arc(x, y + one.y * s * 0.35, r * 0.95, 0, 7); g.fill();
      g.fillStyle = team.main; g.strokeStyle = self ? '#fff' : team.trim; g.lineWidth = self ? 3 : 1.6; g.beginPath(); g.moveTo(x + sin(one.a) * r * 1.6, y + cos(one.a) * r * 1.6); g.arc(x, y, r, PI / 2 - one.a + 0.6, PI / 2 - one.a - 0.6 + PI * 2); g.closePath(); g.fill(); g.stroke();
      g.fillStyle = team.trim; g.font = `700 ${Math.round(r)}px Inter, system-ui`; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText(String(one.number), x, y + 1); g.fillStyle = '#fff'; g.font = '500 11px Inter, system-ui'; if (!self) g.fillText(one.name, x, y - r - 9);
    }
    for (const b of this.balls) { const r = max(4, 0.15 * s) * (1 + b.y * 0.16); g.fillStyle = 'rgba(0,0,0,.3)'; g.beginPath(); g.arc(X(b.x), Y(b.z) + b.y * s * 0.22, r * 0.8, 0, 7); g.fill(); g.fillStyle = '#e0803c'; g.strokeStyle = '#2b1a10'; g.lineWidth = 1.4; g.beginPath(); g.arc(X(b.x), Y(b.z), r, 0, 7); g.fill(); g.stroke(); }
  }
  dispose() { for (const one of this.players.values()) this.gone(one); for (const b of this.balls) { b.mesh?.removeFromParent(); b.mesh?.traverse(o => o.geometry?.dispose()); } this.players.clear(); this.balls = []; }
}
