// Walks characters about without a screen, and measures what a person watching would see: how far feet slide while they're on the floor.
import * as THREE from 'three';
const context = new Proxy({}, { get: (_, k) => k === 'measureText' ? () => ({ width: 60 }) : k === 'createLinearGradient' || k === 'createRadialGradient' ? () => ({ addColorStop() {} }) : k === 'getImageData' || k === 'createImageData' ? (_x, _y, w = 1, h = 1) => ({ data: new Uint8ClampedArray(w * h * 4) }) : () => {}, set: () => true });
globalThis.document ??= { createElement: () => ({ width: 1, height: 1, getContext: () => context, style: {} }) };
const { Character, load, lookFor } = await import('../client/characters/character.js'); await load();
export { THREE, Character, lookFor };
export const DT = 1 / 60;
const at = new THREE.Vector3();
/** Where feet touch: under the heel and under the ball of each, in the world, with y above the floor. */
export function soles(c) {
  c.group.updateMatrixWorld(true); const J = name => c.joints[c.bones.indexOf(c.bone(name))];
  return ['L', 'R'].flatMap(s => { const a = J('foot' + s), b = J('toes' + s); return [[0, -a[1], -0.045], [b[0] - a[0], -a[1], b[2] - a[2]]].map(u => { c.bone('foot' + s).localToWorld(at.fromArray(u)); return [at.x, at.y - c.group.position.y, at.z]; }); });
}
/** Runs `each(i, t)` for so many seconds, and gives { slid, went, jerk, deepest }: metres slid by feet on the floor, metres the body went, the biggest jump of a foot in one frame, and how far a foot went through the floor. */
export function watch(c, seconds, each, { from = 0, near = 0.02 } = {}) {
  let was = null, slid = 0, went = 0, jerk = 0, deepest = 0, body = null, lost = 0, frames = 0, held = 0;
  for (let i = 0; i < seconds / DT; ++i) {
    each(i, i * DT); const now = soles(c), p = c.group.position; if (i * DT < from || !was) { was = now; body = p.clone(); continue; } ++frames;
    went += Math.hypot(p.x - body.x, p.z - body.z); body = p.clone(); let down = 0;
    for (const f of [0, 2]) {
      const k = now[f][1] < now[f + 1][1] ? f : f + 1, low = now[k][1], step = Math.hypot(now[k][0] - was[k][0], now[k][2] - was[k][2]); deepest = Math.min(deepest, low); jerk = Math.max(jerk, step);
      if (low < near && was[k][1] < near) { slid += step; ++down; }
    } if (!down) ++lost; held += down; was = now;
  }
  return { slid: +slid.toFixed(3), went: +went.toFixed(2), jerk: +jerk.toFixed(3), deepest: +deepest.toFixed(3), air: +(lost / frames).toFixed(2), down: +(held / frames).toFixed(2) };
}
