// The sounds of games: cards, tiles, chips and hands, and a ball, a rim and a net. They're made here, a few thousandths of a second of work each, and have an output of their own,
// so nothing passes through the one that carries voices and music.
const RATE = 48000, { sin, exp, PI, random } = Math;
const made = (seconds, at) => { const out = new Float32Array(Math.round(seconds * RATE)); for (let i = 0; i < out.length; ++i) out[i] = at(i / RATE); return out; };
const noise = (soft, last = 0) => () => last += (random() * 2 - 1 - last) * soft, min1 = v => v < 1 ? v : 1, ring = (hz, fade) => t => sin(2 * PI * hz * t) * exp(-t * fade);
const MAKE = {
  slap() { const n = noise(0.45), body = ring(115, 26), wood = ring(240, 48); return made(0.24, t => n() * exp(-t * 95) * 1.3 + body(t) * 0.75 + wood(t) * 0.3); },
  lay() { const n = noise(0.5); return made(0.09, t => n() * exp(-t * 85) * 0.7); },
  slide() { const n = noise(0.3); return made(0.13, t => n() * sin(PI * t / 0.13) ** 2 * 0.5); },
  clack() { const n = noise(0.8), a = ring(1850, 85), b = ring(2900, 120), c = ring(310, 42); return made(0.16, t => n() * exp(-t * 260) * 0.9 + a(t) * 0.45 + b(t) * 0.25 + c(t) * 0.55); },
  chips() { const hits = [0, 0.028, 0.051, 0.083].map(s => [s, ring(3700 + random() * 900, 95), ring(5600 + random() * 900, 130)]); return made(0.2, t => hits.reduce((n, [s, a, b]) => t < s ? n : n + a(t - s) * 0.3 + b(t - s) * 0.2, 0)); },
  knock() { const a = ring(165, 34), b = ring(420, 70), n = noise(0.4), one = t => t < 0 ? 0 : a(t) * 0.9 + b(t) * 0.35; return made(0.42, t => one(t) + one(t - 0.17) + n() * exp(-t * 200) * 0.4); },
  bounce() { const n = noise(0.2), a = ring(92, 24), b = ring(188, 46), c = ring(760, 70); return made(0.22, t => a(t) * 0.95 + b(t) * 0.35 + c(t) * 0.05 + n() * exp(-t * 130) * 0.4); }, swish() { const n = noise(0.55), low = noise(0.12); return made(0.34, t => (n() - low()) * sin(PI * min1(t / 0.34)) ** 1.5 * (0.4 + 0.3 * sin(t * 90)) * 0.9); },
  rim() { const list = [[432, 7, 0.4], [1090, 9, 0.28], [1765, 13, 0.2], [2610, 18, 0.12]].map(([hz, f, v]) => [ring(hz, f), v]), n = noise(0.7); return made(0.6, t => list.reduce((s, [r, v]) => s + r(t) * v, 0) + n() * exp(-t * 160) * 0.5); },
  slam() { const list = [[208, 6, 0.4], [433, 8, 0.3], [1088, 11, 0.16], [1770, 14, 0.1]].map(([hz, f, v]) => [ring(hz, f), v]), body = ring(74, 11), n = noise(0.35), late = noise(0.5); return made(0.95, t => body(t) * 0.9 + list.reduce((s, [r, v]) => s + r(t) * v, 0) + n() * exp(-t * 45) * 1.1 + (t > 0.1 ? late() * exp(-(t - 0.1) * 9) * (0.5 + 0.5 * sin(t * 160)) * 0.16 : 0)); },
  kick() { const n = noise(0.3), a = ring(82, 30), b = ring(210, 60); return made(0.16, t => a(t) * 0.95 + b(t) * 0.35 + n() * exp(-t * 120) * 0.7); }, board() { const n = noise(0.35), a = ring(118, 17), b = ring(260, 26); return made(0.3, t => a(t) * 0.7 + b(t) * 0.35 + n() * exp(-t * 60) * 0.6); }, post() { const a = ring(640, 8), b = ring(1490, 12), n = noise(0.6); return made(0.5, t => a(t) * 0.45 + b(t) * 0.25 + n() * exp(-t * 170) * 0.5); },
  net() { const n = noise(0.4); return made(0.4, t => n() * exp(-t * 9) * min1(t * 60) * 0.7); }, whistle() { return made(0.5, t => sin(2 * PI * (2350 + 60 * sin(t * 190)) * t) * min1(t * 60) * min1((0.5 - t) * 14) * 0.32); }, crowd() { const n = noise(0.12), m = noise(0.3); return made(2.2, t => (n() * 1.8 + m() * 0.4) * min1(t * 3) * exp(-t * 1.2) * (0.8 + 0.2 * sin(t * 23))); },
  flipper() { const n = noise(0.6), a = ring(150, 55), b = ring(620, 120); return made(0.09, t => a(t) * 0.7 + b(t) * 0.3 + n() * exp(-t * 190) * 0.8); }, bumper() { const n = noise(0.5), a = ring(105, 22), b = ring(330, 50), c = ring(1240, 26); return made(0.2, t => a(t) * 0.9 + b(t) * 0.4 + c(t) * 0.12 + n() * exp(-t * 130) * 0.8); }, target() { const n = noise(0.8), a = ring(880, 45), b = ring(1730, 60); return made(0.14, t => a(t) * 0.45 + b(t) * 0.25 + n() * exp(-t * 210) * 0.9); },
  ding() { const a = ring(1318, 9), b = ring(2637, 14); return made(0.45, t => a(t) * 0.34 + b(t) * 0.16); }, tick() { const a = ring(2100, 160), n = noise(0.8); return made(0.05, t => a(t) * 0.3 + n() * exp(-t * 400) * 0.6); }, thud() { const a = ring(62, 18), n = noise(0.2); return made(0.25, t => a(t) + n() * exp(-t * 60) * 0.5); }, launch() { const n = noise(0.3), a = ring(180, 30); return made(0.28, t => a(t) * 0.7 + n() * exp(-t * 14) * 0.35); }, drain() { return made(0.6, t => sin(2 * PI * (300 - 330 * t) * t) * exp(-t * 4.5) * 0.4); },
  chime() { const notes = [[0, 659], [0.09, 880], [0.18, 1319]].map(([s, hz]) => [s, ring(hz, 7), ring(hz * 2, 11)]); return made(0.8, t => notes.reduce((n, [s, a, b]) => t < s ? n : n + a(t - s) * 0.26 + b(t - s) * 0.1, 0)); }, jackpot() { const notes = [523, 659, 784, 1047, 1319, 1047, 1319, 1568].map((hz, i) => [i * 0.085, ring(hz, 6), ring(hz * 2, 9)]); return made(1.5, t => notes.reduce((n, [s, a, b]) => t < s ? n : n + a(t - s) * 0.24 + b(t - s) * 0.1, 0)); },
  smack() { const n = noise(0.6), a = ring(260, 40); return made(0.18, t => n() * exp(-t * 70) * 1.2 + a(t) * 0.5); }, fall() { const n = noise(0.15), a = ring(70, 16); return made(0.35, t => a(t) * 0.9 + n() * exp(-t * 22) * 0.8); } };
let context = null; const kept = new Map();
/** Plays one. `loud` is 0 to 1 and `side` is -1 (left) to 1. */
export function sound(name, loud = 0.5, side = 0) {
  try {
    context ??= new AudioContext({ latencyHint: 'balanced' }); if (context.state === 'suspended') context.resume();
    if (!kept.has(name)) { const data = MAKE[name](), b = context.createBuffer(1, data.length, RATE); b.copyToChannel(data, 0); kept.set(name, b); }
    const s = context.createBufferSource(), g = context.createGain(), p = context.createStereoPanner(); s.buffer = kept.get(name); s.playbackRate.value = 0.93 + random() * 0.14; g.gain.value = 0.42 * loud; p.pan.value = Math.max(-0.8, Math.min(0.8, side)); s.connect(g).connect(p).connect(context.destination); s.start();
  } catch { /* no sound card, no sound */ }
}
export function hush() { context?.close().catch(() => {}); context = null; kept.clear(); }
