// Passes: a note signed by shenaiganz.com that says "this is a member, with this id and this name", for one Soul server and five minutes.
// The website keeps the key that signs. Everybody may know the other half, which only checks.
import { createHash, createPublicKey, verify } from 'node:crypto';

/** The number a pass carries for a server: made from the address the person sees, so a pass for one server is worth nothing at another. */
export const numberOf = address => createHash('sha256').update('soul:' + address).digest('hex');
const HEAD = Buffer.from('302a300506032b6570032100', 'hex');      // what comes before 32 bytes to make them an Ed25519 key
const words = (v, most) => typeof v === 'string' ? v.replace(/[\u0000-\u001f\u007f\u202a-\u202e\u2066-\u2069]/g, '').trim().slice(0, most) : '';

export class Passes {
  constructor({ site = 'https://shenaiganz.com', fetch: ask = fetch } = {}) { Object.assign(this, { site, ask, keys: [], at: 0, used: new Map() }); }
  /** The website's keys, newest first. Asked for again at most every half minute, and only when a pass doesn't fit the ones known. */
  async learn() {
    if (Date.now() - this.at < 30000 && this.at) return false;
    this.at = Date.now();
    const said = await this.ask(`${this.site}/api/soul/key`, { signal: AbortSignal.timeout(8000), redirect: 'error' }).then(r => r.ok ? r.json() : null).catch(() => null);
    const keys = (Array.isArray(said?.keys) ? said.keys : []).slice(0, 4).map(k => { try { const raw = Buffer.from(String(k), 'base64url'); return raw.length === 32 ? createPublicKey({ key: Buffer.concat([HEAD, raw]), format: 'der', type: 'spki' }) : null; } catch { return null; } }).filter(Boolean);
    if (keys.length) this.keys = keys; else this.at = 0;
    return keys.length > 0;
  }
  /** Who it's for, or null. `mine` are the addresses this server has right now, by which this person can have come in. 'offline' when the website can't be asked. */
  async read(pass, mine) {
    const [, body, sign] = /^([\w-]{20,2000})\.([\w-]{86})$/.exec(String(pass ?? '')) ?? []; if (!body) return null;
    const fits = () => this.keys.some(k => verify(null, Buffer.from(body), k, Buffer.from(sign, 'base64url')));
    if (!fits()) { const learned = await this.learn(); if (!this.keys.length) return 'offline'; if (!learned || !fits()) return null; }
    let p; try { p = JSON.parse(Buffer.from(body, 'base64url').toString()); } catch { return null; }
    const now = Date.now() / 1000;
    // This computer's clock may be a little off, but a pass is never good for long.
    if (p?.v !== 1 || p.for !== 'soul' || !/^[0-9a-f]{32}$/.test(p.id) || !(p.exp > now - 60 && p.exp < now + 420) || !mine.some(a => numberOf(a) === p.server)) return null;
    for (const [k, until] of this.used) if (until < now) this.used.delete(k);
    if (this.used.has(body)) return null; this.used.set(body, p.exp + 60);      // each one works once
    return { id: p.id, name: words(p.name, 24), via: p.via === 'discord' ? 'discord' : 'google' };
  }
}
