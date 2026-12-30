// The gym and the court, joined to Soul's accounts, rooms and database. app.mjs only knows what's returned from here.
import { migrate } from './migrations.mjs';
import { Progress } from './progress.mjs';
import { Workout, STATIONS, LEVELS } from './gym.mjs';
import { Games } from './games.mjs';
import { Tournaments, MARKS, PATTERNS } from './tournaments.mjs';
import { command, HELP } from './admin.mjs';
import { ATTRIBUTES, rankOf, levelOf } from './rules.mjs';
import { createFights, FIGHT_SPACES } from '../fights/index.mjs';

export const SPORTS_SPACES = [{ id: 'gym', kind: 'gym', name: 'Soul Gym' }, { id: 'court', kind: 'court', name: 'Soul Court' }, ...FIGHT_SPACES];

/** Who may use the court. There's no payment here: `grant` is where one would plug in, once pricing is agreed. */
export function makeAccess(store, first = 'free') {
  const mode = () => store.get("SELECT value FROM sports_settings WHERE key = 'court'")?.value ?? first;
  return { mode, setMode: value => store.run("INSERT INTO sports_settings (key, value) VALUES ('court', ?1) ON CONFLICT DO UPDATE SET value = ?1", value),
    may: user => mode() === 'free' || !!store.get("SELECT 1 FROM sports_access WHERE user = ? AND feature = 'court' AND (until IS NULL OR until > ?)", user, Date.now()),
    grant: (user, days, source) => store.run("INSERT INTO sports_access (user, feature, until, source, at) VALUES (?1, 'court', ?2, ?3, ?4) ON CONFLICT DO UPDATE SET until = ?2, source = ?3, at = ?4", user, days ? Date.now() + days * 86400000 : null, source, Date.now()),
    revoke: user => store.run("DELETE FROM sports_access WHERE user = ? AND feature = 'court'", user) };
}

export function createSports({ store, settings, route, limit, refuse, tell, nameOf, isAdmin, isBlocked, text, audit, need }) {
  migrate(store);
  const progress = new Progress(store, { tell, seasonDays: settings.sports?.seasonDays ?? 90 }), access = makeAccess(store, settings.sports?.court ?? 'free'), workouts = new Map(), fights = createFights({ store, tell, nameOf, refuse, isBlocked, limit });
  let tournaments;
  const games = new Games({ store, progress, refuse, nameOf, send: tell, blocked: isBlocked, ended: (g, winner) => tournaments.ended(g, winner) });
  tournaments = new Tournaments({ store, progress, games, refuse, nameOf, text, tell, mayPlay: access.may });
  const court = user => { if (!access.may(user.id)) refuse(403, 'The basketball court needs premium access. The gym is free for everyone.'); };
  const member = user => { if (user.guest) refuse(403, 'Make an account to keep what you earn.'); };

  // Pages --------------------------------------------------------------------------------------------------------
  route('GET', '/sports', ({ user }) => ({ ...progress.page(user.id), court: { mode: access.mode(), open: access.may(user.id) }, games: games.list(), teams: tournaments.mine(user.id), tournaments: tournaments.list(), stations: Object.entries(STATIONS).map(([id, s]) => ({ id, name: s.name, kind: s.kind, trains: s.trains })), levels: Object.keys(LEVELS), marks: MARKS, patterns: PATTERNS }));
  route('GET', '/sports/people/:other', ({ params }) => { if (!store.get('SELECT 1 FROM users WHERE id = ?', params.other)) refuse(404, 'Nobody here has that name.'); const { challenges, claimed, ...page } = progress.page(params.other); return { name: nameOf(params.other), ...page }; });
  route('GET', '/sports/top/:list', ({ params }) => {
    const { list } = params, out = (rows, more) => rows.map(r => ({ id: r.user, name: nameOf(r.user), value: Math.round(r.value * 10) / 10, ...more?.(r) }));
    if (list === 'ranked') return out(store.all('SELECT user, rating AS value, rated FROM sports_players WHERE rated >= 5 ORDER BY rating DESC LIMIT 50'), r => ({ rank: rankOf(r.value, r.rated) }));
    if (list === 'level') return out(store.all('SELECT user, xp AS value FROM sports_players WHERE xp > 0 ORDER BY xp DESC LIMIT 50'), r => ({ level: levelOf(r.value).level }));
    if (list === 'season') return tournaments.season(progress.season().id);
    if (ATTRIBUTES.includes(list)) return out(store.all(`SELECT user, ${list} AS value FROM sports_players WHERE ${list} > 25 ORDER BY ${list} DESC LIMIT 50`));
    if (Object.hasOwn(STATIONS, list)) return out(store.all('SELECT user, MAX(score) AS value FROM sports_workouts WHERE station = ? AND counted = 1 GROUP BY user ORDER BY value DESC LIMIT 50', list));
    if (['points', 'assists', 'rebounds', 'steals', 'blocks', 'wins', 'dunks', 'threes'].includes(list)) return out(store.all('SELECT user, value FROM sports_stats WHERE key = ? ORDER BY value DESC LIMIT 50', list));
    return refuse(404, 'There’s no such list.');
  });
  route('POST', '/sports/daily', ({ user }) => { member(user); const r = progress.claim(user.id); return r.error ? refuse(409, r.error) : r; });
  route('POST', '/sports/teams', ({ user, body }) => { member(user); return tournaments.makeTeam(user.id, body); });
  route('PATCH', '/sports/teams/:team', ({ user, params, body }) => tournaments.changeTeam(user.id, params.team, body));
  route('POST', '/sports/teams/:team/invite', ({ user, params, body }) => { limit('team ' + user.id, 20, 0.05); return tournaments.invite(user.id, params.team, body.name); });
  route('POST', '/sports/teams/:team/accept', ({ user, params }) => tournaments.accept(user.id, params.team));
  route('DELETE', '/sports/teams/:team/:other', ({ user, params }) => { tournaments.leaveTeam(user.id, params.team, params.other); return {}; });
  route('POST', '/sports/tournaments', ({ user, body }) => { member(user); court(user); return tournaments.create(user.id, body, body.official === true && isAdmin(user)); });
  route('GET', '/sports/tournaments/:id', ({ params }) => tournaments.out(tournaments.get(params.id)));
  route('POST', '/sports/tournaments/:id/enter', ({ user, params, body }) => { member(user); court(user); return tournaments.enter(user.id, params.id, body); });
  route('POST', '/sports/tournaments/:id/withdraw', ({ user, params }) => tournaments.withdraw(user.id, params.id));
  route('POST', '/sports/tournaments/:id/claim', ({ user, params }) => { tournaments.claim(user.id, params.id); return {}; });
  route('DELETE', '/sports/tournaments/:id', ({ user, params }) => { tournaments.cancel(user.id, params.id, isAdmin(user)); return {}; });
  route('POST', '/studios/:id/projects/:project/finish', ({ user, params }) => { const s = need(params.id, user, 'editor'); if (!store.get('SELECT 1 FROM projects WHERE id = ? AND studio = ?', params.project, s.id)) refuse(404, 'That project is gone.'); const r = progress.finished(params.project); return r.error ? refuse(409, r.error) : r; });
  route('POST', '/sports/admin', ({ user, body }) => {
    if (!isAdmin(user)) refuse(404, 'There’s nothing here.');
    try { return { said: command(body.line, { store, progress, tournaments, access, by: user.id, audit: (what, detail) => audit(null, user.id, what, detail) }) }; } catch (error) { if (error.said) refuse(400, error.message); throw error; }
  });

  // The live side -------------------------------------------------------------------------------------------------
  const lift = {
    start(user, m) {
      let w; try { w = new Workout({ station: String(m.station), level: String(m.level ?? 'normal'), now: Date.now() }); } catch (error) { refuse(400, error.message); }
      w.id = `${Date.now()} ${w.station}`; workouts.set(user.id, w);
      tell(user.id, { t: 'gym', what: 'start', station: w.station, level: w.level, beats: w.beats, window: w.window, ends: w.ends });
    },
    hit(user, m) { const w = workouts.get(user.id); if (w) tell(user.id, { t: 'gym', what: 'hit', ...w.hit(String(m.key), Date.now(), m.at) }); },
    finish(user) {
      const w = workouts.get(user.id), result = w?.finish(Date.now());
      if (!result) return;
      workouts.delete(user.id);
      tell(user.id, { t: 'gym', what: 'done', ...result, ...(user.guest ? { gained: {}, xp: 0, record: false } : progress.workout(user.id, w.station, w.level, result, w.id)) });
    },
    stop(user) { workouts.delete(user.id); },
  };
  const play = {
    input: (u, m) => games.input(u, m), act: (u, m) => games.act(u, m),
    shootaround: u => games.shootaround(u), make: (u, m) => { games.make(u, m); }, join: (u, m) => games.join(u, m), side: (u, m) => games.side(u, m.team), start: u => games.start(u), quit: u => games.quit(u), look: (u, m) => games.look(u, m), 'stop looking': u => games.stopLooking(u),
    watch: (u, m) => games.watch(u, String(m.id)), 'stop watching': u => games.stopWatching(u), tournament: (u, m) => tournaments.play(u, String(m.id)),
  };
  const on = {
    gym(c, m) { if (Object.hasOwn(lift, m.do)) lift[m.do](c.user, m); },
    game(c, m, p) {
      if (m.do === 'fight') { fights.on(c.user.id, m); return; }
      if (!Object.hasOwn(play, m.do)) refuse(400, 'That didn’t make sense.');
      if (!['input', 'act'].includes(m.do)) { court(c.user); if (c.user.guest && m.ranked) refuse(403, 'Make an account to play ranked games.'); }
      play[m.do](c.user.id, m);
    },
  };
  // Thirty times a second. Windows rounds a wait of 33 ms up to 40 or more, so it looks more often than that and keeps to a timetable.
  let due = 0, beating; const beat = () => { const now = Date.now(), on = games.all.size || games.queue.size; if (!on) games.last = now; else if (now >= due) { due = Math.max(due + 1000 / 30, now - 1000 / 30); games.step(); } beating = setTimeout(beat, on ? 8 : 40); beating.unref(); }; beat();
  const timers = [setInterval(() => { tournaments.tick(); progress.season(); }, settings.sports?.tick ?? 5000)];
  timers.forEach(t => t.unref());
  return { on, progress, games, fights, tournaments, access, help: HELP,
    /** Called as people go into and out of rooms. */
    mayEnter(s, user) { if (s.kind === 'court') court(user); },
    entered(s, user) { if (s.kind === 'court') games.back(user.id); fights.entered(s, user); },
    left(s, user, gone) { workouts.delete(user); if (s === 'court') { if (gone) games.dropped(user); else games.quit(user); } fights.left(s, user, gone); },
    close() { fights.close(); clearTimeout(beating); timers.forEach(clearInterval); } };
}
