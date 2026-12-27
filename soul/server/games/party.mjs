// What the games have in common where everybody does something at the same time: stages with an end, and who's still to do something.
// A stage ends when everybody it waits for is done, or when its time is up. Computer players take a moment too, like anyone.
import { randomInt } from 'node:crypto';
import { Company } from './company.mjs';

export const chance = () => randomInt(1e6) / 1e6;
export const mixed = list => { const out = [...list]; for (let i = out.length - 1; i > 0; --i) { const k = randomInt(i + 1); [out[i], out[k]] = [out[k], out[i]]; } return out; };
/** What somebody wrote, on one line and without anything that isn't writing. */
export const written = (value, most) => typeof value === 'string' ? value.slice(0, 1000).normalize('NFC').replace(/[\p{C}\p{Z}]+/gu, ' ').trim().slice(0, most).trim() : '';
const AWAY = 3;

export class Party extends Company {
  constructor(more) { super(more); this.tracks = more.tracks ?? (() => ({ get() {} })); this.stage = null; this.wait = []; this.sound = null; }
  /** `who` are the seats it waits for, `then` is what comes after it, and `free` says nobody is counted as away for doing nothing. */
  open(stage, ms, now, who, then, { free = false } = {}) {
    this.stage = stage; this.until = now + ms; this.long = ms; this.wait = [...who]; this.after = then; this.free = free; this.dirty = true;
    for (const i of who) this.seats[i].thinks = now + this.pace * (1500 + chance() * Math.min(9000, ms * 0.5));
  }
  /** One of them is done. */
  did(at, now) { const i = this.wait.indexOf(at); if (i >= 0) this.wait.splice(i, 1); this.dirty = true; if (!this.wait.length) this.close(now); }
  close(now) { const { after } = this; this.after = null; this.wait = []; this.sound = null; this.dirty = true; after?.(now); }
  all(test = () => true) { return this.seats.flatMap((s, i) => test(s, i) ? [i] : []); }
  waits(at, stage) { if (this.stage !== stage || !this.wait.includes(at)) this.refuse(409, 'It isn’t time for that.'); }
  tick(now) {
    if (!this.running) return super.tick(now);
    const { after } = this; for (const i of [...this.wait]) { const s = this.seats[i]; if (s.bot && now >= s.thinks && this.wait.includes(i)) { this.dirty = true; this.auto(s, now); if (!this.running || this.after !== after) return undefined; } }
    if (now < this.until) return undefined;
    if (!this.free) for (const i of [...this.wait]) { const s = this.seats[i]; if (!s.bot && ++s.idle >= AWAY) { const { wait } = this; this.leave(s.id, now); this.wait = wait; } }
    return this.close(now);
  }
  finish(winners, now, pays) { this.sound = null; this.stage = null; super.finish(winners, now, pays); }
  /** The best of these, by points: one or more. */
  top(points) { const best = Math.max(...points); return points.flatMap((p, i) => p === best ? [i] : []); }
  view(user) { const v = super.view(user); return { ...v, until: this.until, long: this.long ?? 0, stage: this.running ? this.stage : null, wait: this.running ? this.wait : [], sound: this.running ? this.sound : null }; }
}
