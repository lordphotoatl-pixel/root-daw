// Signing in with Google or Discord, and the people you know through it, wherever their studios are. The website keeps the list and the Soul app keeps the login;
// this page only asks the app, and a Soul server gets nothing but a pass that's good there, once.
import { readInvite } from './api.js';

const SAYS = { offline: 'shenaiganz.com didn’t answer. Try again in a moment.', slow: 'That was a lot at once. Wait a minute and try again.', taken: 'Somebody already has that name.', name: 'Names have 2 to 24 letters and numbers.', token: 'You’re signed out of Google or Discord. Sign in again.', member: 'Soul is for members who signed the agreement on shenaiganz.com.' };
export const NAMES = { google: 'Google', discord: 'Discord' };
const NONE = { open: false, in: false, way: '', waiting: null, me: null, friends: [], asks: [], sent: [], blocked: [], knocks: [], let: [], asked: [], shared: false };
/** The address a server knows itself by. */
const known = base => base.replace(/^http:\/\/localhost(?=[:/]|$)/, 'http://127.0.0.1');

export class SiteLine {
  constructor(core) { this.core = core; core.state.site = { ...NONE }; this.pace = 20000; this.seen = null; }
  get now() { return this.core.state.site; }
  set(part) { this.core.set({ site: { ...this.now, ...part } }); }
  async ask(what, more = {}) {
    try { return await this.core.bridge.ask('site', { do: what, ...more }); } catch (error) {
      if (error.message === 'token' && this.now.in) this.left();
      const words = SAYS[error.message]; throw words ? Object.assign(new Error(words), { why: error.message }) : error;
    }
  }
  left() { clearTimeout(this.next); clearInterval(this.beat); this.beat = null; this.seen = null; this.set({ ...NONE, open: this.now.open }); }
  /** Whether the website offers this yet, and who's signed in on this computer. Asked once, when Soul opens; again when it couldn't be reached. */
  async look() {
    if (!this.core.bridge) return; const now = await this.ask('look').catch(() => null); if (!now) return;
    this.set({ open: !!now.open, in: !!now.in, way: now.way }); if (now.in) this.follow(); if (!now.open && !this.again) this.again = setTimeout(() => { this.again = null; this.look(); }, 120000);
  }
  /** Opens the browser and waits until the person is back, or goes back. */
  async signIn(way) {
    this.set({ waiting: way });
    try { const now = await this.ask('in', { way }); this.set({ in: true, way: now.way, waiting: null }); this.follow(); return true; } catch (error) { if (error.message === 'cancelled') return false; this.set({ waiting: null }); throw error; }
  }
  async back() { this.set({ waiting: null }); await this.ask('back').catch(() => {}); }
  async signOut() { await this.ask('out').catch(() => {}); this.left(); }
  /** Signs in at the server this page talks to. Each pass works once, and two made in the same second are the same one, so a refused one gets a second go. */
  async show(more) {
    const go = async () => this.core.api.post('/pass', { ...more, pass: (await this.ask('pass', { for: known(this.core.api.base) })).pass });
    try { return await go(); } catch (error) { if (error.status !== 401) throw error; await new Promise(done => setTimeout(done, 1100)); return go(); }
  }

  // The people --------------------------------------------------------------------------------------------------
  follow() { this.list(); this.here(); clearInterval(this.beat); this.beat = setInterval(() => this.here(), 60000); }
  /** While the Friends page shows, or somebody waits for an answer, it asks more often. */
  watch(on) { const pace = on ? 6000 : 20000; if (this.pace === pace) return; this.pace = pace; if (on && this.now.in) this.list(); }
  async list() {
    clearTimeout(this.next); const mine = this.turn = {};
    const got = await this.ask('list').catch(() => null); if (this.turn !== mine || !this.now.in) return;
    if (got) {
      const name = id => got.friends.find(f => f.id === id)?.name ?? 'Your friend', fresh = (got.let ?? []).filter(l => readInvite(l.link)?.server).map(l => ({ id: l.id, link: l.link, name: name(l.id) }));
      this.set({ me: got.me, friends: got.friends, asks: got.asks, sent: got.sent, blocked: got.blocked, knocks: got.knocks, let: [...this.now.let.filter(l => !fresh.some(f => f.id === l.id)), ...fresh], asked: this.now.asked.filter(a => a.at > Date.now() - 300000 && !fresh.some(f => f.id === a.id)) });
      // Whoever is new since last time gets said once; what was there when Soul opened is on the page.
      const now = new Set([...got.knocks.map(k => 'k' + k.id), ...got.asks.map(a => 'a' + a.id)]);
      if (this.seen) for (const k of got.knocks) if (!this.seen.has('k' + k.id)) this.core.emit('atDoor', { id: k.id, name: k.name });
      if (this.seen) for (const a of got.asks) if (!this.seen.has('a' + a.id)) this.core.tell(`${a.name} wants to be friends`);
      this.seen = now; for (const l of fresh) this.core.emit('letIn', l);
    }
    this.next = setTimeout(() => this.list(), this.now.asked.length || this.now.shared ? Math.min(this.pace, 8000) : this.pace);
  }
  /** Tells friends that Soul is open here and, only when the person opened their studio to friends, where it is. The address itself goes to nobody before they're let in. */
  async here() {
    if (!this.now.in) return; const { core } = this, { hosting, room, me } = core.state, open = this.now.shared && hosting?.open && core.api?.base === hosting.local, own = room && me && room.studio.owner === me.name && room.studio.kind === 'studio';
    if (this.now.shared && !open) this.set({ shared: false });
    const link = open ? this.given?.until > Date.now() ? this.given.link : hosting.open : null;
    await this.ask('here', { with: { link, place: open ? own ? room.studio.name : `${me?.name ?? 'Their'}’s Studio` : null, people: open && own ? room.people.length : 0 } }).catch(() => {});
  }
  async share(on) {
    if (on) { if (!this.core.hosted?.key || this.core.api.base !== this.core.hosted.local) throw new Error('Friends can come into a studio that runs on this computer. Choose this computer under Soul server.'); await this.core.can.far.call(this.core, { on: true }); }
    this.set({ shared: !!on }); await this.here(); this.list();
  }
  async letIn({ id, yes }) {
    if (yes) {
      if (!(this.given?.until > Date.now())) {
        const { me, studios, room } = this.core.state, own = room && studios.find(s => s.id === room.studio.id && s.owner === me.name) || studios.find(s => s.owner === me.name); if (!own) throw new Error('You need a studio of your own first.');
        const { url } = await this.core.can.far.call(this.core, { on: true }), { code } = await this.core.api.post(`/studios/${own.id}/invites`, { role: 'artist', hours: 1, uses: 5 }); this.given = { link: `${url}/#join=${code}`, until: Date.now() + 180000 };
      }
      this.set({ shared: true }); await this.here();
    }
    await this.ask('letin', { with: { id, yes: !!yes } }); this.set({ knocks: this.now.knocks.filter(k => k.id !== id) }); this.list();
  }
  async do(what, more) {
    if (what === 'watch') return this.watch(more.on); if (what === 'share') return this.share(more.on); if (what === 'letin') return this.letIn(more);
    if (what === 'forget') return this.set({ let: this.now.let.filter(l => l.id !== more.id) });
    if (!['ask', 'answer', 'drop', 'block', 'unblock', 'knock', 'settings'].includes(what)) throw new Error('That didn’t make sense.');
    await this.ask(what, { with: more }); if (what === 'knock') this.set({ asked: [...this.now.asked.filter(a => a.id !== more.to), { id: more.to, at: Date.now() }] }); return this.list();
  }
}
