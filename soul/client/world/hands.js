// Hands that hold and press real things. You say where a fingertip (or the palm) goes, which way the fingers point, which way the
// palm faces and how far the fingers are bent; this finds the wrist, lets the arm bring it there, and then turns the hand and bends every finger.
import * as THREE from 'three';
const { sin, cos, max, min, exp } = Math, V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z), Q = () => new THREE.Quaternion();
const TIP = { index: 0.036, grip: 0.047, thumb: 0.03 }, PAD = 0.0085;
/** The turn whose first axis is along the fingers and whose second comes out of the palm. */
export const facing = (fingers, palm) => { const f = fingers.clone().normalize(), n = palm.clone().addScaledVector(f, -palm.dot(f)).normalize(); return Q().setFromRotationMatrix(new THREE.Matrix4().makeBasis(f, n, f.clone().cross(n))); };

export class Hands {
  constructor(avatar) { this.avatar = avatar; this.now = {}; this.sizes = {}; }
  /** What a hand is like at rest, as this body is built. */
  size(side) {
    const c = this.avatar.character; if (this.sizes[side]?.of === c.joints) return this.sizes[side];
    const at = n => V(...c.joints[c.bones.indexOf(c.bone(n + side))]), h = at('hand'), i = at('index'), g = at('grip'), big = i.distanceTo(at('indexTip')) / 0.032, f = V(i.x - h.x, i.y - h.y, 0).normalize(), n = V(f.y, -f.x, 0).multiplyScalar(side === 'L' ? 1 : -1), t = V(0, 0, 1);
    return this.sizes[side] = { of: c.joints, big, f, n, t, bend: f.clone().cross(n), rest: facing(f, n).invert(), index: i.sub(h), indexTip: at('indexTip').sub(at('index')), grip: g.sub(h), gripTip: at('gripTip').sub(at('grip')), thumb: at('thumb').sub(h), thumbTip: at('thumbTip').sub(at('thumb')), fore: h.clone().sub(at('forearm')).normalize() };
  }
  /** Where a fingertip is from the wrist, in the hand at rest. a and b: how far its two joints are bent, in radians. */
  tip(z, name, [a, b]) { const near = Q().setFromAxisAngle(z.bend, a), far = Q().setFromAxisAngle(z.bend, b), end = z.f.clone().multiplyScalar(TIP[name] * z.big).addScaledVector(z.n, PAD * z.big).applyQuaternion(far).add(z[name + 'Tip']).applyQuaternion(near); return end.add(z[name]); }
  /** Any spot of a hand: along the fingers, towards the thumb, out of the palm. */
  spot(z, [a, t, n]) { return z.f.clone().multiplyScalar(a).addScaledVector(z.t, t).addScaledVector(z.n, n).multiplyScalar(z.big); }
  /** at: a point in the person's own space. part: 'index', 'grip' or a spot of the hand. index, grip: two bends each. thumb: which way it points (along, towards the thumb, out of the palm) and how far its tip bends. most: how much longer an arm may get to reach. */
  put(side, { at, fingers, palm, part = 'grip', index = [0.4, 0.4], grip = [0.4, 0.4], thumb = [0.75, 0.6, 0.1, 0.2], elbow = null, most = 1.1 }, dt, quick = 16) {
    const c = this.avatar.character, { group } = this.avatar, z = this.size(side), k = c.scale, m = this.now[side] ??= { q: facing(fingers, palm), index: [...index], grip: [...grip], thumb: [...thumb], fresh: true }, e = m.fresh ? 1 : 1 - exp(-dt * quick); m.fresh = false;
    m.q.slerp(facing(fingers, palm), e); for (const n of ['index', 'grip', 'thumb']) { const w = { index, grip, thumb }[n]; for (let i = 0; i < w.length; ++i) m[n][i] += (w[i] - m[n][i]) * e; }
    m.turn = m.q.clone().multiply(z.rest); const from = Array.isArray(part) ? this.spot(z, part) : this.tip(z, part, m[part]);
    m.wrist = at.clone().sub(from.multiplyScalar(k).applyQuaternion(m.turn)); const arm = c.bone('arm' + side), long = (c.bone('forearm' + side).position.length() + c.bone('hand' + side).position.length()) * k, stretch = max(1, min(most, group.worldToLocal(arm.getWorldPosition(V())).distanceTo(m.wrist) / long + 0.004));
    c.reach(side, group.localToWorld(m.wrist.clone()), 1, stretch); const r = c.reaching[side]; r.out = elbow && elbow.clone().applyQuaternion(group.getWorldQuaternion(Q()));
    return m;
  }
  /** Where a spot of the hand is, in the person's own space, once the wrist is where it's wanted. */
  where(side, spot) { const m = this.now[side], z = this.size(side); return this.spot(z, spot).multiplyScalar(this.avatar.character.scale).applyQuaternion(m.turn).add(m.real ?? m.wrist); }
  /** Where a fingertip is, in the person's own space. */
  point(side, name) { const m = this.now[side]; return this.tip(this.size(side), name, m[name]).multiplyScalar(this.avatar.character.scale).applyQuaternion(m.turn).add(m.real ?? m.wrist); }
  /** After the arms: turns each hand and bends its fingers. The forearm takes half of a twist, as real ones do. */
  after() {
    const c = this.avatar.character, { group } = this.avatar, whole = group.getWorldQuaternion(Q()); if (!c.levels[c.shown ?? 1]) return;
    for (const side of ['L', 'R']) {
      const m = this.now[side], z = this.size(side); if (!m?.turn || !c.reaching?.[side]) continue; const hand = c.bone('hand' + side), fore = c.bone('forearm' + side);
      // Far away, a body isn't moved for every picture; then the forearm still has the twist from before.
      if (m.set && fore.quaternion.equals(m.set)) fore.quaternion.copy(m.was); m.was = fore.quaternion.clone(); fore.updateWorldMatrix(true, false);
      const local = fore.getWorldQuaternion(Q()).invert().multiply(whole).multiply(m.turn), d = local.x * z.fore.x + local.y * z.fore.y + local.z * z.fore.z, twist = Q().set(z.fore.x * d, z.fore.y * d, z.fore.z * d, local.w).normalize(); if (twist.w < 0) twist.set(-twist.x, -twist.y, -twist.z, -twist.w);
      const half = Q().slerp(twist, 0.55); fore.quaternion.multiply(half); m.set = fore.quaternion.clone(); hand.quaternion.copy(half.invert().multiply(local));
      for (const n of ['index', 'grip']) { c.bone(n + side).quaternion.setFromAxisAngle(z.bend, m[n][0]); c.bone(n + 'Tip' + side).quaternion.setFromAxisAngle(z.bend, m[n][1]); }
      c.bone('thumb' + side).quaternion.setFromUnitVectors(z.thumbTip.clone().normalize(), this.spot(z, m.thumb.slice(0, 3)).normalize()); c.bone('thumbTip' + side).quaternion.setFromAxisAngle(z.bend, m.thumb[3]);
      fore.updateMatrixWorld(true); m.real = group.worldToLocal(hand.getWorldPosition(V()));
    }
  }
  /** How much further than a comfortable arm the wrists have to go, in metres. */
  far() { const c = this.avatar.character, { group } = this.avatar; let most = -1; for (const side of ['L', 'R']) { const m = this.now[side]; if (!m?.wrist) continue; const a = c.bone('arm' + side), long = (c.bone('forearm' + side).position.length() + c.bone('hand' + side).position.length()) * c.scale; most = max(most, group.worldToLocal(a.getWorldPosition(V())).distanceTo(m.wrist) - long * 0.93); } return most; }
}

/** The outside of somebody's body and clothes, without head, hair and arms: how far forward or back it is at a height, and how high a shoulder is. */
export class Torso {
  constructor(character) {
    const c = character, g = c.levels[c.shown ?? 1].geometry, p = g.attributes.position, who = g.attributes.skinIndex, how = g.attributes.skinWeight, mine = new Set(['hips', 'spine', 'chest', 'collarL', 'collarR'].map(n => c.bones.indexOf(c.bone(n)))); this.of = g; this.k = c.scale; this.shoulder = c.joints[c.bones.indexOf(c.bone('armL'))][1]; this.spots = [];
    for (let i = 0; i < p.count; ++i) { let best = 0; for (let j = 1; j < 4; ++j) if (how.getComponent(i, j) > how.getComponent(i, best)) best = j; if (mine.has(who.getComponent(i, best))) this.spots.push([p.getX(i), p.getY(i), p.getZ(i)]); }
  }
  /** way 1 is the front, -1 the back. Tufts of fur and the edge of a hood don't count. */
  out(x, y, way, wide = 0.035) { const all = []; for (const s of this.spots) if (Math.abs(s[0] * this.k - x) < wide && Math.abs(s[1] * this.k - y) < wide && s[2] * way > 0.02) all.push(s[2] * way); if (!all.length) return 0.1 * this.k * way; const far = max(...all), near = all.filter(z => z > far * 0.75).sort((a, b) => a - b); return near[Math.floor(near.length * 0.8)] * this.k * way; }
  top(x) { const most = this.shoulder + 0.075; let y = 0; for (const s of this.spots) if (Math.abs(s[0] * this.k - x) < 0.025 && Math.abs(s[2]) < 0.06 && s[1] > y) y = s[1]; return min(most, y || most) * this.k; }
}
