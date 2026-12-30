// Stands in for the Soul app in tests: the same address with a key in it, the same line to the page, and a DAW that plays a known song.
import http from 'node:http';
import path from 'node:path';
import { randomBytes } from 'node:crypto';
import { readFileSync, existsSync } from 'node:fs';
import { WebSocketServer } from 'ws';

const TYPES = { html: 'text/html; charset=utf-8', js: 'text/javascript', css: 'text/css', svg: 'image/svg+xml', jpg: 'image/jpeg', ttf: 'font/ttf', bin: 'application/octet-stream' };
/** A song anyone can work out: soft noise, different at every sample, so its place can be found to the sample. */
export function song(from, frames) { const out = new Float32Array(frames), at = k => { let t = Math.imul(k ^ 0x5bd1e995, 0x27d4eb2d); t ^= t >>> 15; t = Math.imul(t, 0x85ebca6b); return ((t ^ (t >>> 13)) >>> 0) / 4294967296 - 0.5; }; for (let i = 0; i < frames; ++i) { const k = from + i; let sum = 0; for (let j = 0; j < 8; ++j) sum += at(k - j); out[i] = k < 0 ? 0 : sum * 0.12; } return out; }
export class Companion {
  constructor(dist) { this.dist = dist; this.key = randomBytes(18).toString('base64url'); this.settings = {}; this.source = 0; this.now = null; this.asked = []; this.back = []; this.sources = [{ id: 1, name: 'Mix bus', host: 'Test DAW', mode: 'send', send: false }]; this.returning = false; this.views = new Set(); }
  async start() {
    this.http = http.createServer((q, r) => { const [, key, name = ''] = new URL(q.url, 'http://x').pathname.split('/'), file = path.join(this.dist, name || 'index.html'); if (key !== this.key || !/^[\w.-]*$/.test(name) || !existsSync(file)) { r.writeHead(404); return r.end(); } r.writeHead(200, { 'content-type': TYPES[file.split('.').pop()] }); return r.end(readFileSync(file)); });
    const wss = new WebSocketServer({ server: this.http, path: `/${this.key}/bridge` });
    wss.on('connection', socket => socket.on('message', (data, binary) => {
      if (binary) { this.back.push(new Float32Array(data.buffer.slice(data.byteOffset + 8, data.byteOffset + data.byteLength))); return; }
      const m = JSON.parse(data), answer = (value, error) => socket.send(JSON.stringify(error ? { re: m.id, error } : { re: m.id, value }));
      if (m.t === 'role') { socket.role = m.role; if (m.role === 'main') { this.page = socket; this.tellSources(); } else { this.views.add(socket); socket.on('close', () => { this.views.delete(socket); this.say({ t: 'views', count: this.views.size }); }); } this.say({ t: 'views', count: this.views.size }); }
      else if (m.t === 'load') answer(this.settings); else if (m.t === 'invited') { answer(this.invited ?? ''); this.invited = null; } else if (m.t === 'save') { this.settings = m.all; answer({}); }
      else if (m.t === 'send') { this.source = m.source; this.n = m.n; for (const s of this.sources) s.send = s.id === m.source; this.tellSources(); }
      else if (m.t === 'relay') { if (socket === this.page) for (const v of this.views) v.send(JSON.stringify(m)); else this.page?.send(JSON.stringify(m)); }
      else if (m.t === 'host' && this.host) answer(this.host(m)); else if (m.t === 'site') (this.site ? this.site(m) : Promise.resolve({ open: false, in: false, way: '' })).then(v => answer(v), e => answer(null, e.message)); else if (m.t === 'now') this.now = m; else if (m.id) { this.asked.push(m); answer(null, 'Not in this test.'); } else this.asked.push(m);
    }));
    await new Promise(done => this.http.listen(0, '127.0.0.1', done));
    return this.url = `http://127.0.0.1:${this.http.address().port}/${this.key}/index.html`;
  }
  say(m) { if (this.page?.readyState === 1) this.page.send(JSON.stringify(m)); }
  /** Somebody clicked an invite in their browser, and the browser started Soul with it. */
  invite(link) { this.invited = link; this.say({ t: 'invited' }); }
  tellSources() { this.say({ t: 'sources', sources: this.sources, returning: this.returning, n: this.n }); }
  /** Plays the song from here on, in real time. */
  play(seconds = 0) {
    const started = performance.now(), from = Math.round(seconds * 48000); let sent = 0; this.at ??= 0; clearInterval(this.playing);
    this.playing = setInterval(() => { while (sent * 20 < performance.now() - started) { if (this.source) this.piece(from + sent * 960, true); ++sent; } }, 5);
  }
  piece(k, playing) { const mono = song(k, 960), b = new ArrayBuffer(40 + 7680), v = new DataView(b), s = new Float32Array(b, 40); v.setUint8(0, 1); v.setUint8(1, playing ? 1 : 0); v.setUint32(4, this.source, true); v.setFloat64(8, this.at, true); v.setFloat64(16, k / 48000, true); v.setFloat64(24, k / 48000 * 2, true); v.setFloat32(32, 120, true); for (let i = 0; i < 960; ++i) s[i * 2] = s[i * 2 + 1] = mono[i]; this.at += 960; if (this.page?.readyState === 1) this.page.send(b); }
  stop() { clearInterval(this.playing); }
  close() { this.stop(); this.http.closeAllConnections(); this.http.close(); }
}
