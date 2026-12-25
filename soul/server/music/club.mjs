// The stage of the Soul Club: an open mic with a list, and beat battles where the room votes without knowing whose beat is whose.
const { min, max, ceil } = Math, num = (v, low, high, otherwise) => Number.isFinite(v) ? min(high, max(low, v)) : otherwise;
const TIMES = { call: 45, turn: 300, lead: 10, gap: 2, clip: 60, vote: 20, again: 12, show: 9, open: 900, final: 25 }, MOST = 8, WAITING = 20;

export function createClub({ store, settings, refuse, limit, tell, nameOf, isBlocked, isAdmin, peopleIn, text, id, kindOf, tracks, quiet, did, chance = Math.random, ROOM = 'club' }) {
  store.script('CREATE TABLE IF NOT EXISTS battles (id TEXT PRIMARY KEY, winner TEXT NOT NULL, theme TEXT NOT NULL, entries INTEGER NOT NULL, at INTEGER NOT NULL); CREATE INDEX IF NOT EXISTS battlesByWinner ON battles (winner);');
  const time = what => (settings.club?.[what] ?? TIMES[what]) * 1000, person = user => user && { id: user, name: nameOf(user) }, here = user => peopleIn(ROOM).includes(user), account = user => { if (user.guest) refuse(403, 'Make an account to do that.'); };
  const mic = { list: [], called: null, on: null }; let battle = null, timer = null, over = false;

  // What everybody sees ----------------------------------------------------------------------------------------------
  const sound = t => t && { track: t.track, from: t.from, seconds: t.seconds, shape: t.shape }, entry = user => battle?.entries.find(e => e.user === user);
  /** Whose beat is whose stays with the server until the votes are in. */
  const view = user => {
    if (!battle) return null; const b = battle, m = b.match, shown = m && (m.phase === 'result'), side = m && (m.a === user ? 'a' : m.b === user ? 'b' : null);
    return { id: b.id, host: person(b.host), phase: b.phase, theme: b.theme, size: b.size, until: b.until ?? null, entered: !!entry(user), entries: b.entries.map(e => ({ ...person(e.user), out: e.out })), left: b.queue.length + b.through.length, round: b.round,
      match: m && { id: m.id, phase: m.phase, a: sound(entry(m.a)), b: sound(entry(m.b)), starts: m.starts, until: m.until, votes: m.votes.size, voted: m.votes.get(user) ?? null, you: side, again: m.again, ...(shown && { names: { a: person(m.a), b: person(m.b) }, result: m.result }) }, champion: b.champion && person(b.champion), results: b.results.map(r => ({ ...r, a: person(r.a), b: person(r.b), winner: person(r.winner) })) };
  };
  const champ = () => { const last = store.get('SELECT * FROM battles ORDER BY at DESC, rowid DESC LIMIT 1'); return last && { ...person(last.winner), theme: last.theme, at: last.at, wins: store.get('SELECT COUNT(*) AS n FROM battles WHERE winner = ?', last.winner).n }; };
  const show = user => tell(user, { t: 'club', what: 'all', mic: { list: mic.list.map(person), called: mic.called && { ...person(mic.called.user), until: mic.called.until }, on: mic.on && { ...person(mic.on.user), since: mic.on.since, until: mic.on.until, claps: mic.on.claps, backing: mic.on.backing } }, battle: view(user), champ: champ() });
  const showAll = () => { for (const user of peopleIn(ROOM)) show(user); }, everyone = (m, from) => { for (const user of peopleIn(ROOM)) if (!from || !isBlocked(user, from)) tell(user, m); };

  // The open mic -----------------------------------------------------------------------------------------------------
  const free = () => !mic.on && !(battle && battle.phase !== 'open');
  const down = () => { const { on } = mic; if (!on) return; mic.on = null; everyone({ t: 'club', what: 'done', by: person(on.user), claps: on.claps }); if (on.fans.size) did(on.user, 'openmic', String(on.since)); letGo(on.backing?.track); };
  const up = (user, now) => { mic.list = mic.list.filter(u => u !== user); mic.called = null; mic.on = { user, since: now, until: now + time('turn'), claps: 0, fans: new Set(), backing: null }; quiet(ROOM); };
  const letGo = track => { const t = track && tracks.get(track); if (t?.place === 'stage' && mic.on?.backing?.track !== track && !battle?.entries.some(e => e.track === track)) tracks.drop(t); };

  // The battle -------------------------------------------------------------------------------------------------------
  const mix = list => { const out = [...list]; for (let i = out.length - 1; i > 0; --i) { const j = Math.floor(chance() * (i + 1)); [out[i], out[j]] = [out[j], out[i]]; } return out; };
  const closed = () => { const { entries } = battle; battle = null; for (const e of entries) letGo(e.track); };
  /** The next two, or, when one is left, the winner. */
  function pair(now) {
    const b = battle; b.match = null; const gone = u => entry(u)?.out; b.queue = b.queue.filter(u => !gone(u)); b.through = b.through.filter(u => !gone(u)); if (b.queue.length < 2) { b.queue = [...b.queue, ...b.through]; b.through = []; if (b.queue.length > 1) { ++b.round; b.queue = mix(b.queue); } }
    if (b.queue.length < 2) { const [winner] = b.queue; if (!winner) { closed(); return; } b.phase = 'final'; b.champion = winner; b.until = now + time('final'); store.run('INSERT INTO battles (id, winner, theme, entries, at) VALUES (?, ?, ?, ?, ?)', b.id, winner, b.theme, b.entries.length, now); if (b.results.some(r => r.votes[0] + r.votes[1] > 0)) did(winner, 'battlewins', b.id); return; }
    const [x, y] = b.queue.splice(0, 2), [a, o] = chance() < 0.5 ? [x, y] : [y, x], first = now + time('lead'), second = first + entry(a).seconds * 1000 + time('gap'), ends = second + entry(o).seconds * 1000; b.match = { id: id(6), a, b: o, phase: 'play', starts: [first, second], until: ends, votes: new Map(), again: false, result: null };
  }
  const count = m => ['a', 'b'].map(side => [...m.votes.values()].filter(v => v === side).length);
  function settle(now, gone) {
    const b = battle, m = b.match, votes = count(m); let how = 'votes', winner = gone ? (gone === m.a ? m.b : m.a) : votes[0] > votes[1] ? m.a : votes[1] > votes[0] ? m.b : null; if (gone) how = 'left';
    if (!winner && votes[0] + votes[1] > 0 && !m.again) { m.again = true; m.votes.clear(); m.phase = 'vote'; m.until = now + time('again'); return; }
    if (!winner) { how = votes[0] + votes[1] ? 'coin' : 'nobody'; winner = chance() < 0.5 ? m.a : m.b; } const loser = winner === m.a ? m.b : m.a; entry(loser).out = true; b.through.push(winner); m.phase = 'result'; m.result = { winner: winner === m.a ? 'a' : 'b', votes, how }; m.until = now + time('show'); b.results.push({ a: m.a, b: m.b, winner, votes, how }); for (const voter of m.votes.keys()) did(voter, 'voted', m.id);
  }
  /** Whatever is due happens now, and the next look is when something is due again. */
  function look() {
    clearTimeout(timer); if (over) return; const now = Date.now(); let changed = false; const due = at => at !== null && at !== undefined && now >= at - 5;
    if (mic.on && due(mic.on.until)) { down(); changed = true; } if (mic.called && due(mic.called.until)) { const { user } = mic.called; mic.called = null; mic.list = mic.list.filter(u => u !== user); tell(user, { t: 'club', what: 'missed' }); changed = true; }
    if (battle) { const b = battle, m = b.match; if (b.phase === 'open' && due(b.until)) { everyone({ t: 'club', what: 'off', why: 'The battle never got going.' }); closed(); changed = true; } else if (b.phase === 'final' && due(b.until)) { closed(); changed = true; } else if (m && due(m.until)) { if (m.phase === 'play') { m.phase = 'vote'; m.until = now + time('vote'); } else if (m.phase === 'vote') settle(now); else pair(now); changed = true; } }
    if (!mic.called && mic.list.length && free()) { mic.called = { user: mic.list[0], until: now + time('call') }; changed = true; } else if (mic.called && !free()) { mic.called = null; changed = true; }
    if (changed) showAll(); const next = [mic.on?.until, mic.called?.until, battle?.until, battle?.match?.until].filter(t => t > now), wait = next.length ? min(...next) - now : 0; if (wait) { timer = setTimeout(look, max(15, min(60000, wait))); timer.unref(); }
  }

  // What somebody asks for -------------------------------------------------------------------------------------------
  const own = (user, track) => { const t = tracks.get(track); return t && t.by === user ? t : refuse(404, 'That track is gone.'); }, shape = s => typeof s === 'string' && /^[0-9a-f]{40,240}$/.test(s) ? s : ''.padEnd(120, '5'), open = () => battle?.phase === 'open' ? battle : refuse(409, battle ? 'The battle has started already.' : 'There’s no battle open.');
  const can = {
    list(c) { account(c.user); if (mic.on?.user === c.user.id || mic.list.includes(c.user.id)) return; if (mic.list.length >= WAITING) refuse(409, 'The list is full just now.'); mic.list.push(c.user.id); },
    unlist(c) { mic.list = mic.list.filter(u => u !== c.user.id); if (mic.called?.user === c.user.id) mic.called = null; },
    up(c, m, now) { if (mic.called?.user !== c.user.id) refuse(409, 'It isn’t your turn yet.'); up(c.user.id, now); }, down(c) { if (mic.on?.user === c.user.id) down(); },
    /** Music under whoever is at the mic: a track of theirs, from the start. */
    backing(c, m, now) { const { on } = mic; if (on?.user !== c.user.id) refuse(403, 'That’s for whoever is at the mic.'); const was = on.backing; if (!m.track) on.backing = null; else { const t = own(c.user.id, m.track); on.backing = { track: t.id, name: t.name, seconds: num(m.seconds, 1, 900, 900), bpm: num(m.bpm, 40, 240, null), first: num(m.first, 0, 60, 0), start: now + (settings.club?.under ?? 4) * 1000 }; } if (was?.track !== on.backing?.track) letGo(was?.track); },
    clap(c) { limit('claps ' + c.user.id, 10, 4); const { on } = mic; if (!on || on.user === c.user.id) refuse(409, 'Nobody is at the mic.'); ++on.claps; on.fans.add(c.user.id); everyone({ t: 'club', what: 'clap', by: c.user.id, claps: on.claps }, c.user.id); return true; },
    battle(c, m, now) { account(c.user); limit('battle ' + c.user.id, 5, 0.02); if (battle) refuse(409, 'There’s a battle on already.'); battle = { id: id(), host: c.user.id, phase: 'open', theme: text(m.theme, 60), size: num(Math.round(m.size), 2, MOST, MOST), entries: [], queue: [], through: [], round: 0, match: null, results: [], champion: null, until: now + time('open') }; },
    enter(c, m) { account(c.user); const b = open(), t = own(c.user.id, m.track), had = entry(c.user.id), long = num(m.seconds, 1, 900, 60), from = num(m.from, 0, max(0, long - 5), 0); if (!had && b.entries.length >= b.size) refuse(409, 'The battle is full.'); const one = { user: c.user.id, track: t.id, from, seconds: min(time('clip') / 1000, long - from), shape: shape(m.shape), out: false }; if (had) { const was = had.track; Object.assign(had, one); if (was !== t.id) letGo(was); } else b.entries.push(one); },
    withdraw(c) { const b = open(), one = entry(c.user.id); if (!one) return; b.entries.splice(b.entries.indexOf(one), 1); letGo(one.track); },
    start(c, m, now) { const b = open(); if (b.host !== c.user.id) refuse(403, `${nameOf(b.host)} starts it.`); if (b.entries.length < 2) refuse(409, 'It takes two to battle.'); if (mic.on) refuse(409, `${nameOf(mic.on.user)} is at the mic. Start when they’re done.`); if (!peopleIn(ROOM).some(u => !entry(u)) && b.entries.length < 3) refuse(409, 'Somebody else has to be here to vote.'); quiet(ROOM); mic.called = null; b.phase = 'on'; b.until = null; b.round = 1; b.queue = mix(b.entries.map(e => e.user)); for (const e of b.entries) did(e.user, 'battled', b.id); pair(now); },
    vote(c, m) { const { match } = battle ?? {}; if (!match || match.id !== m.match || match.phase === 'result') refuse(409, 'The vote is over.'); if (m.side !== 'a' && m.side !== 'b') refuse(400, 'That didn’t make sense.'); if (match.a === c.user.id || match.b === c.user.id) refuse(403, 'You can’t vote in your own round.'); if (Date.now() < match.starts[1]) refuse(409, 'Hear them both first.'); match.votes.set(c.user.id, m.side); if (match.phase === 'vote' && peopleIn(ROOM).every(u => u === match.a || u === match.b || match.votes.has(u))) match.until = min(match.until, Date.now() + 2500); },
    cancel(c) { if (!battle) return; if (battle.host !== c.user.id && !isAdmin(c.user)) refuse(403, `Only ${nameOf(battle.host)} can call it off.`); closed(); everyone({ t: 'club', what: 'off', why: `${c.user.name} called the battle off.` }); } };

  function away(user, now = Date.now()) {
    let changed = mic.list.includes(user); mic.list = mic.list.filter(u => u !== user); if (mic.called?.user === user) { mic.called = null; changed = true; } if (mic.on?.user === user) { down(); changed = true; }
    if (battle) { const b = battle, one = entry(user), m = b.match; if (b.host === user) { b.host = b.entries.find(e => e.user !== user && here(e.user))?.user ?? peopleIn(ROOM).find(u => u !== user) ?? null; changed = true; if (!b.host) { closed(); return true; } } if (one && b.phase === 'open') { b.entries.splice(b.entries.indexOf(one), 1); letGo(one.track); changed = true; } else if (one && !one.out && b.phase === 'on') { one.out = true; changed = true; if (m && m.phase !== 'result' && (m.a === user || m.b === user)) settle(now, user); else if (m?.phase === 'result') { b.through = b.through.filter(u => u !== user); } } } return changed;
  }
  return {
    get busy() { return mic.on ? `${nameOf(mic.on.user)} is at the mic. The decks are free again afterwards.` : battle && battle.phase !== 'open' ? 'A beat battle is on. The decks are free again afterwards.' : null; },
    on: { club(c, m) { if (kindOf(c.room) !== 'club') refuse(400, 'The stage is in the Soul Club.'); if (!Object.hasOwn(can, m.do)) refuse(400, 'That didn’t make sense.'); limit('club ' + c.user.id, 30, 6); if (can[m.do](c, m, Date.now()) === true) return; showAll(); look(); } },
    mayHear(user, track) { if (!here(user)) return false; const m = battle?.match; return mic.on?.backing?.track === track || !!m && [m.a, m.b].some(u => entry(u)?.track === track); },
    uses: track => mic.on?.backing?.track === track || !!battle?.entries.some(e => e.track === track),
    entered(s, user) { if (s.kind === 'club') show(user.id); }, left(room, user) { if (room === ROOM && away(user)) { showAll(); look(); } },
    gone(user) { store.run('DELETE FROM battles WHERE winner = ?', user); if (away(user)) { showAll(); look(); } }, tidy() { for (const { id: track } of store.all("SELECT id FROM music_tracks WHERE place = 'stage' AND at < ?", Date.now() - 86400000)) letGo(track); }, close() { over = true; clearTimeout(timer); },
  };
}
