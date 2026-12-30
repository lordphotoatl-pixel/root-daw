// The pinball machines. Whoever plays sends only which button at which moment; the same table runs here, so the score is what really happened, and everybody else's screen plays it along.
import { randomInt } from 'node:crypto';
import { Pinball, MOST_TICKS } from '../client/play/pinball.js';
const KEY = /^pinball:\d{1,2}$/, RATE = 480, MOST_EVENTS = 24000, EARLY = RATE * 1.5;

export function createPinball({ store, limit, refuse, tell, tellRoom, nameOf, peopleIn }) {
  store.script('CREATE TABLE IF NOT EXISTS pinball (user TEXT PRIMARY KEY, score INTEGER NOT NULL, at INTEGER NOT NULL)');
  const rooms = new Map(), top = () => store.all('SELECT user, score FROM pinball ORDER BY score DESC, at LIMIT 5').map(r => ({ name: nameOf(r.user), score: r.score }));
  const at = (room, key) => rooms.get(room)?.get(key), mine = (room, user) => [...rooms.get(room) ?? []].find(([, g]) => g.by === user);
  const out = (key, g) => ({ t: 'pin', do: 'on', key, by: { id: g.by, name: nameOf(g.by) }, seed: g.seed, tick: g.game.tick, e: g.done });
  const stop = (room, key) => { const all = rooms.get(room); if (!all?.delete(key)) return; if (!all.size) rooms.delete(room); tellRoom(room, { t: 'pin', do: 'off', key }); };
  const shown = (room, say) => { say({ t: 'pin', do: 'top', top: top() }); for (const [key, g] of rooms.get(room) ?? []) say(out(key, g)); };
  const can = {
    start(c, m) {
      limit('pinball ' + c.user.id, 12, 0.2); if (!KEY.test(m.key)) refuse(400, 'That didn’t make sense.'); const other = at(c.room, m.key); if (other && other.by !== c.user.id) refuse(409, `${nameOf(other.by)} is playing this one.`);
      const had = mine(c.room, c.user.id); if (had && had[0] !== m.key) stop(c.room, had[0]); if (!rooms.has(c.room)) rooms.set(c.room, new Map()); const seed = randomInt(1, 2 ** 31), g = { by: c.user.id, seed, began: Date.now(), game: new Pinball(seed), done: [], used: 0 }; rooms.get(c.room).set(m.key, g);
      tellRoom(c.room, { ...out(m.key, g), top: top() });
    },
    /** What was pressed, and how far the game has come. Nobody's game can run ahead of the clock. */
    e(c, m) {
      const g = at(c.room, m.key); if (!g || g.by !== c.user.id || g.over) return; const { game } = g, tick = Math.floor(Number(m.tick)); if (!(tick >= game.tick) || tick > (Date.now() - g.began) / 1000 * RATE + EARLY || tick > MOST_TICKS || tick - game.tick > RATE * 20) return void stop(c.room, m.key);
      let last = g.done.at(-1)?.[0] ?? 0; const e = []; for (const one of Array.isArray(m.e) ? m.e.slice(0, 200) : []) { const [t, code] = Array.isArray(one) ? one : []; if (!Number.isInteger(t) || t < last || t < game.tick || t > tick || !Number.isInteger(code) || code < 1 || code > 7) return void stop(c.room, m.key); last = t; e.push([t, code]); }
      if (g.done.length + e.length > MOST_EVENTS) return void stop(c.room, m.key); g.done.push(...e); g.used = game.run(g.done, tick, g.used); game.events.length = 0;
      for (const user of peopleIn(c.room)) if (user !== c.user.id) tell(user, { t: 'pin', do: 'e', key: m.key, tick, e }); if (!game.over) return;
      g.over = true; if (!c.user.guest) store.run('INSERT INTO pinball (user, score, at) VALUES (?, ?, ?) ON CONFLICT (user) DO UPDATE SET at = CASE WHEN excluded.score > score THEN excluded.at ELSE at END, score = MAX(score, excluded.score)', c.user.id, game.score, Date.now());
      tellRoom(c.room, { t: 'pin', do: 'over', key: m.key, score: game.score, by: { id: c.user.id, name: c.user.name }, top: top() });
    },
    /** A window that opened later asks what's on. */
    look(c) { limit('pin ' + c.user.id, 8, 1); shown(c.room, m => tell(c.user.id, m)); },
    end(c) { const had = mine(c.room, c.user.id); if (had) stop(c.room, had[0]); } };
  return {
    on: { pin(c, m) { if (!Object.hasOwn(can, m.do)) refuse(400, 'That didn’t make sense.'); can[m.do](c, m); } },
    entered: shown, at,
    /** The furniture was moved: every machine is switched off and on again. */
    rearranged(room) { for (const key of [...rooms.get(room)?.keys() ?? []]) stop(room, key); },
    left(room, user) { const had = mine(room, user); if (had) stop(room, had[0]); }, gone(user) { store.run('DELETE FROM pinball WHERE user = ?', user); } };
}
