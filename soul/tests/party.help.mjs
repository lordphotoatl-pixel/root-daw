// What the tests of the party games share: a purse of play chips, and playing a table on to a certain moment.
import assert from 'node:assert/strict';
export const refuse = (status, message) => { throw Object.assign(new Error(message), { status }); };
export const wrong = (status, work) => assert.throws(work, error => error.status === status, `${work}`);
export class Purse {
  constructor() { this.all = new Map(); this.games = []; }
  of(user) { if (!this.all.has(user)) this.all.set(user, { balance: 1000, held: 0 }); return this.all.get(user); }
  hold(user, n) { const p = this.of(user); if (!Number.isInteger(n) || n <= 0 || p.balance < n) return false; p.balance -= n; p.held += n; return true; }
  settle(_, changes) { for (const { user, held, now = 0, back = 0 } of changes) { const p = this.of(user); p.held += now - held; p.balance += back; assert.ok(p.held >= 0 && back >= 0 && Number.isInteger(p.balance), `${user}: ${JSON.stringify(p)}`); } }
  played(user, game, won) { this.games.push([user, game, won]); }
}
export const T = 1e12;
/** A table with these people at it, set like this and started. */
export const table = (Game, people, options = {}, more = {}) => { const chips = new Purse(), t = new Game({ chips, refuse, pace: 0, ...more }); t.sit(people[0]); for (const [k, v] of Object.entries(options)) t.act(people[0], { move: 'set', name: k, value: v }, T); for (const p of people.slice(1)) t.sit(p); for (const p of people) t.act(p, { move: 'ready' }, T); return t; };
export const at = (t, user) => t.seats.findIndex(s => s?.id === user);
/** Plays on until something is true, with everybody's turn played by the computer. Every `step` ms of the table's own time it looks again. */
export const run = (t, done, { most = 60000, step = 60000, from = T } = {}) => { let now = from; for (let i = 0; i < most; ++i) { if (done()) return now; now += step; if (t.running && !t.then && t.turn !== null && t.auto) { const s = t.seats[t.turn]; if (!s.bot) { t.auto(s, now); continue; } } t.tick(now); } throw new Error(`still going: ${JSON.stringify(t.view('nobody')).slice(0, 900)}`); };
