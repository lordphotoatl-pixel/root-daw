// One finished track that's played along a line: opened once, kept in 16 bits, and always where the clock says it is.
import { tempoOf, shapeOf } from './tempo.js';
import { RATE } from './playbuffer.js';

const { min, max, round } = Math; export const LONGEST = 15 * 60;
const small = from => { const to = new Int16Array(from.length); for (let i = 0; i < from.length; ++i) to[i] = max(-32768, min(32767, from[i] * 32767)); return to; };
/** Opens a sound file. Says how long it is, how loud over time, and with `tempo` also how fast. */
export async function opened(context, blob, name, tempo) {
  const sound = await context.decodeAudioData(await blob.arrayBuffer()).catch(() => { throw new Error(`${name} can’t be played here.`); }); if (sound.duration > LONGEST) throw new Error('A record holds up to 15 minutes.');
  const left = sound.getChannelData(0), right = sound.numberOfChannels > 1 ? sound.getChannelData(1) : left, one = { sound: [small(left), small(right)], shape: shapeOf([left, right]), seconds: sound.duration };
  if (tempo) { const mono = new Float32Array(min(left.length, 150 * sound.sampleRate)); for (let i = 0; i < mono.length; ++i) mono[i] = (left[i] + right[i]) / 2; one.tempo = tempoOf(mono, sound.sampleRate); } return one;
}
/** What the server wants to know about a track before its premiere, worked out without playing it. */
export async function measured(blob, name) { const { shape, seconds, tempo } = await opened(new OfflineAudioContext(2, 1, RATE), blob, name, true); return { seconds: round(seconds * 1000) / 1000, shape: shape.map(v => round(v * 15).toString(16)).join(''), ...tempo }; }

/** Plays one track. Moments are of the server's clock. */
export class Record {
  constructor(core, level = 0.9) { this.core = core; this.level = level; this.at = { pos: 0, speed: 0, level: 0 }; this.id = null; }
  get now() { return Date.now() + this.core.offset; }
  build() {
    const { mixer } = this.core, c = mixer.context; if (this.node) return true; if (!mixer.ready) return false; this.node = new AudioWorkletNode(c, 'soul-turntable', { numberOfInputs: 0, outputChannelCount: [2] }); this.gain = c.createGain(); this.gain.gain.value = this.level; this.node.connect(this.gain); this.gain.connect(mixer.music); this.gain.connect(mixer.back); this.node.port.onmessage = ({ data }) => { this.at = data; }; return true;
  }
  /** Fetches and opens it once; `coming` hears how far it is. */
  async load(id, name, coming) {
    if (this.id === id) return this.ready; this.id = id; this.has = false; this.ready = (async () => { await this.core.mixer.start(); if (!this.build()) throw new Error('Sound isn’t on yet.'); const blob = await this.core.api.file(`/music/tracks/${id}`, coming), one = await opened(this.core.mixer.context, blob, name); if (this.id !== id || !this.node) return; this.node.port.postMessage({ sound: one.sound }); this.has = true; })();
    this.ready.catch(() => { if (this.id === id) this.id = null; }); return this.ready;
  }
  /** From moment `at` on the track is at `pos`, playing or standing still. */
  line(at, pos, on, jump = true) { if (!this.node) return; const soon = max(at, this.now), frame = max(1, round((this.core.mixer.context.currentTime + (soon - this.now) / 1000) * RATE)); this.node.port.postMessage({ points: [[frame, on ? pos + (soon - at) / 1000 : pos, on ? 1 : 0, jump]], fresh: true }); this.gain.gain.cancelScheduledValues(0); this.gain.gain.setTargetAtTime(this.level, this.core.mixer.context.currentTime, 0.01); }
  /** From moment `at` on it stands still, faded out just before. */
  cut(at) { if (!this.node) return; const c = this.core.mixer.context, then = c.currentTime + (at - this.now) / 1000; if (then < c.currentTime) return; this.node.port.postMessage({ points: [[round(then * RATE), 0, 0, true]] }); this.gain.gain.setTargetAtTime(0, max(c.currentTime, then - 0.35), 0.09); }
  loud(level) { this.level = level; this.gain?.gain.setTargetAtTime(level, this.core.mixer.context.currentTime, 0.05); }
  stop() { this.id = null; this.has = false; const { node, gain } = this; this.node = null; if (!node) return; node.port.onmessage = null; gain.gain.setTargetAtTime(0, this.core.mixer.context.currentTime, 0.03); setTimeout(() => { node.port.postMessage({ sound: null, end: true }); node.disconnect(); gain.disconnect(); }, 200); this.at = { pos: 0, speed: 0, level: 0 }; }
}
