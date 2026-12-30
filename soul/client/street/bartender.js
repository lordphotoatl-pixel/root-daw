// The bartenders: Odessa in the casino and Bishop in the club. With nobody there they polish glasses, wipe the counter and shake something up. When somebody comes
// they walk over to them, and when somebody orders they get the glass and the bottle from under the counter, pour, and slide it across.
// Which drinks somebody may see poured is decided before it gets here (World.pours): nobody is shown a strong drink who hasn't told the server they are 18 or older.
import * as THREE from 'three';
import { Character } from '../characters/character.js'; import { stride } from '../characters/steps.js'; import { lookFor, STARTS } from '../characters/look.js'; import { Hands } from '../world/hands.js'; import { easing } from '../world/holding.js'; import { bowTie } from '../world/dealers.js'; import { cup } from '../world/props.js';
import { along, flat, full, Stream } from './habits.js'; import { roundOf, looseOf, carry } from './holds.js'; import { bottleOf, cloth, colourOf, empty, shaker } from './pours.js';
const { PI, sin, cos, min, max, abs, hypot, exp } = Math, V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z), clamp = (x, a = 0, b = 1) => max(a, min(b, x)), turnTo = (a, b) => { let d = (b - a) % (PI * 2); if (d > PI) d -= PI * 2; if (d < -PI) d += PI * 2; return d; };
const { man: M, woman: W } = STARTS, plainly = { hat: 0, pattern: 0, overPattern: 0, legPattern: 0, cans: 0, grill: 0, dye: 0, carried: 1, tuck: 1, glasses: 0, stance: 0, wear: 8, legs_: 20, metal: 0, spots: 0 };
/** Who stands where. Made up for these two rooms. */
export const KEEPERS = {
  casino: { name: 'Odessa', tie: '#d93848', look: { ...W, ...plainly, over: 0, skin: '#8a5433', hair: '#17120f', eyes: '#5f7a45', style: 36, top: '#23252e', bottom: 12, legs: '#1e2027', shoe: 10, shoes: '#17181c', extra: '#23252e', paint: 3, chains: 0, pierced: 16, hands: 5, weight: 48, height: 68, shape: 7, lips: 60 } },
  club: { name: 'Bishop', tie: '#e0a83a', look: { ...M, ...plainly, over: 0, skin: '#6b4128', hair: '#17120f', eyes: '#4a2c17', style: 26, beard: 5, top: '#23252e', bottom: 12, legs: '#1e2027', shoe: 2, shoes: '#17181c', extra: '#23252e', chains: 0, pierced: 4, hands: 1, weight: 66, height: 62, shape: 5 } } };

/** What they do, one after the other. Each says where both hands are at which moments, in their own space: +z is over the counter, +x is their left. */
const ACTS = {
  rest: { secs: 3.2, plan: k => ({ L: [[0.7, () => k.rest('L')], [3.2, () => k.rest('L')]], R: [[0.6, () => k.rest('R')], [3.2, () => k.rest('R')]] }) },
  polish: { secs: 7.4, wares: { glass: empty, cloth }, plan(k) {
    const at = [0.05, k.high + 0.2, 0.31], hold = lean => () => k.round('L', 'cup', { at, up: [-0.25 + lean, 1, 0.12], out: [-1, 0, 0.3], elbow: [0.8, -0.7, -0.2] }), rub = i => () => k.open('R', { at: [at[0] - 0.012 + 0.018 * cos(i * 1.9), at[1] + 0.055 + 0.022 * sin(i * 1.3), at[2] + 0.02 * sin(i * 1.9)], fingers: [0.75, 0.05 + 0.25 * sin(i * 1.9), 0.6], palm: [0.55, -0.75, -0.2], bend: 0.7, elbow: [-0.8, -0.6, -0.2] });
    return { L: [[0.55, () => k.under('L')], [1.3, hold(0)], [3.4, hold(0.3)], [5.4, hold(0)], [6.3, () => k.under('L')], [7.2, () => k.rest('L')]], R: [[0.55, () => k.under('R')], ...Array.from({ length: 14 }, (_, i) => [1.4 + i * 0.29, rub(i)]), [6.3, () => k.under('R')], [7.2, () => k.rest('R')]] }; },
    place(k, t, { glass, cloth }) { const on = t > 0.55 && t < 6.3; glass.visible = cloth.visible = on; if (!on) return; carry(k.p, 'L', glass, 'cup'); k.lay(cloth, 'R', 0.6); } },
  wipe: { secs: 5.6, wares: { cloth }, plan(k) {
    const at = i => () => k.open('R', { at: [-0.2 + 0.15 * cos(i * PI), k.high + 0.012, k.edge + 0.2 + 0.07 * sin(i * 1.7)], fingers: [0.35, 0, 1], palm: [0, -1, 0], bend: 0.12, elbow: [-1, -0.1, -0.3] }); return { L: [[0.6, () => k.rest('L')], [5.6, () => k.rest('L')]], R: [[0.55, () => k.under('R')], ...Array.from({ length: 8 }, (_, i) => [1.2 + i * 0.42, at(i)]), [4.9, () => k.under('R')], [5.5, () => k.rest('R')]] }; },
    place(k, t, { cloth }) { cloth.visible = t > 0.55 && t < 4.9; if (cloth.visible) k.lay(cloth, 'R', 1); } },
  shake: { secs: 4.6, wares: { shaker }, plan(k) {
    const way = V(0.55, 0.8, -0.1).normalize(), mid = i => V(-0.12, k.high + 0.3, 0.3).addScaledVector(way, i % 2 ? 0.045 : -0.035), R = i => () => k.round('R', 'can', { at: mid(i), up: way.toArray(), out: [0.75, -0.5, 0.25], elbow: [-1, -0.25, -0.3] }), L = i => () => k.open('L', { at: mid(i).addScaledVector(way, 0.122), fingers: [-0.55, 0.3, 0.55], palm: way.clone().negate().toArray(), bend: 0.5, elbow: [1, -0.2, -0.2] });
    return { L: [[0.5, () => k.under('L')], [1.1, L(0)], ...Array.from({ length: 17 }, (_, i) => [1.3 + i * 0.13, L(i)]), [4.0, () => k.under('L')], [4.6, () => k.rest('L')]], R: [[0.5, () => k.under('R')], [1.1, R(0)], ...Array.from({ length: 17 }, (_, i) => [1.3 + i * 0.13, R(i)]), [4.0, () => k.under('R')], [4.6, () => k.rest('R')]] }; },
    place(k, t, { shaker }) { shaker.visible = t > 0.5 && t < 4.0; if (shaker.visible) carry(k.p, 'R', shaker, 'can'); } },
  pour: { secs: 5.2, plan(k) {
    const foot = k.foot, glass = V(0.03, k.high + foot, k.edge + 0.17), over = glass.clone().add(V(-0.012, foot + 0.05, 0)), tilt = a => V(sin(a), cos(a), 0), tip = a => { const u = tilt(a); return k.round('R', 'can', { at: over.clone().addScaledVector(u, -0.215), up: u.toArray(), out: [cos(a), -sin(a), 0.35], elbow: [-1, 0.05, -0.35] }); };
    const hold = (dz, more = 0) => () => k.round('L', 'cup', { at: [glass.x, glass.y, glass.z + dz], up: [0, 1, 0], out: [-0.8, 0, 0.6], elbow: [0.9, -0.3 + more, -0.3] });
    return { L: [[0.5, () => k.under('L')], [1.05, hold(0)], [3.35, hold(0)], [4.05, hold(0.25)], [4.3, hold(0.25)], [5.1, () => k.rest('L')]],
      R: [[0.5, () => k.under('R')], [1.1, () => k.round('R', 'can', { at: [-0.2, k.high + 0.17, 0.3], up: [0.1, 1, 0], out: [0.9, 0, 0.35], elbow: [-1, -0.2, -0.3] })], [1.75, () => tip(1.62)], [2.05, () => tip(1.92)], [2.9, () => tip(2.0)], [3.2, () => tip(1.5)], [3.7, () => k.round('R', 'can', { at: [-0.2, k.high + 0.17, 0.28], up: [0.1, 1, 0], out: [0.9, 0, 0.35], elbow: [-1, -0.2, -0.3] })], [4.3, () => k.under('R')], [5.0, () => k.rest('R')]] }; },
    place(k, t, { bottle, glass }) { bottle.visible = t > 0.5 && t < 4.3; if (bottle.visible) carry(k.p, 'R', bottle, 'can'); glass.visible = t > 0.5 && !k.given; if (glass.visible) { carry(k.p, 'L', glass, 'cup'); if (t > 1.05) { glass.position.y = k.high + k.foot; glass.quaternion.identity(); } }
      const on = t > 1.95 && t < 3.05, mouth = V(0, bottle.mouth, 0).applyQuaternion(bottle.quaternion).add(bottle.position); k.stream.show(mouth, V(mouth.x + 0.004, k.high + 0.02 + (k.foot * 0.9) * clamp((t - 2) / 1.1), glass.position.z), on); } },
};
const IDLE = ['polish', 'rest', 'wipe', 'polish', 'shake', 'rest'];

export class Bartender {
  /** They stand on a low platform, as behind any real bar (`up`). at: the middle of where they walk, angle: which way they face, high: the counter's top, edge: how far in front of them it begins, long: how far they walk to either side. */
  constructor(room, kind, { at, angle, high, edge = 0.2, long, up = 0.11 }) { Object.assign(this, { room, at: V(at[0], up, at[1]), angle, high: high - up, edge, long, kind, name: KEEPERS[kind].name, s: 0, to: 0, t: 0, n: 0, orders: [], now: {}, time: 0, face: angle }); this.way = V(cos(angle), 0, -sin(angle)); }
  get look() { return lookFor(KEEPERS[this.kind].look, this.name); }
  make() {
    const c = this.c = new Character(this.look, { alive: false }); this.group = c.group; this.group.userData.living = true; this.p = { c, group: c.group, hands: new Hands({ character: c, group: c.group }), loose: { L: true, R: true } }; c.feel('happy'); c.change('dealing'); this.tie = bowTie(c, KEEPERS[this.kind].tie); this.stand(); this.room.group.add(this.group); this.stream = new Stream(this.group, '#ffffff'); this.start('rest');
  }
  get groups() { return this.group ? [this.group] : []; }
  stand() { this.group.position.copy(this.at).addScaledVector(this.way, this.s); this.group.rotation.y = this.face; }
  // Where hands go.
  round(side, name, how) { return roundOf(this.p, side, name, how); } open(side, how) { return looseOf(this.p, side, how); }
  rest(side) { const x = side === 'L' ? 1 : -1; return this.open(side, { at: [x * 0.21, this.high + 0.011, this.edge + 0.1], fingers: [-x * 0.35, 0, 1], palm: [0, -1, 0], bend: 0.16, elbow: [x, -0.1, -0.45] }); }
  under(side) { const x = side === 'L' ? 1 : -1; return this.open(side, { at: [x * 0.24, this.high - 0.17, this.edge - 0.07], fingers: [-x * 0.2, -0.5, 0.8], palm: [-x, -0.1, 0], bend: 0.7, elbow: [x, 0, -0.6] }); }
  /** A cloth under a hand. */
  lay(o, side, flatly) { const m = this.p.hands.now[side]; if (!m?.turn) return; o.position.copy(this.p.hands.where(side, [0.07, 0, 0.024])); const n = V(0, 1, 0).applyQuaternion(m.q), f = V(1, 0, 0).applyQuaternion(m.q); o.quaternion.setFromRotationMatrix(new THREE.Matrix4().makeBasis(f, n.clone().negate(), f.clone().cross(n.clone().negate()))); o.scale.setScalar(flatly < 1 ? 0.62 : 1); }
  start(name) { this.tidy(); this.from = { ...this.now }; this.act = ACTS[name]; this.does = name; this.t = 0; this.plan = null; this.wares = Object.fromEntries(Object.entries(this.act.wares ?? {}).map(([k, make]) => [k, make()])); for (const o of Object.values(this.wares)) { o.visible = false; this.group.add(o); } }
  tidy() { for (const o of Object.values(this.wares ?? {})) { o.removeFromParent(); o.own?.dispose(); o.traverse(q => q.geometry?.dispose()); } this.wares = {}; this.stream?.show(V(), V(), false); }
  /** Somebody orders. where(): where they are now, done(): it's in front of them. what: a drink's name, or 'pour:' and a strong one's. */
  serve(order) { this.orders.push(order); }
  along(x, z) { return clamp((x - this.at.x) * this.way.x + (z - this.at.z) * this.way.z, -this.long, this.long); }
  step(dt, eye, people) {
    const { c } = this; if (!c?.levels[c.shown ?? 1] && this.made) return; this.made = true; this.time += dt; const far = hypot(eye.x - this.group.position.x, eye.z - this.group.position.z); this.tie.fit(); this.orders = this.orders.filter(o => !o.off);
    // Whoever ordered comes first, and then whoever is close.
    let near = null, best = 3.1; for (const q of people?.values() ?? []) { const d = hypot(q.x - this.group.position.x, (q.z - this.group.position.z)); if (d < best) { best = d; near = q; } } const order = this.order ?? this.orders[0], pouring = this.does === 'pour', to = order ? order.where() : near; if (to && !pouring) this.to = this.along(to.x, to.z);
    c.lookAt(to && !(pouring && this.t < 3.4) ? (this.seen ??= V()).set(to.x, 1.5, to.z) : pouring ? (this.seen ??= V()).copy(this.group.localToWorld(V(0, this.high, 0.4))) : null); if (near && !this.met) c.feel('happy', 4); this.met = !!near;
    // Walking: only with empty hands.
    const gap = this.to - this.s, going = !pouring && abs(gap) > (this.walks ? 0.03 : 0.3); if (going && !this.walks) { this.walks = true; this.start('rest'); }
    if (this.walks) {
      const want = going ? this.angle + (gap > 0 ? PI / 2 : -PI / 2) : this.angle, off = turnTo(this.face, want); this.face += off * (1 - exp(-dt * 8)); const v = going ? min(1.15, abs(gap) * 3 + 0.15) * max(0, cos(off)) : 0; this.s += Math.sign(gap) * min(abs(gap), v * dt); if (!going && abs(off) < 0.05) { this.walks = false; this.face = this.angle; this.now = {}; this.start('rest'); }
      c.state.swagger = 0.5; stride(c, v, dt, { moving: v > 0.1 }); c.ground = false; c.change(v > 0.1 ? 'walk' : 'idle', { fade: 0.22 }); this.p.loose.L = this.p.loose.R = true; for (const s of ['L', 'R']) if (!this.p.hands.now[s]) c.reach(s, null, 0); this.stand();
    } else {
      this.stand(); c.ground = false; c.change('dealing', { fade: 0.25 }); if (order && !pouring && (this.does === 'rest' || this.t > 0.5)) this.begin(order);
      else if (!pouring && this.t > this.act.secs) this.start(IDLE[this.n++ % IDLE.length]); else if (pouring && this.t > this.act.secs) { this.order = null; this.start('rest'); }
      this.t += dt; this.group.updateMatrixWorld(true); this.plan ??= this.act.plan(this); const s = c.state, lean = this.does === 'pour' ? 0.12 + 0.4 * clamp((this.t - 3.3) / 0.6) * clamp((5 - this.t) / 0.7) : this.does === 'wipe' ? 0.22 : 0.06; s.lean = (s.lean ?? 0) + (lean - (s.lean ?? 0)) * (1 - exp(-dt * 7)); s.nod = (s.nod ?? 0) + ((this.does === 'polish' && sin(this.time * 0.8) < 0.3 ? 0.18 : 0) - (s.nod ?? 0)) * (1 - exp(-dt * 4)); s.gaze = s.turnTo = 0;
      for (const side of ['L', 'R']) { const keys = this.plan[side], from = this.from[side] ? [[0, () => this.from[side]]] : [], all = [...from, ...keys]; const i = max(0, all.findIndex(q => q[0] > this.t) - 2), some = this.t >= all.at(-1)[0] ? all.slice(-1) : all.slice(i, i + 4), poses = some.map(q => flat(q[1]())), when = some.map(q => q[0]); this.now[side] = full(poses[0].map((_, j) => along(when, poses.map(q => q[j]), this.t))); this.p.loose[side] = false; this.p.hands.put(side, this.now[side], dt, 60); }
    }
    if (pouring && this.t > 4.2 && !this.given) { this.given = true; this.order.done(); } const finish = easing(this.p, dt); this.group.updateMatrixWorld(true); c.update(dt, far); finish(); if (!this.walks) { this.act.place?.(this, this.t, this.wares); }
  }
  begin(order) { this.orders.splice(this.orders.indexOf(order), 1); this.order = order; this.given = false; const strong = order.what.startsWith('pour:'), what = strong ? order.what.slice(5) : order.what; this.start('pour'); const glass = cup(order.what), bottle = bottleOf(what), box = new THREE.Box3().setFromObject(glass); this.foot = -box.min.y; this.wares = { glass, bottle }; for (const o of [glass, bottle]) { o.visible = false; this.group.add(o); } this.stream.mesh.material = new THREE.MeshStandardMaterial({ color: colourOf(what), roughness: 0.08, transparent: true, opacity: 0.92 }); }
  dispose() { this.tidy(); this.tie?.dispose(); this.stream?.dispose(); this.c?.dispose(); for (const o of [this.order, ...this.orders]) o?.done(); this.orders = []; }
}
/** Puts one behind a room's bar. They come a moment after the room does. */
export function tend(room, kind, where) {
  const keeper = room.keeper = new Bartender(room, kind, where); let wait = 0.5; (room.ends ??= []).push(() => keeper.dispose());
  room.moving.push((t, level, dt = 0.03, people) => { if (!keeper.c) { if ((wait -= dt) < 0) keeper.make(); else return; } keeper.step(dt, room.eye ?? V(0, 1.6, 4), people); });
}
