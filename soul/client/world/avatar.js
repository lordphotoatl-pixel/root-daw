// People: made of rounded parts, dressed in their own colours, walking, sitting and moving their mouths when they talk.
import * as THREE from 'three';
import { RoundedBoxGeometry } from 'three/examples/jsm/geometries/RoundedBoxGeometry.js';
import { plain, surface } from './textures.js';
import { wrap } from './models.js';

export const LOOKS = {
  skin: ['#f3d3bd', '#e0ac86', '#c68a5f', '#9c6540', '#6f452b', '#472b1c'], hair: ['#17120f', '#3b2417', '#7a4c27', '#c79a56', '#a63d2b', '#d9d9de', '#5a49c9', '#2f9c8f'],
  top: ['#23252e', '#e8e5de', '#6a5ae0', '#d9654a', '#2f8f7e', '#d6a23e', '#3b5b9a', '#8c3b5e'], legs: ['#1e2027', '#38465e', '#6e6253', '#9a9da6', '#40302a'], shoes: ['#f1f1f3', '#17181c', '#c9402f', '#6a5ae0'],
  style: ['Short', 'Afro', 'Long', 'Bun', 'Locs', 'Shaved', 'Cap', 'Beanie'], wear: ['Hoodie', 'T-shirt', 'Jacket'], build: ['Slim', 'Medium', 'Broad'] };
/** A look for someone who hasn't chosen one yet, always the same for the same person. */
export function lookFor(avatar = {}, seed = '') {
  let n = 7;
  for (const c of seed) n = (n * 31 + c.codePointAt(0)) >>> 0;
  const some = (list, k) => list[(n >>> k) % list.length];
  const base = { skin: some(LOOKS.skin, 2), hair: LOOKS.hair[(n >>> 5) % 4], top: some(LOOKS.top, 8), legs: some(LOOKS.legs, 11), shoes: some(LOOKS.shoes, 14), style: (n >>> 17) % 8, wear: (n >>> 20) % 3, build: (n >>> 23) % 3 };
  return { ...base, ...avatar };
}

const capsule = (radius, length, sides = 16) => new THREE.CapsuleGeometry(radius, length, 6, sides);
const lathe = (points, sides = 28) => new THREE.LatheGeometry(points.map(p => new THREE.Vector2(...p)), sides);

export class Avatar {
  constructor(look, name) {
    this.group = new THREE.Group();
    this.phase = 0; this.speed = 0; this.pose = 0; this.voice = 0; this.blink = 2; this.time = Math.random() * 10; this.sit = 0;
    this.dress(look);
    this.tag = tag(name);
    this.tag.position.y = 2.02;
    this.group.add(this.tag);
  }
  dress(look) {
    if (this.body) { this.group.remove(this.body); this.body.traverse(o => o.geometry?.dispose()); }
    this.look = look;
    const body = this.body = new THREE.Group(), wide = [0.92, 1, 1.12][look.build] ?? 1;
    const skin = plain(look.skin, 0.55), cloth = surface('knit', look.top), legs = surface('knit', look.legs), hair = plain(look.hair, 0.8), shoe = plain(look.shoes, 0.5), black = plain('#0e0f13', 0.4), white = plain('#f5f5f5', 0.3);
    const add = (parent, geometry, material, x = 0, y = 0, z = 0, rx = 0, ry = 0, rz = 0) => { const m = new THREE.Mesh(wrap(geometry, material.userData.metres), material); m.position.set(x, y, z); m.rotation.set(rx, ry, rz); m.castShadow = true; m.receiveShadow = true; parent.add(m); return m; };
    const joint = (parent, x, y, z) => { const j = new THREE.Group(); j.position.set(x, y, z); parent.add(j); return j; };

    this.hips = joint(body, 0, 0.9, 0);
    this.torso = joint(this.hips, 0, 0.02, 0);
    const trunk = lathe([[0, -0.12], [0.13, -0.12], [0.156, -0.05], [0.142, 0.1], [0.165, 0.28], [0.17, 0.38], [0.13, 0.465], [0.062, 0.5], [0.055, 0.53], [0, 0.53]]);
    add(this.torso, trunk.scale(wide * 1.16, 1, 0.76), cloth);
    add(this.torso, new THREE.CylinderGeometry(0.05, 0.056, 0.1, 18), skin, 0, 0.55, 0.004);
    if (look.wear === 0) { add(this.torso, new THREE.TorusGeometry(0.082, 0.034, 10, 24).scale(1, 0.95, 1), cloth, 0, 0.505, -0.018, Math.PI / 2 - 0.25); add(this.torso, new RoundedBoxGeometry(0.21 * wide, 0.11, 0.04, 3, 0.018), cloth, 0, 0.06, 0.107); for (const x of [-0.03, 0.03]) add(this.torso, capsule(0.0035, 0.1, 6), white, x, 0.4, 0.131, 0.09); }
    if (look.wear === 2) { add(this.torso, new RoundedBoxGeometry(0.07, 0.47, 0.03, 2, 0.01), plain('#e9e7e2', 0.8), 0, 0.2, 0.118); for (const s of [-1, 1]) add(this.torso, new RoundedBoxGeometry(0.05, 0.2, 0.02, 2, 0.008), cloth, s * 0.055, 0.4, 0.125, 0.06, 0, s * 0.28); }
    add(this.hips, lathe([[0, -0.1], [0.1, -0.1], [0.132, -0.05], [0.12, 0.03], [0, 0.03]]).scale(wide * 1.14, 1, 0.8), legs);

    this.head = joint(this.torso, 0, 0.6, 0.008);
    const skull = new THREE.SphereGeometry(0.112, 32, 24), p = skull.attributes.position;
    for (let i = 0; i < p.count; ++i) { const y = p.getY(i) / 0.112, jaw = y < 0 ? 1 + y * 0.2 : 1; p.setXYZ(i, p.getX(i) * 0.9 * jaw, p.getY(i) * 1.18, p.getZ(i) * (y < 0 ? 1 + y * 0.08 : 1)); }
    skull.computeVertexNormals();
    add(this.head, skull, skin, 0, 0.11, 0);
    add(this.head, capsule(0.0125, 0.026, 10), skin, 0, 0.096, 0.111, -0.22);
    this.eyes = [-1, 1].map(s => {
      const eye = joint(this.head, s * 0.037, 0.125, 0.094);
      add(eye, new THREE.SphereGeometry(0.0155, 16, 12).scale(1.12, 0.85, 0.6), white); add(eye, new THREE.SphereGeometry(0.0078, 12, 10), black, 0, 0, 0.0068);
      add(this.head, capsule(0.0042, 0.026, 6), look.style === 5 ? plain('#2a1d16', 0.9) : hair, s * 0.037, 0.152, 0.099, 0, 0, Math.PI / 2 + s * 0.12);
      add(this.head, new THREE.SphereGeometry(0.022, 12, 10).scale(0.5, 1, 0.8), skin, s * 0.1, 0.108, -0.004);
      return eye;
    });
    this.mouth = add(this.head, capsule(0.0055, 0.026, 8), plain(new THREE.Color(look.skin).lerp(new THREE.Color('#6b1f22'), 0.55).getStyle(), 0.5), 0, 0.052, 0.0985, 0, 0, Math.PI / 2);

    const cap = (scale, cut = 0.5, drop = 0) => add(this.head, new THREE.SphereGeometry(0.119 * scale, 28, 18, 0, Math.PI * 2, 0, Math.PI * cut).scale(0.94, 1.17, 1.05), hair, 0, 0.114 + drop, -0.011, -0.3);
    if ([0, 2, 3, 4].includes(look.style)) cap(1.025, look.style === 0 ? 0.6 : 0.64);
    if (look.style === 1) add(this.head, new THREE.IcosahedronGeometry(0.168, 4), hair, 0, 0.176, -0.044);
    if (look.style === 2) add(this.head, new THREE.SphereGeometry(0.12, 24, 18).scale(0.98, 1.55, 0.6), hair, 0, 0.03, -0.062);
    if (look.style === 3) add(this.head, new THREE.SphereGeometry(0.052, 18, 14), hair, 0, 0.262, -0.052);
    if (look.style === 4) for (let i = 0; i < 17; ++i) { const a = -0.25 + (i / 16) * (Math.PI + 0.5); add(this.head, capsule(0.0125, 0.15 + (i % 3) * 0.02, 8), hair, Math.cos(a) * 0.105, 0.06, -Math.sin(a) * 0.1 - 0.008, Math.sin(a) * -0.12, 0, Math.cos(a) * 0.12); }
    if (look.style === 6) { const c = surface('cloth', look.hair); add(this.head, new THREE.SphereGeometry(0.122, 28, 16, 0, Math.PI * 2, 0, Math.PI * 0.46).scale(0.96, 1.1, 1.05), c, 0, 0.128, -0.004, -0.06); add(this.head, new THREE.CylinderGeometry(0.088, 0.092, 0.009, 24, 1, false, -Math.PI / 2, Math.PI).scale(1, 1, 1.05), c, 0, 0.152, 0.085, 0.14); }
    if (look.style === 7) { const c = surface('cloth', look.hair); add(this.head, new THREE.SphereGeometry(0.123, 28, 16, 0, Math.PI * 2, 0, Math.PI * 0.5).scale(0.97, 1.22, 1.06), c, 0, 0.13, -0.006, -0.12); add(this.head, new THREE.TorusGeometry(0.111, 0.0145, 10, 32).scale(0.97, 1.06, 1), c, 0, 0.136, -0.004, Math.PI / 2 - 0.12); }
    // Headphones, on the ears or round the neck.
    const cans = this.cans = joint(this.head, 0, 0.115, 0);
    add(cans, new THREE.TorusGeometry(0.128, 0.0085, 10, 32, Math.PI).scale(0.93, 1.13, 1), black);
    for (const s of [-1, 1]) { add(cans, new THREE.CylinderGeometry(0.037, 0.037, 0.028, 24), black, s * 0.113, -0.006, 0, 0, 0, Math.PI / 2); add(cans, new THREE.TorusGeometry(0.029, 0.0095, 10, 24), plain('#25262c', 0.8), s * 0.1, -0.006, 0, 0, Math.PI / 2); }

    this.arms = [-1, 1].map(s => {
      const shoulder = joint(this.torso, s * 0.188 * wide, 0.41, 0), sleeve = look.wear === 1;
      add(shoulder, lathe([[0, 0.055], [0.035, 0.045], [0.056, 0], [0.052, -0.1], [0.045, -0.25], [0.04, -0.285], [0, -0.3]], 18), cloth); if (sleeve) add(shoulder, capsule(0.037, 0.1), skin, 0, -0.21, 0);
      const elbow = joint(shoulder, 0, -0.262, 0);
      add(elbow, lathe([[0, 0.045], [0.032, 0.034], [0.044, 0], [0.042, -0.1], [0.036, -0.2], [0.039, -0.222], [0, -0.225]].map(([r, y]) => [sleeve ? r * 0.82 : r, y]), 18), sleeve ? skin : cloth); if (!sleeve) add(elbow, new THREE.CylinderGeometry(0.026, 0.026, 0.05, 14), skin, 0, -0.225, 0);
      add(elbow, new THREE.SphereGeometry(0.041, 16, 12).scale(0.72, 1.18, 0.95), skin, 0, -0.262, 0.004); add(elbow, capsule(0.0125, 0.026, 8), skin, -s * 0.026, -0.245, 0.03, -0.5);
      return { shoulder, elbow, side: s };
    });
    this.legs = [-1, 1].map(s => {
      const hip = joint(this.hips, s * 0.082 * wide, -0.05, 0);
      add(hip, lathe([[0, 0.05], [0.055, 0.035], [0.078, -0.03], [0.074, -0.17], [0.06, -0.36], [0.057, -0.41], [0.04, -0.45], [0, -0.46]], 20), legs);
      const knee = joint(hip, 0, -0.395, 0);
      add(knee, lathe([[0, 0.055], [0.04, 0.045], [0.057, 0], [0.056, -0.1], [0.05, -0.26], [0.053, -0.365], [0, -0.37]], 20), legs);
      const foot = joint(knee, 0, -0.39, 0);
      add(foot, new RoundedBoxGeometry(0.092, 0.078, 0.245, 4, 0.034), shoe, 0, -0.025, 0.05); add(foot, new RoundedBoxGeometry(0.097, 0.024, 0.255, 3, 0.011), plain('#e6e6e6', 0.7), 0, -0.053, 0.05);
      return { hip, knee, foot };
    });
    this.group.add(body);
  }
  /** Poses: 0 standing, 1 walking, 2 sitting, 3 waving, 4 dancing, 5 at the desk. */
  update(dt, distance) {
    this.time += dt;
    const t = this.time, walking = this.pose === 1, sitting = this.pose === 2 || this.pose === 5, ease = 1 - Math.exp(-dt * 12);
    this.stride = (this.stride ?? 0) + ((walking ? 1 : 0) - (this.stride ?? 0)) * ease;
    this.sit += ((sitting ? 1 : 0) - this.sit) * ease;
    this.wave = (this.wave ?? 0) + ((this.pose === 3 ? 1 : 0) - (this.wave ?? 0)) * ease;
    this.dance = (this.dance ?? 0) + ((this.pose === 4 ? 1 : 0) - (this.dance ?? 0)) * ease;
    this.desk = (this.desk ?? 0) + ((this.pose === 5 ? 1 : 0) - (this.desk ?? 0)) * ease;
    if (distance > 26) return;
    this.phase += dt * 9.2 * this.stride;
    const s = Math.sin(this.phase) * this.stride, beat = t * 6.6, d = this.dance, breathe = Math.sin(t * 1.7) * 0.008;
    this.hips.position.y = 0.9 - this.sit * 0.4 + Math.abs(Math.cos(this.phase)) * 0.022 * this.stride - d * (0.03 + 0.03 * Math.sin(beat));
    this.hips.rotation.set(0, s * 0.09 + d * Math.sin(beat / 2) * 0.25, d * Math.sin(beat / 2) * 0.09);
    this.torso.rotation.set(0.03 * this.stride + breathe + this.sit * -0.06 + this.desk * 0.2, -s * 0.15 - d * Math.sin(beat / 2) * 0.2, 0);
    this.legs.forEach((leg, i) => {
      const w = i ? -s : s, bend = Math.max(0, i ? Math.cos(this.phase) : -Math.cos(this.phase)) * this.stride;
      leg.hip.rotation.x = -w * 0.55 - this.sit * 1.52 - d * (0.2 + 0.16 * Math.sin(beat)); leg.hip.rotation.z = this.sit * (i ? 0.09 : -0.09);
      leg.knee.rotation.x = bend * 0.95 + this.sit * 1.46 + d * (0.36 + 0.3 * Math.sin(beat)); leg.foot.rotation.x = -(leg.hip.rotation.x + leg.knee.rotation.x) * (1 - this.stride * 0.6);
    });
    this.arms.forEach((arm, i) => {
      const w = i ? s : -s, up = i ? this.wave : 0;
      arm.shoulder.rotation.x = -w * 0.6 - this.sit * 0.5 - this.desk * 0.42 - d * (0.8 + 0.35 * Math.sin(beat + i * 2)); arm.shoulder.rotation.z = arm.side * (0.09 + up * 2.5 + d * 0.22) + breathe * arm.side; arm.shoulder.rotation.y = -arm.side * this.sit * 0.16;
      arm.elbow.rotation.x = -(0.18 + Math.max(0, w) * 0.5 + this.sit * 0.75 + d * 1.2); arm.elbow.rotation.z = arm.side * up * (0.35 + Math.sin(t * 9) * 0.38);
    });
    this.head.rotation.set(-this.desk * 0.12 + Math.sin(t * 0.7) * 0.025 + d * Math.sin(beat) * 0.12, Math.sin(t * 0.43) * 0.12 * (1 - this.stride) + s * 0.05, Math.sin(t * 0.31) * 0.02);
    const open = Math.min(1, this.voice * 5);
    this.mouth.scale.set(1 + open * 1.9, 1 - open * 0.22, 1);
    this.blink -= dt;
    if (this.blink < -0.12) this.blink = 2 + Math.random() * 4;
    for (const eye of this.eyes) eye.scale.y = this.blink < 0 ? 0.12 : 1;
  }
  rename(name, more) { const y = this.tag.position.y; this.group.remove(this.tag); this.tag.material.map.dispose(); this.tag.material.dispose(); this.tag = tag(name, more); this.tag.position.y = y; this.group.add(this.tag); }
  dispose() { this.group.removeFromParent(); this.body.traverse(o => o.geometry?.dispose()); this.tag.material.map.dispose(); this.tag.material.dispose(); }
}

function tag(name, { talking = false, music = false } = {}) {
  const canvas = document.createElement('canvas'), g = canvas.getContext('2d'), font = '600 40px Inter, "Segoe UI", system-ui, sans-serif';
  g.font = font;
  const extra = (talking ? 44 : 0) + (music ? 44 : 0), w = Math.ceil(g.measureText(name).width) + 56 + extra;
  canvas.width = w; canvas.height = 72;
  g.font = font; g.textBaseline = 'middle';
  g.fillStyle = 'rgba(12,13,20,.62)'; g.beginPath(); g.roundRect(2, 2, w - 4, 68, 34); g.fill(); g.strokeStyle = 'rgba(255,255,255,.24)'; g.lineWidth = 2; g.stroke();
  let x = 28;
  if (talking) { g.fillStyle = '#5ce0ac'; g.beginPath(); g.roundRect(x + 6, 17, 13, 24, 7); g.fill(); g.strokeStyle = '#5ce0ac'; g.lineWidth = 3.5; g.beginPath(); g.arc(x + 12.5, 33, 12, 0.1, Math.PI - 0.1); g.moveTo(x + 12.5, 46); g.lineTo(x + 12.5, 54); g.stroke(); x += 44; }
  if (music) { g.fillStyle = '#b9adff'; [16, 30, 22, 12].forEach((h, i) => { g.beginPath(); g.roundRect(x + i * 8, 36 - h / 2, 5, h, 2); g.fill(); }); x += 44; }
  g.fillStyle = '#fff'; g.fillText(name, x, 38);
  const texture = new THREE.CanvasTexture(canvas);
  texture.colorSpace = THREE.SRGBColorSpace;
  const sprite = new THREE.Sprite(new THREE.SpriteMaterial({ map: texture, transparent: true, depthWrite: false, toneMapped: false }));
  sprite.scale.set(w / 72 * 0.15, 0.15, 1);
  return sprite;
}
