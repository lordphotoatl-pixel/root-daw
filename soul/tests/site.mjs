// A stand-in for shenaiganz.com's part of the sign-in, on this computer. It answers the way the real one does (see its soul_test.py), and keeps everything in memory.
import http from 'node:http';
import { createHash, generateKeyPairSync, randomBytes, sign } from 'node:crypto';

const url64 = b => Buffer.from(b).toString('base64url'), low = s => s.normalize('NFKC').toLowerCase().trim();
export class Site {
  constructor() { this.people = new Map(); this.tokens = new Map(); this.codes = new Map(); this.ties = []; this.knocks = []; this.asked = []; this.open = true; this.member = true; this.next = 'google'; this.key = generateKeyPairSync('ed25519'); }
  get address() { return `http://127.0.0.1:${this.server.address().port}`; }
  async listen() { this.server = http.createServer((q, r) => this.answer(q, r)); await new Promise(done => this.server.listen(0, '127.0.0.1', done)); return this; }
  close() { this.server.closeAllConnections(); return new Promise(done => this.server.close(done)); }
  someone(name, via = 'discord') { const p = { id: randomBytes(16).toString('hex'), name, via, picture: null, asks: 'everybody', link: null, place: null, people: 0, seen: 0 }; this.people.set(p.id, p); return p; }
  tokenFor(p) { const t = randomBytes(36).toString('hex'); this.tokens.set(t, p); return t; }
  publicKey() { return url64(this.key.publicKey.export({ format: 'der', type: 'spki' }).subarray(-32)); }
  pass(p, server, more = {}) { const body = url64(JSON.stringify({ v: 1, for: 'soul', server, id: p.id, name: p.name, via: p.via, picture: null, exp: Math.floor(Date.now() / 1000) + 300 , ...more })); return `${body}.${url64(sign(null, Buffer.from(body), this.key.privateKey))}`; }
  /** What the browser does: the sign-in page, and then back to the program. Gives back what the program's own little page said. */
  async browse(url, p) {
    const u = new URL(url), q = u.searchParams; if (!/^\/api\/auth\/(google|discord)$/.test(u.pathname) || q.get('to') !== 'app' || q.get('for') !== 'soul' || !/^[\w-]{43}$/.test(q.get('hash'))) throw new Error(`The website would refuse ${url}`);
    p.via = u.pathname.split('/').pop(); const code = url64(randomBytes(24)); this.codes.set(code, { p, hash: q.get('hash') });
    return (await fetch(`http://127.0.0.1:${q.get('port')}/?code=${code}`)).text();
  }
  tie(a, b, what) { return this.ties.find(t => t.a === a && t.b === b && t.what === what); }
  cut(a, b, ...what) { this.ties = this.ties.filter(t => !((t.a === a && t.b === b || t.a === b && t.b === a) && what.includes(t.what))); }
  async answer(q, r) {
    const say = (status, value) => { r.writeHead(status, { 'content-type': 'application/json' }); r.end(JSON.stringify(value)); };
    if (!this.open) return say(404, {}); if (q.url === '/api/soul/key') return say(200, { keys: [this.publicKey()] });
    let text = ''; for await (const part of q) text += part; const b = JSON.parse(text || '{}'); if (q.headers.origin) return say(403, { error: 'site' });
    if (q.url === '/api/link') {
      if (b.out) { this.tokens.delete(b.token); return say(200, { ok: true }); }
      const c = this.codes.get(b.code); this.codes.delete(b.code); if (!c || createHash('sha256').update(b.proof).digest('base64url') !== c.hash) return say(401, { error: 'That took too long. Press the button again.', why: 'late' });
      if (!this.member) return say(403, { error: 'Soul is for members who signed the agreement on shenaiganz.com.', why: 'member' }); return say(200, { ok: true, token: this.tokenFor(c.p), way: c.p.via });
    }
    const me = this.tokens.get(/^Bearer (\w{72})$/.exec(q.headers.authorization ?? '')?.[1]); if (q.url !== '/api/soul' || !me) return say(401, { error: 'token' });
    this.asked.push({ who: me.name, ...b }); const other = this.people.get(b.id), ok = () => say(200, { ok: true }), brief = p => ({ id: p.id, name: p.name, picture: null, via: p.via }), now = Date.now(), here = p => p.seen > now - 9e4;
    if (b.do === 'pass') return /^[0-9a-f]{64}$/.test(b.server ?? '') ? say(200, { pass: this.pass(me, b.server) }) : say(400, { error: 'server' });
    if (b.do === 'list') {
      const mine = this.knocks.filter(k => k.a === me.id && k.let); this.knocks = this.knocks.filter(k => !mine.includes(k));
      return say(200, { me: { ...brief(me), asks: me.asks }, friends: this.ties.filter(t => t.a === me.id && t.what === 'friend').map(t => this.people.get(t.b)).map(p => ({ ...brief(p), here: here(p), place: here(p) ? p.place : null, people: here(p) ? p.people : null })),
        asks: this.ties.filter(t => t.b === me.id && t.what === 'ask').map(t => brief(this.people.get(t.a))), sent: (me.sent ?? []), blocked: this.ties.filter(t => t.a === me.id && t.what === 'block').map(t => brief(this.people.get(t.b))),
        knocks: this.knocks.filter(k => k.b === me.id && !k.let).map(k => brief(this.people.get(k.a))), let: mine.map(k => ({ id: k.b, link: this.people.get(k.b).link })) });
    }
    if (b.do === 'ask') {
      const t = [...this.people.values()].find(p => p.id === b.to || low(p.name) === low(b.to)); if (!t || t === me) { if (!t) (me.sent ??= []).push({ to: b.to, at: now }); return ok(); }
      if (this.tie(t.id, me.id, 'ask')) { this.cut(t.id, me.id, 'ask'); this.ties.push({ a: t.id, b: me.id, what: 'friend' }, { a: me.id, b: t.id, what: 'friend' }); } else { (me.sent ??= []).push({ to: b.to, at: now }); if (t.asks === 'everybody' && !this.tie(t.id, me.id, 'block')) this.ties.push({ a: me.id, b: t.id, what: 'ask' }); } return ok();
    }
    if (b.do === 'answer') { if (this.tie(other?.id, me.id, 'ask')) { this.cut(other.id, me.id, 'ask'); if (b.yes === true) { other.sent = []; this.ties.push({ a: other.id, b: me.id, what: 'friend' }, { a: me.id, b: other.id, what: 'friend' }); } } return ok(); }
    if (b.do === 'drop') { if (other) this.cut(me.id, other.id, 'friend'); else me.sent = (me.sent ?? []).filter(s => low(s.to) !== low(b.to)); return ok(); }
    if (b.do === 'block') { this.cut(me.id, other.id, 'friend', 'ask'); this.ties.push({ a: me.id, b: other.id, what: 'block' }); return ok(); }
    if (b.do === 'unblock') { this.ties = this.ties.filter(t => !(t.a === me.id && t.b === b.id && t.what === 'block')); return ok(); }
    if (b.do === 'here') { if (b.link != null && !/^https:/.test(b.link) && !this.near) return say(400, { error: 'link' }); Object.assign(me, { seen: now, link: b.link ?? null, place: b.place || null, people: b.people | 0 }); return ok(); }
    if (b.do === 'knock') { const t = this.people.get(b.to); if (t && this.tie(me.id, t.id, 'friend') && t.asks !== 'off' && t.link && here(t)) this.knocks.push({ a: me.id, b: t.id, let: false }); return ok(); }
    if (b.do === 'letin') { const k = this.knocks.find(o => o.a === b.id && o.b === me.id); if (k) b.yes === true ? k.let = true : this.knocks.splice(this.knocks.indexOf(k), 1); return ok(); }
    if (b.do === 'settings') { if (b.asks) me.asks = b.asks; if (b.name != null) { if (!/^[\p{L}\p{N} ._-]{2,24}$/u.test(b.name)) return say(400, { error: 'name' }); if ([...this.people.values()].some(p => p !== me && low(p.name) === low(b.name))) return say(409, { error: 'taken' }); me.name = b.name; } return ok(); }
    return say(400, { error: 'do' });
  }
}

/** What the Soul app does with the website, for tests of the page alone: native/Site.cpp is the real one. `who` is whoever signs in in the browser. */
export function appSide(site, who) {
  let token = null, way = '', stop = null; const post = async (where, body) => { const r = await fetch(site.address + where, { method: 'POST', headers: token ? { authorization: `Bearer ${token}` } : {}, body: JSON.stringify(body) }); const b = await r.json(); if (!r.ok) throw new Error(b.error); return b; };
  const app = async m => {
    if (m.do === 'look') return { open: site.open, in: !!token, way }; if (m.do === 'back') { app.finish = null; stop?.(); return {}; } if (m.do === 'out') { await post('/api/link', { token, out: true }); token = null; way = ''; return {}; }
    if (m.do === 'in') { await new Promise((done, fail) => { stop = () => fail(new Error('cancelled')); app.finish = done; }); if (!site.member) throw new Error('Soul is for members who signed the agreement on shenaiganz.com.'); who.via = way = m.way; token = site.tokenFor(who); return { in: true, way }; }
    if (!token) throw new Error('token'); return m.do === 'pass' ? post('/api/soul', { do: 'pass', server: createHash('sha256').update(`soul:${m.for}`).digest('hex') }) : post('/api/soul', { ...m.with, do: m.do });
  }; return app;
}
