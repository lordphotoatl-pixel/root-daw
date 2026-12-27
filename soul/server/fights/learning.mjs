// What people have learned about fighting: up to three styles at a time, and how well they know each. Only the server counts, and only what really landed.
// Learning opens a style's moves. It never makes anybody hit harder or last longer, and nothing here can be bought.
import { STYLES } from './rules.mjs';

export const SLOTS = 3, DAILY = 240, SAME = 8;      // styles at a time, points in a day, and how often one move teaches anything in one fight
/** How well a style is known, and the points it takes. Each of the middle three opens one more move with the guard held. */
export const GRADES = [{ name: 'New', needs: 0 }, { name: 'Learning', needs: 40, opens: 'punch' }, { name: 'Solid', needs: 110, opens: 'kick' }, { name: 'Sharp', needs: 220, opens: 'heavy' }, { name: 'Master', needs: 400 }];
/** Points for a move that lands, by who it lands on, and for winning. A practice dummy teaches the least. */
export const WORTH = { dummy: 1, easy: 1, normal: 2, hard: 3, person: 3 }, WON = { dummy: 0, easy: 3, normal: 8, hard: 14, person: 14 }, TRIED = 5;
/** A dummy teaches the basics and no more: past this somebody has to fight back. */
export const BASICS = GRADES[2].needs;
const own = (o, k) => typeof k === 'string' && Object.hasOwn(o, k), dayOf = at => new Date(at).toISOString().slice(0, 10);

export const gradeOf = points => { let g = 0; while (g + 1 < GRADES.length && points >= GRADES[g + 1].needs) ++g; return g; };
/** The buttons that throw something of their own with the guard held. */
export const opened = points => GRADES.slice(1, gradeOf(points) + 1).map(g => g.opens).filter(Boolean);

export class Learning {
  constructor(store, { now = Date.now, keeps = () => true } = {}) {
    Object.assign(this, { store, now, keeps }); this.passing = new Map();      // guests learn too, until they leave
    store.script(`CREATE TABLE IF NOT EXISTS fight_styles (user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, style TEXT NOT NULL, points INTEGER NOT NULL DEFAULT 0, slot INTEGER, PRIMARY KEY (user, style));
      CREATE TABLE IF NOT EXISTS fight_days (user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, day TEXT NOT NULL, points INTEGER NOT NULL, PRIMARY KEY (user, day));`);
  }
  guest(user) { let g = this.passing.get(user); if (!g) { if (this.passing.size >= 500) this.passing.delete(this.passing.keys().next().value); this.passing.set(user, g = { points: {}, picked: [], day: '', today: 0 }); } return g; }
  /** What they know: { picked: [style], points: { style: n } }. Somebody new starts with street. */
  of(user) {
    let picked, points; if (!this.keeps(user)) ({ picked, points } = this.guest(user));
    else { const rows = this.store.all('SELECT style, points, slot FROM fight_styles WHERE user = ? ORDER BY slot', user).filter(r => own(STYLES, r.style)); points = Object.fromEntries(rows.map(r => [r.style, r.points])); picked = rows.filter(r => r.slot !== null).map(r => r.style); }
    return { picked: picked.length ? [...picked] : ['street'], points: { ...points } };
  }
  /** Chooses the styles somebody trains, best first. One that's put away keeps what was learned. */
  pick(user, list) {
    const picked = Array.isArray(list) ? [...new Set(list.slice(0, 20).filter(s => own(STYLES, s)))].slice(0, SLOTS) : []; if (!picked.length) return this.of(user);
    if (!this.keeps(user)) this.guest(user).picked = picked;
    else this.store.together(() => { this.store.run('UPDATE fight_styles SET slot = NULL WHERE user = ?', user); picked.forEach((s, i) => this.store.run('INSERT INTO fight_styles (user, style, points, slot) VALUES (?1, ?2, 0, ?3) ON CONFLICT DO UPDATE SET slot = ?3', user, s, i)); });
    return this.of(user);
  }
  /** What a fight taught them. landed: { style: { move: times } }; against: a key of WORTH. Gives back what each style gained. */
  taught(user, landed, against, won = false) {
    const top = against === 'dummy' ? BASICS : Infinity, day = dayOf(this.now()), guest = !this.keeps(user) && this.guest(user), had = this.of(user).points, gained = {}; if (guest && guest.day !== day) { guest.day = day; guest.today = 0; }
    let left = Math.max(0, DAILY - (guest ? guest.today : this.store.get('SELECT points FROM fight_days WHERE user = ? AND day = ?', user, day)?.points ?? 0)); const total = left;
    for (const [style, moves] of Object.entries(landed)) {
      if (!own(STYLES, style) || !own(WORTH, against)) continue; const times = Object.values(moves).reduce((n, k) => n + Math.min(SAME, k), 0), more = Math.min(left, Math.max(0, top - (had[style] ?? 0)), times * WORTH[against] + (won && times >= TRIED ? WON[against] : 0)); if (more <= 0) continue;
      left -= more; const before = had[style] ?? 0; gained[style] = { more, points: before + more, grade: gradeOf(before + more), up: gradeOf(before + more) > gradeOf(before) };
    }
    if (left === total) return gained;
    if (guest) { for (const [s, g] of Object.entries(gained)) guest.points[s] = g.points; guest.today += total - left; return gained; }
    this.store.together(() => { for (const [s, g] of Object.entries(gained)) this.store.run('INSERT INTO fight_styles (user, style, points) VALUES (?1, ?2, ?3) ON CONFLICT DO UPDATE SET points = points + ?3', user, s, g.more); this.store.run('INSERT INTO fight_days (user, day, points) VALUES (?1, ?2, ?3) ON CONFLICT DO UPDATE SET points = points + ?3', user, day, total - left); });
    return gained;
  }
  left(user) { this.passing.delete(user); }
}
