// The things in a room, built from rounded shapes. Every one stands on the floor at 0,0,0 with its front towards +z.
import * as THREE from 'three';
import { RoundedBoxGeometry } from 'three/examples/jsm/geometries/RoundedBoxGeometry.js';
import { surface, plain, glow, glass, picture, random } from './textures.js';
import { arcadeModels } from './arcade.js';
import { partyModels } from './partymodels.js';
import { pinballMachine } from './pinball.js';
import { furnish } from './look/furniture.js'; import { STREET, canvas } from './look/street.js'; import { photo } from './look/surfaces.js';
import { earnedModels, gold } from './earned.js'; import { casinoModels } from './casinotables.js';

/** Lays a surface over a shape at its real size, from whichever side each face looks. */
export function wrap(geometry, metres = 1) {
  const flat = geometry.index ? geometry.toNonIndexed() : geometry, p = flat.attributes.position, n = flat.attributes.normal, uv = new Float32Array(p.count * 2);
  for (let i = 0; i < p.count; ++i) {
    const ax = Math.abs(n.getX(i)), ay = Math.abs(n.getY(i)), az = Math.abs(n.getZ(i));
    const [u, v] = ay > ax && ay > az ? [p.getX(i), p.getZ(i)] : ax > az ? [p.getZ(i), p.getY(i)] : [p.getX(i), p.getY(i)];
    uv[i * 2] = u / metres; uv[i * 2 + 1] = v / metres;
  }
  flat.setAttribute('uv', new THREE.BufferAttribute(uv, 2));
  return flat;
}

/** Collects parts into one group. */
export class Kit {
  constructor() { this.group = new THREE.Group(); }
  add(geometry, material, x = 0, y = 0, z = 0, rx = 0, ry = 0, rz = 0, keepUv = false) {
    const mesh = new THREE.Mesh(keepUv ? geometry : wrap(geometry, material.userData.metres ?? 1), material);
    mesh.position.set(x, y, z);
    mesh.rotation.set(rx, ry, rz);
    mesh.castShadow = !material.userData.clear;
    mesh.receiveShadow = true;
    this.group.add(mesh);
    return mesh;
  }
  /** A box with softened edges, y being its underside. */
  box(w, h, d, material, x = 0, y = 0, z = 0, r = 0.012, rx = 0, ry = 0, rz = 0) {
    const least = Math.min(w, h, d);
    return this.add(least < 0.02 || r <= 0 ? new THREE.BoxGeometry(w, h, d) : new RoundedBoxGeometry(w, h, d, r > 0.03 ? 4 : 2, Math.min(r, least / 2 - 0.001)), material, x, y + h / 2, z, rx, ry, rz);
  }
  tube(radius, h, material, x = 0, y = 0, z = 0, top = radius, sides = 24) { return this.add(new THREE.CylinderGeometry(top, radius, h, sides), material, x, y + h / 2, z); }
  /** A rod between two points. */
  rod(a, b, radius, material, sides = 10) {
    const from = new THREE.Vector3(...a), to = new THREE.Vector3(...b), along = to.clone().sub(from);
    const mesh = this.add(new THREE.CylinderGeometry(radius, radius, along.length(), sides), material);
    mesh.position.copy(from).addScaledVector(along, 0.5);
    mesh.quaternion.setFromUnitVectors(new THREE.Vector3(0, 1, 0), along.normalize());
    return mesh;
  }
  /** A flat picture. */
  face(w, h, material, x, y, z, rx = 0, ry = 0, rz = 0) { const m = this.add(new THREE.PlaneGeometry(w, h), material, x, y, z, rx, ry, rz, true); m.castShadow = false; return m; }
}
const lathe = (points, sides = 32) => new THREE.LatheGeometry(points.map(p => new THREE.Vector2(...p)), sides);
const pictured = (texture, strength = 1) => { const key = texture.uuid + strength; if (!screens.has(key)) { const m = new THREE.MeshStandardMaterial({ color: '#000', emissive: '#fff', emissiveMap: texture, emissiveIntensity: strength, roughness: 0.25 }); m.userData.metres = 1; screens.set(key, m); } return screens.get(key); };
const screens = new Map();
const printed = texture => { if (!screens.has(texture.uuid)) { const m = new THREE.MeshStandardMaterial({ map: texture, roughness: 0.6 }); m.userData.metres = 1; screens.set(texture.uuid, m); } return screens.get(texture.uuid); };

const black = () => surface('panelBlack'), dark = () => plain('#121317', 0.45, 0.3), chrome = () => plain('#c9ccd2', 0.18, 1), steel = () => surface('metal'), rubber = () => plain('#0c0c0e', 0.85);

// What's on the screens: a song in layers, drawn to look worked on rather than copied from any program.
const songScreen = () => picture('song', 1024, 512, (g, w, h) => {
  const r = random(12), hues = [262, 190, 330, 38, 150, 212, 285];
  g.fillStyle = '#0d0f16'; g.fillRect(0, 0, w, h);
  g.fillStyle = '#171a25'; g.fillRect(0, 0, w, 44); g.fillRect(0, 44, 150, h);
  g.fillStyle = '#dfe3f2'; g.font = '600 22px system-ui'; g.fillText('01:24.310', 440, 30);
  for (let i = 0; i < 9; ++i) {
    const y = 54 + i * 50, hue = hues[i % 7];
    g.fillStyle = `hsl(${hue} 60% 60%)`; g.fillRect(8, y + 6, 5, 32); g.fillStyle = '#3a4055'; g.fillRect(24, y + 10, 70 + r() * 40, 8); g.fillRect(24, y + 26, 100 * r() + 10, 5);
    for (let x = 156 + r() * 60; x < w;) {
      const cw = 70 + r() * 250;
      g.fillStyle = `hsl(${hue} 45% 26%)`; g.beginPath(); g.roundRect(x, y, cw - 4, 44, 5); g.fill();
      g.fillStyle = `hsl(${hue} 70% 68%)`;
      for (let k = 4; k < cw - 8; k += 3) { const a = (0.2 + 0.8 * r()) * 17 * (0.5 + 0.5 * Math.sin(k / 14 + i)); g.fillRect(x + k, y + 22 - a, 2, a * 2); }
      x += cw + (r() > 0.6 ? r() * 110 : 0);
    }
  }
  g.fillStyle = '#fff'; g.fillRect(612, 44, 2, h);
});
const meterScreen = () => picture('meter', 512, 320, (g, w, h) => {
  g.fillStyle = '#0a0c13'; g.fillRect(0, 0, w, h);
  const r = random(4);
  for (let i = 0; i < 24; ++i) for (let k = 0; k < 18 * (0.35 + 0.6 * r()); ++k) { g.fillStyle = k > 14 ? '#ff7b6b' : k > 11 ? '#ffd166' : '#59e0b0'; g.fillRect(18 + i * 20, h - 22 - k * 15, 14, 11); }
});

function screenOnFoot(kit, x, y, z, w, h, texture, ry = 0) {
  const c = Math.cos(ry), s = Math.sin(ry), at = (dx, dz) => [x + dx * c + dz * s, z - dx * s + dz * c];
  const [bx, bz] = at(0, -0.02), [fx, fz] = at(0, 0.0065), [sx, sz] = at(0, -0.08);
  kit.box(w + 0.02, h + 0.02, 0.022, dark(), bx, y, bz, 0.006, 0, ry);
  kit.face(w, h, pictured(texture, 1.1), fx, y + 0.01 + h / 2, fz, 0, ry);
  kit.rod([sx, y - 0.13, sz], [sx, y + h * 0.5, sz], 0.016, dark());
  kit.box(0.24, 0.01, 0.17, dark(), sx, y - 0.135, sz, 0.004, 0, ry);
}

/** A linen lampshade with the bulb behind it: brightest at its height, the weave showing through. */
const shade = () => {
  if (!screens.has('shade')) { const map = picture('shade', 512, 256, (g, w, h) => { const l = g.createLinearGradient(0, 0, 0, h); for (const [at, c] of [[0, '#8f5a2a'], [0.3, '#d99a58'], [0.62, '#ffd9a0'], [0.85, '#e0a566'], [1, '#a56a35']]) l.addColorStop(at, c); g.fillStyle = l; g.fillRect(0, 0, w, h); const r = random(5); for (let i = 0; i < 1500; ++i) { g.fillStyle = `rgba(${r() > 0.5 ? '255,235,200' : '60,30,10'},${0.05 + r() * 0.09})`; if (r() > 0.5) g.fillRect(r() * w, r() * h, 1, 20 + r() * 90); else g.fillRect(r() * w, r() * h, 20 + r() * 90, 1); } });
    const m = new THREE.MeshStandardMaterial({ color: '#f0dcb8', emissive: '#fff', emissiveMap: map, emissiveIntensity: 1.15, roughness: 0.95, side: THREE.DoubleSide, normalMap: photo('linen-n', '#8080ff', { times: [5, 1.4] }) }); m.userData.metres = 1; screens.set('shade', m); }
  return screens.get('shade');
};

export const models = {
  console(kit, { accent }) {
    const w = 3.0;
    for (const x of [-w / 2 + 0.06, w / 2 - 0.06]) kit.box(0.12, 0.74, 0.98, surface('walnut'), x, 0, 0, 0.03);
    kit.box(w - 0.24, 0.1, 0.8, black(), 0, 0.52, -0.02, 0.02);
    const tilt = 0.12, desk = new THREE.Group();
    const sub = new Kit();
    sub.box(w - 0.24, 0.07, 0.66, black(), 0, 0, 0, 0.012);
    const strips = 32, step = (w - 0.4) / strips, knobs = [], caps = [], leds = [[], [], []], r = random(9), grooves = [];
    for (let i = 0; i < strips; ++i) {
      const x = -(w - 0.4) / 2 + (i + 0.5) * step;
      for (let k = 0; k < 6; ++k) knobs.push([x, 0.078, -0.28 + k * 0.045, k]);
      caps.push([x, 0.082, 0.1 + r() * 0.13]);
      grooves.push([x, 0.0705, 0.17]);
      leds[Math.floor(r() * 3)].push([x - 0.012, 0.0725, 0.022]);
      if (r() > 0.4) leds[0].push([x + 0.012, 0.0725, 0.022]);
    }
    const many = (geometry, material, places) => { const parts = places.map(p => geometry.clone().translate(p[0], p[1], p[2])); sub.add(mergeAll(parts), material, 0, 0, 0, 0, 0, 0, true); };
    const knob = new THREE.CylinderGeometry(0.0085, 0.0105, 0.016, 12);
    ['#d8dbe2', accent, '#4b4f5b'].forEach((c, i) => many(knob, plain(c, 0.4), knobs.filter(p => Math.floor(p[3] / 2) === i)));
    many(new THREE.BoxGeometry(0.02, 0.018, 0.045), plain('#dfe2e8', 0.35), caps);
    many(new THREE.BoxGeometry(0.0045, 0.001, 0.22), plain('#050506', 0.9), grooves);
    [['#58e6a4', 2.2], ['#ffb84d', 2.2], ['#ff5d5d', 2]].forEach(([c, s], i) => leds[i].length && many(new THREE.BoxGeometry(0.009, 0.004, 0.009), glow(c, s), leds[i]));
    desk.add(sub.group);
    desk.position.set(0, 0.63, 0.02);
    desk.rotation.x = tilt;
    kit.group.add(desk);
    kit.box(w - 0.24, 0.05, 0.12, surface('leather'), 0, 0.625, 0.41, 0.024);
    kit.box(w - 0.24, 0.22, 0.16, black(), 0, 0.66, -0.36, 0.02);
    kit.face(w - 0.5, 0.13, pictured(meterStrip(), 1.2), 0, 0.79, -0.278);
    screenOnFoot(kit, -0.42, 1.02, -0.36, 0.8, 0.42, songScreen(), 0.12);
    screenOnFoot(kit, 0.42, 1.02, -0.36, 0.8, 0.42, meterScreen(), -0.12);
    for (const x of [-1.0, 1.0]) nearSpeaker(kit, x, 0.88, -0.36, x < 0 ? 0.35 : -0.35, accent);
    kit.box(0.44, 0.02, 0.15, plain('#2a2d36', 0.5), 0, 0.725, 0.33, 0.008, 0.1);
    kit.box(w - 0.3, 0.012, 0.012, glow(accent, 3), 0, 0.515, 0.36, 0);
    return { w, d: 1.05, h: 1.1 };
  },
  desk(kit, { accent }) {
    kit.box(2.3, 0.045, 0.9, surface('oak'), 0, 0.71, 0, 0.012);
    for (const x of [-1.02, 1.02]) { kit.box(0.05, 0.71, 0.05, dark(), x, 0, -0.38, 0.006); kit.box(0.05, 0.71, 0.05, dark(), x, 0, 0.38, 0.006); kit.box(0.05, 0.04, 0.76, dark(), x, 0.02, 0, 0.006); }
    kit.box(1.9, 0.16, 0.32, surface('oak'), 0, 0.755, -0.27, 0.01);
    screenOnFoot(kit, 0, 1.08, -0.25, 1.15, 0.48, songScreen());
    for (const x of [-0.85, 0.85]) nearSpeaker(kit, x, 0.915, -0.27, x < 0 ? 0.3 : -0.3, accent);
    keyboard(kit, 1.05, 0, 0.755, 0.19, accent);
    padBox(kit, -0.82, 0.755, 0.2, accent);
    kit.box(0.24, 0.05, 0.2, dark(), 0.84, 0.755, 0.2, 0.012);
    kit.add(new THREE.CylinderGeometry(0.03, 0.033, 0.02, 24), chrome(), 0.84, 0.815, 0.2);
    kit.box(1.85, 0.01, 0.01, glow(accent, 3), 0, 0.695, 0.42, 0);
    return { w: 2.3, d: 0.95, h: 1.0 };
  },
  rack(kit, { accent }) {
    const h = 1.25;
    kit.box(0.62, h, 0.56, surface('walnut'), 0, 0, 0, 0.018);
    kit.box(0.52, h - 0.1, 0.02, rubber(), 0, 0.05, 0.275, 0);
    const r = random(31);
    for (let y = 0.08, i = 0; y < h - 0.16; ++i) {
      const u = [0.044, 0.088, 0.132][Math.floor(r() * 3)], face = [plain('#22252d', 0.5, 0.2), plain('#c7c3b6', 0.5, 0.1), steel(), plain('#2c3f5a', 0.5, 0.2)][Math.floor(r() * 4)];
      if (y + u > h - 0.08) break;
      kit.box(0.49, u - 0.004, 0.03, face, 0, y, 0.283, 0.003);
      const count = 3 + Math.floor(r() * 6), size = Math.min(0.017, u * 0.26);
      for (let k = 0; k < count; ++k) kit.add(new THREE.CylinderGeometry(size * 0.85, size, 0.02, 16), k % 3 ? plain('#0f1013', 0.4) : plain('#d9dbe0', 0.3), -0.2 + k * 0.05, y + u / 2, 0.306, Math.PI / 2);
      if (u > 0.1) kit.face(0.09, 0.06, pictured(needle(), 1.3), 0.19, y + u / 2, 0.2985); else kit.box(0.007, 0.007, 0.004, glow(r() > 0.5 ? '#ff5d5d' : accent, 4), 0.22, y + u / 2, 0.298, 0);
      y += u;
    }
    return { w: 0.62, d: 0.6, h };
  },
  monitor(kit, { accent }) {       // a floor-standing main speaker
    kit.box(0.5, 0.42, 0.42, black(), 0, 0, 0, 0.01);
    kit.box(0.54, 0.86, 0.46, surface('walnut'), 0, 0.43, 0, 0.025);
    kit.box(0.47, 0.79, 0.02, black(), 0, 0.465, 0.222, 0.008);
    cone(kit, 0, 0.72, 0.234, 0.185); cone(kit, 0, 1.03, 0.234, 0.085); dome(kit, 0, 1.18, 0.234, 0.03);
    kit.box(0.035, 0.006, 0.004, glow(accent, 4), 0.18, 0.5, 0.235, 0);
    return { w: 0.56, d: 0.5, h: 1.3 };
  },
  piano(kit, { f }) {
    const shape = new THREE.Shape();
    shape.moveTo(-0.75, 0.6); shape.lineTo(0.75, 0.6); shape.lineTo(0.75, 0.1); shape.bezierCurveTo(0.72, -0.35, 0.2, -0.3, 0.12, -0.75); shape.bezierCurveTo(0.05, -1.15, -0.75, -1.2, -0.75, -0.7); shape.closePath();
    const body = (depth, lift, material) => kit.add(new THREE.ExtrudeGeometry(shape, { depth, bevelEnabled: true, bevelSize: 0.012, bevelThickness: 0.012, curveSegments: 24 }), material, 0, lift, 0, Math.PI / 2);
    const lacquer = f === 'ivory' ? plain('#ece6d8', 0.1, 0.02) : plain('#08080a', 0.08, 0.1);
    body(0.3, 1.0, lacquer);
    const lid = body(0.012, 0, lacquer);
    lid.rotation.set(Math.PI / 2, 0, 0); lid.position.set(-0.75, 1.02, 0); lid.geometry.translate(0.75, 0, 0); lid.rotation.y = -0.6;
    kit.add(new THREE.ShapeGeometry(shape, 24), plain('#a8803a', 0.3, 0.9, { side: THREE.DoubleSide }), 0, 1.0, 0, Math.PI / 2).scale.set(0.94, 0.94, 1);
    kit.rod([0.55, 1.0, -0.1], [0.12, 1.55, -0.1], 0.01, lacquer);
    kit.box(1.5, 0.09, 0.2, lacquer, 0, 0.63, 0.68, 0.01);
    keys(kit, 1.24, 0, 0.72, 0.7, 52);
    for (const [x, z] of [[-0.6, 0.45], [0.6, 0.45], [-0.35, -0.75]]) { kit.tube(0.035, 0.7, lacquer, x, 0.02, z, 0.06); kit.tube(0.03, 0.03, chrome(), x, 0, z); }
    kit.box(0.8, 0.06, 0.34, surface('leather', '#ffffff'), 0, 0.44, 1.12, 0.028); for (const x of [-0.34, 0.34]) for (const z of [1.0, 1.24]) kit.box(0.04, 0.44, 0.04, lacquer, x, 0, z, 0.006);
    return { w: 1.55, d: 2.0, h: 1.0 };
  },
  synth(kit, { accent }) {
    for (const [y, w, z] of [[0.86, 1.25, 0.02], [1.1, 0.92, -0.12]]) {
      kit.box(w, 0.09, 0.34, plain('#1b1d24', 0.5, 0.2), 0, y, z, 0.014);
      for (const x of [-w / 2 - 0.012, w / 2 + 0.012]) kit.box(0.025, 0.1, 0.35, surface('walnut'), x, y - 0.004, z, 0.006);
      keys(kit, w - 0.1, 0, y + 0.092, z + 0.09, Math.round(w * 29));
      for (let i = 0; i < 16; ++i) kit.add(new THREE.CylinderGeometry(0.009, 0.011, 0.018, 12), i % 5 ? plain('#d8dbe2', 0.4) : plain(accent, 0.4), -w / 2 + 0.09 + i * (w - 0.18) / 15, y + 0.099, z - 0.11);
      kit.face(0.16, 0.035, pictured(meterStrip(), 1.5), 0, y + 0.0915, z - 0.055, -Math.PI / 2);
    }
    for (const x of [-0.45, 0.45]) { kit.rod([x, 0, 0.24], [x, 1.08, -0.21], 0.016, dark()); kit.rod([x, 0, -0.26], [x, 0.86, 0.12], 0.016, dark()); }
    kit.rod([-0.45, 0.4, 0.03], [0.45, 0.4, 0.03], 0.014, dark());
    return { w: 1.3, d: 0.6, h: 1.2 };
  },
  drums(kit, { accent, c, f }) {
    const shell = f === 'gold' ? gold() : plain(c ?? accent, 0.22, 0.25), skin = plain('#c9c5bc', 0.75);
    const drum = (x, y, z, radius, h, rx = 0, rz = 0) => {
      const sub = new Kit();
      sub.tube(radius, h, shell, 0, -h / 2, 0, radius, 40); sub.tube(radius * 1.03, 0.025, chrome(), 0, h / 2 - 0.02, 0, radius * 1.03, 40); sub.tube(radius * 1.03, 0.025, chrome(), 0, -h / 2, 0, radius * 1.03, 40);
      sub.tube(radius * 0.985, 0.004, skin, 0, h / 2 + 0.003, 0, radius * 0.985, 40);
      for (let i = 0; i < 8; ++i) sub.box(0.016, h * 0.5, 0.02, chrome(), Math.cos(i * Math.PI / 4) * radius * 1.03, -h * 0.25, Math.sin(i * Math.PI / 4) * radius * 1.03, 0.004);
      sub.group.position.set(x, y, z); sub.group.rotation.set(rx, 0, rz); kit.group.add(sub.group);
    };
    const cymbal = (x, y, z, radius, tilt) => { kit.rod([x * 1.08, 0, z], [x, y, z], 0.011, chrome()); kit.add(lathe([[0, 0.03], [radius * 0.16, 0.022], [radius * 0.2, 0.012], [radius, 0], [radius, -0.003], [0, 0.02]], 40), plain('#c9983a', 0.28, 1), x, y, z, tilt, 0, tilt * 0.6); };
    drum(0, 0.29, 0, 0.28, 0.42, Math.PI / 2); drum(0.22, 0.72, -0.02, 0.15, 0.2, -0.35, 0.12); drum(-0.2, 0.72, -0.02, 0.165, 0.22, -0.35, -0.12); drum(-0.58, 0.42, -0.4, 0.2, 0.36); drum(0.04, 0.6, -0.42, 0.18, 0.13);
    for (const [x, z] of [[-0.58, -0.4], [0.04, -0.42]]) for (let i = 0; i < 3; ++i) kit.rod([x, 0.35, z], [x + Math.cos(i * 2.1) * 0.22, 0, z + Math.sin(i * 2.1) * 0.22], 0.009, chrome());
    cymbal(0.45, 0.92, -0.24, 0.18, 0); cymbal(0.45, 0.905, -0.24, 0.18, 0); cymbal(0.5, 1.12, -0.05, 0.22, -0.3); cymbal(-0.64, 1.05, -0.13, 0.26, -0.25);
    for (const [x, z] of [[-0.06, -0.34], [0.45, -0.38]]) { kit.box(0.1, 0.014, 0.26, chrome(), x, 0.02, z, 0.004, 0); kit.rod([x, 0.03, z + 0.12], [x, 0.2, z + 0.12], 0.008, chrome()); }
    kit.tube(0.02, 0.46, chrome(), 0, 0, -0.85); kit.tube(0.18, 0.09, surface('leather'), 0, 0.46, -0.85, 0.17);
    return { w: 1.9, d: 1.6, h: 1.0 };
  },
  guitar: (kit, { c, f }) => { guitarOnStand(kit, f ?? c ?? '#b3452c', false); return { w: 0.4, d: 0.36, h: 1.0 }; },
  bass: (kit, { c }) => { guitarOnStand(kit, c ?? '#b3a077', true); return { w: 0.4, d: 0.36, h: 1.1 }; },
  amp(kit) {
    kit.box(0.66, 0.6, 0.3, surface('leather', '#8a8a90'), 0, 0.03, 0, 0.025);
    kit.box(0.6, 0.42, 0.01, surface('cloth', '#cfc4a8'), 0, 0.06, 0.148, 0);
    kit.box(0.6, 0.09, 0.012, plain('#caa552', 0.3, 0.8), 0, 0.5, 0.148, 0.003);
    for (let i = 0; i < 8; ++i) kit.add(new THREE.CylinderGeometry(0.011, 0.013, 0.02, 14), plain('#101014', 0.4), -0.23 + i * 0.055, 0.545, 0.162, Math.PI / 2);
    kit.add(new THREE.SphereGeometry(0.008, 10, 8), glow('#ff4d3d', 5), 0.25, 0.545, 0.157);
    kit.box(0.2, 0.02, 0.035, surface('leather'), 0, 0.645, 0, 0.009);
    return { w: 0.68, d: 0.34, h: 0.65 };
  },
  mic(kit, { stage, f }) {
    if (stage) { // A singer's microphone on a straight stand with a round foot.
      kit.tube(0.15, 0.022, dark(), 0, 0); kit.tube(0.011, 1.4, chrome(), 0, 0.02); kit.rod([0, 1.41, 0.01], [0, 1.455, -0.02], 0.012, dark()); kit.rod([0, 1.42, 0.05], [0, 1.535, -0.09], 0.0145, plain('#17181c', 0.45, 0.6)); kit.rod([0, 1.527, -0.08], [0, 1.541, -0.097], 0.021, chrome()); kit.add(new THREE.SphereGeometry(0.027, 24, 18), plain('#8d9097', 0.45, 0.9), 0, 1.553, -0.111); kit.rod([0, 1.42, 0.05], [0.03, 0.9, 0.03], 0.0035, dark());
      return { w: 0.32, d: 0.32, h: 1.56, thin: true };
    }
    for (let i = 0; i < 3; ++i) kit.rod([0, 0.1, 0], [Math.cos(i * 2.094) * 0.3, 0.01, Math.sin(i * 2.094) * 0.3], 0.01, dark());
    kit.tube(0.011, 1.45, f ? gold() : chrome(), 0, 0.05); kit.rod([0, 1.48, 0], [0.02, 1.56, 0.12], 0.008, dark());
    kit.add(new THREE.CapsuleGeometry(0.03, 0.12, 8, 20), f ? gold() : plain('#8f9299', 0.3, 0.9), 0.02, 1.52, 0.14); kit.add(new THREE.CapsuleGeometry(0.0305, 0.045, 8, 20), plain('#6d6f75', 0.35, 1, { wireframe: false }), 0.02, 1.575, 0.14);
    for (const y of [1.44, 1.58]) kit.add(new THREE.TorusGeometry(0.062, 0.004, 8, 32), dark(), 0.02, y, 0.14, Math.PI / 2);
    kit.add(new THREE.TorusGeometry(0.075, 0.005, 8, 32), dark(), 0.02, 1.56, 0.25); kit.add(new THREE.CircleGeometry(0.075, 32), plain('#0b0b0d', 0.95, 0, { transparent: true, opacity: 0.7, side: THREE.DoubleSide }), 0.02, 1.56, 0.25);
    kit.rod([0.02, 1.48, 0.25], [0.01, 1.3, 0.0], 0.004, dark());
    return { w: 0.5, d: 0.5, h: 1.5, thin: true };
  },
  couch(kit, { c }) {
    if (furnish(kit, 'sofa', { size: [2.3, 0.84, 0.98], turn: Math.PI, tint: c, much: 9 })) return { w: 2.3, d: 0.95, h: 0.8, seats: [[-0.62, 0.46, 0.12, 0], [0, 0.46, 0.12, 0], [0.62, 0.46, 0.12, 0]] };
    const cloth = c ? surface('cloth', c) : surface('cloth'), w = 2.3;
    kit.box(w, 0.2, 0.92, cloth, 0, 0.12, 0, 0.05); kit.box(w, 0.62, 0.24, cloth, 0, 0.16, -0.36, 0.09);
    for (const x of [-w / 2 + 0.11, w / 2 - 0.11]) kit.box(0.22, 0.46, 0.92, cloth, x, 0.12, 0, 0.08);
    for (const x of [-0.625, 0, 0.625]) { kit.box(0.61, 0.17, 0.66, cloth, x, 0.3, 0.12, 0.06); kit.box(0.6, 0.4, 0.17, cloth, x, 0.44, -0.2, 0.075, -0.2); }
    kit.box(0.38, 0.38, 0.13, surface('cloth', '#c98b4e'), -0.74, 0.46, 0.0, 0.06, -0.35, 0.25); kit.box(0.38, 0.38, 0.13, surface('cloth', '#7d6df0'), 0.76, 0.46, 0.0, 0.06, -0.35, -0.3);
    for (const x of [-1, 1]) for (const z of [-0.36, 0.36]) kit.tube(0.018, 0.12, surface('walnut'), x, 0, z, 0.026);
    return { w, d: 0.95, h: 0.8, seats: [[-0.62, 0.46, 0.12, 0], [0, 0.46, 0.12, 0], [0.62, 0.46, 0.12, 0]] };
  },
  armchair(kit, { c }) {
    if (furnish(kit, 'armchair', { size: [0.84, 0.92, 0.96], turn: Math.PI, tint: c, much: 6 })) return { w: 0.9, d: 0.85, h: 0.8, seats: [[0, 0.46, 0.1, 0]] };
    const hide = c ? surface('leather', c) : surface('leather', '#e0a078');
    kit.box(0.82, 0.2, 0.8, hide, 0, 0.16, 0, 0.06); kit.box(0.78, 0.66, 0.2, hide, 0, 0.24, -0.32, 0.09, -0.16); for (const x of [-0.37, 0.37]) kit.box(0.16, 0.42, 0.78, hide, x, 0.16, 0, 0.07);
    kit.box(0.58, 0.16, 0.6, hide, 0, 0.31, 0.08, 0.06); for (const x of [-0.32, 0.32]) for (const z of [-0.3, 0.3]) kit.tube(0.012, 0.17, surface('walnut'), x, 0, z, 0.022);
    return { w: 0.9, d: 0.85, h: 0.8, seats: [[0, 0.46, 0.1, 0]] };
  },
  stool(kit) {       // an office chair
    // Ribbed leather slung between two polished rails, that run up from the seat into the back in one line.
    const line = new THREE.CatmullRomCurve3([[0, 0.5, 0.27], [0, 0.508, 0.14], [0, 0.492, -0.04], [0, 0.495, -0.17], [0, 0.56, -0.245], [0, 0.72, -0.262], [0, 0.92, -0.285], [0, 1.1, -0.335]].map(p => new THREE.Vector3(...p))), hide = surface('leather'), turn = new THREE.Vector3();
    for (let i = 0, n = 21; i < n; ++i) { const p = line.getPointAt((i + 0.5) / n); line.getTangentAt((i + 0.5) / n, turn); kit.box(0.47, 0.034, 0.047, hide, 0, p.y - 0.017, p.z, 0.016, Math.atan2(-turn.y, turn.z)); }
    for (const x of [-0.245, 0.245]) { kit.add(new THREE.TubeGeometry(line, 40, 0.0105, 10), chrome(), x); const arm = new THREE.CatmullRomCurve3([[x, 0.5, 0.15], [x * 1.12, 0.6, 0.17], [x * 1.14, 0.69, 0.1], [x * 1.14, 0.695, -0.1], [x * 1.05, 0.66, -0.25]].map(p => new THREE.Vector3(...p))); kit.add(new THREE.TubeGeometry(arm, 28, 0.009, 8), chrome()); kit.box(0.045, 0.02, 0.24, hide, x * 1.14, 0.694, 0, 0.009); }
    kit.rod([-0.245, 0.47, -0.02], [0.245, 0.47, -0.02], 0.012, chrome()); kit.box(0.16, 0.035, 0.2, dark(), 0, 0.435, 0, 0.012);
    kit.tube(0.025, 0.32, chrome(), 0, 0.12); for (let i = 0; i < 5; ++i) { const a = i * 1.2566; kit.rod([0, 0.12, 0], [Math.cos(a) * 0.29, 0.07, Math.sin(a) * 0.29], 0.014, chrome()); kit.add(new THREE.SphereGeometry(0.028, 12, 10), rubber(), Math.cos(a) * 0.29, 0.03, Math.sin(a) * 0.29); }
    return { w: 0.55, d: 0.55, h: 0.6, seats: [[0, 0.52, 0.02, 0]] };
  },
  table(kit) {
    if (!furnish(kit, 'table', { size: [1.2, 0.403, 0.64], turn: Math.PI / 2 })) { kit.box(1.15, 0.045, 0.62, surface('walnut'), 0, 0.36, 0, 0.018); for (const x of [-0.48, 0.48]) for (const z of [-0.22, 0.22]) kit.rod([x, 0.37, z], [x * 1.1, 0, z * 1.15], 0.014, dark()); }
    // Two books, their pages set back between the covers, and a small plant.
    for (const [colour, w, d, y, tall, turn] of [['#7d2f2a', 0.26, 0.19, 0.405, 0.03, 0.3], ['#26313a', 0.23, 0.165, 0.436, 0.024, 0.08]]) { const c = plain(colour, 0.62); kit.box(w, 0.003, d, c, -0.24, y, 0.05, 0, 0, turn); kit.box(w, 0.003, d, c, -0.24, y + tall - 0.003, 0.05, 0, 0, turn); kit.box(w - 0.012, tall - 0.006, d - 0.01, plain('#d9d0bd', 0.95), -0.24, y + 0.003, 0.05, 0, 0, turn); kit.box(0.004, tall, d, c, -0.24 - Math.cos(turn) * w / 2, y, 0.05 + Math.sin(turn) * w / 2, 0, 0, turn); }
    furnish(kit, 'succulent', { size: [0.15, 0.21, 0.155], x: 0.42, y: 0.403, z: 0.1 });
    kit.add(lathe([[0, 0], [0.03, 0], [0.038, 0.085], [0.034, 0.085], [0.027, 0.008], [0, 0.008]], 24), plain('#e9e6e0', 0.35), 0.25, 0.405, -0.08);
    return { w: 1.2, d: 0.65, h: 0.4 };
  },
  rug(kit, { accent, c }) {
    const base = c ?? accent, key = 'rug ' + base;
    const texture = picture(key, 1536, 1080, (g, w, h) => {
      g.scale(3, 3); w /= 3; h /= 3;
      const dark_ = new THREE.Color(base).multiplyScalar(0.22), mid = new THREE.Color(base).lerp(new THREE.Color('#8c8478'), 0.55).multiplyScalar(0.6);
      g.fillStyle = '#' + dark_.getHexString(); g.fillRect(0, 0, w, h); g.strokeStyle = '#' + mid.getHexString(); g.lineWidth = 7; g.strokeRect(20, 20, w - 40, h - 40); g.lineWidth = 2; g.strokeRect(34, 34, w - 68, h - 68);
      for (let x = 60; x < w - 40; x += 49) for (let y = 62; y < h - 40; y += 47) { g.beginPath(); g.moveTo(x, y - 17); g.lineTo(x + 18, y); g.lineTo(x, y + 17); g.lineTo(x - 18, y); g.closePath(); g.stroke(); }
      // Wool isn't one colour: every tuft is a little lighter or darker, and it wears in patches.
      g.setTransform(1, 0, 0, 1, 0, 0); const r = random(77), all = g.getImageData(0, 0, 1536, 1080), p = all.data; for (let y = 0; y < 1080; ++y) { const row = 0.94 + r() * 0.12; for (let x = 0; x < 1536; ++x) { const i = (y * 1536 + x) * 4, k = row * (0.8 + r() * 0.4) * (1 + 0.07 * Math.sin(x / 130 + 2 * Math.sin(y / 170))); p[i] *= k; p[i + 1] *= k; p[i + 2] *= k; } } g.putImageData(all, 0, 0);
    });
    if (!screens.has(key)) { const m = new THREE.MeshStandardMaterial({ map: texture, normalMap: photo('carpet-n', '#8080ff', { times: [7, 5] }), normalScale: new THREE.Vector2(2.2, 2.2), roughness: 1 }); m.userData.metres = 1; screens.set(key, m); }
    kit.box(3.4, 0.012, 2.4, plain('#1a1a1e', 1), 0, 0, 0, 0); kit.face(3.4, 2.4, screens.get(key), 0, 0.0135, 0, -Math.PI / 2);
    return { w: 3.4, d: 2.4, h: 0.02, flat: true };
  },
  plant(kit) {
    if (furnish(kit, 'plant', { size: [0.72, 1.55, 0.76] })) return { w: 0.5, d: 0.5, h: 1.3 };
    kit.add(lathe([[0, 0], [0.15, 0], [0.2, 0.36], [0.18, 0.36], [0.165, 0.3], [0, 0.3]], 32), plain('#d5d0c6', 0.8), 0, 0, 0); kit.tube(0.165, 0.02, plain('#2b211a', 1), 0, 0.3);
    const r = random(5), leaves = [], blade = new THREE.PlaneGeometry(0.2, 0.44, 4, 8), p = blade.attributes.position;
    for (let i = 0; i < p.count; ++i) { const v = p.getY(i) / 0.44 + 0.5, half = Math.sin(Math.PI * Math.min(1, v * 0.92 + 0.06)) ** 0.8; p.setX(i, p.getX(i) * half); p.setZ(i, -0.16 * v * v - Math.abs(p.getX(i)) * 0.35); p.setY(i, v * 0.44); }
    blade.computeVertexNormals();
    for (let i = 0; i < 26; ++i) {
      const a = i * 2.4, lift = 0.45 + r() * 0.85, out = 0.06 + r() * 0.2, lean = 0.5 + r() * 0.75;
      kit.rod([0, 0.3, 0], [Math.cos(a) * out, lift, Math.sin(a) * out], 0.005, plain('#3d5a2c', 0.8), 6);
      leaves.push(blade.clone().rotateX(-lean + 0.2).rotateX(1.1 * lean).rotateY(-a + Math.PI / 2).translate(Math.cos(a) * out, lift, Math.sin(a) * out));
    }
    kit.add(mergeAll(leaves), plain('#3f7040', 0.55, 0, { side: THREE.DoubleSide }), 0, 0, 0, 0, 0, 0, true);
    return { w: 0.5, d: 0.5, h: 1.2 };
  },
  lamp(kit) {
    kit.tube(0.15, 0.02, dark(), 0, 0, 0, 0.145, 36); kit.tube(0.011, 1.45, plain('#b08d4a', 0.3, 0.9), 0, 0.02);
    kit.add(lathe([[0.2, 0], [0.14, 0.27], [0.137, 0.27], [0.197, 0]], 36), shade(), 0, 1.4, 0, 0, 0, 0, true); for (const [r, y] of [[0.2, 1.4], [0.1385, 1.67]]) kit.add(new THREE.TorusGeometry(r, 0.004, 8, 48), plain('#b08d4a', 0.3, 0.9), 0, y, 0, Math.PI / 2); kit.add(new THREE.SphereGeometry(0.045, 16, 12), glow('#ffd9a0', 5), 0, 1.5, 0);
    return { w: 0.4, d: 0.4, h: 1.4, light: { colour: '#ffc58c', power: 4, y: 1.5, reach: 4.5 } };
  },
  neon(kit, { accent, c, t }) {
    const colour = c ?? accent, words = (t || 'SOUL').slice(0, 24);
    const texture = picture(`neon ${words} ${colour}`, 1024, 256, (g, w, h) => {
      let size = 170;
      do { g.font = `300 ${size}px "Segoe Script", "Brush Script MT", "Comic Sans MS", cursive`; size -= 6; } while (g.measureText(words).width > w - 120 && size > 30);
      g.textAlign = 'center'; g.textBaseline = 'middle'; g.lineJoin = 'round';
      g.shadowColor = colour; g.strokeStyle = colour; for (const [blur, line] of [[46, 9], [20, 8]]) { g.shadowBlur = blur; g.lineWidth = line; g.strokeText(words, w / 2, h / 2); }
      g.shadowBlur = 0; g.strokeStyle = '#fff'; g.globalAlpha = 0.85; g.lineWidth = 2.5; g.strokeText(words, w / 2, h / 2);
    });
    const key = texture.uuid + 'neon';
    if (!screens.has(key)) { const m = new THREE.MeshBasicMaterial({ map: texture, transparent: true, depthWrite: false, blending: THREE.AdditiveBlending, toneMapped: false }); m.color.setScalar(1.9); m.userData = { metres: 1, clear: true }; screens.set(key, m); }
    kit.face(1.9, 0.475, screens.get(key), 0, 1.95, 0.05);
    return { w: 1.7, d: 0.08, h: 0, wall: true, light: { colour, power: 7, y: 1.95, z: 0.5, reach: 5 } };
  },
  shelf(kit) {
    kit.box(1.2, 1.9, 0.02, surface('oak'), 0, 0, -0.15, 0.004); for (const x of [-0.59, 0.59]) kit.box(0.03, 1.9, 0.32, surface('oak'), x, 0, 0, 0.005);
    const r = random(8);
    for (let k = 0; k < 6; ++k) {
      kit.box(1.16, 0.026, 0.31, surface('oak'), 0, k * 0.37, 0, 0.004);
      if (k === 5) break;
      for (let x = -0.55; x < 0.3 + r() * 0.2;) { const lp = k < 3, t = lp ? 0.008 + r() * 0.006 : 0.02 + r() * 0.03, h = lp ? 0.31 : 0.2 + r() * 0.09; kit.box(t, h, lp ? 0.29 : 0.2, plain(`#${new THREE.Color().setHSL(r(), 0.35, 0.18 + r() * 0.4).getHexString()}`, 0.75), x + t / 2, k * 0.37 + 0.026, 0, 0); x += t + 0.002; }
    }
    return { w: 1.22, d: 0.34, h: 1.9 };
  },
  panel(kit) { for (const x of [-0.61, 0, 0.61]) { kit.box(0.58, 1.2, 0.03, surface('walnut'), x, 1.0, -0.012, 0.004); kit.box(0.55, 1.17, 0.05, surface('cloth', '#c9c3ba'), x, 1.015, 0.008, 0.016); } return { w: 1.8, d: 0.08, h: 0, wall: true }; },
  diffuser(kit) {
    const r = random(23), tones = [surface('oak'), surface('walnut'), surface('oak', '#e8cfa8')], n = 11, m = 13;
    kit.box(1.04, 1.24, 0.02, surface('walnut'), 0, 0.98, 0, 0);
    const sets = [[], [], []];
    for (let i = 0; i < n; ++i) for (let k = 0; k < m; ++k) { const d = 0.03 + Math.floor(r() * 5) * 0.028; sets[Math.floor(r() * 3)].push(new THREE.BoxGeometry(0.089, 0.089, d).translate((i - (n - 1) / 2) * 0.092, 1.05 + k * 0.092, d / 2)); }
    sets.forEach((set, i) => kit.add(mergeAll(set), tones[i]));
    return { w: 1.04, d: 0.16, h: 0, wall: true };
  },
  tv(kit) {
    kit.box(2.0, 1.14, 0.045, dark(), 0, 1.35, 0, 0.012);
    const screen = kit.face(1.94, 1.09, pictured(idleScreen(), 0.8), 0, 1.92, 0.0245);
    screen.userData.screen = true;
    return { w: 2.0, d: 0.08, h: 0, wall: true, screen };
  },
  poster(kit, { accent, t }) {
    if (STREET[t]) { const [w] = canvas(kit, t, STREET[t][1] > 1 ? 1.32 : STREET[t][1] > 0.6 ? 0.8 : 0.62, 1.8); return { w, d: 0.05, h: 0, wall: true }; }
    const words = t || 'LOUD & CLEAR';
    const texture = picture(`poster ${accent} ${words}`, 512, 720, (g, w, h) => {
      g.fillStyle = '#efe8da'; g.fillRect(0, 0, w, h); g.strokeStyle = accent; g.lineWidth = 9;
      for (let i = 0; i < 13; ++i) { g.beginPath(); g.arc(w / 2, 300, 22 + i * 16, 0.4 + i * 0.35, 5 + i * 0.35); g.stroke(); }
      g.fillStyle = '#17171b'; g.textAlign = 'center'; let size = 64; do { g.font = `800 ${size}px system-ui`; size -= 2; } while (g.measureText(words).width > w - 60); g.fillText(words, w / 2, 620);
    });
    kit.box(0.66, 0.92, 0.025, dark(), 0, 1.25, 0, 0.004); kit.face(0.62, 0.88, printed(texture), 0, 1.71, 0.0135);
    return { w: 0.7, d: 0.05, h: 0, wall: true };
  },
  turntable(kit, { accent, f }) {
    const steel = () => f ? gold() : surface('metal');
    // A DJ's desk: two turntables with records on them, and the mixer between.
    const label = c => printed(picture(`record ${c}`, 256, 256, (g, w) => { g.fillStyle = '#0b0b0d'; g.fillRect(0, 0, w, w); g.translate(w / 2, w / 2); g.strokeStyle = 'rgba(255,255,255,.075)'; for (let r = 46; r < 122; r += 3) { g.lineWidth = r % 5 ? 0.8 : 1.6; g.beginPath(); g.arc(0, 0, r, 0, 7); g.stroke(); } const shine = g.createConicGradient(0.4, 0, 0); for (const [at, v] of [[0, 0], [0.1, 0.16], [0.2, 0], [0.5, 0], [0.6, 0.16], [0.7, 0], [1, 0]]) shine.addColorStop(at, `rgba(255,255,255,${v})`); g.fillStyle = shine; g.beginPath(); g.arc(0, 0, 124, 0, 7); g.fill(); g.fillStyle = c; g.beginPath(); g.arc(0, 0, 40, 0, 7); g.fill(); g.fillStyle = 'rgba(255,255,255,.85)'; g.fillRect(-3, -38, 6, 24); g.fillStyle = '#e9edf0'; g.beginPath(); g.arc(0, 0, 4, 0, 7); g.fill(); g.fillStyle = 'rgba(255,255,255,.6)'; g.fillRect(-2.5, -122, 5, 30); }));
    kit.box(1.72, 0.05, 0.66, surface('walnut'), 0, 0.84, 0, 0.012); kit.box(1.62, 0.84, 0.52, surface('panelBlack'), 0, 0, 0.03, 0.02); kit.box(1.56, 0.6, 0.012, plain('#16171d', 0.35, 0.4), 0, 0.12, 0.292, 0); for (const y of [0.09, 0.75]) kit.box(1.56, 0.012, 0.012, glow(accent, 4), 0, y, 0.297, 0);
    const platters = [0.5, -0.5].map((x, n) => {
      kit.box(0.5, 0.075, 0.42, steel(), x, 0.89, 0, 0.014); kit.tube(0.17, 0.014, plain('#23252b', 0.3, 0.8), x + 0.045, 0.965, 0, 0.17, 48);
      const disc = new THREE.Mesh(new THREE.CylinderGeometry(0.16, 0.16, 0.006, 56), [plain('#0a0a0b', 0.3), label(n ? '#f2606c' : '#5aa7e8'), plain('#0a0a0b', 0.3)]); disc.position.set(x + 0.045, 0.984, 0); disc.receiveShadow = true; disc.userData.apart = true; kit.group.add(disc); kit.tube(0.004, 0.02, chrome(), x + 0.045, 0.984, 0);
      kit.tube(0.028, 0.035, plain('#1a1b20', 0.4, 0.5), x - 0.19, 0.965, 0.14); kit.tube(0.016, 0.03, chrome(), x - 0.19, 1.0, 0.14); kit.rod([x - 0.19, 1.018, 0.17], [x - 0.175, 1.015, -0.02], 0.0055, chrome()); kit.rod([x - 0.175, 1.015, -0.02], [x - 0.095, 0.995, -0.085], 0.0055, chrome()); kit.box(0.02, 0.014, 0.036, plain('#111', 0.4), x - 0.09, 0.985, -0.092, 0.003, 0, 0.9, 0);
      kit.tube(0.02, 0.012, chrome(), x + 0.2, 0.965, -0.17); kit.box(0.012, 0.006, 0.1, plain('#0d0d10', 0.6), x - 0.21, 0.965, -0.13, 0); kit.box(0.02, 0.012, 0.012, plain('#e8eaed', 0.4), x - 0.21, 0.967, -0.13, 0.003); return disc; });
    kit.box(0.34, 0.09, 0.42, black(), 0, 0.89, 0, 0.01); for (const [x, c] of [[0.115, '#5aa7e8'], [-0.115, '#f2606c']]) { for (let k = 0; k < 3; ++k) { kit.add(new THREE.CylinderGeometry(0.012, 0.014, 0.02, 16), k === 2 ? plain(c, 0.4) : plain('#d9dbe0', 0.35), x, 0.99, 0.15 - k * 0.055); kit.box(0.0025, 0.003, 0.012, plain('#16171b', 0.4), x, 1, 0.144 - k * 0.055, 0); } }
    for (const x of [0.05, -0.05]) { kit.box(0.006, 0.002, 0.11, plain('#050506', 0.7), x, 0.98, -0.05, 0); kit.box(0.026, 0.018, 0.014, plain('#eee', 0.4), x, 0.98, -0.02, 0.003); for (let i = 0; i < 6; ++i) kit.box(0.012, 0.003, 0.007, glow(i > 4 ? '#ff5a48' : i > 3 ? '#e7c65a' : '#63d6a2', 3), x, 0.98, 0.1 + i * 0.012, 0); } kit.box(0.13, 0.002, 0.006, plain('#050506', 0.7), 0, 0.98, -0.16, 0); kit.box(0.014, 0.02, 0.026, plain('#eee', 0.4), 0, 0.98, -0.16, 0.003);
    return { w: 1.72, d: 0.66, h: 1.02, platters };
  },
  coffee(kit) {
    kit.box(1.1, 0.86, 0.5, surface('walnut'), 0, 0, 0, 0.015); kit.box(1.14, 0.03, 0.54, plain('#d6d2ca', 0.25), 0, 0.86, 0, 0.008);
    kit.box(0.36, 0.34, 0.34, plain('#b9322c', 0.25, 0.3), -0.22, 0.89, -0.03, 0.03); kit.box(0.3, 0.02, 0.2, chrome(), -0.22, 0.92, 0.12, 0.005); kit.box(0.34, 0.1, 0.08, chrome(), -0.22, 1.09, 0.13, 0.02); kit.rod([-0.22, 1.09, 0.17], [-0.22, 1.07, 0.3], 0.012, rubber());
    for (let i = 0; i < 4; ++i) kit.add(lathe([[0, 0], [0.025, 0], [0.036, 0.075], [0.032, 0.075], [0.022, 0.006], [0, 0.006]], 20), plain(['#e9e6e0', '#7d6df0', '#e0a078', '#4a4d5a'][i], 0.35), 0.16 + (i % 2) * 0.1, 0.89, -0.08 + Math.floor(i / 2) * 0.11);
    return { w: 1.15, d: 0.55, h: 0.95 };
  },
  booth(kit, { accent }) {       // a vocal booth of 2.4 by 2.4, glass to the front with a doorway at its left
    const s = 2.4, h = 2.35, t = 0.09, frame = surface('walnut');
    kit.box(s, 0.05, s, surface('carpetFloor'), 0, 0, 0, 0); kit.box(s, 0.1, s, black(), 0, h, 0, 0.01);
    kit.box(s, h - 0.05, t, black(), 0, 0.05, -s / 2 + t / 2, 0); kit.box(t, h - 0.05, s, black(), s / 2 - t / 2, 0.05, 0, 0);
    kit.box(s - t, 1.8, 0.07, surface('foam'), -t / 2, 0.3, -s / 2 + t + 0.035, 0); kit.box(0.07, 1.8, s - t * 2, surface('foam'), s / 2 - t - 0.035, 0.3, 0, 0);
    for (const [x, z] of [[-s / 2 + 0.045, s / 2 - 0.045], [s / 2 - 0.045, s / 2 - 0.045], [-s / 2 + 0.045, -s / 2 + 0.045], [-0.35, s / 2 - 0.045]]) kit.box(0.09, h - 0.05, 0.09, frame, x, 0.05, z, 0.008);
    kit.box(s, 0.12, 0.09, frame, 0, h - 0.12, s / 2 - 0.045, 0.008); kit.box(0.09, 0.12, s, frame, -s / 2 + 0.045, h - 0.12, 0, 0.008);
    kit.box(1.45, 0.75, 0.07, frame, 0.42, 0.05, s / 2 - 0.045, 0.008); kit.box(0.07, 0.75, s - 0.18, frame, -s / 2 + 0.045, 0.05, 0, 0.008);
    kit.box(1.42, h - 0.92, 0.02, glass(), 0.42, 0.8, s / 2 - 0.045, 0); kit.box(0.02, h - 0.92, s - 0.18, glass(), -s / 2 + 0.045, 0.8, 0, 0);
    kit.box(s - 0.4, 0.015, 0.03, glow('#ffd9a8', 5), 0, h - 0.02, -s / 2 + 0.25, 0); kit.box(0.26, 0.09, 0.03, glow('#ff4242', 1.6), 0.42, h - 0.105, s / 2 + 0.005, 0.01);
    kit.box(0.02, 0.012, s - 0.3, glow(accent, 3), -s / 2 - 0.005, 0.81, 0, 0);
    const wall = (x, z, w, d) => [x - w / 2, z - d / 2, x + w / 2, z + d / 2];
    return { w: s, d: s, h, zone: 'booth', walls: [wall(0, -s / 2, s, 0.2), wall(s / 2, 0, 0.2, s), wall(-s / 2, 0, 0.12, s), wall(0.42, s / 2 - 0.04, 1.5, 0.12)], light: { colour: '#ffdcb0', power: 7, y: 2.0, reach: 3.4 } };
  },
  pinball: pinballMachine,
  whiteboard(kit) {
    const texture = picture('whiteboard', 1024, 640, (g, w, h) => {
      g.fillStyle = '#f5f6f8'; g.fillRect(0, 0, w, h); g.lineWidth = 4; g.font = '600 34px "Segoe Print", "Comic Sans MS", cursive';
      [['Hook first?', '#d1473f'], ['Drums too loud in verse 2', '#2c4a8f'], ['Double the ad-libs', '#2c4a8f'], ['Print stems Friday', '#23804f']].forEach(([line, c], i) => { g.fillStyle = c; g.fillText(line, 60 + i * 14, 100 + i * 92); });
      g.strokeStyle = '#2c4a8f'; g.beginPath(); for (let x = 0; x < 360; x += 4) g.lineTo(610 + x, 480 + Math.sin(x / 13) * 52 * Math.sin(x / 115)); g.stroke();
    });
    kit.box(1.7, 1.06, 0.03, steel(), 0, 1.0, 0, 0.006); kit.face(1.62, 0.99, printed(texture), 0, 1.53, 0.016);
    return { w: 1.7, d: 0.06, h: 0, wall: true };
  },
  officedesk(kit) {
    kit.box(1.5, 0.04, 0.7, surface('walnut'), 0, 0.72, 0, 0.01); kit.box(0.42, 0.68, 0.6, plain('#2b2d35', 0.5), -0.5, 0.03, 0, 0.01); for (let i = 0; i < 3; ++i) kit.box(0.38, 0.2, 0.012, plain('#363943', 0.45), -0.5, 0.06 + i * 0.215, 0.302, 0.004);
    for (const z of [-0.29, 0.29]) kit.box(0.04, 0.72, 0.04, dark(), 0.7, 0, z, 0.005);
    screenOnFoot(kit, 0.15, 0.905, -0.12, 0.62, 0.35, songScreen()); kit.box(0.34, 0.015, 0.12, plain('#d5d7dc', 0.5), 0.12, 0.76, 0.16, 0.005); kit.box(0.22, 0.012, 0.3, plain('#efece4', 0.8), -0.42, 0.76, 0.05, 0, 0, 0.2);
    kit.rod([-0.62, 0.76, -0.2], [-0.62, 1.1, -0.2], 0.008, dark()); kit.rod([-0.62, 1.1, -0.2], [-0.42, 1.2, -0.08], 0.008, dark()); kit.add(lathe([[0.015, 0.06], [0.055, 0], [0.05, 0], [0.01, 0.055]], 20), dark(), -0.4, 1.15, -0.07); kit.add(new THREE.SphereGeometry(0.02, 10, 8), glow('#ffdfae', 7), -0.4, 1.16, -0.07);
    return { w: 1.5, d: 0.75, h: 0.9 };
  },
};

function mergeAll(parts) {
  const flat = parts.map(p => p.index ? p.toNonIndexed() : p), count = flat.reduce((n, p) => n + p.attributes.position.count, 0), out = new THREE.BufferGeometry();
  for (const name of ['position', 'normal', 'uv']) { const size = name === 'uv' ? 2 : 3, all = new Float32Array(count * size); let at = 0; for (const p of flat) { all.set(p.attributes[name].array, at); at += p.attributes[name].array.length; } out.setAttribute(name, new THREE.BufferAttribute(all, size)); }
  return out;
}
export { mergeAll };

const meterStrip = () => picture('strip', 1024, 64, (g, w, h) => { const r = random(2); g.fillStyle = '#07080c'; g.fillRect(0, 0, w, h); for (let i = 0; i < 40; ++i) { const n = 4 + r() * 10; for (let k = 0; k < n; ++k) { g.fillStyle = k > 11 ? '#ff6b5b' : k > 9 ? '#ffd166' : '#4fd6a8'; g.fillRect(8 + i * 25.4 + (k % 2) * 0, h - 7 - k * 4.1, 17, 2.8); } } });
const needle = () => picture('needle', 192, 128, (g, w, h) => { g.fillStyle = '#ffe9b8'; g.fillRect(0, 0, w, h); g.strokeStyle = '#3a2a12'; g.lineWidth = 3; g.beginPath(); g.arc(w / 2, h * 1.05, 88, Math.PI * 1.22, Math.PI * 1.78); g.stroke(); g.strokeStyle = '#c03a2b'; g.beginPath(); g.moveTo(w / 2, h); g.lineTo(w * 0.62, 28); g.stroke(); });
export const idleScreen = () => picture('idle', 960, 540, (g, w, h) => {
  const wash = g.createLinearGradient(0, 0, w, h); wash.addColorStop(0, '#1a1440'); wash.addColorStop(0.5, '#3b1f63'); wash.addColorStop(1, '#0d3350'); g.fillStyle = wash; g.fillRect(0, 0, w, h);
  g.strokeStyle = 'rgba(255,255,255,.55)'; g.lineWidth = 3;
  for (let k = 0; k < 7; ++k) { g.globalAlpha = 0.15 + k * 0.1; g.beginPath(); for (let x = 0; x <= w; x += 6) g.lineTo(x, h / 2 + Math.sin(x / (70 + k * 12) + k * 0.7) * (30 + k * 13) * Math.sin(x / w * Math.PI)); g.stroke(); }
});

function cone(kit, x, y, z, radius) {
  kit.add(new THREE.TorusGeometry(radius, radius * 0.09, 12, 40), rubber(), x, y, z);
  kit.add(lathe([[0, -radius * 0.32], [radius * 0.3, -radius * 0.34], [radius * 0.94, 0]], 40), plain('#26272d', 0.6, 0.1, { side: THREE.DoubleSide }), x, y, z, Math.PI / 2);
  kit.add(new THREE.SphereGeometry(radius * 0.31, 20, 12, 0, Math.PI * 2, 0, Math.PI / 2), plain('#101116', 0.35), x, y, z - radius * 0.3, Math.PI / 2);
}
function dome(kit, x, y, z, radius) { kit.tube(radius * 2, 0.008, plain('#2a2c33', 0.4, 0.3), x, y, z, radius * 2, 32).rotation.x = Math.PI / 2; kit.add(new THREE.SphereGeometry(radius, 20, 12, 0, Math.PI * 2, 0, Math.PI / 2), plain('#b9bcc4', 0.25, 0.9), x, y, z + 0.004, Math.PI / 2); }
function nearSpeaker(kit, x, y, z, ry, accent) {
  const sub = new Kit();
  sub.box(0.21, 0.33, 0.24, black(), 0, 0, 0, 0.018); cone(sub, 0, 0.115, 0.122, 0.072); dome(sub, 0, 0.255, 0.12, 0.016); sub.box(0.02, 0.004, 0.003, glow(accent, 4), 0.07, 0.02, 0.121, 0);
  sub.group.position.set(x, y, z); sub.group.rotation.y = ry; kit.group.add(sub.group);
}
function keys(kit, w, x, y, z, count) {
  const size = w / count, white = [], blacks = [];
  for (let i = 0; i < count; ++i) { white.push(new THREE.BoxGeometry(size * 0.93, 0.012, 0.13).translate(x - w / 2 + (i + 0.5) * size, y, z)); if (![2, 6].includes(i % 7) && i < count - 1) blacks.push(new THREE.BoxGeometry(size * 0.52, 0.012, 0.08).translate(x - w / 2 + (i + 1) * size, y + 0.009, z - 0.025)); }
  kit.add(mergeAll(white), plain('#d2d0c9', 0.35), 0, 0, 0, 0, 0, 0, true); kit.add(mergeAll(blacks), plain('#0b0b0d', 0.35), 0, 0, 0, 0, 0, 0, true);
}
function keyboard(kit, w, x, y, z, accent) { kit.box(w, 0.055, 0.24, plain('#1c1e25', 0.5), x, y, z, 0.012); keys(kit, w - 0.06, x, y + 0.057, z + 0.045, 29); for (let i = 0; i < 8; ++i) kit.add(new THREE.CylinderGeometry(0.01, 0.012, 0.018, 12), i % 3 ? plain('#d8dbe2', 0.4) : plain(accent, 0.4), x - w / 2 + 0.08 + i * 0.055, y + 0.063, z - 0.075); }
function padBox(kit, x, y, z, accent) { kit.box(0.27, 0.045, 0.27, plain('#d6d3cb', 0.45), x, y, z, 0.012); for (let i = 0; i < 16; ++i) kit.box(0.049, 0.01, 0.049, i === 5 || i === 10 ? glow(accent, 1.8) : plain('#34363f', 0.8), x - 0.087 + (i % 4) * 0.058, y + 0.044, z - 0.06 + Math.floor(i / 4) * 0.055, 0.004); kit.face(0.12, 0.035, pictured(meterStrip(), 1.4), x - 0.04, y + 0.0456, z - 0.108, -Math.PI / 2); }
/** A guitar or a bass, standing upright with its strings to the front. Gives the length of its neck. */
export function guitarBody(sub, colour, isBass) {
  const body = new THREE.Shape();
  body.moveTo(0, -0.2); body.bezierCurveTo(0.2, -0.22, 0.2, -0.02, 0.125, 0.03); body.bezierCurveTo(0.09, 0.08, 0.15, 0.13, 0.155, 0.23); body.bezierCurveTo(0.13, 0.25, 0.08, 0.17, 0.035, 0.17); body.lineTo(-0.035, 0.17); body.bezierCurveTo(-0.08, 0.18, -0.13, 0.27, -0.16, 0.22); body.bezierCurveTo(-0.16, 0.12, -0.09, 0.08, -0.125, 0.02); body.bezierCurveTo(-0.2, -0.04, -0.2, -0.22, 0, -0.2);
  const neck = isBass ? 0.78 : 0.62;
  sub.add(new THREE.ExtrudeGeometry(body, { depth: 0.032, bevelEnabled: true, bevelSize: 0.009, bevelThickness: 0.009, bevelSegments: 3, curveSegments: 20 }), colour === 'gold' ? gold() : plain(colour, 0.15, 0.05), 0, 0.42, -0.016);
  sub.box(0.05, neck, 0.02, surface('oak'), 0, 0.52, 0.026, 0.006); sub.box(0.046, neck - 0.02, 0.006, surface('walnut'), 0, 0.53, 0.037, 0); sub.box(0.075, 0.16, 0.018, surface('oak'), 0.006, 0.51 + neck, 0.02, 0.006, -0.12);
  for (let i = 0; i < (isBass ? 4 : 6); ++i) sub.add(new THREE.CylinderGeometry(0.007, 0.007, 0.03, 8), chrome(), -0.04, 0.54 + neck + i * (isBass ? 0.036 : 0.024), 0.02, 0, 0, Math.PI / 2);
  for (let i = 0; i < (isBass ? 4 : 6); ++i) sub.box(0.0012, neck + 0.18, 0.0012, chrome(), (i - (isBass ? 1.5 : 2.5)) * (isBass ? 0.01 : 0.007), 0.36, 0.045, 0);
  for (const y of isBass ? [0.44] : [0.4, 0.46, 0.52]) sub.box(0.075, 0.024, 0.014, plain('#15151a', 0.4), 0, y, 0.026, 0.005); sub.box(0.08, 0.016, 0.014, chrome(), 0, 0.345, 0.027, 0.003);
  return neck;
}
function guitarOnStand(kit, colour, isBass) {
  const sub = new Kit(); guitarBody(sub, colour, isBass);
  sub.group.rotation.x = -0.16; sub.group.position.set(0, -0.02, 0.05); kit.group.add(sub.group);
  for (const x of [-0.13, 0.13]) kit.rod([x, 0, 0.15], [x * 0.3, 0.5, -0.03], 0.008, dark()); kit.rod([0, 0.62, -0.05], [0, 0, -0.17], 0.008, dark()); kit.rod([-0.1, 0.2, 0.11], [0.1, 0.2, 0.11], 0.008, dark());
}

/** Builds one thing. Gives its group and what the room needs to know about it. */
export function build(item, accent) {
  const kit = new Kit(), info = (models[item.k] ?? casinoModels[item.k] ?? earnedModels[item.k] ?? arcadeModels[item.k] ?? partyModels[item.k])(kit, { accent, c: item.c, t: item.t, f: item.f, stage: item.stage });
  kit.group.position.set(item.x, 0, item.z);
  kit.group.rotation.y = item.r;
  return { group: kit.group, info };
}
