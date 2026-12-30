// The session itself: signing in, being somewhere, talking, sending music, recording. It draws nothing.
// A screen asks it to do things by name and hears back what changed, so the screen may live in another window.
import { Api, readInvite, writeInvite, fromApp } from './api.js';
import { onMac } from './bridge.js';
import { SiteLine } from './site.js';
import { loudest, Mixer } from './sound/mixer.js';
import { Mesh } from './sound/mesh.js';
import { MusicSender } from './sound/send.js';
import { Recorder } from './sound/recorder.js';
import { SOUNDS, HUSH, midiFile } from './sound/instruments.js';
import { SongClock } from './sound/take.js';
import { ToRoot } from './sound/toroot.js';
import { RATE } from './sound/playbuffer.js';
import { keep, kept, let_go } from './keep.js';
import { BoothSound, FRESH } from './sound/booth.js';
import { JamSound } from './sound/jam.js';
import { PremiereSound } from './sound/premiere.js';
import { StageSound } from './sound/stage.js';
import { PartySound } from './sound/party.js';
import { cleanBeat } from './play/beat.js';

const NEAR = 9, FAR = 13, MOST_LINES = 8, AUDIENCE = 24;
const DEFAULTS = { server: '', quality: 'medium', frames: 'auto', showFrames: false, spatial: true, micMode: 'push', micDevice: '', speaker: '', voiceVolume: 1, musicVolume: 1, musicQuality: 'high', musicDelay: 0.18, ownDelay: null, cleanMic: true, talkKey: 'Space', look: 'over', toRoot: false, feels: '' };

export class Core {
  /** bridge: the line to the app, or null in a plain browser. store: { load(), save(settings) }. */
  constructor({ bridge, store, worklet, server }) {
    this.bridge = bridge; this.store = store; this.listeners = {}; this.server = server;
    this.state = { stage: 'start', online: false, me: null, studios: [], places: [], open: [], blocked: [], friends: [], room: null, desk: null, chat: [], knocks: [], status: 'Available', settings: { ...DEFAULTS }, mic: { on: false, talking: false, whisper: null, devices: [], outputs: [] },
      music: { kind: null, name: '', sources: [] }, screen: { mine: false, from: null }, record: { on: false, counting: 0, seconds: 0, shared: false }, takes: [], app: !!bridge, returning: false, busy: {}, programs: null, band: null, booth: FRESH, crate: null, jam: null, beats: null, hearing: null, premiere: null, premieres: null, again: null, club: null, rewards: null, offset: 0, around: [], hosting: null, toRoot: {}, props: { off: [], tv: {} }, street: null };
    this.booth = new BoothSound(this);
    this.mixer = new Mixer(worklet); this.jam = new JamSound(this); this.premiere = new PremiereSound(this); this.stage = new StageSound(this); this.party = new PartySound(this);
    this.mesh = new Mesh((to, data) => this.say({ t: 'signal', to, data }), {
      voice: (id, track) => this.mixer.voice(id, track), music: (id, bytes) => { if (this.person(id)?.media.daw) this.mixer.packet(id, bytes); },
      changed: () => this.linesChanged(), closed: id => { this.mixer.person(id).voice?.stop(); this.mixer.person(id).early = null; this.mixer.stopMusic(id); this.linesChanged(); },
      around: (kind, ids, bytes) => this.around(kind, ids, bytes), held: id => { const one = this.mixer.people.get(id)?.speech; return one ? Math.min(0.8, one.held + 0.1) : null; } });
    this.voiceSender = new MusicSender(bytes => { const { talking, whisper } = this.state.mic, ids = this.mesh.detours.filter(id => !whisper || id === whisper); return talking && ids.length ? this.around(1, ids, bytes) : 0; }); this.voiceSender.quality = 'voice';
    this.sender = new MusicSender(bytes => this.mesh.music(bytes));
    this.root = new ToRoot(this); this.recorder = new Recorder(this.mixer); this.bandRecorder = new Recorder(this.mixer); this.played = [];
    this.ownSong = new SongClock();
    this.offset = 0; this.retry = 0; this.wants = null;
    this.site = new SiteLine(this);
    if (bridge) { this.wireBridge(); bridge.on.invited = () => this.lookForInvite(); }
    navigator.mediaDevices?.addEventListener?.('devicechange', () => this.listDevices());
    setInterval(() => this.tick(), 100); setInterval(() => this.lips(), 33);
    setInterval(() => this.chooseLines(), 1000);
  }
  on(name, run) { (this.listeners[name] ??= new Set()).add(run); return () => this.listeners[name].delete(run); }
  emit(name, value) { for (const run of this.listeners[name] ?? []) run(value); }
  /** Changes part of the state and tells the screens which part. */
  set(part) { Object.assign(this.state, part); this.emit('state', part); }
  tell(text, kind = 'note') { this.emit('toast', { text, kind }); }
  person(id) { return this.state.room?.people.find(p => p.id === id); }
  get mine() { return this.person(this.state.me?.id); }
  async do(name, args = {}) { const run = this.can[name]; if (!run) throw new Error(`Soul can’t ${name}.`); return run.call(this, args); }

  // Starting -----------------------------------------------------------------------------------------------------
  async start() {
    const saved = await this.store.load().catch(() => ({})) ?? {};
    this.set({ settings: { ...DEFAULTS, ...saved.settings } });
    this.applySettings(); if (!this.looked) { this.looked = true; this.site.look(); }
    this.tokens = { ...saved.tokens };
    await this.hostAgain(saved);
    this.api = new Api(this.server || this.state.settings.server || location.origin);
    this.api.token = this.tokens[this.api.base] ?? saved.token ?? null;
    if (this.api.token) await this.begin().catch(error => { if (error.status === 401) { this.api.token = null; this.save(); } this.set({ stage: error.offline ? 'offline' : 'sign-in' }); if (error.offline) setTimeout(() => this.state.stage === 'offline' && this.start(), 4000); });
    else this.set({ stage: 'sign-in' });
  }
  /** An invite somebody clicked in their browser. The app holds it until the page is there to take it. */
  async lookForInvite() { const link = fromApp(await this.bridge?.ask('invited').catch(() => '')); if (link) this.emit('invited', { link }); }
  /** Whoever goes to a friend's server and comes back is still signed in at both. */
  save() {
    if (this.api) { const { base, token } = this.api, { [base]: _, ...rest } = this.tokens ?? {}; this.tokens = Object.fromEntries(Object.entries({ ...rest, ...(token && { [base]: token }) }).slice(-8)); }
    this.store.save({ token: this.api?.token, tokens: this.tokens, settings: this.state.settings }).catch(() => {});
  }
  /** Whoever runs a server on this computer finds it running again. */
  async hostAgain(saved) {
    const { server } = this.state.settings; if (!this.bridge || this.server || !/^http:\/\/[\w.-]+:8787$/.test(server)) return;
    const on = await this.bridge.ask('host', { only: new URL(server).hostname }).catch(error => { if (!this.saidWhy) this.tell(error.message, 'bad'); this.saidWhy = true; return null; }); if (!on?.local) return;
    this.nowHosting(on); if (on.local === server) return;
    // It used to be known by an address in the network, and that can change.
    const token = this.tokens[server] ?? saved.token; if (token) this.tokens[on.local] ??= token; delete this.tokens[server]; saved.token = null;
    this.set({ settings: { ...this.state.settings, server: on.local } });
  }
  nowHosting(on) { this.hosted = on; this.set({ hosting: { local: on.local, near: on.url, far: !!on.key } }); }
  /** Asks this computer's own server, and only that one, about the link that works everywhere. */
  async askFar(body) {
    if (!this.hosted?.key) throw new Error('This needs a studio that runs on this computer, in the Soul app.');
    const res = await fetch(`${this.hosted.local}/api/far`, { method: 'POST', headers: { 'content-type': 'application/json', 'x-soul-host': this.hosted.key }, body: JSON.stringify(body) }).catch(() => null);
    if (!res?.ok) throw new Error('The server on this computer didn’t answer. Close Soul and open it again.');
    return res.json();
  }
  /** The address is so new that not everybody can find it yet: keeps asking until the server has seen it work. */
  async watchFar(url) {
    if (this.watching === url) return; this.watching = url;
    while (this.watching === url && this.state.hosting?.open === url) {
      await new Promise(done => setTimeout(done, 1500)); const now = await this.askFar({}).catch(() => null);
      if (this.state.hosting?.open !== url) break;
      if (now && (!now.looking || now.url !== url)) { this.set({ hosting: { ...this.state.hosting, open: now.state === 'on' ? now.url : null, looking: !!now.looking, sure: !!now.sure } }); if (now.looking) this.watchFar(now.url); break; }
    }
    if (this.watching === url) this.watching = null;
  }
  async begin() {
    const all = await this.api.get('/me?halls=2');
    this.set({ stage: 'in', me: all.you, studios: all.studios, places: all.places, open: all.open, blocked: all.blocked });
    await this.loadWays(); this.can.street.call(this, { do: 'look' });
    this.connect(); this.loadFriends(); this.listDevices(); this.sendKept();
  }
  /** What helps two computers find each other. */
  async loadWays() { this.mesh.servers = (await this.api.get('/ice').catch(() => ({ iceServers: [] }))).iceServers; }
  async refresh() { const all = await this.api.get('/me?halls=2'); this.set({ me: all.you, studios: all.studios, places: all.places, open: all.open, blocked: all.blocked }); }
  async loadFriends() {
    if (!this.state.me) return;
    try { this.set({ friends: this.state.me.guest ? [] : await this.api.get('/friends') }); }
    catch (error) { if (error.status !== 401) throw error; } // Signed out just then: there is no list to show.
  }
  connect() {
    clearTimeout(this.again); this.socket?.close();
    const socket = this.socket = new WebSocket(this.api.base.replace(/^http/, 'ws') + '/ws');
    socket.onopen = () => socket.send(JSON.stringify({ t: 'hello', token: this.api.token, halls: true, rooms: 2 }));
    socket.binaryType = 'arraybuffer';
    socket.onmessage = ({ data }) => { if (typeof data !== 'string') return this.cameAround(data); const m = JSON.parse(data); return this.heard[m.t]?.call(this, m); };
    socket.onclose = ({ code }) => {
      if (this.socket !== socket) return;
      this.set({ online: false });
      if (code === 4001) return this.signedOut('You were signed out.');
      // Lines between people carry on without the server for a while; it comes back by itself.
      this.again = setTimeout(() => this.connect(), Math.min(15000, 500 * 2 ** this.retry++) + Math.random() * 400);
      return undefined;
    };
  }
  say(m) { if (this.socket?.readyState === 1) this.socket.send(JSON.stringify(m)); }
  signedOut(why) { this.leaveRoom(); const s = this.socket; this.socket = null; s?.close(); clearTimeout(this.again); this.api.token = null; this.save(); this.set({ stage: 'sign-in', me: null, online: false, friends: [], studios: [] }); if (why) this.tell(why, 'bad'); }

  // What the server says -----------------------------------------------------------------------------------------
  heard = {
    welcome(m) {
      this.retry = 0; this.offset = m.now - Date.now(); this.set({ online: true, offset: this.offset });
      const back = this.wants ?? this.state.room?.studio.id;
      if (back) this.say({ t: 'enter', studio: back });
      this.sendKept();
    },
    async room(m) {
      this.wants = null;
      const same = this.state.room?.studio.id === m.studio.id;
      if (!same) this.leaveRoom(true);
      const here = new Set(m.people.map(p => p.id));
      for (const id of this.mesh.ids) if (!here.has(id)) this.mesh.forget(id);
      this.set({ room: { studio: m.studio, people: m.people, transport: m.transport, leader: m.leader }, knocks: m.knocks, ...(same ? {} : { chat: [], desk: null, status: 'Available' }) });
      for (const p of m.people) { this.mixer.place(p.id, p.x, p.z, p.zone); this.hearBand(p); }
      if (same && this.state.band) this.say({ t: 'band', kind: this.state.band.kind, sound: this.state.band.sound });
      this.tellMedia(); this.chooseLines(); this.tellApp();
      if (same && this.drink) this.say({ t: 'prop', do: 'hold', what: this.drink });
      if (same && this.onDecks) this.say({ t: 'booth', do: 'take' });
      if (same && this.jam.key) this.say({ t: 'jam', do: 'sit', key: this.jam.key });
      if (same && this.lastMove) this.say({ t: 'move', ...this.lastMove });
      if (m.studio.role !== 'visitor') await this.loadDesk();
      this.emit('entered', { id: m.studio.id, same });
    },
    joined(m) { this.withPeople(people => [...people.filter(p => p.id !== m.person.id), m.person]); this.mixer.place(m.person.id, m.person.x, m.person.z, m.person.zone); this.chooseLines(); if (this.state.status !== 'Do not disturb') this.tell(`${m.person.name} came in`); },
    left(m) { const who = this.person(m.id); this.mesh.forget(m.id); this.mixer.forget(m.id); this.withPeople(people => people.filter(p => p.id !== m.id)); if (who && this.state.status !== 'Do not disturb') this.tell(`${who.name} left`); if (this.state.screen.from === m.id) this.set({ screen: { ...this.state.screen, from: null } }); },
    person(m) {
      const before = this.person(m.person.id);
      this.withPeople(people => people.map(p => p.id === m.person.id ? m.person : p));
      this.hearBand(m.person);
      if (before?.media.daw && !m.person.media.daw) this.mixer.stopMusic(m.person.id);
      if (m.person.id === this.state.me.id && before && before.member !== m.person.member) { this.set({ room: { ...this.state.room, studio: { ...this.state.room.studio, role: m.person.member } } }); this.loadDesk(); if (this.state.music.kind && !m.person.media.daw) this.can.stopMusic.call(this); this.tell(`You’re now ${m.person.member} here`); }
      this.linesChanged();
    },
    moves(m) { for (const [id, x, y, z, a, pose, zone] of m.moves) { const p = this.person(id); if (p) Object.assign(p, { x, y, z, a, pose, zone }); this.mixer.place(id, x, z, zone); } this.emit('moves', m.moves); },
    notes(m) { this.mixer.notes(m.id, m.e, m.e[0][0]); this.emit('played', { id: m.id, e: m.e.map(([, ...e]) => e) }); },
    chat(m) { this.set({ chat: [...this.state.chat.slice(-199), m] }); if (m.from !== this.state.me.id) this.emit('said', m); else this.emit('spoke', m); },
    signal(m) { if (this.person(m.from)) this.mesh.hear(m.from, this.state.me.id, m.data); },
    transport(m) { if (this.state.room) this.set({ room: { ...this.state.room, transport: m.transport, leader: m.leader === undefined ? this.state.room.leader : m.leader } }); },
    ask(m) {
      // A plugin can't press play in the DAW it's in, so it stays a question.
      this.emit('asked', m);
    },
    record(m) {
      if (m.on) { if (this.mayUpload && this.state.record.armed !== false) this.can.record.call(this, { on: true, shared: true, take: m.take, wait: Math.max(0, m.at - this.offset - Date.now()), by: m.name }); }
      else if (this.state.record.on && this.state.record.shared) this.can.record.call(this, { on: false });
    },
    studio(m) { if (this.state.room) { this.set({ room: { ...this.state.room, studio: { ...this.state.room.studio, name: m.name, privacy: m.privacy, layout: m.layout } } }); this.tellApp(); } },
    changed(m) { if (m.what === 'files' && m.name && m.by !== this.state.me.name) this.tell(m.take ? `New take from ${m.by}` : `${m.by} shared ${m.name}`); if (m.what === 'projects' && m.name && m.by !== this.state.me.name) this.tell(`${m.by} saved a new version of ${m.name}`); this.loadDesk(); },
    knock(m) { this.set({ knocks: [...this.state.knocks.filter(k => k.id !== m.id), m] }); if (this.state.status !== 'Do not disturb') this.emit('knock', m); },
    knocked(m) { this.set({ knocks: this.state.knocks.filter(k => k.id !== m.id) }); },
    answered(m) { if (m.open) { this.tell('The door opened'); this.say({ t: 'enter', studio: m.studio }); } else this.tell('Nobody opened this time'); },
    out(m) { this.leaveRoom(); this.tell(m.why, 'bad'); this.refresh().catch(() => {}); },
    moved() { this.leaveRoom(); this.tell('You went on in another window'); },
    apart(m) { this.mesh.forget(m.id); this.loadFriends(); },
    friend(m) { this.set({ friends: this.state.friends.map(f => f.id === m.id ? { ...f, online: false, studio: undefined, studioName: undefined, status: undefined, ...m } : f) }); },
    friends() { this.loadFriends(); }, ice() { this.loadWays(); },
    /** The games. What moves many times a second goes round the rest of the page. */
    play(m) {
      if (m.what === 'frame') return this.emit('frame', m);
      const games = { tables: [], chips: null, record: {}, table: null, ...this.state.games };
      if (m.chips) games.chips = m.chips;
      if (m.what === 'tables') { games.tables = m.tables; if (m.games) games.games = m.games; if (m.record) games.record = m.record; if (m.at !== undefined && games.table?.id !== m.at) games.table = null; }
      if (m.what === 'table') games.table = { ...m, ends: m.view.until ? m.view.until - m.now + Date.now() : null };
      if (m.what === 'closed' && games.table?.id === m.id) { games.table = null; if (m.why) this.tell(m.why); }
      this.set({ games }); return this.party.sync();
    },
    props(m) { this.set({ props: { off: m.off, tv: m.tv } }); },
    /** Tico Rico and the vending machine. `people` only ever has somebody in it for whoever told the server they are 18 or older and want to see it. */
    street(m) {
      const was = this.state.street ?? { me: null, people: {}, said: null }, now = { ...was }, timed = b => b && { ...b, since: Date.now() - b.ago };
      if (m.me) { now.me = m.me; if (!m.me.on) now.people = {}; } if (m.people) now.people = Object.fromEntries(Object.entries(m.people).map(([id, b]) => [id, timed(b)]));
      if (m.who) { now.people = { ...now.people }; if (m.now) now.people[m.who] = timed(m.now); else delete now.people[m.who]; } if (m.say || m.got || m.cd || m.pull) now.said = { n: (was.said?.n ?? 0) + 1, say: m.say ?? null, to: m.to ?? null, got: m.got ?? null, cd: m.cd ?? null, pull: m.pull ?? null }; if (m.me && !m.me.on) { now.glasses = {}; now.feel = null; }
      if (m.glasses) now.glasses = m.glasses; if (m.glass) { now.glasses = { ...now.glasses }; if (m.glass.what) now.glasses[m.glass.who] = m.glass.what; else delete now.glasses[m.glass.who]; } if (m.feel !== undefined) now.feel = m.feel && { ...m.feel, since: Date.now() }; this.set({ street: now });
    },
    booth(m) { this.booth.heard(m); }, jam(m) { this.jam.heard(m); }, premiere(m) { this.premiere.heard(m); }, club(m) { this.stage.heard(m); },
    /** Something they did with music was counted, and now and then it brings something. */
    rewards({ counts, have, fresh }) { this.set({ rewards: { counts, have } }); if (fresh.length) this.emit('earned', fresh); },
    /** Something happened to a beat on the shelf. */
    beats({ what, by, name }) { if (what !== 'shelf') this.tell(what === 'on' ? `${by.name} went on with your beat: ${name}` : what === 'for' ? `${by.name} left you a beat: ${name}. It’s on the shelf in the Beat Room` : `${by.name} picked up your beat ${name}`); if (this.state.beats) this.can.beats.call(this).catch(() => {}); },
     pin(m) { this.emit('pin', m); }, gym(m) { this.emit('gym', m); }, game(m) { this.emit('game', m); }, sports(m) { this.emit('sports', m); },
    error(m) { if (m.of === 'enter') { this.wants = null; if (!this.state.room) this.emit('entered', null); } this.tell(m.error, 'bad'); },
  };
  withPeople(change) { if (this.state.room) { this.set({ room: { ...this.state.room, people: change(this.state.room.people) } }); this.tellApp(); } }
  get mayUpload() { return ['artist', 'editor', 'owner'].includes(this.state.room?.studio.role); }
  async loadDesk() {
    const id = this.state.room?.studio.id;
    if (!id || this.state.room.studio.role === 'visitor') return;
    const desk = await this.api.get(`/studios/${id}`).catch(() => null);
    if (desk && this.state.room?.studio.id === id) this.set({ desk, ...(this.state.chat.length ? {} : { chat: desk.chat }) });
  }
  /** Out of a room: everything that was being sent or heard stops first. */
  leaveRoom(staying = false) {
    this.stopAll(); this.mesh.closeAll();
    for (const id of [...this.mixer.people.keys()]) this.mixer.forget(id);
    this.lastMove = this.drink = null; this.onDecks = false; this.booth.stop(); this.jam.leave(); this.premiere.leave(); this.stage.leave(); this.party.leave(); this.set({ club: null, games: null, beats: null, premiere: null, premieres: null, booth: FRESH, props: { off: [], tv: {} }, street: this.state.street && { ...this.state.street, people: {}, glasses: {} } });
    if (!staying) { this.set({ room: null, desk: null, chat: [], knocks: [] }); this.tellApp(); }
  }
  /** Somebody else picked up an instrument, or put it down. */
  hearBand(p) { if (p.id !== this.state.me?.id) this.mixer.setBand(p.id, this.state.blocked.some(b => b.id === p.id) ? null : p.band); }
  stopAll() {
    if (this.state.band) this.can.band.call(this, { kind: null });
    if (this.state.record.on) this.can.record.call(this, { on: false });
    this.can.stopMusic.call(this); this.can.stopScreen.call(this);
    if (this.state.mic.on) this.can.mic.call(this, { on: false });
  }

  // Lines to other people ----------------------------------------------------------------------------------------
  /** In a studio everyone hears everyone. In the big places only those near enough to talk to. */
  chooseLines() {
    const { room, me } = this.state;
    if (!room || !me || !this.state.online) return;
    const others = room.people.filter(p => p.id !== me.id && !this.state.blocked.some(b => b.id === p.id)), here = this.lastMove ?? this.mine ?? { x: 0, z: 0 };
    let near = others;
    if (room.studio.kind !== 'studio') {
      const away = p => Math.hypot(p.x - here.x, p.z - here.z) - (this.mesh.lines.has(p.id) ? FAR - NEAR : 0);
      near = others.filter(p => away(p) < NEAR || p.media.daw || p.media.screen || (this.state.music.kind && Math.hypot(p.x - here.x, p.z - here.z) < 30)).sort((a, b) => away(a) - away(b)).slice(0, MOST_LINES); const star = this.state.club?.mic.on?.id; // Whoever is at the mic is heard in the whole club.
      if (star === me.id) near = others.sort((a, b) => away(a) - away(b)).slice(0, AUDIENCE); else { const one = others.find(p => p.id === star); if (one && !near.includes(one)) near.push(one); }
    }
    const wanted = new Set(near.map(p => p.id));
    for (const id of this.mesh.ids) if (!wanted.has(id) && !(room.studio.kind !== 'studio' && performance.now() - this.mesh.lines.get(id).opened < 5000 && this.person(id))) this.mesh.close(id);
    this.mesh.want(wanted);
    // One side opens the line, and tries again if it never came to anything; if it doesn't, the other will be asked by its first message.
    for (const id of wanted) { const line = this.mesh.lines.get(id); if (line && (line.pc.connectionState === 'failed' || (!line.worked && me.id < id)) && performance.now() - line.opened > (this.mesh.around(id) ? 60000 : 15000)) this.mesh.close(id); if (!this.mesh.lines.has(id)) { if (me.id < id) this.mesh.open(id, me.id); else if (room.studio.kind !== 'studio') this.say({ t: 'signal', to: id, data: { please: 1 } }); } }
  }
  linesChanged() {
    const { detours } = this.mesh; if (detours.join() !== this.state.around.join()) this.set({ around: detours });
    const from = this.state.room?.people.find(p => p.id !== this.state.me?.id && p.media.screen && this.mesh.lines.get(p.id)?.video && !this.mesh.lines.get(p.id).video.muted)?.id ?? null;
    if (from !== this.state.screen.from) this.set({ screen: { ...this.state.screen, from } });
    this.emit('lines', Object.fromEntries([...this.mesh.lines].map(([id, l]) => [id, this.mesh.around(id) ? 'around' : l.pc.connectionState])));
  }
  /** Sound for those who can't be reached directly: 1 is the voice, 2 is music. */
  around(kind, ids, bytes) {
    const s = this.socket; if (s?.readyState !== 1 || s.bufferedAmount > (kind === 1 ? 100000 : 250000)) return 0;
    const to = ids.slice(0, 24), out = new Uint8Array(2 + to.length * 12 + bytes.byteLength); out[0] = kind; out[1] = to.length;
    to.join('').split('').forEach((c, i) => { out[2 + i] = c.charCodeAt(0); }); out.set(bytes, 2 + to.length * 12); s.send(out); return to.length;
  }
  cameAround(buffer) {
    const b = new Uint8Array(buffer), id = String.fromCharCode(...b.subarray(1, 13)), who = this.person(id); if (!who || this.state.blocked.some(o => o.id === id)) return;
    if (b[0] === 2) { if (who.media.daw) this.mixer.packet(id, buffer.slice(13)); } else if (b[0] === 1 && !this.mesh.direct(id)) this.mixer.speech(id, buffer.slice(13));
  }
  /** The microphone is only packed up for those who can't be reached directly, and only while there are any. */
  speakAround() {
    const on = this.state.mic.talking && !!this.micSource && this.mesh.detours.length > 0; if (on === !!this.speaking) return; this.speaking = on;
    if (on && !this.micTap) { this.micTap = new AudioWorkletNode(this.mixer.context, 'soul-capture', { numberOfOutputs: 0, channelCount: 2, channelCountMode: 'explicit', processorOptions: { channels: 2 } }); this.micTap.port.onmessage = ({ data }) => this.speaking && this.voiceSender.piece(data.sound); this.micSource.connect(this.micTap); }
    this.micTap?.port.postMessage({ on });
  }
  screenTrack() { return this.state.screen.mine ? this.screenStream?.getVideoTracks()[0] : this.mesh.lines.get(this.state.screen.from)?.video ?? null; }
  tellMedia() { this.say({ t: 'media', mic: this.state.mic.on, daw: !!this.state.music.kind, screen: this.state.screen.mine, dawName: this.state.music.name }); }
  tick() {
    const levels = this.mixer.levels();
    if (this.state.me) levels[this.state.me.id] = { voice: this.ownVoice(), music: Math.max(this.state.music.kind ? this.sender.level : 0, (levels[this.state.me.id]?.band ?? 0) * 0.5), band: levels[this.state.me.id]?.band ?? 0 };
    if (this.state.band?.recording) { const seconds = Math.floor(this.bandRecorder.seconds); if (seconds !== this.state.band.seconds) this.setBand({ seconds }); }
    this.booth.tick(); if (this.booth.parts) { const loud = Math.max(...this.booth.look().map(l => l[2])); if (loud > 0.001) levels.booth = { voice: 0, music: loud, band: 0 }; }
    if (this.state.jam?.playing) { const parts = this.jam.main.levels(), loud = Math.max(0, ...Object.values(parts)); if (loud > 0.001) levels.jam = { voice: 0, music: loud, band: 0, parts }; }
    this.premiere.tick(); if (this.premiere.level > 0.001) levels.premiere = { voice: 0, music: this.premiere.level, band: 0 };
    this.stage.tick(); if (this.stage.level > 0.001) levels.stage = { voice: 0, music: this.stage.level, band: 0 };
    this.emit('levels', levels); this.speakAround(); if (this.mesh.detours.length !== this.state.around.length) this.linesChanged();
    if (this.state.record.on) { const seconds = this.recorder.seconds, left = Math.max(0, (this.recordAt ?? 0) - Date.now()); if (Math.floor(seconds) !== Math.floor(this.state.record.seconds) || Math.ceil(left / 1000) !== this.state.record.counting) this.set({ record: { ...this.state.record, seconds, counting: Math.ceil(left / 1000) } }); }
    this.lead();
  }
  setBand(more) { if (this.state.band) this.set({ band: { ...this.state.band, ...more } }); }
  /** Mouths move with every syllable, so they're looked at more often than the meters. */
  lips() {
    if (!this.state.room || !this.mixer.context) return; const me = this.state.me?.id, talking = this.micLevel && this.state.mic.talking, shapes = this.mixer.mouths(talking ? this.micLevel : null, me);
    if (!talking && this.wasTalking) shapes[me] = [0, 0, 0]; this.wasTalking = talking; if (Object.keys(shapes).length) this.emit('mouths', shapes);
    if (this.state.booth.decks.some(d => d.track)) this.emit('decks', this.booth.look());
  }
  ownVoice() { return this.micLevel && this.state.mic.talking ? loudest(this.micLevel) : 0; }

  // The app on this computer -------------------------------------------------------------------------------------
  wireBridge() {
    const b = this.bridge;
    b.on.open = () => { this.asking = null; this.set({ app: true }); this.tellApp(); this.sendFrom(this.state.music.kind === 'daw' ? this.state.music.source : 0); };
    // Root and what's open in it. It moves too often to go round with the rest of the state.
    b.on.programs = ({ t, ...m }) => { if (!m.levels && !m.error) this.state.programs = m; this.emit('programs', m); };
    b.on.midi = ({ t, ...m }) => this.emit('midi', m);
    b.on.closed = () => { b.on.programs({ open: false }); this.set({ app: false }); if (this.state.music.kind === 'daw') this.can.stopMusic.call(this); };
    b.on.sources = ({ sources, returning, n }) => {
      const music = { ...this.state.music, sources };
      this.set({ music, returning });
      this.mixer.start().then(() => this.mixer.setReturning(returning)).catch(() => {});
      // The plugin's own switch, or a plugin that's gone, wins over anything here.
      if (n === this.asks && music.kind === 'daw' && !sources.some(s => s.id === music.source && s.send)) { this.can.stopMusic.call(this); this.tell('The DAW stopped sending'); }
    };
    b.on.sound = (sound, song) => {
      if (this.state.music.kind !== 'daw' || song.source !== this.state.music.source) return;
      this.song = song; this.songSaid = performance.now();
      this.sender.piece(sound, song);
    };
    b.on.do = ({ name, args }) => this.do(name, args).catch(error => this.tell(error.message, 'bad'));
    b.on.talk = ({ on }) => this.state.settings.micMode === 'push' && this.state.mic.on && this.can.talk.call(this, { on });
    this.mixer.onReturn = sound => b.giveBack(sound);
  }
  /** Numbered, so that news from before this was asked isn't taken for the answer. */
  sendFrom(source) { this.asks = (this.asks ?? 0) + 1; this.bridge?.say({ t: 'send', source, n: this.asks }); }
  tellApp() {
    const { room, mic, music, record } = this.state, on = !!room;
    if (this.bridge?.open && on !== this.asking) { this.asking = on; this.bridge.say({ t: 'programs', on }); }
    this.bridge?.say({ t: 'now', room: room?.studio.name ?? '', people: room?.people.map(p => p.name) ?? [], online: this.state.online, mic: mic.on, talking: mic.talking, music: !!music.kind, record: record.on, signedIn: !!this.state.me });
  }
  /** While leading, everyone's told where the song is: at once when it changes, and now and then in between. */
  lead() {
    const { room, me, music } = this.state;
    if (!room || room.leader !== me?.id) return;
    if (music.kind !== 'daw' || !this.song || performance.now() - this.songSaid > 1000) return;
    const s = this.song, now = performance.now(), guess = this.told && this.told.seconds + (this.told.playing ? (now - this.told.at) / 1000 : 0);
    if (this.told && now - this.told.at < 3000 && this.told.playing === s.playing && Math.abs(this.told.bpm - s.bpm) < 0.01 && Math.abs(guess - s.seconds) < 0.12) return;
    this.told = { ...s, at: now };
    this.say({ t: 'transport', playing: s.playing, seconds: Math.max(0, s.seconds), beats: s.beats, bpm: s.bpm || 120, at: Date.now() + this.offset });
  }

  // Sound in and out ---------------------------------------------------------------------------------------------
  applySettings() { const s = this.state.settings; this.mixer.spatial = s.spatial; this.mixer.setVolumes({ voice: s.voiceVolume, music: s.musicVolume }); this.mixer.setDelay(s.musicDelay); this.sender.setQuality(s.musicQuality); this.recorder.ownDelay = s.ownDelay; this.mixer.listener(this.mixer.me); if (this.mixer.context?.setSinkId && s.speaker !== undefined) this.mixer.context.setSinkId(s.speaker || '').catch(() => {}); this.bridge?.say({ t: 'key', key: s.micMode === 'push' ? s.globalKey ?? '' : '' }); }
  async listDevices() { const all = await navigator.mediaDevices?.enumerateDevices().catch(() => []) ?? []; const list = kind => all.filter(d => d.kind === kind && d.deviceId !== 'communications').map(d => ({ id: d.deviceId === 'default' ? '' : d.deviceId, name: d.label || 'Default' })); this.set({ mic: { ...this.state.mic, devices: list('audioinput'), outputs: list('audiooutput') } }); }
  sendNotes() { clearTimeout(this.sendingNotes); this.sendingNotes = null; const e = this.outgoing ?? []; this.outgoing = []; for (let i = 0; i < e.length; i += 60) this.say({ t: 'notes', e: e.slice(i, i + 60) }); }
  /** A click for whoever's playing, and for nobody else. `count` starts it again, that many beats before the first bar. */
  ticking(count = 0) {
    clearInterval(this.clicking); this.setBand({ counting: 0 }); const c = this.mixer.context; if (!this.state.band?.click || !c) return; let next = c.currentTime + 0.12, n = 0; this.beatAt = next; const { bpm } = this.state.band, beat = 60 / bpm;
    const go = () => { if (!this.state.band) return clearInterval(this.clicking); while (next < c.currentTime + 0.2) { const o = c.createOscillator(), g = c.createGain(); o.frequency.value = n % 4 ? 1100 : 1650; g.gain.setValueAtTime(0.0001, next); g.gain.exponentialRampToValueAtTime(n % 4 ? 0.12 : 0.2, next + 0.002); g.gain.exponentialRampToValueAtTime(0.0001, next + 0.05); o.connect(g).connect(this.mixer.out); o.start(next); o.stop(next + 0.06); next += beat; ++n; } const left = count ? Math.max(0, count - Math.floor((c.currentTime - this.beatAt) / beat)) : 0; if (left <= count && left !== this.state.band.counting) this.setBand({ counting: Math.min(count, left) }); return undefined; }; go(); this.clicking = setInterval(go, 40);
  }
  startMusic(kind, name, more = {}) { this.sender.stop(); this.song = null; this.told = null; this.set({ music: { ...this.state.music, kind, name, ...more } }); this.tellMedia(); this.tellApp(); this.chooseLines(); }
  /** Takes that haven't arrived yet are sent again whenever there's a connection. */
  async sendKept() {
    if (this.sendingKept || !this.api?.token) return;
    this.sendingKept = true;
    try {
      for (const t of await kept().catch(() => [])) {
        if (t.user !== this.state.me?.id) continue;
        this.setTake(t, { state: 'sending', part: 0 });
        try { await this.api.upload(`/studios/${t.studio}/files?name=${encodeURIComponent(t.name)}&meta=${encodeURIComponent(JSON.stringify(t.meta))}`, new Blob([t.file]), part => this.setTake(t, { state: 'sending', part })); await let_go(t.id); this.setTake(t, { state: 'sent', part: 1 }); }
        catch (error) { this.setTake(t, { state: error.offline ? 'waiting' : 'refused', why: error.message }); if (!error.offline) this.tell(`${t.name}: ${error.message} It’s still kept on this computer.`, 'bad'); }
      }
    } finally { this.sendingKept = false; }
  }
  setTake(t, more) { const one = { id: t.id, name: t.name, studio: t.studio, seconds: t.meta.seconds, song: 'startSeconds' in t.meta, startSeconds: t.meta.startSeconds, ...more }; this.set({ takes: [...this.state.takes.filter(k => k.id !== t.id), one].slice(-20) }); }

  // What a screen can ask for ------------------------------------------------------------------------------------
  can = {
    async server({ url }) {
      const base = /^https?:\/\//.test(url) ? url : (/^(localhost|127\.|192\.168\.|10\.)/.test(url) ? 'http://' : 'https://') + url, api = new Api(new URL(base).origin), before = this.api?.base;
      const hello = await api.get('/hello'); if (!hello.soul) throw new Error('That isn’t a Soul server.');
      if (api.base === before && this.state.stage === 'in') return api.base;
      this.save(); if (this.state.stage === 'in') { this.leaveRoom(); const s = this.socket; this.socket = null; s?.close(); clearTimeout(this.again); }
      api.token = this.tokens[api.base] ?? null; this.api = api; this.server = '';
      this.set({ stage: 'start', me: null, online: false, friends: [], studios: [], settings: { ...this.state.settings, server: api.base, ...(before && before !== api.base && !before.endsWith('trycloudflare.com') && { before }) } });
      if (api.token) await this.begin().catch(error => { if (error.status !== 401) { this.set({ stage: 'sign-in' }); throw error; } api.token = null; }); if (!api.token) this.set({ stage: 'sign-in' });
      this.save(); return api.base;
    },
    /** Uses an invite: a code for this server, or a whole link, which may be for another one. */
    async useInvite({ invite, name }) {
      const it = readInvite(invite); if (!it) throw new Error('That isn’t an invite. It ends in 20 letters and numbers.');
      if (it.server && it.server !== this.api?.base && ![this.hosted?.url, this.hosted?.local].includes(it.server)) {
        if (!this.bridge) { location.href = writeInvite(it.server, it.code, it.pin); return null; }
        await this.can.server.call(this, { url: it.server }).catch(error => { throw error.offline ? new Error('Soul can’t reach the studio that link is for. It only works while whoever sent it has Soul open; if they closed it, ask for a new link.') : error; });
      }
      if (this.state.stage === 'in') return this.can.accept.call(this, { code: it.code });
      if (name) return this.can.guest.call(this, { code: it.code, name });
      // Whoever signed in with Google or Discord is known everywhere, so there's nothing to fill in.
      if (this.state.site.in) try { return await this.can.siteEnter.call(this, { join: it.code, make: true }); } catch (error) { this.tell(error.message, 'bad'); }
      if (it.code.includes('.')) await this.can.look.call(this, { code: it.code });       // a wrong PIN is said here, not after they've typed a name
      return { signIn: it.code };
    },
    /** Makes an invite and gives back its link. `far` is for people anywhere, `near` for people on the same network. */
    async invite({ role, hours, uses, reach, pin }) {
      let { base } = this.api;
      if (base === this.hosted?.local) base = reach === 'near' ? this.hosted.url : (await this.can.far.call(this, { on: true })).url;
      const made = await this.can.desk.call(this, { method: 'POST', where: '/invites', body: { role, hours, uses, pin: !!pin } });
      return { link: writeInvite(base, made.code, !!made.pin), pin: made.pin ?? null };
    },
    /** Opens or closes the way in for people who are somewhere else. Only ever because of a click here. */
    async far({ on }) {
      let now = await this.askFar({ on: !!on }); const until = Date.now() + 100000;
      while (on && now.state === 'opening' && Date.now() < until) { await new Promise(done => setTimeout(done, 700)); now = await this.askFar({}); }
      this.set({ hosting: { ...this.state.hosting, open: now.state === 'on' ? now.url : null, looking: !!now.looking, sure: !!now.sure } });
      if (now.looking) this.watchFar(now.url);
      if (on && now.state !== 'on') throw new Error(now.error ?? 'Soul couldn’t reach the service that makes the link. Check this computer’s internet connection.');
      return now;
    },
    async signup(form) { const r = await this.api.post('/signup', form); this.api.token = r.token; this.save(); await this.begin(); return { home: r.home }; },
    /** Google or Discord. Without a server yet, the studio is made on this computer. */
    async siteIn({ way }) { return await this.site.signIn(way) ? this.can.siteEnter.call(this, {}) : null; },
    /** An invite for a friend who isn't in Soul now: a day, for whoever they send it to. */
    async siteInvite() { const { me, studios } = this.state, own = studios.find(s => s.owner === me.name); if (!own) throw new Error('You need a studio of your own first.'); const base = this.api.base === this.hosted?.local ? (await this.can.far.call(this, { on: true })).url : this.api.base, { code } = await this.api.post(`/studios/${own.id}/invites`, { role: 'artist', hours: 24, uses: 1 }); return { link: `${base}/#join=${code}` }; },
    siteBack() { return this.site.back(); }, siteOut() { return this.site.signOut(); }, siteDo({ do: what, ...more }) { return this.site.do(what, more); },
    async siteEnter({ join, make, role, name }) {
      if (this.bridge && !this.server && !this.state.settings.server) { const on = await this.can.host.call(this); await this.can.server.call(this, { url: on.local }); if (this.state.stage === 'in') return {}; }
      if (name && name !== this.state.site.me?.name) await this.site.ask('settings', { with: { name } });
      const r = await this.site.show({ join, make, role }); if (r.unknown) return r;
      this.api.token = r.token; this.save(); await this.begin(); if (join) { await this.can.accept.call(this, { code: join }); return {}; } return { home: r.home };
    },
    /** From now on Google or Discord opens the account that's signed in here too. */
    async siteAdd({ way }) { if (way && !this.state.site.in && !await this.site.signIn(way)) return false; await this.site.show({ add: true }); await this.refresh(); return true; },
    async login(form) { const r = await this.api.post('/login', form); this.api.token = r.token; this.save(); await this.begin(); },
    look({ code }) { return this.api.post('/invites/look', { code }); },
    async guest({ code, name }) { const r = await this.api.post('/guest', { code, name, role: 'Artist' }); this.api.token = r.token; this.save(); await this.begin(); return this.can.accept.call(this, { code }); },
    async accept({ code }) { const s = await this.api.post('/invites/accept', { code }); await this.refresh(); this.can.enter.call(this, { studio: s.id }); return s; },
    async logout() { const s = this.socket; this.socket = null; s?.close(); await this.api.post('/logout').catch(() => {}); this.signedOut(); },
    async profile(more) { const you = await this.api.call('PATCH', '/me', more); this.set({ me: { ...this.state.me, ...you } }); },
    async deleteAccount({ password }) { await this.api.call('DELETE', '/me', { password }); this.signedOut('Your account is gone.'); },
    settings(more) { this.set({ settings: { ...this.state.settings, ...more } }); this.applySettings(); this.save(); if ('micMode' in more && this.state.mic.on) this.can.talk.call(this, { on: more.micMode === 'open' }); if ('micDevice' in more && this.state.mic.on) return this.can.mic.call(this, { on: true }); return undefined; },
    wake() { return this.mixer.wake().then(on => { this.applySettings(); return on; }); },

    enter({ studio }) { this.wants = studio; this.mixer.wake().catch(() => {}); if (this.state.online) this.say({ t: 'enter', studio }); },
    leave() { this.say({ t: 'leave' }); this.leaveRoom(); this.refresh().catch(() => {}); },
    /** The music of a game waits for a click in it, and can be switched off by whoever doesn't want it. */
    play(m) { if (m.do === 'music') { this.party.turn(!!m.on); return; } if (m.do === 'hear') { this.party.hear(); return; } if (['sit', 'watch', 'act'].includes(m.do)) this.party.allow(); else if (m.do === 'stand') this.party.leave(); this.say({ ...m, t: 'play' }); },
    /** Lamps, the television, something to drink. */
    prop(m) { if (m.do === 'hold') this.drink = m.what; this.say({ ...m, t: 'prop' }); },
    move(at) { this.lastMove = at; this.mixer.listener(at); this.say({ t: 'move', ...at }); },
    chat({ text, to }) { this.say({ t: 'chat', text, to }); },
    status({ status }) { this.set({ status }); this.say({ t: 'status', status }); const quiet = status === 'Do not disturb'; this.mixer.setQuiet(quiet); if (quiet) this.can.talk.call(this, { on: false }); },
    knock({ studio }) { this.say({ t: 'knock', studio }); this.tell('You knocked'); },
    answer({ id, open }) { this.say({ t: 'answer', id, open }); },
    kick({ id, ban }) { this.say({ t: 'kick', id, ban }); },
    hear({ id, ...more }) { this.mixer.setPerson(id, more); },
    ask({ what }) { this.say({ t: 'ask', what }); },
    gym(m) { this.say({ ...m, t: 'gym' }); }, game(m) { this.say({ ...m, t: 'game' }); },
    sports({ method = 'GET', where = '', body }) { return this.api.call(method, `/sports${where}`, body); },
    leadSong({ on }) { this.told = null; this.say(on ? { t: 'transport', lead: true, playing: !!this.song?.playing, seconds: Math.max(0, this.song?.seconds ?? 0), beats: this.song?.beats ?? 0, bpm: this.song?.bpm || 120, at: Date.now() + this.offset } : { t: 'transport', lead: false }); },

    async mic({ on }) {
      this.micStream?.getTracks().forEach(t => t.stop()); this.micSource?.disconnect(); this.micStream = this.micLevel = this.micSource = this.micTap = null; this.speaking = false;
      if (on) {
        await this.mixer.wake();
        const { micDevice, cleanMic } = this.state.settings;
        this.micStream = await navigator.mediaDevices.getUserMedia({ audio: { ...(micDevice ? { deviceId: { exact: micDevice } } : {}), echoCancellation: true, noiseSuppression: cleanMic, autoGainControl: cleanMic } }).catch(error => { this.set({ mic: { ...this.state.mic, on: false, talking: false } }); this.mesh.setMic(null); this.tellMedia(); throw new Error(error.name === 'NotAllowedError' ? `Soul isn’t allowed to use the microphone. Allow it in ${this.state.app ? onMac ? 'System Settings, Privacy & Security, Microphone' : 'Windows’ privacy settings' : 'your browser’s or your computer’s privacy settings'}.` : 'No microphone was found.'); });
        const track = this.micStream.getAudioTracks()[0];
        track.onended = () => { if (this.micStream?.getAudioTracks()[0] === track) { this.can.mic.call(this, { on: false }); this.tell('The microphone was unplugged', 'bad'); } };
        this.micSource = this.mixer.context.createMediaStreamSource(this.micStream); this.micLevel = this.mixer.context.createAnalyser(); this.micLevel.fftSize = 8192; this.micSource.connect(this.micLevel);
        this.mesh.setMic(track);
        this.listDevices();
      } else this.mesh.setMic(null);
      this.set({ mic: { ...this.state.mic, on: !!on, talking: false, whisper: null } });
      this.can.talk.call(this, { on: !!on && this.state.settings.micMode === 'open' });
      this.tellMedia(); this.tellApp();
    },
    /** Lets the microphone through, to everyone or to one person. */
    talk({ on, whisper = null }) { const talking = !!on && this.state.mic.on && this.state.status !== 'Do not disturb'; if (talking === this.state.mic.talking && whisper === this.state.mic.whisper) return; this.mesh.setTalking(talking, whisper); this.set({ mic: { ...this.state.mic, talking, whisper: talking ? whisper : null } }); this.speakAround(); this.tellApp(); },

    /** Sends one plugin's sound. It only ever starts from here or from the plugin's own switch. */
    sendDaw({ source }) {
      const one = this.state.music.sources.find(s => s.id === source);
      if (!one) throw new Error('That plugin is gone.');
      if (one.mode === 'receive') throw new Error('That one brings sound into the DAW. Use another for sending.');
      if (!this.state.room) throw new Error('Go into a studio first.');
      this.can.stopMusic.call(this, { quiet: true });
      this.startMusic('daw', one.name || one.host || 'DAW', { source }); this.sendFrom(source);
    },
    /** Plays a file to everyone, in step. */
    async playFile({ id, name, blob }) {
      if (!this.state.room) throw new Error('Go into a studio first.');
      await this.mixer.wake();
      const data = await (blob ?? await this.api.file(`/studios/${this.state.room.studio.id}/files/${id}`)).arrayBuffer(), sound = await this.mixer.context.decodeAudioData(data).catch(() => { throw new Error('That file can’t be played.'); });
      this.can.stopMusic.call(this, { quiet: true });
      const c = this.mixer.context, from = c.createBufferSource(), tap = new AudioWorkletNode(c, 'soul-capture', { numberOfOutputs: 0, channelCount: 2, channelCountMode: 'explicit', channelInterpretation: 'speakers', processorOptions: { channels: 2, on: true } });
      from.buffer = sound; from.connect(tap); from.connect(this.mixer.music);
      const started = c.currentTime + 0.05;
      tap.port.onmessage = ({ data: piece }) => this.sender.piece(piece.sound, { seconds: Math.max(0, piece.start / RATE - started), beats: 0, bpm: 0, playing: true });
      from.start(started); from.onended = () => this.file?.from === from && this.can.stopMusic.call(this);
      this.startMusic('file', name); this.file = { from, tap };
    },
    /** A browser tab's or the computer's sound, picked in the browser's own window. */
    async shareTab() {
      if (!this.state.room) throw new Error('Go into a studio first.');
      const stream = await navigator.mediaDevices.getDisplayMedia({ video: true, audio: { echoCancellation: false, noiseSuppression: false, autoGainControl: false, suppressLocalAudioPlayback: false }, systemAudio: 'include' }), track = stream.getAudioTracks()[0];
      stream.getVideoTracks().forEach(t => t.stop());
      if (!track) throw new Error('That has no sound. Pick a tab and tick “share audio”.');
      await this.mixer.wake(); this.can.stopMusic.call(this, { quiet: true });
      const c = this.mixer.context, from = c.createMediaStreamSource(new MediaStream([track])), tap = new AudioWorkletNode(c, 'soul-capture', { numberOfOutputs: 0, channelCount: 2, channelCountMode: 'explicit', processorOptions: { channels: 2, on: true } });
      from.connect(tap); tap.port.onmessage = ({ data }) => this.sender.piece(data.sound, null); track.onended = () => this.can.stopMusic.call(this);
      this.startMusic('tab', 'Shared sound'); this.file = { from, tap, track };
    },
    stopMusic({ quiet } = {}) {
      const { file } = this;
      this.file = null;
      if (file) { file.tap.port.onmessage = null; file.from.disconnect(); if (file.from.stop) try { file.from.stop(); } catch { /* never started */ } file.track?.stop(); }
      this.sender.stop(); this.song = null;
      if (!this.state.music.kind) return;
      if (this.state.music.kind === 'daw') this.sendFrom(0);
      if (this.state.room?.leader === this.state.me?.id) this.say({ t: 'transport', lead: false });
      this.set({ music: { ...this.state.music, kind: null, name: '', source: null } });
      if (!quiet) { this.tellMedia(); this.tellApp(); }
    },
    async shareScreen() {
      if (!this.state.room) throw new Error('Go into a studio first.');
      const stream = await navigator.mediaDevices.getDisplayMedia({ video: { frameRate: { ideal: 24, max: 30 } }, audio: false }), track = stream.getVideoTracks()[0];
      this.can.stopScreen.call(this);
      track.contentHint = 'detail'; track.onended = () => this.can.stopScreen.call(this);
      this.screenStream = stream; this.mesh.setScreen(track); this.set({ screen: { ...this.state.screen, mine: true } }); this.tellMedia();
    },
    stopScreen() { this.screenStream?.getTracks().forEach(t => t.stop()); this.screenStream = null; this.mesh.setScreen(null); if (this.state.screen.mine) { this.set({ screen: { ...this.state.screen, mine: false } }); this.tellMedia(); } },

    /** Picks up an instrument, changes its sound, or puts it down with no kind. */
    async band({ kind, sound }) {
      const me = this.state.me?.id, was = this.state.band;
      if (!kind) { if (!was) return; clearInterval(this.clicking); await this.can.bandRecord.call(this, { on: false }); this.sendNotes(); this.mixer.setBand(me, null); this.set({ band: null }); this.say({ t: 'band', kind: null }); return; }
      if (!this.state.room || !Object.hasOwn(SOUNDS, kind)) throw new Error('That instrument isn’t here.');
      const { bpm } = this.state.room.transport ?? {}, one = { kind, sound: sound ?? SOUNDS[kind][0][0] };
      this.set({ band: { bpm: Math.round(bpm || was?.bpm || 90), click: false, recording: false, seconds: 0, counting: 0, ...(was?.kind === kind ? was : {}), ...one } }); this.say({ t: 'band', ...one });
      await this.mixer.wake(); if (this.state.band?.kind === kind) this.mixer.setBand(me, { kind, sound: this.state.band.sound }, true);
    },
    /** MIDI keyboards and pads: the app listens to them, or the browser once it has been asked. */
    async midi({ on, ask }) {
      if (this.bridge) { this.bridge.say({ t: 'midi', on: !!on }); return {}; }
      if (!navigator.requestMIDIAccess) return { names: [] }; if (!on) { if (this.midiPorts) for (const i of this.midiPorts.inputs.values()) i.onmidimessage = null; return {}; }
      const may = ask || this.midiPorts || await navigator.permissions?.query({ name: 'midi' }).then(p => p.state === 'granted', () => false); if (!may) return { names: [], ask: true };
      const ports = this.midiPorts ??= await navigator.requestMIDIAccess().catch(() => { throw new Error('This browser didn’t allow MIDI.'); });
      const listen = () => { const inputs = [...ports.inputs.values()]; for (const i of inputs) i.onmidimessage = m => this.emit('midi', { e: [[...m.data]] }); return inputs.map(i => i.name); }; ports.onstatechange = () => this.emit('midi', { names: listen() }); return { names: listen() };
    },
    /** Notes you play: [note, how hard, string, later in ms]. Heard here at once, and by everyone else a moment later. */
    notes({ e }) {
      if (!this.state.band) return; const at = performance.now(); this.mixer.notes(this.state.me.id, e); this.emit('played', { id: this.state.me.id, e });
      const now = this.mixer.context?.currentTime ?? 0; (this.outgoing ??= []).push(...e.map(([note, vel, string, late = 0]) => [Math.round(at + late), note, vel, ...(string === undefined || string === null ? [] : [string])])); if (this.state.band.recording) for (const [note, vel, , late = 0] of e) this.played.push([now + late / 1000, note, vel]);
      this.sendingNotes ??= setTimeout(() => this.sendNotes(), 25);
    },
    /** Everything a hand does at the DJ booth. Only whoever's on the decks can; the server sees to that. */
    async dj({ do: what, deck: n = 0, ...m }) {
      const b = this.booth, d = b.state.decks[n], here = () => b.placed(n); if (what === 'take' || what === 'ask') { this.onDecks = true; await this.mixer.wake(); b.build(); b.turn(); this.say({ t: 'booth', do: what }); return; }
      if (what === 'leave') { this.onDecks = false; for (const i of [0, 1]) b.letGo(i); b.settle(); this.say({ t: 'booth', do: 'leave' }); return; } if (what === 'give') { this.say({ t: 'booth', do: 'give', to: m.to }); return; }
      if (!b.mine) return; if (what === 'load') { this.say({ t: 'booth', do: 'load', deck: n, track: m.track }); return; } if (what === 'eject') { this.say({ t: 'booth', do: 'eject', deck: n }); return; }
      if (what === 'mix') { b.mix(m); return; } if (!d.track) return;
      if (what === 'play') { if (this.previewing === n) { this.previewing = null; return; } const on = m.on ?? !d.playing, end = d.track.seconds && here() >= d.track.seconds - 0.05; b.move(n, { playing: on, ...(on && end ? { pos: 0, jump: true } : {}) }); }
      else if (what === 'cue') { if (!m.on) { if (this.previewing === n) { this.previewing = null; b.move(n, { playing: false, pos: d.cue, jump: true }); } } else if (d.playing) b.move(n, { playing: false, pos: d.cue, jump: true }); else if (Math.abs(here() - d.cue) < 0.03) { this.previewing = n; b.move(n, { playing: true }); } else b.move(n, { cue: here() }); }
      else if (what === 'seek') b.move(n, { pos: m.pos, jump: true }); else if (what === 'rate') b.move(n, { rate: Math.max(0.8, Math.min(1.2, m.rate)) });
      else if (what === 'match') { if (!b.match(n)) this.tell('These two are too far apart to match'); } else if (what === 'scratch') b.scratch(n, m.on); else if (what === 'hold') return void b.hold(n); else if (what === 'drag') b.drag(n, m.pos); else if (what === 'let') b.letGo(n, true);
    },
    pin(m) { this.say({ t: 'pin', ...m }); },
    /** What an older server doesn't know about isn't there: then nothing of it shows. */
    async street(m) { if (m.do === 'look') { const me = await this.api.get('/street').catch(() => null); if (me) this.set({ street: { people: {}, said: null, ...this.state.street, me } }); } else if (m.do === 'answer') { const me = await this.api.post('/street', { answer: m.answer }); this.set({ street: { people: {}, said: null, ...this.state.street, me } }); } else this.say({ ...m, t: 'street' }); },
    /** Everything at a desk in the Beat Room. */
    jam(m) { return this.jam.do(m); }, premiere(m) { return this.premiere.do(m); }, club(m) { return this.stage.do(m); }, async rewards() { if (!this.rewarding) try { this.rewarding = true; this.set({ rewards: this.state.me.guest ? { counts: {}, have: [] } : await this.api.get('/music/rewards') }); } finally { this.rewarding = false; } },
    /** The beats that were kept and the ones on the shelf: { save, take, back, drop } does something with one first. */
    async beats({ save, take, back, drop, hear, close } = {}) {
      if (close) { this.jam.hear(null); this.set({ beats: null }); return; } if (hear !== undefined) { const b = [...this.state.beats?.mine ?? [], ...this.state.beats?.shelf ?? []].find(o => o.id === hear); await this.jam.hear(b?.body, b && this.state.hearing !== b.id ? b.id : null); return; }
      if (save) await this.api.post('/music/beats', { room: this.state.room.studio.id, ...save }); if (take) await this.api.post(`/music/beats/${take}/take`); if (back) await this.api.post(`/music/beats/${back}/back`); if (drop) await this.api.call('DELETE', `/music/beats/${drop}`, {});
      this.set({ beats: await this.api.get('/music/beats') });
    },
    /** What's on the desks as files in your own studio: the sound, and MIDI with a track for every part. */
    async beatFiles({ name }) {
      const beat = cleanBeat(this.state.jam), { me } = this.state, studio = this.state.studios.find(s => s.role === 'owner')?.id; if (!beat) throw new Error('There’s nothing in it yet.'); if (!studio) throw new Error('Make an account and your own studio keeps the files.');
      const title = (name || this.state.jam.name || 'Untitled beat').replace(/[\\/:*?"<>|]/g, ' ').trim(), { wav, midi, seconds } = await this.jam.file(beat, title, me.name);
      for (const [ext, file] of [['wav', wav], ['mid', midi]]) { const one = { id: crypto.randomUUID(), user: me.id, studio, name: `${title}.${ext}`, meta: { bpm: beat.bpm, seconds, who: me.name }, file }; this.setTake(one, { state: 'waiting' }); await keep(one).catch(() => this.tell('This computer couldn’t keep a copy of that.', 'bad')); }
      this.tell('In your own studio’s files, as sound and as MIDI'); this.sendKept();
    },
    async crate({ copy, drop, close } = {}) { if (close) { this.set({ crate: null }); return; } if (copy) await this.api.post('/music/copy', copy); if (drop) await this.api.call('DELETE', `/music/tracks/${drop}`, {}); this.set({ crate: await this.api.get('/music/crate') }); },
    bandSet({ bpm, click }) { this.setBand({ ...(bpm && { bpm: Math.max(40, Math.min(220, Math.round(bpm))) }), ...(click !== undefined && { click }) }); if (bpm || click !== undefined) this.ticking(); },
    /** Records what you play, without the room and without the click, as sound and as MIDI. */
    async bandRecord({ on }) {
      const { band, me } = this.state; if (!band || on === band.recording) return;
      if (on) {
        const studio = this.mayUpload ? this.state.room.studio.id : this.state.studios.find(s => s.role === 'owner')?.id; if (!studio) throw new Error('Make an account and your own studio keeps what you record.');
        await this.mixer.wake(); const own = this.mixer.people.get(me.id)?.band; if (!own) throw new Error('There’s no sound yet. Click anywhere once and try again.');
        const c = this.mixer.context, tap = new AudioWorkletNode(c, 'soul-capture', { numberOfOutputs: 0, channelCount: 2, channelCountMode: 'explicit', processorOptions: { channels: 2, on: true } }), beat = 60 / band.bpm; own.node.connect(tap);
        this.setBand({ recording: true, seconds: 0 }); this.played = []; let from = 0; if (band.click) { this.ticking(4); from = Math.round((this.beatAt + 4 * beat) * RATE); }
        const guide = () => { const people = this.state.room?.people.filter(p => p.media.daw) ?? [], one = people.find(p => p.id === this.state.room.leader) ?? people[0]; return one && this.mixer.people.get(one.id)?.player?.clock; };
        this.bandTake = { studio, from, bpm: band.bpm, click: band.click, kind: band.kind };
        await this.bandRecorder.start({ guide, from, other: { tap, channels: 2, track: null, close: () => { tap.port.onmessage = null; try { own.node.disconnect(tap); } catch { /* it's been put down */ } } } }); return;
      }
      const take = this.bandTake, first = this.bandRecorder.now?.first, notes = this.played; this.setBand({ recording: false, counting: 0 }); const who = me.name.replace(/ #\w+$/, ''), mine = this.state.takes.length + (this.state.desk?.files.filter(f => f.byId === me.id).length ?? 0) + 1, title = `${who} ${take.kind} ${mine}`;
      const made = await this.bandRecorder.stop({ name: title, by: who }); if (!made || !notes.some(([, n, v]) => n < 128 && v)) { this.tell('Nothing was played, so nothing was kept.'); return; }
      const bpm = made.meta.bpm ?? take.bpm, midi = midiFile(notes.map(([t, ...e]) => [t - first / RATE, ...e]).filter(([t, , v]) => t > -0.12 || !v), { bpm, name: title, drums: take.kind === 'drums' });
      const sound = { id: crypto.randomUUID(), user: me.id, studio: take.studio, name: `${title}.wav`, meta: { bpm, ...made.meta, take: Math.random().toString(36).slice(2, 10) }, file: made.file }, score = { ...sound, id: crypto.randomUUID(), name: `${title}.mid`, meta: { bpm, seconds: made.seconds, who }, file: midi };
      for (const one of [sound, score]) { this.setTake(one, { state: 'waiting' }); await keep(one).catch(() => this.tell('This computer couldn’t keep a copy of that.', 'bad')); }
      this.root.own(sound, take.kind === 'drums' ? 'drums' : 'instrument');
      this.tell(take.studio === this.state.room?.studio.id ? 'Saved in Files, as sound and as MIDI' : 'Saved in your own studio’s files, as sound and as MIDI'); this.sendKept();
    },

    arm({ on }) { this.set({ record: { ...this.state.record, armed: on } }); },
    /** Starts everyone's recorder at the same moment. */
    recordAll({ on }) { this.say({ t: 'record', on }); },
    async record({ on, shared = false, take, wait = 0, by }) {
      if (on) {
        if (this.state.record.on || !this.state.room) return;
        if (!this.mayUpload) throw new Error('Only artists and editors can record here.');
        await this.mixer.wake();
        const { id } = this.state.room.studio;
        this.recordAt = Date.now() + wait;
        this.set({ record: { ...this.state.record, on: true, shared, seconds: 0, counting: Math.ceil(wait / 1000), by } });
        this.recording = { studio: id, take: take ?? Math.random().toString(36).slice(2, 10) };
        // Whose song this goes with: whoever leads, or whoever is playing.
        const guide = () => { const people = this.state.room?.people.filter(p => p.media.daw) ?? [], one = people.find(p => p.id === this.state.room.leader) ?? people[0]; return one && this.mixer.people.get(one.id)?.player?.clock; };
        if (wait) await new Promise(done => setTimeout(done, wait));
        if (!this.state.record.on) return;
        try { await this.recorder.start({ device: this.state.settings.micDevice, guide }); } catch { this.set({ record: { ...this.state.record, on: false } }); this.tellApp(); throw new Error('The microphone couldn’t be opened for recording.'); }
        if (!this.state.record.on) return;
        if (this.state.status === 'Available') this.can.status.call(this, { status: 'Recording' });
        this.tellApp();
        return;
      }
      if (!this.state.record.on) return;
      this.set({ record: { ...this.state.record, on: false, counting: 0 } });
      const { recording, state } = this, who = state.me, n = state.takes.length + (state.desk?.files.filter(f => f.kind === 'take' && f.byId === who.id).length ?? 0) + 1, title = `${who.name.replace(/ #\w+$/, '')} take ${n}`;
      const made = await this.recorder.stop({ name: title, by: who.name });
      if (this.state.status === 'Recording') this.can.status.call(this, { status: 'Available' });
      this.tellApp();
      if (!made) return;
      if (made.uneven) this.tell('The music skipped while you recorded, so check this take’s timing.', 'bad');
      const one = { id: crypto.randomUUID(), user: who.id, studio: recording.studio, name: title + '.wav', meta: { ...made.meta, take: recording.take }, file: made.file };
      this.setTake(one, { state: 'waiting' });
      await keep(one).catch(() => this.tell('This computer couldn’t keep a copy of the take.', 'bad'));
      this.root.own(one, 'vocals');
      this.sendKept();
    },
    async measure() { await this.mixer.wake(); const d = await this.recorder.measure(this.state.settings.micDevice); if (d === null) throw new Error('Soul didn’t hear itself. Hold the microphone against your headphones and turn them up a little.'); this.can.settings.call(this, { ownDelay: d }); return d; },
    async stats() { const out = {}; for (const id of new Set([...this.mesh.ids, ...this.mesh.detours])) out[id] = { ...await this.mesh.stats(id), ...(this.mixer.people.get(id)?.player ? { held: this.mixer.people.get(id).player.held, gaps: this.mixer.people.get(id).player.gaps } : {}) }; return out; },
    async resend({ id, drop }) { if (drop) { await let_go(id); this.set({ takes: this.state.takes.filter(t => t.id !== id) }); return; } this.sendKept(); },

    // Studios and what's on their desks.
    async makeStudio(form) { const s = await this.api.post('/studios', form); await this.refresh(); return s; },
    async changeStudio({ id, ...more }) { await this.api.call('PATCH', `/studios/${id}`, more); this.refresh(); },
    async closeStudio({ id }) { await this.api.call('DELETE', `/studios/${id}`, {}); if (this.state.room?.studio.id === id) this.leaveRoom(); await this.refresh(); },
    /** Anything else a page asks the server for, inside the studio that's open. */
    async desk({ method, where, body }) { return this.api.call(method, `/studios/${this.state.room.studio.id}${where}`, body); },
    async upload({ blob, name, busy }) { const { id } = this.state.room.studio; try { return await this.api.upload(`/studios/${id}/files?name=${encodeURIComponent(name)}`, blob, part => this.set({ busy: { ...this.state.busy, [busy ?? name]: part } })); } finally { const { [busy ?? name]: _, ...rest } = this.state.busy; this.set({ busy: rest }); } },
    /** Where a page can fetch a file from by itself. */
    access() { return { base: this.api.base, token: this.api.token }; },
    async friend({ name, id }) { await this.api.post('/friends', { name, id }); await this.loadFriends(); },
    async unfriend({ id }) { await this.api.call('DELETE', `/friends/${id}`, {}); await this.loadFriends(); },
    async block({ id, on }) { await this.api.call(on ? 'PUT' : 'DELETE', `/blocks/${id}`, {}); await this.refresh(); if (on) this.mesh.forget(id); await this.loadFriends(); },
    report({ id, reason }) { return this.api.post('/reports', { about: id, reason, studio: this.state.room?.studio.id }); },
    reports() { return this.api.get('/reports'); },
    closeReport({ id, ban }) { return this.api.post(`/reports/${id}`, { ban }); },
    /** Starts a server on this computer. */
    /** Something for Root to do. Only the person at this computer asks: nothing that comes from the server ever gets here. */
    program({ do: what, id, value }) { this.bridge?.say({ t: 'program', do: what, ...(id !== undefined && { id }), ...(value !== undefined && { value }) }); },
    async host() { if (!this.bridge) throw new Error('This needs the Soul app.'); const on = await this.bridge.ask('host'); this.nowHosting(on); const { key, ...rest } = on; return rest; },
    /** Saves a Root project as a new version. The app packs the folder; `again` sends the same one as a project of its own. */
    async shareProject({ project, name, message = '', again }) {
      if (!this.bridge) throw new Error('This needs the Soul app.');
      const { id } = this.state.room.studio, packed = again && this.packed ? this.packed : await this.bridge.ask('pickProject', { project }).catch(error => { if (error.message === 'cancelled') return null; throw error; });
      if (!packed) return null;
      this.packed = packed;
      const title = name ?? packed.name, progress = part => this.set({ busy: { ...this.state.busy, [title]: part } });
      try {
        progress(0);
        const zip = await fetch(`out/${packed.ticket}`).then(r => r.ok ? r.blob() : Promise.reject(new Error('The project couldn’t be read. Try again.')));
        const q = new URLSearchParams({ name: again ? `${title} (${this.state.me.name})`.slice(0, 80) : title, message, ...(project ? { project, parent: packed.parent ?? '' } : {}), ...(again ? { fork: '1' } : {}) });
        const r = await this.api.upload(`/studios/${id}/projects?${q}`, zip, progress);
        await this.bridge.ask('projectSaved', { ticket: packed.ticket, project: r.project, revision: r.revision, number: r.number });
        this.packed = null;
        return r;
      } finally { const { [title]: _, ...rest } = this.state.busy; this.set({ busy: rest }); }
    },
    /** Files from the desk, or the beat on the desks, onto tracks of their own in Root on this computer. */
    async sendToRoot({ files, beat, name }) { if (!this.bridge) throw new Error('This needs the Soul app.'); return beat ? this.root.beat(name) : this.root.files(files, name); },
    /** Puts a version in a folder of its own on this computer, and opens it in Root if that's here. */
    async openProject({ project, revision, number, name }) {
      if (!this.bridge) throw new Error('This needs the Soul app.');
      const progress = part => this.set({ busy: { ...this.state.busy, [name]: part } });
      try {
        const zip = await this.api.file(`/studios/${this.state.room.studio.id}/projects/${project}/${revision}`, progress);
        const res = await fetch(`in?${new URLSearchParams({ project, revision, number, name })}`, { method: 'POST', body: zip }), value = await res.json().catch(() => ({}));
        if (!res.ok) throw new Error(value.error ?? 'The project couldn’t be saved here.');
        return value;
      } finally { const { [name]: _, ...rest } = this.state.busy; this.set({ busy: rest }); }
    },
  };
}

/** The same thing from another window: the plugin's page talks to the app's page through the app. */
export class RemoteCore {
  constructor(bridge) {
    this.bridge = bridge; this.listeners = {}; this.state = null; this.waiting = new Map(); this.next = 1;
    bridge.on.relay = ({ m }) => {
      if (m.re) { const w = this.waiting.get(m.re); this.waiting.delete(m.re); return m.error ? w?.fail(new Error(m.error)) : w?.done(m.value); }
      if (m.all) { const first = !this.state; this.state = m.all; if (first) this.ready?.(); else this.emit('state', m.all); return undefined; }
      if (m.name === 'state') Object.assign(this.state ??= {}, m.value);
      return this.emit(m.name, m.value);
    };
    bridge.on.main = ({ here }) => { if (here) bridge.say({ t: 'relay', m: { all: 1 } }); else this.emit('gone'); };
  }
  start() { return new Promise(done => { this.ready = done; this.bridge.say({ t: 'relay', m: { all: 1 } }); }); }
  on(name, run) { (this.listeners[name] ??= new Set()).add(run); return () => this.listeners[name].delete(run); }
  emit(name, value) { for (const run of this.listeners[name] ?? []) run(value); }
  tell(text, kind = 'note') { this.emit('toast', { text, kind }); }
  get offset() { return this.state?.offset ?? 0; }
  person(id) { return this.state?.room?.people.find(p => p.id === id); }
  do(name, args = {}) { return new Promise((done, fail) => { const id = this.next++; this.waiting.set(id, { done, fail }); this.bridge.say({ t: 'relay', m: { do: name, args, id } }); if (name === 'move') { this.waiting.delete(id); done(); } }); }
  screenTrack() { return null; }
}
/** Lets the plugin's page use this window's session. */
export function serveRemotes(core, bridge) {
  const say = m => bridge.say({ t: 'relay', m });
  bridge.on.relay = ({ m }) => {
    if (m.all) return say({ all: core.state });
    if (m.do) return core.do(m.do, m.args).then(value => say({ re: m.id, value }), error => say({ re: m.id, error: error.message }));
    return undefined;
  };
  for (const name of ['state', 'moves', 'levels', 'toast', 'said', 'spoke', 'knock', 'asked', 'entered', 'lines', 'frame', 'sports', 'programs', 'played', 'midi', 'mouths', 'decks', 'wantsDecks', 'pin', 'gym', 'game', 'stage', 'atDoor', 'letIn']) core.on(name, value => bridge.views && say({ name, value }));
  bridge.on.views = ({ count }) => { bridge.views = count; };
}
