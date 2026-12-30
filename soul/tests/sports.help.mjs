// A real server and people with real connections, shared by the sports tests. Each test file gets a server of its own.
import { before, after } from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import WebSocket from 'ws';
import { createSoul } from '../server/app.mjs';

export const folder = mkdtempSync(path.join(tmpdir(), 'soul-sports-')), wait = ms => new Promise(done => setTimeout(done, ms));
const dist = path.join(path.dirname(fileURLToPath(import.meta.url)), '..', 'dist');
export let soul, port, visitor = 1;
export const start = async () => { soul = await createSoul({ folder, client: dist, admins: ['boss'], sports: { court: 'free', tick: 100 } }); port = await soul.listen(0, '127.0.0.1'); };
before(start);
after(async () => { await soul.close(); rmSync(folder, { recursive: true, force: true }); });
export async function call(method, where, who, body, raw) {
  const res = await fetch(`http://127.0.0.1:${port}/api${where}`, { method, headers: who ? { authorization: 'Bearer ' + who.token } : {}, body: raw ?? (body === undefined ? undefined : JSON.stringify(body)) });
  return { status: res.status, body: await res.json() };
}
export const ok = async (...a) => { const r = await call(...a); assert.equal(r.status, 200, `${a[0]} ${a[1]}: ${JSON.stringify(r.body)}`); return r.body; };
export const denied = async (status, ...a) => { const r = await call(...a); assert.equal(r.status, status, `${a[0]} ${a[1]}: ${JSON.stringify(r.body)}`); return r.body; };
export async function join(name) {
  soul.settings.trustProxy = true;
  const res = await fetch(`http://127.0.0.1:${port}/api/signup`, { method: 'POST', headers: { 'x-forwarded-for': `10.0.1.${visitor++}` }, body: JSON.stringify({ name, password: 'correct horse' }) }), r = await res.json();
  soul.settings.trustProxy = false; assert.equal(res.status, 200, JSON.stringify(r));
  return { ...r, id: r.you.id, name };
}
export class Client {
  constructor(who) { this.who = who; this.got = []; this.waiting = []; this.picture = null; this.events = []; }
  async open(room = 'court') {
    this.socket = new WebSocket(`ws://127.0.0.1:${port}/ws`);
    this.socket.on('message', data => { const m = JSON.parse(data); if (m.t === 'game' && m.what === 'tick') { this.picture = m.s; this.events.push(...m.e ?? []); this.play?.(m); return; } this.got.push(m); this.waiting = this.waiting.filter(w => !w(m)); });
    await new Promise((done, fail) => { this.socket.on('open', done); this.socket.on('error', fail); });
    this.say({ t: 'hello', token: this.who.token, halls: true }); await this.next(m => m.t === 'welcome');
    if (room) { this.say({ t: 'enter', studio: room }); const m = await this.next(o => o.t === 'room' || o.t === 'error'); this.entered = m.t === 'room'; }
    return this;
  }
  say(m) { this.socket.send(JSON.stringify(m)); }
  game(what, more = {}) { this.say({ t: 'game', do: what, ...more }); }
  next(want, ms = 4000) {
    const at = this.got.findIndex(want); if (at >= 0) return Promise.resolve(this.got.splice(at, 1)[0]);
    return new Promise((done, fail) => { const timer = setTimeout(() => fail(new Error(`${this.who.name} waited for ${want}; got ${JSON.stringify(this.got.slice(-4)).slice(0, 600)}`)), ms); this.waiting.push(m => { if (!want(m)) return false; clearTimeout(timer); this.got.splice(this.got.indexOf(m), 1); done(m); return true; }); });
  }
  news(what, ms) { return this.next(m => m.t === 'game' && m.what === what, ms); }
  close() { this.socket.close(); }
  /** Plays by looking at the pictures it's sent and pressing buttons, the way a person's program does. */
  auto() {
    let pressed = 0, letting = false;
    this.play = ({ s, e = [] }) => {
      const me = s.p.find(p => p[0] === this.who.id); if (!me) return;
      const wind = e.find(o => o.what === 'windup' && o.id === this.who.id);
      if (wind && !letting) { letting = true; const hold = Math.max(30, wind.ideal + (Math.random() - 0.5) * 16); setTimeout(() => { this.game('act', { act: 'release', held: hold }); letting = false; }, Math.max(0, hold - 10)); }
      if (s.phase !== 'live' || letting) return;
      const [, x, , z, , , doing] = me, [bx, , bz] = s.b[0], has = me[8] === 1, team = this.team ?? 0, hx = s.court === 'full' && team ? -12.425 : 12.425, tx = has ? s.clear ? hx - 7.6 : hx : bx, tz = has ? s.clear ? z : 0 : bz, d = Math.hypot(tx - x, tz - z) || 1;
      this.game('input', { x: (tx - x) / d, z: (tz - z) / d, sprint: true });
      if (has && !s.clear && !doing && (Math.hypot(hx - x, z) < 2.4 || s.shot <= 15) && Date.now() - pressed > 250) { pressed = Date.now(); this.game('act', { act: 'shoot' }); }
      else if (!has && Math.hypot(bx - x, bz - z) < 1.1 && Date.now() - pressed > 2500) { pressed = Date.now(); this.game('act', { act: 'steal' }); }
    };
    return this;
  }
}
export const pair = async (a, b) => { const [one, two] = [await join(a), await join(b)]; return [await new Client(one).open(), await new Client(two).open()]; };
/** Ends a game soon by moving its score, for tests about what comes after. */
export const nearly = (user, points = 9) => { const g = soul.sports.games.in.get(user); g.play.score = [points, points]; g.play.now += 60000; for (const p of g.play.players.values()) { p.active += 30; p.line.points += points; } };
