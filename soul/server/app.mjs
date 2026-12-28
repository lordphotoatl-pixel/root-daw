// The Soul server. It decides who may do what; what the screens show is only a courtesy.
import http from 'node:http';
import path from 'node:path';
import { createHash, createHmac, randomBytes, randomInt, scrypt, timingSafeEqual } from 'node:crypto';
import { createReadStream, createWriteStream, existsSync, readFileSync, rmSync, statSync } from 'node:fs';
import { readFile, rename, mkdir, readdir } from 'node:fs/promises';
import { pipeline } from 'node:stream/promises';
import { Transform } from 'node:stream'; import { gzip } from 'node:zlib'; import { promisify } from 'node:util';
import { WebSocketServer } from 'ws';
import { openStore } from './store.mjs';
import { cleanLayout, startingLayout } from './layout.mjs';
import { clean as cleanAvatar } from '../client/characters/look.js';
import { FIRST as FIRST_EMOTE, LAST as LAST_EMOTE } from '../client/characters/emotes.js';
import { SOUNDS } from '../client/sound/instruments.js';
import { createGames, GAMES_SPACES } from './games/index.mjs';
import { createSports, SPORTS_SPACES } from './sports/index.mjs';
import { createMusic } from './music/index.mjs';
import { createProps } from './props.mjs'; import { createStreet } from './street/index.mjs';
import { createPinball } from './pinball.mjs';
import { Far } from './far.mjs';
import { Passes } from './passes.mjs';

const DAY = 86400000;
const id = (bytes = 9) => randomBytes(bytes).toString('base64url');
const sha256 = text => createHash('sha256').update(text).digest('hex');
const text = (value, most) => typeof value === 'string' ? value.replace(/[\u0000-\u0008\u000b-\u001f\u007f\u202a-\u202e\u2066-\u2069]/g, '').trim().slice(0, most) : '';
const number = (value, low, high, otherwise = 0) => Number.isFinite(value) ? Math.min(high, Math.max(low, value)) : otherwise;
const hashPassword = (password, salt) => new Promise((done, fail) =>
  scrypt(password, salt, 32, { N: 32768, r: 8, p: 1, maxmem: 64 * 1024 * 1024 }, (error, key) => error ? fail(error) : done(key)));

class Refused extends Error { constructor(status, message, more) { super(message); this.status = status; this.more = more; } }
const refuse = (status, message, more) => { throw new Refused(status, message, more); };

const WRONG_PINS = 10;
const RANK = { visitor: 0, listener: 1, artist: 2, editor: 3, owner: 4 };
const STATUSES = ['Available', 'Recording', 'Mixing', 'Do not disturb'];
const SPACES = [
  { id: 'club', kind: 'club', name: 'Soul Club' }, { id: 'beats', kind: 'beats', name: 'Beat Room' }, { id: 'lounge', kind: 'lounge', name: 'Listening Lounge' }, ...GAMES_SPACES, ...SPORTS_SPACES];
/** Rooms that came later still: an app says how many it knows, and one that doesn't know this one isn't told of it. */
const SINCE = Object.fromEntries(SPACES.filter(s => s.since).map(s => [s.id, s.since]));
const LAST_PLAYING = 16;     // poses 11 to 16 are people at an instrument, the turntables or a pinball machine
const WHO = 12;      // how long everybody's id is
const PART = 32 * 1024 * 1024;
const STUN = ['stun:stun.cloudflare.com:3478', 'stun:stun.l.google.com:19302'];      // they only tell a program what its address looks like from outside
const COLUMNS = ['ideas', 'doing', 'review', 'done'];

// What a shared file may be, and how its first bytes must look where the kind has a signature.
const starts = (...options) => head => options.some(o => head.subarray(o[1] ?? 0, (o[1] ?? 0) + o[0].length).toString('latin1') === o[0]);
const KINDS = {
  wav: starts(['RIFF'], ['RF64'], ['BW64']), aif: starts(['FORM']), aiff: starts(['FORM']), flac: starts(['fLaC']), ogg: starts(['OggS']), opus: starts(['OggS']),
  mp3: head => head.subarray(0, 3).toString('latin1') === 'ID3' || (head[0] === 0xff && (head[1] & 0xe0) === 0xe0), m4a: starts(['ftyp', 4]), mid: starts(['MThd']), midi: starts(['MThd']),
  zip: starts(['PK\x03\x04'], ['PK\x05\x06']), pdf: starts(['%PDF']), png: starts(['\x89PNG']), jpg: starts(['\xff\xd8']), jpeg: starts(['\xff\xd8']),
  txt: head => !head.includes(0), md: head => !head.includes(0), csv: head => !head.includes(0),
};
const SOUND = ['wav', 'aif', 'aiff', 'flac', 'ogg', 'opus', 'mp3', 'm4a'];

/** Lets so many through, refilled steadily. */
class Allowance {
  constructor(most, perSecond) { this.most = this.left = most; this.rate = perSecond; this.at = Date.now(); }
  take(count = 1) {
    const now = Date.now();
    this.left = Math.min(this.most, this.left + (now - this.at) / 1000 * this.rate);
    this.at = now;
    return this.left >= count ? (this.left -= count, true) : false;
  }
}

export async function createSoul(options = {}) {
  const env = process.env;
  const settings = {
    folder: path.resolve('data'), client: null, maxFile: 1024 ** 3, maxStudio: 5 * 1024 ** 3, maxStudios: 10, roomSize: 12, publicSize: 40, open: true, trustProxy: false, tunnel: null, hostKey: null, url: null, passes: {},
    admins: (env.SOUL_ADMINS ?? '').split(',').map(n => n.trim().toLowerCase()).filter(Boolean),
    stun: env.SOUL_STUN ? env.SOUL_STUN.split(',') : [], turn: env.SOUL_TURN ? env.SOUL_TURN.split(',') : [], turnSecret: env.SOUL_TURN_SECRET ?? '', ...options };
  const store = openStore(settings.folder);
  const uploads = path.join(settings.folder, 'uploading');
  await mkdir(uploads, { recursive: true });
  for (const left of await readdir(uploads)) rmSync(path.join(uploads, left), { force: true });
  // A 'hall' is as public as the others, but newer: only apps that say they know halls are told of them, and an older server on the same data leaves them out.
  for (const space of SPACES)
    store.run("INSERT OR IGNORE INTO studios (id, owner, kind, name, privacy, created) VALUES (?, NULL, ?, ?, ?, ?)", space.id, space.kind, space.name, space.privacy ?? 'public', Date.now());

  let closing = false, farServer = null;
  const online = new Map();      // user id -> Set of connections
  const rooms = new Map();       // studio id -> { here: Map(user id -> presence), transport, knocks: Map }
  const mark = id();             // tells this server from any other
  const far = settings.tunnel ? new Far({ program: settings.tunnel, folder: path.join(settings.folder, 'far'), mark, ...settings.far, changed: now => { if (now.state === 'on') for (const mine of online.values()) for (const c of mine) send(c, { t: 'ice' }); } }) : null;
  const passes = new Passes(settings.passes);      // for who signs in with Google or Discord
  const allowances = new Map();  // what each address and person may still do

  const audit = (studio, by, what, detail = '') => store.run('INSERT INTO audit (studio, by, what, detail, at) VALUES (?, ?, ?, ?, ?)', studio, by, what, String(detail).slice(0, 300), Date.now());
  const limit = (key, most, perSecond) => {
    let allowance = allowances.get(key);
    if (!allowance) allowances.set(key, allowance = new Allowance(most, perSecond));
    if (!allowance.take()) refuse(429, 'Too fast. Wait a moment and try again.');
  };
  /** Came in by the link that works everywhere. That way in has a door of its own, so nobody can pretend. */
  const isFar = req => req.socket.server === farServer;
  const address = req => (isFar(req) && (text(req.headers['cf-connecting-ip'], 60) || 'far')) || (settings.trustProxy && req.headers['x-forwarded-for']?.split(',').at(-1).trim()) || req.socket.remoteAddress;

  // People -------------------------------------------------------------------------------------------------------
  const person = userId => store.get('SELECT id, name, guest, role, bio, avatar, banned FROM users WHERE id = ?', userId);
  const nameOf = userId => person(userId)?.name ?? 'Someone who left';
  const card = user => ({ id: user.id, name: user.name, guest: !!user.guest, role: user.role, bio: user.bio, avatar: JSON.parse(user.avatar) });
  const isAdmin = user => !user.guest && settings.admins.includes(user.name.toLowerCase());
  const newToken = (userId, days) => {
    const token = id(32);
    store.run('INSERT INTO tokens (hash, user, expires) VALUES (?, ?, ?)', sha256(token), userId, Date.now() + days * DAY);
    return token;
  };
  const whoHas = token => {
    if (typeof token !== 'string' || token.length < 20) return null;
    const row = store.get('SELECT user, expires FROM tokens WHERE hash = ?', sha256(token));
    if (!row || row.expires < Date.now()) return null;
    const user = person(row.user);
    if (!user || user.banned) return null;
    if (!user.guest && row.expires < Date.now() + 29 * DAY) store.run('UPDATE tokens SET expires = ? WHERE hash = ?', Date.now() + 30 * DAY, sha256(token));
    return user;
  };
  const areFriends = (a, b) => !!store.get('SELECT 1 FROM friends WHERE accepted = 1 AND ((a = ? AND b = ?) OR (a = ? AND b = ?))', a, b, b, a);
  const isBlocked = (a, b) => !!store.get('SELECT 1 FROM blocks WHERE (user = ? AND other = ?) OR (user = ? AND other = ?)', a, b, b, a);

  // Studios ------------------------------------------------------------------------------------------------------
  const studio = studioId => store.get('SELECT * FROM studios WHERE id = ?', studioId) ?? refuse(404, 'That studio is gone.');
  const roleIn = (s, user) => {
    if (s.owner === user.id) return 'owner';
    if (store.get('SELECT 1 FROM bans WHERE studio = ? AND user = ?', s.id, user.id)) return null;
    if (s.kind !== 'studio') return isAdmin(user) ? 'editor' : 'visitor';
    return store.get('SELECT role FROM members WHERE studio = ? AND user = ?', s.id, user.id)?.role ?? (s.privacy === 'public' ? 'visitor' : null);
  };
  /** The studio, if this person has at least this role in it. */
  const need = (studioId, user, least) => {
    const s = studio(studioId), role = roleIn(s, user);
    if (!role) refuse(404, 'That studio is gone.');      // the same answer as for one that never was
    if (RANK[role] < RANK[least]) refuse(403, `Only ${least === 'owner' ? 'the owner' : least === 'editor' ? 'the owner and editors' : 'members'} can do that.`);
    return { ...s, role };
  };
  const hereCount = studioId => rooms.get(studioId)?.here.size ?? 0;
  const brief = (s, user) => ({ id: s.id, kind: s.kind, name: s.name, privacy: s.privacy === 'hall' ? 'public' : s.privacy, owner: s.owner && nameOf(s.owner), role: roleIn(s, user), here: hereCount(s.id),
    light: JSON.parse(s.layout).light, accent: JSON.parse(s.layout).accent });

  // Rooms --------------------------------------------------------------------------------------------------------
  const send = (connection, message) => { if (connection.socket.readyState === 1 && connection.socket.bufferedAmount < 4e6) connection.socket.send(JSON.stringify(message)); };
  const tell = (userId, message) => { for (const connection of online.get(userId) ?? []) send(connection, message); };
  const tellRoom = (studioId, message, except) => { for (const p of rooms.get(studioId)?.here.values() ?? []) if (p.user.id !== except) send(p.connection, message); };
  /** Tells everyone in a studio that something was changed, so their screens can fetch it. */
  const changed = (studioId, what, more = {}) => tellRoom(studioId, { t: 'changed', what, ...more });
  const presence = p => ({ band: p.band, hold: p.hold ?? null, ...card(p.user), member: p.role, status: p.status, x: p.x, y: p.y, z: p.z, a: p.a, pose: p.pose, zone: p.zone, media: p.media });
  const friendsOf = userId => store.all('SELECT CASE a WHEN ? THEN b ELSE a END AS other FROM friends WHERE accepted = 1 AND (a = ? OR b = ?)', userId, userId, userId).map(r => r.other);
  const whereabouts = userId => {
    const connection = [...online.get(userId) ?? []].find(c => c.room) ?? [...online.get(userId) ?? []][0];
    if (!connection) return { online: false };
    const room = connection.room, s = room && store.get('SELECT * FROM studios WHERE id = ?', room);
    return { online: true, status: room ? rooms.get(room)?.here.get(userId)?.status : 'Available', ...(s && ['public', 'hall'].includes(s.privacy) ? { studio: s.id, studioName: s.name } : {}) };
  };
  const tellFriends = userId => { const where = whereabouts(userId); for (const other of friendsOf(userId)) tell(other, { t: 'friend', id: userId, ...where }); };

  function leave(connection, quietly, gone = false) {
    const room = rooms.get(connection.room);
    if (!room) return;
    const studioId = connection.room;
    connection.room = null;
    if (room.here.get(connection.user.id)?.connection === connection) {
      room.here.delete(connection.user.id);
      tellRoom(studioId, { t: 'left', id: connection.user.id });
      if (room.leader === connection.user.id) { room.leader = null; room.transport = null; tellRoom(studioId, { t: 'transport', transport: null }); }
    }
    if (!room.here.size && !room.knocks.size) rooms.delete(studioId);
    games.left(studioId, connection.user.id, gone);
    sports.left(studioId, connection.user.id, gone);
    music.left(studioId, connection.user.id); props.left(studioId, !rooms.has(studioId)); pinball.left(studioId, connection.user.id); street.left(studioId, connection.user.id);
    if (!quietly) tellFriends(connection.user.id);
  }
  function roomOf(studioId) {
    let room = rooms.get(studioId);
    if (!room) rooms.set(studioId, room = { here: new Map(), transport: null, leader: null, knocks: new Map(), record: null });
    return room;
  }
  function enter(connection, studioId) {
    const user = person(connection.user.id), s = need(studioId, user, 'visitor');
    if (s.privacy === 'hall' && (!connection.halls || (SINCE[s.id] ?? 1) > connection.rooms)) refuse(409, `${s.name} needs the newest Soul.`);
    sports.mayEnter(s, user);
    const most = s.kind === 'studio' ? settings.roomSize : settings.publicSize;
    for (const other of online.get(user.id) ?? []) if (other !== connection && other.room) { send(other, { t: 'moved' }); leave(other, true, other.room === s.id); }
    if (hereCount(s.id) - (connection.room === s.id ? 1 : 0) >= most) refuse(409, 'It’s full right now.');
    const room = roomOf(s.id), tellThem = () => send(connection, { t: 'room', studio: { ...brief(s, user), layout: JSON.parse(s.layout) }, you: user.id, people: [...room.here.values()].map(presence), transport: room.transport, leader: room.leader,
      now: Date.now(), knocks: RANK[s.role] >= RANK.editor ? [...room.knocks.values()] : [] });
    // Asking twice isn't leaving and coming back: that would hang up everyone's lines to them.
    const already = room.here.get(user.id);
    if (already?.connection === connection && already.role === s.role) { connection.user = already.user = user; tellThem(); games.entered(s, user); sports.entered(s, user); music.entered(s, user); props.entered(s.id, m => send(connection, m)); pinball.entered(s.id, m => send(connection, m)); street.entered(s.id, user.id); return; }
    leave(connection, true, connection.room === s.id); rooms.set(s.id, room);
    connection.room = s.id;
    connection.user = user;
    const p = { user, connection, role: s.role, shared: s.kind !== 'studio', status: 'Available', x: 0, y: 0, z: 0, a: 0, pose: 0, zone: 'main', media: { mic: false, daw: false, screen: false }, band: null, moved: false };
    tellRoom(s.id, { t: 'joined', person: presence(p) });
    room.here.set(user.id, p);
    tellThem();
    games.entered(s, user);
    sports.entered(s, user);
    music.entered(s, user);
    props.entered(s.id, m => send(connection, m));
    pinball.entered(s.id, m => send(connection, m)); street.entered(s.id, user.id);
    tellFriends(user.id);
  }
  /** Someone's role changed or was taken away: what they're doing there has to follow. */
  function refreshRole(studioId, userId) {
    const room = rooms.get(studioId), p = room?.here.get(userId);
    if (!p) return;
    const role = roleIn(studio(studioId), p.user);
    if (!role) { send(p.connection, { t: 'out', why: 'You were taken out of this studio.' }); return leave(p.connection); }
    p.role = role;
    if (!mayPlay(p)) p.media.daw = p.media.screen = false;
    if (room.leader === userId && RANK[role] < RANK.editor && !p.shared) { room.leader = null; room.transport = null; tellRoom(studioId, { t: 'transport', transport: null, leader: null }); }
    tellRoom(studioId, { t: 'person', person: presence(p) });
  }

  // What people send while they're in a room ---------------------------------------------------------------------
  const mayPlay = p => RANK[p.role] >= RANK.artist || p.shared;      // in the club and the beat room anyone may
  const on = {
    enter(c, m) { enter(c, String(m.studio)); },
    leave(c) { leave(c); },
    move(c, m, p) {
      p.x = number(m.x, -40, 40); p.y = number(m.y, 0, 6); p.z = number(m.z, -40, 40); p.a = number(m.a, -7, 7);
      p.pose = Math.round(number(m.pose, 0, LAST_EMOTE)); if (p.pose > LAST_PLAYING && p.pose < FIRST_EMOTE) p.pose = 0; p.zone = text(m.zone, 16) || 'main'; p.moved = true;
    },
    /** Picking up an instrument, changing its sound, or putting it down. */
    band(c, m, p) {
      const sounds = Object.hasOwn(SOUNDS, m.kind) ? SOUNDS[m.kind] : null, band = sounds && { kind: m.kind, sound: sounds.some(([one]) => one === m.sound) ? m.sound : sounds[0][0] };
      if (JSON.stringify(band) === JSON.stringify(p.band)) return; p.band = band; tellRoom(c.room, { t: 'person', person: presence(p) });
    },
    /** What they're playing, a few hundredths of a second at a time. Everybody's own computer makes the sound. */
    notes(c, m, p) {
      if (!p.band || !Array.isArray(m.e) || !m.e.length || m.e.length > 64) return;
      const e = m.e.filter(Array.isArray).map(([at, note, vel, string]) => { const one = [Math.round(number(at, 0, 1e12)), Math.round(number(note, 0, 130)), Math.round(number(vel, 0, 127))]; if (Number.isInteger(string) && string >= 0 && string < 8) one.push(string); return one; });
      for (const other of rooms.get(c.room).here.values()) if (other !== p && !isBlocked(c.user.id, other.user.id)) send(other.connection, { t: 'notes', id: c.user.id, e });
    },
    status(c, m, p) { p.status = STATUSES.includes(m.status) ? m.status : STATUSES[0]; tellRoom(c.room, { t: 'person', person: presence(p) }); tellFriends(c.user.id); },
    chat(c, m, p) {
      const said = text(m.text, 1000);
      if (!said) return;
      if (m.to) {
        const other = rooms.get(c.room).here.get(m.to);
        if (!other || isBlocked(c.user.id, m.to)) refuse(404, 'They aren’t here.');
        const message = { t: 'chat', from: c.user.id, name: c.user.name, text: said, at: Date.now(), to: m.to };
        send(other.connection, message);
        return send(c, message);
      }
      const message = { t: 'chat', from: c.user.id, name: c.user.name, text: said, at: Date.now() };
      if (studio(c.room).kind === 'studio') store.run('INSERT INTO chat (studio, by, text, at) VALUES (?, ?, ?, ?)', c.room, c.user.id, said, message.at);
      for (const other of rooms.get(c.room).here.values()) if (!isBlocked(c.user.id, other.user.id)) send(other.connection, message);
    },
    /** What someone is sending. Listeners' programs only take sound from people this says are sending it. */
    media(c, m, p) {
      if ((m.daw || m.screen) && !mayPlay(p)) refuse(403, 'Listeners can’t share music or their screen here.');
      p.media = { mic: m.mic === true, daw: m.daw === true, screen: m.screen === true, dawName: text(m.dawName, 60) };
      tellRoom(c.room, { t: 'person', person: presence(p) });
    },
    /** Passes on what two programs need to find each other. */
    signal(c, m) {
      const other = rooms.get(c.room).here.get(m.to);
      if (!other || other.user.id === c.user.id || !m.data || typeof m.data !== 'object') return;
      if (isBlocked(c.user.id, other.user.id)) return;
      send(other.connection, { t: 'signal', from: c.user.id, data: m.data });
    },
    /** The song's position, from whoever leads. Everyone works out where it is now from the time it was sent. */
    transport(c, m, p) {
      const room = rooms.get(c.room);
      if (m.lead === true) { if (RANK[p.role] < RANK.editor && !p.shared) refuse(403, 'Only the owner and editors can lead the transport.'); if (p.shared && room.leader && room.leader !== c.user.id) refuse(409, 'Someone is already leading.'); room.leader = c.user.id; }
      if (m.lead === false && room.leader === c.user.id) { room.leader = null; room.transport = null; return tellRoom(c.room, { t: 'transport', transport: null, leader: null }); }
      if (room.leader !== c.user.id) refuse(403, 'Someone else is leading.');
      room.transport = { playing: m.playing === true, seconds: number(m.seconds, 0, 86400), beats: number(m.beats, -64, 1e6), bpm: number(m.bpm, 20, 999, 120), rate: number(m.rate, 8000, 384000, 48000), at: number(m.at, Date.now() - 5000, Date.now() + 5000, Date.now()) };
      tellRoom(c.room, { t: 'transport', transport: room.transport, leader: room.leader });
    },
    /** Asks whoever leads to play, stop or go somewhere. Their program decides whether to. */
    ask(c, m, p) {
      if (RANK[p.role] < RANK.editor) refuse(403, 'Only the owner and editors can ask for that.');
      const leader = rooms.get(c.room).here.get(rooms.get(c.room).leader);
      if (!leader) refuse(409, 'Nobody is leading the transport.');
      send(leader.connection, { t: 'ask', from: c.user.id, name: c.user.name, what: ['play', 'stop', 'start'].includes(m.what) ? m.what : 'stop' });
    },
    /** Counts everyone in and starts their recorders at the same moment. */
    record(c, m, p) {
      if (RANK[p.role] < RANK.editor) refuse(403, 'Only the owner and editors can start a recording.');
      const start = m.on === true;
      tellRoom(c.room, { t: 'record', on: start, by: c.user.id, name: c.user.name, take: id(6), at: Date.now() + (start ? 3000 : 0) });
      audit(c.room, c.user.id, start ? 'started a recording' : 'stopped a recording');
    },
    /** Asks to be let into a studio that isn't open to everyone. */
    knock(c, m) {
      const s = studio(String(m.studio)), user = c.user;
      if (s.privacy === 'private' || s.kind !== 'studio' || store.get('SELECT 1 FROM bans WHERE studio = ? AND user = ?', s.id, user.id)) refuse(404, 'That studio is gone.');
      if (!hereCount(s.id)) refuse(409, 'Nobody’s in to open the door.');
      const room = roomOf(s.id);
      room.knocks.set(user.id, { id: user.id, name: user.name });
      for (const other of room.here.values()) if (RANK[other.role] >= RANK.editor) send(other.connection, { t: 'knock', id: user.id, name: user.name });
    },
    answer(c, m, p) {
      if (RANK[p.role] < RANK.editor) refuse(403, 'Only the owner and editors can open the door.');
      const room = rooms.get(c.room);
      if (!room.knocks.delete(m.id)) return;
      if (m.open === true) {
        store.run("INSERT OR IGNORE INTO members (studio, user, role) VALUES (?, ?, 'listener')", c.room, m.id);
        audit(c.room, c.user.id, 'let someone in', nameOf(m.id));
      }
      tell(m.id, { t: 'answered', studio: c.room, open: m.open === true });
      for (const other of room.here.values()) if (RANK[other.role] >= RANK.editor) send(other.connection, { t: 'knocked', id: m.id });
    },
    kick(c, m, p) {
      const other = rooms.get(c.room).here.get(m.id);
      if (!other || RANK[p.role] < RANK.editor || RANK[other.role] >= RANK[p.role]) refuse(403, 'You can’t take them out.');
      if (m.ban === true) { store.run('INSERT OR IGNORE INTO bans (studio, user) VALUES (?, ?)', c.room, m.id); store.run('DELETE FROM members WHERE studio = ? AND user = ?', c.room, m.id); }
      audit(c.room, c.user.id, m.ban ? 'kept someone out' : 'took someone out', other.user.name);
      send(other.connection, { t: 'out', why: `${c.user.name} took you out of this studio.` });
      leave(other.connection);
    },
    time(c, m) { send(c, { t: 'time', sent: m.sent, now: Date.now() }); },
  };
  /** Voice and music between people whose computers can't find a way to each other. It comes as [kind, how many, who for…, sound] and goes on as [kind, who from, sound]. */
  function pass(c, data) {
    const p = rooms.get(c.room)?.here.get(c.user.id), [kind, count] = data, at = 2 + count * WHO;
    if (!p || !(kind === 1 ? p.media.mic : kind === 2 && p.media.daw && mayPlay(p)) || !count || count > 24 || data.length <= at || data.length > at + 12000 || !c.pieces.take() || !c.bytes.take(data.length)) return;
    const out = Buffer.concat([data.subarray(0, 1), Buffer.from(c.user.id, 'latin1'), data.subarray(at)]);
    for (const to of new Set(Array.from({ length: count }, (_, i) => data.toString('latin1', 2 + i * WHO, 2 + (i + 1) * WHO)))) {
      const other = rooms.get(c.room).here.get(to), socket = other?.connection.socket;
      // Sound that's late is no use to anybody, so a line that's full is left alone.
      if (socket?.readyState === 1 && to !== c.user.id && socket.bufferedAmount < (kind === 1 ? 100000 : 300000) && !isBlocked(c.user.id, to)) socket.send(out);
    }
  }
  const WITHOUT_ROOM = ['enter', 'leave', 'knock', 'time'];

  // Pages people's programs ask for ------------------------------------------------------------------------------
  const readJson = async (req, most = 128 * 1024) => {
    const parts = [];
    let size = 0;
    for await (const part of req) { size += part.length; if (size > most) refuse(413, 'That’s too much at once.'); parts.push(part); }
    try { const value = JSON.parse(Buffer.concat(parts).toString() || '{}'); return value && typeof value === 'object' && !Array.isArray(value) ? value : refuse(400, 'That didn’t make sense.'); }
    catch (error) { throw error instanceof Refused ? error : new Refused(400, 'That didn’t make sense.'); }
  };
  const storedBytes = studioId => store.get('SELECT (SELECT COALESCE(SUM(size), 0) FROM files WHERE studio = ?1) + (SELECT COALESCE(SUM(r.size), 0) FROM revisions r JOIN projects p ON p.id = r.project WHERE p.studio = ?1) AS n', studioId).n;
  const incoming = new Map();     // studio -> bytes on their way in
  /** Takes in a file while checking what it is, and gives back its fingerprint and size. */
  async function receive(req, studioId, name, { most = settings.maxStudio, used = () => storedBytes(studioId), largest = settings.maxFile, full = 'This studio’s storage is full. Delete something first.' } = {}) {
    const kind = name.split('.').pop().toLowerCase(), looksRight = Object.hasOwn(KINDS, kind) ? KINDS[kind] : null;
    if (!looksRight || !name.includes('.')) refuse(415, 'Soul takes sound, MIDI, zip, PDF, text and picture files.');
    const said = req.parcel?.size ?? Number(req.headers['content-length'] ?? 0), soFar = incoming.get(studioId) ?? 0;
    if (said > largest) refuse(413, 'That file is too big.');
    if (used() + soFar + said > most) refuse(413, full);
    const parcel = req.parcel; if (parcel) { if (parcel.got !== parcel.size) refuse(400, 'Not all of it came in.'); parcels.delete(parcel.id); }
    const temporary = path.join(uploads, id()), hash = createHash('sha256');
    let size = 0, head = Buffer.alloc(0), counted = 0;
    const check = new Transform({ transform(part, _, done) {
      size += part.length;
      incoming.set(studioId, (incoming.get(studioId) ?? 0) + part.length); counted += part.length;
      if (size > largest) return done(new Refused(413, 'That file is too big.'));
      if (used() + incoming.get(studioId) > most) return done(new Refused(413, full));
      if (head.length < 16) { head = Buffer.concat([head, part.subarray(0, 512)]); if (head.length >= 16 && !looksRight(head)) return done(new Refused(415, `That isn’t really a .${kind} file.`)); }
      hash.update(part);
      done(null, part);
    } });
    try {
      await pipeline(parcel ? createReadStream(parcel.file) : req, check, createWriteStream(temporary, { mode: 0o600 }));
      if (!size) refuse(400, 'That file is empty.');
      if (!looksRight(head)) refuse(415, `That isn’t really a .${kind} file.`);
      const sha = hash.digest('hex');
      if (existsSync(store.blob(sha))) rmSync(temporary, { force: true }); else await rename(temporary, store.blob(sha));
      return { sha, size, kind: SOUND.includes(kind) ? 'sound' : kind === 'mid' || kind === 'midi' ? 'midi' : 'other' };
    } catch (error) { rmSync(temporary, { force: true }); throw error; }
    finally { if (parcel) rmSync(parcel.file, { force: true }); const now = (incoming.get(studioId) ?? 0) - counted; if (now > 0) incoming.set(studioId, now); else incoming.delete(studioId); }
  }
  // A big file may come in parts: some ways to a server don't let much through at once, and a part that broke off can come again.
  const parcels = new Map(), dropParcel = p => { parcels.delete(p.id); rmSync(p.file, { force: true }); };
  /** The file this request is about, if it came in before. */
  const parcelOf = (url, user) => { const of = url.searchParams.get('parcel'); if (!of) return null; const p = parcels.get(of); return p?.user === user?.id ? p : refuse(404, 'That took too long. Send it again.'); };
  const forget = sha => { if (!music.holds(sha) && !store.get('SELECT 1 FROM files WHERE sha = ?1 UNION SELECT 1 FROM revisions WHERE sha = ?1', sha)) rmSync(store.blob(sha), { force: true }); };
  /** Sends a stored file, in part if asked, and always as something to save rather than to open. */
  function give(req, res, sha, name) {
    const file = store.blob(sha), size = statSync(file).size;
    const range = /^bytes=(\d+)-(\d*)$/.exec(req.headers.range ?? '');
    const from = range ? Number(range[1]) : 0, to = range && range[2] ? Math.min(size - 1, Number(range[2])) : size - 1;
    if (from > to) { res.writeHead(416, { 'Content-Range': `bytes */${size}` }); return res.end(); }
    res.writeHead(range ? 206 : 200, { 'Content-Type': 'application/octet-stream', 'Content-Disposition': `attachment; filename*=UTF-8''${encodeURIComponent(name)}`, 'Content-Length': to - from + 1, 'Accept-Ranges': 'bytes',
      'Cache-Control': 'private, no-store', ...(range ? { 'Content-Range': `bytes ${from}-${to}/${size}` } : {}) });
    pipeline(createReadStream(file, { start: from, end: to }), res).catch(() => res.destroy());
    return undefined;
  }
  const cleanName = name => text(name, 120).replace(/[/\\:*?"<>|]/g, '_').replace(/^\.+/, '') || 'file';
  const cleanMeta = raw => {
    let from;
    try { from = JSON.parse(raw || '{}') ?? {}; } catch { from = {}; }
    const meta = {};
    for (const key of ['rate', 'seconds', 'startSeconds', 'startBeats', 'bpm', 'startSamples', 'songRate']) if (Number.isFinite(from[key])) meta[key] = from[key];
    for (const key of ['take', 'who', 'note']) if (typeof from[key] === 'string') meta[key] = text(from[key], 60);
    return meta;
  };
  const fileOut = f => ({ id: f.id, name: f.name, version: f.version, kind: f.kind, size: f.size, meta: JSON.parse(f.meta), by: nameOf(f.by), byId: f.by, at: f.at });
  const revisionOut = r => ({ id: r.id, number: r.number, parent: r.parent, size: r.size, message: r.message, by: nameOf(r.by), at: r.at });

  const routes = [];
  const route = (method, pattern, run, open) => routes.push({ method, pattern: new RegExp('^/api' + pattern.replace(/:(\w+)/g, '(?<$1>[\\w-]+)') + '$'), run, open });

  route('POST', '/parcels', ({ user, body }) => {
    limit('upload ' + user.id, 30, 0.5);
    if (!Number.isSafeInteger(body.size) || body.size < 1) refuse(400, 'That didn’t make sense.');
    if (body.size > settings.maxFile) refuse(413, 'That file is too big.');
    const mine = [...parcels.values()].filter(p => p.user === user.id); if (mine.length >= 3) dropParcel(mine[0]);
    const p = { id: id(), user: user.id, size: body.size, got: 0, at: Date.now(), busy: false }; p.file = path.join(uploads, `parcel-${p.id}`); parcels.set(p.id, p);
    return { id: p.id, part: PART };
  });
  route('POST', '/parcels/:parcel/parts', async ({ req, url, user, params }) => {
    const p = parcels.get(params.parcel), from = Number(url.searchParams.get('from'));
    if (p?.user !== user.id) refuse(404, 'That took too long. Send it again.');
    if (p.busy || from !== p.got) refuse(409, 'That part doesn’t fit.', { got: p.got });
    p.busy = true; p.at = Date.now(); let n = 0;
    try {
      await pipeline(req, new Transform({ transform(part, _, done) { n += part.length; done(n > PART || from + n > p.size ? new Refused(413, 'That’s too much at once.') : null, part); } }), createWriteStream(p.file, { flags: from ? 'r+' : 'w', start: from, mode: 0o600 }));
      p.got = from + n; return { got: p.got };
    } finally { p.busy = false; if (!parcels.has(p.id)) rmSync(p.file, { force: true }); }
  });

  route('GET', '/hello', ({ req }) => ({ soul: 1, open: settings.open, mark, ...(isFar(req) && { invited: true }) }), true);
  route('POST', '/signup', async ({ req, body }) => {
    limit('signup ' + address(req), 5, 5 / 3600);
    if (isFar(req)) { if (!body.join) refuse(403, 'New people need an invite here. Open the link you were sent.'); findInvite(body.join); }
    if (!settings.open) refuse(403, 'New accounts are closed on this server.');
    const name = text(body.name, 24);
    if (!/^[\p{L}\p{N}][\p{L}\p{N} ._-]{1,23}$/u.test(name)) refuse(400, 'Pick a name of 2 to 24 letters and numbers.');
    if (typeof body.password !== 'string' || body.password.length < 8 || body.password.length > 200) refuse(400, 'Use a password of at least 8 characters.');
    if (store.get('SELECT 1 FROM users WHERE name = ?', name)) refuse(409, 'That name is taken.');
    const salt = randomBytes(16), pass = salt.toString('hex') + ':' + (await hashPassword(body.password, salt)).toString('hex');
    let made; try { made = settle(name, pass, body); } catch { refuse(409, 'That name is taken.'); }
    return { token: newToken(made.user, 30), you: card(person(made.user)), home: made.home };
  }, true);
  /** Somebody new, with a studio of their own. */
  const settle = (name, pass, { role, avatar }, also) => {
    const user = id(), home = id();
    store.together(() => {
      store.run('INSERT INTO users (id, name, pass, role, avatar, created) VALUES (?, ?, ?, ?, ?, ?)', user, name, pass, text(role, 24), JSON.stringify(cleanAvatar(avatar)), Date.now());
      store.run('INSERT INTO studios (id, owner, name, privacy, layout, created) VALUES (?, ?, ?, ?, ?, ?)', home, user, `${name}’s Studio`, 'private', JSON.stringify(startingLayout(String(role ?? '').toLowerCase())), Date.now());
      also?.(user);
    });
    return { user, home };
  };
  /** The addresses somebody can have typed or clicked to get in the way they did. They come from this server's own knowledge, never from what the request says. */
  const addressesFor = req => {
    if (isFar(req)) return far?.now.url ? [new URL(far.now.url).origin] : [];
    const ip = req.socket.localAddress.replace(/^::ffff:/, ''); return [`http://${ip.includes(':') ? `[${ip}]` : ip}:${req.socket.localPort}`, ...(settings.url ? [new URL(settings.url).origin] : [])];
  };
  /** Signing in with Google or Discord. The website has checked who it is; this server only sees its signed note. With a token along, that account gets the sign-in added to it. */
  route('POST', '/pass', async ({ req, body, token }) => {
    limit('login ' + address(req), 20, 20 / 600);
    const who = await passes.read(body.pass, addressesFor(req));
    if (who === 'offline') refuse(503, 'This server can’t reach shenaiganz.com right now. Try again in a moment.');
    if (!who) refuse(401, 'That sign-in didn’t work. Try it again.');
    const already = store.get('SELECT user FROM linked WHERE site = ?', who.id), mine = body.add ? whoHas(token) : null;
    if (body.add) {
      if (!mine || mine.guest) refuse(401, 'Sign in first.');
      if (already && already.user !== mine.id) refuse(409, `That sign-in already belongs to ${nameOf(already.user)} on this server.`);
      store.run('INSERT OR REPLACE INTO linked (site, user, via) VALUES (?, ?, ?)', who.id, mine.id, who.via); audit(null, mine.id, 'added a way to sign in', who.via);
      return { you: card(mine) };
    }
    if (already) { const user = person(already.user); if (user.banned) refuse(403, 'This account is closed.'); return { token: newToken(user.id, 30), you: card(user) }; }
    if (isFar(req)) { if (!body.join) refuse(403, 'New people need an invite here. Open the link you were sent.'); findInvite(body.join); }
    if (!settings.open) refuse(403, 'New accounts are closed on this server.');
    limit('signup ' + address(req), 5, 5 / 3600);
    // Whoever already has a studio on this very computer may not want a second one, so the page asks first.
    if (!body.make && !isFar(req) && store.get('SELECT 1 FROM users LIMIT 1')) return { unknown: true, name: who.name };
    // Their name, or that name with a number if somebody here has it already.
    const base = /^[\p{L}\p{N}][\p{L}\p{N} ._-]{1,23}$/u.test(who.name) ? who.name : 'Player';
    for (let n = 1; n < 200; ++n) {
      const name = n === 1 && base !== 'Player' ? base : `${base.slice(0, 19)} ${n === 1 ? 1 : n}`; if (settings.admins.includes(name.toLowerCase()) || store.get('SELECT 1 FROM users WHERE name = ?', name)) continue;
      const { user, home } = settle(name, null, body, u => store.run('INSERT INTO linked (site, user, via) VALUES (?, ?, ?)', who.id, u, who.via)); return { token: newToken(user, 30), you: card(person(user)), home, fresh: true };
    }
    return refuse(409, 'That name is taken.');
  }, true);
  route('POST', '/login', async ({ req, body }) => {
    const name = text(body.name, 24);
    limit('login ' + address(req), 20, 20 / 600);
    limit('login as ' + name.toLowerCase(), 10, 10 / 600);
    const row = store.get('SELECT id, pass, banned FROM users WHERE name = ? AND guest = 0', name);
    const [salt, key] = (row?.pass ?? '00:' + '0'.repeat(64)).split(':');
    const right = timingSafeEqual(await hashPassword(String(body.password ?? '').slice(0, 200), Buffer.from(salt, 'hex')), Buffer.from(key, 'hex'));
    if (!row || !right) refuse(401, 'That name and password don’t match.');
    if (row.banned) refuse(403, 'This account is closed.');
    return { token: newToken(row.id, 30), you: card(person(row.id)) };
  }, true);
  /** Looks at an invitation without using it up. */
  const inviteOf = code => {
    const invite = store.get('SELECT * FROM invites WHERE hash = ?', sha256(String(code ?? '').split('.')[0]));
    if (!invite || invite.expires < Date.now() || invite.uses < 1) refuse(410, 'This invite has run out or was taken back.');
    return invite;
  };
  /** The same, for whoever may use it: with a PIN, that comes after the code and a dot. The link alone then opens nothing, and after ten wrong PINs the invite is over. */
  const findInvite = code => {
    const invite = inviteOf(code), pin = String(code).split('.')[1]; if (!invite.pin || pin === invite.pin) return invite;
    if (!pin) refuse(403, 'This invite has a PIN. Ask whoever sent it, and get the newest Soul if there’s no place to type it.');
    const left = WRONG_PINS - invite.wrong - 1; store.run('UPDATE invites SET wrong = wrong + 1, uses = CASE WHEN ? > 0 THEN uses ELSE 0 END WHERE id = ?', left, invite.id);
    if (left <= 0) { audit(invite.studio, null, 'closed an invite after too many wrong PINs'); changed(invite.studio, 'invites'); refuse(410, 'That was the wrong PIN too many times, so this invite is over. Ask for a new one.'); }
    return refuse(403, `That’s not the PIN. ${left} ${left === 1 ? 'try' : 'tries'} left.`);
  };
  route('POST', '/invites/look', ({ req, body }) => {
    limit('invite ' + address(req), 30, 0.2);
    const invite = (String(body.code).includes('.') ? findInvite : inviteOf)(body.code), s = studio(invite.studio);
    return { studio: s.name, owner: nameOf(s.owner), role: invite.role, pin: !!invite.pin };
  }, true);
  /** Guests come in with an invitation and a name, for a day. */
  route('POST', '/guest', ({ req, body }) => {
    limit('signup ' + address(req), 5, 5 / 3600);
    findInvite(body.code);
    const name = text(body.name, 18);
    if (!/^[\p{L}\p{N}][\p{L}\p{N} ._-]{0,17}$/u.test(name)) refuse(400, 'Pick a name of up to 18 letters and numbers.');
    const user = id();
    store.run('INSERT INTO users (id, name, guest, role, avatar, created) VALUES (?, ?, 1, ?, ?, ?)', user, `${name} #${randomBytes(2).toString('hex')}`, text(body.role, 24) || 'Artist', JSON.stringify(cleanAvatar(body.avatar)), Date.now());
    return { token: newToken(user, 1), you: card(person(user)) };
  }, true);
  route('POST', '/logout', ({ token, user }) => {
    store.run('DELETE FROM tokens WHERE hash = ?', sha256(token));
    for (const c of [...online.get(user.id) ?? []]) if (c.token === sha256(token)) c.socket.close(4001);
    return {};
  });
  route('GET', '/me', ({ user, url }) => ({ you: { ...card(user), admin: isAdmin(user), via: store.get('SELECT via FROM linked WHERE user = ?', user.id)?.via ?? null, password: !user.guest && store.get('SELECT pass FROM users WHERE id = ?', user.id).pass !== null }, studios: store.all("SELECT * FROM studios WHERE owner = ?1 OR id IN (SELECT studio FROM members WHERE user = ?1) ORDER BY owner = ?1 DESC, created", user.id).map(s => brief(s, user)),
    places: store.all("SELECT * FROM studios WHERE (privacy = 'public' OR privacy = 'hall' AND ?) AND kind != 'studio' ORDER BY rowid", url.searchParams.has('halls') ? 1 : 0).filter(s => (SINCE[s.id] ?? 1) <= (Number(url.searchParams.get('halls')) || 1)).map(s => brief(s, user)),
    open: store.all("SELECT * FROM studios WHERE privacy = 'public' AND kind = 'studio' AND owner != ? ORDER BY created DESC LIMIT 60", user.id).map(s => brief(s, user)).filter(s => s.role),
    blocked: store.all('SELECT other FROM blocks WHERE user = ?', user.id).map(r => ({ id: r.other, name: nameOf(r.other) })) }));
  route('PATCH', '/me', ({ user, body }) => {
    store.run('UPDATE users SET role = ?, bio = ?, avatar = ? WHERE id = ?', 'role' in body ? text(body.role, 24) : user.role, 'bio' in body ? text(body.bio, 280) : user.bio, body.avatar ? JSON.stringify(cleanAvatar(body.avatar)) : user.avatar, user.id);
    const now = person(user.id);
    for (const c of online.get(user.id) ?? []) { c.user = now; const p = rooms.get(c.room)?.here.get(user.id); if (p) { p.user = now; tellRoom(c.room, { t: 'person', person: presence(p) }); } }
    return card(now);
  });
  route('DELETE', '/me', async ({ user, body }) => {
    if (!user.guest) {
      const { pass } = store.get('SELECT pass FROM users WHERE id = ?', user.id), [salt, key] = (pass ?? ':').split(':');
      // Whoever only signs in with Google or Discord has no password here, so they write their name.
      if (pass === null) { if (String(body.password ?? '').trim().toLowerCase() !== user.name.toLowerCase()) refuse(401, 'That isn’t your name here.'); }
      else if (!timingSafeEqual(await hashPassword(String(body.password ?? '').slice(0, 200), Buffer.from(salt, 'hex')), Buffer.from(key, 'hex'))) refuse(401, 'That password isn’t right.');
    }
    for (const s of store.all('SELECT id FROM studios WHERE owner = ?', user.id)) removeStudio(s.id);
    for (const c of [...online.get(user.id) ?? []]) c.socket.close(4001);
    music.gone(user.id); pinball.gone(user.id);
    store.run('DELETE FROM users WHERE id = ?', user.id);
    return {};
  });

  route('GET', '/friends', ({ user }) => store.all('SELECT * FROM friends WHERE a = ?1 OR b = ?1', user.id).map(f => {
    const other = person(f.a === user.id ? f.b : f.a);
    return { ...card(other), accepted: !!f.accepted, asked: f.a === user.id, ...(f.accepted ? whereabouts(other.id) : {}) };
  }));
  route('POST', '/friends', ({ user, body }) => {
    limit('friend ' + user.id, 20, 0.05);
    if (user.guest) refuse(403, 'Make an account to add friends.');
    const other = store.get('SELECT * FROM users WHERE guest = 0 AND (id = ? OR name = ?)', String(body.id ?? ''), text(body.name, 24));
    if (!other || other.id === user.id || isBlocked(user.id, other.id)) refuse(404, 'Nobody here has that name.');
    if (store.get('SELECT 1 FROM friends WHERE a = ? AND b = ?', other.id, user.id)) store.run('UPDATE friends SET accepted = 1 WHERE a = ? AND b = ?', other.id, user.id);
    else store.run('INSERT OR IGNORE INTO friends (a, b) VALUES (?, ?)', user.id, other.id);
    tell(other.id, { t: 'friends' });
    tell(user.id, { t: 'friends' });
    return {};
  });
  route('DELETE', '/friends/:other', ({ user, params }) => {
    store.run('DELETE FROM friends WHERE (a = ?1 AND b = ?2) OR (a = ?2 AND b = ?1)', user.id, params.other);
    tell(params.other, { t: 'friends' });
    return {};
  });
  route('PUT', '/blocks/:other', ({ user, params }) => {
    if (params.other === user.id || !person(params.other)) refuse(404, 'Nobody here has that name.');
    store.run('INSERT OR IGNORE INTO blocks (user, other) VALUES (?, ?)', user.id, params.other);
    store.run('DELETE FROM friends WHERE (a = ?1 AND b = ?2) OR (a = ?2 AND b = ?1)', user.id, params.other);
    for (const [me, them] of [[user.id, params.other], [params.other, user.id]]) tell(me, { t: 'apart', id: them });
    return {};
  });
  route('DELETE', '/blocks/:other', ({ user, params }) => { store.run('DELETE FROM blocks WHERE user = ? AND other = ?', user.id, params.other); return {}; });
  route('POST', '/reports', ({ user, body }) => {
    limit('report ' + user.id, 5, 0.01);
    if (!person(String(body.about))) refuse(404, 'Nobody here has that name.');
    const reason = text(body.reason, 1000) || refuse(400, 'Say what happened.');
    store.run('INSERT INTO reports (by, about, studio, reason, at) VALUES (?, ?, ?, ?, ?)', user.id, String(body.about), text(body.studio, 24), reason, Date.now());
    return {};
  });
  const onlyAdmin = user => isAdmin(user) || refuse(404, 'There’s nothing here.');
  route('GET', '/reports', ({ user }) => { onlyAdmin(user); return store.all('SELECT * FROM reports WHERE closed = 0 ORDER BY id DESC LIMIT 200').map(r => ({ ...r, by: nameOf(r.by), aboutName: nameOf(r.about) })); });
  route('POST', '/reports/:report', ({ user, params, body }) => {
    onlyAdmin(user);
    const report = store.get('SELECT * FROM reports WHERE id = ?', Number(params.report)) ?? refuse(404, 'There’s nothing here.');
    if (body.ban === true) {
      store.run('UPDATE users SET banned = 1 WHERE id = ?', report.about);
      store.run('DELETE FROM tokens WHERE user = ?', report.about);
      for (const c of [...online.get(report.about) ?? []]) c.socket.close(4001);
    }
    store.run('UPDATE reports SET closed = 1 WHERE id = ?', report.id);
    audit(null, user.id, body.ban ? 'closed an account' : 'closed a report', nameOf(report.about));
    return {};
  });

  function removeStudio(studioId) {
    const shas = store.all('SELECT sha FROM files WHERE studio = ?1 UNION SELECT r.sha FROM revisions r JOIN projects p ON p.id = r.project WHERE p.studio = ?1', studioId).map(r => r.sha);
    for (const p of [...rooms.get(studioId)?.here.values() ?? []]) { send(p.connection, { t: 'out', why: 'This studio was closed.' }); leave(p.connection); }
    rooms.delete(studioId);
    store.run('DELETE FROM studios WHERE id = ?', studioId);
    shas.forEach(forget);
  }
  route('POST', '/studios', ({ user, body }) => {
    if (user.guest) refuse(403, 'Make an account to have a studio of your own.');
    if (store.get('SELECT COUNT(*) AS n FROM studios WHERE owner = ?', user.id).n >= settings.maxStudios) refuse(409, `You can have ${settings.maxStudios} studios.`);
    const name = text(body.name, 40) || refuse(400, 'Give it a name.'), studioId = id();
    store.run('INSERT INTO studios (id, owner, name, privacy, layout, created) VALUES (?, ?, ?, ?, ?, ?)', studioId, user.id, name, ['public', 'unlisted'].includes(body.privacy) ? body.privacy : 'private',
      JSON.stringify(body.layout ? music.rewards.check(user.id, cleanLayout(body.layout)) : startingLayout(String(body.style ?? ''))), Date.now());
    audit(studioId, user.id, 'made the studio', name);
    return brief(studio(studioId), user);
  });
  route('PATCH', '/studios/:id', ({ user, params, body }) => {
    const s = need(params.id, user, 'owner');
    const name = 'name' in body ? text(body.name, 40) || s.name : s.name, privacy = ['public', 'unlisted', 'private'].includes(body.privacy) ? body.privacy : s.privacy, layout = body.layout ? JSON.stringify(music.rewards.check(s.owner, cleanLayout(body.layout), JSON.parse(s.layout))) : s.layout;
    store.run('UPDATE studios SET name = ?, privacy = ?, layout = ? WHERE id = ?', name, privacy, layout, s.id);
    if (privacy !== s.privacy) { audit(s.id, user.id, 'changed who can visit', privacy); if (privacy !== 'public') for (const other of [...rooms.get(s.id)?.here.keys() ?? []]) refreshRole(s.id, other); }
    if (name !== s.name) audit(s.id, user.id, 'renamed the studio', name);
    if (body.layout) audit(s.id, user.id, 'rearranged the studio');
    const now = studio(s.id);
    if (now.layout !== s.layout) { props.rearranged(s.id); pinball.rearranged(s.id); }
    tellRoom(s.id, { t: 'studio', name: now.name, privacy: now.privacy, layout: JSON.parse(now.layout) });
    return { ...brief(now, user), layout: JSON.parse(now.layout) };
  });
  route('DELETE', '/studios/:id', ({ user, params }) => { need(params.id, user, 'owner'); removeStudio(params.id); return {}; });
  /** Everything on the desk of a studio. */
  route('GET', '/studios/:id', ({ user, params }) => {
    const s = need(params.id, user, 'visitor');
    if (s.role === 'visitor') return { ...brief(s, user), layout: JSON.parse(s.layout) };
    return { ...brief(s, user), layout: JSON.parse(s.layout), notes: s.notes, notesRev: s.notesRev, used: storedBytes(s.id), most: settings.maxStudio,
      members: [...(s.owner ? [{ ...card(person(s.owner)), member: 'owner' }] : []), ...store.all('SELECT user, role FROM members WHERE studio = ?', s.id).map(m => ({ ...card(person(m.user)), member: m.role }))],
      files: store.all('SELECT * FROM files WHERE studio = ? ORDER BY at DESC', s.id).map(fileOut),
      comments: store.all('SELECT * FROM comments WHERE studio = ? ORDER BY at', s.id).map(c => ({ ...c, done: !!c.done, by: nameOf(c.by), byId: c.by })),
      cards: store.all('SELECT * FROM cards WHERE studio = ? ORDER BY place', s.id).map(c => ({ ...c, by: nameOf(c.by) })),
      projects: store.all('SELECT * FROM projects WHERE studio = ? ORDER BY created DESC', s.id).map(p => ({ id: p.id, name: p.name, head: p.head, revisions: store.all('SELECT * FROM revisions WHERE project = ? ORDER BY number DESC', p.id).map(revisionOut) })),
      chat: store.all('SELECT * FROM (SELECT * FROM chat WHERE studio = ? ORDER BY id DESC LIMIT 100) ORDER BY id', s.id).filter(c => !isBlocked(user.id, c.by)).map(c => ({ from: c.by, name: nameOf(c.by), text: c.text, at: c.at })),
      ...(RANK[s.role] >= RANK.editor ? { invites: store.all('SELECT id, role, expires, uses, by, created, pin FROM invites WHERE studio = ? AND uses > 0 AND expires > ?', s.id, Date.now()).map(i => ({ ...i, by: nameOf(i.by) })),
        history: store.all('SELECT by, what, detail, at FROM audit WHERE studio = ? ORDER BY id DESC LIMIT 100', s.id).map(a => ({ ...a, by: nameOf(a.by) })) } : {}) };
  });
  route('PUT', '/studios/:id/members/:other', ({ user, params, body }) => {
    const s = need(params.id, user, 'owner');
    if (s.kind !== 'studio' || !['editor', 'artist', 'listener'].includes(body.role) || params.other === user.id || !person(params.other)) refuse(400, 'That can’t be done.');
    // Only people who already came in, or friends, so nobody is put somewhere by a stranger.
    if (!store.get('SELECT 1 FROM members WHERE studio = ? AND user = ?', s.id, params.other) && !rooms.get(s.id)?.here.has(params.other) && !areFriends(user.id, params.other)) refuse(403, 'Invite them first.');
    store.run('INSERT INTO members (studio, user, role) VALUES (?1, ?2, ?3) ON CONFLICT (studio, user) DO UPDATE SET role = ?3', s.id, params.other, body.role);
    store.run('DELETE FROM bans WHERE studio = ? AND user = ?', s.id, params.other);
    audit(s.id, user.id, `made ${nameOf(params.other)} ${body.role}`);
    refreshRole(s.id, params.other);
    changed(s.id, 'members');
    return {};
  });
  route('DELETE', '/studios/:id/members/:other', ({ user, params }) => {
    const s = need(params.id, user, params.other === user.id ? 'listener' : 'owner');
    if (params.other === s.owner) refuse(400, 'The owner stays.');
    store.run('DELETE FROM members WHERE studio = ? AND user = ?', s.id, params.other);
    audit(s.id, user.id, 'removed a member', nameOf(params.other));
    refreshRole(s.id, params.other);
    changed(s.id, 'members');
    return {};
  });
  route('POST', '/studios/:id/invites', ({ user, params, body }) => {
    const s = need(params.id, user, 'editor');
    if (s.kind !== 'studio') refuse(400, 'Everyone can come in here.');
    const role = ['editor', 'artist', 'listener'].includes(body.role) ? body.role : 'artist';
    if (role === 'editor' && s.role !== 'owner') refuse(403, 'Only the owner can invite editors.');
    const code = id(15), inviteId = id(), pin = body.pin === true ? String(randomInt(10000)).padStart(4, '0') : null;
    store.run('INSERT INTO invites (id, hash, studio, role, expires, uses, by, created, pin) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)', inviteId, sha256(code), s.id, role, Date.now() + number(body.hours, 1, 720, 48) * 3600000, Math.floor(number(body.uses, 1, 50, 5)), user.id, Date.now(), pin);
    audit(s.id, user.id, 'made an invite', role);
    changed(s.id, 'invites');
    return { id: inviteId, code, ...(pin && { pin }) };
  });
  route('DELETE', '/studios/:id/invites/:invite', ({ user, params }) => {
    need(params.id, user, 'editor');
    store.run('DELETE FROM invites WHERE id = ? AND studio = ?', params.invite, params.id);
    audit(params.id, user.id, 'took back an invite');
    changed(params.id, 'invites');
    return {};
  });
  route('POST', '/invites/accept', ({ user, body }) => {
    limit('accept ' + user.id, 20, 0.2);
    // Whoever already has what it gives isn't asked for the PIN again.
    let invite = inviteOf(body.code); const s = studio(invite.studio), now = roleIn(s, user); if (now !== 'owner' && (!now || RANK[now] < RANK[invite.role])) invite = findInvite(body.code);
    if (store.get('SELECT 1 FROM bans WHERE studio = ? AND user = ?', s.id, user.id)) refuse(410, 'This invite has run out or was taken back.');
    if (now !== 'owner' && (!now || RANK[now] < RANK[invite.role])) store.together(() => {
      store.run('INSERT INTO members (studio, user, role) VALUES (?1, ?2, ?3) ON CONFLICT (studio, user) DO UPDATE SET role = ?3', s.id, user.id, invite.role);
      store.run('UPDATE invites SET uses = uses - 1 WHERE id = ?', invite.id);
      audit(s.id, user.id, 'joined with an invite', invite.role);
    });
    changed(s.id, 'members');
    return brief(s, user);
  });

  route('PUT', '/studios/:id/notes', ({ user, params, body }) => {
    const s = need(params.id, user, 'editor');
    if (body.rev !== s.notesRev) refuse(409, 'Someone else changed the notes meanwhile.', { notes: s.notes, notesRev: s.notesRev });
    store.run('UPDATE studios SET notes = ?, notesRev = notesRev + 1 WHERE id = ?', String(body.notes ?? '').slice(0, 50000), s.id);
    changed(s.id, 'notes', { by: user.id });
    return { notesRev: s.notesRev + 1 };
  });
  route('POST', '/studios/:id/cards', ({ user, params, body }) => {
    const s = need(params.id, user, 'artist'), said = text(body.text, 300) || refuse(400, 'Write something on it.'), cardId = id();
    if (store.get('SELECT COUNT(*) AS n FROM cards WHERE studio = ?', s.id).n >= 500) refuse(409, 'The board is full.');
    store.run('INSERT INTO cards (id, studio, col, text, place, by, at) VALUES (?, ?, ?, ?, ?, ?, ?)', cardId, s.id, COLUMNS.includes(body.col) ? body.col : 'ideas', said, Date.now(), user.id, Date.now());
    changed(s.id, 'cards');
    return { id: cardId };
  });
  route('PATCH', '/studios/:id/cards/:card', ({ user, params, body }) => {
    need(params.id, user, 'artist');
    const c = store.get('SELECT * FROM cards WHERE id = ? AND studio = ?', params.card, params.id) ?? refuse(404, 'That card is gone.');
    store.run('UPDATE cards SET col = ?, text = ?, place = ? WHERE id = ?', COLUMNS.includes(body.col) ? body.col : c.col, 'text' in body ? text(body.text, 300) || c.text : c.text, number(body.place, 0, 1e15, c.place), c.id);
    changed(params.id, 'cards');
    return {};
  });
  route('DELETE', '/studios/:id/cards/:card', ({ user, params }) => { need(params.id, user, 'artist'); store.run('DELETE FROM cards WHERE id = ? AND studio = ?', params.card, params.id); changed(params.id, 'cards'); return {}; });

  route('POST', '/studios/:id/files', async ({ req, url, user, params }) => {
    const s = need(params.id, user, 'artist');
    limit('upload ' + user.id, 30, 0.5);
    const name = cleanName(url.searchParams.get('name')), meta = cleanMeta(url.searchParams.get('meta'));
    const got = await receive(req, s.id, name), fileId = id();
    need(params.id, user, 'artist');      // they may have been taken out while it was coming in
    const version = (store.get('SELECT MAX(version) AS v FROM files WHERE studio = ? AND name = ?', s.id, name).v ?? 0) + 1;
    store.run('INSERT INTO files (id, studio, name, version, kind, size, sha, meta, by, at) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)', fileId, s.id, name, version, meta.take ? 'take' : got.kind, got.size, got.sha, JSON.stringify(meta), user.id, Date.now());
    if (meta.take && meta.seconds >= 5) music.rewards.did(user.id, 'takes', got.sha);
    if (meta.take && !user.guest) sports.progress.take(user.id, got.sha, meta.seconds, got.size);
    audit(s.id, user.id, meta.take ? 'sent a take' : 'shared a file', `${name}, version ${version}`);
    changed(s.id, 'files', { by: user.name, name, take: !!meta.take });
    return { id: fileId, version, sha: got.sha };
  });
  route('GET', '/studios/:id/files/:file', ({ req, res, user, params }) => {
    need(params.id, user, 'listener');
    const f = store.get('SELECT * FROM files WHERE id = ? AND studio = ?', params.file, params.id) ?? refuse(404, 'That file is gone.');
    return give(req, res, f.sha, f.name);
  });
  route('DELETE', '/studios/:id/files/:file', ({ user, params }) => {
    const s = need(params.id, user, 'artist'), f = store.get('SELECT * FROM files WHERE id = ? AND studio = ?', params.file, params.id) ?? refuse(404, 'That file is gone.');
    if (f.by !== user.id && RANK[s.role] < RANK.editor) refuse(403, 'Only whoever shared it, or an editor, can delete it.');
    store.run('DELETE FROM files WHERE id = ?', f.id);
    forget(f.sha);
    audit(s.id, user.id, 'deleted a file', f.name);
    changed(s.id, 'files');
    return {};
  });
  route('POST', '/studios/:id/comments', ({ user, params, body }) => {
    const s = need(params.id, user, 'listener'), said = text(body.text, 1000) || refuse(400, 'Write something.'), commentId = id();
    const file = body.file ? store.get('SELECT id FROM files WHERE id = ? AND studio = ?', String(body.file), s.id)?.id ?? refuse(404, 'That file is gone.') : null;
    store.run('INSERT INTO comments (id, studio, file, seconds, text, by, at) VALUES (?, ?, ?, ?, ?, ?, ?)', commentId, s.id, file, Number.isFinite(body.seconds) ? number(body.seconds, 0, 86400) : null, said, user.id, Date.now());
    changed(s.id, 'comments');
    return { id: commentId };
  });
  route('PATCH', '/studios/:id/comments/:comment', ({ user, params, body }) => {
    need(params.id, user, 'artist');
    store.run('UPDATE comments SET done = ? WHERE id = ? AND studio = ?', body.done === true ? 1 : 0, params.comment, params.id);
    changed(params.id, 'comments');
    return {};
  });

  // Root projects: every version is kept, and a version made from an old one is turned away until it's been compared.
  route('POST', '/studios/:id/projects', async ({ req, url, user, params }) => {
    const s = need(params.id, user, 'editor'), name = cleanName(url.searchParams.get('name')), message = text(url.searchParams.get('message') ?? '', 200);
    const projectId = url.searchParams.get('project'), parent = url.searchParams.get('parent') || null, fork = url.searchParams.get('fork') === '1';
    const find = () => store.get('SELECT * FROM projects WHERE id = ? AND studio = ?', projectId, s.id) ?? refuse(404, 'That project is gone.');
    const agree = p => { if (p.head !== parent) refuse(409, 'There’s a newer version than the one you worked on.', { head: revisionOut(store.get('SELECT * FROM revisions WHERE id = ?', p.head)) }); return p; };
    if (projectId && !fork) agree(find());
    limit('upload ' + user.id, 30, 0.5);
    const got = await receive(req, s.id, 'project.zip');
    need(params.id, user, 'editor');
    const saved = store.together(() => {
      let project = projectId && !fork ? agree(find()) : null;
      if (!project) { project = { id: id() }; store.run('INSERT INTO projects (id, studio, name, created) VALUES (?, ?, ?, ?)', project.id, s.id, name, Date.now()); }
      const count = store.get('SELECT COALESCE(MAX(number), 0) + 1 AS n FROM revisions WHERE project = ?', project.id).n, revision = id();
      store.run('INSERT INTO revisions (id, project, number, parent, sha, size, message, by, at) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)', revision, project.id, count, parent, got.sha, got.size, message, user.id, Date.now());
      store.run('UPDATE projects SET head = ? WHERE id = ?', revision, project.id);
      audit(s.id, user.id, 'saved a project version', `${name}, version ${count}`);
      changed(s.id, 'projects', { by: user.name, name });
      return { project: project.id, revision, number: count };
    });
    if (!user.guest) sports.progress.version(user.id, saved.project, got.sha, parent && store.get('SELECT by FROM revisions WHERE id = ?', parent)?.by);
    return saved;
  });
  /** Going back is a new version with old contents, so nothing is ever lost. */
  route('POST', '/studios/:id/projects/:project/restore', ({ user, params, body }) => {
    const s = need(params.id, user, 'editor');
    const p = store.get('SELECT * FROM projects WHERE id = ? AND studio = ?', params.project, s.id) ?? refuse(404, 'That project is gone.');
    const old = store.get('SELECT * FROM revisions WHERE id = ? AND project = ?', String(body.revision), p.id) ?? refuse(404, 'That version is gone.');
    return store.together(() => {
      const count = store.get('SELECT MAX(number) + 1 AS n FROM revisions WHERE project = ?', p.id).n, revision = id();
      store.run('INSERT INTO revisions (id, project, number, parent, sha, size, message, by, at) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)', revision, p.id, count, p.head, old.sha, old.size, `Back to version ${old.number}`, user.id, Date.now());
      store.run('UPDATE projects SET head = ? WHERE id = ?', revision, p.id);
      audit(s.id, user.id, 'went back to an older project version', `${p.name}, version ${old.number}`);
      changed(s.id, 'projects');
      return { revision, number: count };
    });
  });
  route('GET', '/studios/:id/projects/:project/:revision', ({ req, res, user, params }) => {
    need(params.id, user, 'listener');
    const r = store.get('SELECT r.*, p.name FROM revisions r JOIN projects p ON p.id = r.project WHERE r.id = ? AND p.id = ? AND p.studio = ?', params.revision, params.project, params.id) ?? refuse(404, 'That version is gone.');
    return give(req, res, r.sha, `${r.name}.zip`);
  });

  /** Where programs can find each other through routers. The relay's password lasts a few hours. */
  route('GET', '/ice', ({ user }) => {
    const stun = settings.stun.length ? settings.stun : far?.wanted ? STUN : [], servers = stun.length ? [{ urls: stun }] : [];
    if (settings.turn.length && settings.turnSecret) {
      const username = `${Math.floor(Date.now() / 1000) + 6 * 3600}:${user.id}`;
      servers.push({ urls: settings.turn, username, credential: createHmac('sha1', settings.turnSecret).update(username).digest('base64') });
    }
    return { iceServers: servers };
  });
  /** The link that works everywhere, for the person whose computer this server runs on. */
  route('POST', '/far', async ({ req, body }) => {
    const said = Buffer.from(String(req.headers['x-soul-host'] ?? '')), right = Buffer.from(settings.hostKey ?? '');
    if (!far || isFar(req) || !right.length || said.length !== right.length || !timingSafeEqual(said, right)) refuse(404, 'There’s nothing here.');
    if (body.on === true) return far.on(await farPort());
    return body.on === false ? far.off() : far.now;
  }, true);

  // The arcade's games keep to themselves; this is all they get to touch.
  const games = createGames({ store, settings, route, limit, refuse, tell, nameOf, isBlocked, peopleIn: studioId => [...rooms.get(studioId)?.here.keys() ?? []], give, tracks: () => music.tracks });
  Object.assign(on, games.on);
  // The gym and the court keep to themselves; this is all they get to touch.
  const sports = createSports({ store, settings, route, limit, refuse, tell, nameOf, isAdmin, isBlocked, text, audit, need });
  Object.assign(on, sports.on);
  // What people do together with music keeps to itself too.
  const music = createMusic({ store, settings, route, limit, refuse, tell, nameOf, isBlocked, text, id, need, receive, forget, give, mayPlay, areFriends, isAdmin, friendsOf, kindOf: studioId => studio(studioId).kind, peopleIn: studioId => [...rooms.get(studioId)?.here.keys() ?? []] });
  Object.assign(on, music.on);
  const props = createProps({ limit, refuse, tellRoom, presence, mayPlay, held: (user, hold) => street.held(user, hold) });
  Object.assign(on, props.on);
  const pinball = createPinball({ store, limit, refuse, tell, tellRoom, nameOf, peopleIn: studioId => [...rooms.get(studioId)?.here.keys() ?? []] });
  Object.assign(on, pinball.on);
  // Tico Rico and the vending machine: who may see them is kept with the account.
  const street = createStreet({ store, route, limit, refuse, tell, tellRoom, presence, chips: games.chips, hereIn: studioId => [...rooms.get(studioId)?.here.values() ?? []], kindOf: studioId => studio(studioId).kind });
  Object.assign(on, street.on);

  // The outside --------------------------------------------------------------------------------------------------
  const TYPES = { html: 'text/html; charset=utf-8', js: 'text/javascript; charset=utf-8', css: 'text/css; charset=utf-8', svg: 'image/svg+xml', png: 'image/png', jpg: 'image/jpeg', woff2: 'font/woff2', ttf: 'font/ttf', bin: 'application/octet-stream', map: 'application/json' };
  /** The page's own files, each read once: what's in it, a mark that changes with it, and a packed copy for lines that aren't this computer's own. */
  const pages = new Map(), pack = promisify(gzip);
  const pageOf = async (file, packed) => { const { mtimeMs, size } = statSync(file), old = pages.get(file); let p = old?.mark === `"${size}-${Math.round(mtimeMs)}"` ? old : null; if (!p) pages.set(file, p = { mark: `"${size}-${Math.round(mtimeMs)}"`, packed: null }); if (!packed) return { mark: p.mark, body: await readFile(file) }; return { mark: p.mark, body: await (p.packed ??= readFile(file).then(b => pack(b))) }; };
  const answerAll = async (req, res) => {
    // Anyone's program may ask, since a token has to come along and there are no cookies a page could borrow.
    res.setHeader('Access-Control-Allow-Origin', '*');
    res.setHeader('X-Content-Type-Options', 'nosniff');
    res.setHeader('Referrer-Policy', 'no-referrer');
    const answer = (status, value) => { if (res.headersSent) return res.destroy(); res.writeHead(status, { 'Content-Type': 'application/json', 'Cache-Control': 'no-store' }); return res.end(JSON.stringify(value)); };
    try {
      const url = new URL(req.url, 'http://soul'), where = url.pathname;
      if (req.method === 'OPTIONS') { res.writeHead(204, { 'Access-Control-Allow-Methods': 'GET, POST, PUT, PATCH, DELETE', 'Access-Control-Allow-Headers': 'authorization, content-type, range, x-soul-host', 'Access-Control-Max-Age': '600' }); return res.end(); }
      if (where === '/health') { store.get('SELECT 1'); return answer(200, { ok: true, online: online.size }); }
      if (!where.startsWith('/api/')) {
        const name = where === '/' ? 'index.html' : where.slice(1), file = settings.client && /^[\w-]+\.(html|js|css|svg|png|jpg|ttf|woff2|bin)$/.test(name) ? path.join(settings.client, name) : null;
        if (!file || !existsSync(file) || req.method !== 'GET') return answer(404, { error: 'There’s nothing here.' });
        // Files with their contents in their name never change, so they're fetched once. The others are asked about each time, and only sent again when they're different.
        const packed = /\.(html|js|css|svg|ttf)$/.test(name) && /\bgzip\b/.test(req.headers['accept-encoding'] ?? '') && !/^(127\.0\.0\.1|localhost|\[::1\])(:|$)/.test(req.headers.host ?? ''), { mark, body } = await pageOf(file, packed), kept = /-[0-9A-Z]{8}\.(js|bin)$/.test(name) ? 'public, max-age=31536000, immutable' : 'no-cache', tag = packed ? mark.replace(/"$/, '-z"') : mark;
        if ((req.headers['if-none-match'] ?? '').split(/, */).some(t => t.replace(/^W\//, '') === tag)) { res.writeHead(304, { ETag: tag, 'Cache-Control': kept, Vary: 'Accept-Encoding' }); return res.end(); }
        res.writeHead(200, { 'Content-Type': TYPES[name.split('.').pop()], 'Cache-Control': kept, ETag: tag, Vary: 'Accept-Encoding', ...(packed && { 'Content-Encoding': 'gzip' }), 'Content-Length': body.length,
          'Content-Security-Policy': "default-src 'none'; script-src 'self' blob: 'wasm-unsafe-eval'; worker-src 'self' blob:; style-src 'self' 'unsafe-inline'; img-src 'self' data: blob:; media-src 'self' blob: mediastream:; font-src 'self'; connect-src 'self' ws: wss: http: https:; base-uri 'none'; form-action 'none'; frame-ancestors 'none'" });
        return res.end(body);
      }
      limit('address ' + address(req), 300, 60);
      for (const r of routes) {
        const found = r.method === req.method && r.pattern.exec(where);
        if (!found) continue;
        const token = (req.headers.authorization ?? '').replace(/^Bearer /, ''), user = r.open ? null : whoHas(token) ?? refuse(401, 'Sign in first.');
        if (user) limit('person ' + user.id, 120, 30);
        const takesFile = req.method === 'POST' && /\/(files|projects|tracks|parts)$/.test(where);
        if (takesFile) req.parcel = parcelOf(url, user);
        const body = !takesFile && req.method !== 'GET' ? await readJson(req) : {};
        const result = await r.run({ req, res, url, user, token, params: found.groups ?? {}, body });
        return result === undefined ? undefined : answer(200, result);
      }
      return answer(404, { error: 'There’s nothing here.' });
    } catch (error) {
      if (error instanceof Refused) return answer(error.status, { error: error.message, ...error.more });
      if (error?.code !== 'ERR_STREAM_PREMATURE_CLOSE' && error?.code !== 'ECONNRESET') console.error(error);
      return answer(500, { error: 'Something went wrong on the server.' });
    }
  };
  const makeServer = () => { const one = http.createServer(answerAll); one.requestTimeout = 3600000; one.headersTimeout = 20000; one.keepAliveTimeout = 100000; /* longer than the invite tunnel keeps a quiet line (90 s): the other way round, a click can land on a line this side has just hung up */ one.on('upgrade', upgrade); return one; };       // a big file on a slow line takes long

  const sockets = new WebSocketServer({ noServer: true, maxPayload: 256 * 1024 });
  function upgrade(req, socket, head) {
    if (new URL(req.url, 'http://soul').pathname !== '/ws' || sockets.clients.size > 5000) return socket.destroy();
    return sockets.handleUpgrade(req, socket, head, ws => {
      const connection = { socket: ws, user: null, token: null, room: null, alive: true, allowance: new Allowance(200, 60), pieces: new Allowance(400, 130), bytes: new Allowance(1200000, 450000) };
      // Too slow to say hello isn’t signed out: a busy computer just tries again.
      const hurry = setTimeout(() => ws.close(4008), settings.hello ?? 30000);
      ws.on('pong', () => { connection.alive = true; });
      ws.on('error', () => {});
      ws.on('close', () => {
        clearTimeout(hurry);
        if (!connection.user) return;
        leave(connection, true, true);
        for (const room of rooms.values()) room.knocks.delete(connection.user.id);
        const mine = online.get(connection.user.id);
        mine?.delete(connection);
        if (mine && !mine.size) online.delete(connection.user.id);
        if (!closing) tellFriends(connection.user.id);
      });
      ws.on('message', (data, isBinary) => {
        if (isBinary && connection.user) return pass(connection, data);
        let m;
        try { m = isBinary ? null : JSON.parse(data); } catch { m = null; }
        if (!m || typeof m !== 'object') return ws.close(1003);
        if (!connection.user) {
          const user = m.t === 'hello' ? whoHas(m.token) : null;
          if (!user) return ws.close(4001);
          clearTimeout(hurry);
          connection.user = user;
          connection.halls = m.halls === true; connection.rooms = Number.isInteger(m.rooms) ? m.rooms : 1;
          connection.token = sha256(m.token);
          if (!online.has(user.id)) online.set(user.id, new Set());
          online.get(user.id).add(connection);
          send(connection, { t: 'welcome', you: card(user), now: Date.now() });
          return tellFriends(user.id);
        }
        if (!connection.allowance.take()) return m.t === 'move' ? undefined : send(connection, { t: 'error', error: 'Too fast. Wait a moment and try again.' });
        try {
          if (!Object.hasOwn(on, m.t)) refuse(400, 'That didn’t make sense.');
          const p = rooms.get(connection.room)?.here.get(connection.user.id);
          if (!p && !WITHOUT_ROOM.includes(m.t)) refuse(409, 'Go into a studio first.');
          on[m.t](connection, m, p);
        } catch (error) {
          if (!(error instanceof Refused)) console.error(error);
          send(connection, { t: 'error', of: m.t, error: error instanceof Refused ? error.message : 'Something went wrong on the server.' });
        }
        return undefined;
      });
    });
  }
  const server = makeServer();
  let farOpening = null;
  const farPort = () => farOpening ??= new Promise((done, fail) => { farServer = makeServer(); farServer.once('error', fail); farServer.listen(0, '127.0.0.1', () => done(farServer.address().port)); });

  const timers = [
    // Where everyone is, ten times a second, and only those who moved.
    setInterval(() => {
      for (const room of rooms.values()) {
        const moved = [...room.here.values()].filter(p => p.moved);
        if (!moved.length) continue;
        const message = { t: 'moves', moves: moved.map(p => [p.user.id, p.x, p.y, p.z, p.a, p.pose, p.zone]) };
        for (const p of moved) p.moved = false;
        for (const p of room.here.values()) send(p.connection, message);
      }
    }, 100),
    setInterval(() => {
      for (const mine of online.values()) for (const c of mine) {
        if (!c.alive) { c.socket.terminate(); continue; }
        c.alive = false;
        c.socket.ping();
        // A signed-out or closed account doesn't stay connected.
        const row = store.get('SELECT expires FROM tokens WHERE hash = ?', c.token);
        if (!row || row.expires < Date.now()) c.socket.close(4001);
      }
    }, settings.heartbeat ?? 15000),
    setInterval(() => {
      const now = Date.now();
      for (const [key, a] of allowances) if (now - a.at > 3600000) allowances.delete(key);
      for (const p of parcels.values()) if (now - p.at > 3600000 && !p.busy) dropParcel(p);
      store.run('DELETE FROM tokens WHERE expires < ?', now);
      store.run('DELETE FROM invites WHERE expires < ?', now - 7 * DAY);
      store.run('DELETE FROM audit WHERE at < ?', now - 365 * DAY);
      store.run('DELETE FROM users WHERE guest = 1 AND created < ? AND id NOT IN (SELECT user FROM tokens)', now - 2 * DAY);
      music.tidy();
    }, 3600000),
  ];
  for (const timer of timers) timer.unref();
  return {
    server, store, settings, far, farPort, games, sports, music, pinball,
    listen: (port, host) => new Promise((done, fail) => { server.once('error', fail); server.listen(port, host, () => done(server.address().port)); }),
    async close() {
      closing = true;
      far?.off();
      timers.forEach(clearInterval);
      games.close();
      sports.close();
      music.close(); street.close();
      for (const ws of sockets.clients) ws.terminate();
      for (const one of [server, farServer]) if (one) await new Promise(done => { one.close(done); one.closeAllConnections(); });
      await new Promise(done => setTimeout(done, 20));
      store.close();
    },
  };
}
