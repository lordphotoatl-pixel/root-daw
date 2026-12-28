// The small things in a room: lamps and signs that switch, what's on the television, and cups in people's hands. Nothing here is kept once a room is empty.
export const DRINKS = ['coffee', 'cola', 'tea', 'ginger', 'juice', 'water'];
export const SHOWS = ['picture', 'waves', 'playing', 'clock', 'off'];
const KEY = /^(lamp|neon|lava|halo|disco|tv):\d{1,3}$/, MOST = 60;

/** Things are named by what they are and which one, counted in the order they stand in the room's plan. */
export function createProps({ limit, refuse, tellRoom, presence, mayPlay, held = () => {} }) {
  const rooms = new Map(), of = room => { let r = rooms.get(room); if (!r) rooms.set(room, r = { off: new Set(), tv: {} }); return r; };
  const all = room => { const r = of(room); return { t: 'props', off: [...r.off], tv: r.tv }; }, key = (m, kinds) => KEY.test(m.key) && kinds.includes(m.key.split(':')[0]) ? m.key : refuse(400, 'That didn’t make sense.');
  const may = p => { if (!mayPlay(p)) refuse(403, 'Listeners can look, but not touch.'); };
  const can = {
    switch(c, m, p) { may(p); const k = key(m, ['lamp', 'neon', 'lava', 'halo', 'disco']), { off } = of(c.room); if (m.on === false) { if (off.size < MOST) off.add(k); } else off.delete(k); tellRoom(c.room, all(c.room)); },
    tv(c, m, p) { may(p); const k = key(m, ['tv']), { tv } = of(c.room); if (!SHOWS.includes(m.show)) refuse(400, 'That didn’t make sense.'); if (m.show === 'picture') delete tv[k]; else if (Object.keys(tv).length < MOST) tv[k] = m.show; tellRoom(c.room, all(c.room)); },
    /** Everybody may have something to drink. */
    hold(c, m, p) { const hold = DRINKS.includes(m.what) ? m.what : null; held(c.user.id, hold); if (hold === (p.hold ?? null)) return; p.hold = hold; tellRoom(c.room, { t: 'person', person: presence(p) }); } };
  return {
    on: { prop(c, m, p) { limit('props ' + c.user.id, 12, 2); if (!Object.hasOwn(can, m.do)) refuse(400, 'That didn’t make sense.'); can[m.do](c, m, p); } },
    entered(room, tellThem) { if (rooms.has(room)) tellThem(all(room)); },
    /** The furniture was moved, so the names no longer fit. */
    rearranged(room) { if (rooms.delete(room)) tellRoom(room, all(room)); },
    left(room, empty) { if (empty) rooms.delete(room); } };
}
