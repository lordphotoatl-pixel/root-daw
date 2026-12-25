// The skeleton every character shares, which bone moves which part, and how a body is made tall, wide, soft or strong.
// Metres, Y up, facing +Z. L is the character's own left (+X). Sculpted with the arms held out at an angle; at rest they hang.
const S = Math.SQRT1_2;
export const ARM = { x: 0.7193, y: -0.6947 };              // the way an arm points as sculpted, for the left side
const SH = [0.163, 1.372, -0.012], UP = 0.262, FORE = 0.238, EL = [SH[0] + ARM.x * UP, SH[1] + ARM.y * UP, SH[2]], WR = [EL[0] + ARM.x * FORE, EL[1] + ARM.y * FORE, EL[2] + 0.004];
/** A spot on the left hand: along the fingers, across towards the thumb, out of the palm. */
export const onHand = (a, z, n) => [WR[0] + ARM.x * a + ARM.y * n, WR[1] + ARM.y * a - ARM.x * n, WR[2] + z];
export const FINGERS = [   // across, start, length, thickness, name
  [0.0305, 0.089, 0.068, 0.0096, 'index'], [0.0105, 0.094, 0.077, 0.0098, 'grip'], [-0.0098, 0.091, 0.071, 0.0094, 'grip'], [-0.029, 0.083, 0.055, 0.0084, 'grip']];
export const EYE = [0.0384, 1.611, 0.0806], EYE_R = 0.0152;
/** The opening between the lids: half as wide, up and down from the middle of the eye. The lid itself is thick, and slides behind the skin. */
export const OPEN = { wide: 0.0178, up: 0.0074, low: 0.0058, lid: 0.0022 };
export const opening = (u, v) => { const c = u * 0.13, q = v + 0.0002 - c; return [Math.abs(u / OPEN.wide) ** 1.12, q / (q > 0 ? OPEN.up : OPEN.low)]; };
const both = list => ['L', 'R'].flatMap((s, i) => list.map(([name, parent, at]) => [name + s, parent && (/^(chest|hips|head)$/.test(parent) ? parent : parent + s), [i ? -at[0] : at[0], at[1], at[2]]]));
/** [name, parent, where]. The order is part of the format: add at the end only. */
export const BONES = [
  ['hips', null, [0, 0.93, 0]], ['spine', 'hips', [0, 1.05, -0.005]], ['chest', 'spine', [0, 1.19, -0.01]], ['neck', 'chest', [0, 1.425, -0.018]], ['head', 'neck', [0, 1.505, -0.006]], ['jaw', 'head', [0, 1.56, 0.02]],
  ...both([['collar', 'chest', [0.03, 1.385, -0.005]], ['arm', 'collar', SH], ['forearm', 'arm', EL], ['hand', 'forearm', WR], ['index', 'hand', onHand(0.089, 0.03, 0)], ['indexTip', 'index', onHand(0.121, 0.03, 0)], ['grip', 'hand', onHand(0.09, -0.009, 0)], ['gripTip', 'grip', onHand(0.124, -0.009, 0)], ['thumb', 'hand', onHand(0.028, 0.03, 0.006)], ['thumbTip', 'thumb', onHand(0.062, 0.058, 0.01)],
    ['thigh', 'hips', [0.086, 0.9, 0]], ['shin', 'thigh', [0.096, 0.49, 0.006]], ['foot', 'shin', [0.103, 0.085, -0.014]], ['toes', 'foot', [0.11, 0.028, 0.092]],
    ['eye', 'head', EYE], ['lid', 'head', EYE], ['brow', 'head', [0.04, 1.636, 0.095]], ['lip', 'head', [0.026, 1.529, 0.102]]])];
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
  if (kind === 'mouth') { out.push(BONE[y > 1.529 ? 'head' : 'jaw'], 1); return out; }
  if (kind === 'dress') kind = y < 1.0 ? 'skirt' : 'body';
  if (BONE[kind] !== undefined && kind !== 'head') { out.push(BONE[kind], 1); return out; }
  if (BONE[kind + 'L'] !== undefined) { out.push(BONE[kind + s], 1); return out; }
  const headness = kind === 'head' ? 1 : step(1.462, 1.512, y + z * 0.5);
  if (kind === 'hair') { const w = step(1.36, 1.5, y); add('head', w); add('neck', (1 - w) * w); add('chest', (1 - w) * (1 - w)); return out; }
  if (kind === 'head' || headness > 0.999) {
    // The lower lip and chin follow the jaw; the corners of the mouth can be pulled.
    const lower = step(1.5315, 1.5285, y + 0) , jaw = kind === 'head' || ax < 0.095 ? lower * step(0.0, 0.055, z) * step(0.075, 0.02, ax) * step(1.462, 1.485, y) : 0;
    const lip = bump(ax, y, z, 0.029, 1.53, 0.1, 0.026, 0.025, 0.04) * 0.85 * step(0, 0.02, ax);
    add('lip' + s, lip); add('jaw', jaw * (1 - lip)); add('head', (1 - lip) * (1 - jaw));
    return out;
  }
  const [along, over] = armAt(x, y), inArm = kind === 'skirt' ? 0 : step(-0.05, 0.055, along) * under(along, over) * (1 - step(0.035, 0.065, z) * step(1.35, 1.315, y) * step(0.17, 0.135, ax));   // the front of the chest, and the pockets on it, stay where they are
  if (inArm > 0) {
    const elbow = step(UP - 0.034, UP + 0.034, along), wrist = step(UP + FORE - 0.018, UP + FORE + 0.02, along);
    add('arm' + s, inArm * (1 - elbow)); add('forearm' + s, inArm * elbow * (1 - wrist));
    if (wrist > 0) {
      const a = along - UP - FORE, across = z - WR[2], palm = -over;
      const edge = 0.024 + clamp((a - 0.03) / 0.04) * 0.021, thumb = step(edge, edge + 0.012, across) * step(0.004, 0.03, a), f = step(0.079, 0.1, a) * (1 - thumb), tip = step(0.113, 0.13, a), index = step(0.0195, 0.0215, across), tTip = step(0.045, 0.068, a);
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

/** Ways to draw the same person. Added to what the sliders say. `m` is what a man's face gets on top. */
/** How someone is drawn. Everyone is clay unless their look says otherwise. */
export const artOf = look => look.art ?? 'clay';
export const ARTS = {
  // Real faces on long, lean bodies, a little larger than life in the head, hands and shoes.
  clay: { head: 0.03, neck: -0.12, eye: 0.06, blush: 0.05, range: 1.25, legs: 1.1, hand: 1.08, foot: 1.02, lid: 0.09, face: {}, torso: 0.9, limb: 0.86, neckLong: 1.2 },
  now: {},
  cartoon: { head: 0.2, neck: -0.12, eye: 0.22, blush: 0.35, face: { nose: -0.35, noseLong: -0.35, noseUp: 0.9, cheeks: 0.5, chin: -0.55, jaw: -0.25, eyeGap: 1.1, mouth: -0.15, ears: -0.3 } },
  real: { head: -0.09, eye: -0.24, blush: -0.55, face: { nose: 0, noseLong: 0.6, noseUp: -0.2, cheeks: -0.6, chin: 0.3, jaw: 0.1, eyeGap: -0.3, mouth: 0.35, lips: 0.15, ears: -0.45 }, m: { jaw: 0.3 } },
  toy: { head: 0.46, neck: -0.2, eye: -0.04, blush: 0.7, face: { nose: -0.9, noseLong: -1.1, noseUp: 0.5, cheeks: 0.75, chin: -1, jaw: 0.35, eyeGap: 1.6, mouth: -0.7, ears: -0.5 } },
  hero: { head: -0.04, neck: 0.08, eye: -0.12, blush: -0.4, face: { nose: 0.1, noseLong: 0.75, cheeks: -1.2, chin: 0.6, jaw: 0.25, mouth: 0.5, lips: 0.3, eyeTilt: 0.7, ears: -0.3 }, m: { jaw: 0.6, chin: 0.1, lips: -0.3 } },
  anime: { head: 0.16, neck: -0.2, eye: 0.3, blush: 0.2, face: { nose: -1, noseLong: -0.8, noseUp: 0.6, cheeks: 0.05, chin: -0.25, jaw: -1, eyeGap: 0.7, eyeTilt: 0.35, mouth: -1.1, lips: -0.6, ears: -0.7 } },
};
/** Numbers from 0 to 100 become how each bone is stretched. 50 everywhere is the body as sculpted. */
export function shapeOf(look) {
  const v = k => ((look[k] ?? 50) - 50) / 50, up = k => Math.max(0, v(k)), f = v('frame'), fat = v('weight'), big = up('weight'), thin = Math.max(0, -fat), fit = up('muscle'), H = v('height'), shoulders = v('shoulders'), hips = v('hips'), leg = v('legs_');
  const overall = 0.95 * (1 + H * (H > 0 ? 0.125 : 0.15)), k = [];
  const set = (name, x, y, z) => { for (const n of BONE[name] !== undefined ? [name] : [name + 'L', name + 'R']) k[BONE[n]] = [x, y, z]; };
  // For arms, x is along the arm; y and z are its thickness.
  const wide = 1 + big * 0.3 - thin * 0.1, arms = (1 + big * 0.36 - thin * 0.13 + fit * 0.27 - f * 0.09) * (1 + v('arms') * 0.16), thigh = (1 + big * 0.32 - thin * 0.13 + fit * 0.15 + f * 0.06 + hips * 0.05) * (1 + v('thighs') * (v('thighs') > 0 ? 0.36 : 0.2)), calf = (1 + big * 0.22 - thin * 0.09 + fit * 0.16 - f * 0.02) * (1 + v('calves') * 0.17), waist = v('waist');
  set('hips', wide * (1 + f * 0.085 + hips * (hips > 0 ? 0.25 : 0.14)), 1, 1 + big * 0.36 - thin * 0.08 + hips * 0.05);
  set('spine', wide * (1 - f * 0.1 + fit * 0.05 + big * 0.05 + Math.max(0, hips) * 0.07) * (1 + waist * (waist < 0 ? 0.24 : 0.17)), 1 - f * 0.01, (1 + big * 0.4 - thin * 0.08) * (1 + waist * (waist < 0 ? 0.15 : 0.12)));
  set('chest', (1 + big * 0.2 - thin * 0.07) * (1 - f * 0.065 + fit * 0.11 + shoulders * 0.07), 1, 1 + big * 0.26 - thin * 0.08 + fit * 0.12 - f * 0.05);
  set('collar', 1 + shoulders * 0.16 + fit * 0.1 - f * 0.09 + big * 0.06, 1 + fit * 0.1, 1 + fit * 0.12 + big * 0.15);
  set('neck', 1 + big * 0.3 + fit * 0.24 - f * 0.1 - thin * 0.05, 1 + f * 0.05 - big * 0.12, 1 + big * 0.26 + fit * 0.16 - f * 0.08);
  set('arm', 1, arms * (1 + shoulders * 0.04), arms); set('forearm', 1, 1 + (arms - 1) * 0.72, 1 + (arms - 1) * 0.72);
  const hand = 1 - f * 0.06 + big * 0.06 + fit * 0.04; for (const n of ['hand', 'index', 'indexTip', 'grip', 'gripTip', 'thumb', 'thumbTip']) set(n, hand, hand * (1 + big * 0.12), hand);
  set('thigh', thigh, 1 + leg * 0.1, thigh); set('shin', calf, 1 + leg * 0.1, calf);
  const foot = 1 - f * 0.05 + big * 0.05; set('foot', foot, 1, foot); set('toes', foot, 1, foot);
  const art = ARTS[artOf(look)] ?? ARTS.now; k[BONE.neck][0] *= 1 + (art.neck ?? 0); k[BONE.neck][2] *= 1 + (art.neck ?? 0);
  const head = (1 + (art.head ?? 0)) * 1.05 * (1 - H * 0.055) * (1 - f * 0.012) * (1 + v('head') * 0.15); const tall = v('headLong') * (art.range ? 0.17 : 0.08) || 0; for (const n of ['head', 'jaw', 'eye', 'lid', 'brow', 'lip']) set(n, head * (1 - tall * 0.75), head * (1 + tall), head * (1 - tall * 0.2));
  if (art.torso) { for (const n of ['hips', 'spine', 'chest']) { k[BONE[n]][0] *= art.torso; k[BONE[n]][2] *= art.torso * 1.03; } for (const n of ['arm', 'forearm', 'thigh', 'shin']) for (const s of ['L', 'R']) { const b = k[BONE[n + s]]; b[/arm/.test(n) ? 1 : 0] *= art.limb; b[2] *= art.limb; } k[BONE.neck][1] *= art.neckLong * (1 + v('neckLong') * 0.36); }
  if (art.legs) { for (const n of ['thighL', 'thighR', 'shinL', 'shinR']) k[BONE[n]][1] *= art.legs; for (const n of ['hand', 'index', 'indexTip', 'grip', 'gripTip', 'thumb', 'thumbTip']) for (const s of ['L', 'R']) k[BONE[n + s]] = k[BONE[n + s]].map(q => q * art.hand); for (const n of ['footL', 'footR', 'toesL', 'toesR']) k[BONE[n]] = [k[BONE[n]][0] * art.foot, 1, k[BONE[n]][2] * art.foot]; }
  // Joints follow the stretching of the bone above them.
  const at = REST.map(p => [...p]), stretch = (b, d) => { const [sx, sy, sz] = k[b], name = BONES[b][0]; if (!/^(arm|forearm|hand|index|grip|thumb)/.test(name)) return [d[0] * sx, d[1] * sy, d[2] * sz]; const m = name.endsWith('L') ? 1 : -1, a = d[0] * m * ARM.x + d[1] * ARM.y, n = -d[0] * m * ARM.y + d[1] * ARM.x, A = a * sx, N = n * sy; return [(A * ARM.x - N * ARM.y) * m, A * ARM.y + N * ARM.x, d[2] * sz]; };
  for (let b = 1; b < BONES.length; ++b) { const p = PARENT[b], d = stretch(p, [0, 1, 2].map(i => REST[b][i] - REST[p][i])); at[b] = [0, 1, 2].map(i => at[p][i] + d[i]); }
  // Heavier thighs stand further apart, and the feet stay on the floor.
  const apart = Math.max(0, thigh * 0.073 + 0.004 - at[BONE.thighL][0] * 0.96); for (const n of ['thigh', 'shin', 'foot', 'toes']) { at[BONE[n + 'L']][0] += apart; at[BONE[n + 'R']][0] -= apart; }
  const soles = at[BONE.footL][1] - REST[BONE.footL][1], lift = arms > 1 ? (arms - 1) * 0.03 : 0;
  for (const p of at) p[1] -= soles;
  for (const [n, m] of [['L', 1], ['R', -1]]) for (const j of ['arm', 'forearm', 'hand', 'index', 'indexTip', 'grip', 'gripTip', 'thumb', 'thumbTip']) at[BONE[j + n]][0] += lift * m;
  const heads = HEADS[look.shape ?? 0] ?? HEADS[0], face = { heads, lines: (look.lines ?? 50) / 100, at: head_(EYE[0], EYE[1], EYE[2] + 0.02, heads) }; for (const n of ['jaw', 'chin', 'cheeks', 'nose', 'noseLong', 'noseUp', 'lips', 'mouth', 'eyeSize', 'eyeTilt', 'eyeGap', 'ears']) face[n] = v(n) * (art.range ?? 1);
  for (const n in art.face) face[n] += art.face[n]; if (f < 0) for (const n in art.m) face[n] += art.m[n];
  for (const [n, m] of [['L', 1], ['R', -1]]) for (const b of [BONE['eye' + n], BONE['lid' + n]]) { at[b][0] += m * (face.at[0] + face.eyeGap * 0.0052) * k[b][0]; at[b][1] += face.at[1] * k[b][1]; at[b][2] += face.at[2] * k[b][2]; }
  return { calf: v('calves'), thigh: v('thighs'), k, at, overall, fat, big, thin, fit, f, face, bust: up('chest_') * (0.4 + 0.75 * clamp(0.5 + f / 2)) + Math.max(0, f) * 0.32 * (1 + Math.min(0, v('chest_')) * 0.8), seat: Math.max(0, hips) * 0.4 + Math.max(0, f) * 0.35 + big * 0.5 + v('seat') * (v('seat') > 0 ? 0.95 : 0.3), stretch, eye: 1 + v('eyeSize') * 0.14 + f * 0.03 + (art.eye ?? 0) };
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
const LEVELS = [1.485, 1.528, 1.572, 1.64, 1.72];
/** Where a spot on or around the head goes for a head shape: [x, y, z] to add. Hair, hats and glasses go along. */
export function head_(x, y, z, h) {
  let i = 0; while (i < 3 && y > LEVELS[i + 1]) ++i; const t = clamp((y - LEVELS[i]) / (LEVELS[i + 1] - LEVELS[i])), q = t * t * (3 - 2 * t), a = h[i] + (h[i + 1] - h[i]) * q;
  const on = step(1.44, 1.485, y + z * 0.25), up = Math.max(0, y - 1.632), down = Math.max(0, 1.522 - y), lean = step(1.6, 1.5, y);
  return [x * (a - 1) * on, (up * h[5] * (1 - 0.35 * step(0.03, 0.14, up)) - Math.min(0.05, down) * h[6] * step(-0.05, 0.03, z)) * on, (z * ((a - 1) * 0.35 + (z < 0 ? h[7] - 1 : 0)) + lean * h[8] * step(0, 0.06, z)) * on];
}
/** The soft parts: bellies, busts, muscles, noses. Adds to o where this spot moves before the bones stretch it. */
export function swell(x, y, z, g, kind, o) {
  const s = x < 0 ? -1 : 1, ax = Math.abs(x); let dx = 0, dy = 0, dz = 0;
  if (kind === 'cloth' && y > 1.455) { o[0] = o[1] = o[2] = 0; return; }
  if (y > 1.455 || kind === 'head' || kind === 'hair') { if (y > 1.44) face(x, y, z, g, kind, o); else o[0] = o[1] = o[2] = 0; return; }
  const [along, over] = armAt(x, y), arm = along > 0.02 && under(along, over) > (along < 0.09 ? 0.77 : 0.5);
  if (!arm) {
    if (y > 0.86 && y < 1.36) {
      const belly = bump(x, y, z, 0, 1.055, 0.07, 0.2, 0.2, 0.17); dz += belly * (g.big * 0.13 - g.thin * 0.01); dy -= belly * g.big * 0.025; dx += s * bump(ax, y, z, 0.13, 1.05, 0, 0.12, 0.16, 0.14) * g.big * 0.035;
      const b = bump(ax, y, z, 0.066, 1.262, 0.095, 0.088, 0.098, 0.105); if (z > 0) { dz += b * g.bust * 0.082; dy -= b * g.bust * 0.018; dx += s * b * g.bust * 0.007; }
      const pec = bump(ax, y, z, 0.07, 1.315, 0.075, 0.1, 0.075, 0.09); if (z > 0) dz += pec * g.fit * 0.026 * (1 - Math.max(0, g.f) * 0.8);
      dx -= s * bump(ax, y, z, 0.13, 1.085, 0, 0.1, 0.13, 0.2) * Math.max(0, g.f) * 0.016;
      dx += s * bump(ax, y, z, 0.15, 1.27, -0.03, 0.08, 0.12, 0.12) * g.fit * 0.024;
    }
    if (y < 1.06 && y > 0.7) { const seat = bump(ax, y, z, 0.07, 0.905, -0.085, 0.105, 0.135, 0.12); if (z < 0) dz -= seat * g.seat * 0.058; dx += s * bump(ax, y, z, 0.15, 0.87, 0, 0.1, 0.18, 0.16) * (Math.max(0, g.f) * 0.016 + g.big * 0.012); }
    if (y < 0.8 && y > 0.2) { dz += bump(ax, y, z, 0.095, 0.66, 0.06, 0.09, 0.17, 0.09) * g.fit * 0.02; dz -= bump(ax, y, z, 0.1, 0.36, -0.045, 0.07, 0.12, 0.08) * (g.fit * 0.018 + g.calf * 0.017); dx += s * (bump(ax, y, z, 0.135, 0.37, -0.02, 0.06, 0.12, 0.09) * g.calf * 0.009 + bump(ax, y, z, 0.15, 0.72, 0, 0.09, 0.17, 0.13) * Math.max(0, g.thigh) * 0.012); }
    if (y > 1.33) { const trap = bump(ax, y, z, 0.075, 1.425, -0.02, 0.075, 0.055, 0.08); dy += trap * (g.fit * 0.025 + g.big * 0.008 - Math.max(0, g.f) * 0.006); }
  } else if (along < 0.3) { const biceps = bump(along, 0, 0, 0.13, 0, 0, 0.11, 1, 1); dz += Math.sign(z - SH[2]) * biceps * g.fit * 0.01; const cap = bump(along, 0, 0, 0.03, 0, 0, 0.09, 1, 1); dx += s * cap * g.fit * 0.012; dy += cap * g.fit * 0.01; }
  o[0] = dx; o[1] = dy; o[2] = dz;
}
function face(x, y, z, g, kind, o) {
  const s = x < 0 ? -1 : 1, ax = Math.abs(x), t = g.face; let dx = 0, dy = 0, dz = 0;
  const hair = kind === 'hair' ? step(0.03, 0.08, z) : 1, low = step(1.6, 1.52, y) * step(1.452, 1.478, y + z * 0.3), round = g.big * 0.8 - g.thin * 0.35 + t.cheeks * 0.8;
  dx += s * step(0.015, 0.075, ax) * low * (t.jaw * 0.0125 - g.f * 0.0045 + g.big * 0.008);
  const cheek = bump(ax, y, z, 0.056, 1.552, 0.05, 0.052, 0.055, 0.07) * hair; dx += s * cheek * round * 0.0125; dz += cheek * round * 0.007;
  const under = bump(x, y, z, 0, 1.478, 0.045, 0.085, 0.036, 0.075); dy -= under * g.big * 0.018; dz += under * g.big * 0.004;
  const chin = bump(x, y, z, 0, 1.488, 0.07, 0.062, 0.042, 0.06); dy -= chin * t.chin * 0.016; dz += chin * (t.chin * 0.006 - g.f * 0.003);
  const brow = bump(x, y, z, 0, 1.638, 0.095, 0.1, 0.024, 0.05) * hair; dz -= brow * g.f * 0.0028;
  if (z > 0.06) {
    const n = bump(x, y, z, 0, 1.563, 0.118, 0.038, 0.032, 0.05), tip = bump(x, y, z, 0, 1.566, 0.128, 0.026, 0.026, 0.03), bridge = bump(x, y, z, 0, 1.595, 0.105, 0.028, 0.04, 0.035);
    dx += x * n * (t.nose * 0.5 - g.f * 0.1); dz += tip * (t.noseLong * 0.0135 - g.f * 0.0015) + bridge * t.noseLong * 0.006; dy += tip * (t.noseUp * 0.0085 + g.f * 0.0014) + n * -t.noseLong * 0.003;
    const q = bump(x, y, z, 0, 1.5295, 0.11, 0.05, 0.034, 0.055), out = Math.max(-1, Math.min(1, (y - 1.5295) / 0.007)), full = t.lips * 0.6 + g.f * 0.12; dy += q * out * full * 0.0052 * (1 - ax / 0.055); dz += q * full * 0.0062 * step(0.035, 0.005, ax); dx += x * q * (t.mouth * 0.3 - g.f * 0.04);
  }
  if (kind !== 'hair') {
    const e = bump(ax, y, z, EYE[0], EYE[1], 0.09, 0.042, 0.04, 0.06), ex = ax - EYE[0], ey = y - EYE[1], soft = step(0, 0.62, e), big = (g.eye - 1) * soft, turn = t.eyeTilt * 0.17 * soft;
    dx += s * (ex * big - ey * turn + e * t.eyeGap * 0.0052); dy += ey * big + ex * turn; dz += (z - EYE[2]) * big;
    const w = head_(x, y, z, t.heads), hold = step(0.05, 0.75, bump(ax, y, z, EYE[0], EYE[1], 0.088, 0.05, 0.047, 0.07)); dx += w[0] + (s * t.at[0] - w[0]) * hold; dy += w[1] + (t.at[1] - w[1]) * hold; dz += w[2] + (t.at[2] - w[2]) * hold;
    const ear = step(0.078, 0.092, ax) * step(1.53, 1.555, y) * step(1.66, 1.64, y) * step(0.045, 0.03, z) * step(-0.06, -0.04, z); dx += s * ear * t.ears * 0.007; dy += ear * (y - 1.592) * t.ears * 0.2; dz += ear * (z + 0.012) * t.ears * 0.22;
  }
  else { const w = head_(x, y, z, t.heads); dx += w[0]; dy += w[1]; dz += w[2]; }
  o[0] = dx; o[1] = dy; o[2] = dz;
}
/** Where a sculpted spot ends up on this body. `w` comes from weigh(). */
export function place(x, y, z, w, g, kind, o) {
  if (w.length === 2 && LID[w[0]]) o[0] = o[1] = o[2] = 0; else swell(x, y, z, g, kind, o);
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
const LID = BONES.map(([n]) => /^(lid|eye)/.test(n));
void S;
