// The music of a game in the arcade: a beat made for Soul or a few seconds of a song, at the same moment for everybody at the table.
// It's this computer's own copy on the way to the headphones. It has nothing to do with the mixer's channels, the plug-in or the bridge.
import { BeatSound } from './jam.js';
import { Record, opened } from './record.js';

/** A song that's only known by a name the game made up for it. */
export class Clip extends Record {
  async load(clip) { const { core } = this; await core.mixer.start(); if (!this.build()) throw new Error('Sound isn’t on yet.'); this.id = clip; const one = await opened(core.mixer.context, await core.api.file(`/games/clip/${clip}`), 'This song'); if (this.id === clip && this.node) { this.node.port.postMessage({ sound: one.sound }); this.has = true; } }
}

export class PartySound {
  constructor(core, make = { Beat: BeatSound, Clip }) { this.core = core; this.make = make; this.may = false; this.on = true; this.now = null; this.one = null; this.timer = null; }
  get clock() { return Date.now() + this.core.offset; }
  /** What the table wants to be heard. */
  get wanted() { const t = this.core.state.games?.table, s = t?.view.sound; return this.may && this.on && s && t.view.phase === 'on' && !(s.seconds && this.clock > s.start + s.seconds * 1000) ? { ...s, id: `${t.id} ${s.id}` } : null; }
  /** After a click in the game, and never before one. */
  async allow() { if (this.may) return; this.may = true; await this.core.mixer.wake().catch(() => false); this.sync(); }
  turn(on) { this.on = on; if (on) this.may = true; this.sync(); }
  /** The sample of Flip It, round and round for whoever wants to hear it, and only while it's being worked with. */
  hear() { const { jam, state } = this.core, sample = state.games?.table?.view.sample; if (sample) jam.hear(sample, state.hearing === 'sample' ? null : 'sample'); }
  sync() {
    if (this.core.state.hearing === 'sample' && this.core.state.games?.table?.view.stage !== 'make') this.core.jam.hear(null);
    const want = this.wanted; if ((want?.id ?? null) === this.now) return; this.silence(); if (!want || !this.core.mixer.ready) return; this.now = want.id; const { make, core } = this;
    if (want.beat) { const one = this.one = new make.Beat(core.mixer, () => this.clock); one.set({ ...want.beat, parts: want.beat.parts.map((p, i) => ({ ...p, id: String(i) })), playing: true, epoch: want.start }); this.timer = setInterval(() => { if (want.seconds && this.clock > want.start + want.seconds * 1000) this.silence(want.id); else one.tick(); }, 50); return; }
    const one = this.one = new make.Clip(core, 0.8); one.load(want.clip).then(() => { if (this.one !== one || this.now !== want.id) return; one.line(want.start, want.from ?? 0, true); one.cut(want.start + want.seconds * 1000); }, error => { if (this.one === one && error.status !== 404) core.tell(error.message, 'bad'); });
  }
  /** Stops and lets go of everything. `done` keeps in mind what was played, so it doesn't begin again. */
  silence(done = null) { clearInterval(this.timer); this.timer = null; this.one?.stop(); this.one = null; this.now = done; }
  leave() { this.silence(); this.may = false; }
}
