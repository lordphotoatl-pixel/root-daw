// The instruments themselves: strings, hammers, reeds and skins worked out sample by sample. Nothing here is a recording.
// It knows nothing about pages or networks, so the sound thread, the tests and a bounce to a file all play exactly the same thing.
const TAU = Math.PI * 2, hz = note => 440 * 2 ** ((note - 69) / 12);
/** The sounds each instrument has, first one first. */
export const SOUNDS = {
  piano: [['grand', 'Grand'], ['felt', 'Felt'], ['upright', 'Upright']],
  synth: [['keys', 'Keys'], ['organ', 'Organ'], ['pad', 'Pad'], ['lead', 'Lead'], ['bass', 'Bass']],
  guitar: [['clean', 'Clean'], ['crunch', 'Crunch'], ['lead', 'Lead']],
  bass: [['round', 'Round'], ['pick', 'Pick'], ['sub', '808']],
  drums: [['studio', 'Studio'], ['box', 'Drum machine']] };
/** Notes above the ordinary ones that aren't notes: the pedal, bending (64 is none) and silence. */
export const PEDAL = 128, BEND = 129, HUSH = 130;
/** The pieces of the kit, by the numbers that every drum machine and DAW knows them by. */
export const KIT = { kick: 36, rim: 37, snare: 38, clap: 39, low: 41, closed: 42, foot: 44, mid: 45, open: 46, high: 48, crash: 49, ride: 51 };
/** Which strings a guitar and a bass have, lowest first. */
export const STRINGS = { guitar: [40, 45, 50, 55, 59, 64], bass: [28, 33, 38, 43] };

const MOST = 28;
let seed = 1234567;
const noise = () => { seed = (seed * 1664525 + 1013904223) | 0; return seed / 2147483648; };

/** A struck string: a stack of slightly sharp partials that die away one after the other, the high ones first. */
class Struck {
  constructor(rate, note, vel, sound) {
    this.note = note; const f = hz(note), hard = vel / 127, soft = sound === 'felt', old = sound === 'upright', stiff = 0.00006 * 2 ** ((note - 48) / 14), n = Math.min(26, Math.floor(rate * 0.42 / f)); this.p = []; this.held = true; this.quiet = 0;
    const bright = (soft ? 1.0 : 1.9) + hard * (soft ? 1.6 : 4.2), life = (soft ? 5 : 8.5) * 2 ** ((60 - note) / 19), loud = 0.25 * hard ** 1.45 * (note > 84 ? 0.85 : 1), side = Math.max(-0.55, Math.min(0.55, (note - 62) / 60));
    for (let i = 1; i <= n; ++i) {
      const w = TAU * f * i * Math.sqrt(1 + stiff * i * i) / rate; if (w > 2.7) break;
      const strike = Math.abs(Math.sin(i * Math.PI * 0.121)) * 0.9 + 0.1, a = loud * strike * Math.exp(-(i - 1) / bright * (0.55 + note / 160)) / (1 + 0.12 * i), t = life / (1 + 0.32 * (i - 1) + 0.013 * i * i);
      // Two strings a hair apart, one of them dying sooner: that's the bloom after the first knock.
      const off = 1 + (old ? 0.0016 : 0.00035) * (i % 2 ? 1 : -1), pan = side * 0.7 + (i % 3 - 1) * 0.12;
      for (const [k, d, s, pl] of [[1, 0.3, 0.62, -0.1], [off, 1, 0.38, 0.1]]) { const ww = w * k, r = Math.exp(-1 / (rate * t * d)); this.p.push({ c: Math.cos(ww) * r, s: Math.sin(ww) * r, x: 0, y: a * s, l: Math.cos((pan + pl + 1) * Math.PI / 4) * 1.41, r: Math.sin((pan + pl + 1) * Math.PI / 4) * 1.41 }); }
    }
    this.knock = (soft ? 0.05 : 0.09) * hard; this.kd = Math.exp(-1 / (rate * 0.012)); this.kf = 0; this.kc = Math.min(0.7, 0.05 + hard * 0.2 + note / 400); this.off = Math.exp(-1 / (rate * (note > 88 ? 0.9 : 0.09 + Math.max(0, 50 - note) * 0.003))); this.g = 1; this.at = 0; this.rise = soft ? rate * 0.006 : rate * 0.0012; this.rate = rate;
  }
  release() { this.held = false; }
  add(L, R, n) {
    const { p } = this; let most = 0;
    for (let k = p.length - 1; k >= 0; --k) {
      const q = p[k], { c, s, l, r } = q; let { x, y } = q, g = this.g, at = this.at; const off = this.held ? 1 : this.off;
      for (let i = 0; i < n; ++i) { const z = x * c + y * s; y = y * c - x * s; x = z; const v = x * g * (at < this.rise ? at / this.rise : 1); ++at; g *= off; L[i] += v * l; R[i] += v * r; }
      q.x = x; q.y = y; const size = (Math.abs(x) + Math.abs(y)) * this.g; if (size > most) most = size; if (size < 2e-6) p.splice(k, 1);
    }
    for (let i = 0; i < n; ++i) { if (this.knock > 1e-5) { this.kf += this.kc * (noise() - this.kf); const v = this.kf * this.knock; L[i] += v; R[i] += v; this.knock *= this.kd; } if (!this.held) this.g *= this.off; }
    this.at += n; return p.length > 0 && most > 1e-5;
  }
}

/** A plucked string going round and round: what's left after each trip is a little duller. */
class Plucked {
  constructor(rate, note, vel, sound, isBass) {
    this.note = note; this.rate = rate; this.f = hz(note); this.held = true; const hard = vel / 127, most = Math.ceil(rate / 24) + 8; this.d = new Float32Array(most); this.size = most; this.at = 0; this.isBass = isBass;
    this.tune(1); const n = Math.round(rate / this.f), pick = Math.max(2, Math.round(n * (sound === 'pick' ? 0.08 : isBass ? 0.2 : 0.14))), dark = isBass ? (sound === 'pick' ? 0.62 : 0.26 + hard * 0.12) : 0.42 + hard * 0.42; let low = 0, sum = 0; const burst = new Float32Array(n);
    for (let i = 0; i < n; ++i) { low += dark * (noise() - low); burst[i] = low; sum += low; } for (let i = 0; i < n; ++i) burst[i] -= sum / n;
    let top = 0; for (let i = 0; i < n; ++i) { const v = burst[i] - burst[(i - pick + n) % n]; this.d[i] = v; top = Math.max(top, Math.abs(v)); } for (let i = 0; i < n; ++i) this.d[i] *= hard ** 1.1 * 0.62 / (top || 1); this.at = n;
    this.lp = 0; this.keep = Math.exp(Math.log(0.001) / (this.f * (isBass ? 7 : 5.5) * 2 ** ((52 - note) / 24))); this.bright = isBass ? (sound === 'pick' ? 0.72 : 0.5) : sound === 'clean' ? 0.8 : 0.7; this.g = 1; this.loud = 1; this.ax = 0; this.ay = 0; this.click = isBass && sound === 'pick' ? 0.1 * hard : 0;
  }
  tune(bend) { this.long = Math.max(4, this.rate / (this.f * bend) - 0.5 / (this.bright ?? 0.7) + 0.5); }
  release() { this.held = false; }
  add(L, R, n, bend) {
    const { d, size } = this; this.tune(bend); const long = this.long, whole = Math.floor(long - 0.3), part = long - whole, k = (1 - part) / (1 + part), stop = this.held ? 1 : Math.exp(-1 / (this.rate * 0.035)); let most = 0;
    for (let i = 0; i < n; ++i) {
      const x = d[(this.at - whole + size) % size], y = k * (x - this.ay) + this.ax; this.ax = x; this.ay = y;
      this.lp += this.bright * (y - this.lp); this.g *= stop; const v = this.lp * this.keep; d[this.at] = v * (this.held ? 1 : 0.9995); this.at = (this.at + 1) % size;
      const out = (y + noise() * this.click) * this.g; this.click *= 0.995; L[i] += out; R[i] += out; if (Math.abs(out) > most) most = Math.abs(out);
    }
    this.loud = Math.max(most, this.loud * 0.93); return this.loud > 2e-5;
  }
}

/** One turn of the organ's six pipes together, worked out once: a full chord of them would keep a slow computer's sound thread busy otherwise. */
const TURN = 8192, PIPES = Float32Array.from({ length: TURN + 1 }, (_, i) => [[1, 0.7], [2, 1], [3, 0.5], [4, 0.6], [6, 0.28], [8, 0.22]].reduce((sum, [m, a]) => sum + Math.sin(TAU * m * i / TURN) * a, 0));

/** Keys, organ, pad, lead and bass: a few oscillators through a filter that opens and closes. */
class Synth {
  constructor(rate, note, vel, sound) {
    this.note = note; this.rate = rate; this.sound = sound; this.held = true; this.f = hz(note); this.v = vel / 127; this.ph = new Float64Array(9).map((_, i) => sound === 'pad' || sound === 'lead' ? i * 0.137 % 1 : 0); this.env = 0; this.t = 0; this.l1 = this.l2 = this.r1 = this.r2 = 0;
    const s = { keys: [0.002, 2.6, 0, 0.16], organ: [0.004, 1, 1, 0.05], pad: [0.5, 1, 1, 0.9], lead: [0.004, 0.5, 0.7, 0.12], bass: [0.002, 0.9, 0.55, 0.07] }[sound]; [this.a, this.d, this.sus, this.r] = s; this.off = 1; this.cut = 1;
  }
  release() { this.held = false; }
  add(L, R, n, bend) {
    const { rate, sound, ph, v } = this, f = this.f * bend, step = f / rate, rel = Math.exp(-1 / (rate * this.r)); if (f > rate * 0.4) return false;
    /** A saw without the harsh top: the corner's rounded off. */
    const saw = (i, st) => { let p = ph[i] += st; if (p >= 1) p = ph[i] -= 1; let y = 2 * p - 1; if (p < st) { const x = p / st; y -= x + x - x * x - 1; } else if (p > 1 - st) { const x = (p - 1) / st; y -= x * x + x + x + 1; } return y; };
    for (let i = 0; i < n; ++i) {
      const t = this.t += 1 / rate; this.env = t < this.a ? t / this.a : this.sus + (1 - this.sus) * Math.exp(-(t - this.a) / this.d * 2.2); if (!this.held) this.off *= rel; const e = this.env * this.off; let l = 0, r = 0;
      if (sound === 'keys') { ph[0] += step; ph[1] += step * 14; ph[2] += step * 0.9995; const bell = Math.sin(TAU * ph[1]) * Math.exp(-t * 9) * v * v * 1.5, body = Math.sin(TAU * ph[2]) * Math.exp(-t * 1.6) * (0.35 + v * 1.7); l = r = Math.sin(TAU * ph[0] + body + bell * 0.32) * (0.1 + 0.9 * v) * 0.42; const w = Math.sin(TAU * 4.7 * t) * 0.22; l *= 1 + w; r *= 1 - w; }
      else if (sound === 'organ') { let p = ph[0] += step * 0.5; if (p >= 1) p = ph[0] -= 1; const x = p * TURN, k = x | 0, s = PIPES[k] + (PIPES[k + 1] - PIPES[k]) * (x - k), w = Math.sin(TAU * 6.1 * t); l = s * 0.115 * (1 + w * 0.16); r = s * 0.115 * (1 - w * 0.16); }
      else {
        let sl, sr; if (sound === 'bass') { ph[4] += step * 0.5; sl = sr = saw(0, step) * 0.55 + Math.sin(TAU * ph[4] * 2) * 0.6; } else { const w = sound === 'lead' && t > 0.25 ? 1 + Math.sin(TAU * 5.4 * t) * 0.004 * Math.min(1, (t - 0.25) * 2) : 1, a = saw(0, step * w), b = saw(1, step * w * 1.0062), c = saw(2, step * w * 0.9942), d = sound === 'pad' ? saw(3, step * 0.5) : saw(3, step * 2.003); sl = a * 0.5 + b * 0.45 + d * 0.2; sr = a * 0.5 + c * 0.45 + d * 0.2; }
        const open = sound === 'pad' ? 500 + 1500 * Math.min(1, t / 1.6) * (0.4 + v) + 200 * Math.sin(t * 1.3) : sound === 'lead' ? 1300 + 5200 * v * (0.35 + Math.exp(-t * 3)) : 160 + f * 1.5 + 2600 * v * Math.exp(-t * 9), g = 1 - Math.exp(-TAU * Math.min(open, rate * 0.2) / rate), q = sound === 'bass' ? 0.5 : 0.25;
        this.l1 += g * (sl - this.l1 + q * (this.l1 - this.l2)); this.l2 += g * (this.l1 - this.l2); this.r1 += g * (sr - this.r1 + q * (this.r1 - this.r2)); this.r2 += g * (this.r1 - this.r2);
        const loud = sound === 'pad' ? 0.24 : sound === 'lead' ? 0.3 : 0.55; l = this.l2 * loud * (0.4 + 0.6 * v); r = this.r2 * loud * (0.4 + 0.6 * v);
      }
      L[i] += l * e; R[i] += r * e;
    }
    return this.off > 1e-4 && (this.sus > 0 || this.env > 1e-4);
  }
}
/** The long low note that isn't a bass guitar at all. */
class Sub {
  constructor(rate, note, vel) { this.note = note; this.rate = rate; this.f = hz(note); this.v = vel / 127; this.held = true; this.t = 0; this.p = 0; this.off = 1; }
  release() { this.held = false; }
  add(L, R, n, bend) { const rel = Math.exp(-1 / (this.rate * 0.08)); let e = 0; for (let i = 0; i < n; ++i) { const t = this.t += 1 / this.rate; this.p += this.f * bend * (1 + 2.2 * Math.exp(-t * 55)) / this.rate; if (!this.held) this.off *= rel; e = Math.min(1, t * 500) * Math.exp(-t * 0.9) * this.off; const s = Math.tanh(Math.sin(TAU * this.p) * (1.2 + this.v * 1.3)) * 0.62 * (0.35 + 0.65 * this.v) * e; L[i] += s; R[i] += s; } return e > 1e-4; }
}

/** One hit on one piece of the kit. */
class Hit {
  constructor(rate, note, vel, sound) {
    this.note = note; this.rate = rate; this.v = (vel / 127) ** 1.3; this.t = 0; this.held = true; this.off = 1; this.stop = 1; this.box = sound === 'box'; this.ph = new Float64Array(8); this.h = 0; this.b = 0; this.b2 = 0; this.pan = { 41: 0.45, 42: -0.4, 44: -0.4, 45: 0.2, 46: -0.4, 48: -0.2, 49: -0.55, 51: 0.6, 39: 0.1 }[note] ?? 0; this.l = Math.cos((this.pan + 1) * Math.PI / 4) * 1.41; this.r = Math.sin((this.pan + 1) * Math.PI / 4) * 1.41; this.life = { 36: 0.9, 37: 0.2, 38: 0.6, 39: 0.5, 41: 1.4, 42: 0.25, 44: 0.2, 45: 1.2, 46: 1.2, 48: 1, 49: 3.4, 51: 2.6 }[note] ?? 0.5; if (this.box && note === 36) this.life = 1.8;
  }
  release() { /* a drum rings for as long as it likes */ }
  choke() { this.stop = Math.exp(-1 / (this.rate * 0.012)); }
  add(L, R, n) {
    const { rate, v, box, note, ph } = this, dt = 1 / rate, tone = (i, f) => Math.sin(TAU * (ph[i] += f * dt)), sq = (i, f) => (ph[i] = (ph[i] + f * dt) % 1) < 0.5 ? 1 : -1;
    for (let i = 0; i < n; ++i) {
      const t = this.t += dt, x = noise(); let s = 0; const hp = c => { this.h += c * (x - this.h); return x - this.h; }, band = c => { this.b += c * (x - this.b); this.b2 += c * 0.35 * (this.b - this.b2); return this.b - this.b2; };
      switch (note) {
        case 36: s = box ? Math.tanh(tone(0, 47 + 130 * Math.exp(-t * 42)) * 1.5) * Math.exp(-t * 3.2) * 0.85 + x * Math.exp(-t * 900) * 0.2 : tone(0, 52 + 95 * Math.exp(-t * 34)) * Math.exp(-t * 9) + tone(1, 104) * Math.exp(-t * 24) * 0.2 + band(0.35) * Math.exp(-t * 130) * 0.9; break;
        case 37: s = (tone(0, 1720) * 0.5 + tone(1, 820) * 0.5) * Math.exp(-t * 60) * 0.6 + hp(0.4) * Math.exp(-t * 160) * 0.3; break;
        case 38: s = box ? (tone(0, 182) + tone(1, 331) * 0.5) * Math.exp(-t * 17) * 0.45 + hp(0.3) * Math.exp(-t * 15) * 0.55 : (tone(0, 196 + 40 * Math.exp(-t * 60)) * 0.6 + tone(1, 322) * 0.3 + tone(2, 508) * 0.12) * Math.exp(-t * 20) * 0.75 + hp(0.22) * (Math.exp(-t * 14) * 0.5 + Math.exp(-t * 60) * 0.3); break;
        case 39: { const c = t < 0.034 ? Math.exp(-(t % 0.0115) * 210) : Math.exp(-(t - 0.034) * 15); s = band(0.32) * c * 1.9; break; }
        case 41: case 45: case 48: { const f = { 41: 82, 45: 118, 48: 162 }[note] * (box ? 1.1 : 1); s = (tone(0, f * (1 + 0.45 * Math.exp(-t * 26))) + tone(1, f * 1.58) * 0.25 * Math.exp(-t * 12)) * Math.exp(-t * (box ? 5 : 6.5)) * 0.8 + band(0.3) * Math.exp(-t * 70) * 0.5; break; }
        case 42: case 44: case 46: { const m = box ? (sq(0, 540) + sq(1, 800) + sq(2, 409) + sq(3, 306) + sq(4, 1057) + sq(5, 618)) / 6 : (sq(0, 3170) + sq(1, 4210) + sq(2, 5310) + sq(3, 6530) + sq(4, 7720)) / 6 + x * 0.55; this.h += 0.62 * (m - this.h); this.b += 0.5 * (m - this.h - this.b); s = (m - this.h - this.b * 0.4) * (note === 46 ? Math.exp(-t * 4.2) : Math.exp(-t * (note === 44 ? 60 : 38))) * (box ? 1.1 : 0.62); break; }
        case 49: { const m = (sq(0, 2110) + sq(1, 3230) + sq(2, 4570) + sq(3, 5830) + sq(4, 7110)) / 8 + x * 0.8; this.h += 0.42 * (m - this.h); s = (m - this.h) * (Math.exp(-t * 1.5) * 0.36 + Math.exp(-t * 14) * 0.24); break; }
        case 51: { const m = (sq(0, 2440) + sq(1, 3410) + sq(2, 4890) + sq(3, 6330)) / 7 + x * 0.22; this.h += 0.5 * (m - this.h); s = (m - this.h) * Math.exp(-t * 2.1) * 0.24 + (tone(5, 3270) * 0.14 + tone(6, 4380) * 0.08) * Math.exp(-t * 9); break; }
        default: s = 0;
      }
      this.off *= this.stop; s *= v * this.off * 0.8; L[i] += s * this.l; R[i] += s * this.r;
    }
    return this.t < this.life * 1.6 && this.off > 1e-4;
  }
}

/** The box a guitar goes through: a push into the valves, and a speaker that leaves the top and bottom off. */
class Amp {
  constructor(rate, sound) { this.drive = { clean: 1.3, crunch: 9, lead: 34, round: 1.2, pick: 2.2 }[sound] ?? 1; this.level = { clean: 0.85, crunch: 0.4, lead: 0.3, round: 1.15, pick: 0.95 }[sound] ?? 1; this.bassy = sound === 'round' || sound === 'pick'; const c = f => 1 - Math.exp(-TAU * f / rate); this.hi = c(this.bassy ? 32 : sound === 'clean' ? 75 : 130); this.lo = c(this.bassy ? 2600 : sound === 'clean' ? 6200 : 4300); this.mid = c(750); this.s = new Float64Array(8); this.echo = sound === 'lead' ? new Float32Array(Math.round(rate * 0.34)) : null; this.e = 0; }
  run(L, R, n) {
    const { s, drive, level, hi, lo, mid } = this;
    for (let i = 0; i < n; ++i) {
      let x = L[i]; s[0] += hi * (x - s[0]); x -= s[0]; x = Math.tanh(x * drive + (drive > 3 ? 0.18 : 0)) - (drive > 3 ? 0.178 : 0); if (drive > 3) { s[5] += hi * (x - s[5]); x -= s[5]; } s[1] += lo * (x - s[1]); s[2] += lo * (s[1] - s[2]); s[4] += mid * (s[2] - s[4]); x = (this.bassy ? s[2] : s[2] * 1.05 + (s[2] - s[4]) * 0.35) * level;
      if (this.echo) { const was = this.echo[this.e]; this.echo[this.e] = x + was * 0.32; this.e = (this.e + 1) % this.echo.length; L[i] = x + was * 0.2; R[i] = x + was * 0.27; } else { L[i] = x; R[i] = x; }
    }
  }
}
/** A small room, so nothing sounds as if it were played inside a cupboard. */
class Space {
  constructor(rate, much) { this.much = much; const at = ms => new Float32Array(Math.round(rate * ms / 1000)); this.lines = [29.7, 37.1, 41.1, 43.7].map(at); this.i = [0, 0, 0, 0]; this.low = [0, 0, 0, 0]; this.pre = at(12); this.p = 0; this.rest = 0; }
  run(L, R, n) {
    const { lines, i: at, low, pre, much } = this; if (!much) return;
    for (let i = 0; i < n; ++i) { const x = (L[i] + R[i]) * 0.5, late = pre[this.p]; pre[this.p] = x; this.p = (this.p + 1) % pre.length; const a = lines[0][at[0]], b = lines[1][at[1]], c = lines[2][at[2]], d = lines[3][at[3]], h = (a + b + c + d) * 0.5; [a, b, c, d].forEach((v, k) => { low[k] += 0.42 * ((v - h) * 0.76 + late - low[k]); lines[k][at[k]] = low[k]; at[k] = (at[k] + 1) % lines[k].length; }); L[i] += (a + c * 0.7 - d * 0.4) * much; R[i] += (b + d * 0.7 - c * 0.4) * much; }
  }
}
const ROOM = { grand: 0.2, felt: 0.24, upright: 0.14, keys: 0.12, organ: 0.12, pad: 0.34, lead: 0.16, bass: 0, clean: 0.2, crunch: 0.14, round: 0, pick: 0.04, sub: 0, studio: 0.13, box: 0.04 };

/** One instrument in somebody's hands. Notes go in, sound comes out. */
export class Instrument {
  constructor(rate, kind, sound) { this.rate = rate; this.kind = Object.hasOwn(SOUNDS, kind) ? kind : 'piano'; this.set(sound); this.voices = []; this.pedal = false; this.bend = 1; this.want = 1; this.waiting = []; this.kept = new Set(); this.level = 0; this.quiet = 1e9; }
  set(sound) { this.sound = SOUNDS[this.kind].some(([id]) => id === sound) ? sound : SOUNDS[this.kind][0][0]; this.amp = (this.kind === 'guitar' || this.kind === 'bass') && this.sound !== 'sub' ? new Amp(this.rate, this.sound) : null; this.space = new Space(this.rate, ROOM[this.sound] ?? 0); this.hush(); }
  hush() { this.voices = []; this.kept?.clear(); }
  /** A note now. How hard is 1 to 127; 0 lets go. A string number keeps one note to a string, as on a guitar. */
  note(note, vel, string) {
    if (note === PEDAL) { this.pedal = vel > 0; if (!this.pedal) { for (const v of this.voices) if (this.kept.has(v)) v.release(); this.kept.clear(); } return; }
    if (note === BEND) { this.want = 2 ** ((vel - 64) / 64 * 2 / 12); return; } if (note === HUSH) { for (const v of this.voices) { v.release(); v.choke?.(); } this.kept.clear(); return; }
    if (this.kind === 'drums') { if (!vel) return; if (note === 42 || note === 44) for (const v of this.voices) if (v.note === 46) v.choke(); this.start(new Hit(this.rate, note, vel, this.sound)); return; }
    if (!vel) { for (const v of this.voices) if (v.note === note && v.held && (string === undefined || v.string === string) && !this.kept.has(v)) { if (this.pedal) this.kept.add(v); else v.release(); } return; }
    for (const v of this.voices) if (string === undefined ? v.note === note : v.string === string) { v.release(); this.kept.delete(v); }
    if (this.kind === 'bass') for (const v of this.voices) v.release();
    const v = this.kind === 'piano' ? new Struck(this.rate, note, vel, this.sound) : this.kind === 'synth' ? new Synth(this.rate, note, vel, this.sound) : this.sound === 'sub' ? new Sub(this.rate, note, vel) : new Plucked(this.rate, note, vel, this.sound, this.kind === 'bass'); v.string = string; this.start(v);
  }
  start(v) { this.voices.push(v); if (this.voices.length > MOST) this.voices.splice(this.voices.findIndex(o => !o.held) >= 0 ? this.voices.findIndex(o => !o.held) : 0, 1); }
  /** For later: a list of [frame, note, vel, string]. */
  later(list) { for (const e of list) { let i = this.waiting.length; while (i && this.waiting[i - 1][0] > e[0]) --i; this.waiting.splice(i, 0, e); } if (this.waiting.length > 4000) this.waiting.splice(0, 1000); }
  /** Nothing that was still to come, and nothing left ringing on. */
  clear() { this.waiting = []; this.note(HUSH, 0); }
  /** Fills L and R, starting at this frame. */
  render(L, R, frame, n = L.length) {
    let at = 0; while (at < n) {
      while (this.waiting.length && this.waiting[0][0] <= frame + at) { const [, note, vel, string] = this.waiting.shift(); this.note(note, vel, string); }
      const next = this.waiting.length ? Math.min(n, Math.max(at + 1, this.waiting[0][0] - frame)) : n, size = Math.min(64, next - at), l = L.subarray(at, at + size), r = R.subarray(at, at + size); this.bend += (this.want - this.bend) * 0.2; l.fill(0); r.fill(0);
      for (let i = this.voices.length - 1; i >= 0; --i) if (!this.voices[i].add(l, r, size, this.bend)) { this.kept.delete(this.voices[i]); this.voices.splice(i, 1); }
      // Nothing left ringing: nothing to work out.
      if (this.voices.length) this.quiet = 0; else this.quiet += size; if (this.quiet < this.rate * 2) { this.amp?.run(l, r, size); this.space.run(l, r, size); }
      at += size;
    }
    let most = 0; for (let i = 0; i < n; ++i) { L[i] = L[i] > 0.7 || L[i] < -0.7 ? Math.sign(L[i]) * (0.7 + 0.3 * Math.tanh((Math.abs(L[i]) - 0.7) / 0.3)) : L[i]; R[i] = R[i] > 0.7 || R[i] < -0.7 ? Math.sign(R[i]) * (0.7 + 0.3 * Math.tanh((Math.abs(R[i]) - 0.7) / 0.3)) : R[i]; const a = Math.abs(L[i]) + Math.abs(R[i]); if (a > most) most = a; } this.level = Math.max(most / 2, this.level * 0.9);
  }
}
/** What was played, as sound: for tests, and for a beat that becomes a file. events: [seconds, note, vel, string]. */
export function bounce(kind, sound, events, seconds, rate = 48000) { const i = new Instrument(rate, kind, sound), n = Math.ceil(seconds * rate), L = new Float32Array(n), R = new Float32Array(n); i.later(events.map(([t, ...e]) => [Math.round(t * rate), ...e])); for (let at = 0; at < n; at += 128) i.render(L.subarray(at, Math.min(n, at + 128)), R.subarray(at, Math.min(n, at + 128)), at); return [L, R]; }

/** What was played as a MIDI file, which any DAW opens. events: [seconds, note, vel]. */
export function midiFile(events, { bpm = 120, name = 'Soul', drums = false } = {}) { return file([track(events, { bpm, name, drums, first: true })]); }
/** Several parts in one file, each on a track of its own. */
export function midiSong(parts, { bpm = 120, name = 'Soul' } = {}) { return file(parts.map((p, i) => track(p.events, { bpm, name: i ? p.name : `${name}: ${p.name}`, drums: p.drums, first: !i, ch: p.drums ? 9 : i < 9 ? i : i + 1 }))); }
const PER = 480;
function file(tracks) { return Uint8Array.from([0x4d, 0x54, 0x68, 0x64, 0, 0, 0, 6, 0, tracks.length > 1 ? 1 : 0, 0, tracks.length, PER >> 8, PER & 255, ...tracks.flatMap(out => [0x4d, 0x54, 0x72, 0x6b, out.length >>> 24 & 255, out.length >> 16 & 255, out.length >> 8 & 255, out.length & 255, ...out])]); }
function track(events, { bpm, name, drums, first, ch = drums ? 9 : 0 }) {
  const out = [], push = v => { const b = [v & 127]; while (v >>= 7) b.unshift((v & 127) | 128); out.push(...b); }, text = [...new TextEncoder().encode(name)].slice(0, 120), us = Math.round(6e7 / bpm); let was = 0;
  out.push(0, 0xff, 3, text.length, ...text); if (first) out.push(0, 0xff, 0x51, 3, us >> 16 & 255, us >> 8 & 255, us & 255);
  const all = []; for (const [t, note, vel] of events) { const at = Math.max(0, Math.round(t * bpm / 60 * PER)); if (note < 128) { all.push([at, vel ? 0x90 | ch : 0x80 | ch, note, vel]); if (drums && vel) all.push([at + 60, 0x80 | ch, note, 0]); } else if (note === PEDAL) all.push([at, 0xb0 | ch, 64, vel ? 127 : 0]); else if (note === BEND) { const b = Math.min(16383, Math.round(vel * 128)); all.push([at, 0xe0 | ch, b & 127, b >> 7]); } }
  all.sort((a, b) => a[0] - b[0]); for (const [at, ...e] of all) { push(at - was); was = at; out.push(...e); } out.push(0, 0xff, 0x2f, 0); return out;
}
