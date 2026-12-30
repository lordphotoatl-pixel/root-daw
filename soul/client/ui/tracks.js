// Picking one track of your own for something everybody hears: from this computer, from your crate or your studios' files, or a beat you kept.
import { h, icon } from './dom.js';
import { measured } from '../sound/record.js';
import { beatFile } from '../sound/jam.js';

const SOUNDS = '.wav,.aif,.aiff,.flac,.ogg,.opus,.mp3,.m4a', { round } = Math;
export const cleaned = name => name.replace(/\.\w+$/, '').replace(/_+/g, ' ');
export class Tracks {
  /** `place` is where the server keeps what's sent for it. */
  constructor(app, place, taken, { beats = false } = {}) { Object.assign(this, { app, place, taken, beats }); this.all = null; this.sent = new Map(); }
  async look() {
    this.all = null; const { app } = this, api = await app.api(), crate = await api.get('/music/crate').catch(() => null), kept = this.beats && !app.state.me.guest ? (await api.get('/music/beats').catch(() => null))?.mine ?? [] : [], out = [...kept.map(b => ({ key: b.id, name: b.name, beat: b, where: 'Your beat' })), ...(crate?.tracks ?? []).map(t => ({ key: t.id, name: t.name, track: t.id, where: 'Your crate' }))];
    for (const s of app.state.studios.slice(0, 6)) { const all = await api.get(`/studios/${s.id}`).catch(() => null); for (const f of all?.files ?? []) if (f.kind === 'sound' || f.kind === 'take') out.push({ key: f.id, name: f.name, studio: s.id, id: f.id, where: s.name }); } this.all = out; app.change();
  }
  async pick() { const [file] = await this.app.pick(SOUNDS, false); if (file) this.taken({ key: file, name: file.name, file }); }
  /** Opens it here first, so the server knows how long it is, and then sends it. */
  async bring(from, step) {
    const had = this.sent.get(from.key); if (had) return had; const api = await this.app.api(); step('Listening through it…'); let blob = from.file; if (from.beat) blob = (await beatFile(new URL('audio-worklet.js', location.href).href, from.beat.body, from.name, this.app.state.me.name)).wav; else if (!blob) blob = await api.file(from.track ? `/music/tracks/${from.track}` : `/studios/${from.studio}/files/${from.id}`); const about = await measured(blob, from.name); step('Sending it…'); const { place } = this;
    const track = from.track ?? (from.file || from.beat ? await api.upload(`/music/tracks?place=${place}&name=${encodeURIComponent(from.beat ? `${from.name}.wav` : from.name)}`, blob, part => step(`Sending it, ${round(part * 100)}%`)) : await api.post('/music/copy', { studio: from.studio, file: from.id, place })).id, one = { track, name: cleaned(from.name), ...about }; this.sent.clear(); this.sent.set(from.key, one); return one;
  }
  list() { return [h('div', { class: 'list files', key: 'files' }, (this.all ?? []).map(f => h('button', { class: 'track', type: 'button', key: f.key, onClick: () => this.taken(f) }, h('span', { class: 'cut' }, cleaned(f.name)), h('small', null, f.where)))), h('button', { class: 'from red', type: 'button', key: 'pick', onClick: () => this.pick() }, icon('plus', 14), 'From this computer')]; }
}
