// Beats as this computer hears them: the jam in the Beat Room, played by everybody's own copy against the server's clock, and a kept beat somebody wants to listen to.
import { midiSong } from './instruments.js';
import { RATE } from './playbuffer.js';
import { wavFile } from './take.js';
import { change, eventsOf, noteOf, roundOf, stepAt, swung } from '../play/beat.js';

const SOON = 0.25, HIDDEN = 1.5, { max, min, round, abs } = Math, loud = p => p.mute ? 0 : 0.75 * p.level ** 1.6;

/** Plays a beat against a clock. Notes are worked out a little ahead and handed to the sound thread, which plays them on the exact sample. */
export class BeatSound {
  /** now: the moment on the clock the beat goes by, in ms. */
  constructor(mixer, now) { this.mixer = mixer; this.now = now; this.parts = new Map(); this.upTo = 0; this.beat = null; this.click = false; }
  /** Takes on how the beat is now. Notes that were handed on already still sound. */
  set(beat) {
    const was = this.beat; this.beat = beat; if (!beat?.playing || !was?.playing || was.epoch !== beat.epoch && beat.fresh !== was.fresh) { this.upTo = beat?.playing ? stepAt(beat, this.now()) : 0; if (was?.playing) this.hush(); }
    const { mixer } = this; if (!mixer.ready) return; const c = mixer.context; if (!this.out && beat) { this.out = c.createGain(); this.out.connect(mixer.music); if (!this.alone) this.out.connect(mixer.back); }
    for (const [id, p] of this.parts) { const one = beat?.parts.find(q => q.id === id); if (!one || one.kind !== p.kind) { p.node.port.postMessage({ end: true }); p.node.disconnect(); p.gain.disconnect(); this.parts.delete(id); } }
    for (const one of beat?.parts ?? []) {
      let p = this.parts.get(one.id); if (!p) { const node = new AudioWorkletNode(c, 'soul-instrument', { numberOfInputs: 0, outputChannelCount: [2], processorOptions: { kind: one.kind, sound: one.sound } }), gain = c.createGain(); gain.gain.value = loud(one); node.connect(gain).connect(this.out); this.parts.set(one.id, p = { node, gain, kind: one.kind, sound: one.sound, level: 0 }); node.port.onmessage = ({ data }) => { p.level = data; }; }
      if (p.sound !== one.sound) { p.sound = one.sound; p.node.port.postMessage({ sound: one.sound }); } p.gain.gain.setTargetAtTime(loud(one), c.currentTime, 0.02);
    }
  }
  hush() { for (const p of this.parts.values()) p.node.port.postMessage({ clear: true }); }
  stop() { this.hush(); const { parts, out } = this; this.parts = new Map(); this.out = null; this.beat = null; this.upTo = 0; setTimeout(() => { for (const p of parts.values()) { p.node.port.onmessage = null; p.node.port.postMessage({ end: true }); p.node.disconnect(); p.gain.disconnect(); } out?.disconnect(); }, 300); }
  /** The clock of the sound card against the beat's. It's read in jumps, so it's followed slowly: a note may be late, but never uneven. */
  get lead() { const c = this.mixer.context, off = c.currentTime - this.now() / 1000; if (this.off === undefined || abs(off - this.off) > 0.08) this.off = off; else this.off += (off - this.off) * 0.03; return this.off; }
  frame(step) { const { beat } = this; return max(1, round(((beat.epoch + step * 15000 / beat.bpm) / 1000 + this.off) * RATE)); }
  tick() {
    const { beat } = this; if (!beat || !this.mixer.ready) return; if (beat.parts.length !== this.parts.size) this.set(beat); if (!beat.playing) return; void this.lead;
    const to = stepAt(beat, this.now() + 1000 * (document.hidden ? HIDDEN : SOON)), from = this.upTo; if (to <= from) return; this.upTo = to;
    for (const one of beat.parts) { const list = eventsOf(beat, one, from, to).map(([at, note, vel]) => [this.frame(at), note, vel]); if (list.length) this.parts.get(one.id)?.node.port.postMessage({ list }); }
    if (this.click) for (let n = Math.ceil(from / 4); n * 4 < to; ++n) this.tock(this.frame(n * 4) / RATE, n % 4 === 0);
  }
  tock(at, first) { const c = this.mixer.context, o = c.createOscillator(), g = c.createGain(); at = max(c.currentTime, at); o.frequency.value = first ? 1650 : 1100; g.gain.setValueAtTime(0.0001, at); g.gain.exponentialRampToValueAtTime(first ? 0.2 : 0.12, at + 0.002); g.gain.exponentialRampToValueAtTime(0.0001, at + 0.05); o.connect(g).connect(this.mixer.out); o.start(at); o.stop(at + 0.06); }
  /** One note now, for whoever is trying something out. */
  sound(part, note, vel) { this.parts.get(part)?.node.port.postMessage({ list: [[0, note, vel]] }); }
  levels() { return Object.fromEntries([...this.parts].map(([id, p]) => [id, p.level])); }
}

/** What the page can do at a desk, and what comes back from the server. */
export class JamSound {
  constructor(core) { this.core = core; this.main = new BeatSound(core.mixer, () => Date.now() + core.offset); this.other = new BeatSound(core.mixer, () => performance.now()); this.other.alone = true; this.held = new Map(); this.writing = false; setInterval(() => { this.main.tick(); this.other.tick(); }, 50); }
  get jam() { return this.core.state.jam; }
  show(jam) { this.core.set({ jam }); this.main.set(jam); }
  heard({ t, what, ...m }) {
    const { jam } = this; if (what === 'all') { this.show({ ...m, fresh: m.playing ? m.playing === jam?.playing ? jam.fresh : (jam?.fresh ?? 0) + 1 : jam?.fresh ?? 0 }); return; } if (!jam) return;
    if (what === 'set') this.show({ ...jam, ...m }); else if (what === 'edit') { const { part, ...more } = m; this.show({ ...jam, parts: jam.parts.map(p => p.id === part ? { ...p, ...more } : p) }); }
    else if (what === 'notes') this.put(m.part, m.add, m.del);
  }
  put(id, add, del) { const { jam } = this; this.show({ ...jam, parts: jam.parts.map(p => { if (p.id !== id) return p; const one = { ...p }; change(one, add, del); return one; }) }); }
  leave() { this.key = null; this.held.clear(); this.writing = false; this.main.click = false; this.main.stop(); this.hear(null); this.core.set({ jam: null }); }
  async do({ do: what, ...m }) {
    const { core } = this, say = () => core.say({ t: 'jam', do: what, ...m });
    if (what === 'sit') { this.key = m.key; await core.mixer.wake(); this.main.set(this.jam); say(); } else if (what === 'up') { this.key = null; this.writing = false; this.main.click = false; this.held.clear(); say(); }
    else if (what === 'notes') { this.put(m.part, m.add ?? [], m.del ?? []); say(); } else if (what === 'try') { const p = this.jam?.parts.find(q => q.id === m.part); if (!p) return; const note = noteOf(this.jam, p, m.row); this.main.sound(p.id, note, m.vel ?? 96); if (p.kind !== 'drums') setTimeout(() => this.main.sound(p.id, note, 0), m.ms ?? 220); }
    else if (what === 'hit') this.hit(m); else if (what === 'let') this.letGo(m.row); else if (what === 'write') { this.writing = !!m.on; this.main.click = !!m.click; } else say();
  }
  /** A key that's played along: it's heard at once, and while writing it lands on the closest sixteenth. */
  hit({ part, row, vel = 100 }) {
    const { jam } = this, p = jam?.parts.find(q => q.id === part); if (!p) return; const note = noteOf(jam, p, row), c = this.core.mixer.context, late = 1000 * (c?.outputLatency || c?.baseLatency || 0), at = stepAt(jam, this.main.now() - late); this.letGo(row); this.main.sound(part, note, vel); const one = { part, note, drums: p.kind === 'drums', at, vel }; this.held.set(row, one);
    if (!this.writing || !jam.playing || !p.by || p.by.id !== this.core.state.me.id) return; let step = round(at), best = 9; for (let s = Math.floor(at) - 1; s <= at + 1.5; ++s) if (s >= 0 && abs(swung(s, jam.swing) - at) < best) { best = abs(swung(s, jam.swing) - at); step = s; }
    one.step = step % (p.bars * 16); this.do({ do: 'notes', part, add: [[one.step, row, 1, vel]] });
  }
  letGo(row) {
    const one = this.held.get(row); if (!one) return; this.held.delete(row); if (one.drums) return; this.main.sound(one.part, one.note, 0); if (one.step === undefined || !this.jam?.playing) return;
    const len = min(64, max(1, round(stepAt(this.jam, this.main.now()) - one.at))); if (len > 1) this.do({ do: 'notes', part: one.part, add: [[one.step, row, len, one.vel]] });
  }
  /** Listens to a kept beat, for nobody but whoever asked. The jam goes on for the others, quietly here. */
  async hear(beat, id = null) {
    const { other, core } = this; if (this.hearing) other.stop(); this.hearing = id; if (this.main.out) this.main.out.gain.setTargetAtTime(id ? 0 : 1, core.mixer.context.currentTime, 0.05); if (core.state.hearing !== id) core.set({ hearing: id }); if (!id) return;
    await core.mixer.wake(); if (this.hearing !== id) return; other.off = undefined; other.set({ ...beat, parts: beat.parts.map((p, i) => ({ ...p, id: String(i) })), playing: true, epoch: performance.now() + 120 });
  }
  /** The beat as a sound file, sixteen bars of it, worked out away from everything that's playing. */
  file(beat, name, by) { return beatFile(this.core.mixer.worklet, beat, name, by); }
}
/** Also for a page that has no sound of its own running. */
export async function beatFile(worklet, beat, name, by) {
  const steps = max(256, roundOf(beat)), step = 15 / beat.bpm, seconds = steps * step + 2.5, off = new OfflineAudioContext(2, Math.ceil(seconds * RATE), RATE), all = off.createGain(); await off.audioWorklet.addModule(worklet); const safe = off.createDynamicsCompressor(); safe.threshold.value = -4; safe.ratio.value = 12; safe.attack.value = 0.002; safe.release.value = 0.1; all.connect(safe).connect(off.destination);
  const played = beat.parts.map(p => ({ p, events: eventsOf(beat, p, 0, steps) })); for (const { p, events } of played) { const node = new AudioWorkletNode(off, 'soul-instrument', { numberOfInputs: 0, outputChannelCount: [2], processorOptions: { kind: p.kind, sound: p.sound, list: events.map(([at, note, vel]) => [round(at * step * RATE), note, vel]) } }), gain = off.createGain(); gain.gain.value = loud(p); node.connect(gain).connect(all); }
  const sound = await off.startRendering(), l = sound.getChannelData(0), r = sound.getChannelData(1), both = new Float32Array(l.length * 2); for (let i = 0; i < l.length; ++i) { both[i * 2] = l[i]; both[i * 2 + 1] = r[i]; }
  return { wav: wavFile([both], 2, { description: `${name}, ${beat.bpm} BPM`, by }), midi: midiSong(played.map(({ p, events }) => ({ name: p.kind, drums: p.kind === 'drums', events: events.map(([at, ...e]) => [at * step, ...e]) })), { bpm: beat.bpm, name }), seconds };
}
