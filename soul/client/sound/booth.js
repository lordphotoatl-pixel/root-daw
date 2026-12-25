// The DJ booth as this computer hears it. Whoever's on the decks hears their own hands at once and tells the others where the records are;
// everybody else plays the same records from their own copy, a quarter of a second later, so that an uneven line never breaks a scratch.
import { stroke } from './deck.js';
import { tempoOf, shapeOf } from './tempo.js';
import { RATE } from './playbuffer.js';

const LATE = 0.25, LONGEST = 15 * 60, PUSH = 0.24, SWING = 0.105, { min, max, abs, round, cos, PI } = Math;
export const FRESH = { dj: null, decks: [0, 1].map(() => ({ track: null, playing: false, pos: 0, at: 0, rate: 1, cue: 0 })), mix: { level: [0.85, 0.85], eq: [[0, 0, 0], [0, 0, 0]], cross: 0 }, shapes: [null, null], loading: [null, null] };
/** Where a record is at a moment of the server's clock. */
export const placeOf = (d, at) => d.playing ? min(d.pos + (at - d.at) / 1000 * d.rate, d.track?.seconds ?? Infinity) : d.pos;
/** Both sides are at their loudest in the middle, as on a club's mixer. */
export const crossed = (cross, n) => min(1, cos((n ? min(0, cross) : max(0, cross)) * PI / 2)) ;
/** The beat of whatever is loudest on the decks, for everybody's feet. */
export function boothBeat(booth, at) {
  if (!booth) return undefined; let best = null, most = 0.12;
  booth.decks.forEach((d, n) => { const loud = d.track?.bpm && d.playing && placeOf(d, at) < (d.track.seconds ?? Infinity) - 0.05 ? booth.mix.level[n] * crossed(booth.mix.cross, n) : 0; if (loud > most) { most = loud; best = d; } });
  return best ? (placeOf(best, at) - (best.track.first ?? 0)) * best.track.bpm / 60 : undefined;
}

export class BoothSound {
  constructor(core) { this.core = core; this.parts = null; this.want = [null, null]; this.hands = [null, null]; this.out = [[], []]; this.at = [{ pos: 0, level: 0 }, { pos: 0, level: 0 }]; this.kept = new Map(); }
  get state() { return this.core.state.booth ?? FRESH; }
  get mine() { return !!this.state.dj && this.state.dj.id === this.core.state.me?.id; }
  get now() { return Date.now() + this.core.offset; }
  set(more) { this.core.set({ booth: { ...this.state, ...more } }); }
  say(m) { this.core.say({ t: 'booth', ...m }); }

  // Making sound ---------------------------------------------------------------------------------------------------
  build() {
    if (this.parts) return true; const { mixer } = this.core, c = mixer.context; if (!mixer.ready) return false; const all = c.createGain(); all.connect(mixer.music); all.connect(mixer.back);
    const decks = [0, 1].map(n => {
      const node = new AudioWorkletNode(c, 'soul-turntable', { numberOfInputs: 0, outputChannelCount: [2] }), gain = c.createGain(), bands = [['lowshelf', 180], ['peaking', 1000], ['highshelf', 4200]].map(([type, frequency]) => { const b = c.createBiquadFilter(); b.type = type; b.frequency.value = frequency; if (type === 'peaking') b.Q.value = 0.7; return b; });
      node.connect(bands[0]).connect(bands[1]).connect(bands[2]).connect(gain).connect(all); node.port.onmessage = ({ data }) => { this.at[n] = data; }; return { node, gain, bands };
    });
    this.parts = { all, decks }; this.turn(); return true;
  }
  stop() { const { parts } = this; this.parts = null; this.want = [null, null]; for (const n of [0, 1]) this.drop(n); this.kept.clear(); if (parts) { for (const d of parts.decks) { d.node.port.onmessage = null; d.node.port.postMessage({ sound: null, end: true }); d.node.disconnect(); } parts.all.disconnect(); } this.at = [{ pos: 0, level: 0 }, { pos: 0, level: 0 }]; }
  /** Knobs and faders, moved without a click. */
  turn() {
    if (!this.parts) return; const { mix, dj } = this.state, c = this.core.mixer.context, now = c.currentTime, shut = dj && this.core.state.blocked.some(b => b.id === dj.id);
    this.parts.all.gain.setTargetAtTime(shut ? 0 : 0.9, now, 0.03);
    this.parts.decks.forEach((d, n) => { d.gain.gain.setTargetAtTime(mix.level[n] ** 1.6 * crossed(mix.cross, n), now, 0.008); d.bands.forEach((b, i) => { const v = mix.eq[n][i]; b.gain.setTargetAtTime(v < 0 ? v * 28 : v * 7, now, 0.015); }); });
  }
  /** A moment of the server's clock, as a frame of this computer's sound. */
  frame(at) { return max(1, round((this.core.mixer.context.currentTime + (at - this.now) / 1000 + (this.mine ? 0 : LATE)) * RATE)); }
  points(n, points, fresh) { this.parts?.decks[n].node.port.postMessage({ points, fresh }); }
  /** Draws the line the deck follows from now on. */
  line(n, jump) {
    const d = this.state.decks[n]; if (!this.parts || !d.track) return; const at = this.mine ? this.now : d.at, soon = max(at, this.now - (this.mine ? 0 : LATE * 1000)), frame = this.mine ? 0 : this.frame(soon);
    this.points(n, [[frame, placeOf(d, soon), d.playing ? d.rate : 0, !!jump]], this.mine);
  }
  /** Fetches and opens what's on a deck. Only so much of it is kept. */
  async fetch(n) {
    const { track } = this.state.decks[n], id = track?.id ?? null; if (this.want[n] === id) return; this.want[n] = id; this.drop(n); this.points(n, [], true); this.parts?.decks[n].node.port.postMessage({ sound: null }); const { shapes, loading } = this.state;
    this.set({ shapes: shapes.map((s, i) => i === n ? null : s), loading: loading.map((l, i) => i === n ? id && 0 : l) }); if (!id) return;
    const done = more => { if (this.want[n] === id) this.set({ loading: this.state.loading.map((l, i) => i === n ? null : l), ...more }); };
    try {
      await this.core.mixer.start(); if (!this.build() || this.want[n] !== id) return;
      const other = this.kept.get(id); let one = other;
      if (!one) {
        const blob = await this.core.api.file(`/music/tracks/${id}`, part => { if (this.want[n] === id && part - (this.state.loading[n] ?? 0) > 0.04) this.set({ loading: this.state.loading.map((l, i) => i === n ? part : l) }); });
        const sound = await this.core.mixer.context.decodeAudioData(await blob.arrayBuffer()).catch(() => { throw new Error(`${track.name} can’t be played here.`); }); if (sound.duration > LONGEST) throw new Error('A record holds up to 15 minutes.'); if (this.want[n] !== id) return;
        const left = sound.getChannelData(0), right = sound.numberOfChannels > 1 ? sound.getChannelData(1) : left, small = from => { const to = new Int16Array(from.length); for (let i = 0; i < from.length; ++i) to[i] = max(-32768, min(32767, from[i] * 32767)); return to; };
        one = { sound: [small(left), small(right)], shape: shapeOf([left, right]), seconds: sound.duration };
        if (this.mine && (!track.bpm || !track.seconds)) { const mono = new Float32Array(min(left.length, 150 * RATE)); for (let i = 0; i < mono.length; ++i) mono[i] = (left[i] + right[i]) / 2; this.say({ do: 'know', track: id, seconds: sound.duration, ...(track.bpm ? {} : tempoOf(mono, RATE)) }); }
        this.kept.set(id, one); for (const k of this.kept.keys()) if (this.kept.size > 2 && !this.state.decks.some(d => d.track?.id === k)) this.kept.delete(k);
      }
      this.parts?.decks[n].node.port.postMessage({ sound: one.sound }); done({ shapes: this.state.shapes.map((s, i) => i === n ? one.shape : s) }); this.line(n, true);
    } catch (error) { done({}); if (this.want[n] === id) this.core.tell(error.message, 'bad'); }
  }
  /** The two clocks of a computer drift apart, so now and then the line is drawn again; and a record that ran out stops. */
  tick() {
    const { decks, dj } = this.state; if (!this.parts) { if (decks.some(d => d.track) && this.core.mixer.ready) decks.forEach((d, n) => this.fetch(n)); return; }
    if (performance.now() - (this.drew ?? 0) > 4000) { this.drew = performance.now(); decks.forEach((d, n) => { if (d.playing && !this.hands[n] && !this.spun?.[n]) this.line(n); }); }
    if (dj && this.mine) decks.forEach((d, n) => { if (d.playing && d.track?.seconds && !this.hands[n] && placeOf(d, this.now) >= d.track.seconds) this.move(n, { playing: false, pos: d.cue, jump: true }); });
  }

  // What the server says -------------------------------------------------------------------------------------------
  heard({ t, what, ...m }) {
    if (what === 'all') {
      const was = this.state, mine = this.mine; this.core.set({ booth: { shapes: was.shapes, loading: was.loading, ...m } }); if (mine && !this.mine) for (const n of [0, 1]) this.drop(n);
      if (this.core.mixer.context) this.build(); this.turn(); m.decks.forEach((d, n) => { if (this.want[n] !== (d.track?.id ?? null)) this.fetch(n).catch(() => {}); else if (d.at !== was.decks[n].at || d.playing !== was.decks[n].playing || mine !== this.mine) this.line(n, false); });
    } else if (what === 'deck') { const { deck, jump, ...line } = m; this.set({ decks: this.state.decks.map((d, i) => i === deck ? { ...d, ...line } : d) }); this.line(deck, jump); }
    else if (what === 'mix') { this.set({ mix: m.mix }); this.turn(); }
    else if (what === 'spin') { if (!this.parts) return; const e = m.e, points = e.map(([at, pos], i) => { const next = e[i + 1]; return [this.frame(at), pos, next && next[0] > at ? (next[1] - pos) / (next[0] - at) * 1000 : 0, false]; }), first = this.spun?.[m.deck], from = points[0]; if (first && first[0] < from[0]) points.unshift([first[0], first[1], (from[1] - first[1]) / (from[0] - first[0]) * RATE, false]); (this.spun ??= [])[m.deck] = points.at(-1); clearTimeout(this.rest?.[m.deck]); (this.rest ??= [])[m.deck] = setTimeout(() => { this.spun[m.deck] = null; }, 300); this.points(m.deck, points, false); }
    else if (what === 'ask') this.core.emit('wantsDecks', m.from);
  }

  // Your own hands -------------------------------------------------------------------------------------------------
  /** Something about a deck changes: its new line goes to the sound at once, and to everyone. */
  move(n, more) {
    const d = this.state.decks[n]; if (!d.track || !this.mine) return; const at = this.now, { jump, ...rest } = more, long = d.track.seconds ?? LONGEST, next = { ...d, pos: placeOf(d, at), at, ...rest }; next.pos = max(0, min(long, next.pos));
    this.set({ decks: this.state.decks.map((o, i) => i === n ? next : o) }); this.line(n, jump); this.say({ do: 'deck', deck: n, playing: next.playing, pos: next.pos, at, rate: next.rate, cue: next.cue, jump: !!jump });
  }
  mix(more) { if (!this.mine) return; const mix = { ...this.state.mix, ...more }; this.set({ mix }); this.turn(); this.mixing ??= setTimeout(() => this.settle(), 60); }
  settle() { if (!this.mixing) return; clearTimeout(this.mixing); this.mixing = null; if (this.mine) this.say({ do: 'mix', ...this.state.mix }); }
  /** Matches this deck to the other one: the same speed, and beat on beat. */
  match(n) {
    const d = this.state.decks[n], o = this.state.decks[1 - n]; if (!d.track?.bpm || !o.track?.bpm) return false; let rate = o.track.bpm * o.rate / d.track.bpm; while (rate > 1.42) rate /= 2; while (rate < 0.71) rate *= 2; if (abs(rate - 1) > 0.2) return false;
    let { pos } = { pos: placeOf(d, this.now) }; if (d.playing && o.playing) { const beat = 60 / d.track.bpm, twice = round(rate * d.track.bpm / (o.track.bpm * o.rate) * 2) / 2, theirs = ((placeOf(o, this.now) - (o.track.first ?? 0)) * o.track.bpm / 60 * twice) % 1, ours = ((pos - (d.track.first ?? 0)) / beat) % 1; let off = theirs - ours; off -= round(off); pos += off * beat; }
    this.move(n, { rate, pos }); return true;
  }
  /** One place after another under a hand, to the sound and to everyone. Times are of this computer's sound. */
  hand(n, points) { this.points(n, points, false); const c = this.core.mixer.context.currentTime * RATE, now = this.now; this.out[n].push(...points.map(([frame, pos]) => [now + (frame - c) / RATE * 1000, pos])); this.sending ??= setTimeout(() => this.flush(), 45); }
  flush() { clearTimeout(this.sending); this.sending = null; for (const n of [0, 1]) { const e = this.out[n]; this.out[n] = []; for (let i = 0; i < e.length; i += 75) this.say({ do: 'spin', deck: n, e: e.slice(i, i + 75) }); } }
  placed(n) { return placeOf(this.state.decks[n], this.now); }
  /** Takes hold of the record where it is. The music goes on underneath, so letting go drops it back in time. */
  hold(n) { const d = this.state.decks[n]; if (this.hands[n] || !this.mine || !d.track || !this.parts) return null; const h = this.hands[n] = { from: d.playing ? placeOf(d, this.now) : d.pos, out: false, at: this.core.mixer.context.currentTime, free: 0 }; h.pos = h.from; return h; }
  /** A key goes down: the record is pushed forward. Held, it goes on back and forth in time. */
  scratch(n, down) {
    if (down) { const h = this.hold(n); if (!h) return; h.keys = true; this.push(n, h); const d = this.state.decks[n], each = max(0.09, min(0.2, 15 / ((d.track.bpm ?? 90) * d.rate))); const again = () => { if (this.hands[n] !== h) return; this.push(n, h, min(SWING, each * 0.92)); h.timer = setTimeout(again, each * 1000); }; h.timer = setTimeout(again, 260); }
    else { const h = this.hands[n]; if (!h?.keys) return; clearTimeout(h.timer); if (h.out) this.push(n, h); const wait = max(0, h.free - this.core.mixer.context.currentTime); h.keys = false; h.timer = setTimeout(() => { if (this.hands[n] === h) this.letGo(n); }, wait * 1000 + 15); }
  }
  push(n, h, secs = SWING) { const c = this.core.mixer.context, at = max(c.currentTime + 0.003, h.free), far = h.out ? h.from - h.pos : PUSH; this.hand(n, stroke(at * RATE, h.pos, far, secs, RATE)); h.pos += far; h.out = !h.out; h.free = at + secs; h.at = c.currentTime; }
  /** The record goes where the hand goes: the mouse, a finger or a stick. */
  drag(n, pos) { const h = this.hands[n]; if (!h) return; const now = this.core.mixer.context.currentTime, wide = max(0.008, min(0.06, now - h.at)), to = max(-0.2, pos), speed = max(-9, min(9, (to - h.pos) / wide)); this.hand(n, [[round((now + 0.004) * RATE), h.pos, speed], [round((now + 0.004 + wide) * RATE), h.pos + speed * wide, 0]]); h.pos += speed * wide; h.at = now; }
  /** Lets go. A record that was playing goes on where it would have been; one that wasn't stays where the hand left it, or goes back. */
  letGo(n, stay) { const h = this.hands[n]; if (!h) return; this.flush(); this.drop(n); const d = this.state.decks[n]; if (d.playing) this.move(n, { jump: true }); else this.move(n, { pos: stay ? h.pos : h.from, jump: true }); }
  drop(n) { clearTimeout(this.hands[n]?.timer); this.hands[n] = null; }
  /** What the platters and the hands on them should show: [place, whether a hand's on it, how loud]. */
  look() { const now = this.now - (this.mine ? 0 : LATE * 1000); return this.state.decks.map((d, n) => [this.want[n] && this.at[n].pos !== undefined && this.parts ? this.at[n].pos : placeOf(d, now), !!this.hands[n] || !!this.spun?.[n], this.at[n].level * this.state.mix.level[n] * crossed(this.state.mix.cross, n)]); }
}
