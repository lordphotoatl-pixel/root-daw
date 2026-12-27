// Paints the back alley's wall: one big piece, throw-ups, tags and drips over old buffed paint. Every letter is drawn here, stroke by stroke.
//   node tools/graffiti.mjs            makes client/pictures/graffiti.jpg and graffiti-shape.jpg, which says where there's paint
//   node tools/graffiti.mjs <file.png> makes a picture of it on dark brick, for checking
import http from 'node:http';
import path from 'node:path';
import { writeFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { openBrowser } from '../tests/sports.browser.mjs';
const soul = path.join(path.dirname(fileURLToPath(import.meta.url)), '..'), look = process.argv[2];
const page = `
const W = 4096, H = 1024, { PI, sin, cos, atan2, hypot } = Math; let seed = 12; const r = () => (seed = (seed * 16807) % 2147483647) / 2147483647, between = (a, b) => a + (b - a) * r();
const c = document.createElement('canvas'); c.width = W; c.height = H; const g = c.getContext('2d'); g.lineCap = g.lineJoin = 'round';
// Letters as a hand draws them: strokes of points from 0,0 at the top left to 1,1. 'c' strokes are curved through their points.
const L = {
  R: [['c', [.12, 1], [.14, .5], [.1, .05]], ['c', [.1, .08], [.62, -.02], [.86, .24], [.62, .5], [.2, .54]], ['c', [.42, .54], [.66, .78], [1.02, 1.02]]],
  U: [['c', [.08, .0], [.06, .5], [.2, .94], [.56, .98], [.84, .84], [.9, .4], [.9, .02]]],
  M: [['l', [.0, 1], [.12, .04], [.5, .62], [.88, .02], [1.04, 1]]],
  B: [['c', [.12, 1], [.12, .5], [.1, .02]], ['c', [.1, .05], [.6, .0], [.78, .22], [.5, .46], [.16, .48]], ['c', [.4, .48], [.86, .56], [.9, .82], [.56, 1.0], [.1, .97]]],
  L: [['c', [.14, .0], [.12, .5], [.1, .92]], ['c', [.1, .94], [.5, .98], [.92, .86]]],
  E: [['c', [.86, .06], [.4, .0], [.12, .16], [.1, .5], [.14, .86], [.44, 1.0], [.92, .92]], ['c', [.14, .5], [.4, .5], [.72, .46]]],
  D: [['c', [.12, 1], [.12, .5], [.08, .02]], ['c', [.08, .05], [.62, .02], [.94, .36], [.84, .82], [.42, 1.0], [.1, .97]]],
  O: [['c', [.52, .0], [.14, .16], [.04, .56], [.26, .94], [.62, .98], [.92, .7], [.9, .28], [.52, .0]]],
  A: [['c', [.02, 1], [.24, .5], [.5, .0]], ['c', [.5, .0], [.76, .5], [.98, 1]], ['l', [.24, .66], [.78, .62]]],
  S: [['c', [.88, .14], [.52, -.02], [.14, .16], [.24, .44], [.66, .54], [.88, .78], [.56, 1.0], [.1, .88]]],
  K: [['c', [.12, .0], [.14, .5], [.1, 1]], ['l', [.86, .02], [.2, .52]], ['c', [.34, .44], [.66, .7], [.98, 1.02]]],
  N: [['l', [.06, 1], [.12, .02], [.84, .98], [.92, .0]]], T: [['c', [.0, .08], [.5, .02], [1, .06]], ['c', [.5, .06], [.52, .5], [.46, 1]]], H: [['c', [.1, .0], [.12, .5], [.08, 1]], ['c', [.88, .0], [.9, .5], [.88, 1]], ['l', [.12, .52], [.88, .48]]], I: [['c', [.5, .0], [.52, .5], [.48, 1]]], G: [['c', [.9, .16], [.5, -.02], [.1, .22], [.06, .66], [.36, .98], [.82, .9], [.88, .58], [.5, .56]]], Y: [['c', [.04, .0], [.26, .4], [.52, .52]], ['c', [.98, .0], [.7, .5], [.3, 1.04]]], P: [['c', [.12, 1.02], [.12, .5], [.08, .02]], ['c', [.08, .05], [.66, -.02], [.9, .28], [.6, .56], [.18, .58]]], V: [['l', [.02, .0], [.46, 1], [.98, .0]]], W: [['l', [.0, .0], [.24, 1], [.52, .34], [.76, 1], [1.04, .0]]], C: [['c', [.9, .16], [.5, -.02], [.1, .22], [.06, .66], [.36, .98], [.88, .86]]], Z: [['l', [.06, .06], [.92, .02], [.08, .98], [.98, .94]]], 8: [['c', [.5, .46], [.16, .24], [.5, .0], [.84, .22], [.5, .46], [.1, .74], [.5, 1.0], [.92, .74], [.5, .46]]], 0: [['c', [.52, .0], [.14, .16], [.04, .56], [.26, .94], [.62, .98], [.92, .7], [.9, .28], [.52, .0]]], 3: [['c', [.1, .1], [.54, -.02], [.84, .22], [.44, .46], [.88, .68], [.6, 1.0], [.06, .9]]],
};
/** A stroke's points close together, curved if it's curved, put where it goes. */
function run([kind, ...p], put) {
  const out = []; if (kind === 'l') { for (let i = 0; i < p.length - 1; ++i) for (let k = 0; k < 12; ++k) out.push(put(p[i][0] + (p[i + 1][0] - p[i][0]) * k / 12, p[i][1] + (p[i + 1][1] - p[i][1]) * k / 12)); out.push(put(...p.at(-1))); return out; }
  const at = i => p[Math.max(0, Math.min(p.length - 1, i))]; for (let i = 0; i < p.length - 1; ++i) for (let k = 0; k < 14; ++k) { const t = k / 14, [a, b, d, e] = [at(i - 1), at(i), at(i + 1), at(i + 2)], q = n => 0.5 * (2 * b[n] + (d[n] - a[n]) * t + (2 * a[n] - 5 * b[n] + 4 * d[n] - e[n]) * t * t + (3 * b[n] - a[n] - 3 * d[n] + e[n]) * t ** 3); out.push(put(q(0), q(1))); } out.push(put(...p.at(-1))); return out;
}
const trace = (s, more) => { const p = new Path2D(); p.moveTo(...s[0]); for (const q of s.slice(1)) p.lineTo(...q); if (more) p.addPath(more); return p; };
const spray = (x, y, s, colour, n = 160) => { g.fillStyle = colour; for (let i = 0; i < n; ++i) { const a = r() * 7, d = s * Math.sqrt(-Math.log(1 - r() * .98)) * .6; g.globalAlpha = between(.25, .9); g.beginPath(); g.arc(x + cos(a) * d, y + sin(a) * d, between(.5, 2.4), 0, 7); g.fill(); } g.globalAlpha = 1; };
const cloud = (x, y, s, colour, a = .8) => { const l = g.createRadialGradient(x, y, 0, x, y, s); l.addColorStop(0, colour); l.addColorStop(.55, colour + 'aa'); l.addColorStop(1, colour + '00'); g.globalAlpha = a; g.fillStyle = l; g.fillRect(x - s, y - s, s * 2, s * 2); g.globalAlpha = 1; spray(x, y, s, colour, s * .7 | 0); };
const drip = (x, y, l, w, colour) => { g.strokeStyle = colour; g.lineWidth = w; g.beginPath(); g.moveTo(x, y); g.quadraticCurveTo(x + between(-2, 2), y + l / 2, x + between(-1, 1), y + l); g.stroke(); g.fillStyle = colour; g.beginPath(); g.ellipse(x, y + l, w * .72, w * 1.15, 0, 0, 7); g.fill(); };

/** Fat bubble letters done fast: each sits over the last with its own black edge. */
function throwUp(word, x, y, size, { fill, edge = '#0b0c0f', shade, shine = '#ffffff', fat = .34, tilt = -.05, back }) {
  const letters = [...word].map((ch, i) => { const s = size * between(.94, 1.1), ox = x + i * size * .74, oy = y + between(-.07, .07) * size, lean = between(-.1, .1), put = (u, v) => { const px = (u - .5) * s * .66, py = (v - .5) * s * .82; return [ox + px * cos(lean) - py * sin(lean) + (oy + py) * 0, oy + py * cos(lean) + px * sin(lean) + (ox + px - x) * tilt]; }; return { s, ways: L[ch].map(k => trace(run(k, put))), runs: L[ch].map(k => run(k, put)) }; });
  if (back) for (const l of letters) for (const w of l.ways) { g.strokeStyle = back; g.lineWidth = l.s * fat + size * .2; g.stroke(w); }
  for (const l of letters) { for (let k = 14; k > 0; k -= 2) { g.save(); g.translate(k * size * .0065, k * size * .0075); g.strokeStyle = shade; g.lineWidth = l.s * fat + size * .045; for (const w of l.ways) g.stroke(w); g.restore(); } g.strokeStyle = edge; g.lineWidth = l.s * fat + size * .055; for (const w of l.ways) g.stroke(w);
    const f = g.createLinearGradient(0, y - size * .6, 0, y + size * .6); fill.forEach((q, i) => f.addColorStop(i / (fill.length - 1), q)); g.strokeStyle = f; g.lineWidth = l.s * fat; for (const w of l.ways) g.stroke(w);
    // The line inside where strokes meet, and the shine.
    g.strokeStyle = edge; g.lineWidth = size * .018; for (const s of l.runs.slice(1)) { const [a, b] = [s[0], s[3] ?? s[1]], t = atan2(b[1] - a[1], b[0] - a[0]); g.beginPath(); g.arc(a[0] + cos(t) * l.s * .1, a[1] + sin(t) * l.s * .1, l.s * fat * .34, t - .9, t + .5); g.stroke(); }
    g.strokeStyle = shine; g.lineWidth = size * .03; for (const s of l.runs.slice(0, 1)) { const cut = s.slice(s.length * .12 | 0, s.length * .4 | 0).map(([a, b]) => [a - l.s * fat * .26, b - l.s * fat * .16]); if (cut.length > 1) g.stroke(trace(cut)); g.beginPath(); const q = s[s.length * .55 | 0]; g.arc(q[0] - l.s * fat * .26, q[1] - l.s * fat * .12, size * .016, 0, 7); g.stroke(); } }
}
/** The big one: hard-edged letters locked into each other, with arrows, a deep side and a glow round it all. */
function piece(word, x, y, size) {
  const n = word.length, step = size * .72, letters = [...word].map((ch, i) => {
    const s = size * (1 + .16 * Math.abs(i - (n - 1) / 2) / n * 2), ox = x + (i - (n - 1) / 2) * step, lean = [-.16, .1, -.06, .12, -.1, .15][i % 6], oy = y + [-.05, .05, -.03, .06, -.04, .03][i % 6] * size, put = (u, v) => { const px = (u - .5) * s * .74 + (.5 - v) * s * .1, py = (v - .5) * s; return [ox + px * cos(lean) - py * sin(lean), oy + py * cos(lean) + px * sin(lean)]; };
    // A broad flat nib, so downstrokes are heavy and the ends are cut sharp.
    const nib = [cos(-.5) * s * .15, sin(-.5) * s * .15], body = new Path2D(), runs = L[ch].map(k => run(k, put));
    for (const q of runs) for (let j = 0; j < q.length - 1; ++j) { const [a, b] = [q[j], q[j + 1]], f = new Path2D(), cross = (b[0] - a[0]) * nib[1] - (b[1] - a[1]) * nib[0], m = cross > 0 ? 1 : -1; f.moveTo(a[0] - nib[0] * m, a[1] - nib[1] * m); f.lineTo(b[0] - nib[0] * m, b[1] - nib[1] * m); f.lineTo(b[0] + nib[0] * m, b[1] + nib[1] * m); f.lineTo(a[0] + nib[0] * m, a[1] + nib[1] * m); f.closePath(); body.addPath(f); }
    // Arrows shoot off some of the ends.
    const ends = { 0: [[runs[0][0], runs[0][4]], [runs.at(-1).at(-1), runs.at(-1).at(-5)]], 2: [[runs[0].at(-1), runs[0].at(-5)]], 3: [[runs[0].at(-1), runs[0].at(-5)]], 5: [[runs[0].at(-1), runs[0].at(-5)], [runs[0][0], runs[0][4]]] }[i] ?? [];
    for (const [tip, from] of ends) { const a = atan2(tip[1] - from[1], tip[0] - from[0]), at = (d, o) => [tip[0] + cos(a) * d * s - sin(a) * o * s, tip[1] + sin(a) * d * s + cos(a) * o * s], f = new Path2D(), pts = [at(-.03, -.08), at(.13, -.07), at(.1, -.19), at(.37, .01), at(.1, .2), at(.13, .08), at(-.03, .08)]; f.moveTo(...pts[0]); for (const p of pts.slice(1)) f.lineTo(...p); f.closePath(); body.addPath(f); }
    return { s, body, runs };
  });
  g.lineJoin = 'round'; const all = (fn, back) => (back ? [...letters].reverse() : letters).forEach(fn);
  all(l => { g.strokeStyle = '#7ff0e2'; g.lineWidth = size * .2; g.globalAlpha = .9; g.stroke(l.body); g.globalAlpha = 1; }); all(l => { g.strokeStyle = '#0a0b0e'; g.lineWidth = size * .15; g.stroke(l.body); });
  const DEEP = 34; all(l => { for (let k = DEEP; k > 0; k -= 2) { g.save(); g.translate(-k * size * .0042, k * size * .0052); g.fillStyle = g.strokeStyle = k > DEEP - 4 ? '#0a0b0e' : k % 8 < 3 ? '#3a1550' : '#5b2280'; g.lineWidth = size * .035; g.stroke(l.body); g.fill(l.body); g.restore(); } });
  [0, 2, 4, 1, 3, 5].filter(i => i < n).forEach(i => { const l = letters[i]; g.strokeStyle = '#0a0b0e'; g.lineWidth = size * .058; g.stroke(l.body); g.save(); g.clip(l.body);
    const f = g.createLinearGradient(0, y - size * .62, 0, y + size * .62); [['0', '#fff3a0'], ['.24', '#ffc02e'], ['.5', '#ff6a2b'], ['.74', '#e0263f'], ['1', '#8e1246']].forEach(([a, b]) => f.addColorStop(+a, b)); g.fillStyle = f; g.fillRect(x - W, y - size * 1.5, W * 2, size * 3);
    // Fades, dots, cracks and bars inside the letters.
    for (let k = 0; k < 26; ++k) { const px = x + (i - (n - 1) / 2) * step + between(-.55, .55) * size, py = y + between(-.6, .6) * size, s = between(.012, .05) * size; g.globalAlpha = .75; g.fillStyle = r() > .5 ? '#fff6c8' : '#b3123f'; g.beginPath(); g.arc(px, py, s, 0, 7); g.fill(); } g.globalAlpha = .55; g.strokeStyle = '#7a0f3a'; g.lineWidth = size * .014; for (let k = 0; k < 5; ++k) { let px = x + (i - (n - 1) / 2) * step + between(-.4, .4) * size, py = y + between(-.1, .5) * size; g.beginPath(); g.moveTo(px, py); for (let q = 0; q < 4; ++q) g.lineTo(px += between(-.08, .08) * size, py += between(.03, .1) * size); g.stroke(); } g.globalAlpha = 1; g.restore();
    g.save(); g.clip(l.body); g.translate(size * .014, size * .017); g.strokeStyle = 'rgba(255,255,255,.88)'; g.lineWidth = size * .016; g.globalCompositeOperation = 'source-atop'; for (const q of l.runs) { const cut = q.slice(1, q.length * .5 | 0).map(([a, b]) => [a - l.s * .085, b + l.s * .015]); if (cut.length > 1) g.stroke(trace(cut)); } g.restore();
  });
  // Stars of light on the corners.
  for (const [u, v, s] of [[-2.05, -.5, .2], [.62, -.6, .15], [1.95, -.34, .22]]) { const px = x + u * step, py = y + v * size; g.fillStyle = '#ffffff'; g.beginPath(); for (let k = 0; k < 8; ++k) { const a = k * PI / 4, d = (k % 2 ? .13 : 1) * s * size; g.lineTo(px + cos(a) * d, py + sin(a) * d); } g.fill(); cloud(px, py, s * size * .5, '#ffffff', .5); }
}
/** Somebody's name, fast, with one can: thin, leaning, running into itself. */
function tag(word, x, y, size, colour, { lean = .24, w = .085, up = -.07, under = true, halo = false, crown = false, drips = 4 } = {}) {
  const put = i => (u, v) => { const px = i * size * .62 + (u - .5) * size * .6 + (.5 - v) * size * lean, py = (v - .5) * size * (i ? .84 : 1.2); return [x + px + sin(v * 9 + i) * size * .012, y + py + px * up]; }, runs = []; let i = 0; for (const ch of word) { if (ch !== ' ') runs.push(...L[ch].map(k => run(k, put(i)))); i += ch === ' ' ? .55 : 1; }
  const far = i * size * .62; if (under) runs.push(run(['c', [-.2, .0], [.3, .06], [.75, -.05], [1.06, .02], [.6, .12], [.3, .16]], (u, v) => [x + u * far - size * .2, y + size * .78 + v * size + u * far * up])); if (crown) runs.push(run(['l', [0, 1], [-.08, .1], [.25, .6], [.5, 0], [.75, .6], [1.08, .1], [1, 1], [0, 1]], (u, v) => [x + (u - .2) * size * .9, y - size * 1.22 + v * size * .42]));
  for (const pass of halo ? [1, 0] : [0]) for (const q of runs) for (let j = 0; j < q.length - 1; ++j) { const v = hypot(q[j + 1][0] - q[j][0], q[j + 1][1] - q[j][1]) / size; g.strokeStyle = pass ? halo : colour; g.lineWidth = size * (w * (1.25 - Math.min(.6, v * 4)) + (pass ? .09 : 0)); g.beginPath(); g.moveTo(...q[j]); g.lineTo(...q[j + 1]); g.stroke(); }
  for (let k = 0; k < drips; ++k) { const q = runs[r() * runs.length | 0], p = q[r() * q.length | 0]; drip(...p, size * between(.25, .95), size * between(.022, .04), colour); } for (const q of runs) if (r() > .4) spray(...q[0], size * .13, colour, 26);
}
/** A face in a hood, all shadow but the eyes. */
function hood(x, y, s) {
  g.save(); g.translate(x, y); g.scale(s, s); cloud(0, -40, 330, '#2ab5a6', .75); const edge = '#0a0b0e', p = d => new Path2D(d);
  const coat = p('M-250 330C-262 190-214 118-150 84C-190-30-168-210 -10-262C32-276 74-262 104-236C188-168 204-26 158 86C226 116 268 196 258 330Z'), hole = p('M-104 58C-140-44-112-164 4-182C112-172 140-46 106 62C62 126-60 128-104 58Z');
  g.lineWidth = 30; g.strokeStyle = edge; g.stroke(coat); const f = g.createLinearGradient(-200, -200, 200, 300); f.addColorStop(0, '#ff5a6b'); f.addColorStop(.5, '#d0243c'); f.addColorStop(1, '#5e0f2c'); g.fillStyle = f; g.fill(coat); g.save(); g.clip(coat); g.strokeStyle = '#7e1430'; g.lineWidth = 12; for (const d of ['M-150 84C-120 150-60 190 0 196', 'M158 86C130 150 70 190 6 196', 'M-190 330C-180 250-150 200-120 170', 'M196 330C190 250 160 200 128 170', 'M-128-120C-150-60-150 0-134 50', 'M20-262C60-240 128-170 144-60']) g.stroke(p(d)); g.strokeStyle = 'rgba(255,220,215,.8)'; g.lineWidth = 9; g.stroke(p('M-152-70C-140-170-84-226-20-240')); g.restore();
  g.lineWidth = 22; g.strokeStyle = edge; g.stroke(hole); g.fillStyle = '#14080f'; g.fill(hole);
  // A bandana over the nose and down, with a pattern, and two hard eyes.
  g.save(); g.clip(hole); g.fillStyle = '#e8edf0'; g.fill(p('M-140-22C-60-4 60-4 140-26L130 130L-130 130Z')); g.fillStyle = '#b9c6cf'; g.fill(p('M-140 40C-60 86 60 86 140 36L130 130L-130 130Z')); g.strokeStyle = edge; g.lineWidth = 11; g.stroke(p('M-140-22C-60-4 60-4 140-26')); g.lineWidth = 6; for (const d of ['M-50 0C-40 40-20 70 0 104', 'M54 0C44 40 22 74 4 104', 'M0-6L2 40']) g.stroke(p(d)); g.fillStyle = '#d0243c'; for (const [a, b] of [[-76, 30], [-34, 52], [34, 50], [78, 26], [0, 78]]) { g.beginPath(); g.ellipse(a, b, 9, 5, .6, 0, 7); g.ellipse(a, b, 5, 9, .6, 0, 7); g.fill(); }
  for (const m of [-1, 1]) { g.save(); g.scale(m, 1); g.shadowColor = '#ffe45c'; g.shadowBlur = 26; g.fillStyle = '#ffe45c'; g.fill(p('M18-52C36-88 74-102 98-104C100-76 72-48 18-52Z')); g.shadowBlur = 0; g.fillStyle = edge; g.beginPath(); g.arc(56, -72, 9, 0, 7); g.fill(); g.restore(); } g.restore(); for (const m of [-60, 58]) { g.strokeStyle = '#e8edf0'; g.lineWidth = 11; g.stroke(p('M' + m + ' 122C' + (m - 4) + ' 160 ' + (m + 8) + ' 190 ' + m + ' 236')); } g.restore();
}
const arrow = (x, y, a, s, colour) => { g.save(); g.translate(x, y); g.rotate(a); g.strokeStyle = colour; g.lineWidth = s * .12; g.beginPath(); g.moveTo(-s, 0); g.quadraticCurveTo(0, -s * .3, s, 0); g.moveTo(s * .55, -s * .38); g.lineTo(s, 0); g.lineTo(s * .5, s * .3); g.stroke(); g.restore(); };

window.paint = () => {
  // Years of paint under it: squares rolled over old names, and names over those.
  for (const [x, y, w, h, q] of [[60, 420, 520, 380, '#4d565d'], [700, 250, 420, 300, '#5c5048'], [3180, 330, 560, 420, '#46525a'], [2700, 640, 420, 260, '#5b5f63'], [3620, 200, 380, 340, '#4a4246']]) { g.globalAlpha = .7; g.fillStyle = q; for (let i = 0; i < 9; ++i) { g.beginPath(); g.roundRect(x + between(-16, 16), y + i * h / 9, w + between(-30, 30), h / 9 + 9, 8); g.fill(); } g.globalAlpha = 1; }
  tag('NO SLEEP', 150, 330, 120, '#cfd8de', { up: -.05, drips: 3 }); tag('KID 8', 3400, 300, 110, '#8fd6ff', { up: .02 }); tag('3AM', 850, 230, 120, '#ff8d3a', { crown: true }); tag('STAY UP', 2620, 130, 90, '#e8edf0', { lean: .35, drips: 2 }); tag('BLOCK', 3420, 900, 88, '#ffd23e', { up: -.03 }); tag('WHO', 60, 900, 120, '#d93848', { under: false }); tag('808', 1290, 110, 80, '#7ff0e2', { drips: 2 }); tag('GHOST', 2080, 950, 64, '#cfd8de', { up: 0, drips: 2 });
  throwUp('LOUD', 180, 650, 292, { fill: ['#f7fafc', '#aeb9c2', '#eef3f6'], shade: '#16181c', back: '#d93848', tilt: -.06 });
  throwUp('BASS', 3425, 610, 248, { fill: ['#ff9de0', '#ec3fa6', '#8f1c86'], shade: '#20103a', back: '#3fe0d0', tilt: .05 });
  // The piece, over its own clouds.
  for (const [x, y, s, q] of [[1500, 540, 420, '#1f4e78'], [1950, 420, 460, '#2a6fa3'], [2400, 560, 440, '#1f4e78'], [2120, 700, 380, '#36205c'], [1700, 700, 340, '#36205c']]) cloud(x, y, s, q, .9);
  hood(3085, 560, 1.02); piece('RUMBLE', 1930, 530, 425);
  for (let i = 0; i < 34; ++i) drip(between(1180, 2700), between(730, 800), between(30, 170), between(4, 9), ['#7ff0e2', '#5b2280', '#e0263f', '#0a0b0e'][i & 3]); for (let i = 0; i < 9; ++i) { drip(between(220, 1180), between(780, 830), between(30, 160), between(4, 8), '#d93848'); drip(between(3360, 4060), between(730, 780), between(30, 150), between(4, 8), '#3fe0d0'); }
  // Quick hits over the top, as always happens.
  tag('RAW', 1180, 860, 92, '#ffffff', { halo: '#0a0b0e', crown: true }); tag('HEAVY', 2560, 890, 80, '#ffd23e', { halo: '#0a0b0e', under: false, up: -.02 }); tag('TKO', 3790, 170, 100, '#ff3b52', { halo: '#0a0b0e', drips: 5 }); arrow(960, 940, -.2, 80, '#7ff0e2'); arrow(3200, 930, 2.9, 70, '#ff8d3a'); for (let i = 0; i < 24; ++i) spray(r() * W, r() * H, between(20, 60), ['#d93848', '#7ff0e2', '#ffd23e', '#ffffff', '#ec3fa6'][i % 5], 40);
  // It's worn: brick courses show through, some of it has flaked away, and it stops at nothing square.
  g.globalCompositeOperation = 'destination-out'; g.fillStyle = '#000'; const course = H / 42; for (let y = 0, k = 0; y < H; y += course, ++k) { g.globalAlpha = .34; g.fillRect(0, y, W, 3.4); g.globalAlpha = .22; for (let x = (k % 2) * 36; x < W; x += 72) g.fillRect(x, y, 3, course); } for (let i = 0; i < 2600; ++i) { g.globalAlpha = between(.1, .7); g.fillRect(r() * W, r() * H, between(3, 34), between(1, 7)); } g.globalAlpha = 1; g.globalCompositeOperation = 'source-over';
  if (${!!look}) { const b = document.createElement('canvas'); b.width = W; b.height = H; const q = b.getContext('2d'); q.fillStyle = '#3a3e44'; q.fillRect(0, 0, W, H); q.fillStyle = '#2a2d32'; for (let y = 0, k = 0; y < H; y += H / 42, ++k) { q.fillRect(0, y, W, 4); for (let x = (k % 2) * 36; x < W; x += 72) q.fillRect(x, y, 4, 24); } q.drawImage(c, 0, 0); const o = document.createElement('canvas'); o.width = 2048; o.height = 512; o.getContext('2d').drawImage(b, 0, 0, 2048, 512); return [o.toDataURL('image/png')]; }
  const all = g.getImageData(0, 0, W, H), d = all.data, shape = g.createImageData(W, H); for (let i = 0; i < d.length; i += 4) { shape.data[i] = shape.data[i + 1] = shape.data[i + 2] = d[i + 3]; shape.data[i + 3] = 255; if (!d[i + 3]) d[i] = d[i + 1] = d[i + 2] = 60; d[i + 3] = 255; } g.putImageData(all, 0, 0); const paint = c.toDataURL('image/jpeg', .84); g.putImageData(shape, 0, 0); return [paint, c.toDataURL('image/jpeg', .7)];
};`;
const server = http.createServer((q, s) => { s.setHeader('content-type', q.url === '/g.js' ? 'text/javascript' : 'text/html'); s.end(q.url === '/g.js' ? page : '<!doctype html><meta charset=utf8><script src=/g.js></script>'); }).listen(0), browser = await openBrowser();
try { const tab = await browser.page(`http://127.0.0.1:${server.address().port}`); await tab.until('!!window.paint'); (await tab.run('paint()')).forEach((u, i) => { const file = Buffer.from(u.split(',')[1], 'base64'), to = look ?? path.join(soul, 'client/pictures', i ? 'graffiti-shape.jpg' : 'graffiti.jpg'); writeFileSync(to, file); console.log(to, (file.length / 1024 | 0) + ' KB'); }); } finally { await browser.close(); server.close(); }
