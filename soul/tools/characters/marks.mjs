// The ten clothing lines: each app's icon and its name, turned into distances so that they print, sew and cast sharply at any size. Writes client/characters/marks.js.
// node tools/characters/marks.mjs
import { writeFileSync } from 'node:fs'; import path from 'node:path'; import { deflateRawSync } from 'node:zlib'; import { run, soul } from './page.mjs'; import { HEAD, TEETH } from './grin.mjs';
const X = (x, y, s) => `<path d="M${x - s} ${y - s}L${x + s} ${y + s}M${x + s} ${y - s}L${x - s} ${y + s}" stroke="#000" stroke-width="${s * 0.8}" stroke-linecap="round"/>`, on = (d, w) => `<path d="${d}" fill="none" stroke="#fff" stroke-width="${w}" stroke-linecap="round" stroke-linejoin="round"/>`, face = 'translate(-7 -2) scale(.2)';
/** Up to three layers each: the shape itself, and what goes on it in the second and third colour. A hundred across. */
export const DRAWN = [
  { word: { text: 'ROOT', fat: 0.12, gap: 0.11 }, layers: [on('M50 9V92M50 50C50 66 17 64 13 87M50 50C50 66 83 64 87 87', 16)] },
  { word: { text: 'KILN', fat: 0.1, lean: 0.24, gap: 0.1 }, layers: ['<path d="M54 1C57 24 90 36 90 65A40 35 0 0 1 10 65C10 45 27 37 31 18C40 24 43 34 42 45C52 34 56 18 54 1Z"/>', '<path d="M50 52C54 64 66 68 66 80A16 15 0 0 1 34 80C34 68 46 64 50 52Z"/>'] },
  { word: { text: 'ECHO', fat: 0.17, gap: 0.24, line: 0.085 }, layers: ['<path fill-rule="evenodd" d="M50 2A48 48 0 1 1 50 98A48 48 0 1 1 50 2ZM52 13A38 37 0 1 0 52 87A38 37 0 1 0 52 13Z"/><path fill-rule="evenodd" d="M37 20A30 30 0 1 1 37 80A30 30 0 1 1 37 20ZM38 30A20 20 0 1 0 38 70A20 20 0 1 0 38 30Z"/>', '<circle cx="29" cy="50" r="8.500"/>'] },
  { word: { text: 'STOMP', fat: 0.15, lean: 0.1, gap: 0.12 }, layers: ['<path d="M50 1C72 1 97 6 98 22C99 44 66 99 50 99S1 44 2 22C3 6 28 1 50 1Z"/>', '<path d="M58 14L31 52H47L41 82L70 40H53Z"/>'] },
  { word: { text: 'SOUL', fat: 0.06, gap: 0.2 }, layers: [on('M75 24C68 13 58 9 48 9C31 9 18 17 18 30C18 58 82 42 82 71C82 83 68 91 50 91C37 91 25 86 19 75', 17), '<circle cx="50" cy="50" r="8.500"/>'] },
  { word: { text: 'WORDSMITH', fat: 0.07, gap: 0.05 }, layers: ['<path fill-rule="evenodd" d="M32 13H68C70 28 82 36 82 52C82 68 58 82 50 99C42 82 18 68 18 52C18 36 30 28 32 13ZM48.400 58V90H51.600V58Z"/><rect x="28" y="0" width="44" height="9" rx="4.500"/>', '<circle cx="50" cy="48" r="11"/>', '<circle cx="50" cy="48" r="6.500"/>'] },
  { word: { text: 'HOOLIGAN', fat: 0.14, gap: 0.11 }, layers: ['<path d="M14 48Q14 2 50 2T86 48V82Q86 98 50 98T14 82Z"/>', `<ellipse cx="33" cy="43" rx="14.500" ry="12"/><ellipse cx="67" cy="43" rx="14.500" ry="12"/><rect x="25" y="64" width="50" height="20" rx="10"/>${X(33, 43, 5)}${X(67, 43, 5)}`, '<path d="M31 69H40V79H31Q29 74 31 69ZM42 69H49V79H42ZM51 69H58V79H51ZM60 69H69Q71 74 69 79H60Z"/>'] },
  { word: { text: 'SHENANIGANZ', fat: 0.1, lean: 0.2, gap: 0.08 }, layers: [`<g transform="${face}"><path d="${HEAD}"/></g>`, `<g transform="${face}"><path d="${TEETH}"/></g>`] },
  { word: { text: 'LOOT', fat: 0.17, gap: 0.14 }, layers: ['<path d="M26 2L40 7L50 2L60 7L74 2L64 23C84 38 94 58 92 76C90 94 72 98 50 98S10 94 8 76C6 58 16 38 36 23Z"/>', '<rect x="31" y="19" width="38" height="9" rx="4.500"/>', `${on('M63 51C59 45 54 44 50 44C42 44 37 48 37 53.500C37 66 64 58 64 71C64 77 58 81 50 81C44 81 39 79 36 73M50 38V87', 6.5)}`] },
  { word: { text: 'CROWBAR', fat: 0.1, gap: 0.08, tall: 0.85 }, layers: ['<path d="M53 1C75 0 88 14 86 32C85 42 80 48 74 54L27 98H12V86L62 40C68 34 71 30 69 24C67 18 62 16 55 17Z"/>', on('M24 84L63 48', 3.4)] },
];
const CELL = 128, DEEP = 11, BIG = 512, WIDE = 320, LOW = 64;
/** How far every spot is from the edge, positive inside. Two passes of exact parabolas. */
function distances(on_, w, h) {
  const far = 1e9, one = (f, n, get, set) => { const v = new Int32Array(n), z = new Float64Array(n + 1), g = Float64Array.from({ length: n }, (_, i) => get(i)); let k = 0; v[0] = 0; z[0] = -far; z[1] = far; for (let q = 1; q < n; ++q) { let s; do { const p = v[k]; s = (g[q] + q * q - g[p] - p * p) / (2 * q - 2 * p); } while (s <= z[k] && --k > -1); ++k; v[k] = q; z[k] = s; z[k + 1] = far; } k = 0; for (let q = 0; q < n; ++q) { while (z[k + 1] < q) ++k; set(q, (q - v[k]) ** 2 + g[v[k]]); } };
  const run_ = want => { const d = new Float64Array(w * h); for (let i = 0; i < w * h; ++i) d[i] = on_[i] === want ? 0 : 1e7; for (let x = 0; x < w; ++x) one(d, h, i => d[i * w + x], (i, v) => { d[i * w + x] = v; }); for (let y = 0; y < h; ++y) one(d, w, i => d[y * w + i], (i, v) => { d[y * w + i] = v; }); return d; };
  const a = run_(0), b = run_(1); return Float64Array.from(a, (v, i) => Math.sqrt(v) - Math.sqrt(b[i]) - (on_[i] ? 0.5 : -0.5));
}
const bits = (text, n) => { const b = Buffer.from(text, 'base64'), out = new Uint8Array(n); for (let i = 0; i < n; ++i) out[i] = b[i >> 3] >> (i & 7) & 1; return out; };
if (process.argv[1]?.endsWith('marks.mjs')) {
  const jobs = DRAWN.flatMap(d => [...d.layers.map(svg => ({ w: BIG, h: BIG, svg })), { w: WIDE * 4, h: LOW * 4, word: d.word }]), back = await run(path.join(soul, 'tools/characters/marks.js'), { jobs }, { fonts: path.join(soul, 'client/fonts') });
  const W = CELL * 5, H = CELL * 2 + LOW * 5, sheet = [0, 1, 2].map(() => Buffer.alloc(W * H)), wide = []; let n = 0;
  const put = (job, from, layer, x0, y0, w, h) => { const d = distances(bits(from.bits, job.w * job.h), job.w, job.h), k = job.w / w; for (let y = 0; y < h; ++y) for (let x = 0; x < w; ++x) { let s = 0; for (let j = 0; j < k; ++j) for (let i = 0; i < k; ++i) s += d[(y * k + j) * job.w + x * k + i]; sheet[layer][(y0 + y) * W + x0 + x] = Math.max(0, Math.min(255, Math.round(127.5 + s / k ** 3 / DEEP * 127.5))); } };
  DRAWN.forEach((d, i) => { d.layers.forEach((_, l) => { put(jobs[n], back[n], l, i % 5 * CELL, Math.floor(i / 5) * CELL, CELL, CELL); ++n; }); put(jobs[n], back[n], 0, i % 2 * WIDE, CELL * 2 + (i >> 1) * LOW, WIDE, LOW); wide.push(+back[n].wide.toFixed(3)); ++n; });
  // Neighbours are alike, so only the change from one to the next is kept.
  for (const s of sheet) for (let y = 0; y < H; ++y) for (let x = W - 1; x > 0; --x) s[y * W + x] = s[y * W + x] - s[y * W + x - 1] & 255;
  const text = deflateRawSync(Buffer.concat(sheet), { level: 9 }).toString('base64');
  writeFileSync(path.join(soul, 'client/characters/marks.js'), `// Made by tools/characters/marks.mjs from tone's app icons. Don't edit.\nexport const SHEET = { w: ${W}, h: ${H}, cell: ${CELL}, deep: ${DEEP}, wide: ${WIDE}, low: ${LOW} };\n/** How much of its strip each name fills. */\nexport const LONG = ${JSON.stringify(wide)};\nexport default '${text}';\n`);
  console.log(`${(text.length / 1000).toFixed(0)} kB`, wide.join(' ')); process.exit();
}
