// Play chips. They can't be bought, sold, sent to anyone or turned into anything, and nothing here may ever change that.
// Chips on a table are held apart, and only move when a hand is over. If the server stops in the middle of one, everybody gets theirs back.
export const START = 1000;
const DAY = 86400000;

export const MIGRATIONS = [{ id: 1, name: 'games', sql: `
CREATE TABLE games_chips (user TEXT PRIMARY KEY REFERENCES users(id) ON DELETE CASCADE, balance INTEGER NOT NULL CHECK (balance >= 0), held INTEGER NOT NULL DEFAULT 0 CHECK (held >= 0), filled INTEGER NOT NULL DEFAULT 0);
CREATE TABLE games_ledger (id INTEGER PRIMARY KEY, user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, game TEXT NOT NULL, change INTEGER NOT NULL, at INTEGER NOT NULL);
CREATE TABLE games_record (user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, game TEXT NOT NULL, played INTEGER NOT NULL DEFAULT 0, won INTEGER NOT NULL DEFAULT 0, PRIMARY KEY (user, game));
CREATE INDEX gamesLedgerAt ON games_ledger (at);` }];

export function migrate(store) {
  store.run('CREATE TABLE IF NOT EXISTS games_migrations (id INTEGER PRIMARY KEY, name TEXT NOT NULL, at INTEGER NOT NULL)');
  const done = new Set(store.all('SELECT id FROM games_migrations').map(r => r.id));
  for (const m of MIGRATIONS) if (!done.has(m.id)) store.together(() => { store.script(m.sql); store.run('INSERT INTO games_migrations (id, name, at) VALUES (?, ?, ?)', m.id, m.name, Date.now()); });
}

export class Chips {
  constructor(store) {
    this.store = store;
    migrate(store);
    store.run('UPDATE games_chips SET balance = balance + held, held = 0 WHERE held > 0');
  }
  of(user) {
    this.store.run('INSERT INTO games_chips (user, balance) SELECT id, ? FROM users WHERE id = ? ON CONFLICT DO NOTHING', START, user);
    const { balance, held, filled } = this.store.get('SELECT balance, held, filled FROM games_chips WHERE user = ?', user) ?? { balance: 0, held: 0, filled: 0 };
    return { balance, held, refill: balance + held < START && Date.now() - filled >= DAY, next: filled + DAY };
  }
  /** Back up to the starting amount, once a day, for whoever has less. */
  refill(user) {
    if (!this.of(user).refill) return false;
    this.store.run('UPDATE games_chips SET balance = ? - held, filled = ? WHERE user = ?', START, Date.now(), user);
    return true;
  }
  /** Puts chips on a table. False if they don't have that many. */
  hold(user, amount) {
    if (!Number.isInteger(amount) || amount <= 0) return false;
    this.of(user);
    return this.store.run('UPDATE games_chips SET balance = balance - ?1, held = held + ?1 WHERE user = ?2 AND balance >= ?1', amount, user).changes === 1;
  }
  /** What a finished hand did, all of it or none of it: { user, held, now, back }. `held` was on the table, `now` stays there and `back` goes to their balance. */
  settle(game, changes) {
    this.store.together(() => { for (const { user, held, now = 0, back = 0 } of changes) {
      this.store.run('UPDATE games_chips SET held = MAX(0, held - ? + ?), balance = balance + ? WHERE user = ?', held, now, back, user);
      const change = now + back - held;
      if (change) this.store.run('INSERT INTO games_ledger (user, game, change, at) SELECT id, ?, ?, ? FROM users WHERE id = ?', game, change, Date.now(), user);
    } });
  }
  /** Counts a game somebody finished. */
  played(user, game, won) { this.store.run('INSERT INTO games_record (user, game, played, won) SELECT id, ?2, 1, ?3 FROM users WHERE id = ?1 ON CONFLICT (user, game) DO UPDATE SET played = played + 1, won = won + ?3', user, game, won ? 1 : 0); }
  record(user) { return Object.fromEntries(this.store.all('SELECT game, played, won FROM games_record WHERE user = ?', user).map(r => [r.game, { played: r.played, won: r.won }])); }
  tidy() { this.store.run('DELETE FROM games_ledger WHERE at < ?', Date.now() - 90 * DAY); }
}
