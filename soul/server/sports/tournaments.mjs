// Teams, and tournaments for them or for one against one.
import { randomBytes } from 'node:crypto';
import { makeBracket, ready, report } from './bracket.mjs';

const id = () => randomBytes(9).toString('base64url');
const LATE = 10 * 60000;
export const MARKS = ['wave', 'bolt', 'crown', 'disc', 'flame', 'star', 'wing', 'key'];
export const PATTERNS = ['plain', 'stripes', 'halves', 'sash', 'pinstripe'];
const colour = (v, otherwise) => /^#[0-9a-f]{6}$/i.test(v) ? v.toLowerCase() : otherwise;
export const cleanLook = l => ({ main: colour(l?.main, '#23252e'), trim: colour(l?.trim, '#d93848'), mark: MARKS.includes(l?.mark) ? l.mark : MARKS[0], pattern: PATTERNS.includes(l?.pattern) ? l.pattern : PATTERNS[0] });

export class Tournaments {
  /** ctx: { store, progress, games, refuse, nameOf, text, tell(user, message), mayPlay(user), now } */
  constructor(ctx) { Object.assign(this, ctx); this.now ??= Date.now; }

  // Teams --------------------------------------------------------------------------------------------------------
  team(teamId) { return this.store.get('SELECT * FROM sports_teams WHERE id = ?', teamId) ?? this.refuse(404, 'That team is gone.'); }
  owned(user, teamId) { const t = this.team(teamId); if (t.owner !== user) this.refuse(403, 'Only the captain can do that.'); return t; }
  members(teamId) { return this.store.all('SELECT user, accepted FROM sports_team_members WHERE team = ?', teamId); }
  teamOut(t) { return { id: t.id, name: t.name, captain: t.owner, look: JSON.parse(t.look), members: this.members(t.id).map(m => ({ id: m.user, name: this.nameOf(m.user), accepted: !!m.accepted })) }; }
  mine(user) { return this.store.all('SELECT t.* FROM sports_teams t JOIN sports_team_members m ON m.team = t.id WHERE m.user = ? ORDER BY t.created', user).map(t => this.teamOut(t)); }
  makeTeam(user, body) {
    const name = this.text(body.name, 24);
    if (!/^[\p{L}\p{N}][\p{L}\p{N} .'&-]{1,23}$/u.test(name)) this.refuse(400, 'Pick a team name of 2 to 24 letters and numbers.');
    if (this.store.get('SELECT 1 FROM sports_teams WHERE name = ?', name)) this.refuse(409, 'That name is taken.');
    if (this.store.get('SELECT COUNT(*) AS n FROM sports_teams WHERE owner = ?', user).n >= 3) this.refuse(409, 'You can lead 3 teams.');
    const teamId = id();
    this.store.together(() => { this.store.run('INSERT INTO sports_teams (id, name, owner, look, created) VALUES (?, ?, ?, ?, ?)', teamId, name, user, JSON.stringify(cleanLook(body.look)), this.now()); this.store.run('INSERT INTO sports_team_members (team, user, accepted) VALUES (?, ?, 1)', teamId, user); });
    return this.teamOut(this.team(teamId));
  }
  changeTeam(user, teamId, body) { this.owned(user, teamId); this.store.run('UPDATE sports_teams SET look = ? WHERE id = ?', JSON.stringify(cleanLook(body.look)), teamId); return this.teamOut(this.team(teamId)); }
  invite(user, teamId, name) {
    const t = this.owned(user, teamId), other = this.store.get('SELECT id FROM users WHERE name = ? AND guest = 0', this.text(name, 24)) ?? this.refuse(404, 'Nobody here has that name.');
    if (this.members(t.id).length >= 10) this.refuse(409, 'A team has at most 10 people.');
    this.store.run('INSERT OR IGNORE INTO sports_team_members (team, user) VALUES (?, ?)', t.id, other.id);
    this.tell(other.id, { t: 'sports', what: 'team', name: t.name, from: this.nameOf(user) });
    return this.teamOut(t);
  }
  accept(user, teamId) { if (!this.store.run('UPDATE sports_team_members SET accepted = 1 WHERE team = ? AND user = ?', teamId, user).changes) this.refuse(404, 'That team is gone.'); return this.teamOut(this.team(teamId)); }
  leaveTeam(user, teamId, who = user) {
    const t = this.team(teamId);
    if (who !== user && t.owner !== user) this.refuse(403, 'Only the captain can do that.');
    if (this.store.all("SELECT players FROM sports_entries e JOIN sports_tournaments t ON t.id = e.tournament WHERE t.status IN ('open', 'on') AND e.entrant = ?", teamId).some(e => JSON.parse(e.players).includes(who))) this.refuse(409, 'The team is in a tournament with them. Take it out first.');
    if (who === t.owner) this.store.run('DELETE FROM sports_teams WHERE id = ?', teamId); else this.store.run('DELETE FROM sports_team_members WHERE team = ? AND user = ?', teamId, who);
  }

  // Tournaments --------------------------------------------------------------------------------------------------
  get(tournamentId) { return this.store.get('SELECT * FROM sports_tournaments WHERE id = ?', tournamentId) ?? this.refuse(404, 'That tournament is gone.'); }
  entries(tournamentId) { return this.store.all('SELECT * FROM sports_entries WHERE tournament = ? ORDER BY rating DESC, at', tournamentId).map(e => ({ ...e, players: JSON.parse(e.players) })); }
  out(t, whole = true) {
    const entries = this.entries(t.id);
    return { id: t.id, name: t.name, kind: t.kind, size: t.size, court: t.court, most: t.most, starts: t.starts, status: t.status, official: !!t.official, by: t.by, season: t.season, count: entries.length,
      ...(whole ? { entries: entries.map(e => ({ id: e.entrant, name: e.name, players: e.players.map(p => ({ id: p, name: this.nameOf(p) })), look: t.size > 1 ? JSON.parse(this.store.get('SELECT look FROM sports_teams WHERE id = ?', e.entrant)?.look ?? '{}') : null })), bracket: t.bracket ? JSON.parse(t.bracket) : null } : {}) };
  }
  list() { return this.store.all("SELECT * FROM sports_tournaments ORDER BY status = 'done' OR status = 'off', starts DESC LIMIT 60").map(t => this.out(t, false)); }
  create(user, body, official = false) {
    const name = this.text(body.name, 40) || this.refuse(400, 'Give it a name.'), size = [1, 2, 3, 5].includes(body.size) ? body.size : 1, most = [2, 4, 8, 16, 32, 64].includes(body.most) ? body.most : 16, starts = Number(body.starts);
    if (!(starts >= this.now() - 60000 && starts < this.now() + 90 * 86400000)) this.refuse(400, 'Pick a start within the next 90 days.');
    if (!official && this.store.get("SELECT COUNT(*) AS n FROM sports_tournaments WHERE by = ? AND status IN ('open', 'on')", user).n >= 2) this.refuse(409, 'You’re already hosting 2 tournaments.');
    const tournamentId = id();
    this.store.run('INSERT INTO sports_tournaments (id, name, kind, size, court, most, starts, official, by, season, created) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)', tournamentId, name, body.kind === 'double' ? 'double' : 'single', size, body.court === 'full' ? 'full' : 'half', most, starts, official ? 1 : 0, user, this.progress.season().id, this.now());
    return this.out(this.get(tournamentId));
  }
  enter(user, tournamentId, body = {}) {
    const t = this.get(tournamentId);
    if (t.status !== 'open') this.refuse(409, 'It’s too late to sign up.');
    const entries = this.entries(t.id);
    if (entries.length >= t.most) this.refuse(409, 'It’s full.');
    let entrant = user, name = this.nameOf(user), players = [user];
    if (t.size > 1) {
      const team = this.owned(user, String(body.team)), accepted = this.members(team.id).filter(m => m.accepted).map(m => m.user);
      players = [...new Set(Array.isArray(body.players) ? body.players : accepted.slice(0, t.size))];
      if (players.length !== t.size || !players.every(p => accepted.includes(p))) this.refuse(400, `Pick ${t.size} people from the team.`);
      entrant = team.id; name = team.name;
    }
    if (entries.some(e => e.players.some(p => players.includes(p)))) this.refuse(409, 'One of you is in it already.');
    const kept = players.find(p => !this.mayPlay(p)); if (kept) this.refuse(403, `${this.nameOf(kept)} can’t go onto the court yet.`);
    this.store.run('INSERT INTO sports_entries (tournament, entrant, name, players, rating, at) VALUES (?, ?, ?, ?, ?, ?)', t.id, entrant, name, JSON.stringify(players), Math.round(players.reduce((n, p) => n + this.progress.player(p).rating, 0) / players.length), this.now());
    return this.out(this.get(t.id));
  }
  withdraw(user, tournamentId) {
    const t = this.get(tournamentId), e = this.entries(t.id).find(one => one.entrant === user || (t.size > 1 && this.store.get('SELECT owner FROM sports_teams WHERE id = ?', one.entrant)?.owner === user)) ?? this.refuse(404, 'You’re not in it.');
    if (t.status !== 'open') this.refuse(409, 'It’s started. Not turning up counts as losing.');
    this.store.run('DELETE FROM sports_entries WHERE tournament = ? AND entrant = ?', t.id, e.entrant);
    return this.out(t);
  }
  everyone(t) { return new Set(this.entries(t.id).flatMap(e => e.players)); }
  save(t, bracket) {
    for (const g of ready(bracket)) g.since ??= this.now();
    this.store.run('UPDATE sports_tournaments SET bracket = ? WHERE id = ?', JSON.stringify(bracket), t.id);
    for (const user of this.everyone(t)) this.tell(user, { t: 'sports', what: 'bracket', tournament: t.id, name: t.name });
    if (bracket.champion) this.done(t, bracket);
  }
  begin(t) {
    const entries = this.entries(t.id);
    if (entries.length < 2) { this.store.run("UPDATE sports_tournaments SET status = 'off' WHERE id = ?", t.id); for (const user of this.everyone(t)) this.tell(user, { t: 'sports', what: 'off', name: t.name }); return; }
    this.store.run("UPDATE sports_tournaments SET status = 'on' WHERE id = ?", t.id);
    this.save(t, makeBracket(entries.map(e => e.entrant), t.kind));
  }
  /** Going to the court for your next game. The first one there opens it. */
  play(user, tournamentId) {
    const t = this.get(tournamentId), bracket = t.bracket && JSON.parse(t.bracket), entries = this.entries(t.id), mine = entries.find(e => e.players.includes(user)) ?? this.refuse(404, 'You’re not in it.');
    const g = bracket && t.status === 'on' ? ready(bracket).find(one => one.a === mine.entrant || one.b === mine.entrant) : null;
    if (!g) this.refuse(409, 'You’ve no game to play right now.');
    const team = g.a === mine.entrant ? 0 : 1, open = [...this.games.all.values()].find(one => one.tournament === t.id && one.game === g.id && one.state !== 'over');
    if (open) { if (open.state !== 'lobby') this.refuse(409, 'It’s being played.'); this.games.busy(user); this.games.sit(open, user, team); return; }
    const looks = t.size > 1 ? [g.a, g.b].map(e => JSON.parse(this.store.get('SELECT look FROM sports_teams WHERE id = ?', e)?.look ?? 'null')) : null;
    const made = this.games.make(user, { size: t.size, court: t.court, open: true }, { tournament: t.id, game: g.id, looks, names: [g.a, g.b].map(e => entries.find(one => one.entrant === e).name) });
    made.people.get(user).team = team; this.games.news(made);
  }
  /** The other side didn't come. */
  claim(user, tournamentId) {
    const t = this.get(tournamentId), bracket = t.bracket && JSON.parse(t.bracket), mine = this.entries(t.id).find(e => e.players.includes(user)), g = bracket && mine && ready(bracket).find(one => one.a === mine.entrant || one.b === mine.entrant);
    const here = [...this.games.all.values()].find(one => one.tournament === t.id && one.game === g?.id && one.state === 'lobby'), team = g?.a === mine?.entrant ? 0 : 1;
    if (!g || !here || [...here.people.values()].filter(p => p.team === team).length < t.size) this.refuse(409, 'Your whole side has to be on the court.');
    if ([...here.people.values()].filter(p => p.team !== team).length >= t.size) this.refuse(409, 'They’re here. Play them.');
    if (this.now() - g.since < LATE) this.refuse(409, `They have ${Math.ceil((LATE - (this.now() - g.since)) / 60000)} more minutes to turn up.`);
    this.games.tell(here, { t: 'game', what: 'left' }); this.games.close(here);
    this.result(t.id, g.id, mine.entrant);
  }
  result(tournamentId, gameId, entrant) { const t = this.get(tournamentId); if (t.status !== 'on') this.refuse(409, 'It isn’t being played.'); const bracket = JSON.parse(t.bracket); try { report(bracket, gameId, entrant); } catch (error) { this.refuse(409, error.message); } this.save(t, bracket); }
  /** A game the server played has ended. */
  ended(g, winner) { if (!g.tournament) return; const bracket = JSON.parse(this.get(g.tournament).bracket), one = bracket.games[g.game]; if (one?.winner === undefined) this.result(g.tournament, g.game, winner === 0 ? one.a : one.b); }
  done(t, bracket) {
    this.store.run("UPDATE sports_tournaments SET status = 'done' WHERE id = ?", t.id);
    const entries = this.entries(t.id), full = entries.length >= 4;
    for (const e of entries) for (const user of e.players) if (this.store.get('SELECT 1 FROM users WHERE id = ?', user)) {
      const place = e.entrant === bracket.champion ? 1 : e.entrant === bracket.second ? 2 : 0, won = Object.values(bracket.games).filter(g => g.winner === e.entrant && g.loser).length;
      if (place) this.store.run('INSERT INTO sports_trophies (user, what, place, season, at) VALUES (?, ?, ?, ?, ?)', user, t.name, place, t.season, this.now());
      // A bracket of two or three friends is a fine evening, but it isn't worth a champion's XP. Turning up and losing isn't either.
      if (won) this.progress.award(user, 'tournament', (full ? 1 : 0.2) * (won * 60 + (place === 1 ? 400 : place === 2 ? 200 : 0)) * (t.official ? 1.5 : 1), t.id);
      this.progress.count(user, { tournaments: 1, championships: place === 1 ? 1 : 0 });
      this.tell(user, { t: 'sports', what: 'champion', tournament: t.id, name: t.name, champion: entries.find(o => o.entrant === bracket.champion)?.name, place });
    }
  }
  cancel(user, tournamentId, admin) { const t = this.get(tournamentId); if (!admin && t.by !== user) this.refuse(403, 'Only whoever hosts it can call it off.'); if (['done', 'off'].includes(t.status)) this.refuse(409, 'It’s over already.'); this.store.run("UPDATE sports_tournaments SET status = 'off' WHERE id = ?", t.id); for (const one of this.everyone(t)) this.tell(one, { t: 'sports', what: 'off', name: t.name }); }
  tick() { for (const t of this.store.all("SELECT * FROM sports_tournaments WHERE status = 'open' AND starts <= ?", this.now())) this.begin(t); }
  season(n) { return this.store.all("SELECT user, SUM(place = 1) AS firsts, SUM(place = 2) AS seconds, COUNT(*) AS n FROM sports_trophies WHERE season = ? GROUP BY user ORDER BY firsts DESC, seconds DESC LIMIT 50", n).map(r => ({ id: r.user, name: this.nameOf(r.user), firsts: r.firsts, seconds: r.seconds })); }
}
