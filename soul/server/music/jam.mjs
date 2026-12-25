// Jams in the Beat Room, and the shelf where beats wait for whoever wants to go on with them. A jam is one beat that everybody at the desks builds together; each part belongs to who made it.
import { createHash } from 'node:crypto';
import { cleanBeat, cleanNote, cleanSet, cleanSound, change, stepAt, FRESH_BEAT, KINDS, BARS, MOST_PARTS, MOST_NOTES } from '../../client/play/beat.js';

const DAY = 86400000, HELD = 7 * DAY, KEPT = 30 * 60000, SEATS = /^desk:\d{1,2}$/, START = 350, MOST_BEATS = 100, SHELF = 60;

export function createJams({ store, route, limit, refuse, tell, nameOf, isBlocked, areFriends, peopleIn, text, id, mayPlay, kindOf, did }) {
  store.script(`CREATE TABLE IF NOT EXISTS beats (id TEXT PRIMARY KEY, by TEXT NOT NULL, place TEXT NOT NULL, name TEXT NOT NULL, note TEXT NOT NULL DEFAULT '', forWho TEXT, body TEXT NOT NULL, credits TEXT NOT NULL, at INTEGER NOT NULL, holder TEXT, until INTEGER, passed INTEGER NOT NULL DEFAULT 0);
    CREATE INDEX IF NOT EXISTS beatsByPerson ON beats (by, place); CREATE INDEX IF NOT EXISTS beatsByPlace ON beats (place, at);`);
  const jams = new Map(), everyone = (room, m, except) => { for (const user of peopleIn(room)) if (user !== except) tell(user, m); };
  const of = room => { let j = jams.get(room); if (!j) jams.set(room, j = { ...structuredClone(FRESH_BEAT), playing: false, epoch: 0, seats: new Map(), makers: new Set(), from: null, used: Date.now() }); return j; };
  const person = user => user && { id: user, name: nameOf(user) }, part = p => ({ ...p, by: person(p.by), maker: person(p.maker) });
  const whole = j => ({ t: 'jam', what: 'all', name: j.name, bpm: j.bpm, swing: j.swing, key: j.key, mode: j.mode, playing: j.playing, epoch: j.epoch, parts: j.parts.map(part), seats: [...j.seats].map(([user, key]) => ({ key, ...person(user) })), credits: [...j.makers].map(person) });
  const show = (room, j) => everyone(room, whole(j));
  const seated = (j, user) => { if (!j.seats.has(user)) refuse(403, 'Sit down at a desk first.'); j.used = Date.now(); };
  const mine = (j, user, which) => { const p = j.parts.find(q => q.id === which); if (!p) refuse(404, 'That part is gone.'); if (p.by !== user) refuse(403, p.by ? `That part is ${nameOf(p.by)}’s.` : 'Take the part over first.'); return p; };
  const free = (j, user) => { if (j.parts.some(p => p.by && p.by !== user)) refuse(409, 'Somebody else’s part is in this beat. They have to take it out first.'); };
  const fill = (j, beat, credits, user) => { Object.assign(j, cleanSet(beat)); j.parts = beat.parts.map(p => ({ ...p, id: id(6), by: user, maker: p.maker ?? user })); j.makers = new Set(credits); };

  const can = {
    sit(c, m, j) { if (!SEATS.test(m.key)) refuse(400, 'That didn’t make sense.'); const other = [...j.seats].find(([user, key]) => key === m.key && user !== c.user.id); if (other) refuse(409, `${nameOf(other[0])} is at that desk.`); j.seats.set(c.user.id, m.key); for (const p of j.parts) if (!p.by && p.maker === c.user.id) p.by = c.user.id; j.used = Date.now(); show(c.room, j); },
    /** What you made waits for you, but somebody else may take it over. */
    up(c, m, j) { if (!j.seats.delete(c.user.id)) return; for (const p of j.parts) if (p.by === c.user.id) p.by = null; show(c.room, j); },
    play(c, m, j) { seated(j, c.user.id); const on = m.on === true; if (on === j.playing) return; j.playing = on; j.epoch = on ? Date.now() + START : 0; show(c.room, j); },
    /** Tempo, key and swing are everybody's. The music goes on from where it is. */
    set(c, m, j) { seated(j, c.user.id); const now = Date.now(), step = stepAt(j, now), next = cleanSet(m, j); if (typeof m.name === 'string') j.name = text(m.name, 60); Object.assign(j, next); if (j.playing && now > j.epoch) j.epoch = now - step * 15000 / j.bpm; everyone(c.room, { t: 'jam', what: 'set', name: j.name, ...next, epoch: j.epoch }); },
    part(c, m, j) {
      seated(j, c.user.id); if (!KINDS.includes(m.kind)) refuse(400, 'That didn’t make sense.'); if (j.parts.length >= MOST_PARTS) refuse(409, `A beat has up to ${MOST_PARTS} parts.`);
      j.parts.push({ id: id(6), by: c.user.id, maker: c.user.id, kind: m.kind, sound: cleanSound(m.kind, m.sound), bars: BARS.includes(m.bars) ? m.bars : 2, level: 0.8, mute: false, notes: [] }); show(c.room, j);
    },
    take(c, m, j) { seated(j, c.user.id); const p = j.parts.find(q => q.id === m.part) ?? refuse(404, 'That part is gone.'); if (p.by && p.by !== c.user.id) refuse(403, `That part is ${nameOf(p.by)}’s.`); p.by = c.user.id; show(c.room, j); },
    leave(c, m, j) { seated(j, c.user.id); mine(j, c.user.id, m.part).by = null; show(c.room, j); },
    drop(c, m, j) { seated(j, c.user.id); const p = j.parts.find(q => q.id === m.part) ?? refuse(404, 'That part is gone.'); if (p.by && p.by !== c.user.id) refuse(403, `That part is ${nameOf(p.by)}’s.`); j.parts.splice(j.parts.indexOf(p), 1); show(c.room, j); },
    edit(c, m, j) {
      seated(j, c.user.id); const p = mine(j, c.user.id, m.part); if (m.sound !== undefined) p.sound = cleanSound(p.kind, m.sound); if (Number.isFinite(m.level)) p.level = Math.max(0, Math.min(1, m.level)); if (typeof m.mute === 'boolean') p.mute = m.mute;
      if (BARS.includes(m.bars) && m.bars !== p.bars) { const was = p.bars * 16; p.bars = m.bars; const longer = []; if (m.bars * 16 > was) for (let at = was; at < m.bars * 16; at += was) for (const n of p.notes) longer.push([n[0] + at, ...n.slice(1)]); else p.notes = p.notes.filter(n => n[0] < m.bars * 16); change(p, longer); return show(c.room, j); }
      everyone(c.room, { t: 'jam', what: 'edit', part: p.id, sound: p.sound, level: p.level, mute: p.mute }); return undefined;
    },
    notes(c, m, j) {
      seated(j, c.user.id); const p = mine(j, c.user.id, m.part), list = l => Array.isArray(l) ? l.slice(0, MOST_NOTES) : [], add = list(m.add).map(n => cleanNote(n, p.kind, p.bars)).filter(Boolean), del = list(m.del).filter(d => Array.isArray(d) && Number.isInteger(d[0]) && Number.isInteger(d[1])), done = change(p, add, del);
      if (done.add.length) { j.makers.add(c.user.id); p.maker = c.user.id; } if (done.add.length || done.del.length) everyone(c.room, { t: 'jam', what: 'notes', part: p.id, ...done, by: person(c.user.id) });
    },
    /** An empty desk, when nobody else has something on it. */
    fresh(c, m, j) { seated(j, c.user.id); free(j, c.user.id); Object.assign(j, structuredClone(FRESH_BEAT), { bpm: j.bpm, key: j.key, mode: j.mode, swing: j.swing, makers: new Set(), from: null, playing: false, epoch: 0 }); show(c.room, j); },
    /** Puts a kept beat, or one picked up from the shelf, on the desks to go on with. */
    open(c, m, j) { seated(j, c.user.id); free(j, c.user.id); const b = store.get('SELECT * FROM beats WHERE id = ?', String(m.beat)); if (!b || !(b.place === 'mine' && b.by === c.user.id || b.place === 'shelf' && b.holder === c.user.id && b.until > Date.now())) refuse(404, 'That beat isn’t yours to open.'); fill(j, JSON.parse(b.body), JSON.parse(b.credits), c.user.id); j.name = b.name; j.from = b.place === 'shelf' ? b.id : null; j.playing = false; j.epoch = 0; show(c.room, j); } };

  // Beats that are kept, and the shelf ------------------------------------------------------------------------------
  const out = (b, user) => ({ id: b.id, name: b.name, note: b.note, by: person(b.by), at: b.at, credits: JSON.parse(b.credits).map(person), body: JSON.parse(b.body), passed: b.passed, ...(b.forWho && { forWho: person(b.forWho) }), ...(b.holder && b.until > Date.now() && { holder: person(b.holder), until: b.until }), mine: b.by === user });
  const inRoom = (user, room) => peopleIn(room).includes(user.id) ? of(room) : refuse(403, 'You aren’t in that room.');
  const account = user => { if (user.guest) refuse(403, 'Make an account to keep beats.'); };
  /** The beat on the desks as it is now, or one that's sent along. */
  const taken = (user, body) => { const j = inRoom(user, String(body.room)); if (!j.seats.has(user.id)) refuse(403, 'Sit down at a desk first.'); const beat = cleanBeat(j) ?? refuse(400, 'There’s nothing in it yet.'), credits = [...new Set([...j.makers, user.id])].slice(-12); return { j, beat, credits }; };
  const keep = (user, place, name, note, forWho, beat, credits, passed = 0) => { const b = { id: id(), by: user.id, place, name: text(name, 60) || 'Untitled beat', note: text(note, 240), forWho, body: JSON.stringify(beat), credits: JSON.stringify(credits), at: Date.now(), passed }; store.run('INSERT INTO beats (id, by, place, name, note, forWho, body, credits, at, passed) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)', b.id, b.by, b.place, b.name, b.note, b.forWho, b.body, b.credits, b.at, b.passed); return b; };
  const get = beat => store.get('SELECT * FROM beats WHERE id = ?', beat) ?? refuse(404, 'That beat is gone.'), sees = (user, b) => b.by === user.id || !isBlocked(user.id, b.by) && (!b.forWho || b.forWho === user.id);

  route('GET', '/music/beats', ({ user }) => {
    const shelf = store.all('SELECT * FROM beats WHERE place = ? ORDER BY at DESC LIMIT 300', 'shelf').filter(b => sees(user, b)).slice(0, SHELF); return { mine: store.all('SELECT * FROM beats WHERE place = ? AND by = ? ORDER BY at DESC', 'mine', user.id).map(b => out(b, user.id)), shelf: shelf.map(b => out(b, user.id)) };
  });
  route('POST', '/music/beats', ({ user, body }) => {
    account(user); limit('beats ' + user.id, 20, 0.1); const { j, beat, credits } = taken(user, body), shelf = body.place === 'shelf', forWho = shelf && body.forWho ? String(body.forWho) : null; if (forWho && !areFriends(user.id, forWho)) refuse(404, 'You can hand a beat to a friend, or leave it for anyone.');
    if (store.get('SELECT COUNT(*) AS n FROM beats WHERE by = ? AND place = ?', user.id, shelf ? 'shelf' : 'mine').n >= (shelf ? 20 : MOST_BEATS)) refuse(409, shelf ? 'You have 20 beats on the shelf. Take one back first.' : `You can keep ${MOST_BEATS} beats. Take one out first.`);
    const from = shelf && j.from ? store.get('SELECT * FROM beats WHERE id = ? AND holder = ?', j.from, user.id) : null, b = keep(user, shelf ? 'shelf' : 'mine', body.name || j.name, body.note, forWho, beat, credits, from ? from.passed + 1 : 0); if (typeof body.name === 'string' && body.name && j.name !== b.name) { j.name = b.name; show(String(body.room), j); }
    // What was picked up has been handed on, so the old one leaves the shelf and its maker hears of it.
    if (from) { store.run('DELETE FROM beats WHERE id = ?', from.id); j.from = null; for (const who of new Set([from.by, ...JSON.parse(from.credits)])) if (who !== user.id) { tell(who, { t: 'beats', what: 'on', by: person(user.id), name: b.name }); } if (from.by !== user.id) { did(user.id, 'handed', from.id); did(from.by, 'handoffs', from.id); } } else if (shelf) did(user.id, 'shelved', b.id);
    if (forWho) tell(forWho, { t: 'beats', what: 'for', by: person(user.id), name: b.name }); if (!shelf) { const ref = createHash('sha256').update(b.body).digest('hex').slice(0, 24); did(user.id, 'beats', ref); if (credits.length > 1) for (const who of credits) if (j.seats.has(who)) did(who, 'jams', ref); } everyone(String(body.room), { t: 'beats', what: 'shelf' }); return out(b, user.id);
  });
  route('POST', '/music/beats/:beat/take', ({ user, params }) => {
    account(user); limit('take ' + user.id, 10, 0.2); const b = get(params.beat), now = Date.now(); if (b.place !== 'shelf' || !sees(user, b)) refuse(404, 'That beat is gone.'); if (b.holder && b.holder !== user.id && b.until > now) refuse(409, `${nameOf(b.holder)} is working on it.`); if (store.get('SELECT COUNT(*) AS n FROM beats WHERE holder = ? AND until > ? AND id <> ?', user.id, now, b.id).n >= 5) refuse(409, 'You have five picked up already. Hand one on first.');
    store.run('UPDATE beats SET holder = ?, until = ? WHERE id = ?', user.id, now + HELD, b.id); if (b.by !== user.id) tell(b.by, { t: 'beats', what: 'taken', by: person(user.id), name: b.name }); return out(get(b.id), user.id);
  });
  route('POST', '/music/beats/:beat/back', ({ user, params }) => { const b = get(params.beat); if (b.holder !== user.id) refuse(403, 'You don’t have that one.'); store.run('UPDATE beats SET holder = NULL, until = NULL WHERE id = ?', b.id); return {}; });
  route('DELETE', '/music/beats/:beat', ({ user, params }) => { const b = get(params.beat); if (b.by !== user.id) refuse(404, 'That beat is gone.'); if (b.holder && b.holder !== user.id && b.until > Date.now()) refuse(409, `${nameOf(b.holder)} is working on it.`); store.run('DELETE FROM beats WHERE id = ?', b.id); return {}; });

  return {
    jams, beat: which => store.get('SELECT * FROM beats WHERE id = ?', which),
    on: { jam(c, m, p) { if (kindOf(c.room) !== 'beats') refuse(400, 'There are no desks here.'); if (!mayPlay(p)) refuse(403, 'Listeners can’t play music here.'); if (!Object.hasOwn(can, m.do)) refuse(400, 'That didn’t make sense.'); limit('jam ' + c.user.id, 60, 25); can[m.do](c, m, of(c.room)); } },
    entered(s, user) { const j = jams.get(s.id); if (j) tell(user.id, whole(j)); },
    /** Their parts stay in the beat, for somebody else to take over. */
    left(room, user) { const j = jams.get(room); if (!j) return; const sat = j.seats.delete(user); let had = false; for (const p of j.parts) if (p.by === user) { p.by = null; had = true; } if (!peopleIn(room).length) { j.playing = false; j.epoch = 0; j.used = Date.now(); } if (sat || had) show(room, j); },
    gone(user) { store.run('DELETE FROM beats WHERE by = ?', user); store.run('UPDATE beats SET holder = NULL, until = NULL WHERE holder = ?', user); for (const b of store.all('SELECT id, credits FROM beats WHERE instr(credits, ?) > 0', user)) store.run('UPDATE beats SET credits = ? WHERE id = ?', JSON.stringify(JSON.parse(b.credits).filter(c => c !== user)), b.id); for (const j of jams.values()) j.makers.delete(user); },
    tidy() { for (const [room, j] of jams) if (!peopleIn(room).length && Date.now() - j.used > KEPT) jams.delete(room); store.run('DELETE FROM beats WHERE by NOT IN (SELECT id FROM users)'); },
  };
}
