// The things that come with making music (see REWARDS in server/layout.mjs). Built like everything else in a room; `move` runs every frame.
import * as THREE from 'three';
import { surface, plain, glow, picture } from './textures.js';
const { sin, cos, min, max, abs, PI } = Math;

export const gold = () => plain('#e0ac3c', 0.24, 1, { emissive: '#6b4a10', emissiveIntensity: 0.5 }), platinum = () => plain('#d3d8df', 0.22, 1, { emissive: '#4a4e55', emissiveIntensity: 0.5 });
const dark = () => plain('#121317', 0.45, 0.3), chrome = () => plain('#c9ccd2', 0.18, 1);
const lathe = (points, sides = 48) => new THREE.LatheGeometry(points.map(p => new THREE.Vector2(...p)), sides), apart = m => { m.userData.apart = true; return m; };
const plates = new Map(), plate = (key, words, back, ink, small) => {
  if (!plates.has(key)) { const m = new THREE.MeshStandardMaterial({ map: picture(key, 512, 128, (g, w, h) => { g.fillStyle = back; g.fillRect(0, 0, w, h); g.fillStyle = ink; g.textAlign = 'center'; g.textBaseline = 'middle'; g.font = '700 52px Georgia, serif'; g.fillText(words, w / 2, small ? 48 : 66); if (small) { g.font = '400 30px Georgia, serif'; g.fillText(small, w / 2, 96); } }), roughness: 0.35, metalness: 0.5 }); m.userData.metres = 1; plates.set(key, m); }
  return plates.get(key);
};

export const earnedModels = {
  lava(kit) {
    // Wax that rises and sinks in lit water, on a polished foot.
    kit.add(lathe([[0, 0], [0.13, 0], [0.135, 0.02], [0.075, 0.24], [0.105, 0.42], [0.1, 0.43], [0, 0.43]]), plain('#b9bcc4', 0.2, 1)); kit.add(lathe([[0, 0], [0.062, 0], [0.05, 0.13], [0, 0.135]]), plain('#b9bcc4', 0.2, 1), 0, 1.02, 0);
    kit.add(lathe([[0.1, 0.43], [0.118, 0.52], [0.062, 1.02]]), plain('#ff7a3c', 0.05, 0, { transparent: true, opacity: 0.32, emissive: '#ff4a1c', emissiveIntensity: 0.55, depthWrite: false }));
    kit.add(new THREE.SphereGeometry(0.085, 24, 12), glow('#ff5a2a', 2.6), 0, 0.46, 0).scale.y = 0.6;
    const wax = [0.052, 0.04, 0.046, 0.03, 0.036].map((r, i) => { const m = apart(kit.add(new THREE.SphereGeometry(r, 24, 18), glow('#ff5a2a', 2.6), 0, 0.6, 0)); m.castShadow = false; m.userData.i = i; return m; });
    return { w: 0.3, d: 0.3, h: 1.15, light: { colour: '#ff6a35', power: 3.4, y: 0.8, reach: 3.6 }, move: t => { for (const m of wax) { const i = m.userData.i, k = 0.5 + 0.5 * sin(t * (0.21 + i * 0.043) + i * 2.3), y = 0.5 + k * 0.45, room = 0.105 - (y - 0.52) * 0.1; m.position.set(sin(t * 0.17 + i * 1.9) * room * 0.3, y, cos(t * 0.13 + i * 2.7) * room * 0.3); const pull = abs(cos(t * (0.21 + i * 0.043) + i * 2.3)); m.scale.set(1 - pull * 0.16, 1 + pull * 0.38, 1 - pull * 0.16); } } };
  },
  record(kit, { f }) {
    // A record in a frame, for a track that people came to hear.
    const metal = f === 'platinum' ? platinum() : gold(), bright = f === 'platinum' ? '#dfe4ea' : '#e9bf5c';
    kit.box(0.66, 0.84, 0.035, plain('#17110d', 0.35), 0, 1.3, 0, 0.008); kit.box(0.6, 0.78, 0.004, plain('#23252b', 0.95), 0, 1.33, 0.018, 0); for (const [w, h, x, y] of [[0.62, 0.008, 0, 1.322], [0.62, 0.008, 0, 2.11], [0.008, 0.796, -0.306, 1.322], [0.008, 0.796, 0.306, 1.322]]) kit.box(w, h, 0.012, metal, x, y, 0.019, 0);
    kit.add(new THREE.CylinderGeometry(0.235, 0.235, 0.006, 72), metal, 0, 1.8, 0.026, PI / 2); for (let r = 0.09; r < 0.23; r += 0.011) kit.add(new THREE.TorusGeometry(r, 0.0011, 6, 72), metal, 0, 1.8, 0.0295); kit.add(new THREE.CylinderGeometry(0.075, 0.075, 0.003, 48), plain('#d93848', 0.5), 0, 1.8, 0.031, PI / 2); kit.add(new THREE.CylinderGeometry(0.008, 0.008, 0.004, 20), dark(), 0, 1.8, 0.0325, PI / 2);
    kit.face(0.3, 0.075, plate(`plate ${f}`, f === 'platinum' ? 'PLATINUM' : 'GOLD', bright, '#1c1509', 'for a record people came to hear'), 0, 1.43, 0.0225);
    return { w: 0.66, d: 0.08, h: 0, wall: true };
  },
  trophy(kit) {
    kit.box(0.46, 0.86, 0.46, surface('walnut'), 0, 0, 0, 0.012); kit.box(0.5, 0.035, 0.5, plain('#17181c', 0.15, 0.2), 0, 0.86, 0, 0.008); kit.box(0.2, 0.09, 0.2, plain('#0d0d10', 0.12, 0.1), 0, 0.895, 0, 0.008); kit.face(0.17, 0.0425, plate('plate cup', 'BEAT BATTLE', '#e0b24a', '#1c1509', 'winner'), 0, 0.94, 0.1012);
    kit.add(lathe([[0, 0], [0.075, 0], [0.078, 0.012], [0.03, 0.035], [0.02, 0.07], [0.034, 0.09], [0.02, 0.11], [0.05, 0.15], [0.1, 0.21], [0.128, 0.31], [0.138, 0.4], [0.146, 0.405], [0.144, 0.41], [0.13, 0.405], [0.118, 0.31], [0.09, 0.22], [0, 0.18]], 64), plain('#e0ac3c', 0.2, 1, { side: THREE.DoubleSide }), 0, 0.985, 0);
    for (const s of [-1, 1]) { const m = kit.add(new THREE.TorusGeometry(0.075, 0.0095, 12, 36, PI * 1.15), gold(), s * 0.118, 1.28, 0); m.rotation.z = s > 0 ? -PI / 2 - 0.25 : PI / 2 - 0.2; }
    return { w: 0.5, d: 0.5, h: 1.4 };
  },
  boombox(kit) {
    // On a milk crate. The speakers move with the music.
    const crate = plain('#b3262f', 0.55), silver = plain('#b7bbc2', 0.28, 0.75), black = plain('#141519', 0.5, 0.2); for (const y of [0, 0.1, 0.2, 0.3]) { for (const z of [-0.165, 0.165]) kit.box(0.4, 0.045, 0.016, crate, 0, y, z, 0.004); for (const x of [-0.192, 0.192]) kit.box(0.016, 0.045, 0.33, crate, x, y, 0, 0.004); } for (const x of [-0.19, -0.065, 0.065, 0.19]) for (const z of [-0.165, 0.165]) kit.box(0.02, 0.345, 0.02, crate, x, 0, z, 0.004); for (const x of [-0.192, 0.192]) kit.box(0.02, 0.345, 0.02, crate, x, 0, 0, 0.004); kit.box(0.38, 0.012, 0.32, crate, 0, 0.332, 0, 0);
    const y = 0.35; kit.box(0.68, 0.3, 0.15, silver, 0, y, 0, 0.022); kit.box(0.655, 0.2, 0.01, black, 0, y + 0.02, 0.0725, 0.004); kit.box(0.63, 0.05, 0.006, plain('#23252b', 0.4, 0.3), 0, y + 0.232, 0.0755, 0.002);
    const cones = [-0.215, 0.215].map(x => { kit.add(new THREE.TorusGeometry(0.09, 0.0065, 12, 48), chrome(), x, y + 0.12, 0.079); const m = apart(kit.add(lathe([[0, 0], [0.028, 0.004], [0.032, -0.012], [0.082, 0.004], [0.088, 0]]), plain('#26272d', 0.6, 0.1, { side: THREE.DoubleSide }), x, y + 0.12, 0.078, PI / 2)); return m; });
    kit.box(0.17, 0.115, 0.01, plain('#2d3038', 0.15, 0.2), 0, y + 0.05, 0.0785, 0.004); for (const x of [-0.035, 0.035]) kit.add(new THREE.CylinderGeometry(0.016, 0.016, 0.004, 20), plain('#d8dadf', 0.4), x, y + 0.112, 0.0845, PI / 2); kit.box(0.1, 0.028, 0.002, plain('#e8e2cf', 0.7), 0, y + 0.062, 0.083, 0); for (let i = 0; i < 6; ++i) kit.box(0.024, 0.014, 0.012, i === 5 ? plain('#d93848', 0.4) : chrome(), -0.075 + i * 0.03, y + 0.178, 0.078, 0.002);
    for (const x of [-0.27, -0.225, 0.225, 0.27]) kit.add(new THREE.CylinderGeometry(0.014, 0.016, 0.016, 24), chrome(), x, y + 0.257, 0.082, PI / 2); const lamps = [...Array(8).keys()].map(i => { const m = apart(kit.box(0.014, 0.012, 0.004, glow(i > 5 ? '#ff5a48' : i > 3 ? '#e7c65a' : '#63d6a2', 3), -0.105 + i * 0.03, y + 0.25, 0.0785, 0)); m.castShadow = false; return m; });
    for (const x of [-0.26, 0.26]) kit.rod([x, y + 0.29, 0], [x, y + 0.37, 0], 0.009, chrome()); kit.rod([-0.268, y + 0.372, 0], [0.268, y + 0.372, 0], 0.013, black); kit.rod([0.3, y + 0.29, -0.05], [0.42, y + 0.72, -0.09], 0.0028, chrome());
    return { w: 0.7, d: 0.36, h: 0.75, move: (t, level) => { const hit = min(1, level * 6); for (const m of cones) m.position.z = 0.078 + sin(t * 63) * 0.004 * hit; lamps.forEach((m, i) => { m.visible = hit * (0.8 + 0.2 * sin(t * 9 + i)) * 8 > i; }); } };
  },
  reel(kit) {
    // A tape machine in a rolling cabinet. The reels turn while there's sound or a take running.
    const wood = surface('walnut'), face = plain('#9ea2a9', 0.3, 0.85), black = plain('#15161a', 0.45, 0.3); kit.box(0.7, 1.02, 0.46, wood, 0, 0.07, 0, 0.012); for (const x of [-0.3, 0.3]) for (const z of [-0.18, 0.18]) kit.add(new THREE.SphereGeometry(0.036, 16, 12), dark(), x, 0.036, z); kit.box(0.63, 0.44, 0.012, black, 0, 0.13, 0.226, 0.003);
    for (let i = 0; i < 2; ++i) { const x = i ? 0.155 : -0.155; kit.box(0.26, 0.15, 0.006, face, x, 0.36, 0.232, 0.002); kit.box(0.15, 0.09, 0.003, plain('#ffe9b8', 0.6, 0, { emissive: '#ffcf80', emissiveIntensity: 0.7 }), x, 0.4, 0.236, 0); for (let k = 0; k < 3; ++k) kit.add(new THREE.CylinderGeometry(0.017, 0.02, 0.02, 24), k === 2 ? plain('#d93848', 0.4) : chrome(), x - 0.07 + k * 0.07, 0.235, 0.242, PI / 2); }
    const needles = [-0.155, 0.155].map(x => { const g = apart(new THREE.Mesh(new THREE.BoxGeometry(0.0022, 0.07, 0.001).translate(0, 0.035, 0), plain('#1a1208', 0.6))); g.position.set(x, 0.408, 0.2385); kit.group.add(g); return g; });
    // The deck leans back, facing whoever stands at it.
    const deck = new THREE.Group(); deck.position.set(0, 1.09, -0.02); deck.rotation.x = -0.96; kit.group.add(deck); const on = (geometry, material, x, y, z, rx = 0, rz = 0) => { const m = new THREE.Mesh(geometry, material); m.position.set(x, y, z); m.rotation.set(rx, 0, rz); m.castShadow = m.receiveShadow = true; deck.add(m); return m; };
    on(new THREE.BoxGeometry(0.68, 0.5, 0.04), face, 0, 0.2, 0); on(new THREE.BoxGeometry(0.22, 0.09, 0.05), black, 0, 0.02, 0.03); for (const x of [-0.13, 0.13]) on(new THREE.CylinderGeometry(0.016, 0.016, 0.045, 20), chrome(), x, 0.07, 0.04, PI / 2); for (let i = 0; i < 5; ++i) on(new THREE.BoxGeometry(0.028, 0.018, 0.012), i === 4 ? plain('#d93848', 0.4) : chrome(), 0.17 + i * 0.034, -0.02, 0.026);
    const reels = [-0.165, 0.165].map((x, i) => { const g = apart(new THREE.Group()); g.position.set(x, 0.285, 0.045); deck.add(g); const put = (geometry, material, px = 0, py = 0, pz = 0, rz = 0) => { const m = apart(new THREE.Mesh(geometry, material)); m.position.set(px, py, pz); m.rotation.set(PI / 2, 0, 0); if (rz !== null) m.rotation.z = rz; g.add(m); return m; }; put(new THREE.CylinderGeometry(i ? 0.085 : 0.115, i ? 0.085 : 0.115, 0.012, 48), plain('#3a2116', 0.35, 0.1)); const rim = put(new THREE.TorusGeometry(0.135, 0.007, 10, 56), platinum()); rim.rotation.x = 0; put(new THREE.CylinderGeometry(0.034, 0.034, 0.026, 32), platinum()); for (let k = 0; k < 3; ++k) { const s = put(new THREE.BoxGeometry(0.034, 0.112, 0.004), platinum(), cos(k * 2.0944) * 0.08, sin(k * 2.0944) * 0.08, 0.009); s.rotation.set(0, 0, k * 2.0944 + PI / 2); } return g; });
    return { w: 0.72, d: 0.5, h: 1.2, move: (t, level, dt = 0.016) => { const runs = level > 0.002; if (runs) reels.forEach((g, i) => { g.rotation.z -= dt * (i ? 2.6 : 2.1); }); needles.forEach((g, i) => { const to = 0.72 - min(1, level * 7) * (1.25 + 0.12 * sin(t * 11 + i)); g.rotation.z += (to - g.rotation.z) * min(1, dt * 11); }); } };
  },
  halo(kit, { accent, c }) {
    const m = plain('#fff', 0.4, 0, { emissive: c ?? accent, emissiveIntensity: 5.5 }); kit.add(new THREE.TorusGeometry(0.52, 0.03, 14, 96), dark(), 0, 1.75, 0.03); kit.add(new THREE.TorusGeometry(0.52, 0.016, 14, 96), m, 0, 1.75, 0.055); for (const a of [0.8, 2.35, 3.93, 5.5]) kit.add(new THREE.CylinderGeometry(0.012, 0.012, 0.05, 12), dark(), cos(a) * 0.52, 1.75 + sin(a) * 0.52, 0.01, PI / 2);
    return { w: 1.1, d: 0.09, h: 0, wall: true, light: { colour: c ?? accent, power: 5, y: 1.75, z: 0.45, reach: 4.5 } };
  },
  disco(kit) {
    // It hangs from the ceiling, turns, and throws its light over the walls.
    const R = 0.24, y = 2.3, ball = apart(new THREE.Group()); ball.position.y = y; kit.group.add(ball); const g = new THREE.SphereGeometry(R, 36, 20).toNonIndexed(); g.computeVertexNormals(); const tiles = apart(new THREE.Mesh(g, plain('#eef2f7', 0.07, 1, { flatShading: true }))); tiles.castShadow = true; ball.add(tiles); const lines = apart(new THREE.LineSegments(new THREE.EdgesGeometry(new THREE.SphereGeometry(R * 1.002, 36, 20), 1), new THREE.LineBasicMaterial({ color: '#30343c' }))); ball.add(lines);
    kit.tube(0.045, 0.05, chrome(), 0, y + R - 0.012, 0, 0.02);
    const COUNT = 64, spots = new THREE.InstancedMesh(new THREE.PlaneGeometry(0.15, 0.15), new THREE.MeshBasicMaterial({ map: picture('fleck', 64, 64, (g, w) => { const soft = g.createRadialGradient(w / 2, w / 2, w * 0.2, w / 2, w / 2, w / 2); soft.addColorStop(0, '#fff'); soft.addColorStop(1, '#000'); g.fillStyle = soft; g.fillRect(0, 0, w, w); }), transparent: true, opacity: 0.4, depthWrite: false, blending: THREE.AdditiveBlending, toneMapped: false }), COUNT); spots.frustumCulled = false; apart(spots); spots.userData.clear = true; const tint = new THREE.Color(); for (let i = 0; i < COUNT; ++i) spots.setColorAt(i, tint.set(['#ffffff', '#ffd9a8', '#ff9aa6', '#a9d4ff'][i % 4]));
    const at = new THREE.Vector3(), way = new THREE.Vector3(), q = new THREE.Quaternion(), size = new THREE.Vector3(), out = new THREE.Vector3(), Z = new THREE.Vector3(0, 0, 1), one = new THREE.Matrix4();
    return { w: 0.5, d: 0.5, h: 0, hang: true, light: { colour: '#fff1dc', power: 3, y: y - 0.45, reach: 5 }, ball,
      /** Told once where it hangs. */
      hung(room, item) { const h = room.size?.h ?? 3; kit.rod([0, y + R, 0], [0, h, 0], 0.005, dark()); this.box = { x: item.x, z: item.z, w: room.size.w, d: room.size.d, h }; room.group.add(spots); },
      move(t, level, dt, people, isOn = true) {
        spots.visible = isOn && !!this.box; if (!isOn) return; ball.rotation.y = t * 0.35; if (!this.box) return; const { x, z, w, d, h } = this.box;
        for (let i = 0; i < COUNT; ++i) { const up = 1 - 2 * (i + 0.5) / COUNT, a = i * 2.39996 + t * 0.35, flat = Math.sqrt(1 - up * up); way.set(cos(a) * flat, up * 0.8, sin(a) * flat); let far = Infinity; const hit = (o, v, lo, hi, nx, ny, nz) => { if (abs(v) < 1e-5) return; const k = ((v > 0 ? hi : lo) - o) / v; if (k > 0 && k < far) { far = k; const s = v > 0 ? -1 : 1; out.set(nx * s, ny * s, nz * s); } }; hit(x, way.x, -w, w, 1, 0, 0); hit(y, way.y, 0, h, 0, 1, 0); hit(z, way.z, -d, d, 0, 0, 1);
          at.set(x + way.x * far, y + way.y * far, z + way.z * far).addScaledVector(out, 0.018); q.setFromUnitVectors(Z, out); const s = min(2.2, 0.55 + far * 0.28) * (1 + min(0.6, level * 3)); size.set(s, s, 1); spots.setMatrixAt(i, one.compose(at, q, size)); }
        spots.instanceMatrix.needsUpdate = true;
      } };
  },
};
