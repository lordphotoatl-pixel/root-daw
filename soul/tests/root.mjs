// Stands in for Root in tests: the same note, the same line, the same words, and a small song that does what it's told.
import net from 'node:net';
import { mkdirSync, rmSync, writeFileSync } from 'node:fs';
import path from 'node:path';

export const state = () => ({
  open: { root: true, kiln: true, echo: true, stomp: true }, song: { name: 'Late night', bpm: 92, bar: 1, beat: 1, playing: false, recording: false, loop: false },
  root: { tracks: [['a', 'Drums', '#e8a33d', -4.2], ['b', 'Bass', '#4d8df6', -7], ['c', 'Keys', '#9b6bf2', -11.5], ['d', 'Lead vocal', '#23b5b0', -3.1]].map(([id, name, colour, volume]) => ({ id, name, colour, volume, mute: false, solo: false, armed: id === 'd' })) },
  echo: { track: { id: 'd', name: 'Lead vocal' }, takes: 2, recording: false, monitor: false, tune: 0.35, space: 0.2 },
  kiln: { track: { id: 'd', name: 'Lead vocal' }, chain: [{ id: '0', name: 'Ember EQ', on: true, amount: 0.6 }, { id: '1', name: 'Slow Burn', on: true, amount: 0.4 }, { id: '2', name: 'Tape Kiln', on: false, amount: 0.3 }] },
  stomp: { track: { id: 'd', name: 'Lead vocal' }, pedals: [{ id: '0', name: 'Mudslide', on: true }, { id: '1', name: 'Ripple', on: false }, { id: '2', name: 'Long Hall', on: true }], amp: { name: 'Blackjack 50', gain: 0.55 } } });

export class Root {
  constructor(note) { this.note = note; this.token = 'f00dfeed'.repeat(4); this.state = state(); this.did = []; this.wrong = 0; this.lines = new Set(); }
  async start() {
    this.server = net.createServer(socket => {
      let text = '', known = false; socket.on('error', () => {}); socket.on('close', () => this.lines.delete(socket)); socket.setEncoding('utf8');
      socket.on('data', d => { text += d; for (let i; (i = text.indexOf('\n')) >= 0; text = text.slice(i + 1)) { const m = JSON.parse(text.slice(0, i)); if (!known) { if (m.hello !== 'soul' || m.v !== 1 || m.token !== this.token) { ++this.wrong; socket.destroy(); return; } known = true; this.lines.add(socket); this.tell(); } else this.act(m); } });
    });
    await new Promise(done => this.server.listen(0, '127.0.0.1', done)); mkdirSync(path.dirname(this.note), { recursive: true });
    writeFileSync(this.note, JSON.stringify({ v: 1, port: this.server.address().port, token: this.token, pid: process.pid }));
  }
  put(m) { for (const s of this.lines) s.write(`${JSON.stringify(m)}\n`); }
  tell() { this.put({ state: this.state }); }
  levels(levels) { this.put({ levels }); }
  act({ do: what, id, value }) {
    this.did.push({ do: what, id, value }); const { song, echo, root, kiln, stomp } = this.state, track = root.tracks.find(t => t.id === id), of = list => list.find(x => x.id === id);
    const all = { play: () => { song.playing = true; }, stop: () => { song.playing = song.recording = echo.recording = false; }, record: () => { song.playing = song.recording = true; }, 'track.volume': () => { track.volume = value; }, 'track.mute': () => { track.mute = value; }, 'track.solo': () => { track.solo = value; }, 'track.select': () => { echo.track = kiln.track = stomp.track = { id, name: track.name }; },
      'echo.record': () => { echo.recording = song.recording = song.playing = true; }, 'echo.stop': () => { echo.recording = song.recording = song.playing = false; ++echo.takes; }, 'echo.undoTake': () => { --echo.takes; }, 'echo.monitor': () => { echo.monitor = value; }, 'echo.tune': () => { echo.tune = value; }, 'echo.space': () => { echo.space = value; },
      'kiln.on': () => { of(kiln.chain).on = value; }, 'kiln.amount': () => { of(kiln.chain).amount = value; }, 'stomp.on': () => { of(stomp.pedals).on = value; }, 'stomp.gain': () => { stomp.amp.gain = value; }, show: () => {} };
    if (all[what]) { all[what](); this.tell(); } else this.put({ error: 'Soul asked for something this version of Root doesn’t know.', do: what });
  }
  close() { for (const s of this.lines) s.destroy(); this.server?.close(); rmSync(this.note, { force: true }); }
}
