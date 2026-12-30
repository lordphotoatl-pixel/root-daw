// Joins what the server says somebody is doing with something of Tico Rico's to the body they have in the room.
import { HABITS } from './habits.js'; import { MOVES } from '../../server/street/goods.mjs';
/** Poses it goes with: standing and walking. Anything else, a chair, a dance, a guitar, and it's out of sight until they stand again. */
const FREE = pose => !pose || pose === 1;
export class Using {
  /** now: { what, since (Date.now()), left, soda, wrap }. */
  constructor(avatar, now) { this.avatar = avatar; this.now = now; this.habit = null; }
  get secs() { return (Date.now() - this.now.since) / 1000; }
  /** Whether both hands are busy, and not just one that holds something. */
  get busy() { return this.secs < MOVES[this.now.what].secs; }
  /** What's left in one hand afterwards, for whoever looks out of their own eyes. */
  get inHand() { const { what, wrap, soda } = this.now, keeps = MOVES[what].keeps; return this.busy || !keeps ? null : keeps === 'cup' ? `street:cup:${soda}` : `street:${wrap}`; }
  update(dt) {
    const { avatar, now } = this, keeps = MOVES[now.what].keeps, over = !keeps && !this.busy; this.stepped = false;
    if (!FREE(avatar.pose) || over) return void this.drop();
    if (!this.habit) { if (!avatar.character.levels[avatar.character.shown ?? 1]) return; this.habit = new HABITS[now.what](avatar, { left: now.left, soda: now.soda, wrap: now.wrap === 'wraps', keep: !!keeps, from: this.secs }); }
    this.habit.update(dt); this.stepped = true; if (this.habit.done) this.drop();
  }
  after(dt) { if (this.stepped && this.habit) this.habit.after(dt); }
  drop() { this.habit?.dispose(); this.habit = null; }
  dispose() { this.drop(); }
}
