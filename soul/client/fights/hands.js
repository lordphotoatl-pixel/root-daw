// What hands do in a fight, once the rest of the body is where it should be: fists that close, wrists that are straight behind a punch,
// and palms that lie flat on whatever they hold or lean on. It only turns hands and fingers; where a hand is, the arm decides.
import { Matrix4, Quaternion, Vector3 } from 'three';
import { onHand } from '../characters/rig.js';
import { lockOf, MOVES } from '../../server/fights/rules.mjs';
const { sin, cos, min, max } = Math, clamp = (v, a = 0, b = 1) => min(b, max(a, v)), soft = t => { const c = clamp(t); return c * c * (3 - 2 * c); }, V = () => new Vector3(), Q = () => new Quaternion();
/** Along the fingers and out of the palm, as each hand has them. */
const at = p => new Vector3(...p), O = at(onHand(0, 0, 0)), ALONG = at(onHand(1, 0, 0)).sub(O).normalize(), OUT = at(onHand(0, 0, 1)).sub(O).normalize(), OWN = {};
for (const [side, m] of [['L', 1], ['R', -1]]) { const f = ALONG.clone(), n = OUT.clone(); f.x *= m; n.x *= m; OWN[side] = { f, n, q: turnedTo(f, n, Q()).invert() }; }
const M = new Matrix4(), X = V(), Y = V(), Z = V(), F = V(), N = V(), A = V(), B = V(), P = Q(), WANT = Q(), NONE = Q(), AXIS = new Vector3(0, 0, 1), T = Q();
function turnedTo(f, n, out) { const m = new Matrix4(), x = f.clone().normalize(), z = n.clone().addScaledVector(x, -n.dot(x)).normalize(), y = z.clone().cross(x); return out.setFromRotationMatrix(m.makeBasis(x, y, z)); }
/** The most a wrist bends, in radians. */
const MOST = 1.25;
/** Turns a hand so that its fingers point along `f` and its palm faces `n`, as far as a wrist goes. */
function lay(c, side, f, n, much) {
  if (much < 0.01) return; const hand = c.bone('hand' + side); X.copy(f).normalize(); Z.copy(n).addScaledVector(X, -n.dot(X)); if (Z.lengthSq() < 1e-6) return; Z.normalize(); Y.copy(Z).cross(X);
  WANT.setFromRotationMatrix(M.makeBasis(X, Y, Z)).multiply(OWN[side].q); hand.parent.getWorldQuaternion(P); WANT.premultiply(P.invert()); const far = NONE.angleTo(WANT); if (far > MOST) T.copy(NONE).slerp(WANT, MOST / far), WANT.copy(T);
  hand.quaternion.slerp(WANT, much);
}
const curl = (c, name, side, angle, much) => { const m = side === 'L' ? -1 : 1; c.bone(name + side).quaternion.slerp(T.setFromAxisAngle(AXIS, m * angle), much); };
/** Fingers, from flat (0) through round something (1) to a fist (`fist`). */
export const FIST = { index: 1.62, indexTip: 1.6, grip: 1.68, gripTip: 1.62 };
function close(c, side, much) { for (const [name, a] of Object.entries(FIST)) curl(c, name, side, a, much); }
function round(c, side, a, much) { for (const [name, k] of [['index', 0.8], ['indexTip', 0.75], ['grip', 0.9], ['gripTip', 0.8]]) curl(c, name, side, a * k, much); }
/** A palm on somebody: fingers go on the way the arm was going, round what they hold. */
function onto(c, side, point, a, much) {
  c.bone('hand' + side).getWorldPosition(A); c.bone('forearm' + side).getWorldPosition(B); F.copy(A).sub(B).normalize(); N.copy(point).sub(A); if (N.lengthSq() < 1e-5) N.copy(F); N.normalize(); X.copy(F).addScaledVector(N, -F.dot(N)); if (X.lengthSq() < 0.04) X.set(0, 1, 0).addScaledVector(N, -N.y); lay(c, side, F.copy(X), N, much); round(c, side, a, much);
}
const POINT = V();
/** `s` is what they're doing, as fighting() has it; `held` is what gripping() holds: { L, R } of { at, round, much }. */
export function hands(c, s, pose, held) {
  if (!c.bones || !c.levels[c.shown ?? 1]) return; const { doing = '', t = 0 } = s, m = MOVES[doing], lock = lockOf(doing), fist = pose.fist ?? 0;
  for (const side of ['L', 'R']) {
    const h = held?.[side]; if (h && h.much > 0.02) continue;
    if (fist > 0.6) { const k = (fist - 0.6) / 0.4; close(c, side, k); c.bone('hand' + side).quaternion.slerp(NONE, k * 0.85); }
  }
  if (held || pose.hand > 0.02 || doing === 'palm') c.group.updateMatrixWorld(true);
  if (held) for (const side of ['L', 'R']) { const h = held[side]; if (h && h.much > 0.02) onto(c, side, h.at, h.round, h.much); }
  if (pose.hand > 0.02) { const a = c.group.rotation.y; F.set(-sin(a) - cos(a) * 0.5, 0, -cos(a) + sin(a) * 0.5); lay(c, 'R', F, N.set(0, -1, 0), pose.hand); round(c, 'R', 0.12, pose.hand); }
  if (doing === 'palm' && !lock) { const ms = t * 1000, k = soft((ms - m.wind * 0.35) / (m.wind * 0.6)) * (1 - soft((ms - m.wind - m.live) / 110)), a = c.group.rotation.y, side = s.lefty ? 'L' : 'R'; lay(c, side, F.set(sin(a) * 0.25, 1, cos(a) * 0.25), N.set(sin(a), 0.1, cos(a)), k); round(c, side, 0.22, k); }
}
