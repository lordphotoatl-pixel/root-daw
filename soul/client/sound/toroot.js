// Hands recordings and beats to Root on this computer, where each one lands on a track of its own, at its place in the song.
// Only what the person at this computer asks for goes there, or, with the switch in Settings on, what they've just recorded themselves.
import { RATE } from './playbuffer.js';
import { wavFile } from './take.js';
import { beatFile } from './jam.js';
import { cleanBeat } from '../play/beat.js';

const PART = { drums: 'Drums', bass: 'Bass', piano: 'Keys', synth: 'Synth', guitar: 'Guitar' }, KEYS = ['C', 'C#', 'D', 'D#', 'E', 'F', 'F#', 'G', 'G#', 'A', 'A#', 'B'];
/** What a file's mark is kept under. A take is the same one before and after it's on the server. */
export const markOf = f => f.meta?.take ? `${f.meta.take}/${f.name}` : f.id;
const bare = name => name.replace(/\.\w+$/, '');
/** Root gets WAV and MIDI. Anything else is opened here first. */
async function readable(blob, name) {
  const kind = name.split('.').pop().toLowerCase(); if (kind === 'mid' || kind === 'midi') return [blob, 'mid']; if (kind === 'wav') return [blob, 'wav'];
  const sound = await new OfflineAudioContext(1, 1, RATE).decodeAudioData(await blob.arrayBuffer()).catch(() => { throw new Error(`${name} isn’t a sound that Root can use.`); }), channels = Math.min(2, sound.numberOfChannels), sides = [...Array(channels).keys()].map(c => sound.getChannelData(c)), all = new Float32Array(sound.length * channels);
  for (let i = 0; i < sound.length; ++i) for (let c = 0; c < channels; ++c) all[i * channels + c] = sides[c][i];
  return [new Blob([wavFile([all], channels, { description: name })]), 'wav'];
}

export class ToRoot {
  constructor(core) { this.core = core; this.waiting = new Map(); this.looks = 0; }
  mark(keys, how) { const { core } = this; core.set({ toRoot: { ...core.state.toRoot, ...Object.fromEntries(keys.map(k => [k, how])) } }); }
  /** parts: { name, blob, start, kind, mark }. `start` is there when it was recorded to a song, and is its place in that song. The files go first and the list last, so Root sees all of it or nothing. */
  async send({ name, bpm, key, parts }) {
    const { bridge } = this.core, id = crypto.randomUUID().replaceAll('-', ''), keys = parts.map(p => p.mark).filter(Boolean), list = []; if (!bridge) throw new Error('This needs the Soul app.');
    this.mark(keys, 'sending');
    try {
      for (const [i, p] of parts.entries()) {
        const [blob, kind] = await readable(p.blob, p.name), file = `${i + 1} ${bare(p.name).normalize('NFKD').replace(/[^\w -]/g, '').trim().slice(0, 50)}`.trim() + `.${kind}`, res = await fetch(`to-root?${new URLSearchParams({ send: id, name: file }).toString().replaceAll('+', '%20')}`, { method: 'POST', body: blob });
        if (!res.ok) throw new Error((await res.json().catch(() => ({}))).error ?? 'Root’s folder couldn’t be reached. Update the Soul app and try again.');
        list.push({ file, name: bare(p.name), start: p.start ?? 0, ...(p.kind && { kind: p.kind }) });
      }
      await bridge.ask('toRoot', { send: id, what: { name: bare(name), ...(bpm && { bpm }), ...(key && { key }), ...(parts.some(p => p.start !== undefined) && { inSong: true }), parts: list } });
    } catch (error) { this.mark(keys, null); throw error; }
    this.mark(keys, 'waiting'); this.waiting.set(id, { name: bare(name), keys, tracks: list.length, since: Date.now() }); this.watch(); return { id };
  }
  /** Root takes a send's folder away once it has it. */
  watch() {
    if (this.timer || !this.waiting.size) return;
    const longest = Date.now() - Math.max(...[...this.waiting.values()].map(w => w.since));
    this.timer = setTimeout(async () => { await this.look().catch(() => {}); this.timer = null; this.watch(); }, longest < 60000 ? 700 : 5000);
  }
  async look() {
    const { core } = this, all = await core.bridge.ask('inRoot', { sends: [...this.waiting.keys()] });
    for (const [id, how] of Object.entries(all)) {
      const one = this.waiting.get(id); if (!one) continue;
      if (how === 'waiting') { if (!one.said && Date.now() - one.since > 4000) { one.said = true; core.tell(`${one.name} is ready for Root. It goes in as soon as Root is open.`); } continue; }
      this.waiting.delete(id); if (how === 'in') { this.mark(one.keys, 'in'); core.tell(`${one.name} is in Root${one.tracks > 1 ? `, on ${one.tracks} tracks` : ''}`); } else { this.mark(one.keys, null); core.tell(`${one.name}: ${how}`, 'bad'); }
    }
  }
  /** Files on the studio's desk, all in one go: they line up with each other in Root. */
  async files(ids, name) {
    const { state, api } = this.core, all = ids.map(id => state.desk?.files.find(f => f.id === id)).filter(Boolean); if (!all.length) throw new Error('That file isn’t here any more.');
    const parts = []; for (const f of all) parts.push({ name: f.name, blob: await api.file(`/studios/${state.room.studio.id}/files/${f.id}`), start: f.meta.startSeconds, mark: markOf(f) });
    return this.send({ name: name || all[0].name, bpm: all.find(f => f.meta.bpm)?.meta.bpm, parts });
  }
  /** What this person has just recorded, if they've said so in Settings. */
  own(one, kind) { if (this.core.state.settings.toRoot && this.core.bridge) this.send({ name: one.name, bpm: one.meta.bpm, parts: [{ name: one.name, blob: new Blob([one.file]), start: one.meta.startSeconds, kind, mark: markOf(one) }] }).catch(error => this.core.tell(`${bare(one.name)} didn’t go to Root: ${error.message}`, 'bad')); }
  /** The beat on the desks, every part on a track of its own. */
  async beat(name) {
    const { jam, me } = this.core.state, beat = cleanBeat(jam), playing = beat?.parts.filter(p => p.notes.length && !p.mute) ?? []; if (!playing.length) throw new Error('There’s nothing in it yet.');
    const title = (name || jam.name || 'Untitled beat').trim(), seen = {}, parts = [];
    for (const p of playing) { const n = seen[p.kind] = (seen[p.kind] ?? 0) + 1, { wav } = await beatFile(this.core.mixer.worklet, { ...beat, parts: [p] }, title, me.name); parts.push({ name: `${PART[p.kind] ?? p.kind}${n > 1 ? ` ${n}` : ''}.wav`, blob: new Blob([wav]), kind: p.kind === 'drums' ? 'drums' : 'instrument' }); }
    return this.send({ name: title, bpm: beat.bpm, key: `${KEYS[beat.key]} ${beat.mode}`, parts });
  }
}
