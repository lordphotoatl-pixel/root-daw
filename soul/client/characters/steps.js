// Feet that stay where they're put. A pose says how legs swing; this makes sure a foot on the floor doesn't slide along it,
// that somebody turning on the spot takes steps to do it, and that somebody who stops brings their feet together.
// It runs after a pose and before hands reach for things. Whoever moves a character says so with `character.ground`:
//   true    standing or walking on the floor     false   in the air, sitting, or moved by something else
import * as THREE from 'three';
import { BONE } from './rig.js';
import { pace, stridesAt } from './moves.js';
const { min, max, abs, sin, cos, hypot, sqrt, atan2, PI } = Math, V = () => new THREE.Vector3(), Q = () => new THREE.Quaternion(), soft = t => { const c = min(1, max(0, t)); return c * c * (3 - 2 * c); };
const round = a => atan2(sin(a), cos(a)), UP = new THREE.Vector3(0, 1, 0);
const body = Q(), hipAt = V(), hipQ = Q(), thighQ = Q(), shinQ = Q(), footQ = Q(), hip = V(), knee = V(), ankle = V(), ends = [V(), V()], to = V(), was = V(), pole = V(), bend = V(), one = V(), two = V(), turn = Q(), spin = Q(), base = V();
const SIDES = ['L', 'R'], HEEL = -0.045;

/** Makes legs go as fast as the ground does. speed in metres a second; `running` keeps its own mind until it's clear. Returns 'walk' or 'run'. */
export function stride(c, speed, dt, { turning = 0, moving = true } = {}) {
  const st = c.state, running = moving && speed > (st.ran ? 2.5 : 2.9), kind = running ? 'run' : 'walk', size = max(0.7, c.scale * (c.joints[BONE.thighL]?.[1] ?? 0.9) / 0.9), quick = 1 - Math.exp(-dt * 7), gain = (speed - (st.paced ?? 0)) / max(0.001, dt); st.ran = running; st.paced = speed;
  st.big = (st.big ?? 1) + (stridesAt(kind, speed / size) - (st.big ?? 1)) * quick; st.lean = (st.lean ?? 0) + (max(-1, min(1, -turning * speed * 0.09)) - (st.lean ?? 0)) * quick; st.push = (st.push ?? 0) + (max(-1, min(1, gain * 0.12)) - (st.push ?? 0)) * quick;
  // Whoever sets off lifts a foot at once, and not the same one every time.
  if (moving && !st.going) st.phase = PI * 2 * (0.6 + ((st.starts = (st.starts ?? 0) + 1) % 2) * 0.5); st.going = moving;
  if (moving) st.phase += max(0.35, speed) * dt * pace(kind, st.big) / size;
  return kind;
}

export class Feet {
  constructor(c) { this.c = c; this.sides = SIDES.map(side => ({ side, thigh: c.bone('thigh' + side), shin: c.bone('shin' + side), foot: c.bone('foot' + side), toes: c.bone('toes' + side), x: 0, z: 0, y: 0, yaw: 0, down: false, end: 0, step: null })); this.drop = 0; this.fresh = true; this.at = V(); this.speed = 0; }
  /** Forgets where feet were: after a jump, a chair, or being put somewhere else. */
  lift() { this.fresh = true; }
  /** still: nobody is going anywhere, so a foot only moves when it has to. flying: 0 to 1, how much of a run is off the floor on purpose. */
  update(dt, { flying = 0 } = {}) {
    const { c } = this, { group } = c, size = c.scale, floor = group.position.y, face = group.rotation.y, hips = c.bones[0];
    const went = hypot(group.position.x - this.at.x, group.position.z - this.at.z); if (went > 0.7) this.fresh = true; this.at.copy(group.position); this.speed += ((this.fresh ? 0 : went / max(dt, 0.001)) - this.speed) * (1 - Math.exp(-dt * 22)); const still = this.speed < 0.12;
    body.copy(group.quaternion).multiply(c.body.quaternion); base.copy(c.body.position).applyQuaternion(group.quaternion).add(group.position); const place = (out, local, q, from) => out.copy(local).multiplyScalar(size).applyQuaternion(q).add(from);
    place(hipAt, hips.position, body, base); hipQ.copy(body).multiply(hips.quaternion);
    // Where the pose alone would put each foot.
    for (const s of this.sides) {
      place(hip, s.thigh.position, hipQ, hipAt); thighQ.copy(hipQ).multiply(s.thigh.quaternion); place(knee, s.shin.position, thighQ, hip); shinQ.copy(thighQ).multiply(s.shin.quaternion); place(ankle, s.foot.position, shinQ, knee); footQ.copy(shinQ).multiply(s.foot.quaternion);
      const deep = -c.joints[BONE['foot' + s.side]][1], [heel, ball] = ends; place(heel, one.set(0, deep, HEEL), footQ, ankle); place(ball, one.set(s.toes.position.x, deep, s.toes.position.z), footQ, ankle);
      s.hip ??= V(); s.knee ??= V(); s.ankle ??= V(); s.q ??= Q(); s.tq ??= Q(); s.sq ??= Q(); s.ends ??= [V(), V()]; s.hip.copy(hip); s.knee.copy(knee); s.ankle.copy(ankle); s.q.copy(footQ); s.tq.copy(thighQ); s.sq.copy(shinQ); s.ends[0].copy(heel).sub(ankle); s.ends[1].copy(ball).sub(ankle);
      s.quick = this.fresh || !s.seen ? 0 : hypot(ankle.x - s.sx, ankle.z - s.sz) / max(dt, 0.001); s.sx = ankle.x; s.sz = ankle.z; s.seen = true;      // a foot on its way forwards goes faster than the body does
      s.low = min(heel.y, ball.y) - floor; if (abs(heel.y - ball.y) > 0.008 || !s.down) s.now = heel.y < ball.y ? 0 : 1; else s.now = s.end;
    }
    // The lower foot stands on the floor, whatever the pose thought the height of this body was.
    const [L, R] = this.sides, lowest = max(-0.16, min(0.12, min(L.low, R.low))), off = lowest * (1 - flying * soft((lowest / size - 0.03) / 0.03));      // a run leaves the floor on purpose, but not while a foot is nearly on it
    this.drop = this.fresh || !Number.isFinite(this.drop) ? off : this.drop + (off - this.drop) * (1 - Math.exp(-dt * 30)); let sunk = this.drop;
    for (const s of this.sides) {
      const swung = s.ends[s.now], turned = () => { spin.setFromAxisAngle(UP, s.yaw); return one.copy(s.ends[s.end]).applyQuaternion(spin); }, low = s.low - this.drop, touch = low < (s.down ? 0.032 : 0.02) * size && (still || s.quick < this.speed * (s.down ? 2 : 1.6) + 0.3);
      if (this.fresh) { Object.assign(s, { x: 0, z: 0, yaw: 0, y: 0, step: null, down: false }); }
      if (s.step?.free && touch) { s.step = null; s.y = 0; s.down = false; }      // landed before it had caught up: it stands where it landed
      if (s.step) {      // on its way to where the pose wants it
        const k = s.step, u = min(1, (k.t += dt) / k.for), e = 1 - soft(u); s.x = k.x * e; s.z = k.z * e; s.yaw = k.yaw * e; s.y = k.high * sin(PI * u); if (u >= 1) { s.step = null; s.y = 0; s.down = false; }
      }
      if (!s.step) {
        if (touch) {
          if (!s.down || s.end !== s.now) {      // put down here, or rolled from the heel on to the ball of the foot
            s.end = s.now; const p = turned(); s.px = s.ankle.x + s.x + p.x; s.pz = s.ankle.z + s.z + p.z; if (!s.down) s.face = face + s.yaw; s.down = true;
          }
          s.yaw = max(-1, min(1, round(s.face - face))); const p = turned(); s.x = s.px - s.ankle.x - p.x; s.z = s.pz - s.ankle.z - p.z; s.y = 0;
          const far = hypot(s.x, s.z), most = (still ? 0.3 : 0.24) * size; if (far > most) { s.x *= most / far; s.z *= most / far; s.px = s.ankle.x + s.x + p.x; s.pz = s.ankle.z + s.z + p.z; }
        } else if (s.down) { s.down = false; s.step = { t: 0, for: still ? 0.24 : 0.17, x: s.x, z: s.z, yaw: s.yaw, high: min(0.03 * size, hypot(s.x, s.z) * 0.25), free: true }; }
      }
    }
    if (still && !L.step && !R.step) {      // standing, but not as the pose stands: the worse foot goes first
      const bad = s => s.down ? hypot(s.x, s.z) / (0.075 * size) + abs(s.yaw) / 0.42 : 0, l = bad(L), r = bad(R), s = l > r ? L : R; this.waited = max(l, r) > 1 ? 9 : max(l, r) > 0.35 ? (this.waited ?? 0) + dt : 0;
      if (this.waited > 0.45) { this.waited = 0; s.step = { t: 0, for: 0.26, x: s.x, z: s.z, yaw: s.yaw, high: 0.045 * size }; s.down = false; }
    }
    this.fresh = false;
    // If a leg can't reach, the hips go down a little.
    for (const s of this.sides) { const reach = (s.shin.position.length() + s.foot.position.length()) * size * 0.997, flat = hypot(s.ankle.x + s.x - s.hip.x, s.ankle.z + s.z - s.hip.z), tall = s.hip.y - this.drop - (s.ankle.y - max(s.low, s.down ? s.low : this.drop) + s.y); if (s.down || s.step) { const can = sqrt(max(0, reach * reach - flat * flat)); if (tall > can) sunk = max(sunk, this.drop + min(0.09 * size, tall - can)); } }
    this.sunk = !Number.isFinite(this.sunk) ? sunk : max(this.drop, this.sunk + (sunk - this.sunk) * (1 - Math.exp(-dt * (sunk > this.sunk ? 40 : 12))));
    two.set(0, -this.sunk / size, 0).applyQuaternion(turn.copy(body).invert()); hips.position.add(two);
    for (const s of this.sides) this.bend(s);
  }
  /** Bends one leg so that the ankle comes where it should be. The foot keeps the way it pointed, and the knee the way it bent. */
  bend(s) {
    const down = this.sunk, floorward = s.down ? s.low : max(this.drop, min(s.low, 0) ); to.set(s.ankle.x + s.x, s.ankle.y - floorward + s.y, s.ankle.z + s.z); s.hip.y -= down; s.knee.y -= down; s.ankle.y -= down;
    if (abs(to.x - s.ankle.x) + abs(to.y - s.ankle.y) + abs(to.z - s.ankle.z) < 1e-4 && abs(s.yaw) < 1e-3) return;
    const a = was.copy(s.knee).sub(s.hip).length(), b = one.copy(s.ankle).sub(s.knee).length(), d = min((a + b) * 0.9995, max(abs(a - b) + 0.01, to.sub(s.hip).length())); to.normalize();
    pole.copy(s.ankle).sub(s.hip).normalize(); bend.copy(was).addScaledVector(pole, -was.dot(pole)); if (bend.length() < 0.012) bend.set(0, 0, 1).applyQuaternion(s.tq); turn.setFromUnitVectors(pole, to); bend.applyQuaternion(turn); bend.addScaledVector(to, -bend.dot(to)).normalize();
    const k = (a * a + d * d - b * b) / (2 * a * d); two.copy(to).multiplyScalar(k * a).addScaledVector(bend, sqrt(max(0, 1 - k * k)) * a);      // the knee, from the hip
    turn.setFromUnitVectors(was.normalize(), pole.copy(two).normalize()); thighQ.copy(turn).multiply(s.tq); shinQ.copy(turn).multiply(s.sq); one.normalize().applyQuaternion(turn); turn.setFromUnitVectors(one, to.multiplyScalar(d).sub(two).normalize()); shinQ.premultiply(turn);
    footQ.setFromAxisAngle(UP, s.yaw).multiply(s.q); spin.copy(hipQ).invert(); s.thigh.quaternion.copy(spin.multiply(thighQ)); s.shin.quaternion.copy(spin.copy(thighQ).invert().multiply(shinQ)); s.foot.quaternion.copy(spin.copy(shinQ).invert().multiply(footQ));
  }
}
