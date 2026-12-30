// A game as you see it: the server's pictures, smoothed, with your own player moving at once and put right as news comes in.
// It only draws and guesses. Nothing worked out here changes what happened.
import * as THREE from 'three';
import { nobody } from '../world/plan.js';
import { Character } from '../characters/character.js';
import { gone, handAt, kitted, lookFor, player } from './people.js';
import { BALL, CHEERS, makeBall, playing, stepping, take, wearShirt } from './moves.js'; import { BONE } from '../characters/rig.js';
import { COURT, LEAP, SHOTS as TIMES, dunkReach, greenWindow } from '../../server/sports/rules.mjs';
import { TAP } from '../../server/sports/match.mjs';
import { sound } from '../world/tablesounds.js';

const { PI, sin, cos, min, max, hypot, abs, atan2 } = Math, clamp = (v, a = 0, b = 1) => min(b, max(a, v)), mix = (a, b, t) => a + (b - a) * t;
const turnTo = (from, to) => { let d = (to - from) % (PI * 2); if (d > PI) d -= PI * 2; if (d < -PI) d += PI * 2; return d; };
export const SIDES = [{ main: '#a82a38', trim: '#f2f5f7' }, { main: '#dfe7ec', trim: '#26313a' }];
const BEHIND = 110;      // how far in the past other people are shown, in milliseconds, so there's always a next picture to go to
const SHOTS = ['jump', 'layup', 'dunk', 'oop'], RIM = ['dunk', 'oop', 'hang', 'land'], LONG = 1;      // arms keep their own length at the rim: the jump does the reaching
const V = () => new THREE.Vector3(), hands = [V(), V()];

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
    const was = this.pictures.at(-2)?.s; if (was && s.n > was.n) { const p = s.p.find(o => o[0] === this.me), q = was.p.find(o => o[0] === this.me), d = (s.n - was.n) / 1000; this.own = p && q && hypot(p[1] - q[1], p[3] - q[3]) < 1.6 ? { x: (p[1] - q[1]) / d, z: (p[3] - q[3]) / d } : { x: 0, z: 0 }; }
    const lag = at - s.n; this.lag = this.lag === undefined || abs(lag - this.lag) > 1500 ? lag : lag < this.lag ? lag : this.lag + (lag - this.lag) * 0.01;
    for (const one of e) this.event(one);
    this.nets(e);
  }
  event(e) {
    const p = this.players.get(e.id), now = performance.now(), after = what => { if (p) p.after = { what, at: now }; };
    if (e.what === 'windup' && p) { p.ideal = e.ideal; p.style = e.style; }
    if (e.what === 'lob' && e.to === this.me && !this.watching) this.meter = { shot: 'oop', ideal: e.due, at: now, sure: true, d: 0 };
    if (e.what === 'windup' && e.id === this.me && this.meter) Object.assign(this.meter, { shot: e.shot, ideal: e.ideal, sure: true });
    if (e.what === 'shot' && !RIM.includes(e.shot)) after(e.shot); if (e.what === 'score' && p && (e.shot === 'dunk' || e.shot === 'oop')) { p.after = { what: CHEERS[Math.floor(Math.random() * CHEERS.length)], at: now }; p.avatar.feel?.('hyped', 4); } else if (e.what === 'pass' || e.what === 'lob' || e.what === 'reach' || e.what === 'score') after(e.what);
    if (e.what === 'move' && p) p.side = e.side;
    if (e.what === 'score') p?.avatar.feel?.('happy', 2.5); if (e.what === 'miss') p?.avatar.feel?.('sad', 1.6); if (e.what === 'poster') this.players.get(e.on)?.avatar.feel?.('wow', 2.5); if (e.what === 'block' || e.what === 'steal') p?.avatar.feel?.('hyped', 2);
    this.hits(e);
  }
  /** What an event does to the rim, the camera and the ears. Everyone else is drawn a moment behind, so this waits as long. */
  hits(e) {
    const hard = e.what === 'score' && (e.shot === 'dunk' || e.shot === 'oop'), p = this.players.get(e.id), m = this.court === 'half' || !p || p.team === 0 ? 1 : -1, near = e.id === this.me ? 1 : 0.6, say = (name, loud) => { if (!this.quiet) sound(name, loud, 0); };
    setTimeout(() => {
      if (this.gone_) return; const rim = this.world.room?.nets?.[m];
      if (hard) { if (rim) rim.push = 1; this.kick = near; say('slam', near); } else if (e.what === 'score') say('swish', 0.5 * near); else if (e.what === 'miss') { if (rim) rim.push = e.shot === 'dunk' ? 0.8 : 0.25; say('rim', (e.shot === 'dunk' ? 1 : 0.55) * near); } else if (e.what === 'block') say('smack', near); else if (e.what === 'poster') say('fall', 0.8);
    }, e.id === this.me ? 30 : BEHIND);
  }
  nets(events) { const { room } = this.world; for (const e of events) if (e.what === 'score' && room?.nets) { const p = this.players.get(e.id), m = this.court === 'half' || !p || p.team === 0 ? 1 : -1; setTimeout(() => { if (room.nets[m]) room.nets[m].hit = 1; }, BEHIND); } }

  // Your own shot ------------------------------------------------------------------------------------------------
  /** The meter starts when the button goes down; the server says a moment later how fast it runs. */
  windUp(sprint = false) {
    const m = this.mine, s = this.last; if (!m || s.phase !== 'live' || s.clear) return false;
    if (!m[8]) return this.meter?.shot === 'oop' && !this.meter.let && !!s.b.find(b => b[3] === 'lob');
    const d = hypot(COURT.hoopX * (this.court === 'half' || this.team === 0 ? 1 : -1) - m[1], m[3]);
    const shot = sprint && hypot(this.v.x, this.v.z) > 2 && d > 0.3 && d < dunkReach(this.attrs?.jumping ?? 25) && m[5] > 10 ? 'dunk' : d < 2.9 ? 'layup' : 'jump';
    this.meter = { shot, ideal: TIMES[shot].ideal, at: performance.now(), sure: false, d }; return true;
  }
  /** How long it was held, or null if there was nothing to let go. */
  letGo() { if (!this.meter || this.meter.let) return null; this.meter.let = performance.now(); const held = this.meter.let - this.meter.at; if (held < TAP && this.meter.shot !== 'dunk' && this.meter.shot !== 'oop') this.meter = null; return held; }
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
      Object.assign(one, { x, z, y: mix(p[2], q[2], k), a: p[4] + turnTo(p[4], q[4]) * k, energy: q[5], speed: mix(p[7], q[7], k), hand: q[11] ?? 1, style: q[10] || one.style, ball: (t < 0.5 ? p : q)[8] === 1 });
      this.does(one, (t < 0.5 ? p : q)[6]);
    }
    const own = !this.watching && this.players.get(this.me); if (own) this.lead(own, dt, want); this.rings(own, want);
    for (const one of this.players.values()) this.pose(one, dt);
    this.throwBalls(a, b, t, dt);
    if (this.meter?.let && now - this.meter.let > 750) this.meter = null; if (this.meter && !this.meter.let && now - this.meter.at > this.meter.ideal + 700) this.meter = null;
  }
  /** Who a pass would go to, by the same reckoning as the server's. */
  passTo(want) {
    const own = this.players.get(this.me); if (!own || !this.hasBall || this.mode !== 'match') return null;
    const aim = hypot(want.x, want.z) > 0.1 ? atan2(want.x, want.z) : own.a; let best = null, most = -9;
    for (const p of this.players.values()) if (p !== own && p.team === own.team) { const much = cos(atan2(p.x - own.x, p.z - own.z) - aim) - hypot(p.x - own.x, p.z - own.z) * 0.02; if (much > most) { most = much; best = p; } } return best;
  }
  /** A ring on the floor under you, and one under whoever a pass would go to. */
  rings(own, want) {
    if (this.world.flat || !own) return; const to = this.passTo(want);
    this.marks ??= ['#d93848', '#f2f5f7'].map((color, i) => { const m = new THREE.Mesh(new THREE.RingGeometry(i ? 0.3 : 0.34, i ? 0.36 : 0.42, 40), new THREE.MeshBasicMaterial({ color, transparent: true, opacity: i ? 0.8 : 0.9, depthWrite: false })); m.rotation.x = -PI / 2; m.renderOrder = 1; return m; });
    [own, to].forEach((p, i) => { const m = this.marks[i]; m.visible = !!p; if (p) { if (m.parent !== this.world.scene) this.world.scene.add(m); m.position.set(p.x, 0.012 + i * 0.002, p.z); } });
  }
  does(one, doing) { if (doing !== one.doing) { one.doing = doing; one.since = performance.now(); } }
  /** Your own player goes where you push at once, by the same rules as the server's, and is drawn back to where the server has them. */
  lead(one, dt, want) {
    const m = this.mine, s = this.last; if (!m) return;
    const [, sx, sy, sz, sa, energy, doing] = m, free = (s.phase === 'live' || s.phase === 'after') && (doing === '' || doing === 'guard') && sy === 0 && !(this.meter && !this.meter.let), run = want.sprint && energy > 3, a = this.attrs ?? { speed: 25, agility: 25 };
    this.ahead ??= { x: sx, z: sz, a: sa }; const at = this.ahead, off = hypot(at.x - sx, at.z - sz);
    if (off > 1.7 || !free) {
      // Where the server's news says they'd be by now, so a run to the rim is one movement and not fifteen steps a second.
      const age = min(0.12, (performance.now() - this.pictures.at(-1).at) / 1000), air = doing === 'hang' ? 0 : age, tx = sx + (this.own?.x ?? 0) * air, tz = sz + (this.own?.z ?? 0) * air, ty = sy > 0 && doing !== 'hang' ? clamp(sy + (m[9] ?? 0) * air - 4.9 * air * air, 0, 1.3) : sy;
      const e = off > 1.7 ? 1 : 1 - Math.exp(-dt * 20); at.x = mix(at.x, tx, e); at.z = mix(at.z, tz, e); at.y = mix(at.y ?? 0, ty, 1 - Math.exp(-dt * 34)); at.a += turnTo(at.a, sa) * e; this.v = { x: this.own?.x ?? 0, z: this.own?.z ?? 0 }; Object.assign(one, { x: at.x, z: at.z, y: at.y, a: at.a, speed: m[7] });
    }
    else {
      const top = (3.3 + a.speed * 0.021) * (run ? 1.36 : 1) * (0.8 + energy / 500) * (m[8] ? 0.93 : 1) * (want.guard ? 0.86 : 1), grip = (15 + a.agility * 0.13) * dt, dx = want.x * top - this.v.x, dz = want.z * top - this.v.z, d = hypot(dx, dz), k = d > grip ? grip / d : 1;
      this.v.x += dx * k; this.v.z += dz * k; at.x += this.v.x * dt; at.z += this.v.z * dt;
      const age = min(0.18, (performance.now() - this.pictures.at(-1).at) / 1000 + 0.05), e = 1 - Math.exp(-dt * 4.5); at.x += (sx + this.v.x * age - at.x) * e; at.z += (sz + this.v.z * age - at.z) * e;
      const speed = hypot(this.v.x, this.v.z); at.a += turnTo(at.a, speed > 0.4 && !want.guard ? atan2(this.v.x, this.v.z) : sa) * min(1, dt * 11);
      at.y = mix(at.y ?? 0, 0, 1 - Math.exp(-dt * 34)); if (at.y < 0.02) at.y = 0; Object.assign(one, { x: at.x, z: at.z, y: at.y, a: at.a, speed });
    }
    one.ball = !!m[8]; one.guarding = want.guard && !m[8]; one.hand = m[11] ?? 1; one.style = m[10] || one.style; this.does(one, this.meter && !this.meter.let && m[8] ? this.meter.shot : doing); if (this.meter && !this.meter.let) one.since = min(one.since, this.meter.at);
  }
  pose(one, dt) {
    const { avatar } = one, px = one.x - (one.px ?? one.x), pz = one.z - (one.pz ?? one.z), going = hypot(px, pz); one.px = one.x; one.pz = one.z;
    if (dt > 0 && going > 0.004 && going < 0.6) { const e = 1 - Math.exp(-dt * 12); one.along = mix(one.along ?? 1, (px * sin(one.a) + pz * cos(one.a)) / going, e); one.across = mix(one.across ?? 0, (px * cos(one.a) - pz * sin(one.a)) / going, e); }
    // Legs turn over as fast as the floor goes by. A walk turns into a run a little at a time.
    const size = avatar.joints ? max(0.7, avatar.scale * avatar.joints[BONE.thighL][1] / 0.9) : 1, guard = one.guarding ?? one.doing === 'guard', on = one.speed > 0.35; one.runs = clamp((one.runs ?? 0) + (one.speed > (one.runs > 0.5 ? 2.4 : 2.8) ? dt : -dt) * 6);
    const gait = stepping(one.speed, guard ? -1 : one.along ?? 1, one.runs, size); if (on) one.phase += dt * one.speed * gait.rate; if (this.world.flat) return;
    // At the rim, a body goes up as far as it takes for its own hand to get there: people aren't all one size.
    const rim = RIM.includes(one.doing), lift = rim ? this.lift(avatar) : 1; avatar.tired = 1 - (one.energy ?? 100) / 100; avatar.speak?.(this.world.mouths?.get(one.id), this.world.levels?.get(one.id) ?? 0, dt);
    avatar.group.position.set(one.x, one.y * lift, one.z); avatar.group.rotation.y = one.a;
    const now = performance.now(), shooting = SHOTS.includes(one.doing), ideal = (one.id === this.me && this.meter?.sure && one.doing !== 'oop' ? this.meter.ideal : one.doing === 'oop' ? LEAP * 1000 + 60 : one.ideal ?? TIMES[one.doing]?.ideal ?? 620) / 1000, t = (now - one.since) / 1000;
    if (one.after && (rim || one.doing === 'down')) one.after.at = now + 120; if (one.after && now - one.after.at > (CHEERS.includes(one.after.what) ? 1700 : 700)) one.after = null;
    avatar.ground = one.y < 0.02 && !rim && one.doing !== 'spin' && one.doing !== 'down'; avatar.flying = on && !guard ? one.runs * gait.ahead : 0;
    this.grab(one, t, ideal); this.dribble(one, t);
    take(avatar, playing({ doing: one.doing, t, ideal, speed: one.speed, along: one.along, across: one.across, style: one.style, hand: one.hand, ball: one.ball && !shooting, y: one.y, guard, gait, side: one.side ?? 1, phase: one.phase, clock: this.clock + one.number, after: one.after && !shooting && !rim && now >= one.after.at ? { what: one.after.what, t: (now - one.after.at) / 1000 } : null }), dt, rim ? 30 : shooting || one.after ? 24 : 15, this.world.camera.position.distanceTo(avatar.group.position));
  }
  /** How far up feet go so that this person's hand reaches the rim. */
  lift(avatar) { if (!avatar.scale) return 1; const s = avatar.bone('armR'), y = avatar.joints[avatar.bones.indexOf(s)][1] * avatar.scale, long = this.arm(avatar); return clamp(COURT.hoopY + 0.02 - y - long * 0.93, 0.55, 1.6); }
  arm(avatar) { return (avatar.bone('forearmR').userData.at.length() * LONG + avatar.bone('handR').userData.at.length() * LONG) * avatar.scale; }
  /** The hand goes to the rim itself, and holds on. */
  grab(one, t, ideal) {
    const { avatar } = one, slam = one.doing === 'dunk' || one.doing === 'oop', much = one.doing === 'hang' ? 1 : slam ? clamp((t / ideal - 0.88) / 0.12) ** 2 : 0, two = one.style === 'two' || one.style === 'reverse' || one.style === 'oop';
    const m = this.court === 'half' || one.team === 0 ? 1 : -1, hx = COURT.hoopX * m, dx = one.x - hx, dz = one.z, l = hypot(dx, dz) || 1, ox = dx / l, oz = dz / l, rim = this.world.room?.nets?.[m], low = rim ? rim.bend * 0.6 : 0; if (rim && one.doing === 'hang') rim.held = performance.now();
    for (const [i, side] of [[0, 'R'], [1, 'L']]) { const on = much > 0 && (two || (i === 0) === (one.hand > 0)); if (on) { const a = (two ? 0.62 : 0) * (i ? -1 : 1) * (one.style === 'reverse' ? -1 : 1), c = cos(a), s = sin(a); hands[i].set(hx + (ox * c - oz * s) * 0.235, COURT.hoopY + 0.03 - low, (oz * c + ox * s) * 0.235); avatar.reach(side, hands[i], much, LONG); one.holding = true; } else if (one.holding && !slam) avatar.reach(side, null, 0); }
    if (!much && !slam) one.holding = false;
  }
  /** The hand rides the ball for the top half of every bounce. */
  dribble(one, t) {
    const { avatar } = one; if (one.holding) return; const does = one.ball && !SHOTS.includes(one.doing) && one.doing !== 'fake'; if (!does) { if (one.riding) { avatar.reach('R', null, 0); avatar.reach('L', null, 0); one.riding = false; } return; }
    const b = this.bouncing(one, t), left = b.side > 0, much = clamp((b.y - 0.42) / 0.3); one.riding = true;
    const at = hands[left ? 1 : 0].set(b.x, b.y + BALL * 0.7, b.z); avatar.reach(left ? 'L' : 'R', at, much * 0.9); avatar.reach(left ? 'R' : 'L', null, 0);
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
    if (SHOTS.includes(doing) || doing === 'fake') { const r = handAt(avatar, 0), l = handAt(avatar, 1); const u = performance.now() - p.since, both = doing === 'jump' || doing === 'fake' || u < 230 || (doing === 'dunk' && (p.style === 'two' || p.style === 'reverse')) || (doing === 'layup' && p.style === 'power'), [main, other] = p.hand < 0 ? [l, r] : [r, l]; if (both) main.lerp(other, 0.5); Object.assign(ball, { x: main.x + s * 0.03, y: main.y + 0.1, z: main.z + c * 0.03 }); return; }
    const b = this.bouncing(p, (performance.now() - p.since) / 1000); Object.assign(ball, { x: b.x, y: b.y, z: b.z }); if (b.low && !p.low && !this.quiet && this.eye && !this.world.flat) sound('bounce', clamp(0.5 - hypot(p.x - this.focus.x, p.z - this.focus.z) * 0.04, 0, p.id === this.me ? 0.4 : 0.2), 0); p.low = b.low;
  }
  bouncing(p, t) {
    const { doing } = p, s = sin(p.a), c = cos(p.a);
    // The dribble: down to the floor and back into whichever hand it's in.
    const side = p.side ?? 1, cross = doing === 'crossover' ? clamp(t / 0.26) : 0, across = doing === 'crossover' ? mix(-side, side, cross) * 0.3 : doing === 'behind' ? mix(-side, side, clamp(t / 0.32)) * 0.3 : -0.26, ahead = doing === 'behind' ? -0.28 : doing === 'spin' ? 0.12 : 0.34 + min(0.2, p.speed * 0.03), high = doing === 'crossover' || doing === 'behind' ? 0.5 : 0.82, beat = abs(cos((this.clock + p.number) * 4.75 - 0.4));
    const up = doing === 'crossover' || doing === 'behind' ? abs(cos(clamp(t / 0.28) * PI)) : beat; return { x: p.x + s * ahead + c * across, z: p.z + c * ahead - s * across, y: BALL + up * high + p.y, side: across, low: up < 0.16 };
  }

  // Where it's seen from -----------------------------------------------------------------------------------------
  /** Up on the stick, as a direction on the floor. */
  ways(camera) { if (this.world.flat || camera === 'side') return { up: { x: 0, z: -1 }, right: { x: 1, z: 0 } }; const m = this.facing(); return { up: { x: m, z: 0 }, right: { x: 0, z: m } }; }
  facing() { return this.court === 'half' || this.team === 0 ? 1 : -1; }
  camera(c, dt, kind) {
    const own = this.players.get(this.me) ?? this.balls[0] ?? { x: 7, z: 0 }, ball = this.balls[0] ?? own, m = this.facing(), e = 1 - Math.exp(-dt * 5);
    const at = this.mode === 'match' ? { x: own.x * 0.62 + ball.x * 0.38, z: own.z * 0.62 + ball.z * 0.38 } : own; this.focus.x += (at.x - this.focus.x) * e; this.focus.z += (at.z - this.focus.z) * e;
    const f = this.focus, eye = kind === 'side' || this.watching ? new THREE.Vector3(clamp(f.x * 0.82, -9, 9), 6.0, 10.2) : new THREE.Vector3(clamp(f.x - m * 6.6, -16.4, 16.4), 3.9, clamp(f.z * 0.72, -6, 6)), look = kind === 'side' || this.watching ? new THREE.Vector3(f.x * 0.94, 1.1, f.z * 0.5 - 0.6) : new THREE.Vector3(f.x + m * 3.4, 1.35, f.z * 0.78);
    this.eye ??= eye.clone(); // Closer in for a dunk, and a knock when it goes down.
    const rising = own.doing === 'dunk' || own.doing === 'hang' || own.doing === 'oop'; this.near = mix(this.near ?? 0, rising && kind !== 'side' ? 1 : 0, 1 - Math.exp(-dt * 3.5)); if (this.near > 0.01) { eye.lerp(V().set(own.x - m * 3.7, 2.7, own.z * 0.6 + (own.z >= 0 ? 1.7 : -1.7)), this.near * 0.75); look.lerp(V().set(m * COURT.hoopX, 2.45, 0), this.near * 0.7); }
    this.eye.lerp(eye, e); c.position.copy(this.eye); if (this.kick > 0.01) { c.position.y += sin(this.clock * 70) * 0.05 * this.kick; c.position.x += sin(this.clock * 53) * 0.03 * this.kick; this.kick *= Math.exp(-dt * 9); } this.aim.lerp(look, this.aimed ? e : 1); this.aimed = true; c.lookAt(this.aim);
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
  dispose() { this.gone_ = true; for (const m of this.marks ?? []) { m.removeFromParent(); m.geometry.dispose(); m.material.dispose(); } for (const one of this.players.values()) this.gone(one); for (const b of this.balls) { b.mesh?.removeFromParent(); b.mesh?.traverse(o => o.geometry?.dispose()); } this.players.clear(); this.balls = []; }
}
