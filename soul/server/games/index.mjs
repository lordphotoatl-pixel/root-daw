// The games, joined to Soul's accounts and rooms. app.mjs only knows what's returned from here, and each game only knows its own table.
import { Chips } from './chips.mjs';
import { Blackjack } from './blackjack.mjs';
import { Poker } from './poker.mjs';
import { Football } from './football.mjs';
import { Pong, Codebreaker, Minefield } from './arcade.mjs';
import { Spades } from './spades.mjs';
import { Dominoes } from './dominoes.mjs';
import { Mixdown } from './mixdown.mjs';
import { Tonk } from './tonk.mjs';
import { Ceelo } from './ceelo.mjs';
import { Darts } from './darts.mjs';
import { Pool } from './pool.mjs';
import { Bowling } from './bowling.mjs';
import { Ghostwriter } from './ghostwriter.mjs';
import { FinishBar } from './finishbar.mjs';
import { NameSample } from './namesample.mjs';
import { BeatPads } from './beatpads.mjs';
import { FlipIt } from './flipit.mjs';
import { Karts } from './karts.mjs';

export const GAMES_SPACES = [{ id: 'arcade', kind: 'arcade', name: 'Soul Arcade' }, { id: 'lanes', kind: 'lanes', name: 'Soul Lanes', privacy: 'hall' }, { id: 'karts', kind: 'karts', name: 'Soul Speedway', privacy: 'hall' }, { id: 'casino', kind: 'casino', name: 'Soul Casino', privacy: 'hall', since: 2 }];
const GAMES = { blackjack: Blackjack, poker: Poker, football: Football, pong: Pong, code: Codebreaker, mines: Minefield, spades: Spades, dominoes: Dominoes, mixdown: Mixdown, tonk: Tonk,
  karts: Karts, pool: Pool, bowling: Bowling, darts: Darts, ceelo: Ceelo, ghost: Ghostwriter, sample: NameSample, bars: FinishBar, pads: BeatPads, flip: FlipIt };
const free = t => t.hasRoom ?? t.seats.includes(null), places = t => t.places ?? t.constructor.most;
const TABLES = 16, GRACE = 45000;      // tables in one room, and how long a seat waits for somebody whose connection broke

export function createGames({ store, settings = {}, route, limit, refuse, tell, nameOf, isBlocked, peopleIn, give, tracks }) {
  const chips = new Chips(store), tables = new Map(), seated = new Map(), watching = new Map(), away = new Map();
  let next = 1, closed = false;
  const make = (room, game) => { const t = new GAMES[game]({ chips, refuse, nameOf, tracks, ...settings.games?.[game] }); Object.assign(t, { id: `t${next++}`, room, game, watchers: new Set() }); tables.set(t.id, t); return t; };
  const people = t => t.seats.filter(s => s && !s.bot && !s.gone).map(s => s.id);
  const brief = t => ({ id: t.id, game: t.game, people: people(t).map(id => ({ id, name: nameOf(id) })), most: places(t), open: free(t), watching: t.watchers.size });
  const list = room => [...tables.values()].filter(t => t.room === room).map(brief);
  const tellList = room => { const message = { t: 'play', what: 'tables', tables: list(room) }; for (const user of peopleIn(room)) tell(user, message); };
  /** Everyone at a table gets their own view of it, so nobody's program is ever told what they shouldn't know. */
  const show = (t, user) => { const view = t.view(user); view.seats = view.seats.map(s => s && { ...s, name: s.name ?? nameOf(s.id) }); tell(user, { t: 'play', what: 'table', id: t.id, game: t.game, now: Date.now(), chips: chips.of(user), seated: seated.get(user) === t, names: Object.fromEntries(people(t).map(id => [id, nameOf(id)])), view }); };
  const audience = t => new Set([...people(t), ...t.watchers]);
  const showAll = t => { t.dirty = false; for (const user of audience(t)) show(t, user); };
  const close = t => { for (const user of t.watchers) { watching.delete(user); tell(user, { t: 'play', what: 'closed', id: t.id }); } tables.delete(t.id); tellList(t.room); };

  function unwatch(user) { const t = watching.get(user); if (t) { t.watchers.delete(user); watching.delete(user); } }
  function stand(user, quietly) {
    clearTimeout(away.get(user)); away.delete(user);
    unwatch(user);
    const t = seated.get(user);
    if (!t) return;
    seated.delete(user);
    t.leave(user);
    if (!quietly) tell(user, { t: 'play', what: 'closed', id: t.id, chips: chips.of(user) });
    // Chips still in a hand get settled when it ends, so a table with a hand on it stays until then.
    if (!people(t).length && !t.seats.some(s => s?.gone)) close(t); else { showAll(t); tellList(t.room); }
  }
  function sit(user, room, m) {
    if (!Object.hasOwn(GAMES, m.game)) refuse(400, 'Soul doesn’t have that game.');
    limit('sit ' + user, 20, 0.5);
    const asked = m.table ? tables.get(String(m.table)) : null, now = seated.get(user);
    if (m.table && (!asked || asked.room !== room || asked.game !== m.game)) refuse(404, 'That table is gone.');
    if (now && now.room === room && (asked === now || (!asked && m.fresh !== true && now.game === m.game))) return show(now, user);
    // A free seat somewhere, but not next to anybody they've blocked.
    let t = asked ?? (m.fresh === true ? null : [...tables.values()].find(o => o.room === room && o.game === m.game && people(o).length && free(o) && !people(o).some(p => isBlocked(p, user)))), made = false;
    if (!t) { if ([...tables.values()].filter(o => o.room === room).length >= TABLES) refuse(409, 'There’s no room for another table here.'); t = make(room, m.game); made = true; }
    // The new seat first, so somebody who can't have it keeps the one they had.
    try { t.sit(user, m); } catch (error) { if (made) tables.delete(t.id); throw error; }
    stand(user, true);
    seated.set(user, t);
    showAll(t); tellList(room);
    return undefined;
  }

  const play = {
    list(user, room) { tell(user, { t: 'play', what: 'tables', games: Object.keys(GAMES), tables: list(room), chips: chips.of(user), record: chips.record(user), at: (seated.get(user) ?? watching.get(user))?.id ?? null }); const t = seated.get(user) ?? watching.get(user); if (t) show(t, user); },
    sit,
    stand: user => stand(user),
    watch(user, room, m) { const t = tables.get(String(m.table)); if (!t || t.room !== room) refuse(404, 'That table is gone.'); if (seated.get(user) === t) return show(t, user); stand(user, true); t.watchers.add(user); watching.set(user, t); tellList(room); return show(t, user); },
    /** In some games whoever is watching has a vote as well. */
    act(user, room, m) { const t = seated.get(user) ?? (watching.get(user)?.crowd ? watching.get(user) : null) ?? refuse(409, 'Sit down first.'); if (seated.get(user) === t) t.act(user, m, Date.now()); else t.crowd(user, m, Date.now()); if (t.dirty) showAll(t); },
    refill(user, room) { if (!chips.refill(user)) refuse(409, 'You can top up once a day, when you have fewer than 1,000 chips.'); play.list(user, room); },
  };
  const on = { play(c, m) { if (typeof m.do !== 'string' || !Object.hasOwn(play, m.do)) refuse(400, 'That didn’t make sense.'); play[m.do](c.user.id, c.room, m); } };
  route('GET', '/games', ({ user }) => ({ chips: chips.of(user.id), record: chips.record(user.id) }));
  // What a game is playing, for whoever is at its table and only while it plays. Neither the address nor the file says what it is.
  route('GET', '/games/clip/:clip', ({ req, res, user, params }) => { const t = seated.get(user.id) ?? watching.get(user.id), id = t?.hears?.(user.id, params.clip), track = id && tracks().get(id); if (!track) refuse(404, 'That isn’t playing any more.'); return give(req, res, track.sha, 'clip'); });

  const beat = live => () => {
    const now = Date.now();
    for (const t of [...tables.values()]) if (!!t.constructor.live === live) {
      try { t.tick(now); } catch (error) { console.error(error); }      // one broken table mustn't stop the others
      if (!people(t).length && !t.seats.some(s => s?.gone)) { close(t); continue; }
      if (t.dirty) showAll(t);
      if (live && ['on', 'ready'].includes(t.phase) && (t.beats = (t.beats ?? 0) + 1) % 2) { const message = { t: 'play', what: 'frame', id: t.id, f: t.frame() }; for (const user of audience(t)) tell(user, message); }
    }
    // Somebody a table sent away for not playing.
    for (const [user, t] of seated) if (!!t.constructor.live === live && !people(t).includes(user)) { seated.delete(user); tell(user, { t: 'play', what: 'closed', id: t.id, why: 'You got up, because you weren’t playing.', chips: chips.of(user) }); tellList(t.room); }
  };
  const timers = [setInterval(beat(true), 1000 / 30), setInterval(beat(false), 200), setInterval(() => chips.tidy(), 3600000)];
  timers.forEach(t => t.unref());
  return { on, chips, tables,
    /** Called as people go into and out of rooms. */
    entered(s, user) { clearTimeout(away.get(user.id)); away.delete(user.id); const t = seated.get(user.id); if (t && t.room !== s.id) stand(user.id); play.list(user.id, s.id); },
    left(room, user, gone) {
      if (closed) return;      // chips on tables go back to people when the server starts again
      unwatch(user);
      if (seated.get(user)?.room !== room) return;
      if (!gone) return stand(user, true);
      clearTimeout(away.get(user)); const timer = setTimeout(() => stand(user, true), settings.grace ?? GRACE); timer.unref(); away.set(user, timer);
      return undefined;
    },
    close() { closed = true; timers.forEach(clearInterval); away.forEach(clearTimeout); } };
}
