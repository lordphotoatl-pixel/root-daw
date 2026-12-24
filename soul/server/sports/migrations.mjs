// What the gym and the court add to Soul's database. Each step runs once, in order, all of it or none of it.
// `back` undoes a step; `node tools/sports.mjs migrate-back` uses it, and nothing else does.
export const MIGRATIONS = [
  { id: 1, name: 'sports', sql: `
CREATE TABLE sports_players (user TEXT PRIMARY KEY REFERENCES users(id) ON DELETE CASCADE, xp INTEGER NOT NULL DEFAULT 0,
  strength REAL NOT NULL DEFAULT 25, stamina REAL NOT NULL DEFAULT 25, speed REAL NOT NULL DEFAULT 25, agility REAL NOT NULL DEFAULT 25, jumping REAL NOT NULL DEFAULT 25,
  rating INTEGER NOT NULL DEFAULT 1000, rated INTEGER NOT NULL DEFAULT 0, peak INTEGER NOT NULL DEFAULT 1000, streak INTEGER NOT NULL DEFAULT 0, claimed TEXT NOT NULL DEFAULT '');
CREATE TABLE sports_stats (user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, key TEXT NOT NULL, value INTEGER NOT NULL, PRIMARY KEY (user, key));
CREATE TABLE sports_days (user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, day TEXT NOT NULL, key TEXT NOT NULL, value INTEGER NOT NULL, PRIMARY KEY (user, day, key));
CREATE TABLE sports_xp (id INTEGER PRIMARY KEY, user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, source TEXT NOT NULL, ref TEXT NOT NULL, amount INTEGER NOT NULL, day TEXT NOT NULL, at INTEGER NOT NULL, UNIQUE (user, source, ref));
CREATE TABLE sports_workouts (id INTEGER PRIMARY KEY, user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, station TEXT NOT NULL, level TEXT NOT NULL, score INTEGER NOT NULL, counted INTEGER NOT NULL, day TEXT NOT NULL, at INTEGER NOT NULL);
CREATE TABLE sports_partners (user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, other TEXT NOT NULL, PRIMARY KEY (user, other));
CREATE TABLE sports_matches (id TEXT PRIMARY KEY, mode TEXT NOT NULL, size INTEGER NOT NULL, court TEXT NOT NULL, ranked INTEGER NOT NULL, home INTEGER NOT NULL, away INTEGER NOT NULL, winner INTEGER, seconds INTEGER NOT NULL, tournament TEXT, game TEXT, at INTEGER NOT NULL);
CREATE TABLE sports_played (match TEXT NOT NULL REFERENCES sports_matches(id) ON DELETE CASCADE, user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, team INTEGER NOT NULL, won INTEGER NOT NULL, stayed INTEGER NOT NULL, line TEXT NOT NULL, PRIMARY KEY (match, user));
CREATE TABLE sports_teams (id TEXT PRIMARY KEY, name TEXT NOT NULL UNIQUE COLLATE NOCASE, owner TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, look TEXT NOT NULL, created INTEGER NOT NULL);
CREATE TABLE sports_team_members (team TEXT NOT NULL REFERENCES sports_teams(id) ON DELETE CASCADE, user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, accepted INTEGER NOT NULL DEFAULT 0, PRIMARY KEY (team, user));
CREATE TABLE sports_tournaments (id TEXT PRIMARY KEY, name TEXT NOT NULL, kind TEXT NOT NULL, size INTEGER NOT NULL, court TEXT NOT NULL, most INTEGER NOT NULL, starts INTEGER NOT NULL, status TEXT NOT NULL DEFAULT 'open', bracket TEXT, official INTEGER NOT NULL DEFAULT 0, by TEXT, season INTEGER NOT NULL, created INTEGER NOT NULL);
CREATE TABLE sports_entries (tournament TEXT NOT NULL REFERENCES sports_tournaments(id) ON DELETE CASCADE, entrant TEXT NOT NULL, name TEXT NOT NULL, players TEXT NOT NULL, rating INTEGER NOT NULL, at INTEGER NOT NULL, PRIMARY KEY (tournament, entrant));
CREATE TABLE sports_trophies (id INTEGER PRIMARY KEY, user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, what TEXT NOT NULL, place INTEGER NOT NULL, season INTEGER NOT NULL, at INTEGER NOT NULL);
CREATE TABLE sports_seasons (id INTEGER PRIMARY KEY, began INTEGER NOT NULL, ends INTEGER NOT NULL, closed INTEGER NOT NULL DEFAULT 0);
CREATE TABLE sports_access (user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, feature TEXT NOT NULL, until INTEGER, source TEXT NOT NULL, at INTEGER NOT NULL, PRIMARY KEY (user, feature));
CREATE TABLE sports_settings (key TEXT PRIMARY KEY, value TEXT NOT NULL);
CREATE TABLE sports_flags (id INTEGER PRIMARY KEY, user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, why TEXT NOT NULL, at INTEGER NOT NULL, closed INTEGER NOT NULL DEFAULT 0);
CREATE INDEX sportsXpByDay ON sports_xp (user, day, source);
CREATE INDEX sportsWorkoutsByStation ON sports_workouts (station, counted, score);
CREATE INDEX sportsPlayedByUser ON sports_played (user);
CREATE INDEX sportsMatchesAt ON sports_matches (at);`,
  back: ['flags', 'settings', 'access', 'seasons', 'trophies', 'entries', 'tournaments', 'team_members', 'teams', 'played', 'matches', 'partners', 'workouts', 'xp', 'days', 'stats', 'players'].map(t => `DROP TABLE sports_${t};`).join('\n') },
];

export function migrate(store) {
  store.run('CREATE TABLE IF NOT EXISTS sports_migrations (id INTEGER PRIMARY KEY, name TEXT NOT NULL, at INTEGER NOT NULL)');
  const done = new Set(store.all('SELECT id FROM sports_migrations').map(r => r.id));
  for (const m of MIGRATIONS) if (!done.has(m.id)) store.together(() => { store.script(m.sql); store.run('INSERT INTO sports_migrations (id, name, at) VALUES (?, ?, ?)', m.id, m.name, Date.now()); });
}
export function migrateBack(store) {
  const last = store.get('SELECT MAX(id) AS id FROM sports_migrations').id, m = MIGRATIONS.find(one => one.id === last);
  if (!m) return null;
  store.together(() => { store.script(m.back); store.run('DELETE FROM sports_migrations WHERE id = ?', m.id); });
  return m.name;
}
