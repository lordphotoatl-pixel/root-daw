// Opus for pages whose browser can't do it: Soul's window on macOS 15 and older, and Safari there. It does as much of WebCodecs as Soul uses,
// with libopus itself, the same code browsers have inside, so packets go both ways and sound comes back just as late.
import { Application, createDecoder, createEncoder } from 'libopus-wasm';

class Data {
  constructor({ data, timestamp }) { this.sound = data; this.numberOfFrames = data.length / 2; this.numberOfChannels = 2; this.timestamp = timestamp; }
  copyTo(to, { planeIndex = 0 } = {}) { for (let i = 0; i < this.numberOfFrames; ++i) to[i] = this.sound[i * 2 + planeIndex]; }
  close() {}
}
class Chunk {
  constructor({ data, timestamp }) { this.data = data; this.timestamp = timestamp; this.byteLength = data.byteLength; }
  copyTo(to) { to.set(this.data); }
}
/** Work goes through in order, and waits while libopus is being made ready. */
class Coder {
  constructor({ output, error }) { this.output = output; this.error = error; this.state = 'unconfigured'; this.waiting = []; }
  start(making) { this.state = 'configured'; making.then(own => { if (this.state === 'closed') return own.free(); this.own = own; for (const one of this.waiting.splice(0)) this.do(one); return undefined; }).catch(e => this.failed(e)); }
  take(one) { if (this.state !== 'configured') throw new DOMException('Not configured', 'InvalidStateError'); if (this.own) this.do(one); else this.waiting.push(one); }
  do(one) { if (this.state !== 'configured') return; let out; try { out = this.work(one); } catch (e) { this.failed(e); return; } this.output(out); }
  failed(e) { if (this.state === 'closed') return; this.close(); this.error(e); }
  close() { this.state = 'closed'; this.waiting = []; this.own?.free(); this.own = null; }
}
class Encoder extends Coder {
  configure({ bitrate, opus = {} }) { this.start(createEncoder({ application: Application.Audio, bitrate, complexity: opus.complexity ?? 9, vbr: false })); }
  encode(data) { this.take(data); }
  work({ sound, timestamp }) { return new Chunk({ data: this.own.encodeFloat(sound).slice(), timestamp }); }
}
class Decoder extends Coder {
  configure() { this.start(createDecoder()); }
  decode(chunk) { this.take(chunk); }
  work({ data, timestamp }) { return new Data({ data: this.own.decodeFloat(data).slice(), timestamp }); }
}
globalThis.AudioData = Data; globalThis.EncodedAudioChunk = Chunk; globalThis.AudioEncoder = Encoder; globalThis.AudioDecoder = Decoder;
