// Everything Soul remembers: people, studios, files and what was done to them. SQLite for facts, plain files for sound.
import { DatabaseSync } from 'node:sqlite';
import { mkdirSync } from 'node:fs';
import path from 'node:path';

const SCHEMA = `
CREATE TABLE IF NOT EXISTS users (id TEXT PRIMARY KEY, name TEXT NOT NULL UNIQUE COLLATE NOCASE, pass TEXT, guest INTEGER NOT NULL DEFAULT 0,
  role TEXT NOT NULL DEFAULT '', bio TEXT NOT NULL DEFAULT '', avatar TEXT NOT NULL DEFAULT '{}', banned INTEGER NOT NULL DEFAULT 0, created INTEGER NOT NULL);
CREATE TABLE IF NOT EXISTS tokens (hash TEXT PRIMARY KEY, user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, expires INTEGER NOT NULL);
-- Who signs in through the website: the website's own number for them, never an address or a login.
CREATE TABLE IF NOT EXISTS linked (site TEXT PRIMARY KEY, user TEXT NOT NULL UNIQUE REFERENCES users(id) ON DELETE CASCADE, via TEXT NOT NULL);
CREATE TABLE IF NOT EXISTS friends (a TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, b TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE,
  accepted INTEGER NOT NULL DEFAULT 0, PRIMARY KEY (a, b));
CREATE TABLE IF NOT EXISTS blocks (user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, other TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, PRIMARY KEY (user, other));
CREATE TABLE IF NOT EXISTS studios (id TEXT PRIMARY KEY, owner TEXT REFERENCES users(id) ON DELETE CASCADE, kind TEXT NOT NULL DEFAULT 'studio', name TEXT NOT NULL,
  privacy TEXT NOT NULL DEFAULT 'private', layout TEXT NOT NULL DEFAULT '{}', notes TEXT NOT NULL DEFAULT '', notesRev INTEGER NOT NULL DEFAULT 0, created INTEGER NOT NULL);
CREATE TABLE IF NOT EXISTS members (studio TEXT NOT NULL REFERENCES studios(id) ON DELETE CASCADE, user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE,
  role TEXT NOT NULL, PRIMARY KEY (studio, user));
CREATE TABLE IF NOT EXISTS bans (studio TEXT NOT NULL REFERENCES studios(id) ON DELETE CASCADE, user TEXT NOT NULL, PRIMARY KEY (studio, user));
CREATE TABLE IF NOT EXISTS invites (id TEXT PRIMARY KEY, hash TEXT NOT NULL UNIQUE, studio TEXT NOT NULL REFERENCES studios(id) ON DELETE CASCADE, role TEXT NOT NULL,
  expires INTEGER NOT NULL, uses INTEGER NOT NULL, by TEXT NOT NULL, created INTEGER NOT NULL);
CREATE TABLE IF NOT EXISTS files (id TEXT PRIMARY KEY, studio TEXT NOT NULL REFERENCES studios(id) ON DELETE CASCADE, name TEXT NOT NULL, version INTEGER NOT NULL,
  kind TEXT NOT NULL, size INTEGER NOT NULL, sha TEXT NOT NULL, meta TEXT NOT NULL DEFAULT '{}', by TEXT NOT NULL, at INTEGER NOT NULL);
CREATE TABLE IF NOT EXISTS comments (id TEXT PRIMARY KEY, studio TEXT NOT NULL REFERENCES studios(id) ON DELETE CASCADE, file TEXT REFERENCES files(id) ON DELETE CASCADE,
  seconds REAL, text TEXT NOT NULL, done INTEGER NOT NULL DEFAULT 0, by TEXT NOT NULL, at INTEGER NOT NULL);
CREATE TABLE IF NOT EXISTS cards (id TEXT PRIMARY KEY, studio TEXT NOT NULL REFERENCES studios(id) ON DELETE CASCADE, col TEXT NOT NULL, text TEXT NOT NULL,
  place REAL NOT NULL, by TEXT NOT NULL, at INTEGER NOT NULL);
CREATE TABLE IF NOT EXISTS projects (id TEXT PRIMARY KEY, studio TEXT NOT NULL REFERENCES studios(id) ON DELETE CASCADE, name TEXT NOT NULL, head TEXT, created INTEGER NOT NULL);
CREATE TABLE IF NOT EXISTS revisions (id TEXT PRIMARY KEY, project TEXT NOT NULL REFERENCES projects(id) ON DELETE CASCADE, number INTEGER NOT NULL, parent TEXT,
  sha TEXT NOT NULL, size INTEGER NOT NULL, message TEXT NOT NULL, by TEXT NOT NULL, at INTEGER NOT NULL);
CREATE TABLE IF NOT EXISTS chat (id INTEGER PRIMARY KEY, studio TEXT NOT NULL REFERENCES studios(id) ON DELETE CASCADE, by TEXT NOT NULL, text TEXT NOT NULL, at INTEGER NOT NULL);
CREATE TABLE IF NOT EXISTS audit (id INTEGER PRIMARY KEY, studio TEXT, by TEXT, what TEXT NOT NULL, detail TEXT NOT NULL DEFAULT '', at INTEGER NOT NULL);
CREATE TABLE IF NOT EXISTS reports (id INTEGER PRIMARY KEY, by TEXT NOT NULL, about TEXT NOT NULL, studio TEXT, reason TEXT NOT NULL, at INTEGER NOT NULL, closed INTEGER NOT NULL DEFAULT 0);
CREATE INDEX IF NOT EXISTS filesByStudio ON files (studio);
CREATE INDEX IF NOT EXISTS chatByStudio ON chat (studio, id);
CREATE INDEX IF NOT EXISTS auditByStudio ON audit (studio, id);
CREATE INDEX IF NOT EXISTS revisionsByProject ON revisions (project);
`;

export function openStore(folder) {
  const blobs = path.join(folder, 'blobs');
  mkdirSync(blobs, { recursive: true });
  const db = new DatabaseSync(path.join(folder, 'soul.db'));
  db.exec('PRAGMA journal_mode = WAL; PRAGMA foreign_keys = ON; PRAGMA busy_timeout = 3000;');
  db.exec(SCHEMA);
  // Since 0.4.3 an invite can have a PIN, and counts the wrong ones.
  const has = new Set(db.prepare('PRAGMA table_info(invites)').all().map(c => c.name)); if (!has.has('pin')) db.exec('ALTER TABLE invites ADD COLUMN pin TEXT'); if (!has.has('wrong')) db.exec('ALTER TABLE invites ADD COLUMN wrong INTEGER NOT NULL DEFAULT 0');
  const ready = new Map();
  const prepare = sql => ready.get(sql) ?? ready.set(sql, db.prepare(sql)).get(sql);
  return {
    folder,
    blob: sha => path.join(blobs, sha),
    get: (sql, ...values) => prepare(sql).get(...values),
    all: (sql, ...values) => prepare(sql).all(...values),
    run: (sql, ...values) => prepare(sql).run(...values),
    script: sql => db.exec(sql),
    /** All of it or none of it. The work must not wait for anything. */
    together(work) {
      db.exec('BEGIN IMMEDIATE');
      try { const result = work(); db.exec('COMMIT'); return result; } catch (error) { db.exec('ROLLBACK'); throw error; }
    },
    /** A copy that's safe to take while people are using it. */
    backup(file) { db.prepare('VACUUM INTO ?').run(file); },
    close: () => db.close(),
  };
}
