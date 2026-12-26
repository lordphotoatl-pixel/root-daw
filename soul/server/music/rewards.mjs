// Gear and decor that comes with making music: what everybody has done is counted here, and at some point it brings something for the studio.
// Nothing here can be bought, and none of it does anything a plain one doesn't, so nobody is ahead because of it.
import { REWARDS, rewardFor } from '../layout.mjs';

const TABLES = `
CREATE TABLE IF NOT EXISTS music_counts (user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, key TEXT NOT NULL, n INTEGER NOT NULL, PRIMARY KEY (user, key));
CREATE TABLE IF NOT EXISTS music_done (user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, key TEXT NOT NULL, ref TEXT NOT NULL, day TEXT NOT NULL, PRIMARY KEY (user, key, ref));
CREATE INDEX IF NOT EXISTS musicDoneByDay ON music_done (user, key, day);
CREATE TABLE IF NOT EXISTS music_rewards (user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, reward TEXT NOT NULL, at INTEGER NOT NULL, PRIMARY KEY (user, reward));`;
/** How many of each count in one day, so that doing the same thing over and over brings nothing. */
export const DAILY = { beats: 4, jams: 3, handed: 3, handoffs: 4, shelved: 4, premieres: 2, listened: 3, comments: 4, openmic: 2, battled: 3, battlewins: 2, voted: 6, takes: 4 };

export function createRewards({ store, tell, settings, route, nameOf, peopleIn, refuse }) {
  store.script(TABLES); const now = () => settings.now?.() ?? Date.now();
  const counts = user => Object.fromEntries(store.all('SELECT key, n FROM music_counts WHERE user = ?', user).map(r => [r.key, r.n])), have = user => store.all('SELECT reward FROM music_rewards WHERE user = ?', user).map(r => r.reward);
  /** Somebody did something. `ref` says which one it was, and each counts once. */
  function did(user, key, ref) {
    const who = store.get('SELECT guest FROM users WHERE id = ?', user), day = new Date(now()).toISOString().slice(0, 10); if (!who || who.guest || !Object.hasOwn(DAILY, key)) return;
    if (store.get('SELECT COUNT(*) AS n FROM music_done WHERE user = ? AND key = ? AND day = ?', user, key, day).n >= DAILY[key]) return;
    if (!store.run('INSERT OR IGNORE INTO music_done (user, key, ref, day) VALUES (?, ?, ?, ?)', user, key, String(ref), day).changes) return;
    store.run('INSERT INTO music_counts (user, key, n) VALUES (?1, ?2, 1) ON CONFLICT DO UPDATE SET n = n + 1', user, key); const n = store.get('SELECT n FROM music_counts WHERE user = ? AND key = ?', user, key).n, fresh = [];
    for (const r of REWARDS) if (r.key === key && n >= r.need && store.run('INSERT OR IGNORE INTO music_rewards (user, reward, at) VALUES (?, ?, ?)', user, r.id, now()).changes) fresh.push(r.id);
    tell(user, { t: 'rewards', counts: counts(user), have: have(user), fresh });
  }
  route('GET', '/music/rewards', ({ user }) => ({ counts: counts(user.id), have: have(user.id) }));
  /** What the records and cups in somebody's studio stand for. */
  route('GET', '/music/rewards/:studio', ({ user, params }) => { const { owner } = peopleIn(params.studio).includes(user.id) && store.get('SELECT owner FROM studios WHERE id = ?', params.studio) || {}; if (!owner) refuse(404, 'You aren’t in that studio.'); const c = counts(owner); return { name: nameOf(owner), premieres: c.premieres ?? 0, battlewins: c.battlewins ?? 0 }; });
  return {
    did,
    /** Whether somebody may arrange their studio like this. What stands there already may stay. */
    check(user, layout, before) {
      const many = (list, id) => list.filter(item => rewardFor(item)?.id === id).length, own = new Set(have(user));
      for (const item of layout.items) { const r = rewardFor(item); if (r && !own.has(r.id) && many(layout.items, r.id) > many(before?.items ?? [], r.id)) refuse(403, `${r.name} is still locked. ${r.how} to unlock it.`); }
      return layout;
    } };
}
