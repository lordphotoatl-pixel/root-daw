// Premieres in the Listening Lounge: a track is put on for a moment, and everybody in the lounge hears it start together. What people feel and say is kept beside the second it was about.
const DAY = 86400000, AHEAD = 14 * DAY, SOON = 60000, GAP = 20000, LEAD = 30000, LONGEST = 900, UPCOMING = 3, MOST_WORDS = 400;
export const FEELINGS = ['fire', 'love', 'wow', 'clap'];
const num = (v, low, high) => Number.isFinite(v) && v >= low && v <= high ? v : null;

export function createPremieres({ store, settings, route, limit, refuse, tell, nameOf, isBlocked, isAdmin, peopleIn, text, id, kindOf, friendsOf, tracks, quiet, did, ROOM = 'lounge' }) {
  const lead = () => settings.premiereLead ?? LEAD, gap = () => settings.premiereGap ?? GAP;
  store.script(`CREATE TABLE IF NOT EXISTS premieres (id TEXT PRIMARY KEY, by TEXT NOT NULL, track TEXT NOT NULL, title TEXT NOT NULL, note TEXT NOT NULL DEFAULT '', seconds REAL NOT NULL, bpm REAL, first REAL, shape TEXT NOT NULL, start INTEGER NOT NULL, at INTEGER NOT NULL, heard INTEGER NOT NULL DEFAULT 0, done INTEGER NOT NULL DEFAULT 0);
    CREATE INDEX IF NOT EXISTS premieresByStart ON premieres (start); CREATE INDEX IF NOT EXISTS premieresByTrack ON premieres (track);
    CREATE TABLE IF NOT EXISTS premiere_words (id TEXT PRIMARY KEY, premiere TEXT NOT NULL, by TEXT NOT NULL, sec REAL NOT NULL, text TEXT NOT NULL, at INTEGER NOT NULL); CREATE INDEX IF NOT EXISTS wordsByPremiere ON premiere_words (premiere, sec);
    CREATE TABLE IF NOT EXISTS premiere_feels (premiere TEXT NOT NULL, sec INTEGER NOT NULL, kind TEXT NOT NULL, n INTEGER NOT NULL, PRIMARY KEY (premiere, sec, kind));
    CREATE TABLE IF NOT EXISTS premiere_bells (premiere TEXT NOT NULL, user TEXT NOT NULL, PRIMARY KEY (premiere, user));`);
  const get = which => store.get('SELECT * FROM premieres WHERE id = ?', String(which)), end = p => p.start + p.seconds * 1000, person = user => ({ id: user, name: nameOf(user) }), everyone = m => { for (const user of peopleIn(ROOM)) tell(user, m); };
  const sees = (user, p) => p.by === user || !isBlocked(user, p.by), count = p => store.get('SELECT COUNT(*) AS n FROM premiere_words WHERE premiere = ?', p.id).n, may = (user, p) => p && sees(user.id, p) ? p : refuse(404, 'That premiere is gone.');
  const out = (p, user) => p && { id: p.id, title: p.title, note: p.note, by: person(p.by), track: p.track, seconds: p.seconds, bpm: p.bpm, first: p.first, shape: p.shape, start: p.start, heard: p.heard, words: count(p), mine: p.by === user, bell: !!store.get('SELECT 1 FROM premiere_bells WHERE premiere = ? AND user = ?', p.id, user) };
  const wordsOf = (p, user) => store.all('SELECT * FROM premiere_words WHERE premiere = ? ORDER BY sec, at', p.id).filter(w => w.by === user || !isBlocked(user, w.by)).map(w => word(w));
  const word = w => ({ id: w.id, by: person(w.by), sec: w.sec, text: w.text }), feelsOf = p => store.all('SELECT sec, SUM(n) AS n FROM premiere_feels WHERE premiere = ? GROUP BY sec ORDER BY sec', p.id).map(f => [f.sec, f.n]);
  /** The one that's on, or else the next to come. */
  const next = (user, now = Date.now()) => store.all('SELECT * FROM premieres WHERE done = 0 AND start > ? ORDER BY start', now - LONGEST * 1000).find(p => end(p) > now && sees(user, p)) ?? null;
  const live = (now = Date.now()) => store.all('SELECT * FROM premieres WHERE done = 0 AND start <= ? ORDER BY start DESC LIMIT 5', now + 3000).find(p => end(p) > now) ?? null;
  const show = user => { const p = next(user), on = p && p.start <= Date.now(); tell(user, { t: 'premiere', what: 'all', next: out(p, user), words: on ? wordsOf(p, user) : [] }); }, showAll = () => { for (const user of peopleIn(ROOM)) show(user); };

  // Time passing ---------------------------------------------------------------------------------------------------
  const began = new Set(), warned = new Set(), ears = new Map(); let timer = null, over = false;
  /** Whatever is due happens now, and the next look is when something is due again. */
  function look() {
    clearTimeout(timer); if (over) return; const now = Date.now(); let soonest = 60000;
    for (const p of store.all('SELECT * FROM premieres WHERE done = 0 AND start < ?', now + SOON + 60000)) {
      if (end(p) <= now) {
        const heard = ears.get(p.id) ?? new Set(); heard.delete(p.by); store.run('UPDATE premieres SET done = 1, heard = ? WHERE id = ?', heard.size, p.id); store.run('DELETE FROM premiere_bells WHERE premiere = ?', p.id); for (const set of [began, warned, ears]) set.delete(p.id);
        everyone({ t: 'premiere', what: 'over', id: p.id, title: p.title, by: person(p.by), heard: heard.size }); showAll(); if (heard.size) { did(p.by, 'premieres', p.id); for (const user of heard) did(user, 'listened', p.id); } continue;
      }
      if (now >= p.start) { if (!began.has(p.id)) { began.add(p.id); quiet(ROOM); showAll(); } const set = ears.get(p.id) ?? new Set(); ears.set(p.id, set); for (const user of peopleIn(ROOM)) if (sees(user, p)) set.add(user); soonest = Math.min(soonest, 4000, end(p) - now); continue; }
      if (now >= p.start - SOON) { if (!warned.has(p.id)) { warned.add(p.id); for (const user of new Set([p.by, ...store.all('SELECT user FROM premiere_bells WHERE premiere = ?', p.id).map(b => b.user)])) if (!peopleIn(ROOM).includes(user)) tell(user, { t: 'premiere', what: 'soon', title: p.title, by: person(p.by), start: p.start, mine: user === p.by }); } soonest = Math.min(soonest, p.start - now); } else soonest = Math.min(soonest, p.start - SOON - now);
    }
    timer = setTimeout(look, Math.max(20, Math.min(60000, soonest))); timer.unref();
  }
  look();
  /** The first moment from `from` on when nothing else is on for that long. */
  const opening = (from, seconds) => { let at = from; for (const p of store.all('SELECT * FROM premieres WHERE done = 0 ORDER BY start')) if (at < end(p) + gap() && at + seconds * 1000 + gap() > p.start) at = Math.ceil((end(p) + gap()) / 60000) * 60000; return at; };

  // Asking and telling ---------------------------------------------------------------------------------------------
  const account = user => { if (user.guest) refuse(403, 'Make an account to do that.'); }, spoken = (p, user, sec, said) => {
    limit('words ' + user.id, 6, 0.5); const t = text(said, 200); if (!t) refuse(400, 'Write something first.'); if (count(p) >= MOST_WORDS) refuse(409, 'There’s no more room for comments on this one.'); const w = { id: id(), premiere: p.id, by: user.id, sec: Math.round(Math.max(0, Math.min(p.seconds, sec)) * 10) / 10, text: t, at: Date.now() };
    store.run('INSERT INTO premiere_words (id, premiere, by, sec, text, at) VALUES (?, ?, ?, ?, ?, ?)', w.id, w.premiere, w.by, w.sec, w.text, w.at); if (p.by !== user.id) did(user.id, 'comments', p.id); return word(w);
  };
  route('GET', '/music/premieres', ({ user }) => { const now = Date.now(), all = store.all('SELECT * FROM premieres WHERE done = 0 ORDER BY start').filter(p => sees(user.id, p)); return { soon: all.filter(p => end(p) > now).map(p => out(p, user.id)), past: store.all('SELECT * FROM premieres WHERE start < ? ORDER BY start DESC LIMIT 200', now).filter(p => end(p) <= now && sees(user.id, p)).slice(0, 60).map(p => out(p, user.id)) }; });
  route('POST', '/music/premieres', ({ user, body }) => {
    account(user); limit('premiere ' + user.id, 10, 0.02); const t = tracks.get(body.track), now = Date.now(); if (!t || t.by !== user.id) refuse(404, 'That track is gone.');
    const seconds = num(body.seconds, 5, LONGEST) ?? refuse(400, 'A premiere is between 5 seconds and 15 minutes long.'), shape = typeof body.shape === 'string' && /^[0-9a-f]{40,240}$/.test(body.shape) ? body.shape : ''.padEnd(120, '5'), soon = now + lead(), start = body.start ? num(body.start, now - 60000, now + AHEAD) ?? refuse(400, 'Pick a moment within the next two weeks.') : soon;
    if (store.get('SELECT COUNT(*) AS n FROM premieres WHERE by = ? AND done = 0', user.id).n >= UPCOMING) refuse(409, `You can have ${UPCOMING} premieres coming up.`);
    const at = Math.max(start, soon), free = opening(at, seconds); if (free !== at) refuse(409, 'The lounge is taken at that moment.', { free });
    const p = { id: id(), by: user.id, track: t.id, title: text(body.title, 80) || t.name, note: text(body.note, 280), seconds, bpm: num(body.bpm, 40, 240), first: num(body.first, 0, 60), shape, start: Math.round(at), at: now };
    store.run('INSERT INTO premieres (id, by, track, title, note, seconds, bpm, first, shape, start, at) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)', p.id, p.by, p.track, p.title, p.note, p.seconds, p.bpm, p.first, p.shape, p.start, p.at);
    for (const f of friendsOf(user.id)) if (!isBlocked(f, user.id) && !peopleIn(ROOM).includes(f)) tell(f, { t: 'premiere', what: 'set', id: p.id, title: p.title, by: person(user.id), start: p.start }); showAll(); look(); return out(get(p.id), user.id);
  });
  route('GET', '/music/premieres/:one', ({ user, params }) => { const p = may(user, get(params.one)); return { ...out(p, user.id), said: p.start <= Date.now() ? wordsOf(p, user.id) : [], feels: feelsOf(p) }; });
  route('POST', '/music/premieres/:one/bell', ({ user, params, body }) => { const p = may(user, get(params.one)); if (p.start < Date.now()) refuse(409, 'It has started already.'); if (body.on === false) store.run('DELETE FROM premiere_bells WHERE premiere = ? AND user = ?', p.id, user.id); else store.run('INSERT OR IGNORE INTO premiere_bells (premiere, user) VALUES (?, ?)', p.id, user.id); return {}; });
  /** Something about a moment of one that has been on already. */
  route('POST', '/music/premieres/:one/words', ({ user, params, body }) => { account(user); const p = may(user, get(params.one)); if (end(p) > Date.now()) refuse(409, 'Say it in the lounge while it’s on.'); const w = spoken(p, user, num(body.sec, 0, p.seconds) ?? 0, body.text); if (p.by !== user.id) tell(p.by, { t: 'premiere', what: 'word', title: p.title, by: w.by }); return w; });
  route('DELETE', '/music/premieres/:one/words/:word', ({ user, params }) => { const p = may(user, get(params.one)), w = store.get('SELECT * FROM premiere_words WHERE id = ? AND premiere = ?', params.word, p.id); if (!w || w.by !== user.id && p.by !== user.id && !isAdmin(user)) refuse(404, 'That comment is gone.'); store.run('DELETE FROM premiere_words WHERE id = ?', w.id); everyone({ t: 'premiere', what: 'unsaid', id: p.id, word: w.id }); return {}; });
  const away = p => { for (const table of ['premiere_words', 'premiere_feels', 'premiere_bells']) store.run(`DELETE FROM ${table} WHERE premiere = ?`, p.id); store.run('DELETE FROM premieres WHERE id = ?', p.id); for (const set of [began, warned, ears]) set.delete(p.id); const t = tracks.get(p.track); if (t?.place === 'lounge' && !store.get('SELECT 1 FROM premieres WHERE track = ?', t.id)) tracks.drop(t); };
  route('DELETE', '/music/premieres/:one', ({ user, params }) => { const p = get(params.one); if (!p || p.by !== user.id && !isAdmin(user)) refuse(404, 'That premiere is gone.'); away(p); showAll(); look(); return {}; });

  const can = {
    feel(c, m, p, now) { if (!FEELINGS.includes(m.kind)) refuse(400, 'That didn’t make sense.'); limit('feel ' + c.user.id, 8, 3); const sec = Math.floor((now - p.start) / 1000); store.run('INSERT INTO premiere_feels (premiere, sec, kind, n) VALUES (?, ?, ?, 1) ON CONFLICT (premiere, sec, kind) DO UPDATE SET n = n + 1', p.id, sec, m.kind); for (const user of peopleIn(ROOM)) if (!isBlocked(user, c.user.id)) tell(user, { t: 'premiere', what: 'feel', id: p.id, by: c.user.id, kind: m.kind, sec }); },
    say(c, m, p, now) { account(c.user); const w = spoken(p, c.user, (now - p.start) / 1000, m.text); for (const user of peopleIn(ROOM)) if (!isBlocked(user, c.user.id)) tell(user, { t: 'premiere', what: 'said', id: p.id, word: w }); } };
  return {
    live, on: { premiere(c, m) { if (kindOf(c.room) !== 'lounge') refuse(400, 'Premieres are in the Listening Lounge.'); if (!Object.hasOwn(can, m.do)) refuse(400, 'That didn’t make sense.'); const now = Date.now(), p = live(now); if (!p || p.start > now || p.id !== m.id || !sees(c.user.id, p)) refuse(409, 'Nothing is on just now.'); can[m.do](c, m, p, now); } },
    /** The sound is given out from just before it starts, so nobody has it early. */
    mayHear: (user, track) => store.all('SELECT * FROM premieres WHERE track = ?', track).some(p => p.start - 2 * SOON <= Date.now() && sees(user, p)),
    uses: track => !!store.get('SELECT 1 FROM premieres WHERE track = ? AND done = 0', track),
    entered(s, user) { if (s.kind === 'lounge') show(user.id); },
    gone(user) { for (const p of store.all('SELECT * FROM premieres WHERE by = ?', user)) away(p); store.run('DELETE FROM premiere_words WHERE by = ?', user); store.run('DELETE FROM premiere_bells WHERE user = ?', user); showAll(); }, dropped(track) { for (const p of store.all('SELECT * FROM premieres WHERE track = ?', track)) away(p); showAll(); },
    tidy() { for (const p of store.all('SELECT * FROM premieres WHERE by NOT IN (SELECT id FROM users)')) away(p); }, close() { over = true; clearTimeout(timer); },
  };
}
