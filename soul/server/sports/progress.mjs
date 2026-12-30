// What people have earned: XP, attributes, badges, records, challenges and seasons. Everything that gives XP comes through here.
import { ATTRIBUTES, BADGES, DAILY, TIERS, START_RATING, levelOf, perksOf, rankOf, tierOf } from './rules.mjs';
import { gains } from './gym.mjs';

const DAY = 86400000;
export const dayOf = at => new Date(at).toISOString().slice(0, 10);
/** One of each kind a day. `key` is the count it goes by. */
export const CHALLENGES = {
  gym: [['workouts', 3, 'Finish 3 workouts'], ['perfects', 80, 'Hit 80 perfect reps or strides'], ['hard', 1, 'Finish a hard workout'], ['stations', 3, 'Use 3 different machines']],
  court: [['points', 20, 'Score 20 points'], ['assists', 5, 'Get 5 assists'], ['rebounds', 8, 'Take 8 rebounds'], ['defense', 4, 'Get 4 steals or blocks'], ['wins', 2, 'Win 2 games'], ['greens', 6, 'Hit 6 green jump shots']],
  studio: [['takes', 2, 'Record 2 takes'], ['versions', 1, 'Save a project version'], ['handoffs', 1, 'Build on someone else’s version']] };
export function challengesFor(day) {
  let n = 17;
  for (const c of day) n = (n * 33 + c.charCodeAt(0)) >>> 0;
  return Object.entries(CHALLENGES).map(([kind, list], i) => { const [key, need, what] = list[(n >>> (i * 5)) % list.length]; return { id: `${kind}-${key}`, kind, key, need, what, xp: 100 }; });
}

export class Progress {
  /** tell(user, message) reaches them if they're online. now() can be a test's own clock. */
  constructor(store, { tell = () => {}, now = Date.now, seasonDays = 90 } = {}) { Object.assign(this, { store, tell, now, seasonDays }); this.season(); }
  player(user) { this.store.run('INSERT OR IGNORE INTO sports_players (user) VALUES (?)', user); return this.store.get('SELECT * FROM sports_players WHERE user = ?', user); }
  stats(user) { return Object.fromEntries(this.store.all('SELECT key, value FROM sports_stats WHERE user = ?', user).map(r => [r.key, r.value])); }
  today(user, day = dayOf(this.now())) { return Object.fromEntries(this.store.all('SELECT key, value FROM sports_days WHERE user = ? AND day = ?', user, day).map(r => [r.key, r.value])); }
  /** What someone brings onto the court. */
  body(user) { const p = this.player(user); return { attrs: Object.fromEntries(ATTRIBUTES.map(a => [a, p[a]])), perks: perksOf(this.stats(user)), rating: p.rating }; }

  /** Gives XP once for each `ref`, and never more in a day than that kind of thing may bring. */
  award(user, source, amount, ref) {
    const at = this.now(), day = dayOf(at), had = this.store.get('SELECT COALESCE(SUM(amount), 0) AS n FROM sports_xp WHERE user = ? AND day = ? AND source = ?', user, day, source).n;
    const give = Math.min(Math.round(amount), DAILY[source] - had);
    if (!(give > 0)) return 0;
    const before = levelOf(this.player(user).xp).level;
    if (!this.store.run('INSERT OR IGNORE INTO sports_xp (user, source, ref, amount, day, at) VALUES (?, ?, ?, ?, ?, ?)', user, source, ref, give, day, at).changes) return 0;
    this.store.run('UPDATE sports_players SET xp = xp + ? WHERE user = ?', give, user);
    const { level } = levelOf(this.player(user).xp);
    this.tell(user, { t: 'sports', what: 'xp', source, amount: give, ...(level > before ? { level } : {}) });
    return give;
  }
  /** Counts what someone did, and gives the badges and challenges that brings. */
  count(user, more, { challenges = true } = {}) {
    const day = dayOf(this.now()), before = this.stats(user);
    for (const [key, n] of Object.entries(more)) if (n > 0) {
      this.store.run('INSERT INTO sports_stats (user, key, value) VALUES (?1, ?2, ?3) ON CONFLICT DO UPDATE SET value = value + ?3', user, key, n);
      if (challenges) this.store.run('INSERT INTO sports_days (user, day, key, value) VALUES (?1, ?2, ?3, ?4) ON CONFLICT DO UPDATE SET value = value + ?4', user, day, key, n);
    }
    for (const b of BADGES) if (more[b.stat] > 0) { const tier = tierOf(b, (before[b.stat] ?? 0) + more[b.stat]); if (tier > tierOf(b, before[b.stat] ?? 0)) this.tell(user, { t: 'sports', what: 'badge', badge: b.name, tier: TIERS[tier - 1] }); }
    if (!challenges) return;
    const today = this.today(user, day);
    for (const c of challengesFor(day)) if ((today[c.key] ?? 0) >= c.need && this.award(user, 'challenge', c.xp, `${day} ${c.id}`)) { this.store.run("INSERT INTO sports_stats (user, key, value) VALUES (?, 'challenges', 1) ON CONFLICT DO UPDATE SET value = value + 1", user); this.tell(user, { t: 'sports', what: 'challenge', name: c.what }); }
  }

  /** A finished workout. Only ones that went well enough to be somebody trying add anything. */
  workout(user, station, level, result, ref) {
    const at = this.now(), day = dayOf(at), done = this.store.get('SELECT COUNT(*) AS n FROM sports_workouts WHERE user = ? AND day = ? AND counted = 1', user, day).n, p = this.player(user);
    const best = this.store.get('SELECT MAX(score) AS n FROM sports_workouts WHERE user = ? AND station = ? AND counted = 1', user, station).n ?? 0, used = this.store.get('SELECT 1 FROM sports_workouts WHERE user = ? AND day = ? AND station = ? AND counted = 1', user, day, station);
    this.store.run('INSERT INTO sports_workouts (user, station, level, score, counted, day, at) VALUES (?, ?, ?, ?, ?, ?, ?)', user, station, level, result.score, result.counts ? 1 : 0, day, at);
    if (result.machine) this.flag(user, 'workout timing steadier than a person’s');
    if (!result.counts) return { gained: {}, xp: 0, record: false };
    const gained = gains(p, station, level, result.quality, done);
    for (const [a, n] of Object.entries(gained)) this.store.run(`UPDATE sports_players SET ${a} = ${a} + ? WHERE user = ?`, n, user);
    this.count(user, { workouts: 1, perfects: result.perfect, hard: level === 'hard' ? 1 : 0, stations: used ? 0 : 1 });
    return { gained, xp: this.award(user, 'workout', 60 * result.quality * (done < 6 ? 1 : 0.3), ref), record: result.score > best };
  }
  flag(user, why) { if (!this.store.get('SELECT 1 FROM sports_flags WHERE user = ? AND why = ? AND closed = 0', user, why)) this.store.run('INSERT INTO sports_flags (user, why, at) VALUES (?, ?, ?)', user, why, this.now()); }

  /** Something every day, for people who did something that day. */
  claim(user) {
    const at = this.now(), day = dayOf(at), p = this.player(user);
    if (p.claimed === day) return { error: 'You’ve had today’s.' };
    if (!Object.keys(this.today(user, day)).length) return { error: 'Finish a workout, a game or a take today first.' };
    const streak = p.claimed === dayOf(at - DAY) ? p.streak + 1 : 1;
    this.store.run('UPDATE sports_players SET claimed = ?, streak = ? WHERE user = ?', day, streak, user);
    return { streak, xp: this.award(user, 'daily', 30 + 10 * Math.min(7, streak), day) };
  }

  // Music --------------------------------------------------------------------------------------------------------
  /** A take has to be long enough to be one, and the same recording counts once. */
  take(user, sha, seconds, size) { if (!(seconds >= 15) || size < seconds * 30000) return; if (this.award(user, 'recording', 40, sha)) this.count(user, { takes: 1 }); }
  version(user, project, sha, parentBy) {
    const last = this.store.get("SELECT MAX(at) AS at FROM sports_xp WHERE user = ? AND source = 'project' AND ref LIKE ?", user, `${project} %`).at ?? 0;
    if (this.now() - last < 600000 || !this.award(user, 'project', 50, `${project} ${sha}`)) return;
    this.count(user, { versions: 1 });
    if (!parentBy || parentBy === user) return;
    this.count(user, { handoffs: 1 });
    const day = dayOf(this.now());
    for (const [a, b] of [[user, parentBy], [parentBy, user]]) if (this.store.get('SELECT 1 FROM users WHERE id = ?', a)) {
      this.award(a, 'collaboration', 60, `${day} ${project} ${b}`);
      if (this.store.run('INSERT OR IGNORE INTO sports_partners (user, other) VALUES (?, ?)', a, b).changes) this.count(a, { collaborators: 1 });
    }
  }
  /** Calling a project finished counts for everyone who worked on it, once, if there was work in it. */
  finished(project) {
    const versions = this.store.all('SELECT by, at, sha FROM revisions WHERE project = ? ORDER BY at', project);
    if (new Set(versions.map(v => v.sha)).size < 3 || versions.at(-1).at - versions[0].at < 1800000) return { error: 'A project can be finished once it has 3 different versions made over at least half an hour.' };
    const who = [...new Set(versions.map(v => v.by))].filter(u => this.store.get('SELECT 1 FROM users WHERE id = ?', u));
    let any = false;
    for (const user of who) if (this.store.run("INSERT OR IGNORE INTO sports_stats (user, key, value) VALUES (?, ?, 1)", user, `finished ${project}`).changes) { any = true; this.award(user, 'project', 200, `finished ${project}`); this.count(user, { finished: 1 }); }
    return any ? { people: who.length } : { error: 'It’s already finished.' };
  }

  // Seasons ------------------------------------------------------------------------------------------------------
  /** The season that's on. An old one is closed first: the best three get trophies, and ratings come halfway back to the middle. */
  season(close = false) {
    const at = this.now();
    let s = this.store.get('SELECT * FROM sports_seasons WHERE closed = 0 ORDER BY id DESC LIMIT 1');
    if (s && (close || s.ends <= at)) {
      this.store.together(() => {
        this.store.all('SELECT user FROM sports_players WHERE rated >= 5 ORDER BY rating DESC LIMIT 3').forEach((p, i) => this.store.run("INSERT INTO sports_trophies (user, what, place, season, at) VALUES (?, ?, ?, ?, ?)", p.user, `Season ${s.id}`, i + 1, s.id, at));
        this.store.run('UPDATE sports_players SET rating = ? + (rating - ?) / 2, rated = 0', START_RATING, START_RATING);
        this.store.run('UPDATE sports_seasons SET closed = 1, ends = ? WHERE id = ?', Math.min(at, s.ends), s.id);
      });
      s = null;
    }
    if (!s) { this.store.run('INSERT INTO sports_seasons (began, ends) VALUES (?, ?)', at, at + this.seasonDays * DAY); s = this.store.get('SELECT * FROM sports_seasons WHERE closed = 0 ORDER BY id DESC LIMIT 1'); }
    return s;
  }

  /** Everything a person's own page shows. */
  page(user) {
    const p = this.player(user), stats = this.stats(user), day = dayOf(this.now()), today = this.today(user, day);
    return { ...levelOf(p.xp), xp: p.xp, attrs: Object.fromEntries(ATTRIBUTES.map(a => [a, Math.round(p[a] * 10) / 10])), rating: p.rated >= 5 ? p.rating : null, rank: rankOf(p.rating, p.rated), streak: p.streak, claimed: p.claimed === day, active: Object.keys(this.today(user, dayOf(this.now()))).length > 0,
      stats: Object.fromEntries(Object.entries(stats).filter(([k]) => !k.startsWith('finished '))), badges: BADGES.map(b => { const n = stats[b.stat] ?? 0, tier = tierOf(b, n); return { id: b.id, category: b.category, name: b.name, what: b.what, tier: tier ? TIERS[tier - 1] : null, n, next: b.needs[tier] ?? null }; }),
      challenges: challengesFor(day).map(c => ({ ...c, n: Math.min(c.need, today[c.key] ?? 0) })), records: this.store.all('SELECT station, MAX(score) AS score FROM sports_workouts WHERE user = ? AND counted = 1 GROUP BY station', user),
      trophies: this.store.all('SELECT what, place, season, at FROM sports_trophies WHERE user = ? ORDER BY at DESC', user), season: this.season() };
  }
}
