// Talking with the whole body. The lips take their shape from the very sound that's playing, shut for every m, b and p, and the hands and the head do what the words say, on the word that says it:
// "you" points at you, "I" goes to the chest, "chips" rubs finger and thumb, "no" wipes it off the table, a question shrugs, and everything stressed gets a beat.
import * as THREE from 'three';
import { Mouth } from '../sound/mouth.js'; import { addMove } from '../characters/character.js'; import { calm } from './flow.js';
const { PI, sin, min, max, floor, abs } = Math, V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z), bell = (u, long) => u <= 0 || u >= long ? 0 : sin(u / long * PI);

/** The mouth for a piece of sound: gives t => [open, round, wide]. `wave` and `rate` are the sound, `from` and `secs` the piece, `shut` the moments the lips meet, `oo` the moments they purse for an o, a u or a w.
 *  A mouth is ahead of its own sound, and the face takes a moment to follow, so it looks a little into the future. */
export function lips(wave, rate, from, secs, shut = [], oo = []) {
  const STEP = 1 / 60, AHEAD = 0.05, ear = new Mouth(rate), seen = []; return t => { if (t >= secs || t < 0) return [0, 0, 0]; const at = t + AHEAD, i = max(0, min(floor(secs / STEP), floor(at / STEP)));
    while (seen.length <= i) { const end = max(1024, min(wave.length, floor((from + seen.length * STEP) * rate) + 512)); seen.push([...ear.hear(wave.subarray(end - 1024, end), STEP)]); }
    let k = 1; for (const s of shut) k = min(k, max(0, (abs(at - 0.02 - s) - 0.025) / 0.045)); const [open, round, wide] = seen[i]; let purse = 0; for (const o of oo) purse = max(purse, 1 - abs(at - 0.02 - o) / 0.1); purse *= min(1, open * 4); const o = Math.pow(open, 0.62);
    return [min(1, o * (1 - 0.25 * purse)) * k, min(1, max(round, purse)) * k, wide * (0.4 + 0.6 * k) * (1 - 0.8 * purse)]; };
}
/** When the lips purse: roughly where the o, the u or the w is in each word. */
export const pursed = (words, times, secs) => times ? words.split(' ').flatMap((w, i) => { const plain = w.toLowerCase().replace(/[^\p{L}]/gu, ''), long = min((times[i + 1] ?? secs) - times[i], 0.1 + plain.length * 0.07); return [...plain.matchAll(/oo|ou|ow|w|o(?!r)|u/g)].filter(m => !(plain === 'you' && m[0] === 'u')).map(m => times[i] + long * (m.index + m[0].length / 2) / plain.length); }) : [];

// What a hand does. Each gives seventeen numbers: where it is, which way the fingers point, which way the palm faces, and how the first finger, the others and the thumb are bent.
// f: { base: how high hands are while talking, head, chest, front }, s: 1 for the left hand and -1 for the right, u: seconds since the word.
const OPEN = [0.55, 0.8, 0.15, 0.1], FIST = [0.55, 0.35, 0.8, 0.5], P = (at, fingers, palm, index = [0.2, 0.26], grip = [0.32, 0.36], thumb = OPEN) => [...at, ...fingers, ...palm, ...index, ...grip, ...thumb];
export const SHAPES = {
  open: (f, s) => P([s * 0.23, f.base, 0.35], [-s * 0.08, 0.32, 0.9], [-s * 0.5, 0.75, -0.2]),
  low: (f, s) => P([s * 0.25, f.base - 0.05, 0.32], [-s * 0.1, 0.1, 0.95], [-s * 0.75, 0.3, -0.1], [0.3, 0.36], [0.42, 0.46]),
  lift: (f, s) => P([s * 0.225, f.base + 0.075, 0.34], [-s * 0.08, 0.62, 0.75], [-s * 0.55, 0.6, -0.45], [0.26, 0.3], [0.4, 0.42]),
  beat: (f, s) => P([s * 0.235, f.base - 0.035, 0.41], [-s * 0.02, 0.02, 1], [-s * 0.45, 0.85, 0], [0.1, 0.12], [0.2, 0.22]),
  you: (f, s, u) => P([s * 0.13, f.base + 0.1, 0.44 + 0.03 * bell(u, 0.25)], [-s * 0.12, 0.14, 1], [-s * 0.45, -0.85, 0], [0.02, 0.03], [1.35, 1.2], [0.6, 0.35, 0.65, 0.4]),
  me: (f, s, u) => P([s * 0.055, f.chest + 0.045 + 0.012 * bell(u - 0.22, 0.2), f.front], [-s * 0.9, 0.28, 0.1], [0, 0.1, -1], [0.18, 0.2], [0.22, 0.25]),
  lapel: (f, s, u) => P([s * 0.1, f.chest + 0.05 - 0.05 * min(1, max(0, u) / 0.5), f.front], [-s * 0.55, 0.75, 0.05], [-s * 0.15, 0.1, -1], [0.3, 0.4], [0.5, 0.6]),
  no: (f, s, u) => P([s * (0.07 + 0.27 * min(1, max(0, u + 0.12) / 0.3)), f.base + 0.06, 0.4], [-s * (0.45 - 0.75 * min(1, max(0, u + 0.12) / 0.3)), 0.06, 0.88], [0, -1, 0.05], [0.06, 0.08], [0.1, 0.1]),
  shrug: (f, s) => P([s * 0.35, f.base + 0.11, 0.3], [s * 0.6, 0.22, 0.72], [-s * 0.08, 1, -0.05], [0.12, 0.16], [0.22, 0.26], [0.7, 0.7, 0, 0]),
  big: (f, s) => P([s * 0.42, f.base + 0.21, 0.28], [s * 0.45, 0.72, 0.5], [-s * 0.75, 0.05, 0.62], [0.04, 0.05], [0.08, 0.1], [0.5, 0.86, 0, 0]),
  money: (f, s, u) => P([s * 0.24, f.base + 0.19, 0.38], [-s * 0.12, 0.9, 0.35], [-s * 0.55, -0.2, 0.8], [0.62 + 0.13 * sin(u * 26), 0.72 - 0.1 * sin(u * 26)], [0.72, 0.85], [0.72, 0.4 + 0.12 * sin(u * 26), 0.56, 0.35]),
  away: (f, s, u) => { const k = 0.5 - 0.5 * Math.cos(min(2, max(0, u + 0.1) / 0.3) * 2 * PI); return P([s * (0.24 + 0.06 * k), f.base + 0.17 - 0.03 * k, 0.33 + 0.1 * k], [s * 0.12, 0.85 - 0.8 * k, 0.3 + 0.7 * k], [0, -0.35 - 0.65 * k, -0.95 + 0.9 * k], [0.35 - 0.25 * k, 0.35 - 0.25 * k], [0.45 - 0.3 * k, 0.5 - 0.35 * k]); },
  wag: (f, s, u) => { const w = sin(max(0, u) * 15) * 0.2; return P([s * 0.2 + w * 0.12, f.base + 0.2, 0.38], [w, 0.98, 0.12], [-s * 0.25, -0.08, 1], [0.02, 0.03], [1.35, 1.2], FIST); },
  think: (f, s, u) => P([s * 0.225, f.head + 0.02, 0.13], [-s * 0.62, 0.72, -0.1 + 0.04 * sin(u * 20)], [-s * 0.55, -0.45, -0.7], [0.12 + 0.12 * max(0, sin(u * 16)), 0.12], [1.2, 1.15], [0.6, 0.35, 0.65, 0.4]),
  there: (f, s) => P([s * 0.34, f.base + 0.13, 0.36], [s * 0.72, 0.16, 0.62], [-s * 0.35, -0.85, 0.2], [0.02, 0.03], [1.35, 1.2], [0.6, 0.35, 0.65, 0.4]),
  come: (f, s, u) => { const k = 0.5 - 0.5 * Math.cos(max(0, u) / 0.42 * 2 * PI); return P([s * 0.24, f.base + 0.13, 0.42 - 0.05 * k], [-s * 0.18, 0.35 + 0.4 * k, 0.9 - 0.5 * k], [-s * 0.15, 0.95 - 0.2 * k, -0.2 - 0.5 * k], [0.12 + 0.75 * k, 0.15 + 0.7 * k], [0.16 + 0.8 * k, 0.2 + 0.75 * k]); },
  fist: (f, s, u) => { const k = bell(u + 0.06, 0.26); return P([s * 0.13, f.base + 0.15 - 0.02 * k, 0.33 + 0.15 * k], [-s * 0.25, 0.55 - 0.45 * k, 0.6 + 0.4 * k], [-s * 0.85, -0.3, -0.1], [1.35, 1.2], [1.4, 1.25], FIST); },
  smell: (f, s, u) => { const w = sin(max(0, u) * 14); return P([s * (0.13 + 0.03 * w), f.head - 0.01, 0.3], [-s * 0.45, 0.88, 0.1 + 0.1 * w], [-s * (0.4 + 0.3 * w), 0, -0.9], [0.08, 0.1], [0.12, 0.14]); } };
const BOTH = new Set(['no', 'shrug', 'big']), HOLD = { you: 0.34, me: 0.42, lapel: 0.6, no: 0.36, shrug: 0.62, big: 0.45, money: 0.7, away: 0.62, wag: 0.62, think: 0.6, there: 0.42, come: 0.75, fist: 0.32, smell: 0.7 };
/** Which words ask for which, the first that fits, and how much each is worth when two want the same moment. */
const MEANS = [
  ['smell', 3, /^(smells?|smelled|cologne|stinks?|raccoons?|fish|wet)$/], ['money', 3, /^(chips?|money|rent|dollars?|costs?|buys?|buying|sells?|selling|sold|paid|owes?|business|broke|bank|refunds|bet|credit|chain|jewelry|gold)$/],
  ['fist', 3, /^(fight|fought|beat|kick|hits?|punch|slap|chased|swan)$/], ['away', 3, /^(away|leave|arranca|move|corre|outta|get|run|outran|police)$/], ['think', 2.8, /^(crazy|remember|forgot|geniuses|believed|believe|brain|know|heard|hear|loco|smart|idea|famous)$/],
  ['no', 2.8, /^(no|nah|never|nobody|nothing|cannot|nadie|don’t|ain’t|not|closed)$/], ['big', 2.6, /^(all|whole|everybody|everything|everywhere|best|bigger|big|biggest|wao|star|heavy|yacht|many|always)$/], ['come', 2.6, /^(come|ven|vengan|welcome|closer|customer)$/],
  ['wag', 2.4, /^(listen|one|once|tell|twice|watch|easy|snitch|test|ninety|thursday|monday|don’t)$/], ['lapel', 2.4, /^(suit|jacket|coat|lapels|shirt|chains|neck|heart|dressed|dapper|handsome|elegante)$/], ['there', 2.2, /^(there|over|here|aquí|look|that|him|them|this)$/],
  ['shrug', 2.2, /^(what|who|why|where|how|maybe|qué|or|sad)$/], ['you', 1.8, /^(you|your|you’re|yours|yourself|papi|bro|friend|hermano)$/], ['me', 1.7, /^(i|i’m|i’ll|i’d|me|my|mine|we)$/]];

/** How long the body goes on after the last sound, in seconds. */
export const AFTER = 0.4;
/** Everything the body does during a line. `words`: the line; `times`: when each of its words starts (guessed when nobody knows); `loud(t)`: how loud the voice is then; `free`: the hands that may talk. */
export class Telling {
  constructor(words, times, secs, loud = null, free = ['L', 'R']) {
    const said = words.split(' '), long = words.length || 1; let at = 0; this.secs = secs; this.times = times?.length === said.length ? times : said.map(w => { const t = at / long * secs * 0.94; at += w.length + 1; return t; }); this.free = free; this.nods = []; this.done = [];
    const how = said.map((w, i) => { const from = this.times[i], to = min(secs, this.times[i + 1] ?? secs, from + 0.6); let top = 0; if (loud) for (let t = from; t < to; t += 0.03) top = max(top, loud(t)); else top = 0.4 + min(0.4, w.length * 0.05); return top; }), mean = how.reduce((a, b) => a + b, 0) / how.length || 1;
    const wants = said.map((w, i) => { const plain = w.toLowerCase().replace(/[^\p{L}’]/gu, '').replace(/^’|’$/g, ''), asks = /\?/.test(w), found = MEANS.find(([, , fits]) => fits.test(plain)); return { i, t: this.times[i], what: asks && (!found || found[1] < 2.6) ? 'shrug' : found?.[0], much: (asks ? 3 : found?.[1] ?? 0) + min(0.8, how[i] / mean * 0.4) }; });
    // The strongest first, each with time to be seen, and never the same one twice in a row.
    const picked = []; for (const w of wants.filter(q => q.what && q.t < secs - 0.25).sort((a, b) => b.much - a.much)) { if (picked.some(q => abs(q.t - w.t) < 0.85 || q.what === w.what && abs(q.t - w.t) < 2.2)) continue; picked.push(w); } picked.sort((a, b) => a.t - b.t);
    const keys = this.keys = { L: [[0, 'low', 0]], R: [[0, 'low', 0]] }; let side = free.length < 2 ? free[0] : said.length % 2 ? 'R' : 'L'; const put = (q, list) => { const k = keys[q]; while (k.length > 1 && k.at(-1)[0] > list[0][0] - 0.1) k.pop(); while (list.length > 1 && list[0][0] < k.at(-1)[0] + 0.1) list.shift(); list[0][0] = max(list[0][0], k.at(-1)[0] + 0.15); for (let i = 1; i < list.length; ++i) list[i][0] = max(list[i][0], list[i - 1][0] + 0.1); k.push(...list); }, beats = said.map((w, i) => ({ t: this.times[i], much: how[i] / mean, w })).filter(b => b.much > 0.92 && b.w.replace(/\W/g, '').length > 2 && b.t < secs - 0.2);
    const events = [...picked.map(p => ({ ...p, one: true })), ...beats.filter(b => !picked.some(p => b.t > p.t - 0.42 && b.t < p.t + HOLD[p.what] + 0.2))].sort((a, b) => a.t - b.t); let before = -9;
    for (const e of events) {
      if (e.one) { const { what, t } = e; before = t; if (!free.includes(side)) side = free[0]; const sides = BOTH.has(what) ? free : [side]; for (const q of free) if (sides.includes(q)) put(q, [[max(0.04, t - 0.26), 'lift', t], [max(0.12, t + 0.03), what, t], [t + HOLD[what], what, t], [t + HOLD[what] + 0.34, 'open', t]]); else put(q, [[max(0.04, t - 0.2), 'open', t], [max(0.1, t + 0.05), 'low', t], [t + HOLD[what] + 0.2, 'open', t]]); this.done.push({ what, t, side: sides.join('') }); if (sides.length === 1 && free.length > 1) side = side === 'L' ? 'R' : 'L'; }
      else { if (e.t - before < 0.36) continue; before = e.t; for (const q of free) { const main = q === side || free.length < 2 || e.much > 1.25; put(q, main ? [[max(0.04, e.t - 0.15), 'lift', e.t], [max(0.1, e.t + 0.04), 'beat', e.t], [e.t + 0.26, 'open', e.t]] : [[max(0.04, e.t - 0.1), 'open', e.t], [max(0.1, e.t + 0.07), 'low', e.t], [e.t + 0.34, 'open', e.t]]); } this.nods.push([e.t, min(1.3, e.much)]); this.done.push({ what: 'beat', t: e.t, side }); }
    }
    for (const q of ['L', 'R']) keys[q].push([max(keys[q].at(-1)[0] + 0.15, secs + 0.35), 'low', secs]);
  }
  /** Where a hand is, `t` seconds in: what Hands.put() asks for. f: see SHAPES. */
  hand(side, t, f) {
    const s = side === 'L' ? 1 : -1, keys = this.keys[side], u = t + 0.05; let i = 0; while (i < keys.length - 1 && keys[i + 1][0] < u) ++i; const some = keys.slice(max(0, i - 1), i + 3).map(([at, what, from]) => [at, SHAPES[what](f, s, u - from)]), a = calm(some, u), k = f.k ?? 1;
    // Nobody's hand is ever quite still.
    a[0] += sin(t * 2.1 + s) * 0.007; a[1] += sin(t * 2.7 + s * 2) * 0.007; a[2] += sin(t * 1.7 + s) * 0.006; return { at: V(a[0] * k, a[1], a[2]), fingers: V(a[3], a[4], a[5]).normalize(), palm: V(a[6], a[7], a[8]).normalize(), part: [0.075, 0, 0.021], index: a.slice(9, 11), grip: a.slice(11, 13), thumb: a.slice(13, 17), elbow: V(s * 0.8, -0.62, -0.32) };
  }
  /** What the head, the brows and the shoulders do: { nod, turn, lean, brows, up }, in radians or 0 to 1. */
  head(t) {
    const o = { nod: 0, turn: 0, lean: 0, brows: 0, up: 0 }; for (const [at, much] of this.nods) { const u = t - at + 0.06; o.nod += (bell(u, 0.3) * 0.085 - bell(u + 0.16, 0.18) * 0.03) * much; o.brows += bell(u + 0.05, 0.35) * 0.35 * much; }
    for (const { what, t: at, side } of this.done) { const u = t - at, long = (HOLD[what] ?? 0) + 0.3, k = bell(u + 0.15, long + 0.15), s = side === 'L' ? 1 : -1; if (what === 'beat') continue; if (what === 'no') { o.turn += sin(max(0, u + 0.05) * 13) * 0.17 * bell(u + 0.05, 0.75); o.brows -= 0.4 * k; } else if (what === 'shrug') { o.lean += 0.14 * k * s; o.up += k; o.brows += 0.9 * k; o.nod -= 0.04 * k; } else if (what === 'you' || what === 'fist') { o.nod += 0.09 * k; o.brows -= 0.3 * k; } else if (what === 'big') { o.nod -= 0.1 * k; o.brows += 0.8 * k; } else if (what === 'think') { o.lean -= 0.1 * k * s; o.brows += 0.5 * k; } else if (what === 'smell') { o.turn -= 0.18 * k * s; o.nod -= 0.06 * k; o.brows -= 0.7 * k; } else if (what === 'away') { o.nod -= 0.07 * k; o.turn += 0.08 * k * s; } else if (what === 'there') { o.turn += 0.16 * k * s; } else { o.nod += 0.05 * k; o.brows += 0.4 * k; } }
    return o;
  }
}
addMove('telling', (p, t, c) => { const o = c.telling; if (!o) return; p.turn('head', o.nod, o.turn, o.lean); p.turn('neck', o.nod * 0.35, o.turn * 0.35, o.lean * 0.4); p.turn('chest', o.nod * 0.25, o.turn * 0.2, 0); p.both('collar', 0, 0, o.up * 0.16); });
