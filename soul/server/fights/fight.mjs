// One fight, by itself: who stands where, what lands, who falls and who wins. No clocks, no network and no chance in it,
// so the same presses always make the same fight. Pages only draw what comes out of here.
import { APART, BREAK, choose, DODGE, GETUP, HEALTH, LIES, LOCK, long, MOVES, PACE, RING, ROUND, SLIP, STAY, styleOf, TICK, WIND, WINS } from './rules.mjs';
export { TICK };
const { abs, atan2, cos, hypot, max, min, sin } = Math, clamp = (v, a, b) => min(b, max(a, v)), number = (v, a, b) => Number.isFinite(v) ? clamp(v, a, b) : 0;
const HITSIDE = { hook: -1, upper: 0, elbow: -1, chop: 0, liver: 0, overhand: 1, reverse: 0, backfist: -1, knife: 1, axe: 0, crescent: -1, compass: 1 }, MOST = 5;      // rounds, if some end level

/** The styles somebody brings, the one they start in, and which guarded moves of each they've learned (null for all). */
const knows = p => { const styles = (p.styles?.length ? p.styles : [p.style]).map(styleOf); return { styles, style: styles[0], open: p.open ?? null }; };
export class Fight {
  /** practice: nobody loses and the clock doesn't run. health: what the first of them starts with. */
  constructor({ players, seconds = ROUND, wins = WINS, practice = false, health = HEALTH }) { this.practice = practice; this.first = health;
    this.seconds = seconds; this.need = wins; this.now = 0; this.round = 1; this.phase = 'ready'; this.wait = 3; this.clock = seconds; this.winner = null; this.events = [];
    this.p = players.map((p, i) => ({ id: p.id, name: p.name, bot: !!p.bot, ...knows(p), taught: {}, i, wins: 0, line: { thrown: 0, landed: 0, blocked: 0, dealt: 0, downs: 0 }, k: 0, input: { x: 0, z: 0, guard: false } })); this.place();
  }
  of(id) { return this.p.find(p => p.id === id); }
  other(p) { return this.p[1 - p.i]; }
  place() { for (const p of this.p) Object.assign(p, { x: p.i ? 0.95 : -0.95, z: RING.at, a: p.i ? -Math.PI / 2 : Math.PI / 2, vx: 0, vz: 0, kx: 0, kz: 0, health: p.i ? HEALTH : this.first, wind: WIND, shake: 0, rest: 0, safe: 0, chain: 0, next: null, doing: '', t: 0, stay: 0, long: 0, high: false, side: 1, hard: 0, met: false, slip: 0, pressed: 0, hurts: false }); this.lock = null; }
  say(what, more) { this.events.push({ what, ...more }); }
  take() { const e = this.events; this.events = []; return e; }

  /** Which way somebody pushes, on the floor, and whether their guard is up. */
  input(id, { x, z, guard } = {}) { const p = this.of(id); if (!p) return; let a = number(x, -1, 1), b = number(z, -1, 1); const l = hypot(a, b); if (l > 1) { a /= l; b /= l; } p.input = { x: a, z: b, guard: guard === true }; }
  /** A button. It's kept for a moment if they can't yet, so a press a little early isn't lost. */
  act(id, what) { const p = this.of(id); if (p && ['punch', 'kick', 'heavy', 'dodge', 'switch'].includes(what)) p.next = { what, at: this.now }; }
  locked(p) { return !!this.lock && (this.lock.on === p || this.lock.in === p); }

  free(p) { return p.doing === '' || p.doing === 'guard'; }
  does(p, doing, more = {}) { p.doing = doing; p.t = 0; p.k = (p.k + 1) % 1000; p.met = false; Object.assign(p, more); }
  spend(p, much) { p.wind = max(0, p.wind - much); p.rest = 0.45; }

  step(dt = TICK) {
    this.now += dt;
    if (this.phase === 'over') return;
    if (this.phase !== 'live') {
      this.wait -= dt; for (const p of this.p) { p.t += dt; p.next = null; if (this.phase === 'after') this.slide(p, dt); }
      if (this.wait <= 0) { if (this.phase === 'ready') { this.phase = 'live'; this.say('go', { round: this.round }); } else this.follow(); }
      return;
    }
    if (this.practice) for (const p of this.p) { if (p.health < 40) p.health = HEALTH; } else this.clock = max(0, this.clock - dt);
    if (this.lock) { this.holding(dt); if (this.phase !== 'live') return; } else for (const p of this.p) this.live(p, dt);
    // Both are looked at before either is hurt, so two punches at once both land.
    const landed = this.lock ? [] : this.p.filter(p => this.lands(p)).map(p => [p, p.doing]); // A hit beats a hold, and of two holds neither takes.
    const hits = landed.filter(([, k]) => !MOVES[k].grab), grabs = landed.filter(([, k]) => MOVES[k].grab); for (const [p, kind] of hits) this.strike(p, this.other(p), kind); if (!hits.length && grabs.length === 1) this.seize(...grabs[0]); else if (grabs.length === 2) this.part();
    if (this.lock) return; this.apart();
    if (this.p.some(p => p.health <= 0)) this.done(); else if (this.clock <= 0) this.done();
  }
  live(p, dt) {
    const o = this.other(p), m = MOVES[p.doing]; p.t += dt; p.safe = max(0, p.safe - dt); p.shake = max(0, p.shake - 7 * dt); p.rest = max(0, p.rest - dt);
    if (p.next && this.now - p.next.at > 0.3) p.next = null;
    // What they were doing comes to an end.
    if (m ? p.t * 1000 >= long(p.doing) : p.doing === 'dodge' ? p.t >= DODGE.for : p.doing === 'hit' || p.doing === 'blocked' || p.doing === 'dazed' ? p.t >= p.long : false) this.rest(p);
    if (p.doing === 'down') { if (p.next && p.t > 0.66 && p.t < p.stay) { p.stay = p.t; p.next = null; } if (p.t >= p.stay + GETUP) { this.rest(p); p.safe = 0.4; } }
    if (this.free(p)) { if (p.input.guard !== (p.doing === 'guard')) { p.doing = p.input.guard ? 'guard' : ''; p.t = 0; } p.chain = 0; }
    // A move that met something may be followed at once by one that goes with it.
    const after = m && p.met && p.t * 1000 > m.wind + m.live + 25 ? p.doing : null;
    if (p.next && (this.free(p) || (after && !['dodge', 'switch'].includes(p.next.what)))) this.start(p, o, after);
    if (this.free(p) && p.rest <= 0) p.wind = min(WIND, p.wind + (p.doing === 'guard' ? 9 : 21) * dt);
    this.walk(p, o, dt); this.slide(p, dt);
  }
  rest(p) { p.doing = p.input.guard ? 'guard' : ''; p.t = 0; p.k = (p.k + 1) % 1000; p.met = false; }
  start(p, o, after) {
    const { what } = p.next;
    // Another of their styles, but not over and over in a blink.
    if (what === 'switch') { p.next = null; if (p.styles.length < 2 || this.now - (p.changed ?? -9) < 0.6) return; p.changed = this.now; p.style = p.styles[(p.styles.indexOf(p.style) + 1) % p.styles.length]; this.say('style', { id: p.id, style: p.style }); return; }
    if (what === 'dodge') {
      p.next = null; if (p.wind < DODGE.cost) { this.say('tired', { id: p.id }); return; }
      const { x, z } = p.input, on = x * sin(p.a) + z * cos(p.a), left = x * cos(p.a) - z * sin(p.a), still = hypot(x, z) < 0.3; this.spend(p, DODGE.cost);
      this.does(p, 'dodge', { side: still || (abs(on) > abs(left) && on < 0) ? 0 : left >= 0 ? 1 : -1 }); const k = still ? 1.5 : 3.1, bx = still ? -sin(p.a) : x, bz = still ? -cos(p.a) : z; p.vx = bx * k; p.vz = bz * k; return;
    }
    const kind = choose(what, p.input.guard, after, p.style, p.open?.[p.style] ?? (p.open ? [] : null)); if (!kind) { if (!after) p.next = null; return; }
    p.next = null; if (p.wind < MOVES[kind].cost) { this.say('tired', { id: p.id }); return; }
    this.spend(p, MOVES[kind].cost); p.line.thrown++; this.does(p, kind);
  }
  walk(p, o, dt) {
    const dx = o.x - p.x, dz = o.z - p.z, d = hypot(dx, dz) || 1, m = MOVES[p.doing]; let wx = 0, wz = 0, grip = 16;
    if (this.free(p)) { const { x, z } = p.input, on = (x * dx + z * dz) / d, pace = p.doing === 'guard' ? PACE.guard : on > 0.3 ? PACE.on : PACE.off; wx = x * pace; wz = z * pace; }
    else if (m && p.t * 1000 < m.wind && d > m.reach * 0.86) { const k = m.charge ?? 1.7; wx = dx / d * k; wz = dz / d * k; }      // a step in behind it
    else if (p.doing === 'dodge') grip = p.t < 0.22 ? 0 : 14;
    const k = 1 - Math.exp(-grip * dt); p.vx += (wx - p.vx) * k; p.vz += (wz - p.vz) * k;
    // They keep looking at each other, but nobody turns in the middle of a hit or on the floor.
    if (p.doing !== 'down' && !(m && p.t * 1000 > m.wind * 0.6)) { const to = atan2(dx, dz); p.a += clamp(atan2(sin(to - p.a), cos(to - p.a)), -9 * dt, 9 * dt); p.a = atan2(sin(p.a), cos(p.a)); }
  }
  slide(p, dt) { if (this.phase === 'after') p.vx = p.vz = 0; p.x += (p.vx + p.kx) * dt; p.z += (p.vz + p.kz) * dt; const k = Math.exp(-7 * dt); p.kx *= k; p.kz *= k; this.within(p); }
  within(p) { p.x = clamp(p.x, -RING.x, RING.x); p.z = clamp(p.z, RING.at - RING.z, RING.at + RING.z); }
  /** Two bodies don't stand in one place. Whoever has a wall behind them stays, and the other gives way. */
  apart() {
    const [a, b] = this.p; for (let n = 0; n < 2; ++n) { let dx = b.x - a.x, dz = b.z - a.z, d = hypot(dx, dz); if (d >= APART) return; if (d < 1e-4) { dx = 1; dz = 0; d = 1e-4; } const l = hypot(dx, dz), k = (APART - d) / 2 * (n ? 2 : 1); a.x -= dx / l * k; a.z -= dz / l * k; b.x += dx / l * k; b.z += dz / l * k; this.within(a); this.within(b); }
  }
  /** What landed, and in which style: this is what they learn from. */
  learns(p, kind) { const t = p.taught[p.style] ??= {}; t[kind] = (t[kind] ?? 0) + 1; }
  lands(p) {
    const m = MOVES[p.doing], o = this.other(p), t = p.t * 1000; if (!m || p.met || t < m.wind || t > m.wind + m.live) return false;
    const dx = o.x - p.x, dz = o.z - p.z, d = hypot(dx, dz); if (d > m.reach || (dx * sin(p.a) + dz * cos(p.a)) / (d || 1) < 0.72) return false;
    if (o.safe > 0 || o.doing === 'down' || (m.grab && o.doing === 'hit')) return false;
    if (o.doing === 'dodge' && o.t >= DODGE.safe[0] && o.t <= DODGE.safe[1]) { if (!p.slipped) this.say('slip', { id: o.id }); p.slipped = true; return false; }
    p.slipped = false; return true;
  }
  strike(p, o, kind) {
    const m = MOVES[kind], dx = o.x - p.x, dz = o.z - p.z, d = hypot(dx, dz) || 1, push = k => { o.kx = dx / d * m.push * k; o.kz = dz / d * m.push * k; }; p.met = true;
    if ((o.doing === 'guard' || o.doing === 'blocked') && !m.low) {      // a guard stops all but a sweep, for breath and a little health; it never finishes anybody
      const hurt = min(m.hurt * 0.14, max(0, o.health - 1)); o.health -= hurt; p.line.dealt += hurt; o.line.blocked++; this.spend(o, m.hurt * 1.5); push(0.75);
      if (o.wind <= 0) { this.does(o, 'dazed', { long: 1.15 }); this.say('broken', { id: o.id, by: p.id, move: kind }); } else { this.does(o, 'blocked', { long: 0.16 }); this.say('block', { id: o.id, by: p.id, move: kind }); }
      return;
    }
    const early = MOVES[o.doing] && o.t * 1000 < MOVES[o.doing].wind, hurt = m.hurt * (early ? 1.25 : 1) * max(0.5, 1 - o.chain * 0.13) * (o.doing === 'dazed' ? 1.15 : 1);
    o.health = max(0, o.health - hurt); o.shake += m.shake * (early ? 1.2 : 1); o.chain++; if (m.tire) this.spend(o, m.tire); p.line.landed++; this.learns(p, kind); p.line.dealt += hurt; o.next = null; push(1);
    const down = o.health <= 0 || o.shake >= 100; this.say('hit', { id: o.id, by: p.id, move: kind, hurt: Math.round(hurt), chain: o.chain, early: !!early, down });
    if (o.health <= 0) { this.does(o, 'out'); return; }
    if (down) { o.shake = 0; p.line.downs++; push(max(1, 3.4 / (m.push || 1))); this.does(o, 'down', { stay: STAY }); return; }
    const chain = o.chain; this.does(o, 'hit', { long: m.stun / 1000, high: m.high, side: HITSIDE[kind] ?? 1, hard: clamp(m.hurt / 14, 0.3, 1) }); o.chain = chain;
  }

  // Holding on to somebody ---------------------------------------------------------------------------------------
  /** They have hold of them. From here the two move as one until it's over. */
  seize(p, kind) {
    const o = this.other(p), { gap } = MOVES[kind].grab, sx = sin(p.a), sz = cos(p.a); p.met = true; for (const q of [p, o]) { q.vx = q.vz = q.kx = q.kz = 0; q.next = null; q.slip = 0; q.pressed = -1; q.hurts = false; }
    o.x = p.x + sx * gap; o.z = p.z + sz * gap; this.within(o); p.x = o.x - sx * gap; p.z = o.z - sz * gap; this.within(p); o.a = atan2(-sx, -sz);
    this.lock = { on: p, in: o, kind }; this.does(p, kind + LOCK.on, { long: MOVES[kind].grab.for }); this.does(o, kind + LOCK.in, { long: MOVES[kind].grab.for }); p.line.landed++; this.learns(p, kind); this.say('grab', { id: o.id, by: p.id, move: kind });
  }
  /** Both let go and are pushed apart. */
  part() { const [a, b] = this.p, dx = b.x - a.x, dz = b.z - a.z, d = hypot(dx, dz) || 1; this.lock = null; for (const [q, m] of [[a, -1], [b, 1]]) { this.does(q, 'blocked', { long: 0.3 }); q.kx = dx / d * 2.6 * m; q.kz = dz / d * 2.6 * m; q.next = null; q.safe = 0.35; } }
  holding(dt) {
    const { on: p, in: o, kind } = this.lock, { grab, hurt } = MOVES[kind], t = p.t + dt; p.t = o.t = t; p.next = null;
    // One press breaks it if it comes at once. A hold can be worked out of, press by press, but not faster than hands really go.
    if (o.next) { o.next = null; if (t < BREAK) { this.part(); this.say('break', { id: o.id, by: p.id }); return; } if (grab.hold && t > grab.from && t - o.pressed > 0.085) { o.pressed = t; o.slip += SLIP; } }
    if (!o.hurts && t >= grab.at) { o.hurts = true; const much = min(hurt, o.health); o.health -= much; p.line.dealt += much; this.say('hit', { id: o.id, by: p.id, move: kind, hurt: Math.round(much), chain: 1, early: false, down: !grab.hold }); }
    let over = t >= grab.for, free = false;
    if (grab.hold && t > grab.from && !over) { const much = min(grab.rate * dt, o.health); o.health -= much; p.line.dealt += much; o.slip = max(0, o.slip - 0.22 * dt); o.wind = max(0, o.wind - 6 * dt); free = o.slip >= 1; if (free || o.health <= 0) over = true; }
    if (!over) return;
    this.lock = null; if (grab.follow) { p.x += sin(p.a) * grab.follow; p.z += cos(p.a) * grab.follow; this.within(p); } if (free) { this.part(); this.say('free', { id: o.id, by: p.id }); return; }
    // They're left where they lie. Landing sideways turns which way their feet point.
    if (grab.across) { o.a = atan2(sin(o.a + Math.PI / 2), cos(o.a + Math.PI / 2)); o.x += sin(o.a) * LIES; o.z += cos(o.a) * LIES; this.within(o); }
    else if (!grab.stands) { const back = (grab.lays ?? 1.71) - LIES; o.x -= sin(o.a) * back; o.z -= cos(o.a) * back; this.within(o); }
    this.rest(p); p.next = null; p.line.downs += o.health > 0 ? 1 : 0; o.shake = 0; if (o.health <= 0) this.tapped = !!grab.hold; this.does(o, o.health <= 0 ? 'out' : 'down', { stay: STAY + 0.6 }); if (!grab.stands) o.t = 0.66;
    if (o.health <= 0) this.done();
  }

  // Rounds -------------------------------------------------------------------------------------------------------
  done() {
    const [a, b] = this.p, won = a.health === b.health ? null : a.health > b.health ? a : b, out = this.p.some(p => p.health <= 0);
    this.phase = 'after'; this.wait = 3.4; if (won) won.wins++; this.say('round', { id: won?.id ?? null, how: out ? this.tapped ? 'tap' : 'out' : 'time', round: this.round }); this.tapped = false;
    for (const p of this.p) { p.vx = p.vz = 0; if (p === won) { if (p.doing !== 'down') this.does(p, 'win'); } else if (p.health > 0) { if (p.doing !== 'down') this.does(p, 'lose'); } }
  }
  follow() {
    const [a, b] = this.p, first = this.p.find(p => p.wins >= this.need);
    if (first || this.round >= MOST) { this.finish(first ?? (a.wins === b.wins ? a.line.dealt === b.line.dealt ? null : a.line.dealt > b.line.dealt ? a : b : a.wins > b.wins ? a : b)); return; }
    this.round++; this.clock = this.seconds; this.phase = 'ready'; this.wait = 2; this.place(); for (const p of this.p) p.k = (p.k + 1) % 1000;
  }
  finish(won, how = 'rounds') { if (this.phase === 'over') return; this.phase = 'over'; this.winner = won?.id ?? null; this.how = how; }
  leave(id) { const p = this.of(id); if (p) this.finish(this.other(p), 'left'); }

  /** Everything a page needs to draw this moment, and no more. */
  picture() {
    const r = (v, n = 100) => Math.round(v * n) / n;
    return { n: Math.round(this.now * 1000), phase: this.phase, wait: r(max(0, this.wait), 10), clock: r(this.clock, 10), round: this.round, wins: this.p.map(p => p.wins),
      p: this.p.map(p => [p.id, r(p.x, 1000), r(p.z, 1000), r(p.a), r(p.health, 10), Math.round(p.wind), p.doing, Math.round(p.t * 1000), p.k, p.doing === 'down' ? r(p.stay) : r(p.long), p.high ? 1 : 0, p.side, r(p.hard), p.met ? 1 : 0, p.style]) };
  }
}
