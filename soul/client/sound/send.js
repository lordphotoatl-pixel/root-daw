// Sends one chosen sound to everyone: a DAW track, a file, or a browser tab. Never the microphone, and never by itself.
import { RATE } from './playbuffer.js';
import { pack, toPlain, KIND } from './packets.js';

const BITS = { high: 256000, voice: 64000 };
export class MusicSender {
  /** `out(bytes)` sends a packet. */
  constructor(out) { this.out = out; this.level = 0; this.at = 0; this.quality = 'high'; this.marks = []; this.sent = 0; this.pieces = 0; }
  setQuality(quality) { if (quality !== this.quality) { this.quality = quality; this.drop(); } }
  drop() { if (this.encoder?.state === 'configured') this.encoder.close(); this.encoder = null; this.marks = []; }
  stop() { this.drop(); this.level = 0; }
  /** 960 stereo samples at 48 kHz, and where in the song they are. */
  piece(sound, song) {
    ++this.pieces;
    let loud = 0;
    for (const s of sound) loud = Math.max(loud, Math.abs(s));
    this.level = Math.max(loud, this.level * 0.85);
    const mark = { at: this.at, seconds: song?.seconds ?? 0, beats: song?.beats ?? 0, bpm: song?.bpm ?? 0, playing: !!song?.playing };
    this.at += sound.length / 2;
    if (this.quality === 'full') { this.sent += this.out(pack({ kind: KIND.plain, ...mark, body: toPlain(sound) })) ? 1 : 0; return; }
    if (!this.encoder) {
      const encoder = this.encoder = new AudioEncoder({ output: chunk => { const m = this.marks.shift(); if (!m || this.encoder !== encoder) return; const body = new Uint8Array(chunk.byteLength); chunk.copyTo(body); this.sent += this.out(pack({ kind: KIND.opus, ...m, body })) ? 1 : 0; }, error: () => this.drop() });
      encoder.configure({ codec: 'opus', sampleRate: RATE, numberOfChannels: 2, bitrate: BITS[this.quality] ?? 96000, bitrateMode: 'constant', opus: { application: this.quality === 'voice' ? 'voip' : 'audio', frameDuration: 20000, complexity: 9 } });
    }
    const data = new AudioData({ format: 'f32', sampleRate: RATE, numberOfFrames: sound.length / 2, numberOfChannels: 2, timestamp: mark.at / RATE * 1e6, data: sound });
    this.marks.push(mark);
    this.encoder.encode(data);
    data.close();
  }
}
