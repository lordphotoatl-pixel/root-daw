// What a fight sounds like: air, gloves on a guard, a body hitting the ground, a bell. Made here, a moment's work each,
// and played through an output of their own like the sounds of the games, so nothing passes through the one that carries voices and music.
const RATE = 48000, { sin, exp, PI, random, min, max } = Math;
const made = (seconds, at) => { const out = new Float32Array(Math.round(seconds * RATE)); for (let i = 0; i < out.length; ++i) out[i] = at(i / RATE); return out; };
const noise = (soft, last = 0) => () => last += (random() * 2 - 1 - last) * soft, ring = (hz, fade) => t => sin(2 * PI * hz * t) * exp(-t * fade);
const MAKE = {
  swing() { const n = noise(0.32), low = noise(0.07); return made(0.19, t => (n() - low()) * sin(PI * t / 0.19) ** 2 * 0.62); },
  heavy() { const n = noise(0.2), low = noise(0.04); return made(0.3, t => (n() - low()) * sin(PI * t / 0.3) ** 2 * 0.85); },
  hit() { const n = noise(0.55), a = ring(150, 30), b = ring(72, 19); return made(0.24, t => n() * exp(-t * 80) * 1.1 + a(t) * 0.55 + b(t) * 0.8); },
  crack() { const n = noise(0.7), m = noise(0.18), a = ring(56, 9.5), b = ring(128, 22); return made(0.46, t => n() * exp(-t * 66) * 1.2 + m() * exp(-t * 20) * 0.85 + a(t) * 1.05 + b(t) * 0.45); },
  block() { const n = noise(0.22), a = ring(128, 40); return made(0.15, t => n() * exp(-t * 60) * 1.1 + a(t) * 0.5); },
  broken() { const n = noise(0.6), a = ring(410, 13), b = ring(205, 12); return made(0.42, t => n() * exp(-t * 38) * 0.8 + a(t * (1 - t * 0.5)) * 0.35 + b(t) * 0.4); },
  floor() { const n = noise(0.12), a = ring(58, 12), b = ring(96, 20), late = noise(0.3); return made(0.5, t => a(t) * 0.95 + b(t) * 0.4 + n() * exp(-t * 26) * 0.9 + (t > 0.13 ? late() * exp(-(t - 0.13) * 22) * 0.3 : 0)); },
  bell() { const list = [[1046, 3.2, 0.26], [2093, 4.6, 0.14], [2794, 6, 0.1], [4430, 9, 0.05]].map(([hz, f, v]) => [ring(hz, f), v]), n = noise(0.8); return made(1.3, t => list.reduce((s, [r, v]) => s + r(t) * v, 0) + n() * exp(-t * 300) * 0.4); } };
let context = null; const kept = new Map();
/** loud is 0 to 1, up to 1.5 for a hit; side -1 (left) to 1. */
export function sound(name, loud = 0.6, side = 0) {
  try {
    context ??= new AudioContext({ latencyHint: 'balanced' }); if (context.state === 'suspended') context.resume();
    if (!kept.has(name)) { const data = MAKE[name](), b = context.createBuffer(1, data.length, RATE); b.copyToChannel(data, 0); kept.set(name, b); }
    const s = context.createBufferSource(), g = context.createGain(), p = context.createStereoPanner(); s.buffer = kept.get(name); s.playbackRate.value = name === 'bell' ? 1 : 0.92 + random() * 0.16; g.gain.value = 0.42 * loud; p.pan.value = max(-0.7, min(0.7, side)); s.connect(g).connect(p).connect(context.destination); s.start();
  } catch { /* no sound card, no sound */ }
}
export function hush() { context?.close().catch(() => {}); context = null; kept.clear(); }
