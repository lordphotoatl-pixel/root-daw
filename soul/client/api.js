// Asks the server for things.
/** What an invite says: its code, the server it's for when it's a whole link, and whether it has a PIN. A PIN that's been typed comes after the code and a dot. */
export function readInvite(said) {
  const all = String(said ?? '').trim(), code = /(?:^|join=)([\w-]{20}(?:\.\d{4})?)$/.exec(all)?.[1]; if (!code) return null;
  const link = /^https?:\/\/[^\s/#?]+(?=\/)/i.exec(all)?.[0]; return { code, server: link ? new URL(link).origin : null, pin: /[#&]pin&/.test(all) };
}
/** The link somebody sends. */
export const writeInvite = (server, code, pin) => `${server}/#${pin ? 'pin&' : ''}join=${code}`;
/** An invite with this PIN on it. */
export function withPin(invite, pin) {
  const all = String(invite ?? '').trim().replace(/(?<=[\w-]{20})\.\d{4}$/, ''), digits = String(pin ?? '').replace(/\s/g, ''); if (!digits) return all;
  if (!/^\d{4}$/.test(digits)) throw new Error('The PIN is 4 numbers.'); return `${all}.${digits}`;
}
/** The same invite as a link that opens the Soul app, and back again. The app shows whose address it is and waits for a click before it goes there. */
export const forApp = (server, code, pin) => `soulstudio://join/${server.replace('://', '/')}/${code}${pin ? '/pin' : ''}`;
export function fromApp(url) {
  const [, way, host, code, pin] = /^soulstudio:\/\/join\/(https?)\/([\w.-]+(?::\d{1,5})?)\/([\w-]{20})(\/pin)?\/?$/i.exec(String(url ?? '')) ?? []; if (!code) return null;
  if (way.toLowerCase() === 'http' && !/^(localhost|127\.|10\.|192\.168\.|172\.(1[6-9]|2\d|3[01])\.)/.test(host)) return null;       // in the open only on a network at home
  return writeInvite(`${way.toLowerCase()}://${host.toLowerCase()}`, code, !!pin);
}
const BIG = 40 * 1024 * 1024;
export class Api {
  constructor(base) { this.base = base.replace(/\/+$/, ''); this.token = null; }
  async call(method, where, body) {
    let res;
    try { res = await fetch(this.base + '/api' + where, { method, headers: { ...(this.token ? { authorization: 'Bearer ' + this.token } : {}), ...(body === undefined ? {} : { 'content-type': 'application/json' }) }, body: body === undefined ? undefined : JSON.stringify(body) }); }
    catch { throw Object.assign(new Error('Can’t reach the server.'), { offline: true }); }
    const value = await res.json().catch(() => ({}));
    if (!res.ok) throw Object.assign(new Error(value.error ?? 'Something went wrong.'), { status: res.status, more: value });
    return value;
  }
  get(where) { return this.call('GET', where); }
  post(where, body = {}) { return this.call('POST', where, body); }
  /** Sends a file, telling how far along it is. A big one goes in parts, since some ways to a server don't let much through at once; a part that breaks off is sent again. */
  async upload(where, blob, progress) {
    if (blob.size <= BIG) return this.send(where, blob, progress);
    let parcel; try { parcel = await this.post('/parcels', { size: blob.size }); } catch (error) { if (error.status === 404) return this.send(where, blob, progress); throw error; }
    for (let at = 0, tries = 0; at < blob.size;) {
      try { at = (await this.send(`/parcels/${parcel.id}/parts?from=${at}`, blob.slice(at, at + parcel.part), part => progress?.((at + part * Math.min(parcel.part, blob.size - at)) / blob.size))).got; tries = 0; }
      catch (error) {
        if (error.status === 409 && error.more.got !== undefined && error.more.got !== at) { at = error.more.got; continue; }
        if (!(error.offline || error.status === 409 || error.status >= 429) || ++tries > 6) throw error;
        await new Promise(done => setTimeout(done, Math.min(15000, 700 * 2 ** tries)));
      }
    }
    return this.call('POST', `${where}${where.includes('?') ? '&' : '?'}parcel=${parcel.id}`);
  }
  send(where, blob, progress) {
    return new Promise((done, fail) => {
      const x = new XMLHttpRequest();
      x.open('POST', this.base + '/api' + where);
      x.setRequestHeader('authorization', 'Bearer ' + this.token);
      x.upload.onprogress = e => e.lengthComputable && progress?.(e.loaded / e.total);
      x.onerror = () => fail(Object.assign(new Error('The connection broke off.'), { offline: true }));
      x.onload = () => { let value = {}; try { value = JSON.parse(x.responseText); } catch {} x.status === 200 ? done(value) : fail(Object.assign(new Error(value.error ?? 'Something went wrong.'), { status: x.status, more: value })); };
      x.send(blob);
    });
  }
  async file(where, progress) {
    const res = await fetch(this.base + '/api' + where, { headers: { authorization: 'Bearer ' + this.token } }).catch(() => { throw Object.assign(new Error('Can’t reach the server.'), { offline: true }); });
    if (!res.ok) throw new Error((await res.json().catch(() => ({}))).error ?? 'Something went wrong.');
    const total = Number(res.headers.get('content-length')), parts = [];
    let got = 0;
    const from = res.body.getReader();    // WebKit, which shows Soul on a Mac, can't go through a stream with for
    for (let next; !(next = await from.read()).done;) { parts.push(next.value); got += next.value.length; progress?.(got / total); }
    return new Blob(parts);
  }
}
