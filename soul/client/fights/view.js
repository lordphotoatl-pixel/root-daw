// A fight as you see it: the server's pictures smoothed, with your own fighter moving the moment you press and put right as news comes in.
// It only draws and guesses. Nothing worked out here changes what lands.
import * as THREE from 'three';
import { load } from '../characters/build.js';
import { nobody } from '../world/plan.js';
import { Character } from '../characters/character.js';
import { BONE } from '../characters/rig.js';
import { gone, hipsOf, lookFor, player } from '../sports/people.js';
import { take } from '../sports/moves.js';
import { aim, fighting, gripping, plants, RATE, settle, stand, TURNS } from './moves.js';
import { leaning } from './ground.js';
import { hands } from './hands.js';
import { APART, choose, DODGE, lockOf, MOVES, PACE, RING } from '../../server/fights/rules.mjs';
import { sound } from './sounds.js';
import { Fluff, Wounds } from './stuffing.js';
import { DAYO } from '../street/people.js'; import { dress } from '../street/dayo.js';

const { PI, sin, cos, min, max, hypot, abs, atan2 } = Math, clamp = (v, a = 0, b = 1) => min(b, max(a, v)), mix = (a, b, t) => a + (b - a) * t;
const turnTo = (from, to) => { const d = to - from; return atan2(sin(d), cos(d)); }, SIDES = ['#d93848', '#dfe7ec'];
const MINE = 60, OTHERS = 110;      // how far in the past the other one is shown, in milliseconds: fighters hear twice as often as those who watch
const HEAD = new THREE.Vector3(), LOOK = new THREE.Vector3(), EYE = new THREE.Vector3();
/** What stands where in a fighter's line of a picture. */
const read = p => ({ id: p[0], x: p[1], z: p[2], a: p[3], health: p[4], wind: p[5], doing: p[6], t: p[7], k: p[8], long: p[9], high: p[10] === 1, side: p[11], hard: p[12], met: p[13] === 1, style: p[14] });

export class Bout {
  constructor({ id, me, players, people, world, watching, torn = false }) { Object.assign(this, { id, me, watching, world, torn, cards: players, people }); this.worst = players.map(() => 0); this.behind = watching ? OTHERS : MINE; this.pictures = []; this.clock = 0; this.yaw = 0; this.kick = 0; this.sparks = []; this.v = { x: 0, z: 0 }; this.guess = null; this.stage(world); }
  get last() { return this.pictures.at(-1)?.s; }
  get mine() { const p = this.last?.p.find(o => o[0] === this.me); return p && !this.watching ? read(p) : null; }
  has(id) { return this.cards.some(p => p.id === id); }
  /** Puts both on the floor of a view: the first time, and again when the view is made anew. */
  stage(world) {
    this.world = world; this.eye = null; this.ahead = null; this.sparks = []; this.fighters = this.cards.map((p, i) => {
      const one = { ...p, i, x: i ? 0.95 : -0.95, z: RING.at, a: i ? -PI / 2 : PI / 2, speed: 0, along: 1, across: 0, phase: i * 2, doing: '', t: 0, k: -1, health: 100, wind: 100 }; if (world.flat) { one.avatar = nobody(); return one; }
      Character.detail = world.qualityName === 'high' ? 'high' : world.qualityName === 'low' ? 'low' : 'medium'; one.avatar = player({ ...lookFor(p.id.startsWith('bot-dayo-') ? DAYO : this.people.find(o => o.id === p.id)?.avatar, p.id), cans: 0, carried: 0 }); world.scene.add(one.avatar.group); return one; }); this.stuff(this.torn);
    // Every level of detail is made before the first bell, one at a time, so nothing has to be made in the middle of a fight.
    if (!world.flat) load().then(() => this.fighters.forEach((f, i) => [0, 1, 2].forEach(n => setTimeout(() => { if (!this.over && this.fighters.includes(f) && f.avatar.levels && !f.avatar.look.who) { f.avatar.level(n); if (n === 1 && f.id.startsWith('bot-dayo-')) dress(f.avatar); } }, 60 + (i * 3 + n) * 90))));
  }
  /** The computer's fighter says something, `mouth` being its shape so many seconds in. */
  says(who, secs, mouth) { const at = performance.now(); this.words = { who, at, mouth: t => t < secs ? mouth(t) : [0, 0, 0] }; }
  /** Turns split seams, the cotton that comes out of them and bruises on or off. */
  stuff(on) { this.torn = on; for (const f of this.fighters) { f.wounds?.dispose(); f.wounds = null; } this.fluff?.dispose(); this.fluff = null; if (!on || this.world.flat) return; this.fluff = new Fluff(this.world.scene); for (const f of this.fighters) { f.wounds = new Wounds(f.avatar, f.i + 1); f.wounds.set(this.worst[f.i]); } }
  clear() { for (const f of this.fighters) f.wounds?.dispose(); this.fluff?.dispose(); this.fluff = null; for (const f of this.fighters) if (f.avatar.bones) gone(f.avatar); else f.avatar.dispose(); for (const s of this.sparks) this.out(s); this.sparks = []; this.fighters = []; }
  dispose() { this.over = true; this.clear(); }

  hear({ s, e = [] }) {
    const at = performance.now(); if (this.pictures.length && s.n < this.last.n) this.pictures = []; this.pictures.push({ at, s }); if (this.pictures.length > 14) this.pictures.shift();
    const lag = at - s.n; this.lag = this.lag === undefined || abs(lag - this.lag) > 1500 || lag < this.lag ? lag : this.lag + (lag - this.lag) * 0.01;
    for (const one of e) this.happened(one);
  }
  /** Whoever is drawn a moment behind is also hit a moment later, so what's heard and what's seen come together. */
  happened(e) {
    const own = e.id === this.me && !this.watching, near = this.watching ? 0.55 : 1, say = (name, loud) => { if (!this.quiet) sound(name, loud * near, (this.of(e.id)?.x ?? 0) / 7); };
    setTimeout(() => {
      if (this.over) return; const p = this.of(e.id);
      if (e.what === 'hit') { const big = MOVES[e.move].hurt >= 12 || e.down; say(big ? 'crack' : 'hit', big ? 1.5 : 1.1); this.kick = max(this.kick, big ? 2 : 0.8); this.stick(big ? 0.085 : 0.045); this.spark(p, e, big); if (e.down) setTimeout(() => { if (!this.over && !this.quiet) sound('floor', 0.9 * near); }, 360); p?.avatar.feel?.('sad', 0.8); this.wound(p, e, big); }
      if (e.what === 'grab') say('block', 0.5); if (e.what === 'break' || e.what === 'free') { say('swing', 0.8); this.kick = max(this.kick, 0.3); }
      if (e.what === 'block' || e.what === 'broken') { say(e.what, e.what === 'broken' ? 1 : 0.8); this.kick = max(this.kick, 0.25); this.spark(p, e, false, true); }
      if (e.what === 'go' || e.what === 'round') { if (!this.quiet) sound('bell', 0.55 * near); if (e.what === 'round' && p) p.avatar.feel?.('hyped', 3); }
    }, own || e.what === 'go' ? 0 : this.behind);
  }
  /** Both hang for a moment where it lands, then catch up. Only what's drawn does: the server's fight goes on. */
  stick(s) { for (const f of this.fighters) f.stuck = { for: s, at: this.clock }; }
  late(one) { const k = one.stuck; if (!k || lockOf(one.doing)) return 0; const past = this.clock - k.at; if (past > k.for * 3.4) { one.stuck = null; return 0; } return past < k.for ? past : k.for * (1 - (past - k.for) / (k.for * 2.4)); }
  /** What a hit leaves. It never shows more than the health that's gone. */
  wound(p, e, big) { if (!p) return; const m = MOVES[e.move], gone = 1 - (this.last?.p[p.i][4] ?? 100) / 100; this.worst[p.i] = max(this.worst[p.i], gone); p.wounds?.set(this.worst[p.i]); if (!this.fluff || !p.avatar.bones || !(m.high || e.down)) return; const o = this.fighters[1 - p.i], d = hypot(p.x - o.x, p.z - o.z) || 1; if (!p.wounds?.open(HEAD)) return; this.fluff.burst(HEAD, (p.x - o.x) / d, (p.z - o.z) / d, Math.round((big ? 11 : 4) + gone * (big ? 12 : 6)), big ? 1.25 : 0.85); }
  of(id) { return this.fighters.find(p => p.id === id); }

  // Your own fighter ---------------------------------------------------------------------------------------------
  /** The guarded moves somebody has learned in a style, or null for all of them. */
  opened(style) { const { open } = this.of(this.me) ?? {}; return open ? open[style] ?? [] : null; }
  /** A button was pressed. If they could do it by the last news, they're shown doing it now and not when the server says so. */
  press(what, want) {
    const m = this.mine; if (!m || this.last.phase !== 'live' || (this.guess && performance.now() - this.guess.at < 200) || (m.doing !== '' && m.doing !== 'guard')) return;
    if (what === 'dodge') { if (m.wind < DODGE.cost) return; const still = hypot(want.x, want.z) < 0.3, on = want.x * sin(m.a) + want.z * cos(m.a), left = want.x * cos(m.a) - want.z * sin(m.a); this.guess = { doing: 'dodge', at: performance.now(), k: m.k, side: still || (abs(on) > abs(left) && on < 0) ? 0 : left >= 0 ? 1 : -1 }; return; }
    const kind = choose(what, want.guard, null, m.style, this.opened(m.style)); if (kind && m.wind >= MOVES[kind].cost) this.guess = { doing: kind, at: performance.now(), k: m.k };
  }
  lead(one, dt, want) {
    const m = this.mine, now = performance.now(), age = clamp(now - this.lag - this.last.n, 0, 150), g = this.guess; Object.assign(one, { health: m.health, wind: m.wind, long: m.long, high: m.high, hard: m.hard, side: m.side, style: m.style });
    if (g && (now - g.at > 1200 || (m.k !== g.k && m.doing !== g.doing) || (m.k === g.k && now - g.at > 320))) this.guess = null;
    if (this.guess) { this.does(one, g.doing, g.at); one.t = max((now - g.at) / 1000, m.doing === g.doing ? (m.t + age) / 1000 : 0); if (g.doing === 'dodge') one.side = g.side; }
    else { this.does(one, m.doing === '' && want.guard ? 'guard' : m.doing === 'guard' && !want.guard ? '' : m.doing, m.k); one.t = (m.t + age) / 1000; }
    const free = this.last.phase === 'live' && (one.doing === '' || one.doing === 'guard'), at = this.ahead ??= { x: m.x, z: m.z, a: m.a }, o = this.fighters[1 - one.i], off = hypot(at.x - m.x, at.z - m.z);
    const lock = lockOf(m.doing) ? m.doing : ''; if (off > 1.2 || lock !== (this.lock ?? '')) Object.assign(at, { x: m.x, z: m.z, a: m.a });
    this.lock = lock; if (free) { const dx = o.x - at.x, dz = o.z - at.z, d = hypot(dx, dz) || 1, on = (want.x * dx + want.z * dz) / d, pace = one.doing === 'guard' ? PACE.guard : on > 0.3 ? PACE.on : PACE.off, k = 1 - Math.exp(-16 * dt); this.v.x += (want.x * pace - this.v.x) * k; this.v.z += (want.z * pace - this.v.z) * k; at.x += this.v.x * dt; at.z += this.v.z * dt; }
    else { const was = this.pictures.at(-2)?.s, q = was?.p.find(p => p[0] === this.me), gap = q ? (this.last.n - was.n) / 1000 : 0; this.v = gap > 0.005 && gap < 0.2 ? { x: clamp((m.x - q[1]) / gap, -4, 4), z: clamp((m.z - q[2]) / gap, -4, 4) } : { x: 0, z: 0 }; at.x += this.v.x * dt; at.z += this.v.z * dt; }
    const e = 1 - Math.exp(-dt * (free ? 6 : 16)), then = min(0.12, age / 1000 + (free ? 0.04 : 0)); at.x += (m.x + this.v.x * then - at.x) * e; at.z += (m.z + this.v.z * then - at.z) * e;
    const dx = at.x - o.x, dz = at.z - o.z, d = hypot(dx, dz); if (d < APART && d > 0.01 && !lock && one.doing !== 'down') { at.x = o.x + dx / d * APART; at.z = o.z + dz / d * APART; }
    at.x = clamp(at.x, -RING.x, RING.x); at.z = clamp(at.z, RING.at - RING.z, RING.at + RING.z); at.a += turnTo(at.a, m.a) * (1 - Math.exp(-dt * 18)); Object.assign(one, { x: at.x, z: at.z, a: at.a });
  }
  /** Notes when somebody starts something new, so their air can be heard. */
  does(one, doing, k) { if (one.doing === doing && one.k === k) return; const fresh = MOVES[doing] && one.key !== `${doing} ${k}`; one.key = `${doing} ${k}`; one.doing = doing; one.k = k; if (fresh && !(typeof k === 'number' && k < 1000 && one.said && performance.now() - one.said < 220)) { one.said = performance.now(); if (!this.quiet) sound(MOVES[doing].hurt >= 12 || MOVES[doing].low ? 'heavy' : 'swing', this.watching ? 0.22 : 0.4, one.x / 7); } }

  // Every frame --------------------------------------------------------------------------------------------------
  step(dt, want) {
    this.clock += dt; const { pictures, last } = this; if (!last) return;
    const then = performance.now() - this.lag - this.behind; let i = pictures.length - 1; while (i > 0 && pictures[i].s.n > then) --i;
    const a = pictures[i].s, b = pictures[i + 1]?.s ?? a, t = b === a ? 0 : clamp((then - a.n) / (b.n - a.n || 1)), past = b === a ? clamp(then - a.n, 0, 120) : 0;
    for (const one of this.fighters) {
      if (one.id === this.me && !this.watching) continue; const p = read(a.p[one.i]), q = read(b.p[one.i]), k = hypot(p.x - q.x, p.z - q.z) > 1 ? 1 : t, s = p.k === q.k && p.doing === q.doing ? p : q.t / 1000 <= (then - a.n) / 1000 + 0.001 || t >= 1 ? q : p;
      const whole = p.k !== q.k && (lockOf(p.doing) || lockOf(q.doing));      // taking hold and letting go move them at once, together with the pose that goes with it
      Object.assign(one, whole ? { x: s.x, z: s.z, a: s.a } : { x: mix(p.x, q.x, k), z: mix(p.z, q.z, k), a: p.a + turnTo(p.a, q.a) * k }, { health: q.health, wind: q.wind, style: q.style, long: s.long, high: s.high, side: s.side, hard: s.hard }); this.does(one, s.doing, s.k); one.t = (s === p ? p.t + (p.k === q.k ? (q.t - p.t) * t : min(b.n - a.n, max(0, then - a.n))) + past : max(0, q.t - (b.n - then))) / 1000;
    }
    const own = !this.watching && this.of(this.me); if (own && want) this.lead(own, dt, want);
    for (const one of this.fighters) this.pose(one, dt); this.flash(dt); this.fluff?.step(dt);
  }
  pose(one, dt) {
    const { avatar } = one, px = one.x - (one.px ?? one.x), pz = one.z - (one.pz ?? one.z), going = hypot(px, pz), e = 1 - Math.exp(-dt * 12); one.px = one.x; one.pz = one.z; if (going > 0.7) one.speed = 0; else if (dt > 0) one.speed = mix(one.speed, going / dt, 1 - Math.exp(-dt * 16));
    if (going > 0.002 && going < 0.7) { one.along = mix(one.along, (px * sin(one.a) + pz * cos(one.a)) / going, e); one.across = mix(one.across, (px * cos(one.a) - pz * sin(one.a)) / going, e); }
    if (this.world.flat) return; const size = avatar.joints ? max(0.7, avatar.scale * avatar.joints[BONE.thighL][1] / 0.9) : 1, free = one.doing === '' || one.doing === 'guard'; if (free) one.phase += dt * one.speed * RATE / size;
    avatar.tired = clamp(1 - one.wind / 100) * 0.8; { const w = this.words, shape = w && one.id.startsWith(w.who) ? w.mouth((performance.now() - w.at) / 1000) : null; if (shape) avatar.speak?.(shape, shape[0], dt); else avatar.speak?.(this.world.mouths?.get(one.id), this.world.levels?.get(one.id) ?? 0, dt); }
    avatar.ground = plants(one.doing, one.t, one.long); avatar.flying = 0;
    const s = { style: one.style, doing: one.doing, t: max(0, one.t - this.late(one)), long: one.long || 0.32, stay: one.doing === 'down' ? one.long : undefined, high: one.high, side: one.side, hard: one.hard, speed: one.speed, along: one.along, across: one.across, phase: one.phase, clock: this.clock + one.i * 1.7, tired: clamp((45 - one.wind) / 45), size: avatar.scale ?? 1 }, o = this.fighters[1 - one.i]; if (o?.avatar.joints) s.lifter = hipsOf(o.avatar) / 0.93;
    const pose = fighting(s), lock = lockOf(one.doing), was = lockOf(one.shown ?? ''), loosed = was && !lock, held = lock || loosed, e2 = 1 - Math.exp(-dt * 13), near = pose.near ?? 0, yaw = pose.yaw ?? 0; one.shown = one.doing;
    // While two are locked together a pose moves the whole body too. What it does then is timed to the other one, so it isn't smoothed.
    one.near = held ? near : mix(one.near ?? 0, near, e2); one.yaw = held ? yaw : mix(one.yaw ?? 0, yaw, e2); pose.fluid = true; if (loosed && avatar.posed) { Object.assign(avatar.posed, { by: pose.by ?? 0, bz: pose.bz ?? 0, bx: pose.bx ?? 0 }); if (avatar.speeds) avatar.speeds.by = avatar.speeds.bz = avatar.speeds.bx = 0; } stand(avatar, one, one.x, one.z, one.a);
    const holding = gripping(avatar, o?.avatar, one.doing, one.t); if (holding) { /* hands have hold of somebody */ } else if (MOVES[one.doing] && !MOVES[one.doing].grab && o?.avatar.bones && hypot(o.x - one.x, o.z - one.z) < MOVES[one.doing].reach + 0.12 && o.doing !== 'down' && o.doing !== 'out') { o.avatar.bone(MOVES[one.doing].high ? 'head' : 'spine').getWorldPosition(HEAD); HEAD.x -= sin(one.a) * 0.13; HEAD.y += 0.05; HEAD.z -= cos(one.a) * 0.13; aim(avatar, s, HEAD); } else aim(avatar, s, null); leaning(avatar, pose, s.size);
    take(avatar, pose, dt, free ? 16 : lock ? 44 : 34, this.world.camera.position.distanceTo(avatar.group.position)); if ((TURNS.includes(one.doing) && !avatar.ground) || (lock && !lock.on)) settle(avatar, one.doing); if (this.world.camera.position.distanceTo(avatar.group.position) < 14) hands(avatar, s, pose, holding ? avatar.holds : null);
  }

  // Where a hit lands: a short bright star, and nothing worse than that ------------------------------------------------
  spark(p, e, big, guard = false) {
    if (!p) return; const o = this.fighters[1 - p.i], m = MOVES[e.move]; p.lit = performance.now(); if (this.world.flat || !p.avatar.bones) return;
    STAR ??= star(); const s = new THREE.Sprite(new THREE.SpriteMaterial({ map: STAR, color: guard ? '#a9c4d6' : big ? '#ff8d98' : '#ffffff', transparent: true, depthWrite: false, depthTest: false, toneMapped: false, rotation: Math.random() * PI })), d = hypot(o.x - p.x, o.z - p.z) || 1; p.avatar.bone(m.low ? 'shinL' : m.high ? 'head' : 'spine').getWorldPosition(s.position);
    s.position.x += (o.x - p.x) / d * 0.17; s.position.y += m.high ? 0.06 : 0; s.position.z += (o.z - p.z) / d * 0.17; s.size = guard ? 0.36 : big ? 1.05 : 0.6; s.t = 0; s.renderOrder = 5; this.world.scene.add(s); this.sparks.push(s); if (this.sparks.length > 6) this.out(this.sparks.shift());
  }
  out(s) { s.removeFromParent(); s.material.dispose(); }
  flash(dt) { this.sparks = this.sparks.filter(s => { s.t += dt; const u = s.t / 0.2; if (u >= 1) { this.out(s); return false; } const k = s.size * (0.45 + 0.75 * (1 - (1 - u) ** 3)); s.scale.set(k, k, 1); s.material.opacity = 1 - u * u; return true; }); }

  // Where it's seen from -----------------------------------------------------------------------------------------
  /** Up and right on the stick, as directions on the floor. */
  ways() { const y = this.world.flat ? 0 : this.yaw, s = sin(y), c = cos(y); return { up: { x: -s, z: -c }, right: { x: c, z: -s } }; }
  camera(c, dt) {
    const [a, b] = this.fighters, e = 1 - Math.exp(-dt * 5), dx = b.x - a.x, dz = b.z - a.z, gap = hypot(dx, dz), side = turnTo(this.yaw, atan2(-dz, dx)), off = abs(side) > PI / 2 ? side - PI * Math.sign(side) : side;
    // It goes round with them so neither hides the other, from whichever side is nearer. A little turning doesn't move it.
    if (gap > 0.3) this.yaw += Math.sign(off) * max(0, abs(off) - 0.22) * (1 - Math.exp(-dt * 3.2));
    const half = Math.tan(c.fov * PI / 360), fell = p => p.doing === 'down' || p.doing === 'out' || (p.t > 0.35 && /^(takedown|trip|ankle):in/.test(p.doing)); const high = [a, b].some(p => p.doing === 'press:in' && p.t > 0.5 && p.t < 1.3); this.up = mix(this.up ?? 0, high ? 1 : 0, 1 - Math.exp(-dt * 5)); this.wide = mix(this.wide ?? 0, high || fell(a) || fell(b) ? 1 : 0, 1 - Math.exp(-dt * 4)); const far = clamp(max(1.3 / half, (gap / 2 + 0.85 + this.wide * 1.0) / (half * c.aspect)), 2.4, 5.8), lie = (fell(a) ? sin(a.a) : fell(b) ? sin(b.a) : 0) * 0.8 * this.wide, x = (a.x + b.x) / 2 - lie, z = (a.z + b.z) / 2; EYE.set(clamp(x + sin(this.yaw) * far, -10, 10), 1.42, clamp(z + cos(this.yaw) * far, -4.6, 4.6)); LOOK.set(x, 0.92 + this.up * 0.3, z);
    if (!this.eye) { this.eye = EYE.clone(); this.at = LOOK.clone(); } this.eye.lerp(EYE, e); this.at.lerp(LOOK, e); c.position.copy(this.eye); if (this.kick > 0.01) { c.position.lerp(this.at, 0.03 * min(1.5, this.kick)); c.position.y += sin(this.clock * 74) * 0.022 * this.kick; c.position.x += sin(this.clock * 57) * 0.02 * this.kick; this.kick *= Math.exp(-dt * 11); } c.lookAt(this.at);
  }
  /** The same fight on the floor plan: which way they face, what they throw and how far it goes. */
  flat(g, X, Y, s) {
    const now = performance.now(); for (const one of this.fighters) {
      const x = X(one.x), y = Y(one.z), r = max(9, 0.27 * s), self = one.id === this.me, m = MOVES[one.doing], sx = sin(one.a), sy = cos(one.a), low = one.doing === 'down' || one.doing === 'out'; g.save(); if (low) g.globalAlpha = 0.6;
      if (one.doing.endsWith(':on')) { const o = this.fighters[1 - one.i]; g.strokeStyle = '#fff'; g.lineWidth = 10; g.lineCap = 'round'; g.beginPath(); g.moveTo(x, y); g.lineTo(X(o.x), Y(o.z)); g.stroke(); }
      if (m) { const t = one.t * 1000, k = t < m.wind ? t / m.wind * 0.55 : t < m.wind + m.live + 40 ? 1 : max(0, 1 - (t - m.wind - m.live) / m.back), l = r + k * (m.reach * s - r * 1.4), swing = m.side ? (1 - k) * 0.9 : 0, a = one.a + swing; g.strokeStyle = '#fff'; g.lineWidth = m.button === 'punch' || one.doing === 'upper' ? 5 : 8; g.lineCap = 'round'; g.beginPath(); g.moveTo(x, y); g.lineTo(x + sin(a) * l, y + cos(a) * l); g.stroke(); }
      g.fillStyle = now - (one.lit ?? -999) < 130 ? '#fff' : SIDES[one.i]; g.strokeStyle = self ? '#fff' : '#26313a'; g.lineWidth = self ? 3 : 1.6; g.beginPath(); g.moveTo(x + sx * r * 1.45, y + sy * r * 1.45); g.arc(x, y, r, PI / 2 - one.a + 0.6, PI / 2 - one.a - 0.6 + PI * 2); g.closePath(); g.fill(); g.stroke();
      if (one.doing === 'guard' || one.doing === 'blocked') { g.strokeStyle = '#a9c4d6'; g.lineWidth = 4; g.beginPath(); g.arc(x, y, r * 1.6, PI / 2 - one.a - 0.75, PI / 2 - one.a + 0.75); g.stroke(); }
      g.fillStyle = '#fff'; g.font = '500 12px Inter, system-ui'; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText(self ? 'You' : one.name, x, y - r * 1.45 - 9); g.restore();
    }
  }
}
let STAR = null;
function star() {
  const c = document.createElement('canvas'); c.width = c.height = 128; const g = c.getContext('2d'); g.translate(64, 64); const glow = g.createRadialGradient(0, 0, 0, 0, 0, 46); glow.addColorStop(0, 'rgba(255,255,255,.9)'); glow.addColorStop(1, 'rgba(255,255,255,0)'); g.fillStyle = glow; g.beginPath(); g.arc(0, 0, 46, 0, 7); g.fill();
  g.fillStyle = '#fff'; for (let i = 0; i < 9; ++i) { g.rotate(PI * 2 / 9); const l = i % 2 ? 40 : 61; g.beginPath(); g.moveTo(-4.5, 12); g.lineTo(0, l); g.lineTo(4.5, 12); g.fill(); } const map = new THREE.CanvasTexture(c); map.colorSpace = THREE.SRGBColorSpace; return map;
}
