// The colours and pictures that the flat games and the 3D ones have in common.
import { RING, BOARD } from './board.js';
const { PI, sin, cos, max } = Math, FONT = 'Inter, system-ui, sans-serif';
export const PAINT = ['#d93848', '#7fb0dc', '#f0b34a', '#63d6a2', '#b48ce0', '#f2f5f7', '#ef8a4c', '#4fc4cf'];
const BALLS = ['#f6f4ee', '#e9b92f', '#2f62c4', '#d2323f', '#6a3d9a', '#e87a26', '#2c8a57', '#8a2a33', '#17191c'];
export const ballInk = n => BALLS[n > 8 ? n - 8 : n];
const disc = (g, x, y, r) => { g.beginPath(); g.arc(x, y, r, 0, 7); }, line = (g, ...p) => { g.beginPath(); g.moveTo(p[0], p[1]); g.lineTo(p[2], p[3]); g.stroke(); };
/** The board, also the picture on the one in 3D. */
export function drawBoard(g, x, y, s) {
  const { bull, ring, triple, double } = BOARD, part = (a, r1, r2, ink) => { g.fillStyle = ink; g.beginPath(); g.arc(x, y, r2 * s, a - PI / 20, a + PI / 20); g.arc(x, y, r1 * s, a + PI / 20, a - PI / 20, true); g.fill(); };
  RING.forEach((n, i) => { const a = i * PI / 10 - PI / 2, dark = i % 2 === 0; part(a, ring, double[1], dark ? '#1b1f22' : '#e6d7b4'); part(a, ...triple, dark ? '#c22f3e' : '#2c7d57'); part(a, ...double, dark ? '#c22f3e' : '#2c7d57'); }); g.strokeStyle = 'rgba(200,206,210,.65)'; g.lineWidth = max(0.7, 1.2 * s); RING.forEach((_, i) => { const a = (i + 0.5) * PI / 10; line(g, x + cos(a) * ring * s, y + sin(a) * ring * s, x + cos(a) * double[1] * s, y + sin(a) * double[1] * s); }); for (const r of [...triple, ...double, ring]) { disc(g, x, y, r * s); g.stroke(); }
  g.fillStyle = '#2c7d57'; disc(g, x, y, ring * s); g.fill(); g.fillStyle = '#c22f3e'; disc(g, x, y, bull * s); g.fill(); g.fillStyle = '#f2f5f7'; g.font = `600 ${max(9, 22 * s)}px ${FONT}`; g.textAlign = 'center'; g.textBaseline = 'middle'; RING.forEach((n, i) => { const a = i * PI / 10 - PI / 2; g.fillText(n, x + cos(a) * 196 * s, y + sin(a) * 196 * s); }); g.textBaseline = 'alphabetic';
}

const PIPS = { 1: [[0, 0]], 2: [[-1, -1], [1, 1]], 3: [[-1, -1], [0, 0], [1, 1]], 4: [[-1, -1], [1, -1], [-1, 1], [1, 1]], 5: [[-1, -1], [1, -1], [0, 0], [-1, 1], [1, 1]], 6: [[-1, -1], [1, -1], [-1, 0], [1, 0], [-1, 1], [1, 1]] };
export function drawDie(g, n, r) { g.fillStyle = '#c8202f'; g.beginPath(); g.roundRect(-r, -r, r * 2, r * 2, r * 0.34); g.fill(); g.fillStyle = '#fff'; for (const [x, y] of PIPS[n]) { disc(g, x * r * 0.52, y * r * 0.52, r * 0.17); g.fill(); } }

