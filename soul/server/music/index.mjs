// What people do together with music, joined to Soul's accounts and rooms. app.mjs only knows what's returned from here.
import { Booth } from './booth.mjs';
import { Tracks } from './tracks.mjs';
import { createJams } from './jam.mjs';
import { createPremieres } from './premieres.mjs';
import { createClub } from './club.mjs';
import { createRewards } from './rewards.mjs';

export function createMusic(soul) {
  const { route, limit, refuse, tell, nameOf, isBlocked, peopleIn, need, store, give, kindOf } = soul, tracks = new Tracks(soul), booths = new Map();
  const rewards = createRewards(soul), { did } = rewards, jams = createJams({ ...soul, did }), quiet = room => { const b = booths.get(room); if (!b) return; b.decks.forEach((d, n) => { if (d.playing) b.set(n, { playing: false, pos: Booth.now(d), rate: d.rate, cue: d.cue }); }); showBooth(room); }, premieres = createPremieres({ ...soul, did, tracks, quiet }), club = createClub({ ...soul, did, tracks, quiet });

  // The DJ booth ---------------------------------------------------------------------------------------------------
  const boothOf = room => { let b = booths.get(room); if (!b) booths.set(room, b = new Booth()); return b; };
  const whole = b => ({ t: 'booth', what: 'all', dj: b.dj && { id: b.dj, name: nameOf(b.dj) }, decks: b.decks.map(d => ({ ...d, track: d.track && tracks.out(d.track) })), mix: b.mix });
  const everyone = (room, m, except) => { for (const user of peopleIn(room)) if (user !== except) tell(user, m); };
  const showBooth = room => everyone(room, whole(boothOf(room)));
  const mineOnly = (b, user) => { if (b.dj !== user) refuse(403, b.dj ? `${nameOf(b.dj)} is on the decks.` : 'Step up to the decks first.'); b.used = Date.now(); };
  const which = m => m.deck === 0 || m.deck === 1 ? m.deck : refuse(400, 'There are two decks.');
  const step = (room, b, user) => { b.dj = user; b.used = Date.now(); showBooth(room); };
  const booth = {
    take(c, m, p, b) { if (b.dj === c.user.id) return showBooth(c.room); if (b.dj && !b.idle) refuse(409, `${nameOf(b.dj)} is on the decks.`); return step(c.room, b, c.user.id); },
    leave(c, m, p, b) { if (b.dj === c.user.id) step(c.room, b, null); },
    /** Asks whoever's on for a turn. */
    ask(c, m, p, b) { limit('decks ' + c.user.id, 4, 0.05); if (!b.dj || b.idle) return step(c.room, b, c.user.id); if (!isBlocked(c.user.id, b.dj)) tell(b.dj, { t: 'booth', what: 'ask', from: { id: c.user.id, name: c.user.name } }); return undefined; },
    give(c, m, p, b) { mineOnly(b, c.user.id); if (!peopleIn(c.room).includes(m.to)) refuse(404, 'They aren’t here.'); step(c.room, b, String(m.to)); },
    load(c, m, p, b) { const n = which(m); mineOnly(b, c.user.id); const track = tracks.get(m.track); if (!track || track.by !== c.user.id) refuse(404, 'That track is gone.'); b.load(n, track); showBooth(c.room); },
    eject(c, m, p, b) { const n = which(m); mineOnly(b, c.user.id); b.load(n, null); showBooth(c.room); },
    /** The program that opened a track first says how long it is and how fast. */
    know(c, m, p, b) { mineOnly(b, c.user.id); for (const d of b.decks) if (d.track && d.track.id === m.track) { tracks.know(d.track.id, m); d.track = tracks.get(d.track.id) ?? d.track; } showBooth(c.room); },
    deck(c, m, p, b) { const n = which(m); mineOnly(b, c.user.id); const line = b.set(n, m); if (line) everyone(c.room, { t: 'booth', what: 'deck', deck: n, ...line, jump: m.jump === true }, c.user.id); },
    spin(c, m, p, b) { const n = which(m); mineOnly(b, c.user.id); const e = Booth.spin(m.e); if (e.length && b.decks[n].track) everyone(c.room, { t: 'booth', what: 'spin', deck: n, e }, c.user.id); },
    mix(c, m, p, b) { mineOnly(b, c.user.id); everyone(c.room, { t: 'booth', what: 'mix', mix: b.turn(m) }, c.user.id); } };

  // Tracks ---------------------------------------------------------------------------------------------------------
  const PLACES = ['crate', 'lounge', 'stage'];
  const own = (user, track) => { const t = tracks.get(track); return t && t.by === user.id ? t : refuse(404, 'That track is gone.'); };
  /** Whether somebody may fetch this one: it's theirs, or it's on where they are. */
  const mayHear = (user, t) => t.by === user.id || premieres.mayHear(user.id, t.id) || club.mayHear(user.id, t.id) || [...booths].some(([room, b]) => b.decks.some(d => d.track?.id === t.id) && peopleIn(room).includes(user.id));
  route('GET', '/music/crate', ({ user }) => ({ tracks: tracks.mine(user.id, 'crate'), used: tracks.used(user.id), most: tracks.most.person }));
  route('POST', '/music/tracks', async ({ req, url, user }) => { limit('upload ' + user.id, 30, 0.5); const place = url.searchParams.get('place') ?? 'crate'; if (!PLACES.includes(place)) refuse(400, 'That didn’t make sense.'); return tracks.out(await tracks.add(req, user.id, place, String(url.searchParams.get('name') ?? ''))); });
  route('POST', '/music/copy', ({ user, body }) => { const s = need(String(body.studio), user, 'listener'), f = store.get('SELECT * FROM files WHERE id = ? AND studio = ?', String(body.file), s.id) ?? refuse(404, 'That file is gone.'); return tracks.out(tracks.copy(user.id, PLACES.includes(body.place) ? body.place : 'crate', f)); });
  route('GET', '/music/tracks/:track', ({ req, res, user, params }) => { const t = tracks.get(params.track); if (!t || !mayHear(user, t)) refuse(404, 'That track is gone.'); return give(req, res, t.sha, t.name); });
  route('DELETE', '/music/tracks/:track', ({ user, params }) => {
    const t = own(user, params.track); if (premieres.uses(t.id)) refuse(409, 'It’s waiting for its premiere. Call that off first.'); if (club.uses(t.id)) refuse(409, 'It’s on the stage in the club just now.'); premieres.dropped(t.id); if (!tracks.get(t.id)) return {}; for (const [room, b] of booths) b.decks.forEach((d, n) => { if (d.track?.id === t.id) { b.load(n, null); showBooth(room); } }); tracks.drop(t); return {};
  });

  return {
    tracks, booths, jams, premieres, club, rewards, holds: sha => !!store.get('SELECT 1 FROM music_tracks WHERE sha = ?', sha),
    on: { ...jams.on, ...premieres.on, ...club.on, booth(c, m, p) { if (kindOf(c.room) === 'club' && !['leave', 'give'].includes(m.do) && club.busy) refuse(409, club.busy); if (kindOf(c.room) === 'lounge' && !['leave', 'give'].includes(m.do) && premieres.live()) refuse(409, 'A premiere is on. The decks are free again afterwards.'); if (!soul.mayPlay(p)) refuse(403, 'Listeners can’t play music here.'); if (!Object.hasOwn(booth, m.do)) refuse(400, 'That didn’t make sense.'); booth[m.do](c, m, p, boothOf(c.room)); } },
    entered(s, user) { jams.entered(s, user); premieres.entered(s, user); club.entered(s, user); const b = booths.get(s.id); if (b) tell(user.id, whole(b)); },
    /** The records keep turning when the DJ leaves, so the next one can take over. */
    left(room, user) { jams.left(room, user); club.left(room, user); const b = booths.get(room); if (!b) return; if (!peopleIn(room).length) booths.delete(room); else if (b.dj === user) step(room, b, null); },
    gone(user) { for (const [room, b] of booths) b.decks.forEach((d, n) => { if (d.track?.by === user) { b.load(n, null); showBooth(room); } }); premieres.gone(user); club.gone(user); tracks.gone(user); jams.gone(user); }, tidy() { premieres.tidy(); club.tidy(); tracks.tidy(); jams.tidy(); }, close() { premieres.close(); club.close(); booths.clear(); },
  };
}
