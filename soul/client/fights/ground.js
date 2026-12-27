// Going down and getting up again. Nothing here slides: a foot, a knee or a hand that's on the ground stays where it is, and the body
// is moved over it. Everything's worked out from where the hips are and what touches the ground.
import { Vector3 } from 'three';
import { curve, falls, flow, quick } from './flow.js';
const { PI, sin, cos, min, max, hypot, acos, atan2 } = Math, clamp = (v, a = 0, b = 1) => min(b, max(a, v)), soft = t => { const c = clamp(t); return c * c * (3 - 2 * c); };
/** Thigh and shin together, hips over the sole, ankle over the sole, and how far out hips are. */
const LEG = 0.8155, TALL = 0.93, ANKLE = 0.115, HIP = 0.085;
/** Where hips lie: this far behind where they stood. The server knows the same number. */
export const LAID = 0.42;
/** Where the left foot stands while they get up, which is where it stands when they're ready again. */
const FOOT = 0.21;
/** The rise, in seconds from the moment they start. */
export const RISE = { up: 0.42, sit: 0.62, lift: 0.92, kneel: 1.12, drive: 1.3, end: 1.55 };

/** A body from its hips: { z, y } where they are, `lean` how far it's tipped (−π/2 is flat on its back), and where each foot is { z, y, out, tip }: `tip` is how far its toes point down, with 0 flat on the ground. */
function body({ z, y, lean, l, r, ...rest }, size = 1) {
  const leg = q => { const f = (q.z - z) / size, h = (y - q.y) / size - ANKLE, o = (q.out ?? 0.1) - HIP + 0.06, d = min(LEG - 0.004, hypot(f, h, o)), bend = acos(clamp(d / LEG)); return { x: atan2(f, h) + bend + lean, k: bend * 2, o: clamp(atan2(o, max(0.25, h)), 0, 0.35), f: (q.tip ?? 0) - lean }; }, L = leg(l), R = leg(r);
  return { hy: 0, hr: 0, by: y - cos(lean) * TALL * size, bz: z - sin(lean) * TALL * size, bx: lean, qx: L.x, qk: L.k, qo: L.o, qf: L.f, px: R.x, pk: R.k, po: R.o, pf: R.f, ft: 1, ...rest };
}
const TRACKS = ['z', 'y', 'lean', 'lz', 'ly', 'rz', 'rh', 'rt', 'tx', 'ty', 'tz', 'nx', 'ny', 'rx', 'ro', 'ry', 're', 'lx', 'lo', 'ly_', 'le', 'grip', 'fist'];
const HANDS = { grip: 0.3, fist: 0 };
/** Flat on their back, knees a little up. */
const LIE = { z: -LAID, y: 0.115, lean: -PI / 2, lz: 0.2, ly: 0, rz: 0.37, rh: 0, rt: -1.2, tx: 0.03, ty: 0, tz: 0, nx: 0.1, ny: 0.15, rx: 0.12, ro: 1.0, ry: 0, re: 0.35, lx: 0.15, lo: 0.75, ly_: 0, le: 0.7, ...HANDS };
const posed = (p, size) => { const { z, y, lean, lz, ly, rz, rh, rt, ly_, ...rest } = p; return body({ z, y, lean, l: { z: lz, y: ly, out: 0.14 }, r: { z: rz, y: rh, out: 0.12, tip: rt }, ...rest, ly: ly_ }, size); };
export const lying = (size = 1) => posed(LIE, size);

/** The head snaps back, the feet go out from under them, they land on the hips, then the back, then the head, and the legs come down last. */
const FALL = [
  [0, { ...LIE, z: -0.03, y: 0.85, lean: -0.12, lz: FOOT, rz: -0.2, rh: 0, rt: 0, tx: -0.3, nx: -0.7, ny: 0.3, rx: 0.6, ro: 0.5, re: 1.1, lx: 0.8, lo: 0.45, le: 1.0 }, quick],
  [0.13, { ...LIE, z: -0.22, y: 0.7, lean: -0.52, lz: 0.3, ly: 0.1, rz: -0.12, rh: 0, rt: -0.1, tx: -0.22, ty: -0.25, nx: -0.45, ny: 0.35, rx: 1.35, ro: 1.05, re: 0.45, lx: 1.7, lo: 0.75, le: 0.35 }],
  [0.27, { ...LIE, z: -0.4, y: 0.24, lean: -0.98, lz: 0.34, ly: 0.3, rz: 0.2, rh: 0.1, rt: -0.5, tx: 0.2, ty: -0.2, nx: 0.35, ny: 0.2, rx: 1.0, ro: 1.25, re: 0.5, lx: 1.45, lo: 1.05, le: 0.45 }],
  [0.37, { ...LIE, z: -LAID - 0.02, y: 0.12, lean: -1.4, lz: 0.28, ly: 0.36, rz: 0.3, rh: 0.3, rt: -0.8, tx: 0.2, ty: -0.08, nx: 0.4, rx: 0.3, ro: 1.3, re: 0.3, lx: 0.6, lo: 1.15, le: 0.5 }],
  [0.46, { ...LIE, y: 0.13, lz: 0.24, ly: 0.17, rz: 0.36, rh: 0.2, rt: -1, nx: -0.1, rx: 0.08, ro: 1.12, re: 0.42, lo: 0.95 }], [0.56, { ...LIE, rh: 0.02, nx: 0.17, tx: 0.07 }], [0.66, LIE]];
/** Head and shoulders come up, a hand goes back to the ground behind them, that hand and a foot lift the hips, a knee comes in under them, and the front leg pushes them up. */
const UP = [
  [0, LIE],
  [0.2, { ...LIE, lean: -1.5, rz: 0.34, rh: 0, rt: -1.1, tx: 0.42, ty: -0.25, nx: 0.55, rx: 0.15, ro: 0.75, re: 0.9, lx: 0.75, lo: 0.3, le: 0.6 }],
  [RISE.up, { ...LIE, z: -LAID + 0.01, y: 0.125, lean: -0.95, lz: FOOT, rz: 0.2, rh: 0, rt: -0.4, tx: 0.62, ty: -0.35, tz: -0.12, nx: 0.3, rx: -0.75, ro: 0.45, re: 0.35, lx: 1.15, lo: 0.15, le: 0.4 }],
  [RISE.sit, { ...LIE, z: -0.36, y: 0.16, lean: -0.42, lz: FOOT, rz: 0, rh: 0, rt: 0.1, tx: 0.62, ty: -0.4, tz: -0.16, nx: 0.05, rx: -0.85, ro: 0.4, re: 0.12, lx: 1.2, lo: 0.1, le: 0.5 }],
  [RISE.lift, { ...LIE, z: -0.16, y: 0.36, lean: 0.12, lz: FOOT, rz: -0.3, rh: 0.06, rt: 0.6, tx: 0.85, ty: -0.3, tz: -0.12, nx: -0.35, rx: 0.45, ro: 0.3, re: 0.45, lx: 1.0, lo: 0.12, le: 0.75 }],
  [RISE.kneel, { ...LIE, z: -0.08, y: 0.47, lean: 0.1, lz: FOOT, rz: -0.5, rh: 0.03, rt: 0.95, tx: 0.7, ty: -0.1, tz: 0, nx: -0.4, rx: 0.35, ro: 0.2, re: 0.9, lx: 0.85, lo: 0.1, le: 0.75, grip: 0.45 }],
  [RISE.drive, { ...LIE, z: 0.0, y: 0.66, lean: 0.06, lz: FOOT, rz: -0.44, rh: 0.02, rt: 0.6, tx: 0.55, ty: -0.1, tz: 0, nx: -0.3, rx: 0.55, ro: 0.2, re: 1.4, lx: 0.85, lo: 0.12, le: 1.1, grip: 0.7, fist: 0.5 }]];
const REST = LIE;

/** Off their feet and on to their back, a while there, and up again. `stay` is how long they lie, or null if they stay down. */
export function fallen(t, stay, ready, mix, size = 1) {
  if (stay === null || t < stay) { const p = posed(flow(t, FALL, TRACKS, REST), size); if (t > 0.66) { const b = sin((t - 0.66) * 3.1) * 0.03; p.tx += b; p.nx += b * 0.6; } return p; }
  const u = t - stay, p = posed(flow(u, UP, TRACKS, REST), size), done = soft((u - RISE.drive + 0.06) / (RISE.end - RISE.drive + 0.04)); if (done <= 0) { p.hand = soft((u - 0.24) / 0.16) * (1 - soft((u - RISE.lift + 0.06) / 0.14)); p.knee = soft((u - RISE.lift + 0.02) / 0.16) * (1 - soft((u - RISE.drive + 0.1) / 0.14)); return p; }
  return mix(p, ready, done);
}
/** Whether feet are held where they stand: on the way up they are, once one has been put down. */
export const footed = (t, stay) => stay !== null && t > stay + RISE.sit;
const TO = { R: new Vector3(), L: new Vector3() };
/** The hand they push up with stays on its spot on the ground, and the other one leans on a knee. */
export function leaning(c, pose, size = 1) {
  const { hand = 0, knee = 0 } = pose; if (hand < 0.02 && knee < 0.02) { if (c.leans) { c.reach('L', null, 0); c.reach('R', null, 0); c.leans = false; } return; }
  c.leans = true; c.group.updateMatrixWorld(true); if (hand >= 0.02) c.reach('R', c.group.localToWorld(TO.R.set(-0.3 * size, 0.045, -0.62 * size)), hand); else c.reach('R', null, 0);
  if (knee >= 0.02) { c.bone('shinL').getWorldPosition(TO.L); TO.L.y += 0.075 * size; c.reach('L', TO.L, knee * 0.85); } else c.reach('L', null, 0);
}
