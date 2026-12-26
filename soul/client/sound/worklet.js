// The parts that run on the sound thread. They pass blocks along and never wait for anything.
import { PlayBuffer } from './playbuffer.js';
import { Instrument } from './instruments.js';
import { Deck } from './deck.js';

/** Hands what comes in to the page, in pieces of 960 (20 ms), each with the moment it was captured. */
class Capture extends AudioWorkletProcessor {
  constructor(options) {
    super();
    this.channels = options.processorOptions?.channels ?? 2; this.size = 960; this.fill = 0; this.on = options.processorOptions?.on ?? false;
    this.piece = this.fresh();
    this.port.onmessage = ({ data }) => { if ('on' in data) { this.on = data.on; this.fill = 0; } };
  }
  fresh() { return new Float32Array(this.size * this.channels); }
  process([input]) {
    if (!this.on) return true;
    const frames = input[0]?.length ?? 128;
    for (let i = 0; i < frames; ++i) {
      if (this.fill === 0) this.start = currentFrame + i;
      for (let c = 0; c < this.channels; ++c) this.piece[this.fill * this.channels + c] = (input[c] ?? input[0])?.[i] ?? 0;
      if (++this.fill === this.size) { this.port.postMessage({ start: this.start, sound: this.piece }, [this.piece.buffer]); this.piece = this.fresh(); this.fill = 0; }
    }
    return true;
  }
}
registerProcessor('soul-capture', Capture);

/** Plays someone's music as it arrives, steadily, and says which moment of their song is sounding. */
class Player extends AudioWorkletProcessor {
  constructor(options) {
    super();
    this.buffer = new PlayBuffer(options.processorOptions?.delay ?? 0.18, options.processorOptions?.settle ?? 0.9);
    this.reports = 0;
    this.port.onmessage = ({ data }) => { if (data.sound) this.buffer.put(data.at, data.sound); else if (data.delay) this.buffer.setDelay(data.delay); else if ('steady' in data) this.buffer.steady = data.steady; else if (data.reset) { this.buffer.reset(); this.buffer.target = this.buffer.least; } };
  }
  process(_, [output]) {
    const at = this.buffer.take(output[0], output[1] ?? output[0]);
    if (++this.reports % 16 === 0) this.port.postMessage({ frame: currentFrame, at, level: this.buffer.level, delay: this.buffer.held, gaps: this.buffer.gaps });
    return true;
  }
}
registerProcessor('soul-player', Player);

/** An instrument somebody in the room is playing. Notes arrive as [frame, note, how hard, string]; frame 0 is now. */
class Playing extends AudioWorkletProcessor {
  constructor({ processorOptions: o }) {
    super(); this.instrument = new Instrument(sampleRate, o.kind, o.sound); if (o.list) this.instrument.waiting = o.list; this.n = 0; this.spare = new Float32Array(128);
    this.port.onmessage = ({ data }) => { if (data.list) this.instrument.later(data.list); else if (data.sound) this.instrument.set(data.sound); else if (data.clear) this.instrument.clear(); else if (data.end) this.ended = true; };
  }
  process(_, [output]) {
    this.instrument.render(output[0], output[1] ?? this.spare, currentFrame);
    if (++this.n % 24 === 0) this.port.postMessage(this.instrument.level);
    return !this.ended;
  }
}
registerProcessor('soul-instrument', Playing);

/** One turntable of the DJ booth. */
class Turntable extends AudioWorkletProcessor {
  constructor() {
    super(); this.deck = new Deck(sampleRate); this.n = 0; this.spare = new Float32Array(128);
    this.port.onmessage = ({ data }) => { if ('sound' in data) this.deck.load(data.sound); if (data.points) this.deck.points(data.points, data.fresh); if (data.end) this.ended = true; };
  }
  process(_, [output]) {
    this.deck.render(output[0], output[1] ?? this.spare, currentFrame);
    if (++this.n % 16 === 0) this.port.postMessage({ pos: this.deck.p / sampleRate, speed: this.deck.v, level: this.deck.level });
    return !this.ended;
  }
}
registerProcessor('soul-turntable', Turntable);
