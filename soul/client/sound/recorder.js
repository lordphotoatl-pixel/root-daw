// Records this person's own microphone, untouched, and works out where in the song it belongs.
import { RATE } from './playbuffer.js';
import { wavFile, findDelay, sweep } from './take.js';

export class Recorder {
  constructor(mixer) { this.mixer = mixer; this.ownDelay = null; this.level = 0; }
  /** The microphone without echo removal, noise removal or automatic level, which would all spoil a recording. */
  async open(device) {
    const stream = await navigator.mediaDevices.getUserMedia({ audio: { ...(device ? { deviceId: { exact: device } } : {}), echoCancellation: false, noiseSuppression: false, autoGainControl: false, channelCount: { ideal: 2 }, sampleRate: { ideal: RATE } } });
    const c = this.mixer.context, track = stream.getAudioTracks()[0], channels = Math.min(2, track.getSettings().channelCount ?? 1);
    const from = c.createMediaStreamSource(stream), tap = new AudioWorkletNode(c, 'soul-capture', { numberOfOutputs: 0, channelCount: channels, channelCountMode: 'explicit', processorOptions: { channels, on: true } });
    from.connect(tap);
    return { stream, track, from, tap, channels, close: () => { tap.port.onmessage = null; from.disconnect(); for (const t of stream.getTracks()) t.stop(); } };
  }
  /** How late this computer hears itself: out through the headphones and back in through the microphone. */
  delay(track) { return this.ownDelay ?? (this.mixer.context.outputLatency || this.mixer.context.baseLatency || 0.02) + (track?.getSettings().latency ?? 0.01); }
  async start({ device, guide }) {
    if (this.now) return;
    const now = this.now = { pieces: [], started: Date.now(), guide };
    try { now.input = await this.open(device); } catch (error) { this.now = null; throw error; }
    now.late = this.delay(now.input.track);
    now.input.tap.port.onmessage = ({ data }) => {
      let loud = 0;
      for (const s of data.sound) loud = Math.max(loud, Math.abs(s));
      this.level = Math.max(loud, this.level * 0.85);
      if (this.now !== now || now.done) return;
      if (now.first === undefined) now.first = data.start;
      // Look for the song until it's found: it may not be playing yet when recording starts.
      if (!now.song && now.guide) { const song = now.guide()?.songAt(data.start - Math.round(now.late * RATE)); if (song) now.song = { ...song, after: (data.start - now.first) / RATE }; }
      now.pieces.push(data.sound);
    };
  }
  get seconds() { return this.now ? this.now.pieces.length * 960 / RATE : 0; }
  /** Ends it and gives back the file, with where it goes if the song was playing. */
  async stop({ name, by }) {
    const now = this.now;
    if (!now) return null;
    await new Promise(done => setTimeout(done, 40));      // the last piece is still on its way
    now.done = true; now.input.close(); this.now = null; this.level = 0;
    if (!now.pieces.length) return null;
    const { song } = now, start = song ? song.seconds - song.after : 0, cut = Math.max(0, Math.round(-start * RATE));      // before the song's beginning there's no place to put it
    let { pieces } = now, { channels } = now.input;
    if (cut) { const all = new Float32Array(pieces.reduce((n, p) => n + p.length, 0)); let at = 0; for (const p of pieces) { all.set(p, at); at += p.length; } pieces = [all.subarray(cut * channels)]; if (!pieces[0].length) return null; }
    const startSeconds = Math.max(0, start), seconds = pieces.reduce((n, p) => n + p.length, 0) / channels / RATE, startBeats = song ? Math.max(0, song.beats - song.after * song.bpm / 60) : undefined;
    return { file: wavFile(pieces, channels, { startSeconds, description: `${name}${song ? `, starts at ${startSeconds.toFixed(3)} s` : ''}`, by: 'Soul' }), seconds, song: !!song, meta: { rate: RATE, seconds, who: by, ...(song ? { startSeconds, startBeats, bpm: song.bpm } : {}) } };
  }
  /** Plays a sweep and listens for it. The microphone has to be held to the headphones. */
  async measure(device) {
    const c = this.mixer.context, input = await this.open(device), heard = [], sound = sweep(), buffer = c.createBuffer(1, sound.length, RATE);
    buffer.copyToChannel(sound, 0);
    let first;
    input.tap.port.onmessage = ({ data }) => { first ??= data.start; for (let i = 0; i < data.sound.length; i += input.channels) heard.push(data.sound[i]); };
    const source = c.createBufferSource(), at = c.currentTime + 0.35;
    source.buffer = buffer; source.connect(this.mixer.out); source.start(at);
    await new Promise(done => setTimeout(done, 1300));
    input.close();
    const from = Math.max(0, Math.round(at * RATE) - (first ?? 0)), lag = findDelay(sound, Float32Array.from(heard.slice(from)), RATE / 2);
    if (lag === null) return null;
    return this.ownDelay = lag / RATE;
  }
}
