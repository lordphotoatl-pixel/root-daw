// Premieres as this computer hears them. Every computer has the track before it starts and plays it by the shared clock; listening again later is only for oneself.
import { Record } from './record.js';

const EARLY = 90000;
/** Where a premiere is, in seconds, at a moment of the server's clock. Below nothing it hasn't started. */
export const secondOf = (p, now) => (now - p.start) / 1000;
export const isOn = (p, now) => !!p && now >= p.start && now < p.start + p.seconds * 1000;
export const premiereBeat = (p, now) => p?.bpm && isOn(p, now) ? (secondOf(p, now) - (p.first ?? 0)) * p.bpm / 60 : undefined;

export class PremiereSound {
  constructor(core) { this.core = core; this.main = null; this.again = null; }
  get now() { return Date.now() + this.core.offset; }
  get state() { return this.core.state.premiere; }
  set(more) { this.core.set({ premiere: { next: null, words: [], loading: null, over: null, ...this.state, ...more } }); }
  heard(m) {
    const { core } = this, next = this.state?.next;
    if (m.what === 'all') { if (!core.state.room) return; if (this.main && this.main.of !== m.next?.id) this.hush(); this.set({ next: m.next, words: m.words, ...(m.next && isOn(m.next, this.now) && { over: null }) }); if (core.state.premieres) this.list(); return; }
    if (m.what === 'over') { this.set({ over: { id: m.id, title: m.title, by: m.by, heard: m.heard } }); return; }
    if (m.what === 'said') { if (next?.id === m.id) this.set({ words: [...this.state.words, m.word] }); core.emit('stage', { feel: 'word', by: m.word.by.id, text: m.word.text }); return; }
    if (m.what === 'unsaid') { if (this.state) this.set({ words: this.state.words.filter(w => w.id !== m.word) }); return; }
    if (m.what === 'feel') { core.emit('stage', { feel: m.kind, by: m.by }); return; }
    const when = new Date(m.start - core.offset).toLocaleTimeString([], { hour: 'numeric', minute: '2-digit' });
    if (m.what === 'soon') core.emit('stage', { bell: m.mine ? `Your premiere of ${m.title} starts in a minute` : `${m.by.name}’s premiere of ${m.title} starts in a minute` });
    if (m.what === 'set') core.emit('stage', { bell: `${m.by.name} premieres ${m.title} in the Listening Lounge at ${when}` }); if (m.what === 'word') core.tell(`${m.by.name} left a comment on ${m.title}`);
  }
  async list() { const { soon, past } = await this.core.api.get('/music/premieres'); this.core.set({ premieres: { soon, past } }); }
  /** Brings the track in before it starts, and draws its line when it's here. */
  tick() {
    const p = this.state?.next, { core } = this; if (!p || !core.state.room || p.start - this.now > EARLY || this.now > p.start + p.seconds * 1000) { if (this.main) this.hush(); return; } if (this.failed === p.id || !core.mixer.ready) return;
    if (!this.main) {
      const one = this.main = new Record(core); one.of = p.id; this.set({ loading: 0 }); one.load(p.track, p.title, part => { if (this.main === one && part - (this.state.loading ?? 0) > 0.05) this.set({ loading: part }); }).then(() => { if (this.main !== one) return; this.set({ loading: null }); one.line(p.start, 0, true); }, error => { if (this.main !== one) return; this.failed = p.id; this.main = null; one.stop(); this.set({ loading: null }); core.tell(error.message, 'bad'); }); if (this.again) this.pause(); return;
    }
    // The clocks of a computer and its sound drift apart, so the line is drawn again now and then.
    if (this.main.has && performance.now() - (this.drew ?? 0) > 5000) { this.drew = performance.now(); if (this.now > p.start) this.main.line(p.start, 0, true, false); }
  }
  get level() { return Math.max(this.main?.at.level ?? 0, this.core.state.again?.playing ? this.again?.at.level ?? 0 : 0); }
  hush() { this.main?.stop(); this.main = null; if (this.state?.loading !== null) this.set({ loading: null }); }
  leave() { this.hush(); this.shut(); this.failed = null; }

  // Listening again, by oneself --------------------------------------------------------------------------------------
  async open(id) { const p = await this.core.api.get(`/music/premieres/${id}`); this.shut(); this.core.set({ again: { ...p, pos: 0, at: 0, playing: false, loading: 0 } }); await this.core.mixer.wake(); const one = this.again = new Record(this.core); try { await one.load(p.track, p.title, part => { const a = this.core.state.again; if (this.again === one && part - (a?.loading ?? 0) > 0.05) this.put({ loading: part }); }); } catch (error) { if (this.again === one) { this.shut(); throw error; } return; } if (this.again !== one) return; this.put({ loading: null }); this.play(true); }
  put(more) { if (this.core.state.again) this.core.set({ again: { ...this.core.state.again, ...more } }); }
  get place() { const a = this.core.state.again; return a ? Math.min(a.seconds, a.playing ? a.pos + (this.now - a.at) / 1000 : a.pos) : 0; }
  play(on, pos = this.place) { const a = this.core.state.again; if (!a || a.loading !== null && on) return; if (on && isOn(this.state?.next, this.now)) { this.core.tell('A premiere is on. Listen again afterwards.'); return; } if (pos >= a.seconds - 0.05) pos = on ? 0 : a.seconds; const at = this.now; this.put({ playing: on, pos, at }); this.again?.line(at, pos, on); clearTimeout(this.ends); if (on) this.ends = setTimeout(() => this.pause(a.seconds), (a.seconds - pos) * 1000); }
  pause(pos) { if (this.core.state.again?.playing) this.play(false, pos); }
  shut() { clearTimeout(this.ends); this.again?.stop(); this.again = null; if (this.core.state.again) this.core.set({ again: null }); }

  async do(m) {
    const { core } = this, { api } = core; if (m.do === 'feel' || m.do === 'say') { const p = this.state?.next; if (p) core.say({ t: 'premiere', do: m.do, id: p.id, kind: m.kind, text: m.text }); return undefined; }
    if (m.do === 'list') return this.list(); if (m.do === 'unlist') { core.set({ premieres: null }); return undefined; }
    if (m.do === 'set') { const p = await api.post('/music/premieres', m.about); await this.list(); return p; }
    if (m.do === 'bell') { await api.post(`/music/premieres/${m.id}/bell`, { on: m.on }); return this.list(); }
    if (m.do === 'away') { await api.call('DELETE', `/music/premieres/${m.id}`, {}); if (core.state.again?.id === m.id) this.shut(); return this.list(); }
    if (m.do === 'open') return this.open(m.id); if (m.do === 'shut') return this.shut(); if (m.do === 'play') return this.play(m.on, m.pos); if (m.do === 'seek') return this.play(core.state.again?.playing ?? false, Math.max(0, m.pos));
    const a = core.state.again; if (m.do === 'word' && a) { const w = await api.post(`/music/premieres/${a.id}/words`, { sec: m.sec, text: m.text }); this.put({ said: [...core.state.again.said, w].sort((x, y) => x.sec - y.sec) }); }
    if (m.do === 'unword') { const id = a?.id ?? this.state?.next?.id; await api.call('DELETE', `/music/premieres/${id}/words/${m.word}`, {}); this.put({ said: core.state.again?.said.filter(w => w.id !== m.word) }); } return undefined;
  }
}
