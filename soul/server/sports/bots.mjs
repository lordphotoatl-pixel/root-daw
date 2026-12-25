// Players the server plays: they fill empty places in casual games and stand in for someone whose line dropped.
// They use the same asks as people do, and their hands are no steadier.
import { COURT, LEAP, isThree } from './rules.mjs';

const between = (a, b) => Math.hypot(a.x - b.x, a.z - b.z);
const towards = (p, x, z) => { const dx = x - p.x, dz = z - p.z, d = Math.hypot(dx, dz); return d < 0.25 ? { x: 0, z: 0 } : { x: dx / d, z: dz / d }; };
const SPOTS = [[7.4, 0], [6.6, 5.0], [6.6, -5.0], [1.6, 6.8], [1.6, -6.8]];
/** Roughly bell-shaped, so a bot is mostly near the mark and sometimes well off it. */
const shaky = random => (random() + random() + random() - 1.5) / 1.5;

export class Bot {
  /** skill: 0 to 1. */
  constructor(id, skill = 0.5) { this.id = id; this.skill = skill; this.next = 0; this.letGo = null; this.held = 0; }
  think(match) {
    const p = match.players.get(this.id);
    if (!p || match.phase !== 'live') { this.letGo = null; return; }
    const { random } = match;
    if (this.letGo) { if (match.now >= this.letGo.at) { match.act(p.id, 'release', { held: this.letGo.held, at: this.letGo.from + this.letGo.held }); this.letGo = null; } return; }
    if (match.now < this.next) return;
    this.next = match.now + 110 + random() * 90;
    const go = (x, z, more) => match.input(p.id, { ...towards(p, x, z), ...more }), hoop = match.hoop(p), out = Math.sign(hoop.x), foes = match.foes(p), [ball] = match.balls;
    if (p.ball) return this.attack(match, p, hoop, foes, go);
    this.held = 0;
    if (ball.state === 'loose') {
      const mine = [p, ...match.mates(p)].sort((a, b) => between(a, ball) - between(b, ball))[0] === p;
      if (between(p, ball) < 1.1 && ball.y > 2.1 && ball.y < 3.4) match.act(p.id, 'jump');
      if (mine || between(p, ball) < 3) return go(ball.x, ball.z, { sprint: true });
    }
    if (ball.state === 'lob' && ball.to === p.id) { const jump = ball.due - LEAP * 1000; if (match.now > jump - 100 && !ball.finish) match.act(p.id, 'shoot', { at: jump + shaky(random) * (170 - 90 * this.skill) }); return ball.finish ? undefined : go(hoop.x - out * 0.7, 0, { sprint: true }); }
    if (match.offense === p.team) {
      const place = [...match.players.values()].filter(o => o.team === p.team).indexOf(p), handler = match.mates(p).find(o => o.ball), [ox, z] = SPOTS[place % 5];
      // Now and then someone cuts to the hoop, which is what makes room and lobs.
      const cut = handler && Math.floor(match.now / 2600 + place * 1.7) % 4 === 0;
      return cut ? go(hoop.x - out * 1.2, Math.sign(z || 1) * 0.6, { sprint: true }) : go(hoop.x - out * ox, z, {});
    }
    // On defence: between their own one and the hoop, closer the nearer the ball is.
    const mates = [...match.players.values()].filter(o => o.team === p.team), marked = foes[mates.indexOf(p) % Math.max(1, foes.length)];
    if (!marked) return undefined;
    const target = match.hoop(marked), d = between(marked, target) || 1, gap = marked.ball ? 1.05 : 1.7, x = marked.x + (target.x - marked.x) / d * gap, z = marked.z + (target.z - marked.z) / d * gap;
    if (marked.act?.shot && between(p, marked) < 1.8 && random() < 0.25 + this.skill * 0.3) match.act(p.id, 'jump');
    else if (marked.ball && between(p, marked) < 1.2 && random() < 0.03 + this.skill * 0.03) match.act(p.id, 'steal');
    return go(x, z, { guard: marked.ball != null, sprint: Math.hypot(x - p.x, z - p.z) > 2.2 });
  }
  attack(match, p, hoop, foes, go) {
    const { random } = match, out = Math.sign(hoop.x), d = between(p, hoop), guard = foes.filter(f => f.stun <= 0).sort((a, b) => between(a, p) - between(b, p))[0], room = guard ? between(guard, p) : 9;
    this.held ||= match.now;
    if (match.mustClear) return go(hoop.x - out * (COURT.arc + 0.8), p.z * 0.6, { sprint: d < COURT.arc });
    const late = match.shotLeft < 4 || match.clock < 2, open = room > 1.7, near = d < 2.3, three = isThree(p.x, p.z, hoop.x) && d < 7.9;
    if (near || (open && d < COURT.arc && random() < 0.16 + this.skill * 0.12) || (open && three && random() < 0.1 + this.skill * 0.1) || (late && random() < 0.6)) {
      if (match.act(p.id, 'shoot')) { this.letGo = { from: match.now, held: Math.max(60, p.act.ideal + shaky(random) * (190 - 120 * this.skill)) }; this.letGo.at = match.now + this.letGo.held; return undefined; }
    }
    const mates = match.mates(p), rim = mates.find(m => between(m, hoop) < 2.6 && foes.every(f => between(f, m) > 1));
    if (rim && d > 4 && random() < 0.25) return match.act(p.id, 'lob', { x: rim.x - p.x, z: rim.z - p.z });
    const free = mates.filter(m => foes.every(f => between(f, m) > 2)).sort((a, b) => between(a, hoop) - between(b, hoop))[0];
    if (free && match.now - this.held > 1500 && random() < 0.22) return match.act(p.id, 'pass', { x: free.x - p.x, z: free.z - p.z });
    if (room < 1.5 && p.energy > 30 && random() < 0.2 + this.skill * 0.15) return match.act(p.id, 'move', { kind: ['crossover', 'behind', 'spin', 'stepback', 'hesitation'][Math.floor(random() * 5)], side: random() < 0.5 ? -1 : 1 });
    // Round whoever's in the way, on the side with more room.
    const side = guard && room < 2.2 && between(guard, hoop) < d ? (guard.z > p.z ? -1 : 1) * 1.6 : 0;
    return go(hoop.x - out * 0.4, side * Math.min(1, d / 4), { sprint: p.energy > 35 && (room > 1.3 || d < 5) });
  }
}
