// Asks the server for things.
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
  /** Sends a file, telling how far along it is. */
  upload(where, blob, progress) {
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
