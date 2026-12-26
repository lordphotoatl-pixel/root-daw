// The games going on: who's in them, who's looking for one, who's watching, and what comes of it when they end.
import { randomBytes } from 'node:crypto';
import { Match, TICK } from './match.mjs';
import { Horse } from './horse.mjs';
import { Bot } from './bots.mjs';
import { ratingChange, START } from './rules.mjs';
import { dayOf } from './progress.mjs';

const SIZES = [1, 2, 3, 5], GRACE = 30000;
const code = () => [...randomBytes(6)].map(b => 'ABCDEFGHJKLMNPQRSTUVWXYZ23456789'[b % 32]).join('');
const NAMES = ['Kick', 'Snare', 'Hat', 'Clap', 'Tom', 'Rim', 'Cymbal', 'Shaker', 'Cowbell', 'Clave'];

export class Games {
  /** ctx: { store, progress, refuse, nameOf, send(user, message), blocked(a, b), ended(game, result), now } */
  constructor(ctx) { Object.assign(this, ctx); this.now ??= Date.now; this.all = new Map(); this.in = new Map(); this.watching = new Map(); this.queue = new Map(); this.last = this.now(); this.offs = new Map(); this.beat = 0; }
  brief(g) { return { id: g.id, mode: g.mode, size: g.size, court: g.court, ranked: g.ranked, state: g.state, open: !g.code, tournament: g.tournament ?? null, bots: g.bots, target: g.target, minutes: g.minutes, host: g.host, word: g.word, watching: g.watchers.size, people: [...g.people].map(([id, p]) => ({ id, name: this.nameOf(id), team: p.team, ready: p.ready, away: !!p.gone })), score: g.play?.score ?? null }; }
  list() { return [...this.all.values()].filter(g => g.state !== 'over' && !g.code).map(g => this.brief(g)); }
  tell(g, message) { for (const id of [...g.people.keys(), ...g.watchers]) this.send(id, message); }
  /** The state of a game before and after it's played. */
  news(g) { for (const id of [...g.people.keys(), ...g.watchers]) this.send(id, { t: 'game', what: 'lobby', game: { ...this.brief(g), code: g.people.has(id) ? g.code : undefined } }); }
  busy(user) { if (this.in.has(user)) this.refuse(409, 'You’re in a game already.'); this.stopLooking(user); this.stopWatching(user); }

  make(user, { mode = 'match', size = 1, court = 'half', target, minutes, bots = false, open = false, word } = {}, more = {}) {
    this.busy(user);
    if (this.all.size >= 200) this.refuse(409, 'Every court is taken. Try again soon.');
    const s = SIZES.includes(size) ? size : 1, full = court === 'full';
    const g = { id: randomBytes(9).toString('base64url'), mode: mode === 'horse' ? 'horse' : 'match', size: s, court: full ? 'full' : 'half', target: full ? 0 : [7, 11, 15, 21].includes(target) ? target : s === 1 ? 11 : 21, minutes: [3, 5, 8, 12].includes(minutes) ? minutes : full ? 5 : 8,
      word: word === 'PIG' ? 'PIG' : 'HORSE', bots: bots === true, ranked: false, code: open === true ? null : code(), host: user, state: 'lobby', people: new Map(), watchers: new Set(), brains: [], ...more };
    this.all.set(g.id, g);
    this.sit(g, user);
    return g;
  }
  sit(g, user, team) {
    const count = t => [...g.people.values()].filter(p => p.team === t).length;
    team ??= count(0) <= count(1) ? 0 : 1;
    if (g.mode === 'horse' ? g.people.size >= 6 : count(team) >= g.size) this.refuse(409, 'That side is full.');
    g.people.set(user, { team, ready: false, gone: 0 }); this.in.set(user, g); this.news(g);
  }
  join(user, { id, code: said }) {
    const wanted = String(said ?? '').toUpperCase(), g = said ? [...this.all.values()].find(one => one.code === wanted) : this.all.get(id);
    if (!g || (g.code && g.code !== wanted) || g.tournament || g.ranked) this.refuse(404, 'That game is gone.');
    if (g.state !== 'lobby') this.refuse(409, 'It’s started already. You can watch.');
    this.busy(user); this.sit(g, user);
  }
  side(user, team) { const g = this.lobby(user); if (g.tournament || g.mode === 'horse') return; const mine = g.people.get(user), to = team === 1 ? 1 : 0; if (mine.team !== to && [...g.people.values()].filter(p => p.team === to).length >= g.size) this.refuse(409, 'That side is full.'); mine.team = to; this.news(g); }
  lobby(user) { const g = this.in.get(user); if (!g || g.state !== 'lobby') this.refuse(409, 'You’re not waiting for a game.'); return g; }
  start(user) {
    const g = this.lobby(user);
    if (g.tournament) { g.people.get(user).ready = true; this.news(g); if ([...g.people.values()].every(p => p.ready) && g.people.size === g.size * 2) this.begin(g); return; }
    if (g.host !== user) this.refuse(403, 'Whoever made the game starts it.');
    if (g.mode === 'horse') { if (g.people.size < 2) this.refuse(409, 'It takes two.'); } else if (!g.bots && g.people.size < g.size * 2) this.refuse(409, 'Fill both sides, or let computer players in.');
    this.begin(g);
  }
  begin(g) {
    const players = [...g.people].map(([id, p]) => ({ id, name: this.nameOf(id), team: p.team, ...this.progress.body(id) }));
    g.state = 'playing'; g.began = this.now(); g.at = 0; g.ratings = Object.fromEntries(players.map(p => [p.id, p.rating])); g.lines = {}; g.active = {}; g.real = players.map(p => p.id);
    if (g.mode === 'horse') g.play = new Horse({ word: g.word, players: players.map(p => ({ ...p, team: 0 })) });
    else {
      for (const t of [0, 1]) for (let n = players.filter(p => p.team === t).length; n < g.size; ++n) players.push(this.robot(g, t, players));
      g.play = new Match({ court: g.court, target: g.target, seconds: g.minutes * 60, players });
    }
    this.tell(g, { t: 'game', what: 'start', game: this.brief(g), ...this.cast(g) });
  }
  /** What doesn't change while it's played, so it's sent once. */
  cast(g) { const m = g.play.match ?? g.play; return { court: m.court, players: [...m.players.values()].map(p => ({ id: p.id, name: p.name, team: p.team, bot: p.bot })), looks: g.looks ?? null }; }
  robot(g, team, players, skill = 0.45) {
    const id = `bot-${randomBytes(4).toString('hex')}`, taken = new Set(players.map(p => p.name)), name = `${NAMES.find(n => !taken.has(`${n} (computer)`)) ?? 'Drum'} (computer)`;
    const level = 30 + skill * 40;
    g.brains.push(new Bot(id, skill));
    return { id, name, team, bot: true, attrs: { strength: level, stamina: level, speed: level, agility: level, jumping: level } };
  }

  // Shooting around ----------------------------------------------------------------------------------------------
  shootaround(user) {
    this.busy(user);
    let g = [...this.all.values()].find(one => one.mode === 'shootaround' && one.people.size < 10);
    if (!g) { g = { id: randomBytes(9).toString('base64url'), mode: 'shootaround', size: 10, court: 'half', ranked: false, code: null, state: 'playing', people: new Map(), watchers: new Set(), brains: [], play: new Match({ mode: 'free' }), at: 0, began: this.now() }; this.all.set(g.id, g); }
    g.people.set(user, { team: 0, ready: true, gone: 0 }); this.in.set(user, g);
    g.play.add({ id: user, name: this.nameOf(user), team: 0, ...this.progress.body(user) });
    // Whoever is playing already only sees somebody arrive. Starting over would take the ball out of their hands.
    this.send(user, { t: 'game', what: 'start', game: this.brief(g), ...this.cast(g) }); for (const id of [...g.people.keys(), ...g.watchers]) if (id !== user) this.send(id, { t: 'game', what: 'cast', ...this.cast(g) });
  }

  // Finding a game -----------------------------------------------------------------------------------------------
  look(user, { size = 1, court = 'half', ranked = false, bots = false } = {}) {
    this.busy(user);
    if (!SIZES.includes(size)) this.refuse(400, 'There’s no such game.');
    this.queue.set(user, { user, key: `${size} ${court === 'full' ? 'full' : 'half'} ${ranked === true}`, rating: this.progress.player(user).rating, since: this.now(), bots: bots === true && ranked !== true });
    this.send(user, { t: 'game', what: 'looking', on: true });
  }
  stopLooking(user) { if (this.queue.delete(user)) this.send(user, { t: 'game', what: 'looking', on: false }); }
  pair() {
    const groups = Map.groupBy([...this.queue.values()], q => q.key), now = this.now();
    for (const [key, list] of groups) {
      const [size, court, ranked] = key.split(' '), need = size * 2;
      list.sort((a, b) => a.rating - b.rating);
      for (let i = 0; i + need <= list.length;) {
        const some = list.slice(i, i + need), patience = 120 + 20 * Math.min(...some.map(q => (now - q.since) / 1000));
        if (some.at(-1).rating - some[0].rating > patience || some.some((a, n) => some.slice(n + 1).some(b => this.blocked(a.user, b.user)))) { ++i; continue; }
        list.splice(i, need);
        this.put(some, Number(size), court, ranked === 'true');
      }
      // Whoever said computer players are fine doesn't wait for ever.
      const waiting = list.filter(q => q.bots && now - q.since > 15000);
      if (waiting.length) this.put(waiting.slice(0, need), Number(size), court, false, true);
    }
  }
  put(some, size, court, ranked, bots = false) {
    for (const q of some) this.queue.delete(q.user);
    const g = this.make(some[0].user, { size, court, bots, open: true }, { ranked });
    // Best with worst, so the sides come out even.
    some.slice(1).forEach((q, i) => this.sit(g, q.user, some.length > size || !bots ? [1, 1, 0, 0, 1, 1, 0, 0, 1][i] : undefined));
    this.begin(g);
  }

  // Watching -----------------------------------------------------------------------------------------------------
  watch(user, id, may) {
    const g = this.all.get(id);
    if (!g || g.state !== 'playing' || (g.code && !may?.(g))) this.refuse(404, 'That game is gone.');
    if (g.watchers.size >= 60) this.refuse(409, 'The stands are full.');
    this.busy(user); g.watchers.add(user); this.watching.set(user, g);
    this.send(user, { t: 'game', what: 'start', watching: true, game: this.brief(g), ...this.cast(g) });
  }
  stopWatching(user) { const g = this.watching.get(user); if (g) { g.watchers.delete(user); this.watching.delete(user); } }

  // Coming and going ---------------------------------------------------------------------------------------------
  /** Someone's line dropped. They have a while to come back before a computer player takes over. */
  dropped(user) {
    this.queue.delete(user); this.stopWatching(user);
    const g = this.in.get(user);
    if (!g) return;
    if (g.state !== 'playing' || g.mode === 'shootaround') { this.quit(user); return; }
    g.people.get(user).gone = this.now();
    (g.play.match ?? g.play).input(user, {});
  }
  back(user) {
    const g = this.in.get(user);
    if (!g) return;
    const p = g.people.get(user); if (p) p.gone = 0;
    if (g.state === 'playing') this.send(user, { t: 'game', what: 'start', game: this.brief(g), ...this.cast(g) }); else this.send(user, { t: 'game', what: 'lobby', game: { ...this.brief(g), code: g.code } });
  }
  quit(user) {
    this.stopLooking(user); this.stopWatching(user);
    const g = this.in.get(user);
    if (!g) return;
    this.in.delete(user);
    this.send(user, { t: 'game', what: 'left' });
    if (g.state === 'lobby' || g.mode === 'shootaround') {
      g.people.delete(user); g.play?.remove(user);
      if (!g.people.size) this.close(g); else { if (g.host === user) g.host = [...g.people.keys()][0]; this.news(g); if (g.mode === 'shootaround') this.tell(g, { t: 'game', what: 'cast', ...this.cast(g) }); }
      return;
    }
    if (g.state !== 'playing') return;
    const { team } = g.people.get(user);
    g.people.delete(user);
    if (g.mode === 'horse') { g.play.leave(user); return; }
    const p = g.play.players.get(user);
    g.lines[user] = p.line; g.active[user] = p.active; (g.left ??= new Map()).set(user, team);
    g.play.remove(user);
    if (![...g.people.values()].some(o => o.team === team)) { g.play.finish(1 - team, 'forfeit'); return; }
    const robot = this.robot(g, team, [...g.play.players.values()]);
    g.play.add(robot);
    this.tell(g, { t: 'game', what: 'cast', ...this.cast(g) });
  }
  close(g) { g.state = 'over'; this.all.delete(g.id); for (const id of g.people.keys()) if (this.in.get(id) === g) this.in.delete(id); for (const id of g.watchers) this.watching.delete(id); }

  // Playing ------------------------------------------------------------------------------------------------------
  input(user, m) { const g = this.in.get(user); if (g?.state === 'playing') g.play.input(user, m); }
  act(user, m) {
    const g = this.in.get(user);
    if (g?.state !== 'playing') return;
    // Between two ticks counts too: a shot is judged by when the message came, not by the tick after it.
    const at = (g.play.match ?? g.play).now + Math.max(0, Math.min(50, this.now() - this.last));
    g.play.act(user, String(m.act), { at, held: m.held, side: m.side, kind: String(m.kind ?? ''), x: m.x, z: m.z });
  }
  /** Moves every game on by the time that has passed. Meant to be called about 30 times a second. */
  step(passed) {
    const now = this.now(), dt = passed ?? Math.min(0.25, (now - this.last) / 1000);
    this.last = now; this.beat++;
    if (this.beat % 30 === 0 && this.queue.size) this.pair();
    for (const g of [...this.all.values()]) {
      if (g.state !== 'playing') continue;
      for (const [id, p] of g.people) if (p.gone && now - p.gone > GRACE) this.quit(id);
      g.at += dt;
      while (g.at >= TICK) { g.at -= TICK; for (const b of g.brains) b.think(g.play); g.play.step(TICK); }
      const events = g.play.take();
      for (const e of events) if (e.what === 'shot' && e.shot === 'jump' && g.ranked) this.steady(e.id, e.off);
      if (events.length || this.beat % 2 === 0) this.tell(g, { t: 'game', what: 'tick', s: g.play.picture(), ...(events.length ? { e: events } : {}) });
      if (g.play.phase === 'over') this.over(g);
    }
  }
  /** Nobody lets go within a few milliseconds of the same moment thirty times running. */
  steady(user, off) {
    const list = this.offs.get(user) ?? []; list.push(off); if (list.length > 30) list.shift(); this.offs.set(user, list);
    if (list.length < 30) return;
    const mean = list.reduce((a, b) => a + b, 0) / 30, spread = Math.sqrt(list.reduce((a, b) => a + (b - mean) ** 2, 0) / 30);
    if (spread < 5) this.progress.flag(user, 'shot timing steadier than a person’s');
  }
  over(g) {
    const { progress, store } = this, seconds = Math.round((this.now() - g.began) / 1000), day = dayOf(this.now()), results = {};
    g.state = 'over';
    if (g.mode === 'horse') {
      const { winner } = g.play, played = g.play.match.now / 1000 > 45;
      for (const id of g.people.keys()) { const won = id === winner; results[id] = { won, xp: 0 }; if (played) { progress.count(id, { horse: 1, horseWins: won ? 1 : 0 }); if (won) results[id].xp = progress.award(id, 'winning', 30, g.id); } }
      this.tell(g, { t: 'game', what: 'over', winner, results });
      this.close(g); return;
    }
    const m = g.play, length = m.now / 1000, sides = new Map([...g.people].map(([id, p]) => [id, p.team])), everyone = new Map([...sides, ...(g.left ?? [])]);
    const people = t => [...everyone].filter(([, team]) => team === t).map(([id]) => id), average = t => people(t).reduce((n, id) => n + g.ratings[id], 0) / (people(t).length || 1), means = [average(0), average(1)], fair = people(0).length && people(1).length;
    store.together(() => {
      store.run('INSERT INTO sports_matches (id, mode, size, court, ranked, home, away, winner, seconds, tournament, game, at) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)', g.id, g.mode, g.size, g.court, g.ranked ? 1 : 0, m.score[0], m.score[1], m.winner, seconds, g.tournament ?? null, g.game ?? null, this.now());
      for (const [id, team] of everyone) store.run('INSERT INTO sports_played (match, user, team, won, stayed, line) VALUES (?, ?, ?, ?, ?, ?)', g.id, id, team, team === m.winner && sides.has(id) ? 1 : 0, sides.has(id) ? 1 : 0, JSON.stringify(m.players.get(id)?.line ?? g.lines[id]));
    });
    for (const [id, team] of everyone) {
      const stayed = sides.has(id), won = stayed && team === m.winner, line = m.players.get(id)?.line ?? g.lines[id], active = m.players.get(id)?.active ?? g.active[id], result = results[id] = { won, xp: 0, line };
      if (g.ranked && fair) { const p = progress.player(id), change = ratingChange(g.ratings[id], means[1 - team], won, p.rated); store.run('UPDATE sports_players SET rating = MAX(100, rating + ?1), rated = rated + 1, peak = MAX(peak, rating + ?1) WHERE user = ?2', change, id); result.rating = change; }
      // Leaving, standing about, and games that are over before they began bring nothing.
      if (!stayed || length < 40 || active < length * 0.2) { result.why = stayed ? 'Too little happened for XP.' : undefined; continue; }
      const against = fair ? Math.max(...people(1 - team).map(o => store.get('SELECT COUNT(*) AS n FROM sports_played a JOIN sports_played b ON b.match = a.match AND b.team != a.team JOIN sports_matches s ON s.id = a.match WHERE a.user = ? AND b.user = ? AND s.at >= ?', id, o, Date.parse(day)).n)) : 0;
      const worth = !fair ? 0.25 : against <= 3 ? 1 : against <= 6 ? 0.5 : 0;      // the same two playing each other all day
      const give = (source, n) => { result.xp += n > 0 ? progress.award(id, source, n * worth, g.id) : 0; };
      give('scoring', line.points * 3); give('assists', line.assists * 6); give('defense', (line.steals + line.blocks) * 7 + line.stops * 3); give('winning', won ? 80 : 20);
      const { made, tried, threesTried, turnovers, ...more } = line;
      if (worth >= 0.5) progress.count(id, { ...more, defense: line.steals + line.blocks, games: 1, wins: won ? 1 : 0 });
    }
    this.tell(g, { t: 'game', what: 'over', winner: m.winner, score: m.score, results });
    this.close(g);
    this.ended?.(g, m.winner);
  }
}
