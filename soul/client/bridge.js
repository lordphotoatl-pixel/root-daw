// The line to the Soul app on this computer, which holds the DAW plugins, the settings and the window.
/** On a Mac some things have other names. */
export const onMac = /^Mac/i.test(globalThis.navigator?.platform ?? '');

export class Bridge {
  constructor() { this.open = false; this.sources = []; this.waiting = new Map(); this.next = 1; this.on = {}; }
  /** The app puts its address in the page's own. Without one, this is a plain browser. */
  static where() { const m = /^\/([\w-]{20,})\//.exec(location.pathname); return m ? { key: m[1], url: `ws://${location.host}/${m[1]}/bridge` } : null; }
  connect(url, role) {
    return new Promise(done => {
      const go = () => {
        const socket = this.socket = new WebSocket(url);
        socket.binaryType = 'arraybuffer';
        socket.onopen = () => { this.open = true; this.say({ t: 'role', role }); this.on.open?.(); done(true); };
        socket.onmessage = ({ data }) => {
          if (data instanceof ArrayBuffer) return this.sound(data);
          const m = JSON.parse(data);
          if (m.re) { const w = this.waiting.get(m.re); this.waiting.delete(m.re); return m.error ? w?.fail(new Error(m.error)) : w?.done(m.value); }
          return this.on[m.t]?.(m);
        };
        socket.onclose = () => { if (this.open) this.on.closed?.(); this.open = false; for (const w of this.waiting.values()) w.fail(new Error('The Soul app closed.')); this.waiting.clear(); done(false); setTimeout(go, 1500); };
      };
      go();
    });
  }
  say(m) { if (this.socket?.readyState === 1) this.socket.send(JSON.stringify(m)); }
  /** Asks the app for something and waits for the answer. */
  ask(what, more = {}) { return new Promise((done, fail) => { if (!this.open) return fail(new Error('The Soul app isn’t running.')); const id = this.next++; this.waiting.set(id, { done, fail }); return this.say({ t: what, id, ...more }); }); }
  /** DAW sound: 960 stereo samples at 48 kHz with the song's place. */
  sound(buffer) {
    const v = new DataView(buffer);
    if (v.getUint8(0) !== 1) return;
    this.on.sound?.(new Float32Array(buffer, 40), { source: v.getUint32(4, true), at: v.getFloat64(8, true), seconds: v.getFloat64(16, true), beats: v.getFloat64(24, true), bpm: v.getFloat32(32, true), playing: v.getUint8(1) === 1 });
  }
  /** Everyone else's sound, for the plugin that brings it into the DAW. */
  giveBack(sound) { if (this.socket?.readyState !== 1 || this.socket.bufferedAmount > 400000) return; const out = new Uint8Array(8 + sound.byteLength); out[0] = 2; out.set(new Uint8Array(sound.buffer), 8); this.socket.send(out); }
}
