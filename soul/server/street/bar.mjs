// What the bars pour, and what it does to whoever has it. The server decides with this, and the window writes its cards with it.
// All of it is a cartoon: puppets, made-up drinks, play feelings that go by themselves. Everything here with `grown` in it belongs to people who told the server they are 18 or older;
// nobody else is ever sent a word of it. Drinks are on the house, so there is never a reason to spend chips on one.
/** The strong ones. `kick` is how much drunker one makes you, `secs` how long its own effect lasts. */
export const POURS = { lager: { kick: 0.8, secs: 50 }, red: { kick: 0.9, secs: 55 }, bubbly: { kick: 0.9, secs: 50 }, rye: { kick: 1.2, secs: 60 }, shot: { kick: 1.4, secs: 40 }, blue: { kick: 1.2, secs: 60 } };
/** How long each of Tico Rico's things lasts once the move is over. */
export const HIGHS = { weed: 70, blow: 45, percs: 60, lean: 70 };
/** Where a drink can be had, and from how close: the room, and the counter as a box on the floor. */
export const BARS = { club: { box: [10, -4.3, 10.9, 1.9], reach: 2.2 }, casino: { box: [-4, -9.5, 4, -6.87], reach: 2.2 } };
/** After this much drink the bartender pours water, `sober` seconds make you one step less drunk, `many` things in `within` ms bring on a craving, and it goes by itself after `craves` seconds. */
export const LIMITS = { last: 5, sober: 70, many: 3, within: 8 * 60000, craves: 60, most: 2 };
/** What helps, and how many steps: anything ordinary to drink, and water and coffee best. */
export const helps = hold => hold === 'water' || hold === 'coffee' ? 2 : hold ? 1 : 0;

/** What everybody feels, for as long as this server runs. Nothing is written down. */
export function createFeelings({ tell, may }) {
  const all = new Map(), of = user => { let f = all.get(user); if (!f) all.set(user, f = { on: new Map(), drunk: 0, at: Date.now(), had: [], craving: null }); return f; };
  const drunk = f => Math.max(0, f.drunk - (Date.now() - f.at) / 1000 / LIMITS.sober), last = f => Math.max(0, ...[...f.on.values()].map(o => o.until)), quiet = f => { const now = Date.now(); for (const [what, o] of f.on) if (o.until < now) f.on.delete(what); if (f.craving && f.craving.until < now) f.craving = null; f.had = f.had.filter(at => now - at < LIMITS.within); return f; };
  const shown = user => { const f = all.get(user) && quiet(all.get(user)), now = Date.now(); return f && { on: [...f.on].map(([what, o]) => ({ what, much: o.much, in: Math.max(0, o.from - now), left: o.until - now })), drunk: +drunk(f).toFixed(3), craving: f.craving && { in: Math.max(0, f.craving.from - now), left: f.craving.until - now } }; };
  const say = user => { if (may(user)) tell(user, { t: 'street', feel: shown(user) }); };
  return {
    shown, say, drunk: user => all.has(user) ? drunk(all.get(user)) : 0,
    /** Somebody had one of something. It starts after `wait` seconds. */
    had(user, what, wait = 0) {
      const f = quiet(of(user)), now = Date.now(), pour = POURS[what], secs = pour?.secs ?? HIGHS[what], from = now + wait * 1000, before = f.on.get(what); if (!secs) return; if (pour) { f.drunk = Math.min(LIMITS.last + 1, drunk(f) + pour.kick); f.at = now; }
      f.on.set(what, { much: Math.min(LIMITS.most, (before?.much ?? 0) + 1), from: before ? Math.min(before.from, from) : from, until: from + secs * 1000 }); f.had.push(now);
      // Having more puts it off, and it's waiting at the end.
      f.craving = f.had.length >= LIMITS.many ? { from: last(f), until: last(f) + LIMITS.craves * 1000 } : null; say(user); },
    /** Water, coffee and sodas. */
    sober(user, hold) { const steps = helps(hold), f = all.get(user); if (!steps || !f) return; quiet(f); if (!drunk(f) && !f.on.size && !f.craving) return; f.drunk = Math.max(0, drunk(f) - steps); f.at = Date.now(); f.had = steps > 1 ? [] : f.had.slice(1); if (f.had.length < LIMITS.many) f.craving = null; const now = f.at; if (steps > 1) for (const o of f.on.values()) o.until = Math.min(o.until, Math.max(now + 6000, now + (o.until - now) / 2)); say(user); },
    clear(user) { all.delete(user); }, close() { all.clear(); } };
}
