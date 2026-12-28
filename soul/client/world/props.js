// The things in a room that aren't instruments or games: what each does, how it looks when it's on or off, and cups in people's hands.
import * as THREE from 'three';
import { plain } from './textures.js'; import { can, doubleCup, mixed, smoke } from '../street/goods.js';  import { glassOf } from '../street/pours.js';
const { sin, min, max, PI } = Math, V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z);

/** What can be used in a room by walking up to it. In a studio some things are the way to that studio's own pages. */
export const USES = {
  lamp: { reach: 0.5 }, neon: { reach: 0.8 }, tv: { reach: 1.15 }, coffee: { reach: 0.6 }, bar: { reach: 0.55 }, monitor: { reach: 0.5 }, amp: { reach: 0.55 }, shelf: { reach: 0.6 }, mic: { reach: 0.62 },
  console: { reach: 0.55 }, desk: { reach: 0.55 }, rack: { reach: 0.5 }, whiteboard: { reach: 0.9 }, officedesk: { reach: 0.55 }, pinball: { reach: 0.5 }, poster: { reach: 0.8 },
  lava: { reach: 0.5 }, halo: { reach: 0.8 }, disco: { reach: 0.9 }, boombox: { reach: 0.55 }, reel: { reach: 0.55 }, record: { reach: 0.8 }, trophy: { reach: 0.55 } };
/** What has a switch. */
export const SWITCHED = ['lamp', 'neon', 'lava', 'halo', 'disco'];
export const DRINK = { coffee: 'Coffee', cola: 'Cola', tea: 'Iced tea', ginger: 'Ginger ale', juice: 'Orange juice', water: 'Water' };

// On and off ------------------------------------------------------------------------------------------------------
const dark = m => m.isMeshBasicMaterial ? (dark[m.uuid] ??= Object.assign(m.clone(), { color: new THREE.Color(0.16, 0.16, 0.17), blending: THREE.NormalBlending, opacity: 0.6, userData: m.userData })) : m.side === THREE.DoubleSide ? plain('#8b7d63', 0.9, 0, { side: THREE.DoubleSide }) : plain('#4a443b', 0.6);
/** Switches one lamp or sign. */
export function lit(one, on) {
  if (one.isOn === on) return; one.isOn = on; if (one.light) { one.bright ??= one.light.intensity; one.light.intensity = on ? one.bright : 0; }
  one.group.traverse(o => { if (!o.isMesh) return; const m = o.userData.day ?? o.material; if (m.isMeshBasicMaterial && !m.map?.image) return; if (m.isMeshBasicMaterial && one.item.k !== 'neon') return; if (!m.isMeshBasicMaterial && !(m.emissive?.getHex() && m.emissiveIntensity > 0)) return; o.userData.day = m; o.material = on ? m : dark(m); });
}

// The television --------------------------------------------------------------------------------------------------
/** What a television shows by itself: a picture that moves with the music, what's on, or the time. Drawn a few times a second. */
export class Show {
  constructor(kind) { this.kind = kind; this.canvas = Object.assign(document.createElement('canvas'), { width: 640, height: 360 }); this.g = this.canvas.getContext('2d'); this.map = new THREE.CanvasTexture(this.canvas); this.map.colorSpace = THREE.SRGBColorSpace; this.material = new THREE.MeshStandardMaterial({ color: '#000', emissive: '#fff', emissiveMap: this.map, emissiveIntensity: 0.9, roughness: 0.25 }); this.material.userData = { metres: 1 }; this.last = 0; this.loud = 0; }
  draw(t, music, words) {
    if (t - this.last < (this.kind === 'waves' ? 0.05 : 0.25)) return; this.last = t; const { g } = this, w = 640, h = 360, font = (weight, size) => { g.font = `${weight} ${size}px Inter, "Segoe UI", system-ui, sans-serif`; }; this.loud += (min(1, music * 5) - this.loud) * 0.4; g.globalAlpha = 1; g.textAlign = 'center'; g.textBaseline = 'middle';
    if (this.kind === 'waves') {
      const back = g.createLinearGradient(0, 0, w, h); back.addColorStop(0, '#12151b'); back.addColorStop(1, '#2a1118'); g.fillStyle = back; g.fillRect(0, 0, w, h);
      for (let k = 0; k < 9; ++k) { g.beginPath(); g.globalAlpha = 0.16 + k * 0.09; g.lineWidth = 2 + (k === 8 ? 1.5 : 0); g.strokeStyle = k % 3 === 2 ? '#d93848' : k % 3 ? '#8fb4d2' : '#f1eef0'; for (let x = 0; x <= w; x += 8) { const far = sin(x / w * PI); g.lineTo(x, h / 2 + sin(x / (46 + k * 9) + t * (0.7 + k * 0.12)) * far * (14 + this.loud * 110) * (0.4 + k / 11) + sin(x / 23 - t * 2.1 + k) * far * this.loud * 26); } g.stroke(); }
    } else if (this.kind === 'off') { g.fillStyle = '#050608'; g.fillRect(0, 0, w, h); }
    else {
      g.fillStyle = '#14171c'; g.fillRect(0, 0, w, h); g.fillStyle = '#d93848'; g.fillRect(0, h - 5, w, 5);
      if (this.kind === 'clock') { const now = new Date(); font(600, 128); g.fillStyle = '#f3f4f6'; g.fillText(now.toLocaleTimeString([], { hour: 'numeric', minute: '2-digit' }), w / 2, h / 2 - 16); font(400, 26); g.fillStyle = '#9aa7b3'; g.fillText(now.toLocaleDateString([], { weekday: 'long', month: 'long', day: 'numeric' }), w / 2, h / 2 + 76); }
      else { const [name, more] = words ?? ['Nothing’s playing', 'Put something on']; font(400, 22); g.fillStyle = '#9aa7b3'; g.fillText(words ? 'NOW PLAYING' : '', w / 2, 92); let size = 54; do { font(650, size); size -= 2; } while (g.measureText(name).width > w - 70 && size > 20); g.fillStyle = '#f3f4f6'; g.fillText(name, w / 2, h / 2 - 8); font(400, 26); g.fillStyle = '#c4ccd4'; g.fillText(more ?? '', w / 2, h / 2 + 46); for (let i = 0; i < 34; ++i) { const up = 5 + (0.5 + 0.5 * sin(t * 5.3 + i * 1.7)) * (0.3 + 0.7 * sin(i * 0.9 + t * 2.2) ** 2) * this.loud * 62; g.fillStyle = '#d93848'; g.globalAlpha = 0.85; g.fillRect(w / 2 - 170 + i * 10, h - 30 - up, 6, up); } }
    }
    g.globalAlpha = 1; this.map.needsUpdate = true;
  }
  dispose() { this.map.dispose(); this.material.dispose(); }
}

// Something to drink ----------------------------------------------------------------------------------------------
const POUR = { cola: '#2a120a', tea: '#a4541a', ginger: '#d9ab4a', juice: '#ef8a1d', water: '#bfdcea' };
const clear = () => plain('#dceaf2', 0.06, 0, { transparent: true, opacity: 0.24, depthWrite: false });
/** A mug, or a glass with ice and a straw. Its middle is where the fingers go. */
export function cup(what) {
  const [of, one, soda] = what.split(':'); if (of === 'pour') return glassOf(one); if (of === 'soda') return can(one); if (of === 'street') return one === 'cup' ? doubleCup().drink(mixed(soda, 0.55), 0.6) : smoke(one).roll(1).fillTo(1).light(true);
  const g = new THREE.Group(), add = (geometry, material, x = 0, y = 0, z = 0, rx = 0, rz = 0) => { const m = new THREE.Mesh(geometry, material); m.position.set(x, y, z); m.rotation.set(rx, 0, rz); m.castShadow = !material.transparent; g.add(m); return m; }, turn = (points, material) => add(new THREE.LatheGeometry(points.map(p => new THREE.Vector2(...p)), 28), material);
  if (what === 'coffee') { const mug = plain('#e9e4da', 0.35, 0, { side: THREE.DoubleSide }); turn([[0, -0.045], [0.034, -0.045], [0.038, -0.04], [0.04, 0.05], [0.036, 0.05], [0.034, -0.036], [0, -0.036]], mug); add(new THREE.CylinderGeometry(0.0355, 0.0355, 0.002, 28), plain('#2c1509', 0.15), 0, 0.036); add(new THREE.TorusGeometry(0.024, 0.0055, 10, 22, PI), mug, -0.038, 0.002, 0, 0, PI / 2); add(new THREE.CylinderGeometry(0.0408, 0.0398, 0.012, 28, 1, true), plain('#d93848', 0.4), 0, 0.018); }
  else { turn([[0, -0.06], [0.029, -0.06], [0.036, 0.068], [0.034, 0.068], [0.0275, -0.052], [0, -0.052]], clear()); add(new THREE.CylinderGeometry(0.0325, 0.0275, 0.098, 26), plain(POUR[what] ?? POUR.water, 0.08, 0, what === 'water' ? { transparent: true, opacity: 0.4 } : what === 'cola' ? {} : { transparent: true, opacity: 0.86 }), 0, -0.002); for (const [x, y, z, r] of [[0.012, 0.043, 0.008, 0.4], [-0.012, 0.046, -0.007, 1.1], [0.004, 0.049, -0.014, 2]]) add(new THREE.BoxGeometry(0.017, 0.017, 0.017), plain('#eef7fb', 0.08, 0, { transparent: true, opacity: 0.55 }), x, y, z, r, r * 0.6); add(new THREE.CylinderGeometry(0.0032, 0.0032, 0.17, 8), plain(what === 'water' ? '#8fb4d2' : '#d93848', 0.5), 0.012, 0.045, 0, 0, -0.17); }
  return g;
}
/** Holds a cup in the right hand and drinks from it now and then, sitting, standing or walking. */
export class Drink {
  constructor(avatar, what) { this.avatar = avatar; this.what = what; this.mesh = cup(what); avatar.group.add(this.mesh); this.t = 0; this.next = 4 + Math.random() * 5; this.sip = 0; this.at = V(); this.goal = V(); }
  get busy() { return this.avatar.pose === 0 || this.avatar.pose === 1 || this.avatar.pose === 2; }
  update(dt) {
    const { avatar: { character: c, group }, mesh } = this; this.shown = this.busy; mesh.visible = this.shown; if (!this.shown) { if (this.held) { c.reach('R', null, 0); this.held = false; } return; }
    this.t += dt; if (this.t > this.next) { this.t = -2.6; this.next = 9 + Math.random() * 9; } const s = this.t < 0 ? sin(min(1, max(0, (-this.t) / 2.6)) * PI) : 0, up = min(1, s * 1.7); this.up = up; group.updateMatrixWorld(true);
    // By the chest, and to the lips.
    const k = c.scale, chest = group.worldToLocal(c.bone('chest').getWorldPosition(V())), head = group.worldToLocal(c.bone('head').getWorldPosition(V())), low = chest.add(V(-0.17 * k, 0.02 * k, 0.27 * k)), high = head.add(V(-0.045 * k, 0.0 * k, 0.2 * k)); this.goal.lerpVectors(low, high, up);
    if (!this.held) this.at.copy(this.goal); this.at.lerp(this.goal, 1 - Math.exp(-dt * 14)); c.reach('R', group.localToWorld(this.at.clone().add(V(-0.045, -0.02, -0.055))), 1); this.held = true;
  }
  after() { if (!this.shown) return; const { avatar: { character: c, group }, mesh } = this; group.updateMatrixWorld(true); const palm = group.worldToLocal(c.bone('handR').localToWorld(V(-0.06, -0.015, 0.02))); mesh.position.copy(palm).add(V(0.03, 0.015, 0.035)); mesh.rotation.set(-0.75 * this.up, 0, 0.05); }
  dispose() { this.avatar.character.reach('R', null, 0); this.mesh.removeFromParent(); this.mesh.traverse(o => o.geometry?.dispose()); }
}
