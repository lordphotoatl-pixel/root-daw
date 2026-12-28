// Sitting down and getting up. The room says at once where somebody sits; this shows them walking to the seat, turning round and lowering
// themselves on to it with their feet where they were, and the same backwards. It changes what's drawn and nothing else.
import { addMove } from '../characters/moves.js';
const { sin, cos, min, max, hypot, atan2, PI, abs } = Math, BENT = 1.5, FULL = 1 - cos(BENT), round = a => atan2(sin(a), cos(a)), soft = t => t * t * (3 - 2 * t);
/** How far down hips are, from 0 to 1, for knees bent by so much of the way. */
export const lowered = e => (1 - cos(BENT * e)) / FULL;
/** From standing (0) to sitting (1). At 1 it is the same as sitting. */
addMove('lowering', (p, t, c) => {
  const e = c.down ?? 1, b = sin(PI * e); p.shift(0, -0.4 * lowered(e), -0.02 * e); p.both('thigh', -BENT * e, 0.1 * e, 0.09 * e); p.both('shin', 1.42 * e); p.both('foot', 0.08 * e);
  p.turn('spine', -0.04 * e + b * 0.34); p.turn('chest', 0.05 * e + b * 0.2); p.turn('head', -b * 0.3); p.both('arm', -0.42 * e - b * 0.3, -0.1 * e, 0.02); p.both('forearm', -0.72 * e - b * 0.2, 0.28 * e);
  for (const s of ['L', 'R']) { const g = s === 'L' ? -1 : 1; p.turn('grip' + s, 0, 0, g * 0.3); p.turn('index' + s, 0, 0, g * 0.25); }
});
/** Where somebody stands before they sit down here, and after they get up. A stool at a table or a bar is left sideways, anything else to the front. */
export function besideSeat(seat, from, reach = 0.41) {
  const fx = sin(seat.a), fz = cos(seat.a), rx = cos(seat.a), rz = -sin(seat.a), s = (from.x - seat.x) * rx + (from.z - seat.z) * rz < 0 ? -1 : 1;
  return seat.side ? { x: seat.x + rx * s * 0.44 - fx * 0.06, z: seat.z + rz * s * 0.44 - fz * 0.06 } : { x: seat.x + fx * reach, z: seat.z + fz * reach };
}

export class Seating {
  constructor() { this.down = 0; this.shown = { x: 0, y: 0, z: 0, a: 0 }; this.on = null; this.seated = null; this.speed = 0; }
  get busy() { return !!this.on; }
  /** real: where the room has them now. sitting: whether that's on a seat. reach: how long a thigh is. Moves `real` to what should be seen, and says what they're doing: null, 'walk' or 'lowering'. */
  step(dt, real, sitting, seat, reach) {
    const { shown } = this; if (this.seated === null) { this.seated = sitting; this.down = sitting ? 1 : 0; if (sitting) this.chair = { ...real, side: seat?.side }; }
    if (sitting !== this.seated || sitting && this.chair && hypot(real.x - this.chair.x, real.z - this.chair.z) > 0.05) {
      this.seated = sitting; if (hypot(real.x - shown.x, real.z - shown.z) > 2.4) { this.on = null; this.down = sitting ? 1 : 0; if (sitting) this.chair = { ...real, side: seat?.side }; }
      else if (sitting) { this.chair = { x: real.x, y: real.y, z: real.z, a: real.a, side: seat ? !!seat.side : real.y > 0.05 }; this.climb = seat?.tier ? real.y : 0; const at = besideSeat(this.chair, shown, reach); this.beside = { ...at, y: this.climb, a: real.a }; this.points = this.down > 0.05 ? [] : [at];
        // From behind a couch, round its end.
        const c = this.chair, back = (shown.x - c.x) * sin(c.a) + (shown.z - c.z) * cos(c.a); if (this.points.length && !c.side && back < -0.1) { const s = (shown.x - c.x) * cos(c.a) - (shown.z - c.z) * sin(c.a) < 0 ? -1 : 1; this.points.unshift({ x: c.x + cos(c.a) * s * 0.6, z: c.z - sin(c.a) * s * 0.6 }); }
        this.on = 'in'; }
      else { if (this.chair) { this.beside = { ...besideSeat(this.chair, real, reach), y: this.climb ?? 0, a: this.chair.a }; this.on = 'out'; } else this.on = null; }
    }
    let doing = null;
    if (this.on === 'in' && this.points.length) {
      const to = this.points[0], d = hypot(to.x - shown.x, to.z - shown.z), last = this.points.length === 1, turn = round((last && d < 0.22 ? this.beside.a : atan2(to.x - shown.x, to.z - shown.z)) - shown.a); this.speed += (2.3 - this.speed) * min(1, dt * 10); const go = min(d, this.speed * dt);
      if (d > 1e-4) { shown.x += (to.x - shown.x) / d * go; shown.z += (to.z - shown.z) / d * go; } shown.a += turn > 0 ? min(turn, dt * 10) : max(turn, -dt * 10); shown.y += (this.climb - shown.y) * min(1, dt * 7); doing = 'walk'; if (d - go < 0.015 && (!last || abs(turn) < 0.3)) this.points.shift();
    } else if (this.on === 'in' || this.on === 'out' && this.down > 0) {
      this.down = min(1, max(0, this.down + (this.on === 'in' ? dt / 0.62 : -dt / 0.5))); this.lay(dt); doing = 'lowering'; if (this.on === 'in' && this.down >= 1) { this.on = null; doing = null; } this.speed = 0.3;
    } else if (this.on === 'out') {
      const d = hypot(real.x - shown.x, real.z - shown.z), go = min(d, (this.speed = min(this.speed + dt * 9, 1.5 + d * 3)) * dt), turn = round(real.a - shown.a); if (d > 1e-4) { shown.x += (real.x - shown.x) / d * go; shown.z += (real.z - shown.z) / d * go; } shown.a += turn * (1 - Math.exp(-dt * 12)); shown.y += (real.y - shown.y) * min(1, dt * 10); doing = d > 0.04 ? 'walk' : null; if (d - go < 0.02) { this.on = null; doing = null; }
    }
    if (this.on) Object.assign(real, { x: shown.x, y: shown.y, z: shown.z, a: shown.a }); else { Object.assign(shown, { x: real.x, y: real.y, z: real.z, a: real.a }); this.down = sitting ? 1 : 0; }
    return doing;
  }
  /** Between standing beside the seat and sitting on it. Feet stay where they are while the hips go back and down. */
  lay(dt) {
    const { shown, chair, beside } = this, e = soft(this.down), back = chair.side ? soft(e) : sin(BENT * e) / sin(BENT); this.bent = e; shown.x = beside.x + (chair.x - beside.x) * back; shown.z = beside.z + (chair.z - beside.z) * back; shown.y = beside.y + (chair.y - beside.y) * lowered(e);
    shown.a += round(chair.a - shown.a) * (1 - Math.exp(-dt * 16));
  }
}
