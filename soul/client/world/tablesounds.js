// The sounds of a table: cards, tiles, chips and hands. They're made here, a few thousandths of a second of work each, and have an output of their own,
// so nothing passes through the one that carries voices and music.
const RATE = 48000, { sin, exp, PI, random } = Math;
const made = (seconds, at) => { const out = new Float32Array(Math.round(seconds * RATE)); for (let i = 0; i < out.length; ++i) out[i] = at(i / RATE); return out; };
const noise = (soft, last = 0) => () => last += (random() * 2 - 1 - last) * soft, ring = (hz, fade) => t => sin(2 * PI * hz * t) * exp(-t * fade);
const MAKE = {
  slap() { const n = noise(0.45), body = ring(115, 26), wood = ring(240, 48); return made(0.24, t => n() * exp(-t * 95) * 1.3 + body(t) * 0.75 + wood(t) * 0.3); },
  lay() { const n = noise(0.5); return made(0.09, t => n() * exp(-t * 85) * 0.7); },
  slide() { const n = noise(0.3); return made(0.13, t => n() * sin(PI * t / 0.13) ** 2 * 0.5); },
  clack() { const n = noise(0.8), a = ring(1850, 85), b = ring(2900, 120), c = ring(310, 42); return made(0.16, t => n() * exp(-t * 260) * 0.9 + a(t) * 0.45 + b(t) * 0.25 + c(t) * 0.55); },
  chips() { const hits = [0, 0.028, 0.051, 0.083].map(s => [s, ring(3700 + random() * 900, 95), ring(5600 + random() * 900, 130)]); return made(0.2, t => hits.reduce((n, [s, a, b]) => t < s ? n : n + a(t - s) * 0.3 + b(t - s) * 0.2, 0)); },
  knock() { const a = ring(165, 34), b = ring(420, 70), n = noise(0.4), one = t => t < 0 ? 0 : a(t) * 0.9 + b(t) * 0.35; return made(0.42, t => one(t) + one(t - 0.17) + n() * exp(-t * 200) * 0.4); } };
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
