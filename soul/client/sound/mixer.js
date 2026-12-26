// Everything that's heard: voices placed in the room, other people's music, and what goes back into the DAW.
import { Mouth } from './mouth.js';
import { RATE } from './playbuffer.js';
import { SongClock } from './take.js';
import { HUSH } from './instruments.js';
import { unpack, fromPlain, KIND } from './packets.js';

const OPUS_LATE = 312;     // Opus gives sound back this many samples after it went in

const heard = new Float32Array(8192), RECENT = new Float32Array(8192);
/** The loudest moment since a little before the last look, a tenth of a second ago. A glance at just now would miss short sounds. */
export function loudest(analyser) {
  analyser.getFloatTimeDomainData(heard); let most = 0;
  for (let at = 0; at < heard.length; at += 512) { let sum = 0; for (let i = at; i < at + 512; ++i) sum += heard[i] * heard[i]; if (sum > most) most = sum; }
  return Math.sqrt(most / 512);
}

export class Mixer {
  /** worklet: where the sound thread's script is. */
  constructor(worklet) { this.worklet = worklet; this.people = new Map(); this.me = { x: 0, z: 0, a: 0, zone: 'main' }; this.spatial = true; this.quiet = false; this.delay = 0.18; this.onReturn = null; this.volumes = { voice: 1, music: 1 }; }
  async start() {
    if (this.starting) return this.starting;
    return this.starting = (async () => {
      const c = this.context = new AudioContext({ sampleRate: RATE, latencyHint: 'interactive' });
      await c.audioWorklet.addModule(this.worklet);
      this.voices = c.createGain(); this.music = c.createGain();
      const safety = c.createDynamicsCompressor();
      safety.threshold.value = -3; safety.ratio.value = 12; safety.attack.value = 0.002; safety.release.value = 0.12;
      this.out = c.createGain(); this.out.connect(c.destination);
      this.voices.connect(safety).connect(this.out);
      this.music.connect(this.out);               // music is never squeezed
      // What a DAW gets to record: everyone else, without the room and without the headphone volumes.
      this.back = c.createGain();
      this.backTap = new AudioWorkletNode(c, 'soul-capture', { numberOfOutputs: 0, channelCount: 2, channelCountMode: 'explicit', processorOptions: { channels: 2 } });
      this.back.connect(this.backTap);
      this.backTap.port.onmessage = ({ data }) => this.onReturn?.(data.sound);
      this.setVolumes(this.volumes);
      this.ready = true;
      for (const [id, p] of this.people) if (p.early) this.voice(id, p.early);
      return this;
    })();
  }
  /** While someone records to it, music keeps to its exact speed. */
  setSteady(on) { this.steady = on; for (const p of this.people.values()) p.player?.node.port.postMessage({ steady: on }); }
  /** Browsers hold sound back until someone clicks. */
  async wake() { await this.start(); if (this.context.state !== 'running') await Promise.race([this.context.resume(), new Promise(done => setTimeout(done, 1500))]); return this.context.state === 'running'; }
  setVolumes(volumes) { Object.assign(this.volumes, volumes); if (this.voices) { this.voices.gain.setTargetAtTime(this.quiet ? 0 : this.volumes.voice, this.context.currentTime, 0.03); this.music.gain.setTargetAtTime(this.quiet ? 0 : this.volumes.music, this.context.currentTime, 0.03); } }
  setQuiet(quiet) { this.quiet = quiet; this.setVolumes({}); }
  setReturning(on) { this.backTap?.port.postMessage({ on }); }
  person(id) { if (!this.people.has(id)) this.people.set(id, { volume: 1, x: 0, z: 0, zone: 'main', muted: false }); return this.people.get(id); }

  /** Somebody's voice: a track of a direct line, or a node that plays what came through the server. */
  voice(id, track) {
    const c = this.context, p = this.person(id), node = !(track instanceof MediaStreamTrack);
    if (p.voice?.source === track) return;
    p.voice?.stop();
    p.early = null;
    if (!this.ready) { p.early = track; this.start().catch(() => {}); return; }      // someone was connected before the sound was: start() comes back for them
    const stream = !node && new MediaStream([track]), pull = !node && new Audio();
    if (pull) { pull.srcObject = stream; pull.muted = true; pull.play().catch(() => {}); }      // without a player attached, Chromium leaves a remote track silent
    const from = node ? track : c.createMediaStreamSource(stream), level = c.createAnalyser(), wall = c.createBiquadFilter(), place = c.createPanner(), gain = c.createGain();
    level.fftSize = 8192;
    wall.type = 'lowpass'; wall.frequency.value = 20000; wall.Q.value = 0.3;
    place.panningModel = 'HRTF'; place.distanceModel = 'inverse'; place.refDistance = 1.8; place.rolloffFactor = 1.1;
    from.connect(level); from.connect(gain).connect(wall).connect(place).connect(this.voices); from.connect(this.back);
    p.voice = { source: track, level, wall, place, gain, stop: () => { if (pull) pull.srcObject = null; for (const n of [from, gain, wall, place]) n.disconnect(); p.voice = null; } };
    this.placeOne(p);
  }
  /** What plays packets as they come in. */
  player(options) {
    const node = new AudioWorkletNode(this.context, 'soul-player', { numberOfInputs: 0, outputChannelCount: [2], processorOptions: options }), player = { node, clock: new SongClock(), level: 0, held: 0, gaps: 0, waiting: [], last: performance.now() };
    node.port.onmessage = ({ data }) => { player.clock.played(data.frame, data.at); player.level = data.level; player.held = data.delay; player.gaps = data.gaps; };
    return player;
  }
  put(player, piece) {
    const put = (at, sound) => player.node.port.postMessage({ at, sound }, [sound.buffer]);
    player.last = performance.now();
    if (piece.kind === KIND.plain) return put(piece.at, fromPlain(piece.body));
    if (!player.decoder) {
      const decoder = player.decoder = new AudioDecoder({ output: data => {
        const at = player.waiting.shift();
        if (at !== undefined && player.decoder === decoder) {
          const n = data.numberOfFrames, sound = new Float32Array(n * 2), one = new Float32Array(n), channels = Math.min(2, data.numberOfChannels);
          for (let ch = 0; ch < 2; ++ch) { data.copyTo(one, { planeIndex: Math.min(ch, channels - 1), format: 'f32-planar' }); for (let i = 0; i < n; ++i) sound[i * 2 + ch] = one[i]; }
          put(at - OPUS_LATE, sound);
        }
        data.close();
      }, error: () => { player.decoder = null; player.waiting = []; } });
      decoder.configure({ codec: 'opus', sampleRate: RATE, numberOfChannels: 2 });
    }
    player.waiting.push(piece.at);
    player.decoder.decode(new EncodedAudioChunk({ type: 'key', timestamp: piece.at / RATE * 1e6, data: piece.body }));
    return undefined;
  }
  stopPlayer({ node, decoder }) { node.port.onmessage = null; node.disconnect(); if (decoder?.state === 'configured') decoder.close(); }
  /** One packet of someone's music. */
  packet(id, buffer) {
    const p = this.person(id), piece = unpack(buffer);
    if (!piece || !this.ready) return;
    if (!p.player) {
      p.player = this.player({ delay: this.delay }); const { node } = p.player, gain = p.player.gain = this.context.createGain();
      gain.gain.value = p.muted ? 0 : p.musicVolume ?? 1;
      node.connect(gain).connect(this.music); node.connect(this.back);
      if (this.steady) node.port.postMessage({ steady: true });
    }
    p.player.clock.packet(piece.at, piece.seconds, piece.beats, piece.bpm, piece.playing);
    p.player.song = { seconds: piece.seconds, beats: piece.beats, bpm: piece.bpm, playing: piece.playing };
    this.put(p.player, piece);
  }
  /** One packet of someone's voice that came through the server. */
  speech(id, buffer) {
    const p = this.person(id), piece = unpack(buffer);
    if (!piece || !this.ready) return;
    const one = p.speech ??= this.player({ delay: 0.12, settle: 0 });
    if (p.voice?.source !== one.node) this.voice(id, one.node);
    if (performance.now() - one.last > 300) one.node.port.postMessage({ reset: true });      // they stopped talking, and now they're starting again
    this.put(one, piece);
  }
  /** Puts an instrument in somebody's hands, or takes it away. Your own isn't sent back to your DAW, like your own voice. */
  setBand(id, band, own = false) {
    const p = this.person(id), was = p.band; if (!band) { if (was) { p.band = null; was.node.port.postMessage({ list: [[0, HUSH, 0]] }); setTimeout(() => { was.node.port.postMessage({ end: true }); was.node.port.onmessage = null; was.node.disconnect(); was.gain.disconnect(); was.side.disconnect(); }, 400); } return null; }
    if (was?.kind === band.kind) { if (was.sound !== band.sound) { was.sound = band.sound; was.node.port.postMessage({ sound: band.sound }); } return was; } if (was) this.setBand(id, null); if (!this.ready) return null;
    const c = this.context, node = new AudioWorkletNode(c, 'soul-instrument', { numberOfInputs: 0, outputChannelCount: [2], processorOptions: band }), gain = c.createGain(), side = c.createStereoPanner(); gain.gain.value = 0.9; node.connect(gain).connect(side).connect(this.music); if (!own) node.connect(this.back);
    p.band = { ...band, node, gain, side, own, level: 0, late: null }; const b = p.band; node.port.onmessage = ({ data }) => { b.level = data; }; this.placeOne(p); return b;
  }
  /** Notes to play now (your own), or as they were played by somebody else: their clock, a little later, so that an uneven line doesn't spoil the rhythm. */
  notes(id, list, at) {
    const b = this.people.get(id)?.band; if (!b) return; if (at === undefined) return b.node.port.postMessage({ list: list.map(([note, vel, string, late]) => [late ? Math.round((this.context.currentTime + late / 1000) * RATE) : 0, note, vel, string]) });
    const now = this.context.currentTime * 1000, off = now - at; if (b.late === null || off < b.late || off > b.late + 1500) b.late = off; else b.late += (off - b.late) * 0.004;
    b.node.port.postMessage({ list: list.map(([ms, ...e]) => [Math.max(0, Math.round((ms + b.late + 45) / 1000 * RATE)), ...e]) }); return undefined;
  }
  stopMusic(id) { const p = this.people.get(id); if (!p?.player) return; p.player.gain.disconnect(); this.stopPlayer(p.player); p.player = null; }
  forget(id) { const p = this.people.get(id); p?.voice?.stop(); if (p?.speech) { this.stopPlayer(p.speech); p.speech = null; } if (this.people.has(id)) this.setBand(id, null); this.stopMusic(id); this.people.delete(id); }
  setPerson(id, { volume, music, muted }) { const p = this.person(id); if (volume !== undefined) p.volume = volume; if (music !== undefined) p.musicVolume = music; if (muted !== undefined) p.muted = muted; if (p.player) p.player.gain.gain.setTargetAtTime(p.muted ? 0 : p.musicVolume ?? 1, this.context.currentTime, 0.03); this.placeOne(p); }
  setDelay(seconds) { this.delay = seconds; for (const p of this.people.values()) p.player?.node.port.postMessage({ delay: seconds }); }

  place(id, x, z, zone) { const p = this.person(id); p.x = x; p.z = z; p.zone = zone; this.placeOne(p); }
  listener(at) { this.me = at; if (!this.context) return; for (const p of this.people.values()) this.placeOne(p); }
  /** Whoever is on stage comes from the club's own speakers: near, wherever you are. */
  star(id, on) { const p = this.person(id); p.star = on; this.placeOne(p); }
  placeOne(p) {
    if (!p.voice && !p.band) return;
    const { x, z, a, zone } = this.me, now = this.context.currentTime, apart = p.zone !== zone, dx = p.x - x, dz = p.z - z;
    // An instrument fills a studio, and carries across a big room.
    if (p.band) { const far = Math.hypot(dx, dz), across = -dx * Math.cos(a) + dz * Math.sin(a); p.band.gain.gain.setTargetAtTime(p.muted ? 0 : (p.musicVolume ?? 1) * 0.9 * (p.band.own || !this.spatial ? 1 : (apart ? 0.35 : 1) / (1 + Math.max(0, far - 3) * 0.09)), now, 0.05); p.band.side.pan.setTargetAtTime(p.band.own || !this.spatial ? 0 : Math.max(-0.6, Math.min(0.6, across / 6)), now, 0.08); }
    if (!p.voice) return;
    // Turned so that ahead of you is ahead in the headphones.
    const ahead = dx * Math.sin(a) + dz * Math.cos(a), right = -dx * Math.cos(a) + dz * Math.sin(a), at = this.spatial && !p.star ? [right, 0, -ahead] : [0, 0, -1];
    [p.voice.place.positionX, p.voice.place.positionY, p.voice.place.positionZ].forEach((axis, i) => axis.setTargetAtTime(at[i], now, 0.05));
    // Through the glass of a booth you hear people dimly, as you would.
    p.voice.wall.frequency.setTargetAtTime(this.spatial && apart ? 900 : 20000, now, 0.08);
    p.voice.gain.gain.setTargetAtTime(p.muted ? 0 : p.volume * (this.spatial && apart ? 0.35 : 1), now, 0.05);
  }
  /** The shape of everybody's mouth now, [open, round, wide], for whoever's talking or has only just stopped. */
  mouths(own, me) {
    const now = performance.now(), gone = Math.min(0.2, (now - (this.looked ?? now)) / 1000); this.looked = now; const out = {};
    const look = (id, analyser, keep) => { analyser.getFloatTimeDomainData(RECENT); const m = keep.mouth ??= new Mouth(this.context.sampleRate), shape = m.hear(RECENT, gone), still = shape[0] < 0.01 && shape[2] < 0.01; if (!still || keep.moving) out[id] = still ? [0, 0, 0] : shape.map(v => Math.round(v * 100) / 100); keep.moving = !still; };
    for (const [id, p] of this.people) if (p.voice) look(id, p.voice.level, p.voice); else if (p.moving) { out[id] = [0, 0, 0]; p.moving = false; }
    if (own) look(me, own, own); return out;
  }
  levels() {
    const out = {};
    for (const [id, p] of this.people) {
      let voice = 0;
      if (p.voice) voice = loudest(p.voice.level);
      if (p.player && performance.now() - p.player.last > 4000) this.stopMusic(id);
      out[id] = { voice, music: Math.max(p.player?.level ?? 0, (p.band?.level ?? 0) * 0.5), band: p.band?.level ?? 0, held: p.player?.held ?? 0, gaps: p.player?.gaps ?? 0, song: p.player?.song };
    }
    return out;
  }
}
