// Who's the Ghostwriter: everybody gets a word, and one of them is another one. Nobody is told whose. Clues first, then a vote,
// and whoever is caught can still win the round by guessing what the others had.
import { Party, chance, mixed, written } from './party.mjs';
import { WORDS } from './made/words.mjs';

const plain = s => s.toLowerCase().normalize('NFKD').replace(/[^\p{L}\p{N}]+/gu, '');
export class Ghostwriter extends Party {
  static most = 8;
  static game = 'ghost';
  static settings = { players: [5, 3, 4, 6, 7, 8], laps: [2, 1, 3], target: [5, 3, 1] };
  begin(now) { for (const s of this.seats) s.points = 0; this.used = []; this.round = 0; this.deal(now); }
  deal(now) {
    if (this.used.length >= WORDS.length) this.used = []; const left = WORDS.filter(w => !this.used.includes(w)), pair = left[Math.floor(chance() * left.length)], turned = chance() < 0.5; this.used.push(pair); ++this.round;
    this.pair = pair; this.word = (turned ? pair.b : pair.a)[0]; this.other = (turned ? pair.a : pair.b)[0]; this.side = turned ? 'b' : 'a'; this.ghost = Math.floor(chance() * this.seats.length); this.words = this.seats.map((_, i) => i === this.ghost ? this.other : this.word);
    for (const s of this.seats) { s.clues = []; s.vote = null; } this.result = null; this.choices = null; this.order = this.seats.map((_, i) => (i + this.round - 1) % this.seats.length); this.said = 0; this.ask(now);
  }
  /** One clue at a time, and round the table as often as was agreed. */
  ask(now) { const n = this.seats.length; if (this.said >= n * this.options.laps) return this.open('vote', 45000, now, this.all(), later => this.count(later)); const at = this.order[this.said % n]; return this.open('clue', 40000, now, [at], later => { ++this.said; this.ask(later); }); }
  move(s, m, now) {
    const at = this.seats.indexOf(s);
    if (m.move === 'clue') {
      this.waits(at, 'clue'); const text = written(m.text, 40); if (!text) this.refuse(400, 'Write a clue, a word or a few.'); if (plain(text).includes(plain(this.words[at]))) this.refuse(400, 'Don’t say the word itself.'); s.clues.push(text); return this.did(at, now);
    }
    if (m.move === 'vote') { this.waits(at, 'vote'); if (!Number.isInteger(m.seat) || m.seat === at || !this.seats[m.seat]) this.refuse(400, 'Pick somebody else at the table.'); s.vote = m.seat; return this.did(at, now); }
    if (m.move === 'guess') { this.waits(at, 'guess'); if (!Number.isInteger(m.pick) || !this.choices[m.pick]) this.refuse(400, 'Pick one of the words.'); this.guess = m.pick; return this.did(at, now); }
    return this.refuse(400, 'That didn’t make sense.');
  }
  count(now) {
    const votes = this.seats.map((_, i) => this.seats.filter(s => s.vote === i).length), most = Math.max(...votes), top = votes.flatMap((v, i) => v === most && v ? [i] : []); this.caught = top.length === 1 ? top[0] : null; this.guess = null;
    if (this.caught !== this.ghost) return this.settle(now, 'free');
    const others = mixed(WORDS.filter(w => w !== this.pair).flatMap(w => [w.a[0], w.b[0]])).slice(0, 5); this.choices = mixed([this.word, ...others]); return this.open('guess', 25000, now, [this.ghost], later => this.settle(later, this.choices[this.guess] === this.word ? 'guessed' : 'caught'));
  }
  settle(now, how) {
    this.result = how; this.seats.forEach((s, i) => { s.points += i === this.ghost ? how === 'caught' ? 0 : how === 'free' ? 3 : 2 : how === 'caught' ? s.vote === this.ghost ? 2 : 1 : 0; });
    this.open('show', 9000, now, [], later => { const points = this.seats.map(s => s.points); if (this.round >= this.options.target) { this.last = { scores: points }; return this.finish(this.top(points), later); } return this.deal(later); });
  }
  auto(s, now) {
    const at = this.seats.indexOf(s), own = this.pair[at === this.ghost ? this.side === 'a' ? 'b' : 'a' : this.side][1], fits = [...this.pair.both, ...own], said = this.seats.flatMap(o => o.clues.map(c => c.toLowerCase()));
    if (this.stage === 'clue') { const left = fits.filter(c => !said.includes(c)); return this.move(s, { move: 'clue', text: left[Math.floor(chance() * left.length)] ?? 'same as they said' }, now); }
    if (this.stage === 'guess') return this.move(s, { move: 'guess', pick: chance() < 0.35 ? this.choices.indexOf(this.word) : Math.floor(chance() * 6) }, now);
    // Whoever says things that don't fit your own word looks odd to you.
    const odd = this.seats.map((o, i) => i === at ? -99 : chance() + o.clues.reduce((n, c) => n + (fits.includes(c) ? -0.4 : own.concat(this.pair.both).some(f => plain(c).includes(plain(f))) ? -0.4 : 0.8), 0)); return this.move(s, { move: 'vote', seat: odd.indexOf(Math.max(...odd)) }, now);
  }
  look(mine) {
    const at = this.seats.indexOf(mine), on = this.running, open = on && this.stage === 'show';
    return { round: this.round ?? 0, word: on && mine ? this.words[at] : null, choices_: on && this.stage === 'guess' && at === this.ghost ? this.choices : null, ghost: open ? this.ghost : null, words: open ? { ghost: this.other, rest: this.word } : null, result: open ? this.result : null, caught: on && ['guess', 'show'].includes(this.stage) ? this.caught : null,
      seats: this.seats.map(s => s && { points: s.points ?? 0, clues: s.clues ?? [], voted: on && this.stage === 'vote' && s.vote !== null, ...(open || on && this.stage === 'guess' ? { by: s.vote } : {}) }) };
  }
}
