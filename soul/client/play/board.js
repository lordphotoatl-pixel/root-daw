// A dartboard: what a dart is worth where it lands, and how steady a hand is. The server and the page use the same.
/** The board, in millimetres from its middle, with y upwards. */
export const RING = [20, 1, 18, 4, 13, 6, 10, 15, 2, 17, 3, 19, 7, 16, 8, 11, 14, 9, 12, 5], BOARD = { bull: 6.35, ring: 15.9, triple: [99, 107], double: [162, 170], wide: 230 };
export function at(x, y) {
  const r = Math.hypot(x, y); if (r <= BOARD.bull) return { n: 25, times: 2, points: 50 }; if (r <= BOARD.ring) return { n: 25, times: 1, points: 25 }; if (r > BOARD.double[1]) return { n: 0, times: 0, points: 0 };
  const n = RING[Math.floor(((Math.atan2(x, y) / (Math.PI * 2) + 1) * 20 + 0.5) % 20)], times = r >= BOARD.double[0] ? 2 : r >= BOARD.triple[0] && r <= BOARD.triple[1] ? 3 : 1; return { n, times, points: n * times };
}
/** Where to aim for something. */
export function middle(n, times = 1) { if (n === 25) return times === 2 ? [0, 0] : [0, 11]; const r = times === 3 ? 103 : times === 2 ? 166 : 134, a = RING.indexOf(n) * Math.PI / 10; return [Math.sin(a) * r, Math.cos(a) * r]; }
/** How far off a dart may land after holding it for so many seconds. The hand settles first, and then gets tired. */
export const spread = held => held < 1.1 ? 62 - 47 * (held / 1.1) : held < 1.6 ? 15 : Math.min(62, 15 + (held - 1.6) * 20);
