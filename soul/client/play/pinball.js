// A pinball table, worked out the same way everywhere: only adding, multiplying and square roots, so the same buttons at the same moments give the same game on any computer.
// The player's program runs it to play, everybody else's to watch, and the server's to know what the score really was. Measured in centimetres, from the far left corner.
export const TICK = 1 / 480, W = 50, H = 100, R = 1.35, BALLS = 3, MOST_TICKS = 480 * 60 * 30;
export const CODE = { leftDown: 1, leftUp: 2, rightDown: 3, rightUp: 4, pull: 5, launch: 6, nudge: 7 };
const { sqrt, abs, max, min } = Math, G = 104, FAST = 290, FLIP = 6.6, THICK = 0.75, REST = 0.5, SWING = 1.06, UP = 1 / 22, DOWN = 1 / 44;
const sine = x => { const s = x * x; return x * (1 - s / 6 * (1 - s / 20 * (1 - s / 42 * (1 - s / 72)))); }, cosine = x => { const s = x * x; return 1 - s / 2 * (1 - s / 12 * (1 - s / 30 * (1 - s / 56))); };
/** The curve over the top, from the left wall to the right. */
const CURVE = [[1, 24], [1.4, 19.4], [2.7, 15], [4.9, 10.9], [7.9, 7.3], [11.6, 4.4], [15.8, 2.3], [20.4, 1.2], [25, 0.8], [29.6, 1.2], [34.2, 2.3], [38.4, 4.4], [42.1, 7.3], [45.1, 10.900], [47.3, 15], [48.6, 19.4], [49, 24]];
const line = (points, bounce = 0.42) => points.slice(1).map((p, i) => [...points[i], ...p, bounce]);
export const WALLS = [...line(CURVE), ...line([[1, 24], [1, 91], [15, 101]]), ...line([[49, 24], [49, 96.5], [44, 96.5], [44, 24.500]]), ...line([[44, 91], [30, 101]]), ...line([[6.4, 65], [6.4, 78.5], [13.2, 84.4]], 0.3), ...line([[38.6, 65], [38.6, 78.5], [31.8, 84.4]], 0.3),
  ...line([[10.6, 65.5], [10.6, 75.2], [16.2, 79.8]], 0.3), ...line([[34.4, 65.5], [34.4, 75.2], [28.8, 79.8]], 0.3), ...line([[14.2, 11.5], [14.2, 16]], 0.3), ...line([[19.7, 11.5], [19.7, 16]], 0.3), ...line([[25.2, 11.5], [25.2, 16]], 0.3), ...line([[30.7, 11.5], [30.7, 16]], 0.3), ...line([[1, 38], [4.4, 40.4]], 0.3), ...line([[1, 49.5], [4.4, 47.3]], 0.3)];
export const SLINGS = [[10.6, 65.5, 16.2, 79.8], [34.4, 65.5, 28.8, 79.8]], BUMPERS = [[14.5, 30, 3.2], [30.5, 28, 3.2], [22.8, 40, 3.2]], POST = [22.5, 56, 1.5], LANES = [[16.95, 14], [22.45, 14], [27.95, 14]], HOLE = [3.7, 43.9, 1.9];
export const DROPS = [0, 1, 2, 3].map(i => [42, 43 + i * 4.3, 42, 46.4 + i * 4.3]), PIVOT = [[13.8, 85.3], [31.2, 85.3]], GATE = [44, 24.5, 49, 20.500];

export class Pinball {
  constructor(seed) {
    this.seed = (seed | 0) || 1; this.tick = 0; this.score = 0; this.ball = 1; this.over = false; this.flip = [0, 0]; this.held = [false, false]; this.drops = [true, true, true, true]; this.lanes = [false, false, false]; this.times = 1; this.jackpot = false; this.bonus = 0; this.extra = false; this.tilt = 0; this.tilted = false; this.pulled = 0; this.pulling = false; this.mercy = false; this.events = []; this.serve();
  }
  /** Numbers that only depend on the seed: between 0 and 1. */
  chance() { this.seed = Math.imul(this.seed, 1664525) + 1013904223 | 0; return (this.seed >>> 8) / 16777216; }
  serve() { this.x = 46.5; this.y = 94.6; this.vx = this.vy = 0; this.lane = true; this.saved = 0; this.caught = 0; this.still = 0; this.tilted = false; this.tilt = 0; this.played = 0; }
  get ready() { return this.lane && this.y > 93.5 && abs(this.vy) < 6; }
  tell(what, points = 0, n = 0) { if (points && !this.tilted) { this.score += points; if (!this.extra && this.score >= 200000) { this.extra = true; --this.ball; this.events.push(['extra', 0, this.x, this.y]); } } this.events.push([what, n, this.x, this.y]); }
  input(code) {
    if (this.over) return; if (code === 1 || code === 2) { const on = code === 1 && !this.tilted; if (on !== this.held[0]) { this.held[0] = on; if (on) { this.events.push(['flip', 0, 14, 85]); this.lanes.push(this.lanes.shift()); } } } else if (code === 3 || code === 4) { const on = code === 3 && !this.tilted; if (on !== this.held[1]) { this.held[1] = on; if (on) { this.events.push(['flip', 1, 31, 85]); this.lanes.unshift(this.lanes.pop()); } } }
    else if (code === 5) this.pulling = true; else if (code === 6) { if (this.pulling && this.ready) { this.vy = -(130 + 118 * this.pulled + this.chance() * 5); this.y = 94; this.saved = this.mercy ? 0 : 480 * 9; this.tell('launch'); } this.pulling = false; this.pulled = 0; }
    else if (code === 7 && !this.lane) { this.tilt += 1; this.vx += this.chance() < 0.5 ? -17 : 17; this.vy -= 15; this.tell('nudge'); if (this.tilt > 3) { this.tilted = true; this.held = [false, false]; this.tell('tilt'); } }
  }
  /** Off a wall: how hard it was hit, or 0. n points to the ball. */
  off(nx, ny, deep, bounce) { this.x += nx * deep; this.y += ny * deep; const v = this.vx * nx + this.vy * ny; if (v >= 0) return 0; const k = -(1 + (v > -9 ? 0 : bounce)) * v; this.vx += nx * k; this.vy += ny * k; return -v; }
  /** Against a line with round ends. */
  against([ax, ay, bx, by], thick, bounce) { const dx = bx - ax, dy = by - ay, t = max(0, min(1, ((this.x - ax) * dx + (this.y - ay) * dy) / (dx * dx + dy * dy))), px = this.x - ax - dx * t, py = this.y - ay - dy * t, d2 = px * px + py * py, reach = R + thick; if (d2 >= reach * reach || d2 === 0) return 0; const d = sqrt(d2); return this.off(px / d, py / d, reach - d, bounce) || 0.001; }
  round([cx, cy, r], bounce) { const px = this.x - cx, py = this.y - cy, d2 = px * px + py * py, reach = R + r; if (d2 >= reach * reach || d2 === 0) return 0; const d = sqrt(d2); this.nx = px / d; this.ny = py / d; return this.off(this.nx, this.ny, reach - d, bounce) || 0.001; }
  /** Where a flipper points: the far end of it, from its pivot. */
  tip(side, p = this.flip[side]) { const a = REST - SWING * p; return [(side ? -1 : 1) * cosine(a) * FLIP, sine(a) * FLIP]; }
  flipper(side) {
    const was = this.flip[side], now = this.held[side] ? min(1, was + UP) : max(0, was - DOWN); this.flip[side] = now; const [px, py] = PIVOT[side], [tx, ty] = this.tip(side), t = max(0, min(1, ((this.x - px) * tx + (this.y - py) * ty) / (FLIP * FLIP))), qx = this.x - px - tx * t, qy = this.y - py - ty * t, d2 = qx * qx + qy * qy, reach = R + THICK; if (d2 >= reach * reach || d2 === 0) return;
    // The rubber moves under the ball, faster towards the tip.
    const d = sqrt(d2), nx = qx / d, ny = qy / d, turn = (now - was) * SWING / TICK * (side ? 1 : -1), sx = -turn * ty * t, sy = turn * tx * t; this.x += nx * (reach - d); this.y += ny * (reach - d); const v = (this.vx - sx) * nx + (this.vy - sy) * ny; if (v < 0) { const k = -(1 + (v > -14 ? 0 : 0.3)) * v; this.vx += nx * k; this.vy += ny * k; }
  }
  step() {
    if (this.over) return; ++this.tick; if (this.tilt > 0) this.tilt = max(0, this.tilt - 0.0006); if (this.pulling) this.pulled = min(1, this.pulled + 1 / 430);
    if (this.caught) { this.flipper(0); this.flipper(1); if (--this.caught === 0) { this.vx = 88 + this.chance() * 16; this.vy = 6 + this.chance() * 22; this.x = 6.7; this.freed = 150; this.tell('out'); } return; } if (this.freed > 0) --this.freed;
    this.vy += G * TICK; const fast = sqrt(this.vx * this.vx + this.vy * this.vy); if (fast > FAST) { this.vx *= FAST / fast; this.vy *= FAST / fast; } this.vx *= 0.99993; this.vy *= 0.99993; this.x += this.vx * TICK; this.y += this.vy * TICK; if (this.saved > 0) --this.saved;
    for (const w of WALLS) { const hit = this.against(w, 0.12, w[4]); if (hit > 45) this.tell('wall', 0, min(1, hit / 200)); }
    // Out of the lane there's a gate that only opens one way.
    if (this.lane) { if ((this.y - GATE[1]) * (GATE[2] - GATE[0]) - (this.x - GATE[0]) * (GATE[3] - GATE[1]) < -9 || this.x < 42) { this.lane = false; this.tell('gate'); } } else this.against(GATE, 0.1, 0.3);
    BUMPERS.forEach((b, i) => { if (this.round(b, 0.5)) { const s = max(0, 118 + this.chance() * 26 - (this.vx * this.nx + this.vy * this.ny)); this.vx += this.nx * s; this.vy += this.ny * s; ++this.bonus; this.tell('bumper', 100 * this.times, i); } });
    SLINGS.forEach((l, i) => { const hit = this.against(l, 0.5, 0.5); if (hit > 16) { const dx = l[2] - l[0], dy = l[3] - l[1], d = sqrt(dx * dx + dy * dy), way = i ? -1 : 1, nx = way * dy / d, ny = way * -dx / d; if (this.vx * nx + this.vy * ny > 0) { const s = 72 + this.chance() * 28; this.vx += nx * s; this.vy += ny * s; this.tell('sling', 50, i); } } });
    if (this.round(POST, 0.75) > 12) this.tell('post', 250);
    DROPS.forEach((l, i) => { if (!this.drops[i]) return; if (this.against(l, 0.3, 0.4) > 14) { this.drops[i] = false; ++this.bonus; this.tell('drop', 750, i); if (!this.drops.includes(true)) { this.tell('soul', 10000 * this.times); this.jackpot = true; this.lift = 480; } } }); if (this.lift && --this.lift === 0) this.drops = [true, true, true, true];
    LANES.forEach(([x, y], i) => { const on = abs(this.x - x) < 1.6 && abs(this.y - y) < 1; if (on && this.over_ !== i) { this.over_ = i; if (!this.lanes[i]) { this.lanes[i] = true; this.tell('lane', 500, i); if (!this.lanes.includes(false)) { this.lanes = [false, false, false]; this.times = min(6, this.times + 1); this.tell('times', 2000, this.times); } } else this.tell('lane', 100, i); } else if (!on && this.over_ === i) this.over_ = -1; });
    { const dx = this.x - HOLE[0], dy = this.y - HOLE[1]; if (!this.freed && dx * dx + dy * dy < HOLE[2] * HOLE[2] && fast < 190) { [this.x, this.y] = HOLE; this.vx = this.vy = 0; this.caught = 430; ++this.bonus; if (this.jackpot) { this.jackpot = false; this.tell('jackpot', 25000 * this.times); } else this.tell('hole', 2000); return; } }
    this.flipper(0); this.flipper(1);
    // Nothing may hang about for ever.
    if (!this.lane && fast < 5 && !this.held[0] && !this.held[1]) { if (++this.still > 1400) { this.still = 0; this.vx = this.chance() * 80 - 40; this.vy = -60; } } else this.still = 0; ++this.played;
    if (this.y > 99 && !(this.x > 44)) this.lost();
  }
  lost() {
    if (this.saved > 0 && !this.tilted) { this.tell('saved'); const { ball } = this; this.serve(); this.ball = ball; this.mercy = true; return; }
    if (!this.tilted) this.score += this.bonus * 100 * this.times; this.tell('drain', 0, this.bonus * 100 * this.times); this.bonus = 0; this.times = 1; this.lanes = [false, false, false]; if (this.ball >= BALLS) { this.over = true; this.events.push(['over', 0, 25, 50]); } else { ++this.ball; this.mercy = false; this.serve(); }
  }
  /** Goes on to a moment, pressing what was pressed on the way. `list` is [tick, code] in order; gives how many of them were used. */
  run(list, until, from = 0) { let i = from; while (this.tick < until && !this.over) { while (i < list.length && list[i][0] <= this.tick) this.input(list[i++][1]); this.step(); } return i; }
}
