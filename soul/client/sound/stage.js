// What this computer hears from the stage of the Soul Club: the two beats of a round, and the music under whoever is at the mic.
import { Record } from './record.js';

/** Which of the two is on at a moment of the server's clock. */
export const sideAt = (m, now) => !m || m.phase !== 'play' ? null : now >= m.starts[1] ? now < m.starts[1] + m.b.seconds * 1000 ? 'b' : null : now >= m.starts[0] && now < m.starts[0] + m.a.seconds * 1000 ? 'a' : null;
export const backingBeat = (b, now) => b?.bpm && now >= b.start && now < b.start + b.seconds * 1000 ? ((now - b.start) / 1000 - (b.first ?? 0)) * b.bpm / 60 : undefined;

export class StageSound {
  constructor(core) { this.core = core; this.on = new Map(); this.late = 0.18; }
  get now() { return Date.now() + this.core.offset; }
  get state() { return this.core.state.club; }
  heard(m) {
    const { core } = this, { what } = m; if (what === 'all') { if (!core.state.room) return; const was = this.state?.mic.on?.id, star = m.mic.on?.id ?? null; core.set({ club: { mic: m.mic, battle: m.battle, champ: m.champ } }); if (was !== star) { for (const id of [was, star]) if (id) core.mixer.star(id, id === star); core.chooseLines(); } this.tick(); return; }
    if (what === 'clap') { const { club } = core.state; if (club?.mic.on) core.set({ club: { ...club, mic: { ...club.mic, on: { ...club.mic.on, claps: m.claps } } } }); core.emit('stage', { feel: 'clap', by: m.by }); return; }
    if (what === 'done' && m.claps) core.tell(`${m.by.id === core.state.me.id ? 'You got' : `${m.by.name} got`} ${m.claps} ${m.claps === 1 ? 'clap' : 'claps'}`); if (what === 'missed') core.tell('Your turn at the mic went by. Put yourself on the list again whenever you like.'); if (what === 'off') core.tell(m.why);
  }
  /** What should be sounding: each with its key, its track, when it starts, from where, and when it ends. */
  get wanted() {
    const { club } = this.core.state, out = [], shut = id => this.core.state.blocked.some(b => b.id === id); if (!club) return out; const { on } = club.mic, m = club.battle?.match;
    if (on?.backing && !shut(on.id)) out.push({ key: `u ${on.backing.start}`, track: on.backing.track, name: on.backing.name, start: on.backing.start + (on.id === this.core.state.me.id ? 0 : this.late * 1000), from: 0, seconds: on.backing.seconds, level: 0.55 });
    if (m?.phase === 'play') for (const [i, side] of ['a', 'b'].entries()) out.push({ key: `${m.id} ${side}`, track: m[side].track, name: `Beat ${side.toUpperCase()}`, start: m.starts[i], from: m[side].from, seconds: m[side].seconds, level: 0.9 }); return out;
  }
  tick() {
    const { core } = this, wanted = this.wanted; for (const [key, one] of this.on) if (!wanted.some(w => w.key === key)) { one.stop(); this.on.delete(key); } if (!wanted.length || !core.mixer.ready) return; if (core.state.club.mic.on) this.measure();
    for (const w of wanted) {
      let one = this.on.get(w.key); const line = again => { const place = w.start; if (this.now > w.start + w.seconds * 1000) return; one.line(place, w.from, true, !again); one.cut(w.start + w.seconds * 1000); one.drawn = { at: performance.now(), start: w.start }; };
      if (!one) { one = new Record(core, w.level); this.on.set(w.key, one); one.load(w.track, w.name).then(() => { if (this.on.get(w.key) === one) line(); }, error => { if (this.on.get(w.key) === one) core.tell(error.message, 'bad'); }); }
      else if (one.has && one.drawn && (performance.now() - one.drawn.at > 5000 || Math.abs(one.drawn.start - w.start) > 25) && this.now > w.start) line(true);
    }
  }
  /** A voice needs a moment to get here, so the music under it waits just as long. */
  async measure() {
    const { on } = this.state.mic; if (!on || on.id === this.core.state.me.id || performance.now() - (this.looked ?? 0) < 3000) return; this.looked = performance.now(); const late = await this.core.mesh.lateness(on.id); if (late === null) return; const next = Math.round((this.late * 0.7 + late * 0.3) * 1000) / 1000; if (Math.abs(next - this.late) > 0.01) this.late = next;
  }
  get level() { let most = 0; for (const one of this.on.values()) most = Math.max(most, one.at.level); return most; }
  leave() { for (const one of this.on.values()) one.stop(); this.on.clear(); this.late = 0.18; }
  do(m) { const { do: what, ...more } = m; this.core.say({ t: 'club', do: what, ...more }); }
}
