// Football in a cage: four a side, with walls instead of throw-ins. The server moves everything; players only say where they want to go.
// Free places are filled by computer players, and the keepers always are.
export const PITCH = { l: 18, w: 11, goal: 2.6 };      // half the length, half the width, half the goal
const MATCH = 240, STEP = 1 / 30, WALK = 5.2, RUN = 7.2, REACH = 0.95, TOUCH = 0.75;
// Where each outfield player belongs, as parts of the pitch, looking from their own goal.
const PLACES = [{ x: -0.45, z: 0 }, { x: 0.05, z: -0.55 }, { x: 0.05, z: 0.55 }];
const clamp = (v, low, high) => Math.min(high, Math.max(low, v)), far = (a, b) => Math.hypot(a.x - b.x, a.z - b.z);

export class Football {
  static most = 6;
  static live = true;
  constructor({ chips, refuse, random = Math.random }) {
    this.chips = chips; this.refuse = refuse; this.random = random; this.phase = 'waiting'; this.until = null; this.score = [0, 0]; this.left = MATCH; this.goals = []; this.dirty = true;
    this.men = [];
    for (const team of [0, 1]) { this.men.push({ team, keeper: true }); for (let i = 0; i < 3; ++i) this.men.push({ team, place: i }); }
    for (const m of this.men) Object.assign(m, { user: null, x: 0, z: 0, fx: m.team ? -1 : 1, fz: 0, ix: 0, iz: 0, run: false, puff: 1, busy: 0, goals: 0 });
    this.ball = { x: 0, z: 0, vx: 0, vz: 0, by: null, last: null, free: 0 };
    this.line(0);
  }
  get seats() { return this.men.filter(m => !m.keeper).map(m => m.user && { id: m.user }); }
  man(user) { return this.men.find(m => m.user === user); }
  sit(user, m) {
    const count = team => this.men.filter(o => o.team === team && o.user).length, want = m.team === 0 || m.team === 1 ? m.team : count(0) <= count(1) ? 0 : 1;
    const free = [want, 1 - want].flatMap(team => this.men.filter(o => o.team === team && !o.keeper && !o.user)).sort((a, b) => (a.team !== want) - (b.team !== want) || Math.abs(a.place - 1) - Math.abs(b.place - 1))[0];
    if (!free) this.refuse(409, 'Both teams are full.');
    Object.assign(free, { user, ix: 0, iz: 0, run: false, goals: 0 }); this.dirty = true;
  }
  leave(user) { const m = this.man(user); if (m) { Object.assign(m, { user: null, ix: 0, iz: 0, run: false }); this.dirty = true; } }

  act(user, m, now) {
    const man = this.man(user) ?? this.refuse(409, 'Join a team first.');
    if (m.move === 'go') {
      const x = Number.isFinite(m.x) ? m.x : 0, z = Number.isFinite(m.z) ? m.z : 0, l = Math.hypot(x, z);
      man.ix = l > 1 ? x / l : x; man.iz = l > 1 ? z / l : z; man.run = m.run === true;
    } else if (m.move === 'shoot' || m.move === 'pass') man.wants = m.move;
    else if (m.move === 'start') { if (this.phase !== 'waiting' && this.phase !== 'over') this.refuse(409, 'The match is on.'); this.begin(now); }
    else if (m.move === 'side') { if (this.phase !== 'waiting' && this.phase !== 'over') this.refuse(409, 'Change sides after the match.'); const to = this.men.find(o => o.team !== man.team && !o.keeper && !o.user) ?? this.refuse(409, 'That side is full.'); man.user = null; to.user = user; this.dirty = true; }
    else this.refuse(400, 'That didn’t make sense.');
  }
  begin(now) { this.score = [0, 0]; this.goals = []; this.left = MATCH; for (const m of this.men) { m.goals = 0; m.puff = 1; } this.line(Math.floor(this.random() * 2)); this.phase = 'ready'; this.until = now + 3000; this.dirty = true; }
  /** Everyone to their own half, with the ball for one side. */
  line(team) {
    for (const m of this.men) { const s = m.team ? 1 : -1; Object.assign(m, m.keeper ? { x: s * (PITCH.l - 0.8), z: 0 } : { x: s * (m.team === team && m.place === 0 ? 0.9 : 4 + m.place * 2.2), z: PLACES[m.place].z * PITCH.w * (m.place ? 0.8 : 0) }, { fx: -s, fz: 0, busy: 0, wants: null }); }
    Object.assign(this.ball, { x: 0, z: 0, vx: 0, vz: 0, by: null, last: null, free: 0 });
  }

  tick(now) {
    if (this.phase === 'ready' && now >= this.until) { this.phase = 'on'; this.dirty = true; }
    else if (this.phase === 'goal' && now >= this.until) { this.line(1 - this.goals.at(-1).team); this.phase = 'ready'; this.until = now + 1500; this.dirty = true; }
    else if (this.phase === 'over' && now >= this.until) { this.phase = 'waiting'; this.until = null; this.dirty = true; }
    if (this.phase !== 'on') return;
    // Steps of a fixed size, so the game is the same however busy the server is. After a long pause it doesn't race to catch up.
    this.owed = Math.min(0.25, (this.owed ?? 0) + (now - (this.was ?? now)) / 1000); this.was = now;
    while (this.owed >= STEP && this.phase === 'on') { this.owed -= STEP; this.step(now); }
    if (this.phase !== 'on') this.was = undefined;
  }
  step(now) {
    this.left -= STEP;
    if (this.left <= 0) return this.finish(now);
    for (const m of this.men) if (!m.user) this.think(m);
    for (const m of this.men) {
      const running = m.run && m.puff > 0.05 && (m.ix || m.iz), speed = (running ? RUN : WALK) * (this.ball.by === m ? 0.9 : 1), e = Math.min(1, STEP * 9);
      m.puff = clamp(m.puff + (running ? -STEP / 6 : STEP / 9), 0, 1); m.busy = Math.max(0, m.busy - STEP);
      m.vx = (m.vx ?? 0) + (m.ix * speed - (m.vx ?? 0)) * e; m.vz = (m.vz ?? 0) + (m.iz * speed - (m.vz ?? 0)) * e;
      m.x = clamp(m.x + m.vx * STEP, -PITCH.l + 0.3, PITCH.l - 0.3); m.z = clamp(m.z + m.vz * STEP, -PITCH.w + 0.3, PITCH.w - 0.3);
      if (m.ix || m.iz) { const l = Math.hypot(m.ix, m.iz); m.fx += (m.ix / l - m.fx) * Math.min(1, STEP * 14); m.fz += (m.iz / l - m.fz) * Math.min(1, STEP * 14); }
      // Keepers stay by their goal.
      if (m.keeper) { const s = m.team ? 1 : -1; m.x = s * clamp(s * m.x, PITCH.l - 3.5, PITCH.l - 0.3); m.z = clamp(m.z, -4, 4); }
    }
    for (let i = 0; i < this.men.length; ++i) for (let k = i + 1; k < this.men.length; ++k) { const a = this.men[i], b = this.men[k], d = far(a, b); if (d < 0.7 && d > 0.001) { const p = (0.7 - d) / 2 / d, dx = (a.x - b.x) * p, dz = (a.z - b.z) * p; a.x += dx; a.z += dz; b.x -= dx; b.z -= dz; } }
    this.play(now);
  }
  play(now) {
    const { ball } = this, holder = ball.by;
    if (holder) {
      const l = Math.hypot(holder.fx, holder.fz) || 1;
      ball.x = clamp(holder.x + holder.fx / l * 0.55, -PITCH.l + 0.1, PITCH.l - 0.1); ball.z = clamp(holder.z + holder.fz / l * 0.55, -PITCH.w + 0.1, PITCH.w - 0.1);
      if (holder.wants === 'shoot') this.shoot(holder); else if (holder.wants === 'pass') this.give(holder);
    } else {
      ball.free = Math.max(0, ball.free - STEP);
      ball.x += ball.vx * STEP; ball.z += ball.vz * STEP; const slow = Math.exp(-STEP * 0.75); ball.vx *= slow; ball.vz *= slow;
      if (Math.abs(ball.z) > PITCH.w - 0.1) { ball.z = Math.sign(ball.z) * (PITCH.w - 0.1); ball.vz *= -0.7; }
      if (Math.abs(ball.x) > PITCH.l - 0.1) {
        if (Math.abs(ball.z) < PITCH.goal) { if (Math.abs(ball.x) > PITCH.l + 0.15) return this.goal(ball.x > 0 ? 0 : 1, now); }
        else { ball.x = Math.sign(ball.x) * (PITCH.l - 0.1); ball.vx *= -0.7; }
      }
    }
    // Whoever gets to a loose ball has it. Taking it off somebody depends on pressing for it and on luck.
    for (const m of this.men) {
      if (m === ball.by || m.busy > 0) continue;
      const d = far(m, ball), speed = Math.hypot(ball.vx, ball.vz);
      if (!ball.by) {
        if (ball.last === m && ball.free > 0) continue;
        const reach = m.keeper ? 1.05 : TOUCH;
        if (d < reach && (speed < 11 || this.random() < (m.keeper ? 0.3 : 0.12))) { this.take(m); break; }
      } else if (ball.by.team !== m.team && d < REACH) {
        const tries = m.user ? m.wants !== null && m.wants !== undefined : true;
        if (tries && this.random() < (m.user ? 0.55 : 0.05)) { ball.by.busy = 0.6; this.take(m); m.wants = null; break; }
        if (tries && m.user) m.busy = 0.45;
      }
    }
    for (const m of this.men) if (m !== ball.by) m.wants = null;
    return undefined;
  }
  take(m) { Object.assign(this.ball, { by: m, vx: 0, vz: 0 }); m.held = 0; m.wants = null; }
  kick(m, x, z, speed) { const { ball } = this, l = Math.hypot(x, z) || 1; Object.assign(ball, { by: null, last: m, free: 0.35, vx: x / l * speed, vz: z / l * speed }); m.wants = null; m.busy = 0.15; }
  shoot(m) {
    const goal = m.team ? -PITCH.l : PITCH.l, l = Math.hypot(m.fx, m.fz) || 1, along = Math.abs(goal - m.x) / Math.max(0.2, Math.abs(m.fx / l));
    // Looking roughly at the goal is enough: it goes to the side of it they're facing.
    const towards = Math.sign(goal) * m.fx > 0.25, spot = towards ? clamp(m.z + m.fz / l * along, -PITCH.goal + 0.35, PITCH.goal - 0.35) + (this.random() - 0.5) * (0.6 + Math.abs(goal - m.x) * 0.1) : 0;
    if (towards) this.kick(m, goal - m.x, spot - m.z, 19); else this.kick(m, m.fx, m.fz, 16);
  }
  give(m) {
    const l = Math.hypot(m.fx, m.fz) || 1, mates = this.men.filter(o => o !== m && o.team === m.team && !o.keeper);
    const best = mates.map(o => { const d = far(o, m) || 1; return [((o.x - m.x) * m.fx + (o.z - m.z) * m.fz) / d / l - d / 45, o, d]; }).sort((a, b) => b[0] - a[0])[0];
    if (!best) return this.kick(m, m.fx, m.fz, 11);
    const [, to, d] = best, speed = clamp(6 + d * 0.95, 8, 17), t = d / speed;
    return this.kick(m, to.x + (to.vx ?? 0) * t * 0.8 - m.x, to.z + (to.vz ?? 0) * t * 0.8 - m.z, speed);
  }
  goal(team, now) {
    const { last } = this.ball, own = last && last.team !== team;
    ++this.score[team]; if (last && !own) ++last.goals;
    this.goals.push({ team, by: last?.user ?? null, own: !!own, at: Math.round(MATCH - this.left) });
    this.phase = 'goal'; this.until = now + 2500; this.dirty = true; this.was = undefined; this.owed = 0;
  }
  finish(now) {
    this.left = 0; this.phase = 'over'; this.until = now + 20000; this.dirty = true;
    const [a, b] = this.score;
    for (const m of this.men) if (m.user) this.chips.played(m.user, 'football', a !== b && (a > b ? 0 : 1) === m.team);
  }

  /** A computer player picks the best of what it could do: shoot, pass, run on, press, or keep its place. */
  think(m) {
    const { ball } = this, way = m.team ? -1 : 1, goal = { x: way * PITCH.l, z: 0 }, holder = ball.by, ours = holder?.team === m.team;
    const to = (x, z, run = false) => { const dx = x - m.x, dz = z - m.z, d = Math.hypot(dx, dz); if (d < 0.25) { m.ix = m.iz = 0; } else { m.ix = dx / d; m.iz = dz / d; } m.run = run; };
    if (m.keeper) {
      const own = -way * PITCH.l;
      if (holder === m) { m.held = (m.held ?? 0) + STEP; to(own + way * 3, m.z); m.fx = way; if (m.held > 0.7) this.give(m); return; }
      const close = !holder && far(m, ball) < 3 && Math.abs(ball.x - own) < 3.4;
      if (close) return to(ball.x, ball.z, true);
      return to(own + way * 1.0, clamp(ball.z * 0.32, -PITCH.goal, PITCH.goal));
    }
    if (holder === m) {
      m.held = (m.held ?? 0) + STEP;
      const d = far(m, goal), foe = Math.min(...this.men.filter(o => o.team !== m.team && !o.keeper).map(o => far(o, m)));
      to(goal.x, m.z * 0.6 + Math.sin(this.left * 1.3 + m.place) * 2.5, foe > 2);
      if (d < 9 && this.random() < 0.05) m.wants = 'shoot';
      else if (foe < 1.8 && m.held > 0.4 && this.random() < 0.06) m.wants = 'pass';
      return undefined;
    }
    const mates = this.men.filter(o => o.team === m.team && !o.keeper && !o.user), nearest = mates.reduce((a, b) => far(b, ball) < far(a, ball) ? b : a);
    if (!ours && nearest === m) return to(ball.x + ball.vx * 0.3, ball.z + ball.vz * 0.3, far(m, ball) > 3);
    const place = PLACES[m.place], shift = ours ? 0.32 : -0.12;
    return to(way * clamp(place.x + shift, -0.8, 0.75) * PITCH.l * 0.8 + ball.x * 0.3, place.z * PITCH.w * 0.8 + ball.z * 0.2);
  }
  /** What moves, as few numbers as will do. */
  frame() { const r = v => Math.round(v * 100) / 100; return { b: [r(this.ball.x), r(this.ball.z), this.men.indexOf(this.ball.by)], m: this.men.map(m => [r(m.x), r(m.z), r(Math.atan2(m.fx, m.fz))]), l: Math.ceil(this.left), p: this.men.map(m => m.user ? r(m.puff) : 0) }; }
  view(user) { return { phase: this.phase, until: this.until, score: this.score, goals: this.goals, left: Math.ceil(this.left), pitch: PITCH, you: this.men.findIndex(m => m.user === user), men: this.men.map(m => ({ team: m.team, keeper: !!m.keeper, id: m.user })), seats: this.seats, frame: this.frame() }; }
}
