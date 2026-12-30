// The four things somebody does with what they bought: rolls one up, takes a pill, pours and drinks, and goes from the bag to the spoon to the nose.
// Each is one take from start to end. It's play-acting by puppets: nothing here says how any of it is done for real.
// Both hands have a list of moments; between them everything about a hand moves smoothly: where it is, which way it faces and how far its fingers are bent.
import * as THREE from 'three';
import { addMove } from '../characters/character.js'; import { BONE, seam } from '../characters/rig.js'; import { Hands } from '../world/hands.js'; import { easing } from '../world/holding.js'; import { plain, glow, picture } from '../world/textures.js';
import { roundOf, pinchOf, looseOf, carry } from './holds.js'; import { blowBag, spoon, pillBottle, pill, syrupBottle, doubleCup, can, mixed, smoke, lighter, weedBag, papers, wraps, nugget } from './goods.js'; import { SODAS } from './brands.js';
const { PI, sin, cos, min, max, exp, abs } = Math, V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z), clamp = (x, a = 0, b = 1) => x < a ? a : x > b ? b : x, ease = x => { x = clamp(x); return x * x * (3 - 2 * x); };
/** How far along t is from a to b, gently. */
const over = (t, a, b) => ease((t - a) / (b - a)), bell = (t, a, b) => t <= a || t >= b ? 0 : sin((t - a) / (b - a) * PI);
addMove('street', (p, t, s) => { const k = s.street; if (!k) return; p.turn('head', -k.back + k.nod, k.turn, k.lean); p.turn('neck', -k.back * 0.4 + k.nod * 0.3, 0, 0); p.turn('chest', -k.back * 0.12 + k.nod * 0.1, 0, 0); p.turn('jaw', k.open * 0.42); });

// Smoke and streams ----------------------------------------------------------------------------------------------------------
const cloud = () => picture('street cloud', 128, 128, (g, w, h) => { for (let i = 0; i < 26; ++i) { const a = i * 2.4, r = Math.sqrt(i / 26) * 34, x = 64 + cos(a) * r, y = 64 + sin(a) * r, s = 13 + (i * 7) % 13, l = g.createRadialGradient(x, y, 0, x, y, s); l.addColorStop(0, 'rgba(255,255,255,.17)'); l.addColorStop(1, 'rgba(255,255,255,0)'); g.fillStyle = l; g.fillRect(0, 0, w, h); } });
/** Soft puffs that grow, rise and thin out. */
export class Puffs {
  constructor(parent, many = 44) { this.group = new THREE.Group(); parent.add(this.group); this.all = Array.from({ length: many }, () => { const s = new THREE.Sprite(new THREE.SpriteMaterial({ map: cloud(), transparent: true, depthWrite: false, opacity: 0, color: '#dfe5ea' })); s.visible = false; s.renderOrder = 6; this.group.add(s); return { s, left: 0 }; }); this.next = 0; }
  puff(at, go, { size = 0.03, grow = 0.16, secs = 1.6, much = 0.5 } = {}) { const o = this.all[this.next = (this.next + 1) % this.all.length]; Object.assign(o, { left: secs, secs, grow, size, much, go: go.clone() }); o.s.position.copy(at); o.s.material.rotation = Math.random() * 6; o.s.visible = true; }
  update(dt) { for (const o of this.all) { if (o.left <= 0) continue; o.left -= dt; const k = 1 - max(0, o.left) / o.secs; o.go.multiplyScalar(exp(-dt * 1.4)); o.go.y += dt * 0.07; o.s.position.addScaledVector(o.go, dt); o.s.scale.setScalar(o.size + o.grow * Math.sqrt(k)); o.s.material.rotation += dt * 0.3; o.s.material.opacity = o.much * min(1, k * 8) * (1 - k) ** 1.3; o.s.visible = o.left > 0; } }
  dispose() { this.group.removeFromParent(); for (const o of this.all) o.s.material.dispose(); }
}
/** What runs out of a bottle: from one point to another, bending down as it falls. */
class Stream { constructor(parent, colour) { this.mesh = new THREE.Mesh(new THREE.CylinderGeometry(0.0042, 0.0026, 1, 10, 6, true), plain(colour, 0.08, 0, { transparent: true, opacity: 0.92 })); parent.add(this.mesh); this.mesh.visible = false; }
  show(from, to, on) { this.mesh.visible = !!on; if (!on) return; const d = to.clone().sub(from), l = d.length(); this.mesh.scale.set(1, l, 1); this.mesh.position.copy(from).addScaledVector(d, 0.5); this.mesh.quaternion.setFromUnitVectors(V(0, -1, 0), d.normalize()); }
  dispose() { this.mesh.removeFromParent(); this.mesh.geometry.dispose(); } }

// Hands through time ------------------------------------------------------------------------------------------------------------
/** A curve through values at moments that never swings past them. */
function along(times, values, t) {
  const n = times.length; if (t <= times[0]) return values[0]; if (t >= times[n - 1]) return values[n - 1]; let i = 0; while (t > times[i + 1]) ++i; const slope = j => (values[j + 1] - values[j]) / (times[j + 1] - times[j]), lean = j => { if (j <= 0 || j >= n - 1) return 0; const a = slope(j - 1), b = slope(j); return a * b <= 0 ? 0 : 2 * a * b / (a + b); };
  const h = times[i + 1] - times[i], u = (t - times[i]) / h, a = values[i], b = values[i + 1], da = lean(i) * h, db = lean(i + 1) * h, u2 = u * u, u3 = u2 * u; return a * (2 * u3 - 3 * u2 + 1) + da * (u3 - 2 * u2 + u) + b * (3 * u2 - 2 * u3) + db * (u3 - u2);
}
const flat = o => [...o.at.toArray(), ...o.fingers.toArray(), ...o.palm.toArray(), ...o.part, ...o.index, ...o.grip, ...o.thumb, ...(o.elbow ?? V(0, 0, 0)).toArray()];
const full = a => ({ at: V(a[0], a[1], a[2]), fingers: V(a[3], a[4], a[5]), palm: V(a[6], a[7], a[8]), part: a.slice(9, 12), index: a.slice(12, 14), grip: a.slice(14, 16), thumb: a.slice(16, 20), elbow: V(a[20], a[21], a[22]) });
/** The middle of the lips and the tip of the nose on this very face, from its head. */
function faceOf(c) {
  const g = c.levels[c.shown ?? 1]?.geometry; if (c.faced?.of === g) return c.faced; const p = g.attributes.position, r = g.attributes.rest, j = c.joints[BONE.head], lips = [], nose = V(0, 1.58, -9); if (r) for (let i = 0; i < p.count; ++i) { const x = r.getX(i), y = r.getY(i), z = r.getZ(i); if (abs(x) > 0.014 || z < 0.09) continue; if (abs(y - seam(x)) < 0.007) lips.push([p.getX(i), p.getY(i), p.getZ(i)]); if (y > 1.555 && y < 1.61 && p.getZ(i) > nose.z) nose.set(p.getX(i), p.getY(i), p.getZ(i)); }
  const far = lips.length ? max(...lips.map(v => v[2])) : j[2] + 0.11, near = lips.filter(v => v[2] > far - 0.006), mouth = lips.length ? V(0, near.reduce((s, v) => s + v[1], 0) / near.length, far) : V(0, j[1] - 0.06, far); if (nose.z < -1) nose.set(0, mouth.y + 0.05, mouth.z + 0.02); nose.x = 0; const at = v => v.sub(V(...j)); return c.faced = { of: g, mouth: at(mouth), nose: at(nose) };
}

/** avatar: { character, group }. options: { left: how many are left in what they use, soda, wrap, keep, from }. `done` turns true when it's over; `kept` says what stays in their hand.
 *  With `keep`, that goes on by itself afterwards, standing or walking: a puff or a sip now and then, until it's thrown away with dispose(). `from`: seconds that have already gone by. */
class Habit {
  constructor(avatar, options = {}) { this.avatar = avatar; this.options = options; const c = avatar.character; this.c = c; this.p = { c, group: avatar.group, hands: new Hands(avatar), loose: {} }; this.t = 0; this.things = []; this.k = c.state.street = { back: 0, nod: 0, turn: 0, lean: 0, open: 0 }; c.play('street', { over: true, fade: 0.2 }); this.puffs = new Puffs(avatar.group); this.make(); this.round_ = 11; if (options.from > 0.4) { this.t = this.kept && options.keep && options.from > this.secs ? this.secs + (options.from - this.secs) % this.round_ : Math.min(options.from, this.secs); this.late = true; } }
  own(thing) { this.avatar.group.add(thing); this.things.push(thing); thing.visible = false; return thing; }
  /** Points to work from: mouth, nose, chest and a pocket on each side, in the person's own space. */
  spots() { const { c, p: { group } } = this, k = c.scale, f = faceOf(c), at = (bone, v) => group.worldToLocal(c.bone(bone).localToWorld(v.clone())), hips = at('hips', V()); return this.a = { k, mouth: at('head', f.mouth), nose: at('head', f.nose), up: k, still: this.still ??= { mouth: at('head', f.mouth), nose: at('head', f.nose) }, pocketL: hips.clone().add(V(0.215 * k, -0.02 * k, 0.09 * k)), pocketR: hips.clone().add(V(-0.215 * k, -0.02 * k, 0.09 * k)) }; }
  pocket(side) { const x = side === 'L' ? 1 : -1; return looseOf(this.p, side, { at: this.a[`pocket${side}`], fingers: [x * 0.05, -0.9, 0.35], palm: [-x, 0, 0.1], bend: 0.75, elbow: [x * 0.7, 0.1, -0.7] }); }
  round(side, name, how) { return roundOf(this.p, side, name, how); } pinch(side, how) { return pinchOf(this.p, side, how); } open(side, how) { return looseOf(this.p, side, how); }
  /** t: seconds in. Call before the character is moved. */
  update(dt) {
    const { c, p } = this; if (!c.levels[c.shown ?? 1] || this.done) return; this.t += dt; if (this.options.keep && this.kept) { this.held = this.t > this.secs; if (this.t > this.secs + this.round_) this.t -= this.round_; } this.avatar.group.updateMatrixWorld(true); this.spots(); const plan = this.plan ??= this.moments(), t = this.t;
    for (const side of ['L', 'R']) { const keys = plan[side], times = keys.map(q => q[0]), i = Math.max(0, times.findIndex(x => x > t) - 2), some = keys.slice(i, i + 4), poses = some.map(q => flat(q[1](this.a))), when = some.map(q => q[0]); const now = full(poses[0].map((_, j) => along(when, poses.map(q => q[j]), t))); p.loose[side] = t > keys.at(-1)[0] - 0.12 || t < keys[0][0]; if (!p.loose[side] || p.hands.now[side]) p.hands.put(side, now, dt, 60); }
    this.act?.(t, dt); { const at = this.eyes?.(t); if (at) c.lookAt((this.seen ??= V()).copy(this.world(at))); } if (t > this.secs && !this.held) this.end(); this.finish = easing(p, dt);
  }
  /** Call after the character has moved. */
  after(dt = 0.016) { if (!this.finish) return; this.finish(); this.finish = null; this.place(this.t, dt); this.puffs.update(dt); }
  world(v) { return this.avatar.group.localToWorld(v.clone()); }
  end() { this.done = true; }
  dispose() { const { c } = this; c.stop('street', 0.25); c.lookAt(null); for (const s of ['L', 'R']) c.reach(s, null, 0); for (const o of this.things) o.drop ? o.drop() : o.removeFromParent(); this.puffs.dispose(); this.stream?.dispose(); this.stream2?.dispose(); }
}

/** Bag to spoon to nose, in one go. */
export class Sniff extends Habit {
  make() { this.secs = 5.7; this.bag = this.own(blowBag(this.options.left ?? 10)); this.spoon = this.own(spoon().full(0)); }
  moments() {
    const bag = (a, x = 0, y = 0, z = 0) => a.still.mouth.clone().add(V(0.035 + x, -0.2 * a.k + y, 0.17 * a.k + z)), hold = (x, y, z) => a => this.pinch('L', { at: bag(a, x, y, z).add(V(0.036, -0.018, 0)), fingers: [-0.8, 0.22, 0.5], palm: [-0.42, -0.1, -0.88], elbow: [0.8, -0.75, -0.15] });
    const dip = (y, x = 0, z = 0) => a => this.pinch('R', { at: bag(a, x, y + 0.072, z), fingers: [0.62, -0.12, 0.72], palm: [0.72, 0.1, -0.6], elbow: [-0.85, -0.45, -0.2] }), nose = (dx = 0, dy = 0, dz = 0) => a => this.pinch('R', { at: a.nose.clone().add(V(-0.07 + dx, -0.02 * a.k + dy, 0.006 + dz)), fingers: [0.22, 0.86, -0.36], palm: [0.12, -0.42, -0.9], elbow: [-0.9, -0.7, 0.1] });
    return { L: [[0, () => this.pocket('L')], [0.65, hold(0, 0, 0)], [1.7, hold(0, 0.004, 0)], [2.5, hold(0.03, -0.03, 0.01)], [4.0, hold(0.03, -0.035, 0.01)], [5.1, () => this.pocket('L')], [5.6, () => this.pocket('L')]],
      R: [[0, () => this.pocket('R')], [0.75, dip(0.115)], [1.15, dip(0.018, 0.004)], [1.4, dip(0.012, -0.012)], [1.75, dip(0.12, -0.02, -0.01)], [2.35, nose(-0.004, -0.004, 0.012)], [2.55, nose()], [3.05, nose(0, 0.004, -0.001)], [3.35, nose(-0.03, 0, 0.05)], [4.5, () => this.pocket('R')], [5.6, () => this.pocket('R')]] };
  }
  /** What they look at while their hands are busy. */
  eyes(t) { return t < 2.1 ? this.bag.position : t < 3.1 ? this.spoon.position : null; }
  act(t) { const k = this.k; k.nod = 0.16 * over(t, 0.5, 1) * (1 - over(t, 1.7, 2.3)); k.back = 0.05 * over(t, 2.3, 2.6) + 0.1 * bell(t, 2.55, 3.1) + 0.42 * over(t, 3.05, 3.4) * (1 - over(t, 4.1, 4.8)); k.lean = 0.06 * bell(t, 2.4, 3.2) + 0.05 * sin(t * 22) * bell(t, 3.3, 3.9); if (t > 0.5 && t < 0.6) this.c.feel('focus', 2.4); if (t > 3.1 && t < 3.2) this.c.feel('wow', 2.6); }
  place(t) { const { p, bag, spoon: s } = this; bag.visible = t > 0.25 && t < 4.85; s.visible = t > 0.25 && t < 4.3; bag.left(t < 1.3 ? this.options.left ?? 10 : (this.options.left ?? 10) - 1); carry(p, 'L', bag, 'dart', { up: [0.12, 1, 0], front: [0, 0, -1], shift: [-0.042, 0.018, 0] });
    carry(p, 'R', s, 'dart', { up: [0, -1, 0], front: [1, 0, 0] }); if (t > 1.6) { const q = V(0, 1, 0).applyQuaternion(s.quaternion), up = V(0, 1, 0).addScaledVector(q, -q.y).normalize(), k = over(t, 1.6, 2.1), was = V(0, 0, 1).applyQuaternion(s.quaternion); up.lerp(was, 1 - k).addScaledVector(q, -up.dot(q)).normalize(); s.quaternion.setFromRotationMatrix(new THREE.Matrix4().makeBasis(q.clone().cross(up), q, up)); }
    s.full(t < 1.25 ? 0 : t < 1.4 ? over(t, 1.25, 1.4) : 1 - over(t, 2.6, 3.0)); if (t > 2.62 && t < 2.95 && Math.random() < 0.4) this.puffs.puff(s.localToWorld ? s.position.clone().addScaledVector(V(0, 1, 0).applyQuaternion(s.quaternion), 0.072) : s.position, V(0, 0.05, -0.02), { size: 0.006, grow: 0.02, secs: 0.4, much: 0.7 }); }
}

/** Flips a bottle open, tips one into the palm, and down it goes. */
export class Pill extends Habit {
  make() { this.secs = 5.2; this.bottle = this.own(pillBottle(this.options.left ?? 10)); this.one = this.own(pill(1.05)); }
  moments() {
    const at = (a, x, y, z) => a.still.mouth.clone().add(V(x, y * a.k, z * a.k)), bottle = (x, y, z, tip) => a => { const q = tip * 1.95; return this.round('L', 'vial', { at: at(a, x, y, z), up: [-sin(q), cos(q), 0.12], out: [-cos(q) * 0.8, -sin(q) * 0.8, 0.55], elbow: [0.9, -0.55 + tip * 0.4, -0.2] }); };
    const palm = (x, y, z) => a => this.open('R', { at: at(a, x, y, z), fingers: [0.72, 0.1, 0.62], palm: [-0.06, 1, -0.12], spot: [0.075, 0, 0.024], bend: 0.42, thumb: [0.6, 0.75, 0.25, 0.1], elbow: [-0.8, -0.75, -0.1] }), toss = (dy, dz) => a => this.open('R', { at: a.mouth.clone().add(V(-0.012, -0.014 + dy, 0.03 + dz)), fingers: [0.55, 0.72, -0.25], palm: [0.15, 0.2, -1], spot: [0.105, 0, 0.03], bend: 0.5, thumb: [0.7, 0.65, 0.2, 0.15], elbow: [-0.95, -0.35, 0.05] });
    return { L: [[0, () => this.pocket('L')], [0.7, bottle(0.07, -0.19, 0.2, 0)], [1.2, bottle(0.07, -0.185, 0.2, 0)], [1.65, bottle(0.065, -0.135, 0.2, 1)], [2.1, bottle(0.06, -0.135, 0.2, 1.02)], [2.6, bottle(0.1, -0.22, 0.19, 0)], [3.7, bottle(0.1, -0.23, 0.19, 0)], [4.7, () => this.pocket('L')], [5.1, () => this.pocket('L')]],
      R: [[0, () => this.pocket('R')], [0.8, palm(-0.05, -0.27, 0.2)], [2.2, palm(-0.05, -0.27, 0.2)], [2.85, toss(-0.03, 0.03)], [3.05, toss(0, 0)], [3.3, toss(-0.01, 0.02)], [4.3, () => this.pocket('R')], [5.1, () => this.pocket('R')]] };
  }
  eyes(t) { return t > 0.2 && t < 2.6 ? this.bottle.position : null; }
  act(t) { const k = this.k; k.nod = 0.2 * over(t, 0.6, 1.1) * (1 - over(t, 2.3, 2.8)); k.open = over(t, 2.65, 2.95) * (1 - over(t, 3.08, 3.25)); k.back = 0.4 * over(t, 2.95, 3.25) * (1 - over(t, 3.75, 4.3)) ; if (t > 3.5 && t < 3.6) this.c.feel('happy', 2); }
  place(t) { const { p, bottle: b, one, options: { left = 10 } } = this; b.visible = t > 0.25 && t < 4.45; b.left(t < 1.75 ? left : left - 1); carry(p, 'L', b, 'vial', { up: [0, 1, 0], front: [0.6, 0, 0.76] }); const o = over(t, 1.0, 1.2) * (1 - over(t, 2.75, 2.95)); b.cap.rotation.z = o * 1.9 * 1; b.cap.position.set(0.0335 * (1 - cos(o * 1.9)), 0.038 + 0.0335 * sin(o * 1.9), 0);
    // It falls into the palm, and lies there on the way up.
    const land = p.hands.where('R', [0.08, 0, 0.033]), lip = b.position.clone().addScaledVector(V(0, 1, 0).applyQuaternion(b.quaternion), 0.05), fall = clamp((t - 1.78) / 0.24); one.visible = t > 1.78 && t < 3.1; if (fall < 1) { one.position.lerpVectors(lip, land, fall); one.position.y = lip.y + (land.y - lip.y) * fall * fall; one.rotation.set(t * 14, 0, t * 9); } else { one.position.copy(land); one.quaternion.setFromUnitVectors(V(0, 1, 0), V(0, 1, 0).applyQuaternion(p.hands.now.R?.q ?? new THREE.Quaternion())); } if (t > 2.98) { const m = this.a.mouth; one.position.lerp(m.clone().add(V(0, 0, -0.012)), over(t, 2.98, 3.08)); } }
}

/** Ice in a double cup, a pour of syrup, a pour of soda, a swirl and a sip. */
export class Pour extends Habit {
  make() { this.secs = 9.6; const { left = 10, soda = 'soul' } = this.options; this.cup = this.own(doubleCup()); this.syrup = this.own(syrupBottle(left)); this.syrup.cap.visible = false; this.can = this.own(can(soda)); this.stream = new Stream(this.avatar.group, '#6d24d6'); this.stream2 = new Stream(this.avatar.group, SODAS[soda].drink); this.level = 0; this.kept = 'cup'; }
  moments() {
    const base = (a, x = 0, y = 0, z = 0) => a.still.mouth.clone().add(V(0.055 + x, -0.26 * a.k + y, 0.2 * a.k + z)), cup = (x, y, z, lean = 0, l2 = 0) => a => this.round('L', 'cup', { at: base(a, x, y, z), up: [lean, 1, l2], out: [-0.75, 0, 0.66], elbow: [0.85, -0.75, -0.15] });
    const pour = (name, long, tip, x = 0, y = 0) => a => { const q = tip * 1.9, up = V(sin(q), cos(q), 0.1).normalize(), mouth = base(a, -0.018, 0.115 + (1 - tip) * 0.03, 0); return this.round('R', name, { at: mouth.addScaledVector(up, -long).add(V(x, y, 0)), up, out: [cos(q) * 0.85, -sin(q) * 0.85, 0.5], elbow: [-0.8, -0.6, 0] }); };
    const sip = (tip, dy, dz) => a => { const m = a.mouth, up = V(0, cos(tip), -sin(tip)), out = V(-0.7, 0.7 * sin(tip) * 0.4, 0.72); return this.round('L', 'cup', { at: m.clone().addScaledVector(up, -0.066).add(V(0, dy, 0.05 * cos(tip) + dz)), up, out, elbow: [0.55, -1, 0.1] }); };
    const low = this.options.keep ? cup(0.07, -0.1, 0.0) : cup(0.01, 0, 0); return { L: [[0, () => this.pocket('L')], [0.7, cup(0, 0, 0)], [5.2, cup(0, 0, 0)], [5.5, cup(-0.02, 0.01, 0.01, 0.16, 0.1)], [5.75, cup(0.015, 0.01, 0.0, -0.14, -0.1)], [6.0, cup(-0.015, 0.012, 0.01, 0.14, 0.12)], [6.25, cup(0, 0.015, 0, 0, 0)], [6.85, sip(0.3, -0.01, 0.01)], [7.15, sip(0.72, 0, 0)], [8.0, sip(0.95, 0.004, 0)], [8.35, sip(0.35, -0.02, 0.02)], [9.1, cup(0.01, 0.0, 0)], [9.7, low], ...(this.options.keep ? [[13.6, low], [14.4, sip(0.3, -0.01, 0.01)], [14.7, sip(0.8, 0, 0)], [15.5, sip(0.95, 0.004, 0)], [15.9, sip(0.35, -0.02, 0.02)], [16.8, low], [21, low]] : [])],
      R: [[0, () => this.pocket('R')], [0.95, pour('vial', 0.082, 0.35, -0.05, 0.02)], [1.35, pour('vial', 0.082, 0.96)], [2.3, pour('vial', 0.082, 1.02)], [2.65, pour('vial', 0.082, 0.3, -0.05, 0.02)], [3.25, () => this.pocket('R')], [3.4, () => this.pocket('R')], [3.95, pour('can', 0.064, 0.35, -0.05, 0.02)], [4.25, pour('can', 0.064, 0.92)], [5.0, pour('can', 0.064, 1.06)], [5.3, pour('can', 0.064, 0.3, -0.05, 0.02)], [6.1, () => this.pocket('R')], [6.6, () => this.pocket('R')]] };
  }
  eyes(t) { return t > 0.2 && t < 6.4 ? this.cup.position : null; }
  act(t) { const k = this.k; k.nod = 0.22 * over(t, 0.6, 1.1) * (1 - over(t, 6.1, 6.7)); k.open = 0.35 * over(t, 6.6, 6.95) * (1 - over(t, 8.1, 8.35)); k.back = 0.34 * over(t, 6.95, 7.6) * (1 - over(t, 8.1, 8.6)); if (t > 13) { k.open = 0.35 * over(t, 14.2, 14.5) * (1 - over(t, 15.6, 15.9)); k.back = 0.34 * over(t, 14.5, 15) * (1 - over(t, 15.6, 16.1)); } if (t > 1 && t < 1.1) this.c.feel('focus', 4.8); if (t > 8.4 && t < 8.5) this.c.feel('vibing', 4); }
  place(t) {
    const { p, cup, syrup, can: c, options: { left = 10, soda = 'soul' } } = this; cup.visible = t > 0.25; carry(p, 'L', cup, 'cup', { up: [0, 1, 0], front: [0.47, 0, 0.88] }); syrup.visible = t > 0.25 && t < 3.3; c.visible = t > 3.35 && t < 6.2; carry(p, 'R', syrup, 'vial', { up: [0, 1, 0], front: [0.73, 0, 0.66] }); carry(p, 'R', c, 'can', { up: [0, 1, 0], front: [0.73, 0, 0.66] });
    const one = over(t, 1.4, 2.35), two = over(t, 4.3, 5.05), gone = over(t, 7.2, 8.1); syrup.left(left - one); this.level = 0.2 * one + 0.56 * two - 0.18 * gone; cup.drink('#' + new THREE.Color('#5b1fae').lerp(new THREE.Color(mixed(soda, 0.55)), two).getHexString(), this.level);
    const end = (o, long, r) => { const up = V(0, 1, 0).applyQuaternion(o.quaternion), side = V(0, -1, 0).addScaledVector(up, up.y).normalize(); return o.position.clone().addScaledVector(up, long).addScaledVector(side, r); }, pool = cup.position.clone().add(V(0, -0.055 + 0.105 * this.level, 0)); for (const [s, o, long, r, on] of [[this.stream, syrup, 0.083, 0.009, t > 1.4 && t < 2.42], [this.stream2, c, 0.064, 0.024, t > 4.28 && t < 5.12]]) { const from = end(o, long, r); s.show(from, V(from.x + (pool.x - from.x) * 0.35, pool.y, pool.z + (from.z - pool.z) * 0.4), on); }
  }
}

/** Greens onto a paper, a roll, a lick, a light, and a big cloud. `wrap`: a leaf wrap in place of a paper. */
export class RollUp extends Habit {
  make() { this.secs = 11.2; const kind = this.options.wrap ? 'wraps' : 'papers'; this.one = this.own(smoke(kind).roll(0).fillTo(0)); this.bud = this.own(nugget(0.0135, 4)); this.flame = this.own(lighter()); this.kept = 'smoke'; this.long = 0.112; }
  moments() {
    const at = (a, x, y, z) => a.still.mouth.clone().add(V(x, y * a.k, z * a.k)), end = (side, x, y, z, wob = 0) => a => { const s = side === 'L' ? 1 : -1; return this.pinch(side, { name: 'roll', at: at(a, s * x, y + wob, z), fingers: [-s * 0.9, 0.18, 0.38], palm: [-s * 0.18, -0.52 + wob * 14, -0.84], elbow: [s * 0.95, -0.6, -0.1] }); };
    const lick = (side, x, dx) => a => { const s = side === 'L' ? 1 : -1; return this.pinch(side, { name: 'roll', at: a.mouth.clone().add(V(s * x + dx, -0.004, 0.012)), fingers: [-s * 0.9, 0.3, 0.2], palm: [-s * 0.2, -0.4, -0.9], elbow: [s * 0.95, -0.45, 0] }); };
    const crumble = (x, dy) => a => this.pinch('R', { at: at(a, x, -0.2 + dy, 0.2), fingers: [0.35, -0.62, 0.62], palm: [0.72, 0.1, -0.6], elbow: [-0.9, -0.3, -0.2] });
    // Between the lips it points away from the face and a little down.
    const D = [-0.2, -0.16, 0.95], smokeAt = (far = 0, dy = 0, dx = 0) => a => { const d = V(...D).normalize(); return this.pinch('R', { at: a.mouth.clone().addScaledVector(d, 0.036 + far).add(V(dx, dy, 0)), fingers: [0.62, 0.74, 0.22], palm: [0.72, -0.62, 0.06], elbow: [-0.9, -0.6, 0.1] }); };
    const rest = smokeAt(0.13, -0.2, -0.1), fire = (dx, dy, dz) => a => { const d = V(...D).normalize(), tip = a.mouth.clone().addScaledVector(d, 0.112); return this.round('L', 'thin', { at: tip.add(V(0.006 + dx, -0.064 + dy, 0.004 + dz)), up: [-0.1, 1, 0], out: [-0.85, 0, 0.5], elbow: [0.9, -0.6, 0.1] }); };
    const roll = side => Array.from({ length: 7 }, (_, i) => [2.75 + i * 0.27, end(side, 0.036, -0.235, 0.2, (i % 2 ? 1 : -1) * 0.007 * (side === 'L' ? 1 : -1) * (i && i < 6 ? 1 : 0))]);
    return { L: [[0, () => this.pocket('L')], [0.7, end('L', 0.046, -0.235, 0.2)], [2.4, end('L', 0.046, -0.235, 0.2)], ...roll('L'), [4.75, lick('L', 0.045, 0.045)], [5.55, lick('L', 0.045, -0.045)], [6.0, end('L', 0.03, -0.17, 0.2)], [6.3, end('L', 0.03, -0.18, 0.2)], [6.75, () => this.pocket('L')], [6.9, () => this.pocket('L')], [7.5, fire(0.02, -0.03, 0.01)], [7.7, fire(0, 0, 0)], [8.35, fire(0, 0, 0)], [9.0, () => this.pocket('L')], [9.6, () => this.pocket('L')]],
      R: [[0, () => this.pocket('R')], [0.8, crumble(-0.04, 0.04)], [1.2, crumble(-0.035, 0)], [1.6, crumble(0, 0.004)], [2.05, crumble(0.032, 0)], [2.35, crumble(-0.03, 0.05)], ...roll('R'), [4.75, lick('R', 0.045, 0.045)], [5.55, lick('R', 0.045, -0.045)], [6.0, end('R', 0.03, -0.17, 0.2)], [6.3, end('R', 0.03, -0.18, 0.2)], [7.0, smokeAt(0.02)], [7.2, smokeAt()], [8.75, smokeAt()], [9.2, smokeAt(0.12, -0.05, -0.08)], [10.2, smokeAt(0.13, -0.16, -0.1)], [11.3, rest], ...(this.options.keep ? [[14.6, rest], [15.3, smokeAt(0.02)], [15.5, smokeAt()], [16.6, smokeAt()], [17.1, smokeAt(0.12, -0.05, -0.08)], [18.1, rest], [23, rest]] : [])] };
  }
  eyes(t) { return t > 0.2 && t < 6.6 || t > 7 && t < 8.6 ? this.one.position : null; }
  act(t) { const k = this.k; k.nod = 0.24 * over(t, 0.5, 1) * (1 - over(t, 4.3, 4.7)) + 0.12 * bell(t, 5.8, 6.9); k.turn = 0.2 * (over(t, 4.75, 5.15) * -1 + 0) * 0 ; k.open = 0.3 * bell(t, 4.55, 5.75) + 0.12 * bell(t, 7, 8.8) + 0.45 * bell(t, 9.15, 10.4); k.back = 0.3 * over(t, 9.0, 9.5) * (1 - over(t, 10.3, 11)); if (t > 14) { k.open = 0.12 * bell(t, 15.2, 16.7) + 0.45 * bell(t, 17, 18.2); k.back = 0.22 * over(t, 16.9, 17.3) * (1 - over(t, 18.1, 18.8)); } if (t > 0.6 && t < 0.7) this.c.feel('focus', 5.6); if (t > 9 && t < 9.1) this.c.feel('vibing', 5); }
  place(t, dt) {
    const { p, one, bud, flame, a } = this, X = V(1, 0, 0); one.visible = t > 0.35; bud.visible = t > 0.3 && t < 2.3; flame.visible = t > 6.85 && t < 9.2; one.fillTo(over(t, 0.9, 2.2)); one.roll(over(t, 2.8, 4.45) * 0.93 + 0.07 * over(t, 5.4, 5.7)); bud.position.copy(p.hands.point('R', 'index')).add(V(0, -0.008, 0)); bud.scale.setScalar(1 - 0.75 * over(t, 0.9, 2.2)); bud.rotation.set(t * 5, t * 3, 0);
    if (t > 0.9 && t < 2.2 && Math.random() < dt * 30) (this.bits ??= []).push({ m: (() => { const q = new THREE.Mesh(new THREE.IcosahedronGeometry(0.0016 + Math.random() * 0.0014, 0), plain(Math.random() < 0.8 ? '#6fae35' : '#e07b25', 0.9)); this.avatar.group.add(q); this.things.push(q); return q; })(), v: 0, y: 0 }) && this.bits.at(-1).m.position.copy(bud.position).add(V((Math.random() - 0.5) * 0.012, -0.01, (Math.random() - 0.5) * 0.01)); for (const b of this.bits ?? []) { b.v += dt * 5; b.m.position.y -= b.v * dt; b.m.visible = b.m.position.y > one.position.y + 0.004 && b.m.visible; }
    // Two hands on it first, then only the right.
    const spot = side => p.hands.where(side, pinchOf(p, side, { at: V(), fingers: V(1, 0, 0), palm: V(0, 0, -1), name: 'roll' }).part), had = p.hands.now, R = had.R?.turn ? spot('R') : one.position.clone(), L = had.L?.turn ? spot('L') : R.clone().add(V(0.07, 0, 0)), one2 = over(t, 6.2, 6.6), mid = L.clone().lerp(R, 0.5), across = L.clone().sub(R).normalize(), q = new THREE.Quaternion().setFromUnitVectors(X, across), tilt = new THREE.Quaternion().setFromAxisAngle(X, 0.5 * (1 - over(t, 4.4, 4.7))), two = q.multiply(tilt); if (t < 2.55) { const k = over(t, 2.3, 2.55); mid.lerp(L.clone().add(V(-0.046, 0, 0)), 1 - k); two.slerp(new THREE.Quaternion().setFromAxisAngle(X, 0.5), 1 - k); }
    if (one2 < 1) { one.position.copy(mid); one.quaternion.copy(two); } if (one2 > 0) { const was = one.position.clone(), turn = one.quaternion.clone(); carry(p, 'R', one, 'dart', { up: [1, 0, 0], front: [0, 0, 1] }); if (t > 6.9 && t < 8.85 || t > 15.2 && t < 16.75) { const d = V(-0.2, -0.16, 0.95).normalize(), end = a.mouth.clone().addScaledVector(d, 0.05), k = t > 15 ? over(t, 15.25, 15.5) * (1 - over(t, 16.6, 16.75)) : over(t, 6.95, 7.2) * (1 - over(t, 8.75, 8.85)); one.position.lerp(end, k); one.quaternion.slerp(new THREE.Quaternion().setFromUnitVectors(X, d.clone().negate()), k); } else one.position.addScaledVector(X.clone().applyQuaternion(one.quaternion), -0.02); one.position.lerp(was, 1 - one2); one.quaternion.slerp(turn, 1 - one2); }
    carry(p, 'L', flame, 'thin', { up: [0, 1, 0], front: [0, 0, 1] }); flame.burn(t > 7.55 && t < 8.35); flame.flame.scale.set(1, 0.9 + 0.18 * sin(t * 31) + 0.1 * sin(t * 47), 1); const lit = t > 7.95; if (lit !== !!one.lit) one.light(lit); const tip = one.position.clone().addScaledVector(V(-1, 0, 0).applyQuaternion(one.quaternion), 0.058), pull = bell(t, 7.9, 8.8) + bell(t, 15.5, 16.6); one.ember.scale.setScalar(1 + 0.35 * pull);
    this.wisp = (this.wisp ?? 0) - dt; if (lit && this.wisp < 0) { this.wisp = 0.16; this.puffs.puff(tip, V((Math.random() - 0.5) * 0.02, 0.09, 0), { size: 0.008, grow: 0.04, secs: 1.5, much: 0.35 }); } if (t > 9.25 && t < 10.3 || t > 17.05 && t < 17.9) { this.wisp2 = (this.wisp2 ?? 0) - dt; if (this.wisp2 < 0) { this.wisp2 = 0.05; const h = this.c.bone('head').getWorldQuaternion(new THREE.Quaternion()).premultiply(this.avatar.group.getWorldQuaternion(new THREE.Quaternion()).invert()); this.puffs.puff(a.mouth.clone().add(V(0, 0, 0.01)), V((Math.random() - 0.5) * 0.09, 0.02 + Math.random() * 0.05, 0.62).applyQuaternion(h), { size: 0.05, grow: 0.42, secs: 2.6, much: 0.9 }); } }
  }
}
export const HABITS = { weed: RollUp, percs: Pill, lean: Pour, blow: Sniff };
export { along, flat, full, Stream };
