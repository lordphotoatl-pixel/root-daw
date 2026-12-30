// Workouts: a run of moments to hit. The server makes the run, keeps the time, and says what it was worth.
import { ATTRIBUTES, MOST } from './rules.mjs';

/** Lifts are held down and let go; running and cycling go left, right, left. `trains` says how much goes where. */
export const STATIONS = {
  bench: { name: 'Bench press', kind: 'lift', reps: 10, down: 900, up: 1100, trains: { strength: 1 } },
  dumbbells: { name: 'Dumbbells', kind: 'lift', reps: 12, down: 650, up: 800, trains: { strength: 0.6, agility: 0.4 } },
  squats: { name: 'Squats', kind: 'lift', reps: 10, down: 1000, up: 1000, trains: { jumping: 0.7, strength: 0.3 } },
  treadmill: { name: 'Treadmill', kind: 'stride', seconds: 40, slow: 430, fast: 300, trains: { speed: 0.6, stamina: 0.4 } },
  bike: { name: 'Exercise bike', kind: 'stride', seconds: 45, slow: 500, fast: 340, trains: { stamina: 0.7, agility: 0.3 } } };
export const LEVELS = { easy: { window: 1.35, pace: 1.12, worth: 0.7 }, normal: { window: 1, pace: 1, worth: 1 }, hard: { window: 0.72, pace: 0.88, worth: 1.35 } };
const PERFECT = 55, GOOD = 130, LEAD = 3000;

/** The moments of a workout, in milliseconds from its start. */
export function plan(station, level, random = Math.random) {
  const s = STATIONS[station], { pace } = LEVELS[level], beats = [];
  let at = LEAD;
  if (s.kind === 'lift') for (let i = 0; i < s.reps; ++i) {      // later reps get heavier, and slower
    const heavy = 1 + i / s.reps * 0.35, wobble = () => 0.92 + random() * 0.16;
    beats.push({ at: Math.round(at), key: 'press' }); at += s.down * pace * heavy * wobble();
    beats.push({ at: Math.round(at), key: 'let go' }); at += s.up * pace * heavy * wobble();
  } else for (let i = 0; at < LEAD + s.seconds * 1000; ++i) {      // hills: quicker, easier, quicker again
    const hill = (1 - Math.cos((at - LEAD) / (s.seconds * 1000) * Math.PI * 6)) / 2;
    beats.push({ at: Math.round(at), key: i % 2 ? 'right' : 'left' }); at += (s.slow + (s.fast - s.slow) * hill) * pace;
  }
  return beats;
}

export class Workout {
  constructor({ station, level = 'normal', now, random }) {
    if (!Object.hasOwn(STATIONS, station) || !Object.hasOwn(LEVELS, level)) throw new Error('There’s no such workout.');
    Object.assign(this, { station, level, began: now, beats: plan(station, level, random), next: 0, hits: [], wrong: 0 });
    this.window = { perfect: PERFECT * LEVELS[level].window, good: GOOD * LEVELS[level].window };
    this.ends = this.beats.at(-1).at + this.window.good + 400;
  }
  /** Someone pressed something. `at` is by their clock, and believed only as far as a slow line could explain. */
  hit(key, now, at) {
    const real = now - this.began, time = Number.isFinite(at) && at <= real + 30 && at >= real - 250 ? at : real;
    this.missed(time);
    const beat = this.beats[this.next];
    if (!beat || beat.at - time > this.window.good) { this.wrong++; return { grade: 'early' }; }
    if (beat.key !== key) { this.wrong++; return { grade: 'wrong' }; }
    const off = time - beat.at, grade = Math.abs(off) <= this.window.perfect ? 'perfect' : 'good';
    this.hits.push({ off, grade }); this.next++;
    return { grade, off: Math.round(off), beat: this.next - 1 };
  }
  missed(time) { while (this.beats[this.next] && time - this.beats[this.next].at > this.window.good) { this.hits.push({ off: null, grade: 'missed' }); this.next++; } }
  /** How it went. It can't be finished before its time is up, and a machine's timing isn't rewarded. */
  finish(now) {
    if (now - this.began < this.beats.at(-1).at - this.window.good) return null;
    this.missed(Infinity);
    const count = g => this.hits.filter(h => h.grade === g).length, perfect = count('perfect'), good = count('good'), all = this.beats.length;
    const quality = Math.max(0, (perfect + good * 0.6 - this.wrong * 0.25) / all), offs = this.hits.filter(h => h.off !== null).map(h => h.off), mean = offs.reduce((a, b) => a + b, 0) / (offs.length || 1);
    const spread = Math.sqrt(offs.reduce((a, b) => a + (b - mean) ** 2, 0) / (offs.length || 1)), machine = offs.length >= 15 && spread < 4;
    return { perfect, good, missed: count('missed'), wrong: this.wrong, quality, score: Math.round(quality * 1000 * LEVELS[this.level].worth), counts: quality >= 0.35 && !machine, machine };
  }
}

/** What a workout adds. The first few in a day do the most, and the better someone is, the slower it goes. */
export function gains(attrs, station, level, quality, doneToday) {
  const fresh = [1, 1, 1, 0.7, 0.5, 0.3][doneToday] ?? 0, out = {};
  for (const a of ATTRIBUTES) {
    const share = STATIONS[station].trains[a];
    if (share) out[a] = Math.round(Math.min(MOST - attrs[a], 1.6 * share * quality * LEVELS[level].worth * fresh * ((MOST - attrs[a]) / 74) ** 0.8) * 100) / 100;
  }
  return out;
}
