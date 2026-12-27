// How three dice fly at the wall, come back and lie still. Every page draws the same flight from the number of the throw; what they show came from the server.
const { sin, cos, min, max, abs, PI } = Math, part = v => v - Math.floor(v), luck = (n, k) => part(sin(n * 127.1 + k * 311.7) * 43758.5453);
export const WALL = -1.15, DIE = 0.045, FLIES = 0.42, LASTS = 1.75;
/** Die `i` of throw `n`, `t` seconds after it left the hand: where it is, and how much it still turns (`left`, down to 0) round which axis. */
export function flight(n, i, t) {
  const k = n * 7 + i * 3, wide = (i - 1) * 0.24 + (luck(k, 1) - 0.5) * 0.12, hit = { x: (i - 1) * 0.09 + (luck(k, 2) - 0.5) * 0.14, y: 0.16 + luck(k, 3) * 0.16 }, end = { x: wide, z: -0.42 + luck(k, 4) * 0.5 + (i === 1 ? 0.12 : 0) }, axis = [luck(k, 5) - 0.5, luck(k, 6) * 0.4, luck(k, 7) - 0.5], yaw = luck(k, 8) * PI * 2;
  if (t < FLIES) { const s = max(0, t / FLIES); return { x: hit.x * s + (i - 1) * 0.03 * (1 - s), z: 1.25 + (WALL + DIE / 2 - 1.25) * s, y: 0.75 + (hit.y - 0.75) * s + 0.5 * s * (1 - s), left: 9 + (1 - s) * 5, axis, yaw }; }
  const s = min(1, (t - FLIES) / (LASTS - FLIES - luck(k, 9) * 0.35)), out = 1 - (1 - s) ** 2.4, hop = s < 0.24 ? hit.y * (1 - (s / 0.24) ** 2) : s < 0.5 ? 0.11 * sin((s - 0.24) / 0.26 * PI) : s < 0.68 ? 0.035 * sin((s - 0.5) / 0.18 * PI) : 0;
  return { x: hit.x + (end.x - hit.x) * out, z: WALL + DIE / 2 + (end.z - WALL - DIE / 2) * out, y: DIE / 2 + abs(hop), left: 9 * (1 - s) ** 1.7, axis, yaw };
}
/** Which moments make a sound: at the wall, and as they land. */
export const KNOCKS = [[FLIES, 'dicewall', 0.6], [FLIES + 0.31, 'die', 0.5], [FLIES + 0.4, 'die', 0.35], [FLIES + 0.64, 'die', 0.3], [FLIES + 0.78, 'die', 0.18]];
