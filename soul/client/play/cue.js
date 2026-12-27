// How pool balls roll. The server and every page run this same code from the same start, and it uses only sums and square roots,
// so all of them get the same ending to the last digit and only the shot has to be sent.
export const TABLE = { L: 1.12, W: 0.56, R: 0.028, corner: 0.078, side: 0.07 };
const { L, W, R } = TABLE, { abs, sqrt } = Math, H = 1 / 500, G = 9.8, SLIP = 0.2, ROLL = 0.011, FAST = 7, SLOW = 0.004;
export const POCKETS = [[-1, -1], [1, -1], [-1, 1], [1, 1]].map(([x, z]) => ({ x: x * (L + 0.012), z: z * (W + 0.012), r: 0.07 })).concat([-1, 1].map(z => ({ x: 0, z: z * (W + 0.032), r: 0.058 })));
/** The ends of the cushions, which a ball can hit on its way to a pocket. */
const JAWS = [-1, 1].flatMap(a => [-1, 1].flatMap(b => [[a * L, b * (W - TABLE.corner)], [a * (L - TABLE.corner), b * W], [a * TABLE.side, b * W]]));

export class Roll {
  /** balls: { n, x, z }, the white one is 0. shot: { dx, dz, power, top, side }, the last two from -1 to 1. */
  constructor(balls, shot) {
    this.balls = balls.map(({ n, x, z }) => ({ n, x, z, vx: 0, vz: 0, rx: 0, rz: 0, side: 0 })); this.time = 0; this.potted = []; this.first = null; this.cushions = 0; this.hits = [];
    const white = this.balls.find(b => b.n === 0), v = 0.25 + shot.power * FAST; white.vx = shot.dx * v; white.vz = shot.dz * v; white.rx = white.vx * shot.top; white.rz = white.vz * shot.top; white.side = shot.side * v; this.over = false;
  }
  end() { while (!this.over) this.step(); return this; }
  /** One five-hundredth of a second. */
  step() {
    if (this.over) return; this.time += H; this.hits.length = 0; const { balls } = this; let moving = false;
    for (const b of balls) {
      if (!b.vx && !b.vz && !b.rx && !b.rz) continue; moving = true; b.x += b.vx * H; b.z += b.vz * H;
      // A ball slides until it turns as fast as it goes. That is what makes it follow on, or come back.
      const ux = b.vx - b.rx, uz = b.vz - b.rz, u = sqrt(ux * ux + uz * uz), slow = SLIP * G * H;
      if (u > slow * 3.5) { const kx = ux / u * slow, kz = uz / u * slow; b.vx -= kx; b.vz -= kz; b.rx += kx * 2.5; b.rz += kz * 2.5; }
      else { const v = sqrt(b.vx * b.vx + b.vz * b.vz), left = v - ROLL * G * H; if (left < SLOW) b.vx = b.vz = b.rx = b.rz = b.side = 0; else { b.vx *= left / v; b.vz *= left / v; b.rx = b.vx; b.rz = b.vz; } }
    }
    if (!moving || this.time > 24) { this.over = true; for (const b of balls) for (const k of ['vx', 'vz', 'rx', 'rz', 'side']) delete b[k]; return; }
    for (let i = 0; i < balls.length; ++i) for (let k = i + 1; k < balls.length; ++k) this.knock(balls[i], balls[k]);
    for (let i = balls.length - 1; i >= 0; --i) if (balls[i].vx || balls[i].vz) this.edge(balls[i], i);
  }
  knock(a, b) {
    const dx = b.x - a.x; if (dx > R * 2 || dx < R * -2) return; const dz = b.z - a.z, d2 = dx * dx + dz * dz; if (d2 >= R * R * 4 || d2 === 0) return;
    const d = sqrt(d2), nx = dx / d, nz = dz / d, apart = (R * 2 - d) / 2; a.x -= nx * apart; a.z -= nz * apart; b.x += nx * apart; b.z += nz * apart;
    const along = (a.vx - b.vx) * nx + (a.vz - b.vz) * nz; if (along <= 0) return; const p = along * 0.975; a.vx -= nx * p; a.vz -= nz * p; b.vx += nx * p; b.vz += nz * p;
    if (this.first === null && (a.n === 0 || b.n === 0)) this.first = a.n || b.n; this.hits.push({ kind: 'ball', loud: along, x: a.x });
  }
  edge(b, i) {
    for (let p = 0; p < 6; ++p) { const o = POCKETS[p], dx = b.x - o.x, dz = b.z - o.z; if (dx * dx + dz * dz < o.r * o.r) { this.balls.splice(i, 1); this.potted.push({ n: b.n, pocket: p, at: this.time }); this.hits.push({ kind: 'pocket', loud: 1, x: b.x }); return; } }
    const X = abs(b.x), Z = abs(b.z), sx = b.x < 0 ? -1 : 1, sz = b.z < 0 ? -1 : 1;
    if (X > L - R && Z < W - TABLE.corner && b.vx * sx > 0) { b.x = sx * (L - R); this.bounce(b, 'vx', 'rx', 'vz', -sx); }
    else if (Z > W - R && X < L - TABLE.corner && X > TABLE.side && b.vz * sz > 0) { b.z = sz * (W - R); this.bounce(b, 'vz', 'rz', 'vx', sz); }
    else if (X > L - TABLE.corner - R || Z > W - R * 1.5) for (const [jx, jz] of JAWS) {
      const dx = b.x - jx, dz = b.z - jz, d2 = dx * dx + dz * dz; if (d2 >= R * R || d2 === 0) continue; const d = sqrt(d2), nx = dx / d, nz = dz / d, into = b.vx * nx + b.vz * nz; b.x = jx + nx * R; b.z = jz + nz * R; if (into < 0) { b.vx -= nx * into * 1.65; b.vz -= nz * into * 1.65; b.rx *= 0.4; b.rz *= 0.4; ++this.cushions; this.hits.push({ kind: 'cushion', loud: -into, x: b.x }); }
    }
    // Whatever slipped past everything is in the nearest pocket.
    if (abs(b.x) > L + 0.03 || abs(b.z) > W + 0.05) { b.x = sx * (L + 0.012); if (X < L / 2) { b.x = 0; b.z = sz * (W + 0.032); } else b.z = sz * (W + 0.012); this.edge(b, i); }
  }
  /** Off a cushion: some speed is lost, and turning sideways pushes it along. */
  bounce(b, v, r, along, way) { const into = abs(b[v]); b[v] *= -0.78; b[r] *= -0.35; b[along] = b[along] * 0.93 + b.side * way * 0.32 * (into / (into + 0.6)); b.side *= 0.55; if (this.first !== null) ++this.cushions; this.hits.push({ kind: 'cushion', loud: into, x: b.x }); }
}

export const HEAD = { x: -L / 2, z: 0 }, FOOT = { x: L / 2, z: 0 };
/** Whether the white ball may be put here. */
export const free = (balls, x, z, but = 0) => abs(x) <= L - R && abs(z) <= W - R && balls.every(b => b.n === but || (b.x - x) * (b.x - x) + (b.z - z) * (b.z - z) > R * R * 4.02) && POCKETS.every(p => (p.x - x) * (p.x - x) + (p.z - z) * (p.z - z) > p.r * p.r);
/** All sixteen, ready for the break. `random` gives numbers from 0 to 1. */
export function rack(random) {
  const mix = list => { const out = [...list]; for (let i = out.length - 1; i > 0; --i) { const k = Math.floor(random() * (i + 1)); [out[i], out[k]] = [out[k], out[i]]; } return out; }, solid = mix([1, 2, 3, 4, 5, 6, 7]), stripe = mix([9, 10, 11, 12, 13, 14, 15]), corners = mix([solid.pop(), stripe.pop()]), rest = mix([...solid, ...stripe]), balls = [{ n: 0, ...HEAD }], gap = R * 2 + 0.0004;
  for (let row = 0; row < 5; ++row) for (let i = 0; i <= row; ++i) balls.push({ n: row === 2 && i === 1 ? 8 : row === 4 && i === 0 ? corners[0] : row === 4 && i === 4 ? corners[1] : rest.pop(), x: FOOT.x + row * gap * 0.8661, z: (i - row / 2) * gap }); return balls;
}
