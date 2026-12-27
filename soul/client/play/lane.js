// How a bowling ball and ten pins move, from above. As with pool, the server and every page work it out from the same throw with
// only sums and square roots, so everybody sees the same pins fall.
export const LANE = { l: 18.29, w: 0.53, ball: 0.108, pin: 0.06, far: 19.5 };
const { abs, sqrt, max } = Math, H = 1 / 500, STEP = 0.3048, HEAVY = 6.8, PIN = 1.55, DRY = 11;
export const SPOTS = [[0], [-0.5, 0.5], [-1, 0, 1], [-1.5, -0.5, 0.5, 1.5]].flatMap((row, i) => row.map(x => ({ x: x * STEP, z: LANE.l + i * STEP * 0.8661 })));
/** What somebody chose, as a start on the lane: x where they stand, a which way, power how fast, spin how it turns. All from -1 to 1, power from 0. */
export const aimed = ({ x, a, power, spin }) => { const v = 5.2 + power * 4.4; return { x: x * 0.4, vx: a * 0.075 * v, vz: v, spin }; };

export class Throw {
  /** shot: { x, vx, vz, spin, pins }, with pins the numbers of those still standing. */
  constructor({ x, vx, vz, spin, pins }) { this.ball = { x, z: 0, vx, vz, spin, m: HEAVY, r: LANE.ball }; this.pins = pins.map(i => ({ i, x: SPOTS[i].x, z: SPOTS[i].z, vx: 0, vz: 0, m: PIN, r: LANE.pin, down: 0 })); this.time = 0; this.over = false; this.gutter = false; this.hits = []; }
  get down() { return this.pins.filter(p => p.down).map(p => p.i).sort((a, b) => a - b); }
  get x() { return this.ball.x; }
  end() { while (!this.over) this.step(); return this; }
  step() {
    if (this.over) return; this.time += H; this.hits.length = 0; const { ball, pins } = this;
    if (ball.z < LANE.far + 0.4) {
      // Oiled in front and dry behind, so the turn on the ball only bites near the pins.
      if (!this.gutter) { if (ball.z > DRY) ball.vx += ball.spin * 1.15 * H; if (abs(ball.x) > LANE.w && ball.z < LANE.l + 0.9) { this.gutter = true; ball.x = (ball.x < 0 ? -1 : 1) * (LANE.w + 0.12); ball.vx = 0; this.hits.push({ kind: 'gutter', loud: 0.6 }); } }
      ball.x += ball.vx * H; ball.z += ball.vz * H; ball.vz *= 0.99994;
      if (!this.gutter) for (const p of pins) this.knock(ball, p);
    }
    let moving = false; for (const p of pins) { if (!p.vx && !p.vz) continue; moving = true; p.x += p.vx * H; p.z += p.vz * H; const v = sqrt(p.vx * p.vx + p.vz * p.vz), left = v - 2.6 * H; if (left <= 0.02) p.vx = p.vz = 0; else { p.vx *= left / v; p.vz *= left / v; } if (p.z > LANE.far + 0.5 || abs(p.x) > LANE.w + 0.35) { p.vx = p.vz = 0; p.gone = true; } if (p.down) p.r = p.r + (0.115 - p.r) * 0.012; }
    if (moving) for (let i = 0; i < pins.length; ++i) for (let k = i + 1; k < pins.length; ++k) if (pins[i].vx || pins[i].vz || pins[k].vx || pins[k].vz) this.knock(pins[i], pins[k]);
    if ((!moving && ball.z >= LANE.far + 0.4) || this.time > 9) this.over = true;
  }
  knock(a, b) {
    if (a.gone || b.gone) return; const dx = b.x - a.x, dz = b.z - a.z, r = a.r + b.r, d2 = dx * dx + dz * dz; if (d2 >= r * r || d2 === 0) return;
    const d = sqrt(d2), nx = dx / d, nz = dz / d, into = (a.vx - b.vx) * nx + (a.vz - b.vz) * nz, all = a.m + b.m, apart = r - d; a.x -= nx * apart * b.m / all; a.z -= nz * apart * b.m / all; b.x += nx * apart * a.m / all; b.z += nz * apart * a.m / all; if (into <= 0) return;
    const p = into * 1.7 / all; a.vx -= nx * p * b.m; a.vz -= nz * p * b.m; b.vx += nx * p * a.m; b.vz += nz * p * a.m; for (const o of [a, b]) if (o.i !== undefined && !o.down && sqrt(o.vx * o.vx + o.vz * o.vz) > 0.28) o.down = max(H, this.time);
    this.hits.push({ kind: 'pin', loud: into / 8 });
  }
}
