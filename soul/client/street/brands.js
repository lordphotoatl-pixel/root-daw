// The labels on everything the back alley and the vending machine hand out. Every brand is one of our own programs, in its own colours: nothing here is a real product.
// Marks are drawn in a box of 100 by 100 with the middle at 0, 0, so they're sharp at any size.
import { picture } from '../world/textures.js';
const { PI } = Math;
const FONT = 'Inter, "Segoe UI", system-ui, sans-serif';

const line = (g, w, run) => { g.lineWidth = w; g.lineCap = g.lineJoin = 'round'; g.beginPath(); run(); g.stroke(); }, blob = (g, run, rule) => { g.beginPath(); run(); g.fill(rule ?? 'nonzero'); };
const cross = (g, x, y, r, w) => line(g, w, () => { g.moveTo(x - r, y - r); g.lineTo(x + r, y + r); g.moveTo(x + r, y - r); g.lineTo(x - r, y + r); });
/** c: the mark's own colour, back: what shows through its holes. */
export const MARKS = {
  root(g, c) { g.strokeStyle = c; line(g, 13, () => { g.moveTo(0, -38); g.lineTo(0, 34); }); line(g, 11, () => { g.moveTo(0, 4); g.bezierCurveTo(-6, 18, -27, 12, -30, 34); g.moveTo(0, 4); g.bezierCurveTo(6, 18, 27, 12, 30, 34); }); },
  kiln(g, c, back) { g.fillStyle = c; blob(g, () => { g.moveTo(4, -44); g.bezierCurveTo(10, -22, 34, -10, 30, 16); g.bezierCurveTo(28, 38, 10, 44, 0, 44); g.bezierCurveTo(-20, 44, -34, 28, -30, 6); g.bezierCurveTo(-28, -8, -20, -14, -14, -26); g.bezierCurveTo(-8, -20, -6, -14, -4, -8); g.bezierCurveTo(4, -18, 6, -30, 4, -44); }); g.fillStyle = back; blob(g, () => { g.moveTo(0, 0); g.bezierCurveTo(6, 10, 15, 16, 12, 28); g.bezierCurveTo(9, 38, -9, 38, -12, 28); g.bezierCurveTo(-15, 16, -6, 10, 0, 0); }); },
  echo(g, c, back) { g.fillStyle = c; blob(g, () => g.arc(0, 0, 42, 0, 7)); g.fillStyle = back; blob(g, () => g.arc(-3, 0, 32, 0, 7)); g.fillStyle = c; blob(g, () => g.arc(-9, 0, 24, 0, 7)); g.fillStyle = back; blob(g, () => g.arc(-13, 0, 16, 0, 7)); g.fillStyle = c; blob(g, () => g.arc(-19, 0, 7, 0, 7)); },
  stomp(g, c, back) { g.fillStyle = c; blob(g, () => { g.moveTo(-40, -28); g.bezierCurveTo(-20, -42, 20, -42, 40, -28); g.bezierCurveTo(46, 0, 18, 42, 0, 44); g.bezierCurveTo(-18, 42, -46, 0, -40, -28); }); g.fillStyle = back; blob(g, () => { g.moveTo(8, -28); g.lineTo(-16, 6); g.lineTo(-2, 6); g.lineTo(-8, 30); g.lineTo(16, -6); g.lineTo(2, -6); g.closePath(); }); },
  soul(g, c, back) { g.strokeStyle = c; line(g, 15, () => { g.moveTo(24, -26); g.bezierCurveTo(12, -44, -28, -42, -28, -20); g.bezierCurveTo(-28, 4, 28, -4, 28, 20); g.bezierCurveTo(28, 42, -14, 44, -27, 26); }); g.fillStyle = back; blob(g, () => g.arc(0, 0, 6.5, 0, 7)); },
  hooligan(g, c, back) { g.fillStyle = c; blob(g, () => { g.moveTo(-32, 42); g.lineTo(-32, -8); g.bezierCurveTo(-32, -56, 32, -56, 32, -8); g.lineTo(32, 42); g.closePath(); }); g.fillStyle = back; for (const s of [-1, 1]) blob(g, () => g.ellipse(s * 15, -8, 13, 11, 0, 0, 7)); g.strokeStyle = c; for (const s of [-1, 1]) cross(g, s * 15, -8, 5, 4); g.fillStyle = '#e8b23c'; blob(g, () => g.roundRect(-19, 12, 38, 17, 8)); g.strokeStyle = c; line(g, 2.4, () => { for (const x of [-9, 0, 9]) { g.moveTo(x, 13); g.lineTo(x, 28); } }); },
  pulse(g, c) { g.strokeStyle = c; line(g, 8, () => { g.moveTo(-46, 4); g.lineTo(-20, 4); g.lineTo(-11, -8); g.lineTo(-3, 8); g.lineTo(6, -38); g.lineTo(17, 36); g.lineTo(24, 4); g.lineTo(46, 4); }); },
  morph(g, c, back) { g.fillStyle = c; blob(g, () => { g.moveTo(3, -44); g.bezierCurveTo(-14, -50, -40, -36, -38, -14); g.bezierCurveTo(-40, 12, -26, 38, 3, 42); g.closePath(); }); g.strokeStyle = back; cross(g, -16, -4, 7, 5.5); g.strokeStyle = c; g.setLineDash([4, 7]); line(g, 3.5, () => { g.moveTo(9, -40); g.lineTo(9, 40); }); g.setLineDash([]); line(g, 5, () => { g.arc(24, -3, 9, 0, 7); }); g.fillStyle = c; blob(g, () => g.arc(24, -3, 3.6, 0, 7)); line(g, 5, () => { g.moveTo(17, 25); g.quadraticCurveTo(28, 29, 34, 18); }); },
  flaunt(g, c, back) { g.fillStyle = c; blob(g, () => { g.moveTo(-24, -28); g.lineTo(24, -28); g.lineTo(42, -8); g.lineTo(0, 40); g.lineTo(-42, -8); g.closePath(); }); g.strokeStyle = back; line(g, 2.6, () => { g.moveTo(-42, -8); g.lineTo(42, -8); g.moveTo(-24, -28); g.lineTo(-15, -8); g.lineTo(0, 40); g.lineTo(15, -8); g.lineTo(24, -28); g.moveTo(-15, -8); g.lineTo(0, -28); g.lineTo(15, -8); }); },
  seam(g, c) { g.save(); g.rotate(0.6); g.fillStyle = c; blob(g, () => { g.moveTo(0, 46); g.lineTo(-6, -34); g.bezierCurveTo(-6, -48, 6, -48, 6, -34); g.closePath(); g.moveTo(2, -38); g.lineTo(-2, -38); g.lineTo(-2, -28); g.lineTo(2, -28); g.closePath(); }, 'evenodd'); g.restore(); g.strokeStyle = c; line(g, 4, () => { g.moveTo(20, -28); g.bezierCurveTo(48, -20, 44, 14, 18, 14); g.bezierCurveTo(0, 14, -8, 24, -30, 20); g.bezierCurveTo(-44, 18, -40, 40, -24, 42); }); },
  crowbar(g, c) { g.strokeStyle = c; line(g, 11, () => { g.moveTo(-30, 42); g.lineTo(18, -18); g.bezierCurveTo(34, -40, 14, -50, 2, -40); }); g.lineCap = 'butt'; line(g, 4, () => { g.moveTo(-35, 46); g.lineTo(-24, 40); }); },
  stash(g, c) { g.strokeStyle = c; for (const s of [-1, 1]) cross(g, s * 24, -18, 11, 7); g.fillStyle = c; blob(g, () => { g.moveTo(0, 8); g.bezierCurveTo(10, -4, 24, 2, 28, 14); g.bezierCurveTo(34, 24, 42, 16, 46, 10); g.bezierCurveTo(48, 32, 22, 40, 6, 26); g.quadraticCurveTo(0, 20, -6, 26); g.bezierCurveTo(-22, 40, -48, 32, -46, 10); g.bezierCurveTo(-42, 16, -34, 24, -28, 14); g.bezierCurveTo(-24, 2, -10, -4, 0, 8); }); },
  loot(g, c, back) { g.fillStyle = c; blob(g, () => { g.moveTo(-20, -44); g.lineTo(20, -44); g.lineTo(11, -26); g.bezierCurveTo(44, -8, 44, 42, 0, 44); g.bezierCurveTo(-44, 42, -44, -8, -11, -26); g.closePath(); }); g.fillStyle = back; g.font = `800 46px ${FONT}`; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText('$', 0, 12); } };
export const mark = (g, name, x, y, size, colour, back = '#000') => { g.save(); g.translate(x, y); g.scale(size / 100, size / 100); MARKS[name](g, colour, back); g.restore(); };

/** The five drinks, each made from one of the five music programs. */
export const SODAS = {
  root: { name: 'ROOT', kind: 'ROOT BEER', main: '#12a06a', deep: '#064a33', light: '#e9fff5', drink: '#4a2410' },
  kiln: { name: 'KILN', kind: 'BURNT ORANGE', main: '#d8621c', deep: '#7a2c08', light: '#fff1e2', drink: '#f08a24' },
  echo: { name: 'ECHO', kind: 'BLUE SPLASH', main: '#18a8ab', deep: '#075058', light: '#e6ffff', drink: '#2fc4dc' },
  stomp: { name: 'STOMP', kind: 'BLACK COLA', main: '#26282c', deep: '#08090a', light: '#ffffff', drink: '#241008' },
  soul: { name: 'SOUL', kind: 'CHERRY', main: '#d93848', deep: '#6d1420', light: '#fff0f1', drink: '#c81e3a' } };
/** What Tico Rico sells, and what's behind the glass besides the drinks. `uses`: how many times one of them lasts. */
export const GOODS = {
  weed: { name: 'Hooligan Kush', what: 'Weed', uses: 10, unit: 'nugget', units: 'nuggets', brand: 'hooligan' }, blow: { name: 'Flaunt Snow', what: 'Blow', uses: 10, unit: 'hit', units: 'hits', brand: 'flaunt' },
  percs: { name: 'Pulse 30s', what: 'Percs', uses: 10, unit: 'pill', units: 'pills', brand: 'pulse' }, lean: { name: 'Morph Syrup', what: 'Lean', uses: 10, unit: 'pour', units: 'pours', brand: 'morph' },
  papers: { name: 'Seam Papers', what: 'Rolling papers', uses: 10, unit: 'paper', units: 'papers', brand: 'seam' }, wraps: { name: 'Crowbar Back Alleys', what: 'Leaf wraps', uses: 5, unit: 'wrap', units: 'wraps', brand: 'crowbar' },
  cup: { name: 'Double cup with ice', what: 'Double cup', uses: 1, unit: 'cup', units: 'cups', brand: 'soul' } };

const fade = (g, w, h, a, b, across = false) => { const l = g.createLinearGradient(0, 0, across ? w : 0, across ? 0 : h); l.addColorStop(0, a); l.addColorStop(1, b); g.fillStyle = l; g.fillRect(0, 0, w, h); };
const say = (g, text, x, y, size, colour, weight = 900, most = 1e9) => { g.fillStyle = colour; g.textAlign = 'center'; g.textBaseline = 'middle'; do { g.font = `${weight} ${size}px ${FONT}`; size -= 2; } while (g.measureText(text).width > most && size > 8); g.fillText(text, x, y); };
const sayUp = (g, text, x, y, size, colour, most) => { g.save(); g.translate(x, y); g.rotate(-PI / 2); say(g, text, 0, 0, size, colour, 900, most); g.restore(); };

/** All the way round a can: its front twice, so whichever way it's turned something shows. */
export const canLabel = id => picture(`street can ${id}`, 1024, 512, (g, w, h) => {
  const s = SODAS[id]; fade(g, w, h, s.main, s.deep);
  for (const x of [w / 4, w * 3 / 4]) {
    g.save(); g.beginPath(); g.rect(x - w / 4, 0, w / 2, h); g.clip(); g.fillStyle = s.light; g.globalAlpha = 0.14; for (let i = -2; i < 9; ++i) { g.beginPath(); g.moveTo(x - 256 + i * 70, h); g.lineTo(x - 226 + i * 70, h); g.lineTo(x - 66 + i * 70, 0); g.lineTo(x - 96 + i * 70, 0); g.fill(); } g.globalAlpha = 1;
    mark(g, id, x, 178, 230, s.light, s.main); say(g, s.name, x, 368, 104, s.light, 900, 330); say(g, s.kind, x, 446, 34, s.light, 700, 300); g.restore();
  }
  g.fillStyle = 'rgba(255,255,255,.55)'; g.fillRect(0, 0, w, 7); g.fillRect(0, h - 7, w, 7);
});
/** The front of the zip bag: a window you can see the nuggets through is left clear. */
export const weedLabel = () => picture('street weed', 512, 640, (g, w, h) => {
  fade(g, w, h, '#36b51c', '#0c4207'); g.globalAlpha = 0.18; for (let i = 0; i < 40; ++i) { g.fillStyle = i % 2 ? '#b8ff8a' : '#052b02'; g.beginPath(); g.arc((i * 137) % w, (i * 211) % h, 18 + i % 5 * 9, 0, 7); g.fill(); } g.globalAlpha = 1;
  g.fillStyle = '#0a2a06'; g.fillRect(0, 0, w, 60); g.strokeStyle = '#c9ffb0'; g.lineWidth = 4; g.setLineDash([14, 9]); g.beginPath(); g.moveTo(0, 50); g.lineTo(w, 50); g.stroke(); g.setLineDash([]);
  mark(g, 'hooligan', w / 2, 178, 210, '#0b0f0b', '#ffffff'); say(g, 'HOOLIGAN', w / 2, 318, 82, '#ffffff', 900, 460); say(g, 'KUSH', w / 2, 380, 54, '#d8ffc4', 900);
  g.clearRect(76, 424, w - 152, 158); g.globalCompositeOperation = 'source-over'; g.strokeStyle = '#d8ffc4'; g.lineWidth = 7; g.beginPath(); g.roundRect(74, 422, w - 148, 162, 26); g.stroke(); say(g, '10 NUGGETS  ·  PLAY MONEY ONLY', w / 2, 612, 22, '#d8ffc4', 700, 440);
});
export const blowLabel = () => picture('street blow', 384, 384, (g, w, h) => { g.clearRect(0, 0, w, h); mark(g, 'flaunt', w / 2, 128, 190, '#c98f1d', '#fff6dc'); say(g, 'FLAUNT', w / 2, 272, 82, '#a06c0c', 900, 330); say(g, 'SNOW · 10 HITS', w / 2, 334, 32, '#a06c0c', 800, 330); });
export const pillLabel = () => picture('street pills', 1024, 384, (g, w, h) => {
  g.fillStyle = '#f4f7f3'; g.fillRect(0, 0, w, h); for (const x of [w / 4, w * 3 / 4]) { g.fillStyle = '#25a845'; g.fillRect(x - 230, 30, 460, 128); mark(g, 'pulse', x - 140, 94, 130, '#ffffff'); say(g, 'PULSE', x + 66, 96, 88, '#ffffff', 900, 250); say(g, '30', x - 130, 266, 170, '#12331b', 900); say(g, '10 COUNT', x + 82, 222, 44, '#12331b', 800); say(g, 'TICO RICO, RX', x + 82, 272, 30, '#4a5c4e', 700, 260); say(g, 'NOT A REAL DOCTOR', x + 82, 312, 22, '#4a5c4e', 700, 260); }
});
export const syrupLabel = () => picture('street syrup', 1024, 512, (g, w, h) => {
  g.fillStyle = '#efe7ff'; g.fillRect(0, 0, w, h); for (const x of [w / 4, w * 3 / 4]) { g.fillStyle = '#6a35c4'; g.fillRect(x - 226, 26, 452, 300); mark(g, 'morph', x, 142, 190, '#ffffff', '#6a35c4'); say(g, 'MORPH', x, 276, 74, '#ffffff', 900, 400); say(g, 'SYRUP', x, 380, 72, '#4a1f97', 900); say(g, '10 POURS', x, 446, 40, '#4a1f97', 800); }
});
export const paperLabel = () => picture('street papers', 768, 320, (g, w, h) => { fade(g, w, h, '#ff3a56', '#7d0c20', true); g.strokeStyle = 'rgba(255,255,255,.8)'; g.lineWidth = 6; g.setLineDash([24, 14]); g.strokeRect(20, 20, w - 40, h - 40); g.setLineDash([]); mark(g, 'seam', 142, h / 2, 210, '#ffffff'); say(g, 'SEAM', 480, 126, 150, '#ffffff', 900, 440); say(g, 'ROLLING PAPERS', 480, 238, 50, '#ffe0e4', 800, 440); });
export const wrapLabel = () => picture('street wraps', 512, 768, (g, w, h) => {
  fade(g, w, h, '#7a4a22', '#2e1807'); g.strokeStyle = 'rgba(255,214,150,.16)'; g.lineWidth = 4; for (let i = 0; i < 16; ++i) { g.beginPath(); g.moveTo(w / 2, i * 60 - 80); g.quadraticCurveTo(w * 0.2, i * 60 - 60, 0, i * 60 + 40); g.moveTo(w / 2, i * 60 - 80); g.quadraticCurveTo(w * 0.8, i * 60 - 60, w, i * 60 + 40); g.stroke(); }
  g.fillStyle = '#d9a354'; g.fillRect(0, 96, w, 16); g.fillRect(0, 620, w, 16); g.fillStyle = '#160c05'; g.beginPath(); g.ellipse(w / 2, 300, 190, 164, 0, 0, 7); g.fill(); g.strokeStyle = '#d9a354'; g.lineWidth = 8; g.stroke(); mark(g, 'crowbar', w / 2, 300, 230, '#ff4a60'); say(g, 'CROWBAR', w / 2, 52, 74, '#ffe2b0', 900, 460); say(g, 'BACK ALLEYS', w / 2, 522, 72, '#ffe2b0', 900, 460); say(g, 'WILD LEAF WRAPS', w / 2, 582, 38, '#d9a354', 800, 460); say(g, '5 WRAPS', w / 2, 700, 50, '#ffe2b0', 800);
});
/** Printed on foam, faint enough to be a real print. */
export const cupLabel = () => picture('street cup', 1024, 512, (g, w, h) => { g.fillStyle = '#f7f5f1'; g.fillRect(0, 0, w, h); for (const x of [w / 4, w * 3 / 4]) { mark(g, 'soul', x, 220, 210, '#d93848', '#f7f5f1'); say(g, 'SOUL', x, 390, 88, '#d93848', 900); } });
export const stencil = () => picture('street stencil', 1024, 512, (g, w, h) => { g.clearRect(0, 0, w, h); for (const x of [w / 4, w * 3 / 4]) { mark(g, 'stash', x, 190, 250, '#f3b6c8'); say(g, 'STASH', x, 386, 118, '#f3b6c8', 900); } g.globalCompositeOperation = 'destination-out'; for (let i = 0; i < 900; ++i) { g.globalAlpha = (i * 37 % 100) / 130; g.beginPath(); g.arc((i * 7919) % w, (i * 6271) % h, 1 + i % 6, 0, 7); g.fill(); } });
/** What hangs on Tico Rico's chain. */
export const nameplate = () => picture('street name', 1024, 512, (g, w, h) => { fade(g, w, h, '#ffe08a', '#c98f1d'); g.strokeStyle = '#7a4c08'; g.lineWidth = 16; g.strokeRect(16, 16, w - 32, h - 32); for (const [t, y] of [['TICO', 156], ['RICO', 366]]) { g.font = `900 220px ${FONT}`; g.textAlign = 'center'; g.textBaseline = 'middle'; g.lineWidth = 18; g.strokeStyle = '#7a4c08'; g.strokeText(t, w / 2, y); g.fillStyle = '#fffbe6'; g.fillText(t, w / 2, y); } const r = (i, n) => (Math.sin(i * 127.1) * 43758.5 % 1 + 1) % 1 * n; for (let i = 0; i < 260; ++i) { const x = i % 2 ? r(i, w) : i % 4 ? 30 : w - 30, y = i % 2 ? i % 4 === 1 ? 30 : h - 30 : r(i, h); g.fillStyle = '#ffffff'; g.beginPath(); g.arc(x, y, 6, 0, 7); g.fill(); }});
export { fade, say, sayUp };
