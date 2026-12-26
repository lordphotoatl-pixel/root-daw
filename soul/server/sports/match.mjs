// One game of basketball, played entirely here. Programs send what someone wants to do; this decides what happens.
// It knows nothing about networks or accounts, so a test can play a whole game in a moment.
import { COURT, SHOTS, RISE, LEAP, dunkReach, dunksOf, judge, isThree } from './rules.mjs';

/** How far, in milliseconds, a player's own clock may differ from when their messages came. */
export const TRUST = 150;
export const TICK = 1 / 30;
/** A shot button that's only tapped, in milliseconds, is a fake: the shoulders go up and the ball stays. */
export const TAP = 170;
const G = 9.8, BODY = 0.34, REACH = 2.3;
const clamp = (v, low, high) => Math.min(high, Math.max(low, v));
const between = (a, b) => Math.hypot(a.x - b.x, a.z - b.z);
const line = () => ({ points: 0, assists: 0, rebounds: 0, steals: 0, blocks: 0, turnovers: 0, made: 0, tried: 0, threes: 0, threesTried: 0, greens: 0, layups: 0, dunks: 0, oops: 0, lobs: 0, shakes: 0, stepbacks: 0, contested: 0, stops: 0 });

/** Dribble moves: how long, how fast sideways and forwards, what they cost, and how hard they are to stay with. */
export const MOVES = {
  crossover: { time: 0.32, side: 4.4, ahead: 1.6, cost: 5, shake: 0.16 }, behind: { time: 0.36, side: 3.9, ahead: 1.9, cost: 5, shake: 0.17 }, spin: { time: 0.5, side: 3.0, ahead: 3.4, cost: 8, shake: 0.24 },
  stepback: { time: 0.38, side: 0, ahead: -5.0, cost: 8, shake: 0.2 }, hesitation: { time: 0.34, side: 0, ahead: 0.5, cost: 3, shake: 0.14 } };

export class Match {
  /** mode: 'game' keeps score with one ball; 'free' gives everyone a ball and keeps nothing; 'turns' passes one ball round. */
  constructor({ court = 'half', mode = 'game', target = 0, seconds = 300, shotClock = court === 'half' ? 18 : 24, players = [], random = Math.random }) {
    Object.assign(this, { court, mode, target, seconds, shotClock, random });
    this.now = 0; this.clock = seconds; this.shotLeft = shotClock; this.score = [0, 0]; this.period = 1; this.phase = 'live'; this.wait = 0; this.offense = 0; this.mustClear = false; this.winner = null; this.events = [];
    this.players = new Map(); this.balls = [];
    this.open = mode !== 'game'; this.turn = null;      // open: nobody guards anybody. turn: in 'turns', who the one ball belongs to.
    if (mode !== 'free') this.balls.push(this.newBall());
    for (const p of players) this.add(p);
    if (mode === 'game') { this.offense = random() < 0.5 ? 0 : 1; this.line_up(this.offense, 3); }
  }
  newBall() { return { id: this.balls.length, state: 'loose', holder: null, x: 8, y: 1, z: 0, vx: 0, vy: 0, vz: 0, t: 0, T: 0, last: null, passer: null, passedAt: -1e9, idle: 0 }; }
  add({ id, name = '', team = 0, attrs, perks = {}, bot = false }) {
    const p = { id, name, team, attrs, perks, bot, x: 6 + this.random() * 3, z: (this.random() - 0.5) * 8, y: 0, vy: 0, vx: 0, vz: 0, a: Math.PI / 2, want: { x: 0, z: 0, sprint: false, guard: false }, energy: 100, wind: 100, ball: null, act: null, stun: 0, cool: { steal: 0, jump: 0, catch: 0 }, combo: 0, lastMove: null, lastMoveAt: -1e9, line: line(), active: 0, touchedAt: 0 };
    this.players.set(id, p);
    if (this.mode === 'free') { const ball = this.newBall(); ball.id = Math.max(-1, ...this.balls.map(b => b.id)) + 1; this.balls.push(ball); this.hold(p, ball); }
    return p;
  }
  remove(id) {
    const p = this.players.get(id);
    if (!p) return;
    if (this.mode === 'free') this.balls = this.balls.filter(b => b !== p.ball).slice(0, Math.max(0, this.players.size - 1));
    else if (p.ball) this.drop(p);
    this.players.delete(id);
  }
  say(what, more = {}) { this.events.push({ what, ...more }); }
  /** What happened since the last time this was asked. */
  take() { const e = this.events; this.events = []; return e; }
  hoop(p) { return { x: this.court === 'half' || p.team === 0 ? COURT.hoopX : -COURT.hoopX, z: 0 }; }
  foes(p) { return [...this.players.values()].filter(o => o.team !== p.team); }
  mates(p) { return [...this.players.values()].filter(o => o.team === p.team && o !== p); }

  // What people ask for ------------------------------------------------------------------------------------------
  input(id, want) {
    const p = this.players.get(id);
    if (!p) return;
    const number = v => Number.isFinite(v) ? clamp(v, -1, 1) : 0, x = number(want.x), z = number(want.z), long = Math.max(1, Math.hypot(x, z));
    // Only a change counts as being there: holding one key down doesn't.
    if (Math.abs(x / long - p.want.x) + Math.abs(z / long - p.want.z) > 0.15) this.touched(p);
    p.want = { x: x / long, z: z / long, sprint: want.sprint === true, guard: want.guard === true };
  }
  touched(p) { p.active += clamp((this.now - p.touchedAt) / 1000, 0, 5); p.touchedAt = this.now; }
  /** at: when it arrived, on this game's clock. held: how long the button was down by their own clock, for shots. */
  act(id, what, { at = this.now, held, side = 1, kind, x, z } = {}) {
    const p = this.players.get(id);
    if (!p || this.phase !== 'live' || p.stun > 0) return false;
    this.touched(p);
    switch (what) {
      case 'shoot': return this.windUp(p, at, held);
      case 'release': return this.release(p, at, held);
      case 'move': return this.dribble(p, kind, side < 0 ? -1 : 1);
      case 'pass': return this.pass(p, x, z, false);
      case 'lob': return this.pass(p, x, z, true);
      case 'steal': return this.steal(p);
      case 'jump': return this.jump(p);
      default: return false;
    }
  }

  jump(p) {
    if (p.ball || p.y > 0 || p.cool.jump > 0 || p.act) return false;
    this.leap(p); p.cool.jump = 0.75; this.spend(p, 5);
    this.say('jump', { id: p.id });
    return true;
  }
  leap(p) { p.vy = (2.5 + p.attrs.jumping * 0.018) * (0.8 + 0.2 * p.energy / 100); p.y = 0.001; }
  spend(p, cost) { p.energy = Math.max(0, p.energy - cost * (1.15 - p.attrs.stamina * 0.006) * (1 - (p.perks.energy ?? 0))); }

  windUp(p, at, held) {
    const lob = this.balls.find(b => b.state === 'lob' && b.to === p.id);
    if (lob) return this.goUp(p, lob, at, held);
    if (!p.ball || p.y > 0 || p.act?.shot) return false;
    if (this.mustClear) { this.say('clear', { id: p.id }); return false; }
    const hoop = this.hoop(p), d = between(p, hoop), toward = d > 0.1 ? (p.vx * (hoop.x - p.x) + p.vz * (hoop.z - p.z)) / d : 0;
    const s = Math.sign(hoop.x), behind = (p.x - hoop.x) * s > 0.1, near = this.open ? 9 : Math.min(9, ...this.foes(p).filter(f => f.stun <= 0).map(f => between(f, p)));
    // Sprinting at the rim is a dunk for anybody. Training lets people take off from further out, do more with it, and go up from standing.
    const running = toward > 1.6 && d < dunkReach(p.attrs.jumping), standing = !running && d < 1.5 && p.attrs.jumping >= 45;
    const shot = p.want.sprint && (running || standing) && d > 0.3 && !behind && p.energy > 10 ? 'dunk' : d < 2.9 ? 'layup' : 'jump';
    const across = Math.abs(p.z) > Math.abs(hoop.x - p.x) * 1.6, dunks = shot === 'dunk' && dunksOf(p.attrs.jumping, { room: near > 1.7, side: across, standing });
    const style = dunks ? dunks[Math.floor(this.random() * dunks.length)] : shot === 'layup' ? behind || (across && d < 1.8) ? 'reverse' : near < 1.7 && toward > 1.6 ? 'scoop' : toward > 1.6 ? 'finger' : 'power' : '';
    // The meter's speed differs a little every time, so it has to be watched and can't be learnt by heart.
    const ideal = Math.round(SHOTS[shot].ideal * (0.9 + this.random() * 0.2) + (p.act?.name === 'stepback' ? 40 : 0));
    p.act = { shot, at, began: this.now, ideal, style, hand: p.z * s < -0.5 ? -1 : 1, to: shot === 'jump' ? null : this.atRim(p, hoop, shot === 'dunk' ? 0.46 : 0.62), from: { x: p.x, z: p.z }, stepback: this.now - p.lastMoveAt < 900 && p.lastMove === 'stepback', jumped: false };
    p.a = Math.atan2(hoop.x - p.x, hoop.z - p.z);
    p.vx = p.vz = 0;
    this.say('windup', { id: p.id, shot, ideal, style });
    return true;
  }
  /** Where to be when the ball goes in: in front of the rim, on the side they come from. */
  atRim(p, hoop, far) { const s = Math.sign(hoop.x), x = Math.min(-0.001, (p.x - hoop.x) * s), l = Math.hypot(x, p.z) || 1; return { x: hoop.x + x / l * far * s, z: p.z / l * far }; }
  /** Going up for a lob. The moment to press is the moment to jump, a little before the ball gets there. */
  goUp(p, lob, at, held) {
    if (lob.finish || p.y > 0) return false;
    const measured = at - lob.thrown, time = Number.isFinite(held) ? clamp(held, measured - TRUST, measured + TRUST) : measured, off = time - (lob.due - lob.thrown - LEAP * 1000), hoop = this.hoop(p);
    lob.finish = { off, ...judge('oop', 0, p, this.contest(p).most, off, this.random) }; p.line.tried++; this.spend(p, 6);
    p.act = { shot: 'oop', style: 'oop', hand: 1, at, began: this.now, ideal: Math.max(50, lob.due - this.now), to: this.atRim(p, hoop, 0.46), jumped: false };
    this.say('shot', { id: p.id, shot: 'oop', grade: lob.finish.grade, off: Math.round(off), green: Math.round(lob.finish.green), contest: 0 });
    return true;
  }
  /** How much someone is in the way of a shot, from 0 to 1, and who. */
  contest(p) {
    const hoop = this.hoop(p), ahead = Math.atan2(hoop.x - p.x, hoop.z - p.z);
    let most = 0, by = null;
    if (this.open) return { most, by };
    for (const o of this.foes(p)) {
      const d = between(p, o);
      if (d > 1.9 || o.stun > 0) continue;
      const front = Math.cos(Math.atan2(o.x - p.x, o.z - p.z) - ahead), hands = o.y > 0.05 ? 1 : o.want.guard ? 0.75 : 0.42;
      const much = clamp((1.95 - d) / 1.35, 0, 1) * hands * clamp(0.55 + front * 0.6, 0, 1) * (1 + (o.perks.contest ?? 0));
      if (much > most) { most = Math.min(1, much); by = o; }
    }
    return { most, by };
  }
  release(p, at, held) {
    const { act } = p;
    if (!act?.shot || !p.ball || act.let) return false;
    // Their own clock is steadier than the line, but it's believed only as far as the line could have been off.
    // Messages don't take equally long, so somebody's own clock is believed as far as an ordinary hiccup on the line reaches, and no further.
    const measured = at - act.at, time = Number.isFinite(held) ? clamp(held, measured - TRUST, measured + TRUST) : measured, off = time - act.ideal;
    if (time < TAP && act.shot !== 'dunk' && !act.jumped) { p.act = { name: 'fake', left: 0.3 }; this.spend(p, 2); this.say('fake', { id: p.id }); return true; }
    const hoop = this.hoop(p), d = between(p, hoop), { most, by } = this.contest(p), result = judge(act.shot, d, p, most, off, this.random), three = act.shot === 'jump' && isThree(p.x, p.z, hoop.x), ball = p.ball;
    p.line.tried++; if (three) p.line.threesTried++;
    if (result.grade === 'green' && act.shot === 'jump') p.line.greens++;
    this.spend(p, act.shot === 'jump' ? 4 : act.shot === 'dunk' ? 9 : 7);
    const shot = { kind: act.shot, style: act.style, made: result.made, three, d, x: p.x, z: p.z, from: act.from, stepback: act.stepback, contest: most, contestedBy: by?.id ?? null, off, grade: result.grade };
    this.say('shot', { id: p.id, shot: act.shot, grade: result.grade, off: Math.round(off), green: Math.round(result.green), contest: Math.round(most * 100) / 100 });
    // A dunk is decided by the timing and happens at the rim.
    if (act.shot === 'dunk') { act.let = shot; if (this.now >= act.began + act.ideal) this.slam(p); return true; }
    p.act = null; p.ball = null; p.cool.catch = 0.45;
    const T = act.shot === 'jump' ? 0.55 + d * 0.06 : 0.42, y = REACH + 0.1 + p.y;
    Object.assign(ball, { state: 'shot', holder: null, x: p.x, y, z: p.z, t: 0, T, vx: (hoop.x - p.x) / T, vz: (hoop.z - p.z) / T, vy: (COURT.hoopY - y + 0.5 * G * T * T) / T, by: p.id, last: p.team, idle: 0, shot });
    return true;
  }
  /** The hand meets the rim. */
  slam(p) {
    const { act, ball } = p, hoop = this.hoop(p), s = Math.sign(hoop.x), shot = act.let;
    p.ball = null; p.cool.catch = 0.7; p.y = RISE; p.vx = p.vz = p.vy = 0;
    Object.assign(ball, { state: 'shot', holder: null, x: hoop.x, y: COURT.hoopY + 0.12, z: 0, vx: 0, vz: 0, vy: 0, t: 0, T: 0, by: p.id, last: p.team, idle: 0, shot });
    const { hand } = act, near = this.mode === 'game' ? this.foes(p).filter(o => o.stun <= 0 && between(o, p) < 1.15) : [], wall = near.find(o => o.y > 0.15);
    // Somebody up there too meets it, or gets dunked on.
    if (wall && this.random() < 0.42 + (wall.attrs.strength + wall.attrs.jumping - p.attrs.strength - p.attrs.jumping) * 0.002 + (wall.perks.block ?? 0)) { p.act = { name: 'land', left: 0.6, hand, style: act.style }; this.block(wall, ball); return; }
    if (!shot.made) {
      // Off the back of the rim and a long way up.
      p.act = { name: 'land', left: 0.6, hand, style: act.style };
      Object.assign(ball, { state: 'loose', y: COURT.hoopY + 0.2, vx: -s * (1.6 + this.random() * 1.8), vz: (this.random() - 0.5) * 3, vy: 3.4 + this.random() * 1.2 });
      const by = shot.contestedBy && this.players.get(shot.contestedBy); if (by) by.line.stops++;
      this.say('miss', { id: p.id, shot: 'dunk' }); this.onShot?.({ id: p.id, ...shot }); return;
    }
    this.dunkedOn(p, near); this.hang(p, hand, act.style); this.count(ball);
  }
  hang(p, hand, style) { p.act = { name: 'hang', left: 0.32, more: 0.85, hand, style }; p.y = RISE; p.vx = p.vz = p.vy = 0; }
  dunkedOn(p, near) { for (const o of near) if (this.random() < (o.y > 0.05 ? 0.6 : o.want.guard && between(o, p) < 0.8 ? 0.25 : 0)) { Object.assign(o, { stun: 1.15, down: true, act: null, y: 0, vy: 0, vx: 0, vz: 0 }); this.say('poster', { id: p.id, on: o.id }); } }
  block(o, ball) {
    const p = this.players.get(ball.by), a = o.a + (this.random() - 0.5) * 1.4, push = 2 + this.random() * 2.5;
    o.line.blocks++;
    Object.assign(ball, { state: 'loose', vx: Math.sin(a) * push, vz: Math.cos(a) * push, vy: 1.5, last: o.team, idle: 0 });
    this.say('block', { id: o.id, on: p?.id });
    this.onShot?.({ id: ball.by, made: false, blocked: true, ...ball.shot });
  }

  dribble(p, kind, side) {
    const move = Object.hasOwn(MOVES, kind) ? MOVES[kind] : null;
    if (!move || !p.ball || p.act || p.y > 0 || p.energy < move.cost) return false;
    const chained = this.now - p.lastMoveAt < 900, same = chained && p.lastMove === kind;
    p.combo = chained && !same ? Math.min(3, p.combo + 1) : 0;
    p.lastMove = kind; p.lastMoveAt = this.now; p.act = { name: kind, side, left: move.time };
    this.spend(p, move.cost);
    const fx = Math.sin(p.a), fz = Math.cos(p.a);
    p.vx = fx * move.ahead + fz * side * move.side; p.vz = fz * move.ahead - fx * side * move.side;
    this.say('move', { id: p.id, kind, side, combo: p.combo });
    if (this.open) return true;
    const o = this.foes(p).filter(f => f.stun <= 0 && between(f, p) < 2.1).sort((a, b) => between(a, p) - between(b, p))[0];
    if (!o) return true;
    // Someone leaning the other way is the one who gets caught.
    const leaning = -(o.vx * fz - o.vz * fx) * side > 1.2;
    const chance = move.shake + (p.attrs.agility - o.attrs.agility) * 0.003 + p.combo * 0.07 + (leaning ? 0.18 : 0) - (o.want.guard ? 0.06 : 0) - (same ? 0.12 : 0) - (100 - p.energy) * 0.001 + (p.perks.handle ?? 0);
    if (this.random() < chance) { o.stun = 0.45 + p.combo * 0.12; p.line.shakes++; this.say('shaken', { id: o.id, by: p.id }); }
    return true;
  }
  pass(p, x, z, high) {
    if (!p.ball || this.open || p.act?.shot) return false;
    const mates = this.mates(p);
    if (!mates.length) return false;
    const aim = Number.isFinite(x) && Number.isFinite(z) && Math.hypot(x, z) > 0.1 ? Math.atan2(x, z) : p.a, hoop = this.hoop(p);
    const best = mates.map(m => [Math.cos(Math.atan2(m.x - p.x, m.z - p.z) - aim) - between(m, p) * 0.02 - (high ? between(m, hoop) * 0.15 : 0), m]).sort((a, b) => b[0] - a[0])[0][1];
    const ball = p.ball, y = 1.35 + p.y;
    p.ball = null; p.act = null; p.cool.catch = 0.5;
    if (high && between(best, hoop) < 5.5 && !this.mustClear) {
      const T = 1.05, tx = hoop.x - Math.sign(hoop.x) * 0.45, tz = 0, ty = 3.3;
      Object.assign(ball, { state: 'lob', holder: null, x: p.x, y, z: p.z, t: 0, T, vx: (tx - p.x) / T, vz: (tz - p.z) / T, vy: (ty - y + 0.5 * G * T * T) / T, to: best.id, by: p.id, last: p.team, thrown: this.now, due: this.now + T * 1000, finish: null, tried: new Set() });
      this.say('lob', { id: p.id, to: best.id, due: Math.round((T - LEAP) * 1000) });
      return true;
    }
    const speed = 11.5 * (1 + (p.perks.pass ?? 0)), far = between(best, p), T = Math.max(0.12, far / speed), tx = best.x + best.vx * T * 0.8, tz = best.z + best.vz * T * 0.8;
    Object.assign(ball, { state: 'pass', holder: null, x: p.x, y, z: p.z, t: 0, T, vx: (tx - p.x) / T, vz: (tz - p.z) / T, vy: 0.5 * G * T, to: best.id, by: p.id, last: p.team, tried: new Set() });
    this.say('pass', { id: p.id, to: best.id });
    return true;
  }
  steal(p) {
    if (p.ball || p.cool.steal > 0 || p.y > 0 || this.open) return false;
    p.cool.steal = 0.8; this.spend(p, 4);
    const o = this.foes(p).find(f => f.ball && between(f, p) < 1.25);
    this.say('reach', { id: p.id });
    if (!o) return true;
    // The ball's easiest to get at while it's changing hands, and hardest from behind the body.
    const facing = Math.cos(Math.atan2(p.x - o.x, p.z - o.z) - o.a), chance = 0.1 + (o.act?.name ? 0.16 : 0) + facing * 0.08 + (p.attrs.agility - o.attrs.agility) * 0.003 + (100 - o.energy) * 0.001 + (p.perks.steal ?? 0);
    if (!o.act?.shot && this.random() < chance) {
      const { ball } = o;
      o.line.turnovers++; o.act = null; p.line.steals++;
      this.hold(p, ball, 'steal'); this.say('steal', { id: p.id, from: o.id });
    } else p.stun = 0.35;
    return true;
  }

  // Who has the ball ---------------------------------------------------------------------------------------------
  hold(p, ball, how) {
    const before = [...this.players.values()].find(o => o.ball === ball);
    if (before) { before.ball = null; before.cool.catch = 0.6; }
    const { by, last } = ball;
    Object.assign(ball, { state: 'held', holder: p.id, last: p.team, idle: 0, shot: null });
    if (how === 'pass') { ball.passer = by; ball.passedAt = this.now; } else ball.passer = null;
    p.ball = ball;
    if (this.mode !== 'game') return;
    if (how === 'rebound') { p.line.rebounds++; this.say('rebound', { id: p.id, own: last === p.team }); if (p.team === this.offense) this.shotLeft = Math.max(this.shotLeft, Math.min(14, this.shotClock)); }
    if (p.team !== this.offense) { this.offense = p.team; this.shotLeft = this.shotClock; this.mustClear = this.court === 'half'; }
  }
  drop(p) { const { ball } = p; if (!ball) return; p.ball = null; Object.assign(ball, { state: 'loose', holder: null, x: p.x, y: 1, z: p.z, vx: p.vx, vy: 1, vz: p.vz, last: p.team, shot: null }); }
  /** Everyone to their places, with the ball at the top. */
  line_up(team, wait) {
    this.phase = 'ready'; this.wait = wait; this.offense = team; this.shotLeft = this.shotClock; this.mustClear = false;
    const [ball] = this.balls, own = [...this.players.values()].filter(p => p.team === team), other = [...this.players.values()].filter(p => p.team !== team);
    const hoop = this.hoop({ team }), s = Math.sign(hoop.x), spots = [[8, 0], [6.4, 5.2], [6.4, -5.2], [1.8, 6.7], [1.8, -6.7]];
    for (const p of this.players.values()) Object.assign(p, { ball: null, act: null, stun: 0, down: false, y: 0, vy: 0, vx: 0, vz: 0, combo: 0 });
    own.forEach((p, i) => { const [ox, z] = spots[i % 5]; p.x = hoop.x - s * ox; p.z = z; p.a = Math.atan2(hoop.x - p.x, -p.z); });
    other.forEach((p, i) => { const [ox, z] = spots[i % 5], x = hoop.x - s * ox, d = Math.hypot(hoop.x - x, z); p.x = x + (hoop.x - x) / d * 1.6; p.z = z - z / d * 1.6; p.a = Math.atan2(x - p.x, z - p.z); });
    Object.assign(ball, { state: 'loose', holder: null, shot: null, passer: null, to: null });
    if (own[0]) this.hold(own[0], ball);
  }

  // Time passing -------------------------------------------------------------------------------------------------
  step(dt = TICK) {
    if (this.phase === 'over') return;
    this.now += dt * 1000;
    if (this.phase === 'after') {      // it went in: the play finishes, people land and celebrate, and then it goes on
      this.wait -= dt; for (const p of this.players.values()) this.walk(p, dt); this.spread(); this.fly(this.balls[0], dt);
      if (this.wait > 0) return undefined;
      const { over, team } = this.next; this.next = null;
      return over !== null ? this.finish(over) : this.clock === 0 ? this.ring() : this.line_up(team, 1.1);
    }
    if (this.phase === 'ready') { this.wait -= dt; if (this.wait > 0) return; this.phase = 'live'; this.say('live', { offense: this.offense }); }
    if (this.mode === 'game') {
      this.clock = Math.max(0, this.clock - dt);
      const flying = this.balls.some(b => b.state === 'shot');
      if (this.balls[0].state === 'held' || this.balls[0].state === 'pass') this.shotLeft -= dt;
      if (this.clock === 0 && !flying) return this.ring();
      if (this.shotLeft <= 0 && !flying) { const holder = this.players.get(this.balls[0].holder); if (holder) holder.line.turnovers++; this.say('shot clock', { team: this.offense }); return this.line_up(1 - this.offense, 1.6); }
    }
    for (const p of this.players.values()) this.walk(p, dt);
    this.spread();
    for (const ball of this.balls) { this.fly(ball, dt); if (this.phase !== 'live') return undefined; }
    return undefined;
  }
  ring() {
    if (this.score[0] === this.score[1]) { this.period++; this.clock = 60; this.say('overtime', { period: this.period }); return this.line_up(1 - this.offense, 2.5); }
    return this.finish(this.score[0] > this.score[1] ? 0 : 1);
  }
  finish(winner, why = 'score') { if (this.phase === 'over') return; this.phase = 'over'; this.winner = winner; this.say('over', { winner, why, score: [...this.score] }); }

  walk(p, dt) {
    const { attrs, act } = p;
    for (const k of Object.keys(p.cool)) p.cool[k] = Math.max(0, p.cool[k] - dt);
    p.stun = Math.max(0, p.stun - dt); if (!p.stun) p.down = false;
    if (act?.name === 'hang') { if (p.want.sprint && act.more > 0) act.more -= dt; else if ((act.left -= dt) <= 0) p.act = { name: 'land', left: 0.62, hand: act.hand, style: act.style }; }      // sprint held: stay up there
    else if (act?.name && (act.left -= dt) <= 0) p.act = null;
    if (act?.shot) {
      const passed = this.now - act.began, left = (act.ideal - passed) / 1000, rim = act.shot === 'dunk' || act.shot === 'oop', up = rim ? LEAP : (2.5 + attrs.jumping * 0.018) / G;
      if (!act.jumped && left <= up) { act.jumped = true; if (rim) { const T = Math.max(0.06, left); p.vy = RISE / T + G * T / 2; p.y = 0.001; } else this.leap(p); }
      // Steps are fitted to the moment, so feet, hand and rim meet whatever happened on the way.
      if (act.to && left > 0) { const T = Math.max(dt, left), vx = (act.to.x - p.x) / T, vz = (act.to.z - p.z) / T, k = Math.min(1, 7.8 / (Math.hypot(vx, vz) || 1)); p.vx = vx * k; p.vz = vz * k; }
      if (rim && left <= 0) { p.vx = p.vz = p.vy = 0; p.y = RISE; if (act.let) this.slam(p); }
      if (passed > act.ideal + (rim ? 230 : 380)) { if (act.shot === 'oop') p.act = { name: 'land', left: 0.6, hand: 1 }; else this.release(p, act.at + passed); }
    }
    // Whoever a lob is on its way to runs under it, unless they push somewhere else.
    const lob = !p.act && this.balls.find(b => b.state === 'lob' && b.to === p.id && !b.finish), want = lob ? this.under(p) : p.want;
    const running = want.sprint && p.energy > 3 && Math.hypot(want.x, want.z) > 0.3, tired = 0.8 + 0.2 * p.energy / 100;
    if (!p.act && p.y === 0) {
      let top = (3.3 + attrs.speed * 0.021) * (running ? 1.36 : 1) * tired;
      if (p.ball) top *= 0.93;
      if (want.guard) top *= 0.86;
      if (p.stun > 0) top *= 0.2;
      const grip = (15 + attrs.agility * 0.13) * (want.guard ? 1.25 : 1) * dt, dx = want.x * top - p.vx, dz = want.z * top - p.vz, d = Math.hypot(dx, dz);
      if (d > grip) { p.vx += dx / d * grip; p.vz += dz / d * grip; } else { p.vx = want.x * top; p.vz = want.z * top; }
      // On defence people face the ball; otherwise the way they're going.
      const holder = want.guard && this.foes(p).find(o => o.ball), to = holder ? Math.atan2(holder.x - p.x, holder.z - p.z) : Math.hypot(p.vx, p.vz) > 0.4 ? Math.atan2(p.vx, p.vz) : p.a;
      let turn = (to - p.a) % (Math.PI * 2); if (turn > Math.PI) turn -= Math.PI * 2; if (turn < -Math.PI) turn += Math.PI * 2;
      p.a += turn * Math.min(1, dt * (9 + attrs.agility * 0.05));
    }
    p.x += p.vx * dt; p.z += p.vz * dt;
    if (p.y > 0 && p.act?.name !== 'hang' && !(p.act?.shot && p.vy === 0 && p.y === RISE)) { p.y += p.vy * dt; p.vy -= G * dt; if (p.y <= 0) { p.y = 0; p.vy = 0; } }
    // Out of breath comes back quickly; tired legs only between games.
    if (running) { this.spend(p, 9 * dt); p.wind = Math.max(55, p.wind - dt * (0.32 - attrs.stamina * 0.0022)); } else p.energy = Math.min(p.wind, p.energy + (4.5 + attrs.stamina * 0.05) * dt);
    this.keepIn(p);
    if (p.ball) { Object.assign(p.ball, { x: p.x + Math.sin(p.a) * 0.38, z: p.z + Math.cos(p.a) * 0.38, y: p.act?.shot ? 2 + p.y : 0.95 }); if (this.mustClear && isThree(p.x, p.z, this.hoop(p).x)) { this.mustClear = false; this.say('cleared', { id: p.id }); } }
  }
  under(p) {
    const to = this.atRim(p, this.hoop(p), 1.5), x = to.x - p.x, z = to.z - p.z, d = Math.hypot(x, z), { want } = p;
    if (want.x * x + want.z * z < -0.2 * d) return want;
    return d < 0.25 ? { ...want, x: 0, z: 0 } : { x: x / d, z: z / d, sprint: true, guard: false };
  }
  keepIn(p) { p.x = clamp(p.x, this.court === 'half' ? 0.4 : -COURT.half + 0.3, COURT.half - 0.3); p.z = clamp(p.z, -COURT.side + 0.3, COURT.side - 0.3); }
  /** Nobody walks through anybody. The stronger one gives way less. */
  spread() {
    if (this.open) return;
    const all = [...this.players.values()];
    for (let i = 0; i < all.length; ++i) for (let k = i + 1; k < all.length; ++k) {
      const a = all[i], b = all[k], d = between(a, b), much = BODY * 2 - d;
      if (much <= 0 || Math.abs(a.y - b.y) > 1) continue;
      const nx = d > 0.001 ? (a.x - b.x) / d : 1, nz = d > 0.001 ? (a.z - b.z) / d : 0, up = q => q.y > 0.3 && (q.act?.to || q.act?.name === 'hang'), share = up(a) ? 0 : up(b) ? 1 : clamp(0.5 + (b.attrs.strength - a.attrs.strength) * 0.004, 0.15, 0.85);
      a.x += nx * much * share; a.z += nz * much * share; b.x -= nx * much * (1 - share); b.z -= nz * much * (1 - share);
      this.keepIn(a); this.keepIn(b);
    }
  }
  fly(ball, dt) {
    if (ball.state === 'held') return;
    ball.t += dt;
    ball.x += ball.vx * dt; ball.z += ball.vz * dt; ball.y += ball.vy * dt - 0.5 * G * dt * dt; ball.vy -= G * dt;
    if (ball.state === 'shot') return this.shotFlies(ball);
    if (ball.state === 'pass' || ball.state === 'lob') {
      for (const p of this.players.values()) {
        if (p.id === ball.by || p.cool.catch > 0 || p.stun > 0 || Math.hypot(p.x - ball.x, p.z - ball.z) > (p.id === ball.to ? 0.85 : 0.6) || ball.y > REACH + p.y) continue;
        if (p.team === ball.last) { if (ball.state === 'pass') return this.hold(p, ball, 'pass'); continue; }
        if (ball.tried.has(p.id)) continue;
        ball.tried.add(p.id);
        if (this.random() < 0.3 + p.attrs.agility * 0.003 + (p.want.guard ? 0.1 : 0) + (p.perks.steal ?? 0)) { const from = this.players.get(ball.by); if (from) from.line.turnovers++; p.line.steals++; this.say('steal', { id: p.id, from: ball.by }); return this.hold(p, ball, 'steal'); }
      }
      if (ball.state === 'lob' && this.now >= ball.due) return this.oop(ball);
      if (ball.state === 'pass' && ball.t > ball.T + 0.35) ball.state = 'loose';
      return undefined;
    }
    return this.bounce(ball, dt);
  }
  oop(ball) {
    const p = this.players.get(ball.to), hoop = p && this.hoop(p);
    ball.y = 3.3; ball.vx = ball.vz = ball.vy = 0; ball.x = hoop ? hoop.x - Math.sign(hoop.x) * 0.45 : ball.x;
    const { grade, made } = p && ball.finish || { grade: 'missed', made: false };
    if (p?.act?.shot === 'oop') p.act = { name: 'land', left: 0.6, hand: 1 };
    if (made && between(p, hoop) < 1.2 && p.stun <= 0) {
      const from = this.players.get(ball.by);
      ball.passer = ball.by; ball.passedAt = this.now; ball.by = p.id; p.line.oops++; if (from) from.line.lobs++;
      ball.shot = { kind: 'oop', made: true, three: false, d: 0.5, x: p.x, z: p.z, grade, contest: 0, contestedBy: null };
      this.say('oop', { id: p.id, from: from?.id, grade });
      this.dunkedOn(p, this.foes(p).filter(o => o.stun <= 0 && between(o, p) < 1.15)); this.hang(p, 1, 'oop');
      this.count(ball);
    } else Object.assign(ball, { state: 'loose', shot: null, vx: -Math.sign(ball.x) * (0.8 + this.random()), vz: (this.random() - 0.5) * 3, vy: 0.5, idle: 0 });
  }
  shotFlies(ball) {
    if (this.mode === 'game' && ball.shot.kind !== 'dunk' && ball.t < ball.T * 0.5) {
      const p = this.players.get(ball.by);
      for (const o of p ? this.foes(p) : []) if (o.y > 0.05 && Math.hypot(o.x + Math.sin(o.a) * 0.3 - ball.x, o.z + Math.cos(o.a) * 0.3 - ball.z) < 0.5 && ball.y < REACH + 0.2 + o.y * (1 + (o.perks.block ?? 0))) return this.block(o, ball);
    }
    if (ball.t < ball.T) return undefined;
    ball.x = this.hoop(this.players.get(ball.by) ?? { team: ball.last }).x; ball.z = 0; ball.y = COURT.hoopY;
    if (ball.shot.made) return this.count(ball);
    const a = this.random() * Math.PI * 2, push = 1.1 + this.random() * 1.6 + ball.shot.d * 0.12, by = ball.shot.contestedBy && this.players.get(ball.shot.contestedBy);
    if (by) by.line.stops++;
    // Off the board it comes back into the court more often than not.
    Object.assign(ball, { state: 'loose', y: COURT.hoopY + 0.15, vx: Math.cos(a) * push - Math.sign(ball.x) * push * 0.75, vz: Math.sin(a) * push, vy: 1.8 + this.random() * 1.4, idle: 0 });
    this.say('miss', { id: ball.by });
    this.onShot?.({ id: ball.by, ...ball.shot });
    return undefined;
  }
  count(ball) {
    const p = this.players.get(ball.by), { shot } = ball, points = shot.three ? 3 : 2;
    if (p) {
      p.line.points += points; p.line.made++; if (shot.three) p.line.threes++;
      if (shot.kind === 'layup') p.line.layups++; if (shot.kind === 'dunk' || shot.kind === 'oop') p.line.dunks++; if (shot.stepback) p.line.stepbacks++; if (shot.kind === 'jump' && shot.contest > 0.35) p.line.contested++;
    }
    const helper = ball.passer && ball.passer !== ball.by && this.now - ball.passedAt < 4500 ? this.players.get(ball.passer) : null;
    if (helper && helper.team === ball.last) helper.line.assists++;
    this.say('score', { id: ball.by, points: this.mode === 'game' ? points : 0, shot: shot.kind, style: shot.style, grade: shot.grade, assist: helper?.id ?? null });
    this.onShot?.({ id: ball.by, ...shot });
    const hard = shot.kind === 'dunk' || shot.kind === 'oop';
    // A dunked ball goes through and on, away from whoever's hanging there.
    Object.assign(ball, { state: 'loose', vx: Math.sign(ball.x) * (hard ? 0.55 : -0.4), vz: hard ? (this.random() < 0.5 ? -1 : 1) * 1.1 : 0, vy: hard ? -6 : -2.5, y: 2.6, idle: 0, shot: null });
    if (this.mode !== 'game') return undefined;
    this.score[ball.last] += points; this.phase = 'after'; this.wait = hard ? 2.3 : 1.1;
    this.next = { team: 1 - ball.last, over: this.target && this.score[ball.last] >= this.target ? ball.last : null };
    return undefined;
  }
  bounce(ball, dt) {
    if (ball.y < 0.12) { ball.y = 0.12; ball.vy = Math.abs(ball.vy) * 0.68; if (ball.vy < 0.6) ball.vy = 0; ball.vx *= 0.86; ball.vz *= 0.86; }
    if (this.phase === 'after') return undefined;
    ball.idle += dt;
    const near = [...this.players.values()].filter(p => (this.mode !== 'turns' || p.id === this.turn) && !p.ball && p.stun <= 0 && p.cool.catch <= 0 && !p.act && Math.hypot(p.x - ball.x, p.z - ball.z) < 0.8 + (p.perks.rebound ?? 0) && ball.y < REACH + 0.1 + p.y);
    if (near.length) {
      const pull = p => Math.hypot(p.x - ball.x, p.z - ball.z) - p.attrs.strength * 0.003 - p.y * 0.4 + this.random() * 0.12;
      const [first] = near.map(p => [pull(p), p]).sort((a, b) => a[0] - b[0])[0].slice(1);
      return this.hold(first, ball, ball.shot ? 'rebound' : 'loose');
    }
    const low = this.court === 'half' ? 0 : -COURT.half, out = ball.x < low - 0.2 || ball.x > COURT.half + 0.2 || Math.abs(ball.z) > COURT.side + 0.2;
    if (this.open) {      // it rolls back to whoever hasn't got one
      const p = [...this.players.values()].filter(o => !o.ball && !o.act && (this.mode !== 'turns' || o.id === this.turn)).sort((a, b) => between(a, ball) - between(b, ball))[0];
      if (p && (out || ball.idle > 1.6)) this.hold(p, ball);
      return undefined;
    }
    if (out || ball.idle > 8) { this.say('out', { team: ball.last }); return this.line_up(1 - ball.last, 1.4); }
    return undefined;
  }

  /** Everything a screen needs to draw it, small enough to send many times a second. */
  picture() {
    const r = v => Math.round(v * 100) / 100;
    return { n: Math.round(this.now), phase: this.phase, wait: r(this.wait), clock: r(this.clock), shot: Math.max(0, Math.ceil(this.shotLeft)), score: this.score, period: this.period, off: this.offense, clear: this.mustClear,
      p: [...this.players.values()].map(p => [p.id, r(p.x), r(p.y), r(p.z), r(p.a), Math.round(p.energy), p.act?.shot ?? p.act?.name ?? (p.down ? 'down' : p.stun > 0 ? 'stun' : p.want.guard ? 'guard' : ''), r(Math.hypot(p.vx, p.vz)), p.ball ? 1 : 0, r(p.vy), p.act?.style ?? '', p.act?.hand ?? 1]),
      b: this.balls.map(b => [r(b.x), r(b.y), r(b.z), b.state, b.holder]) };
  }
}
