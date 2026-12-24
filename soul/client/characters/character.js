// A character on screen: one skeleton, three levels of detail, and whatever it's doing. This is what rooms and games use.
import * as THREE from 'three';
import { build, load, loaded } from './build.js';
import { meet, met, missing, buildPerson, clothesOf } from './people.js';
import { WORK, PRESS } from './clay.js';
import { BONES, BONE, PARENT, onHand, artOf, ARTS } from './rig.js';
import { Pose, MOVES, MASKS, HANG, settle, faceOf } from './moves.js';
export { load } from './build.js'; export { addMove, MOVES } from './moves.js'; export { lookFor } from './look.js';

const soften = (material, wrap, fuzz, clay) => { material.onBeforeCompile = s => {
  // Light reaches a little past the edge of skin, reddest last; and cloth has a weave when seen close.
  s.fragmentShader = s.fragmentShader.replace('#include <lights_physical_pars_fragment>', THREE.ShaderChunk.lights_physical_pars_fragment.replace('float dotNL = saturate( dot( geometryNormal, directLight.direction ) );\n\n\tvec3 irradiance = dotNL * directLight.color;', `float dotNL = saturate( dot( geometryNormal, directLight.direction ) );\n\tvec3 soft = ${wrap};\n\tvec3 irradiance = saturate( ( dot( geometryNormal, directLight.direction ) + soft ) / ( 1.0 + soft ) ) * directLight.color;`));
  if (!fuzz && !clay) return;
  s.vertexShader = s.vertexShader.replace('#include <common>', `#include <common>\nattribute vec3 rest;\nvarying vec3 vRest;${clay ? '\nattribute vec3 stuff;\nvarying vec3 vStuff;' : ''}`).replace('#include <begin_vertex>', `#include <begin_vertex>\nvRest = rest;${clay ? 'vStuff = stuff;' : ''}`);
  if (clay) s.fragmentShader = s.fragmentShader.replace('#include <normal_fragment_maps>', `#include <normal_fragment_maps>\n${PRESS}`).replace('#include <metalnessmap_fragment>', '#include <metalnessmap_fragment>\nif ( vStuff.x > 17.5 && vStuff.x < 18.5 ) { metalnessFactor = 0.62; roughnessFactor = 0.3; }');
  s.fragmentShader = s.fragmentShader.replace('#include <common>', `#include <common>\nvarying vec3 vRest;\n${clay ? `varying vec3 vStuff;\n${WORK}` : ''}`).replace('#include <color_fragment>', `#include <color_fragment>\n${clay ? `float high = 0.0, dents = ${clay === 'shiny' ? 'vStuff.x > 17.5 ? 0.35 : 0.0' : '1.0'}; work( vStuff, vRest, diffuseColor.rgb, high );` : fuzz}`);
}; material.customProgramCacheKey = () => wrap + fuzz + (clay ? `clay ${clay}` : ''); return material; };
let materials = null;
const WEAVE = 'vec3 q = vRest * 2400.0; float close = 1.0 - smoothstep( 0.5, 1.8, max( fwidth( q.x + q.z ), fwidth( q.y ) ) ); diffuseColor.rgb *= 1.0 + 0.16 * close * ( sin( q.x + q.z ) * sin( q.y ) );', STRANDS = 'float s = vRest.x * 900.0 + vRest.z * 700.0 + sin( vRest.y * 60.0 ) * 6.0; diffuseColor.rgb *= 1.0 + 0.05 * ( 1.0 - smoothstep( 0.6, 2.0, fwidth( s ) ) ) * sin( s ) * sin( s * 0.37 );';
let clays = null;
const mould = () => clays ??= [
  soften(new THREE.MeshPhysicalMaterial({ vertexColors: true, roughness: 0.6, sheen: 0.1, sheenRoughness: 0.5, sheenColor: '#ffb59c', specularIntensity: 0.6 }), 'vec3( 0.3, 0.14, 0.09 )', '', true),
  soften(new THREE.MeshPhysicalMaterial({ vertexColors: true, roughness: 0.78, specularIntensity: 0.45, side: THREE.DoubleSide }), 'vec3( 0.1 )', '', true),
  soften(new THREE.MeshStandardMaterial({ vertexColors: true, roughness: 0.7 }), 'vec3( 0.12 )', '', true),
  soften(new THREE.MeshPhysicalMaterial({ vertexColors: true, roughness: 0.22, clearcoat: 0.6, clearcoatRoughness: 0.08 }), 'vec3( 0.0 )', '', 'shiny')];
const dress = () => materials ??= [
  soften(new THREE.MeshPhysicalMaterial({ vertexColors: true, roughness: 0.52, sheen: 0.18, sheenRoughness: 0.5, sheenColor: '#ffb59c', specularIntensity: 0.55 }), 'vec3( 0.34, 0.13, 0.08 )', ''),
  soften(new THREE.MeshPhysicalMaterial({ vertexColors: true, roughness: 0.86, sheen: 0.4, sheenRoughness: 0.6, sheenColor: '#aab2bd', specularIntensity: 0.4, side: THREE.DoubleSide }), 'vec3( 0.06 )', WEAVE),
  soften(new THREE.MeshStandardMaterial({ vertexColors: true, roughness: 0.58 }), 'vec3( 0.12 )', STRANDS),
  new THREE.MeshPhysicalMaterial({ vertexColors: true, roughness: 0.22, clearcoat: 0.6, clearcoatRoughness: 0.08 })];
/** Whether this look can be shown right now, and getting what it needs. Someone ready-made whose files aren't here is made from the rest of the look. */
export const ready = look => look.who && !missing(look.who) ? !!met(look.who) : loaded();
const fetchFor = async look => { if (!(look.who && await meet(look.who))) await load(); };
const [A, B, C] = [0, 1, 2].map(() => new THREE.Vector3());
/** Nearest first: how far away (metres) each level is good for. A weak computer starts further down. */
export const DETAIL = { high: [5, 14], medium: [2.6, 9], low: [0, 4.5] };

export class Character {
  static detail = 'medium';
  /** look: from look.js. Add `group` to a scene and call update(dt) before drawing.
   *  smooth: clay that moves on every frame, for games. It belongs to this one on screen, not to the look, so nothing saved changes. */
  constructor(look, { smooth = false } = {}) {
    this.smooth = smooth;
    this.group = new THREE.Group(); this.body = new THREE.Group(); this.group.add(this.body); this.time = Math.random() * 20; this.levels = [null, null, null]; this.height = 1.75; this.playing = new Map(); this.extra = [];
    this.state = { time: this.time, phase: 0, speed: 1, seed: Math.random() * 6 }; this.expression = { blink: 0, talk: 0, smile: 0.45, brows: 0 }; this.blinkAt = 1 + Math.random() * 3; this.pose = new Pose(); this.turns = BONES.map(() => [0, 0, 0, 1]); this.shifts = { jaw: [0, 0, 0], lip: [0, 0, 0], brow: [0, 0, 0] };
    this.bones = BONES.map(([name]) => { const b = new THREE.Bone(); b.name = name; return b; }); this.bones.forEach((b, i) => { if (PARENT[i] >= 0) this.bones[PARENT[i]].add(b); }); this.body.add(this.bones[0]);
    this.skeleton = new THREE.Skeleton(this.bones); this.joints = BONES.map(([, , at]) => at);
    // Something simple to click on.
    this.target = new THREE.Mesh(new THREE.CylinderGeometry(0.24, 0.2, 1, 8), new THREE.MeshBasicMaterial({ visible: false })); this.body.add(this.target);
    this.play('idle'); this.dress(look);
  }
  bone(name) { return this.bones[BONE[name]]; }
  /** Changes how they look. Returns straight away; the first time, the parts may still be loading. */
  dress(look) { this.look = look; if (ready(look)) this.fit(); else { this.target.scale.y = 1.75; this.target.position.y = 0.875; fetchFor(look).then(() => { if (!this.gone && this.look === look) this.fit(); }); } }
  fit() {
    const old = this.levels; this.levels = [null, null, null]; const first = this.shown ?? 1; this.level(first); for (const side of Object.keys(this.palms ?? {})) this.setPalm(side);
    for (const m of old) if (m) { m.removeFromParent(); m.geometry.dispose(); }
  }
  level(i) {
    if (!this.levels[i]) {
      const person = this.look.who && met(this.look.who), b = person ? buildPerson(this.look, i) : build(this.look, i), g = new THREE.BufferGeometry(), set = (n, a, s, norm) => g.setAttribute(n, new THREE.BufferAttribute(a, s, norm)); set('position', b.position, 3); set('normal', b.normal, 3); set('color', b.color, 3); if (person) set('uv', b.uv, 2); else { set('rest', b.rest, 3); set('stuff', b.stuff, 3); } set('skinIndex', b.skinIndex, 4); set('skinWeight', b.skinWeight, 4); g.setIndex(new THREE.BufferAttribute(b.index, 1)); for (const q of b.groups) g.addGroup(q.start, q.count, q.material);
      this.joints = b.joints; this.hang = b.hang; this.drop = b.drop; this.expression.lid = b.lid ?? 0; this.scale = b.scale; this.height = b.top; this.triangles = b.triangles; this.body.scale.setScalar(b.scale);
      this.bones.forEach((q, k) => { const p = PARENT[k], a = b.joints[k], o = p < 0 ? [0, 0, 0] : b.joints[p]; q.position.set(a[0] - o[0], a[1] - o[1], a[2] - o[2]); q.userData.at = q.position.clone(); this.skeleton.boneInverses[k].makeTranslation(-a[0], -a[1], -a[2]); });
      const tall = this.height / this.scale; this.target.scale.set(1, tall, 1); this.target.position.y = tall / 2;
      const m = new THREE.SkinnedMesh(g, person ? [clothesOf(this.look.who, i)] : artOf(this.look) === 'clay' && i < 2 && Character.detail !== 'low' ? mould() : dress()); m.castShadow = m.receiveShadow = true; m.raycast = () => {}; m.bind(this.skeleton, new THREE.Matrix4()); m.boundingSphere = new THREE.Sphere(new THREE.Vector3(0, 0.9, 0), 1.5); m.visible = false; this.body.add(m); this.levels[i] = m;
    }
    return this.levels[i];
  }
  show(i) { if (this.shown === i && this.levels[i]?.visible) return; const next = this.level(i); for (const m of this.levels) if (m) m.visible = m === next; this.shown = i; }

  /** Starts a move and fades it in. `only`: upper, legs, head, armL or armR. `once`: seconds until it fades out by itself. */
  play(name, { fade = 0.18, only = null, once = 0, much = 1, speed = 1 } = {}) { const was = this.playing.get(name); this.playing.set(name, { run: MOVES[name], t: was?.t ?? 0, now: was?.now ?? (this.playing.size ? 0 : 1), to: much, fade, only: only ? MASKS[only] : null, whole: !only, left: once || Infinity, speed }); return this; }
  stop(name, fade = 0.18) { const m = this.playing.get(name); if (m) { m.to = 0; m.fade = fade; } return this; }
  /** Only this whole-body move from now on; moves with `only` keep going on top. */
  change(name, options) { for (const [n, m] of this.playing) if (n !== name && m.whole) { m.to = 0; m.fade = options?.fade ?? 0.18; } const m = this.playing.get(name); if (!m || !m.to || options) this.play(name, options); return this; }
  isPlaying(name) { return (this.playing.get(name)?.to ?? 0) > 0; }
  /** Brings a hand to a point in the world (Vector3), over whatever is playing. much 0 lets go. */
  reach(side, point, much = 1) { this.reaching ??= {}; if (much) this.reaching[side] = { point, much }; else delete this.reaching[side]; }
  /** Something to hold: hangs an object in the palm of a hand. */
  hold(side, object) { this.palm(side).add(object); return object; }
  palm(side) { this.palms ??= {}; return this.palms[side] ??= (() => { const o = new THREE.Group(); this.bone('hand' + side).add(o); return o; })(), this.setPalm(side); }
  setPalm(side) { const o = this.palms[side], w = onHand(0, 0, 0), p = onHand(0.066, 0, 0.022), l = side === 'L' ? 1 : -1, more = this.drop ? (HANG + this.drop[l > 0 ? 0 : 1]) * l : 0; o.position.set((p[0] - w[0]) * l, p[1] - w[1], p[2] - w[2]); o.rotation.z = more; o.position.applyAxisAngle(new THREE.Vector3(0, 0, 1), more); return o; }

  update(dt, distance = 0) {
    const s = this.state; s.time = this.time += dt; if (!this.levels[this.shown ?? 1]) return;
    const [near, mid] = DETAIL[Character.detail] ?? DETAIL.medium; this.show(distance < near ? 0 : distance < mid ? 1 : 2);
    // Far away people move in bigger steps, and clay is moved by hand: twelve pictures a second.
    this.owed = (this.owed ?? 0) + dt; if (this.owed < (artOf(this.look) === 'clay' && !this.look.who && !this.smooth ? 0.082 : distance > 12 ? 0.06 : 0)) return; dt = this.owed; this.owed = 0;
    const p = this.pose; p.clear(); let whole = 0, over = 0;
    for (const [name, m] of this.playing) { m.t += dt * m.speed; m.left -= dt; if (m.left <= 0) m.to = 0; m.now += (m.to - m.now) * (1 - Math.exp(-dt * 3 / Math.max(0.01, m.fade))); if (!m.to && m.now < 0.004) { this.playing.delete(name); continue; } if (m.whole) whole += m.now; else over = Math.max(over, m.now); }
    for (const m of this.playing.values()) { p.much = m.whole ? m.now / (whole || 1) : m.now; if (m.whole && over) { this.mask(p, m, s); continue; } p.only = m.only; m.run(p, m.t, s); }
    p.much = 1; p.only = null;
    const f = this.expression; this.blinkAt -= dt; f.blink = this.blinkAt < 0 ? Math.sin(Math.min(1, -this.blinkAt / 0.16) * Math.PI) : 0; if (this.blinkAt < -0.16) this.blinkAt = 1.6 + Math.random() * 4; faceOf(f, p, this.shifts);
    settle(p, this.hang, this.turns, this.drop);
    for (let i = 0; i < this.bones.length; ++i) { const q = this.turns[i]; this.bones[i].quaternion.set(q[0], q[1], q[2], q[3]); }
    const hips = this.bones[0], leg = this.joints[BONE.thighL][1] / 0.9; hips.position.set(hips.userData.at.x + p.at[0], hips.userData.at.y + p.at[1] * leg, hips.userData.at.z + p.at[2]);
    for (const [n, k] of [['jaw', 'jaw'], ['lipL', 'lip'], ['lipR', 'lip'], ['browL', 'brow'], ['browR', 'brow']]) { const b = this.bone(n), v = this.shifts[k]; b.position.set(b.userData.at.x + v[0] * (n.endsWith('R') ? -1 : 1), b.userData.at.y + v[1], b.userData.at.z + v[2]); }
    const big = this.look.who ? 0 : ARTS[artOf(this.look)]?.head ?? 0; if (this.grown) { for (const side of ['L', 'R']) { this.bone('arm' + side).scale.setScalar(1); this.bone('hand' + side).scale.setScalar(1); } } this.grown = big > 0.3; if (this.grown) for (const side of ['L', 'R']) if (!this.reaching?.[side]) this.clear(side, 1 + big);
    if (this.reaching) for (const side of Object.keys(this.reaching)) this.bend(side, this.reaching[side]);
  }
  /** A move for part of the body replaces what the rest would have done there. */
  mask(p, m, s) { const before = p.turns.slice(); m.run(p, m.t, s); for (const o of this.playing.values()) if (o.only) for (const b of o.only) for (let k = b * 3; k < b * 3 + 3; ++k) p.turns[k] = before[k] + (p.turns[k] - before[k]) * (1 - Math.min(1, o.now)); }
  /** Moves are made for a head of ordinary size. With a bigger one, arms grow a little as they go up past it, so a ball held high is still above the forehead, and then go around it. */
  clear(side, size) {
    const head = this.bone('head'), fore = this.bone('forearm' + side), hand = this.bone('hand' + side), arm = this.bone('arm' + side); this.body.updateMatrixWorld(true);
    const into = v => { head.worldToLocal(v); v.y -= 0.075 * size; return v; }, e = into(fore.getWorldPosition(A)), w = into(hand.getWorldPosition(B)); if (w.y < -0.2 * size) return;
    const up = Math.min(1, (w.y + 0.2 * size) / (0.25 * size)), long = 1 + (size - 1) * 0.5 * up * up * (3 - 2 * up); arm.scale.setScalar(long); hand.scale.setScalar(1 / long); arm.updateMatrixWorld(true); into(fore.getWorldPosition(A)); into(hand.getWorldPosition(B)); const far = w.distanceTo(e);
    // The point of the forearm or palm that's deepest inside an egg around the head. The egg is larger for a palm, in front and on top.
    let deep = 0, k = 1; for (const t of [0.5, 0.75, 1 + 0.08 / far]) { const [rx, ry, rz] = this.egg(size, t > 1, C.copy(w).sub(e).multiplyScalar(t).add(e)), d = 1 - Math.hypot(C.x / rx, C.y / ry, C.z / rz); if (d > deep) { deep = d; k = t; } } if (!deep) return;
    C.copy(w).sub(e).multiplyScalar(k).add(e); const l = Math.max(0.2, 1 - deep); w.addScaledVector(C, (1 / l - 1) / Math.max(0.7, k)); w.y += 0.075 * size;
    this.bend(side, { point: head.localToWorld(w), much: 1, elbow: fore.getWorldPosition(new THREE.Vector3()) });
  }
  egg(size, palm, at) { const up = palm ? Math.min(1, Math.max(0, at.y / 0.12 + 0.5)) : 0, front = up * Math.min(1, Math.max(0, at.z / 0.1 + 0.5)); return [0.085 * size + 0.045 + 0.02 * up, 0.115 * size + 0.05 + 0.08 * up, 0.1 * size + 0.05 + 0.08 * front]; }
  bend(side, { point, much, elbow: from }) {
    const arm = this.bone('arm' + side), fore = this.bone('forearm' + side), hand = this.bone('hand' + side), g = side === 'L' ? 1 : -1; this.group.updateMatrixWorld(true);
    const a = arm.getWorldPosition(new THREE.Vector3()), size = this.group.getWorldScale(new THREE.Vector3()).x * this.scale, long = arm.scale.x, u = fore.position.length() * size * long, l = hand.position.length() * size * long, to = point.clone().sub(a), d = Math.min(u + l - 0.002, Math.max(0.08, to.length())); to.normalize();
    const back = from ? from.sub(a) : new THREE.Vector3(g * 0.35, -0.8, -0.5).applyQuaternion(this.body.getWorldQuaternion(new THREE.Quaternion())), across = back.addScaledVector(to, -back.dot(to)).normalize(), k = (u * u + d * d - l * l) / (2 * u * d), elbow = to.clone().multiplyScalar(k * u).addScaledVector(across, Math.sqrt(Math.max(0, 1 - k * k)) * u);
    const aim = (bone, child, way) => { const parent = bone.parent.getWorldQuaternion(new THREE.Quaternion()).invert(), want = new THREE.Quaternion().setFromUnitVectors(child.position.clone().normalize(), way.clone().normalize().applyQuaternion(parent)); bone.quaternion.slerp(want, much); bone.updateMatrixWorld(true); };
    aim(arm, fore, elbow); aim(fore, hand, to.multiplyScalar(d).sub(elbow));
  }
  dispose() { this.gone = true; this.group.removeFromParent(); for (const m of this.levels) m?.geometry.dispose(); this.target.geometry.dispose(); this.target.material.dispose(); this.skeleton.dispose(); }
}

