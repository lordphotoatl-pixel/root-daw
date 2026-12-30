// What joints do that nobody decides: a shoulder blade that goes up with the arm, a wrist that trails behind it, a chest that comes
// round after the hips, a head that stays steady over all of it, and toes that bend when a heel lifts.
// It runs on any pose, whatever made it, and knows bones only by their names, so it doesn't care how a body is shaped.
import { BONE } from './rig.js';
const { min, abs, sin, cos, acos, atan2 } = Math, clamp = (v, a, b) => v < a ? a : v > b ? b : v, soft = t => { const c = clamp(t, 0, 1); return c * c * (3 - 2 * c); };

/** How loose each thing is: change these and nothing else to make people stiffer or softer. */
export const LOOSE = { lift: 0.3, forward: 0.2, wrist: 0.055, wristMost: 0.38, elbow: 0.02, elbowMost: 0.14, chest: 0.05, chestMost: 0.13, steady: 0.6, toes: 0.85, lead: 0.09, leadMost: 0.3 };
const T = name => BONE[name] * 3, HIPS = T('hips'), SPINE = T('spine'), CHEST = T('chest'), NECK = T('neck'), HEAD = T('head');
const SIDES = [['L', 1], ['R', -1]].map(([n, m]) => ({ n, m, collar: BONE['collar' + n], arm: BONE['arm' + n], a: T('arm' + n), f: T('forearm' + n), h: T('hand' + n), g: T('grip' + n), th: T('thigh' + n), sh: T('shin' + n), fo: T('foot' + n), to: T('toes' + n) }));

/** Something on a spring: it's pulled to `to`, goes a little past it and settles. Small steps, so a slow computer gets the same as a fast one. */
class Spring { constructor(stiff, damp) { this.k = stiff; this.d = damp; this.x = this.v = 0; } to(to, dt) { for (let left = min(dt, 0.1); left > 1e-6; left -= 1 / 120) { const h = min(left, 1 / 120); this.v += (this.k * (to - this.x) - this.d * this.v) * h; this.x += this.v * h; } return this.x; } still() { this.x = this.v = 0; } }

export class Joints {
  constructor() { this.was = null; this.wrists = SIDES.map(() => [new Spring(210, 17), new Spring(210, 17)]); this.elbows = SIDES.map(() => new Spring(260, 20)); this.twist = new Spring(120, 15); this.tip = new Spring(120, 15); this.slow = [0, 0, 0]; this.lead = 0; this.lifts = SIDES.map(() => [0, 0]); }
  /** Before the pose becomes bones. busy: { L, R } for hands that hold on to something in the room. yaw: which way the whole body faces. */
  pose(p, dt, { busy = null, yaw = 0, much = 1, lying = false } = {}) {
    const t = p.turns, now = SIDES.map(s => [t[s.a] + t[s.f], t[s.a + 2] + t[s.f + 2] * 0.5, t[s.a]]), trunk = [0, 1, 2].map(k => t[HIPS + k] + t[SPINE + k] + t[CHEST + k]), was = this.was; this.was = { now, trunk, yaw };
    if (!was || dt <= 0 || dt > 0.25) { this.slow = trunk; for (const w of [...this.wrists.flat(), ...this.elbows, this.twist, this.tip]) w.still(); return; }
    SIDES.forEach((s, i) => {
      const tight = clamp(abs(t[s.g]) / 1.4, 0, 1), rate = k => clamp((now[i][k] - was.now[i][k]) / dt, -14, 14), hold = busy?.[s.n] ? 0 : much * (1 - tight * 0.72);      // a fist keeps its wrist nearly straight
      const wx = this.wrists[i][0].to(clamp(-rate(0) * LOOSE.wrist, -LOOSE.wristMost, LOOSE.wristMost), dt), wz = this.wrists[i][1].to(clamp(-rate(1) * LOOSE.wrist, -LOOSE.wristMost, LOOSE.wristMost), dt); t[s.h] += wx * hold; t[s.h + 2] += wz * hold;
      const e = this.elbows[i].to(clamp(-rate(2) * LOOSE.elbow, -LOOSE.elbowMost, LOOSE.elbowMost), dt); if (!busy?.[s.n]) t[s.f] = min(0.02, t[s.f] + e * much * (1 - tight * 0.6));      // and never bends the wrong way
      // How far up and how far forward the arm is decides where its shoulder goes.
      const up = acos(clamp(cos(t[s.a]) * cos(t[s.a + 2]), -1, 1)), ahead = clamp(-sin(t[s.a]), -0.5, 1), q = 1 - Math.exp(-dt * 20); this.lifts[i][0] += (LOOSE.lift * soft((up - 0.45) / 2) * much - this.lifts[i][0]) * q; this.lifts[i][1] += (LOOSE.forward * ahead * much - this.lifts[i][1]) * q;
      if (!lying && abs(t[s.to]) < 0.01) { const heel = t[HIPS] + t[s.th] + t[s.sh] + t[s.fo]; if (heel > 0) t[s.to] -= min(0.75, heel * LOOSE.toes); }
    });
    // The chest comes round a moment after the hips have, and the head hardly follows either.
    const rate = k => clamp((trunk[k] - was.trunk[k]) / dt, -9, 9), late = this.twist.to(clamp(-rate(1) * LOOSE.chest, -LOOSE.chestMost, LOOSE.chestMost), dt) * much, over = this.tip.to(clamp(-rate(0) * LOOSE.chest * 0.6, -LOOSE.chestMost, LOOSE.chestMost), dt) * much; t[CHEST + 1] += late; t[CHEST] += over;
    for (let k = 0; k < 3; ++k) { this.slow[k] += (trunk[k] - this.slow[k]) * (1 - Math.exp(-dt * 6)); const quick = clamp(trunk[k] + (k === 1 ? late : k === 0 ? over : 0) - this.slow[k], -0.45, 0.45) * LOOSE.steady * much; t[NECK + k] -= quick * 0.45; t[HEAD + k] -= quick * 0.55; }
    // Somebody who turns looks there first.
    const spin = clamp(atan2(sin(yaw - was.yaw), cos(yaw - was.yaw)) / dt, -6, 6), want = clamp(spin * LOOSE.lead, -LOOSE.leadMost, LOOSE.leadMost) * much; this.lead += (want - this.lead) * (1 - Math.exp(-dt * 7)); t[HEAD + 1] += this.lead * 0.55; t[NECK + 1] += this.lead * 0.45; t[CHEST + 1] += this.lead * 0.3;
  }
  /** Once it's bones: the shoulder goes up and forward, and the arm on it still points where it did. */
  shoulders(turns) {
    SIDES.forEach((s, i) => { const [up, on] = this.lifts[i]; if (abs(up) + abs(on) < 1e-4) return; const y = -s.m * on / 2, z = s.m * up / 2, cy = cos(y), sy = sin(y), cz = cos(z), sz = sin(z), d = [sy * sz, sy * cz, cy * sz, cy * cz]; mul(turns[s.collar], turns[s.collar], d); mul(turns[s.arm], [-d[0], -d[1], -d[2], d[3]], turns[s.arm]); });
  }
  forget() { this.was = null; }
}
function mul(out, a, b) { const [ax, ay, az, aw] = a, [bx, by, bz, bw] = b; out[0] = aw * bx + ax * bw + ay * bz - az * by; out[1] = aw * by - ax * bz + ay * bw + az * bx; out[2] = aw * bz + ax * by - ay * bx + az * bw; out[3] = aw * bw - ax * bx - ay * by - az * bz; }
