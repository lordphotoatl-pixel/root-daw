// Tico Rico in the back alley and the vending machine in the arcade: who may see him, what they bought, and what they're doing with it.
// Both rooms are open to all ages. Whoever hasn't told this server, on their own account, that they are 18 or older and want to see it, is never sent anything about him, his goods or
// the people using them: their alley has a shut trash can in it and their machine has five sodas.
import { CD, GOODS, MOVES, QUESTION, ROLLING, SAID, SODA_IDS, SPOTS, WAIT } from './goods.mjs';
import { BARS, createFeelings, LIMITS, POURS } from './bar.mjs';

export function createStreet({ store, route, limit, refuse, tell, tellRoom, presence, chips, hereIn, kindOf }) {
  store.script(`CREATE TABLE IF NOT EXISTS street_answers (user TEXT PRIMARY KEY REFERENCES users(id) ON DELETE CASCADE, answer TEXT NOT NULL, question INTEGER NOT NULL, shown INTEGER NOT NULL, at INTEGER NOT NULL);
    CREATE TABLE IF NOT EXISTS street_pockets (user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, what TEXT NOT NULL, n INTEGER NOT NULL CHECK (n >= 0), PRIMARY KEY (user, what));
    CREATE TABLE IF NOT EXISTS street_cds (user TEXT NOT NULL REFERENCES users(id) ON DELETE CASCADE, sha TEXT NOT NULL, at INTEGER NOT NULL, PRIMARY KEY (user, sha));`);
  /** What people have in their hands or are in the middle of: user id -> { room, what, at, until, soda, wrap, keeps }. */
  const busy = new Map(), feelings = createFeelings({ tell, may: user => may(user) });
  /** Strong drinks in people's hands: user id -> { room, what }. Never in `p.hold`, which everybody in the room is told of. */
  const glasses = new Map(), glassesIn = room => Object.fromEntries([...glasses].filter(([, g]) => g.room === room).map(([user, g]) => [user, g.what])), empty = user => { const g = glasses.get(user); if (!g) return; glasses.delete(user); tellSome(g.room, { glass: { who: user, what: null } }); };
  const answerOf = user => { const a = store.get('SELECT answer, question, shown, at FROM street_answers WHERE user = ?', user); return a && a.question === QUESTION ? a : null; };
  const may = user => { const a = answerOf(user); return a?.answer === 'yes' && !!a.shown; };
  const pocket = (user, all) => Object.fromEntries(store.all('SELECT what, n FROM street_pockets WHERE user = ? AND n > 0', user).filter(r => GOODS[r.what] && (all || !GOODS[r.what].grown)).map(r => [r.what, r.n]));
  const has = (user, what) => store.get('SELECT n FROM street_pockets WHERE user = ? AND what = ?', user, what)?.n ?? 0;
  const add = (user, what, n) => store.run('INSERT INTO street_pockets (user, what, n) VALUES (?, ?, MAX(0, ?3)) ON CONFLICT (user, what) DO UPDATE SET n = MAX(0, n + ?3)', user, what, n);
  const mine = user => { const a = answerOf(user), on = may(user); return { answer: a?.answer ?? null, on, again: a?.answer === 'under' ? a.at + WAIT : null, chips: chips.of(user), pocket: pocket(user, on) }; };
  const tellMe = user => tell(user, { t: 'street', me: mine(user) });
  /** Only for the people in a room who may see it. */
  const tellSome = (room, message) => { for (const p of hereIn(room)) if (may(p.user.id)) tell(p.user.id, { t: 'street', ...message }); };
  const shown = user => { const b = busy.get(user); return b ? { what: b.what, ago: Date.now() - b.at, left: b.left, ...(b.soda ? { soda: b.soda } : {}), ...(b.wrap ? { wrap: b.wrap } : {}) } : null; };
  const everybody = room => Object.fromEntries(hereIn(room).map(p => [p.user.id, shown(p.user.id)]).filter(([, b]) => b));
  /** Your own mixes, for Dapper Dayo's table: what you put in the crate, the lounge or the club, and the songs you shared in a studio you're still in. Raw takes aren't mixes. Only you are ever told of them. */
  function mixes(user) {
    const own = new Set(store.all('SELECT sha FROM street_cds WHERE user = ?', user).map(r => r.sha)), seen = new Set(), title = name => String(name).replace(/\.\w{2,4}$/, '').replace(/_+/g, ' ').slice(0, 80) || 'Untitled';
    return [...store.all('SELECT id, name, sha, seconds, at FROM music_tracks WHERE by = ?', user).map(t => ({ ...t, where: `/music/tracks/${t.id}` })), ...store.all("SELECT f.id, f.studio, f.name, f.sha, MAX(f.version) AS version, f.at FROM files f JOIN studios s ON s.id = f.studio WHERE f.by = ?1 AND f.kind = 'sound' AND (s.owner = ?1 OR EXISTS (SELECT 1 FROM members m WHERE m.studio = s.id AND m.user = ?1)) GROUP BY f.studio, f.name", user).map(f => ({ ...f, where: `/studios/${f.studio}/files/${f.id}` }))]
      .sort((a, b) => b.at - a.at).filter(t => !seen.has(t.sha) && seen.add(t.sha)).slice(0, CD.most).map(t => ({ id: t.sha.slice(0, 24), sha: t.sha, name: title(t.name), seconds: t.seconds ?? null, where: t.where, own: own.has(t.sha) }));
  }
  const shelf = user => ({ price: CD.price, chips: chips.of(user), mixes: mixes(user).map(({ sha, ...t }) => t) }), one = list => list[Math.floor(Math.random() * list.length)];
  const stop = user => { const b = busy.get(user); if (!b) return; clearTimeout(b.timer); busy.delete(user); tellSome(b.room, { who: user, now: null }); };
  const allowed = user => { if (!may(user)) refuse(403, 'That isn’t for sale.'); };

  /** What the settings page and the card at the can use: the question belongs to an account, so it can be answered from anywhere. */
  function answer(user, said) {
    const before = answerOf(user);
    if (before?.answer === 'under' && Date.now() < before.at + WAIT) refuse(403, 'You said you’re under 18, so this stays off.');
    if (!['yes', 'off', 'under'].includes(said)) refuse(400, 'That didn’t make sense.');
    // Turning it off keeps the yes, so that turning it on again is one press. Somebody who never said yes can't turn it on without being asked.
    const kept = said === 'off' && before?.answer === 'yes' ? 'yes' : said;
    store.run('INSERT INTO street_answers (user, answer, question, shown, at) VALUES (?1, ?2, ?3, ?4, ?5) ON CONFLICT (user) DO UPDATE SET answer = ?2, question = ?3, shown = ?4, at = ?5', user, kept, QUESTION, said === 'yes' ? 1 : 0, Date.now());
    if (said !== 'yes') { stop(user); empty(user); feelings.clear(user); }
    tellMe(user); if (said === 'yes') for (const room of roomsOf(user)) tell(user, { t: 'street', people: everybody(room), glasses: glassesIn(room) });
    return mine(user);
  }
  const roomsOf = user => [...inside].filter(([, people]) => people.has(user)).map(([room]) => room), inside = new Map();
  route('GET', '/street', ({ user }) => mine(user.id));
  route('GET', '/street/cds', ({ user }) => { limit('street cds ' + user.id, 20, 1); return shelf(user.id); });
  route('POST', '/street', ({ user, body }) => { limit('street answer ' + user.id, 10, 0.2); return answer(user.id, body.answer); });

  const near = (c, p, spot) => { const s = SPOTS[spot]; if (kindOf(c.room) !== s.kind || Math.hypot(p.x - s.x, p.z - s.z) > s.reach) refuse(409, 'Get a bit closer first.'); };
  const can = {
    /** A strong drink, from a bartender. After enough of them it's water. */
    order(c, m, p) {
      const user = c.user.id; allowed(user); if (!Object.hasOwn(POURS, m.what)) refuse(400, 'That didn’t make sense.'); const bar = BARS[kindOf(c.room)], [x0, z0, x1, z1] = bar?.box ?? []; if (!bar || Math.hypot(Math.max(x0 - p.x, 0, p.x - x1), Math.max(z0 - p.z, 0, p.z - z1)) > bar.reach) refuse(409, 'Get a bit closer first.');
      limit('street order ' + user, 4, 0.4); stop(user); if (feelings.drunk(user) >= LIMITS.last) { empty(user); p.hold = 'water'; tellRoom(c.room, { t: 'person', person: presence(p) }); feelings.sober(user, 'water'); refuse(409, 'You’ve had enough. Here’s a water, on the house.'); }
      if (p.hold) { p.hold = null; tellRoom(c.room, { t: 'person', person: presence(p) }); } glasses.set(user, { room: c.room, what: m.what }); tellSome(c.room, { glass: { who: user, what: m.what } }); feelings.had(user, m.what, 5); },
    answer(c, m) { answer(c.user.id, m.answer); },
    buy(c, m, p) {
      const user = c.user.id, ware = Object.hasOwn(GOODS, m.what) ? GOODS[m.what] : refuse(400, 'That didn’t make sense.'); if (ware.grown) allowed(user); near(c, p, ware.at);
      const rico = ware.at === 'tico' && kindOf(c.room) === 'alley', said = (line, why) => { if (rico) tell(user, { t: 'street', say: line }); refuse(409, why); };
      if (has(user, m.what) + ware.count > ware.most) said('full', ware.count > 1 ? 'Finish the one you have first.' : `You can carry ${ware.most} of those.`);
      if (!chips.hold(user, ware.price)) said(one(SAID.broke), 'You don’t have enough chips for that.');
      store.together(() => add(user, m.what, ware.count)); chips.settle('street', [{ user, held: ware.price }]);
      tellMe(user); tell(user, { t: 'street', got: m.what }); if (ware.at === 'tico') tellSome(c.room, { say: one(SAID.sold), to: user }); },
    /** Picked something out of what Tico has: everybody who may see him sees him pull it out of his coat. */
    pick(c, m, p) { allowed(c.user.id); if (!Object.hasOwn(GOODS, m.what) || GOODS[m.what].at !== 'tico') refuse(400, 'That didn’t make sense.'); near(c, p, 'tico'); tellSome(c.room, { pull: m.what, to: c.user.id }); },
    /** A CD of one of your own mixes. This is for everybody, and only you are told. */
    cd(c, m, p) {
      const user = c.user.id; near(c, p, 'dayo'); const t = mixes(user).find(t => t.id === m.id) ?? refuse(404, 'That mix is gone.'); if (t.own) refuse(409, 'You have that one already.');
      if (!chips.hold(user, CD.price)) { tell(user, { t: 'street', say: 'dbroke' }); refuse(409, 'You don’t have enough chips for that.'); }
      store.run('INSERT OR IGNORE INTO street_cds (user, sha, at) VALUES (?, ?, ?)', user, t.sha, Date.now()); chips.settle('street', [{ user, held: CD.price }]); tellMe(user); tell(user, { t: 'street', cd: t.id }); },
    use(c, m, p) {
      const user = c.user.id;
      if (SODA_IDS.includes(m.what)) { if (!has(user, m.what)) refuse(409, 'You don’t have one of those.'); add(user, m.what, -1); stop(user); empty(user); p.hold = `soda:${m.what}`; feelings.sober(user, p.hold); tellRoom(c.room, { t: 'person', person: presence(p) }); return tellMe(user); }
      const move = Object.hasOwn(MOVES, m.what) ? MOVES[m.what] : refuse(400, 'That didn’t make sense.'); allowed(user); if (kindOf(c.room) !== 'alley') refuse(409, 'Not in here. Take it to the back alley.');
      const now = busy.get(user); if (now && Date.now() < now.until) refuse(409, 'One thing at a time.'); if (!has(user, m.what)) refuse(409, 'You’re out. Go see Tico Rico.');
      const wrap = m.what === 'weed' ? [m.wrap, ...ROLLING].find(w => ROLLING.includes(w) && has(user, w)) ?? refuse(409, 'You need papers or wraps. The machine in the arcade has them.') : null;
      const soda = m.what === 'lean' ? [m.soda, ...SODA_IDS].find(s => SODA_IDS.includes(s) && has(user, s)) ?? refuse(409, 'You need a soda. The machine in the arcade has five.') : null; if (soda && !has(user, 'cup')) refuse(409, 'You need a double cup. The machine in the arcade has them.');
      store.together(() => { add(user, m.what, -1); if (wrap) add(user, wrap, -1); if (soda) { add(user, soda, -1); add(user, 'cup', -1); } }); stop(user);
      const b = { room: c.room, what: m.what, at: Date.now(), until: Date.now() + move.secs * 1000, left: has(user, m.what) + 1, soda, wrap }; b.timer = setTimeout(() => stop(user), (move.secs + (move.lasts ?? 0)) * 1000 + 400); b.timer.unref?.(); busy.set(user, b);
      if (p.hold) { p.hold = null; tellRoom(c.room, { t: 'person', person: presence(p) }); } empty(user); tellMe(user); tellSome(c.room, { who: user, now: shown(user) }); feelings.had(user, m.what, move.secs); },
    /** Puts away whatever is in their hand. */
    put(c, m, p) { stop(c.user.id); empty(c.user.id); if (p.hold) { p.hold = null; tellRoom(c.room, { t: 'person', person: presence(p) }); } },
    refill(c) { if (!chips.refill(c.user.id)) refuse(409, 'You can top up once a day, when you have fewer than 1,000 chips.'); tellMe(c.user.id); } };
  return {
    on: { street(c, m, p) { limit('street ' + c.user.id, 20, 4); if (!Object.hasOwn(can, m.do)) refuse(400, 'That didn’t make sense.'); can[m.do](c, m, p); } }, may,
    /** They took something ordinary to drink, or put it down. */
    held(user, hold) { empty(user); if (hold) feelings.sober(user, hold); },
    entered(room, user) { if (!inside.has(room)) inside.set(room, new Set()); inside.get(room).add(user); tellMe(user); if (may(user)) { tell(user, { t: 'street', people: everybody(room), glasses: glassesIn(room) }); feelings.say(user); } },
    left(room, user) { const b = busy.get(user); if (b?.room === room) stop(user); if (glasses.get(user)?.room === room) empty(user); const people = inside.get(room); people?.delete(user); if (people && !people.size) inside.delete(room); },
    close() { for (const b of busy.values()) clearTimeout(b.timer); busy.clear(); glasses.clear(); feelings.close(); } };
}
