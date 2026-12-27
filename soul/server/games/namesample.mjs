// Name That Sample: a few seconds of a song, and whoever buzzes first says which one it is. The songs are Soul's own beats and what
// people at the table bring from their own crates. No page is told the name of what's playing before the answer.
import { randomBytes } from 'node:crypto';
import { Party, chance, mixed } from './party.mjs';
import { SOUL_BEATS, music } from './made/beats.mjs';

const MOST = 10, LEAD = 4000, PLAYS = 9000, THINK = 6000;
export class NameSample extends Party {
  static most = 8;
  static game = 'sample';
  static settings = { players: [4, 2, 3, 5, 6, 7, 8], target: [8, 5, 12], from: ['both', 'songs', 'beats'] };
  constructor(more) { super(more); this.songs = []; }
  act(user, m, now) {
    if (this.running || !['bring', 'back'].includes(m.move)) return super.act(user, m, now); if (!this.seat(user)) this.refuse(409, 'Sit down first.');
    if (m.move === 'back') { this.songs = this.songs.filter(s => s.by !== user || s.track !== m.track); this.unready(); this.dirty = true; return undefined; }
    const t = typeof m.track === 'string' ? this.tracks().get(m.track) : null; if (!t || t.by !== user) this.refuse(404, 'That track is gone.'); if (this.songs.some(s => s.track === t.id)) this.refuse(409, 'That one is in already.'); if (this.songs.filter(s => s.by === user).length >= MOST) this.refuse(409, `Bring ${MOST} at most.`);
    this.songs.push({ track: t.id, by: user, name: t.name, seconds: t.seconds ?? (Number.isFinite(m.seconds) && m.seconds > 1 && m.seconds < 900 ? m.seconds : null) }); this.unready(); this.dirty = true; return undefined;
  }
  leave(user, now) { this.songs = this.songs.filter(s => s.by !== user); super.leave(user, now); }
  begin(now) {
    for (const s of this.seats) s.points = 0; const { from, target } = this.options, own = mixed(this.songs), beats = mixed(SOUL_BEATS).map(b => ({ name: b.name, beat: b })); this.round = 0;
    this.list = from === 'beats' || !own.length ? beats : from === 'songs' ? own : mixed([...own.slice(0, Math.max(target - 2, 1)), ...beats.slice(0, Math.max(2, target - own.length))]); this.names = mixed([...new Set([...own.map(s => s.name), ...beats.map(b => b.name)])]); this.deal(now);
  }
  deal(now) {
    let one; while ((one = this.list.shift()) && one.track && (!this.tracks().get(one.track) || !this.songs.some(s => s.track === one.track))) { /* it was taken out in the meantime */ }
    if (!one || this.round >= this.options.target) { const points = this.seats.map(s => s.points); this.last = { scores: points }; return this.finish(this.top(points), now); }
    ++this.round; const { name, by = null, seconds } = one, long = PLAYS / 1000; this.now = { name, by, beat: one.beat && music(one.beat), track: one.track, clip: one.track ? randomBytes(9).toString('base64url') : null, from: one.track && seconds > long + 4 ? Math.round((0.1 + chance() * 0.5) * (seconds - long) * 10) / 10 : 0 };
    this.titles = mixed([name, ...mixed(this.names.filter(n => n !== name)).slice(0, 3)]); for (const s of this.seats) s.out = !s.bot && s.id === by; this.buzzed = null; this.right = null; return this.play(now);
  }
  may() { return this.all(s => !s.out); }
  play(now) { const who = this.may(); if (!who.length) return this.show(now); this.open('play', LEAD + PLAYS + THINK, now, who, later => this.show(later), { free: true }); this.sound = { id: `s${this.round} ${this.seats.filter(s => s.out).length}`, start: now + LEAD, seconds: PLAYS / 1000, ...(this.now.beat ? { beat: this.now.beat } : { clip: this.now.clip, from: this.now.from }) }; for (const i of who) this.seats[i].thinks = now + LEAD + this.pace * (2500 + chance() * 16000); return undefined; }
  move(s, m, now) {
    const at = this.seats.indexOf(s);
    if (m.move === 'buzz') { this.waits(at, 'play'); if (now < this.sound.start) this.refuse(409, 'It hasn’t started yet.'); this.quick = now - this.sound.start < 3000; this.buzzed = at; this.open('answer', 9000, now, [at], later => this.judge(later, null)); this.sound = null; return undefined; }
    if (m.move === 'answer') { this.waits(at, 'answer'); if (!Number.isInteger(m.pick) || !this.titles[m.pick]) this.refuse(400, 'Pick one of the four.'); this.wait = []; return this.judge(now, m.pick); }
    return this.refuse(400, 'That didn’t make sense.');
  }
  judge(now, pick) { const at = this.buzzed, s = this.seats[at]; if (pick !== null && this.titles[pick] === this.now.name) { s.points += this.quick ? 3 : 2; this.right = at; return this.show(now); } s.out = true; this.buzzed = null; return this.play(now); }
  /** Nobody knew it: whoever brought it gets a point for that. */
  show(now) { if (this.right === null && this.now.by) { const s = this.seat(this.now.by); if (s) ++s.points; } this.open('show', 6000, now, [], later => this.deal(later)); }
  auto(s, now) { if (this.stage === 'play') return this.move(s, { move: 'buzz' }, now); const right = this.titles.indexOf(this.now.name); return this.move(s, { move: 'answer', pick: chance() < 0.6 ? right : Math.floor(chance() * this.titles.length) }, now); }
  /** Which track a page may fetch under this name: only what's playing here, and only people here. */
  hears(user, clip) { return this.running && this.sound?.clip === clip && clip ? this.now.track : null; }
  look(mine, user) { const at = this.seats.indexOf(mine), on = this.running; return { round: this.round ?? 0, titles: on && this.stage === 'answer' && at === this.buzzed ? this.titles : null, buzzed: on ? this.buzzed : null, right: on && this.stage === 'show' ? this.right : null, answer: on && this.stage === 'show' ? this.now.name : null, whose: on && this.stage === 'show' ? this.now.by : null, brought: this.songs.length, songs: this.songs.filter(s => s.by === user).map(({ track, name }) => ({ track, name })), seats: this.seats.map(s => s && { points: s.points ?? 0, out: on && !!s.out, songs: this.songs.filter(o => o.by === s.id).length }) }; }
}
