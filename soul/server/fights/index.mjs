// The back alley and the training room, joined to Soul: one ring that everybody in the alley watches, a line for it, and in either place
// the computer to spar with, which only you see: one-on-one that's Dapper Dayo, who sells CDs in the alley. All that's kept is which styles somebody has and how well they know them. Nothing can be bought.
import { randomBytes } from 'node:crypto';
import { Fight, TICK } from './fight.mjs';
import { Bot, LEVELS } from './bots.mjs';
import { HEALTH, STYLES } from './rules.mjs';
import { Learning, opened } from './learning.mjs';
export const FIGHT_SPACES = [{ id: 'alley', kind: 'alley', name: 'Back Alley', privacy: 'hall' }, { id: 'dojo', kind: 'dojo', name: 'Training Room', privacy: 'hall' }];
/** Who comes next in a run, and how much health somebody gets back between two of them. */
const RUN = ['easy', 'easy', 'normal', 'normal', 'normal', 'hard'], REST = 45, NAMES = ['Rook', 'Bishop', 'Knuckles', 'Tank', 'Ghost', 'Viper', 'Brick', 'Echo', 'Slim', 'Diesel'];
const word = v => typeof v === 'string' ? v : '';
const GRACE = 10000, CALL = 20000, BREAK = 3500, LINE = 40;

export function createFights({ store, tell, nameOf, refuse, isBlocked, limit, now = Date.now }) {
  const learn = new Learning(store, { now, keeps: user => store.get('SELECT guest FROM users WHERE id = ?', user)?.guest === 0 });
  const here = new Map(), spars = new Map(), calls = new Map(); let ring = null, line = [], beating = null, last = 0, due = 0, count = 0, open = 0;
  const send = (user, f, more = {}) => tell(user, { t: 'game', what: 'fight', f, ...more });
  const has = (g, user) => !!g?.people.has(user), waiting = user => line.find(e => e.includes(user)), busy = user => has(ring, user) || spars.has(user);
  const brief = (g, user) => ({ id: g.id, spar: g.spar ?? null, players: g.play.p.map(p => ({ id: p.id, name: p.name, bot: p.bot, style: p.style, styles: p.styles, open: p.open })), run: g.run ?? null, practice: !!g.play.practice, watching: !has(g, user) });
  function news(only) {
    const ringNow = ring && ring.play.p.map(p => ({ id: p.id, name: p.name })), list = line.map(e => e.map(id => ({ id, name: nameOf(id) })));
    for (const user of only ? [only] : here.keys()) if (here.get(user) === 'alley') send(user, 'news', { ring: ringNow, line: list, calls: [...calls].filter(([, c]) => c.to === user).map(([id]) => ({ id, name: nameOf(id) })), called: calls.get(user)?.to ?? null });
  }
  /** Everybody who's shown a fight: both of them, and for the ring whoever stands around and isn't sparring. */
  const crowd = g => g.spar ? [...g.people.keys()] : [...new Set([...g.people.keys(), ...[...here.keys()].filter(id => here.get(id) === 'alley' && !spars.has(id))])];
  const make = (ids, more = {}) => ({ id: randomBytes(6).toString('base64url'), people: new Map(ids.map(id => [id, { gone: 0 }])), at: 0, ...more });
  const forget = user => { const n = line.length + calls.size; line = line.filter(e => !e.includes(user)); for (const [from, c] of [...calls]) if (from === user || c.to === user) calls.delete(from); return n !== line.length + calls.size; };
  const idle = user => { if (busy(user)) refuse(409, 'You’re in a fight already.'); };
  const present = user => { if (here.get(user) !== 'alley') refuse(409, 'Fights are in the back alley.'); }, inside = user => { if (!here.has(user)) refuse(409, 'Fights are in the back alley and the training room.'); };
  /** Somebody as a fight needs them: the styles they've picked, and which guarded moves of each they've learned. */
  const fighter = (user, all = false) => { const { picked, points } = learn.of(user); return { id: user, name: nameOf(user), styles: picked, open: all ? null : Object.fromEntries(picked.map(s => [s, opened(points[s] ?? 0)])) }; };
  const known = user => send(user, 'known', learn.of(user)), any = list => list[Math.floor(Math.random() * list.length)];

  function begin([a, b]) {
    for (const id of [a, b]) { forget(id); const s = spars.get(id); if (s) end(s, true); }
    ring = make([a, b]); ring.play = new Fight({ players: [a, b].map(id => fighter(id)) });
    for (const user of crowd(ring)) send(user, 'start', { fight: brief(ring, user) }); news(); wake();
  }
  function spar(user, level, against) {
    idle(user); if (spars.size >= 200) refuse(409, 'It’s too busy just now. Try again soon.'); forget(user); const which = Object.hasOwn(LEVELS, level) ? level : 'normal', dayo = which !== 'dummy', id = `bot-${dayo ? 'dayo-' : ''}${randomBytes(4).toString('hex')}`;
    const g = make([user], { spar: which, bot: new Bot(id, which) }); g.play = new Fight({ practice: which === 'dummy', players: [fighter(user, which === 'dummy'), { id, name: `${dayo ? 'Dapper Dayo' : LEVELS[which].name} (computer)`, bot: true, style: Object.hasOwn(STYLES, against) ? against : any(Object.keys(STYLES)) }] }); spars.set(user, g); send(user, 'start', { fight: brief(g, user) }); news(); wake();
  }
  /** One after another, each harder, until somebody loses. A little health comes back in between. */
  function run(user, beaten = 0, health = HEALTH) {
    if (!beaten) { idle(user); if (spars.size >= 200) refuse(409, 'It’s too busy just now. Try again soon.'); forget(user); }
    const which = RUN[Math.min(beaten, RUN.length - 1)], id = `bot-${randomBytes(4).toString('hex')}`, g = make([user], { spar: which, run: { beaten }, bot: new Bot(id, which) });
    g.play = new Fight({ wins: 1, health, players: [fighter(user), { id, name: NAMES[(beaten * 7 + id.charCodeAt(5)) % NAMES.length], bot: true, style: any(Object.keys(STYLES)) }] }); spars.set(user, g); send(user, 'start', { fight: brief(g, user) }); wake();
  }
  /** What everybody in it learned, told only to them. */
  const teach = g => Object.fromEntries(g.play.p.filter(p => !p.bot).map(p => [p.id, learn.taught(p.id, p.taught, g.spar ?? 'person', g.play.winner === p.id)]));
  function end(g, quiet = false) {
    const learned = teach(g), user = [...g.people.keys()][0], me = g.play.of(user), on = g.run && !quiet && g.play.winner === user && g.play.how !== 'left' && here.has(user);
    if (on) { spars.delete(user); send(user, 'won', { learned: learned[user], beaten: g.run.beaten + 1 }); known(user); run(user, g.run.beaten + 1, Math.min(HEALTH, me.health + REST)); return; }
    const lines = Object.fromEntries(g.play.p.map(p => [p.id, { ...p.line, dealt: Math.round(p.line.dealt), name: p.name, wins: p.wins }]));
    const to = crowd(g); if (g.spar) spars.delete([...g.people.keys()][0]); else { ring = null; open = now() + BREAK; }
    if (!quiet) for (const user of to) send(user, 'over', { id: g.id, winner: g.play.winner, how: g.play.how, lines, spar: g.spar ?? null, run: g.run ?? null, practice: !!g.play.practice, learned: learned[user] ?? null });
    for (const user of g.people.keys()) if (here.has(user)) known(user);
    // Whoever sparred sees the ring again.
    if (g.spar && ring) for (const user of g.people.keys()) if (here.get(user) === 'alley') send(user, 'start', { fight: brief(ring, user) });
    news();
  }
  /** Who's next: a pair that agreed to it, or the first two in line who haven't blocked each other. */
  function next() {
    if (ring || now() < open) return;
    for (let i = 0; i < line.length; ++i) {
      const e = line[i]; if (e.some(busy)) continue; if (e.length === 2) { begin(e); return; }
      const o = line.slice(i + 1).find(k => k.length === 1 && !busy(k[0]) && !isBlocked(e[0], k[0])); if (o) { begin([e[0], o[0]]); return; }
    }
  }
  const mine = user => spars.get(user) ?? (has(ring, user) ? ring : null);
  const does = {
    input(user, m) { mine(user)?.play.input(user, m); },
    act(user, m) { mine(user)?.play.act(user, word(m.act)); },
    hello(user) { inside(user); known(user); news(user); const g = mine(user) ?? (here.get(user) === 'alley' ? ring : null); if (g) send(user, 'start', { fight: brief(g, user) }); },
    spar(user, m) { inside(user); limit('spar ' + user, 10, 0.3); spar(user, word(m.level), word(m.against)); },
    run(user) { inside(user); limit('spar ' + user, 10, 0.3); run(user); },
    /** The styles they'll bring from the next fight on: up to three, the first being the one they start in. */
    pick(user, m) { inside(user); limit('style ' + user, 10, 1); learn.pick(user, m.styles); known(user); },
    line(user) { present(user); limit('line ' + user, 10, 0.3); idle(user); if (waiting(user)) return; if (line.length >= LINE) refuse(409, 'The line’s full.'); line.push([user]); news(); wake(); next(); },
    unline(user) { if (forget(user)) news(); },
    call(user, m) {
      present(user); limit('call ' + user, 5, 0.1); idle(user); const to = word(m.to); if (to === user || !here.has(to) || isBlocked(user, to)) refuse(404, 'They aren’t here.'); if (has(ring, to) || spars.has(to)) refuse(409, 'They’re in a fight.');
      if (calls.get(to)?.to === user) { does.answer(user, { from: to, yes: true }); return; }
      calls.set(user, { to, at: now() }); news(user); news(to); wake();
    },
    answer(user, m) {
      const from = word(m.from), c = calls.get(from); if (c?.to !== user) refuse(409, 'That’s over.'); calls.delete(from);
      if (m.yes !== true) { news(user); news(from); send(from, 'no', { name: nameOf(user) }); return; }
      present(user); idle(user); if (busy(from) || !here.has(from)) refuse(409, 'They’re gone.'); forget(user); forget(from); line.unshift([from, user]); news(); wake(); next();
    },
    uncall(user) { const c = calls.get(user); if (calls.delete(user)) { news(user); news(c.to); } },
    quit(user) { const g = mine(user); if (g) { g.play.leave(user); end(g); } },
  };

  function step(dt) {
    const at = now(); count++;
    for (const [from, c] of [...calls]) if (at - c.at > CALL) { calls.delete(from); news(from); news(c.to); }
    for (const g of [...spars.values(), ...ring ? [ring] : []]) {
      for (const [id, p] of g.people) if (p.gone && at - p.gone > GRACE && g.play.phase !== 'over') g.play.leave(id);
      g.at += dt; while (g.at >= TICK) { g.at -= TICK; g.bot?.think(g.play, TICK); g.play.step(TICK); }
      const e = g.play.take(), s = g.play.picture(), m = { s, ...(e.length ? { e } : {}) };
      for (const user of crowd(g)) if (g.people.has(user) || e.length || count % 2 === 0) send(user, 'tick', { id: g.id, ...m });
      if (g.play.phase === 'over') end(g);
    }
    next();
  }
  // Thirty times a second while something's on, and not at all while nothing is.
  function wake() { if (beating) return; last = now(); due = last; const beat = () => { const at = now(); if (at >= due) { const dt = Math.min(0.25, (at - last) / 1000); last = at; due = Math.max(due + 1000 / 30, at - 1000 / 30); step(dt); } if (!ring && !spars.size && !calls.size && !line.length) { beating = null; return; } beating = setTimeout(beat, ring || spars.size ? 8 : 100); beating.unref(); }; beating = setTimeout(beat, 8); beating.unref(); }

  return { state: { here, spars, calls, known: user => learn.of(user), get ring() { return ring; }, get line() { return line; } },
    on(user, m) { if (!Object.hasOwn(does, m.what)) refuse(400, 'That didn’t make sense.'); does[m.what](user, m); },
    entered(s, user) { if (s.kind !== 'alley' && s.kind !== 'dojo') return; here.set(user.id, s.kind); const g = mine(user.id); if (g) g.people.get(user.id).gone = 0; news(); },
    /** gone: their line dropped, and they have a few seconds to come back before it counts as leaving. */
    left(room, user, gone) {
      if (room === 'dojo') { if (here.get(user) !== 'dojo') return; here.delete(user); const s = spars.get(user); if (s) end(s, true); return; } if (room !== 'alley') return; if (here.get(user) === 'alley') here.delete(user); forget(user); const s = spars.get(user); if (s) end(s, true);
      if (has(ring, user)) { if (gone) { ring.people.get(user).gone = now(); ring.play.input(user, {}); if ([...ring.people.values()].every(p => p.gone)) end(ring, true); } else does.quit(user); } news();
    },
    close() { clearTimeout(beating); beating = null; } };
}
