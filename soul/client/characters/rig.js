// The skeleton every character shares, which bone moves which part, and how a body is made tall, wide, soft or strong.
// Metres, Y up, facing +Z. L is the character's own left (+X). Sculpted with the arms held out at an angle; at rest they hang.
export const ARM = { x: 0.7193, y: -0.6947 };              // the way an arm points as sculpted, for the left side
const SH = [0.163, 1.372, -0.012], UP = 0.262, FORE = 0.238, EL = [SH[0] + ARM.x * UP, SH[1] + ARM.y * UP, SH[2]], WR = [EL[0] + ARM.x * FORE, EL[1] + ARM.y * FORE, EL[2] + 0.004];
/** A spot on the left hand: along the fingers, across towards the thumb, out of the palm. */
export const onHand = (a, z, n) => [WR[0] + ARM.x * a + ARM.y * n, WR[1] + ARM.y * a - ARM.x * n, WR[2] + z];
export const FINGERS = [   // across, start, length, thickness, name
  [0.0305, 0.089, 0.068, 0.0096, 'index'], [0.0105, 0.094, 0.077, 0.0098, 'grip'], [-0.0098, 0.091, 0.071, 0.0094, 'grip'], [-0.029, 0.083, 0.055, 0.0084, 'grip']];
export const EYE = [0.0335, 1.638, 0.087], EYE_R = 0.029;
/** Where the lips meet: a wide smile that goes up at the sides. */
export const seam = x => 1.5295 + x * x * 2;
/** How thick the felt of a lid is. */
export const LID = 0.0022;
const both = list => ['L', 'R'].flatMap((s, i) => list.map(([name, parent, at]) => [name + s, parent && (/^(chest|hips|head)$/.test(parent) ? parent : parent + s), [i ? -at[0] : at[0], at[1], at[2]]]));
/** [name, parent, where]. The order is part of the format: add at the end only. */
export const BONES = [
  ['hips', null, [0, 0.93, 0]], ['spine', 'hips', [0, 1.05, -0.005]], ['chest', 'spine', [0, 1.19, -0.01]], ['neck', 'chest', [0, 1.425, -0.018]], ['head', 'neck', [0, 1.505, -0.006]], ['jaw', 'head', [0, 1.56, 0.02]],
  ...both([['collar', 'chest', [0.03, 1.385, -0.005]], ['arm', 'collar', SH], ['forearm', 'arm', EL], ['hand', 'forearm', WR], ['index', 'hand', onHand(0.089, 0.03, 0)], ['indexTip', 'index', onHand(0.121, 0.03, 0)], ['grip', 'hand', onHand(0.09, -0.009, 0)], ['gripTip', 'grip', onHand(0.124, -0.009, 0)], ['thumb', 'hand', onHand(0.028, 0.03, 0.006)], ['thumbTip', 'thumb', onHand(0.062, 0.058, 0.01)],
    ['thigh', 'hips', [0.086, 0.9, 0]], ['shin', 'thigh', [0.096, 0.49, 0.006]], ['foot', 'shin', [0.103, 0.085, -0.014]], ['toes', 'foot', [0.11, 0.028, 0.092]],
    ['eye', 'head', EYE], ['lid', 'head', EYE], ['brow', 'head', [0.04, 1.68, 0.083]], ['lip', 'head', [0.07, 1.539, 0.085]]])];
export const BONE = Object.fromEntries(BONES.map(([n], i) => [n, i]));
export const PARENT = BONES.map(([, p]) => p ? BONE[p] : -1);
export const REST = BONES.map(([, , at]) => at);

const clamp = (x, a = 0, b = 1) => x < a ? a : x > b ? b : x, step = (a, b, x) => { const t = clamp((x - a) / (b - a)); return t * t * (3 - 2 * t); };
const bump = (x, y, z, cx, cy, cz, rx, ry, rz) => { const d = ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 + ((z - cz) / rz) ** 2; return d >= 1 ? 0 : (1 - d) ** 2; };

/** Where along the arm (metres from the shoulder) and how much of an arm this spot is. */
export function armAt(x, y) { const ax = Math.abs(x) - SH[0], b = y - SH[1], along = ax * ARM.x + b * ARM.y, over = -ax * ARM.y + b * ARM.x; return [along, over]; }
/** How much of the arm a spot under it is. Close to the armpit sleeve and side run into each other; further down there's air between them, and even the thickest sleeve is all sleeve. */
const under = (along, over) => { const t = step(0.09, 0.18, along), far = Math.max(0, along - 0.18); return step(-0.115 - far * 0.4, -0.05 - 0.054 * t - far * 0.3, over); };
/** Adds [bone, weight] pairs for a spot. `kind` is how the part hangs: body, head, hair, skirt, or the name of one bone. */
export function weigh(x, y, z, kind, out) {
  out.length = 0;
  const add = (name, w) => { if (w > 1e-3) out.push(BONE[name], w); }, s = x >= 0 ? 'L' : 'R', ax = Math.abs(x);
  if (typeof kind === 'number') { out.push(kind, 1); return out; }
  if (kind === 'mouth') { out.push(BONE[y > seam(x) ? 'head' : 'jaw'], 1); return out; }
  if (kind === 'dress') kind = y < 1.0 ? 'skirt' : 'body';
  if (BONE[kind] !== undefined && kind !== 'head') { out.push(BONE[kind], 1); return out; }
  if (BONE[kind + 'L'] !== undefined) { out.push(BONE[kind + s], 1); return out; }
  const headness = kind === 'head' ? 1 : step(1.462, 1.512, y + z * 0.5);
  if (kind === 'hair') { const w = step(1.36, 1.5, y); add('head', w); add('neck', (1 - w) * w); const low = (1 - w) * (1 - w), c = step(1.1, 1.24, y), b = step(0.965, 1.085, y); add('chest', low * c); add('spine', low * (1 - c) * b); add('hips', low * (1 - c) * (1 - b)); return out; }
  if (kind === 'head' || headness > 0.999) {
    // Everything under the mouth follows the jaw, all the way across; the corners can be pulled.
    const lower = step(0.0012, -0.0012, y - seam(Math.min(0.085, ax))), jaw = kind === 'head' || ax < 0.115 ? lower * step(-0.012, 0.03, z) * step(0.108, 0.082, ax) * step(1.462, 1.485, y) : 0;
    const lip = bump(ax, y, z, 0.078, 1.5415, 0.07, 0.036, 0.034, 0.06) * 0.8;
    add('lip' + s, lip); add('jaw', jaw * (1 - lip)); add('head', (1 - lip) * (1 - jaw));
    return out;
  }
  const [along, over] = armAt(x, y), inArm = kind === 'skirt' ? 0 : step(-0.05, 0.055, along) * under(along, over) * (1 - step(0.035, 0.065, z) * step(1.35, 1.315, y) * step(0.17, 0.135, ax));   // the front of the chest, and the pockets on it, stay where they are
  if (inArm > 0) {
    const elbow = step(UP - 0.034, UP + 0.034, along), wrist = step(UP + FORE - 0.018, UP + FORE + 0.02, along);
    add('arm' + s, inArm * (1 - elbow)); add('forearm' + s, inArm * elbow * (1 - wrist));
    if (wrist > 0) {
      const a = along - UP - FORE, across = z - WR[2], palm = -over;
      const edge = 0.024 + clamp((a - 0.03) / 0.04) * 0.021, thumb = step(edge, edge + 0.012, across) * step(0.004, 0.03, a), f = step(0.079, 0.1, a) * (1 - thumb), tip = step(0.113, 0.13, a), index = step(0.013, 0.027, across), tTip = step(0.045, 0.068, a);
      const w = inArm * wrist;
      add('thumb' + s, w * thumb * (1 - tTip)); add('thumbTip' + s, w * thumb * tTip);
      add('index' + s, w * f * index * (1 - tip)); add('indexTip' + s, w * f * index * tip); add('grip' + s, w * f * (1 - index) * (1 - tip)); add('gripTip' + s, w * f * (1 - index) * tip);
      add('hand' + s, w * (1 - thumb - f)); void palm;
    }
  }
  let rest = 1 - inArm;
  if (rest <= 0) return out;
  const legs = step(0.965, 0.835, y - ax * 0.12) * (kind === 'skirt' ? 0.9 : 1);
  if (legs > 0) {
    const l = kind === 'skirt' ? step(-0.075, 0.075, x) : step(0, 1, 0.5 + x / (0.005 + 0.025 * step(0.74, 0.83, y)));
    for (const [q, w] of [['L', l], ['R', 1 - l]]) { const g = rest * legs * w, knee = kind === 'skirt' ? 0 : step(0.535, 0.445, y), ankle = kind === 'skirt' ? 0 : step(0.115, 0.066, y), toe = step(0.075, 0.108, z) * ankle; add('thigh' + q, g * (1 - knee)); add('shin' + q, g * knee * (1 - ankle)); add('foot' + q, g * ankle * (1 - toe)); add('toes' + q, g * toe); }
    rest *= 1 - legs;
  }
  const spine = step(0.965, 1.085, y), chest = step(1.1, 1.24, y), neck = step(1.4, 1.452, y + z * 0.3) * step(0.13, 0.07, ax), collar = step(0.05, 0.14, ax) * step(1.29, 1.37, y) * (1 - neck) * 0.75;
  add('hips', rest * (1 - spine)); add('spine', rest * spine * (1 - chest)); const up = rest * spine * chest;
  add('collar' + s, up * collar); add('chest', up * (1 - neck) * (1 - collar)); add('neck', up * neck * (1 - headness)); add('head', up * neck * headness);
  return out;
}

/** How a puppet is built: a big round head on a short neck, soft hands a little larger than life. */
export const BUILT = { head: 0.14, neck: 0.19, neckLong: 0.9, hand: 1.08, foot: 1.02, legs: 0.98, range: 1.25, lid: -0.05 };
/** How each spot moves when somebody is heavier, curvier, stronger: MakeHuman's own shapes (CC0), measured by tools/characters/fit.py. build.js hands them over once they're read. */
let bends = null;
export const bend = b => { bends = b; };
/** Adds up every shape in `much` ([which, how much]) at one spot. */
function moved(x, y, z, much, o) {
  o[0] = o[1] = o[2] = 0; if (!bends || !much.length) return; const { lo, cell, n: [nx, ny, nz], size, data } = bends, s = x < 0 ? -1 : 1;
  const a = clamp((x * s - lo[0]) / cell, 0, nx - 1.001), b = clamp((y - lo[1]) / cell, 0, ny - 1.001), c = clamp((z - lo[2]) / cell, 0, nz - 1.001), i = a | 0, j = b | 0, k = c | 0, u = a - i, v = b - j, w = c - k, all = nx * ny * nz, at = (i * ny + j) * nz + k, R = ny * nz;
  const w0 = (1 - u) * (1 - v) * (1 - w), w1 = (1 - u) * (1 - v) * w, w2 = (1 - u) * v * (1 - w), w3 = (1 - u) * v * w, w4 = u * (1 - v) * (1 - w), w5 = u * (1 - v) * w, w6 = u * v * (1 - w), w7 = u * v * w;
  for (const [q, m] of much) { const f = size[q] / 127 * m; for (let e = 0; e < 3; ++e) { const p = (q * 3 + e) * all + at; o[e] += f * (w0 * data[p] + w1 * data[p + 1] + w2 * data[p + nz] + w3 * data[p + nz + 1] + w4 * data[p + R] + w5 * data[p + R + 1] + w6 * data[p + R + nz] + w7 * data[p + R + nz + 1]); } }
  o[0] *= s;
}
/** Numbers from 0 to 100 become how each bone is stretched. 50 everywhere is the body as sculpted. */
export function shapeOf(look) {
  const v = k => ((look[k] ?? 50) - 50) / 50, up = k => Math.max(0, v(k)), f = v('frame'), fat = v('weight'), big = up('weight'), thin = Math.max(0, -fat), fit = up('muscle'), H = v('height'), shoulders = v('shoulders'), hips = v('hips'), leg = v('legs_');
  const overall = 0.95 * (1 + H * (H > 0 ? 0.125 : 0.15)), k = [];
  const set = (name, x, y, z) => { for (const n of BONE[name] !== undefined ? [name] : [name + 'L', name + 'R']) k[BONE[n]] = [x, y, z]; };
  // The shapes do the flesh; the bones only do what's longer, shorter or broader. For arms, x is along the arm; y and z are its thickness.
  set('hips', 1, 1, 1); set('spine', 1, 1, 1); set('chest', 1 + shoulders * 0.08, 1, 1); set('collar', 1 + shoulders * 0.2 + fit * 0.08, 1, 1);
  set('neck', (1 + big * 0.16 + fit * 0.18 - f * 0.08) * (1 + BUILT.neck), BUILT.neckLong * (1 + v('neckLong') * 0.36) * (1 - big * 0.1), (1 + big * 0.12 + fit * 0.1 - f * 0.07) * (1 + BUILT.neck));
  set('arm', 1, 0.97, 0.97); set('forearm', 1, 0.97, 0.97);
  const hand = (1 - f * 0.06 + big * 0.06 + fit * 0.04) * BUILT.hand; for (const n of ['hand', 'index', 'indexTip', 'grip', 'gripTip', 'thumb', 'thumbTip']) set(n, hand, hand * (1 + big * 0.1), hand);
  const long = (1 + leg * 0.1) * BUILT.legs; set('thigh', 0.97, long, 0.97); set('shin', 0.97, long, 0.97);
  const foot = (1 - f * 0.05 + big * 0.05) * BUILT.foot; set('foot', foot, 1, foot); set('toes', foot, 1, foot);
  const head = (1 + BUILT.head) * 1.05 * (1 - H * 0.055) * (1 - f * 0.012) * (1 + v('head') * 0.15), tall = v('headLong') * 0.15; for (const n of ['head', 'jaw', 'eye', 'lid', 'brow', 'lip']) set(n, head * (1 - tall * 0.75), head * (1 + tall), head * (1 - tall * 0.2));
  const much = [], add = (name, m) => { const i = bends?.names.indexOf(name) ?? -1; if (i >= 0 && Math.abs(m) > 0.004) much.push([i, m]); }, pair = (key, name, plus = 1, minus = 1) => { const q = v(key); if (q > 0) add(name, q * plus); else add('no' + name, -q * minus); };
  add('curvy', f); add('heavy', big * 2.3); add('thin', thin * 1.3); add('strong', fit * 1.7); add('hips', up('hips') * 2); add('nohips', Math.max(0, -hips) * 1.4); pair('waist', 'waist', 1.9, 1.4); pair('seat', 'seat', 1.8, 1.3); pair('thighs', 'thighs', 1.4, 1.5); pair('calves', 'calves', 1.3, 1.8); pair('arms', 'arms', 1.7, 1.5);
  { const q = v('chest_') * clamp(0.62 + f * 0.5, 0.12, 1); add(q > 0 ? 'chest' : 'nochest', Math.abs(q) * 1.35); }
  // Joints follow the stretching of the bone above them.
  const at = REST.map(p => [...p]), stretch = (b, d) => { const [sx, sy, sz] = k[b], name = BONES[b][0]; if (!/^(arm|forearm|hand|index|grip|thumb)/.test(name)) return [d[0] * sx, d[1] * sy, d[2] * sz]; const m = name.endsWith('L') ? 1 : -1, a = d[0] * m * ARM.x + d[1] * ARM.y, n = -d[0] * m * ARM.y + d[1] * ARM.x, A = a * sx, N = n * sy; return [(A * ARM.x - N * ARM.y) * m, A * ARM.y + N * ARM.x, d[2] * sz]; };
  for (let b = 1; b < BONES.length; ++b) { const p = PARENT[b], d = stretch(p, [0, 1, 2].map(i => REST[b][i] - REST[p][i])); at[b] = [0, 1, 2].map(i => at[p][i] + d[i]); }
  // Heavier thighs stand further apart, and the feet stay on the floor.
  const o = [0, 0, 0]; moved(0.03, 0.72, 0, much, o); const inner = Math.max(0, -o[0]), apart = 0.004 + inner * 0.7; for (const n of ['thigh', 'shin', 'foot', 'toes']) { at[BONE[n + 'L']][0] += apart; at[BONE[n + 'R']][0] -= apart; }
  const soles = at[BONE.footL][1] - REST[BONE.footL][1], lift = 0.012 + (moved(0.2, 1.24, -0.01, much, o), Math.max(0, Math.hypot(o[0], o[1])) * 0.35);
  for (const p of at) p[1] -= soles;
  for (const [n, m] of [['L', 1], ['R', -1]]) for (const j of ['arm', 'forearm', 'hand', 'index', 'indexTip', 'grip', 'gripTip', 'thumb', 'thumbTip']) at[BONE[j + n]][0] += lift * m;
  const heads = HEADS[look.shape ?? 0] ?? HEADS[0], face = { heads, at: head_(EYE[0], EYE[1], EYE[2], heads) }; for (const n of ['jaw', 'chin', 'cheeks', 'nose', 'noseLong', 'noseUp', 'lips', 'mouth', 'eyeSize', 'eyeTilt', 'eyeGap', 'ears']) face[n] = v(n) * BUILT.range;
  // The eyes are balls that sit in the head: they go where the head goes, and never into each other.
  const eye = 1 + v('eyeSize') * 0.13 + f * 0.02, gap = Math.max(face.eyeGap * 0.0052, EYE_R * eye + 0.0012 - EYE[0] - face.at[0]);
  for (const [n, m] of [['L', 1], ['R', -1]]) for (const b of [BONE['eye' + n], BONE['lid' + n]]) { at[b][0] += m * (face.at[0] + gap) * k[b][0]; at[b][1] += face.at[1] * k[b][1]; at[b][2] += (face.at[2] - Math.max(0, gap) * 0.35) * k[b][2]; }
  return { calf: v('calves'), thigh: v('thighs'), k, at, overall, fat, big, thin, fit, f, face, much, stretch, eye, gap, tilt: face.eyeTilt * 0.17 };
}

/** Head shapes. How wide the head is at the chin, jaw, cheeks, temples and crown; how much is added to the forehead and the jaw; how deep the back is; how far the face leans out at the bottom. */
export const HEADS = [
  [1, 1, 1, 1, 1, 0, 0, 1, 0],                          // as sculpted
  [0.86, 0.84, 0.86, 0.9, 0.92, 0.6, 0.2, 0.94, 0],     // tall
  [0.88, 0.9, 0.97, 1.08, 1.13, 0.4, -0.08, 1.08, 0],   // egg: all forehead
  [1.1, 1.22, 1.13, 0.9, 0.82, 0.12, 0.02, 0.95, 0.004],    // pear: all jowls
  [1.15, 1.13, 1.05, 1.03, 1.05, 0.1, 0.1, 1, 0.003],    // block
  [0.86, 0.86, 0.85, 0.84, 0.85, 0.08, 0.95, 0.96, 0.008],   // long jaw
  [1.08, 1.12, 1.14, 1.1, 1.06, -0.06, -0.12, 1.03, 0],    // round
  [0.8, 0.88, 1.03, 1.08, 1.04, 0.1, 0.08, 1, 0]];      // heart
const LEVELS = [1.485, 1.528, 1.575, 1.645, 1.73];
/** Where a spot on or around the head goes for a head shape: [x, y, z] to add. Hair, hats and glasses go along. */
export function head_(x, y, z, h) {
  let i = 0; while (i < 3 && y > LEVELS[i + 1]) ++i; const t = clamp((y - LEVELS[i]) / (LEVELS[i + 1] - LEVELS[i])), q = t * t * (3 - 2 * t), a = h[i] + (h[i + 1] - h[i]) * q;
  const on = step(1.44, 1.485, y + z * 0.25), up = Math.max(0, y - 1.632), down = Math.max(0, 1.522 - y), lean = step(1.6, 1.5, y);
  return [x * (a - 1) * on, (up * h[5] * (1 - 0.35 * step(0.03, 0.14, up)) - Math.min(0.05, down) * h[6] * step(-0.05, 0.03, z)) * on, (z * ((a - 1) * 0.35 + (z < 0 ? h[7] - 1 : 0)) + lean * h[8] * step(0, 0.06, z)) * on];
}
/** The soft parts: bellies, busts, muscles, noses. Adds to o where this spot moves before the bones stretch it. */
export function swell(x, y, z, g, kind, o) {
  if (kind === 'cloth' && y > 1.455) { o[0] = o[1] = o[2] = 0; return; }
  if (y > 1.455 || kind === 'head' || kind === 'hair') { if (y > 1.44) face(x, y, z, g, kind, o); else if (kind === 'hair') { moved(clamp(x, -0.1, 0.1), y, z < 0 ? -0.1 : 0.1, g.much, o); o[0] = o[1] = 0; o[2] = (z < 0 ? Math.min(0, o[2]) : Math.max(0, o[2])) * step(0, 0.05, Math.abs(z)) * step(1.44, 1.36, y); } else o[0] = o[1] = o[2] = 0; return; }      // long hair lies over whatever chest or seat is under it
  moved(x, y, z, g.much, o); if (y > 1.415) { const q = step(1.455, 1.415, y); o[0] *= q; o[1] *= q; o[2] *= q; }      // the body's shapes fade out up the neck, so that no edge shows
  if (z > 0 && y > 0.86 && y < 1.3 && g.big) { const belly = bump(x, y, z, 0, 1.05, 0.08, 0.2, 0.2, 0.2) * g.big; o[2] += belly * 0.075; o[1] -= belly * 0.012; }
}
/** A puppet's face is soft foam: wider, longer, rounder. Its nose is a ball, its mouth goes all the way across. */
function face(x, y, z, g, kind, o) {
  const s = x < 0 ? -1 : 1, ax = Math.abs(x), t = g.face, on = step(1.452, 1.49, y + z * 0.25); let dx = 0, dy = 0, dz = 0;
  const hair = kind === 'hair' ? step(0.03, 0.08, z) : 1, low = step(1.6, 1.53, y) * on, round = g.big * 0.8 - g.thin * 0.3 + t.cheeks * 0.8;
  dx += x * low * (t.jaw * 0.12 + g.big * 0.07 - g.f * 0.025);
  const cheek = bump(ax, y, z, 0.075, 1.575, 0.05, 0.06, 0.05, 0.08) * hair; dx += s * cheek * round * 0.012; dz += cheek * round * 0.01;
  const chin = step(1.522, 1.485, y) * step(0.0, 0.05, z) * on; dy -= chin * t.chin * 0.014; dz += chin * t.chin * 0.006;
  if (z > 0.02 && kind !== 'hair') {
    // The whole ball grows from where it sits on the face.
    const n = step(0.034, 0.024, Math.hypot(ax, (y - 1.584) * 1.15, Math.min(0, z - 0.112))) * step(0.098, 0.109, z), size = 1 + t.nose * 0.3 - g.f * 0.08, out = 1 + t.noseLong * 0.42 - g.f * 0.06;
    dx += x * n * (size - 1); dy += (y - 1.584) * n * (size - 1) + n * step(0.112, 0.135, z) * t.noseUp * 0.008; dz += Math.max(0, z - 0.108) * n * (out * (0.6 + size * 0.4) - 1);
    const m = y - seam(ax), lips = step(0.026, 0.012, Math.abs(m)) * step(0.02, 0.05, z); dy += m * lips * t.lips * 0.42; dz += lips * t.lips * 0.0032; dx += x * step(0.05, 0.02, Math.abs(m)) * t.mouth * 0.07 * step(0.0, 0.03, z);
  }
  const w = head_(x, y, z, t.heads); dx += w[0]; dy += w[1]; dz += w[2];
  if (kind !== 'hair') { const ear = step(0.1, 0.112, ax) * step(1.55, 1.565, y) * step(1.63, 1.615, y) * step(0.035, 0.02, z); dx += s * ear * t.ears * 0.005; dy += ear * (y - 1.592) * t.ears * 0.26; dz += ear * (z + 0.008) * t.ears * 0.26; }
  o[0] = dx; o[1] = dy; o[2] = dz;
}
/** Where a sculpted spot ends up on this body. `w` comes from weigh(). */
export function place(x, y, z, w, g, kind, o) {
  if (w.length === 2 && LIDS[w[0]]) o[0] = o[1] = o[2] = 0; else swell(x, y, z, g, kind, o);
  const px = x + o[0], py = y + o[1], pz = z + o[2]; let X = 0, Y = 0, Z = 0, sum = 0;
  for (let i = 0; i < w.length; i += 2) {
    const b = w[i], q = w[i + 1], r = REST[b], a = g.at[b], [sx, sy, sz] = g.k[b], dx = px - r[0], dy = py - r[1], dz = pz - r[2]; sum += q;
    if (LIMB[b]) { const m = LIMB[b], l = (dx * m * ARM.x + dy * ARM.y) * sx, n = (-dx * m * ARM.y + dy * ARM.x) * sy; X += q * (a[0] + (l * ARM.x - n * ARM.y) * m); Y += q * (a[1] + l * ARM.y + n * ARM.x); }
    else { X += q * (a[0] + dx * sx); Y += q * (a[1] + dy * sy); }
    Z += q * (a[2] + dz * sz);
  }
  o[0] = X / sum; o[1] = Y / sum; o[2] = Z / sum;
}
const LIMB = BONES.map(([n]) => /^(arm|forearm|hand|index|grip|thumb)/.test(n) ? (n.endsWith('L') ? 1 : -1) : 0);
const LIDS = BONES.map(([n]) => /^(lid|eye)/.test(n));

