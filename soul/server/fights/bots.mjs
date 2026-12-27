// Somebody to spar with. It presses the same buttons a person has, sees what a person sees, and sees it late.
import { lockOf, MOVES, STYLES } from './rules.mjs';
const { hypot, max, min, random } = Math, FAR = Object.fromEntries(Object.entries(STYLES).map(([k, { plain, held }]) => [k, max(...[...Object.values(plain), ...Object.values(held)].map(m => MOVES[m].reach)) - 0.02]));
export const LEVELS = {
  dummy: { name: 'Practice', sees: 0.5, breaks: 0, wriggles: 0, guards: 0.12, dodges: 0, every: [9, 9], chains: 0, heavy: 0, back: 0, still: true },
  easy: { name: 'Easy', sees: 0.42, breaks: 0.08, wriggles: 2.2, guards: 0.22, dodges: 0.03, every: [1.0, 2.0], chains: 0.25, heavy: 0.12, back: 0.1 },
  normal: { name: 'Normal', sees: 0.27, breaks: 0.22, wriggles: 4, guards: 0.5, dodges: 0.12, every: [0.55, 1.25], chains: 0.6, heavy: 0.22, back: 0.35 },
  hard: { name: 'Hard', sees: 0.18, breaks: 0.4, wriggles: 5.5, guards: 0.74, dodges: 0.24, every: [0.28, 0.8], chains: 0.88, heavy: 0.3, back: 0.85, saves: 34, punishes: 0.6 } };

export class Bot {
  constructor(id, level = 'normal', chance = random) { this.id = id; this.level = LEVELS[level] ?? LEVELS.normal; this.chance = chance; this.due = 1; this.side = 1; this.turn = 0; this.seen = null; this.up = 0; this.follow = 0; }
  /** How far away it's happy to stand. */
  far(style) { return FAR[style] ?? 1.4; }
  between([a, b]) { return a + (b - a) * this.chance(); }
  think(f, dt) {
    const me = f.of(this.id), them = f.other(me), { level } = this, chance = p => this.chance() < p; if (f.phase !== 'live') { f.input(this.id, {}); this.due = 0.5 + this.chance() * 0.6; this.seen = null; this.up = 0; return; }
    // Held: it may break it at once, and works its way out of a hold.
    const lock = lockOf(me.doing); if (lock) { if (!lock.on) { if (this.held !== me.k) { this.held = me.k; this.breaks = chance(level.breaks) ? 0.14 + this.chance() * 0.12 : 9; } if (me.t >= this.breaks || (me.t > 0.5 && chance(level.wriggles * dt))) f.act(this.id, 'punch'); } this.due = 0.35 + this.chance() * 0.5; return; }
    // Something to practise on: it stands there, and puts its guard up now and then.
    if (level.still) { this.up -= dt; if (this.up < -4 - this.chance() * 3) this.up = 1.1; f.input(this.id, { guard: this.up > 0 }); return; }
    const dx = them.x - me.x, dz = them.z - me.z, d = hypot(dx, dz) || 1, ux = dx / d, uz = dz / d; this.due -= dt; this.up -= dt; this.turn -= dt; if (this.turn <= 0) { this.turn = 0.7 + this.chance() * 1.6; this.side = chance(0.4) ? 0 : chance(0.5) ? 1 : -1; }
    // A move is noticed a while after it starts, once, and then it's either dealt with or it isn't.
    if (MOVES[them.doing]) { if (this.seen !== them.k && them.t >= level.sees * 0.6 + 0.05) { this.seen = them.k; const luck = this.chance(); if (d < 1.9) { if (luck < level.dodges || (MOVES[them.doing].low && luck < level.guards * 0.6)) { f.input(this.id, { x: -uz * (this.side || 1), z: ux * (this.side || 1) }); f.act(this.id, 'dodge'); return; } if (luck < level.dodges + level.guards) this.up = 0.3 + this.chance() * 0.4; } } }
    // What it stops, it answers.
    if (me.doing === 'blocked' && this.stopped !== me.k) { this.stopped = me.k; if (chance(level.back) && me.wind > 25) { this.up = 0; this.due = 0; } }
    // A good one hits somebody whose own move has just missed, while they're still getting back from it.
    if (level.punishes && MOVES[them.doing] && !them.met && this.missed !== them.k && them.t * 1000 > MOVES[them.doing].wind + MOVES[them.doing].live + 60) { this.missed = them.k; if (d < 1.5 && chance(level.punishes)) { this.up = 0; this.due = 0; } }
    const guard = this.up > 0, least = level.saves ?? 20, wait = level.saves && them.safe > 0.12; let on = 0;
    if (them.doing === 'down') on = d < 1.7 ? -0.7 : 0; else if (d > this.far(me.style)) on = 1; else if (me.wind < least + 2 || wait) on = -0.9; else if (d < 0.85) on = -0.4;
    if (them.doing === 'dazed' && d > 0.95) on = 1;
    // One that landed is followed up, if it thinks of it.
    if (MOVES[me.doing] && me.met && this.follow !== me.k) { this.follow = me.k; if (chance(level.chains) && me.wind > 18) f.act(this.id, chance(level.heavy) ? 'heavy' : chance(0.25) ? 'kick' : 'punch'); }
    else if (this.due <= 0 && !guard && f.free(me) && me.wind > least && !wait && them.doing !== 'down') {
      // Something that gets there from here: hard ones now and then, and grabs mostly on somebody who's guarding.
      const { plain, held } = STYLES[me.style], able = [...Object.entries(plain).map(([b, k]) => [b, k, false]), ...Object.entries(held).map(([b, k]) => [b, k, true])].filter(([, k]) => { const m = MOVES[k]; return m.reach + min(0.42, m.wind / 1000 * (m.charge ?? 1.7)) - 0.06 > d && m.cost < me.wind - 4; });
      if (able.length) {
        const weight = ([b, k, h]) => (b === 'heavy' ? level.heavy : b === 'kick' ? 0.3 : 0.75) * (h ? 0.5 : 1) * (MOVES[k].grab ? them.doing === 'guard' ? 2.4 : 0.9 : 1) * (MOVES[k].reach > d ? 1 : 0.5); let left = this.chance() * able.reduce((n, o) => n + weight(o), 0), pick = able[0]; for (const o of able) if ((left -= weight(o)) <= 0) { pick = o; break; }
        f.input(this.id, { x: ux, z: uz, guard: pick[2] }); if (pick[2]) me.input.guard = true; f.act(this.id, pick[0]); this.due = max(this.due, 0) + this.between(level.every); return; }
    }
    f.input(this.id, { x: ux * on - uz * this.side * 0.45, z: uz * on + ux * this.side * 0.45, guard });
  }
}
