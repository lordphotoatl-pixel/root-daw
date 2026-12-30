// The rooms: a studio from its owner's plan, and the three places that belong to everyone.
import * as THREE from 'three';
import { Kit, build, wrap, mergeAll } from './models.js';
import { PLAYABLE } from './playing.js';
import { USES } from './props.js';
import { surface, plain, glow, glass, picture, contact, skyline, random } from './textures.js';
import { STREET } from './look/street.js';
import { dressBeats, dressArcade, dressClub, dressLounge } from './look/rooms.js';
import { putMachine } from '../street/rooms.js'; import { tend } from '../street/bartender.js';

export const HALF = { small: [4, 3.5], medium: [5.5, 4.5], large: [7.5, 6] };
const MOODS = {
  overcast: { ambient: 0.3, sky: '#c3d2de', key: '#ffe8d0', power: 17, window: 0.95, exposure: 1.02, strip: 1.9 },
  day: { ambient: 0.55, sky: '#dcebf5', key: '#fff3e0', power: 26, window: 1.25, exposure: 0.95, strip: 0.8 }, golden: { ambient: 0.3, sky: '#ffd9b5', key: '#ffe0c2', power: 20, window: 1.1, exposure: 0.9, strip: 1.6 },
  night: { ambient: 0.2, sky: '#8fa6e8', key: '#ffdcb5', power: 17, window: 1.1, exposure: 1.12, strip: 2.2 }, neon: { ambient: 0.16, sky: '#a884ff', key: '#cdb8ff', power: 9, window: 1.2, exposure: 1.2, strip: 4 },
  focus: { ambient: 0.14, sky: '#9fb0d8', key: '#ffe6c8', power: 15, window: 0.6, exposure: 1.05, strip: 1.1 } };

/** What the world needs to know about a room. */
export class Room {
  constructor(kind) {
    this.kind = kind; this.group = new THREE.Group(); this.fixed = new Kit(); this.items = []; this.walls = []; this.seats = []; this.lights = []; this.doors = []; this.screens = []; this.zones = []; this.moving = []; this.things = []; this.spawn = { x: 0, z: 2, a: Math.PI };
    this.group.add(this.fixed.group);
  }
  light(colour, power, x, y, z, reach = 8) { const l = new THREE.PointLight(colour, power, reach, 1.9); l.position.set(x, y, z); l.userData.power = power; this.group.add(l); this.lights.push(l); return l; }
  spot(colour, power, x, y, z, tx, tz, angle = 0.75, shadow = false) {
    const l = new THREE.SpotLight(colour, power, 14, angle, 0.75, 1.7);
    l.position.set(x, y, z); l.target.position.set(tx, 0, tz);
    l.userData.wantsShadow = shadow;
    if (shadow) { l.shadow.mapSize.set(2048, 2048); l.shadow.bias = -0.0004; l.shadow.normalBias = 0.025; l.shadow.radius = 1.4; l.shadow.camera.near = 0.3; }
    this.group.add(l, l.target); this.lights.push(l);
    return l;
  }
  put(item, accent) {
    if (item.k === 'turntable' && this.size) { const back = 0.95, bx = item.x - Math.sin(item.r) * back, bz = item.z - Math.cos(item.r) * back; if (Math.abs(bx) > this.size.w || Math.abs(bz) > this.size.d) item = { ...item, flip: true }; }
    const { group, info } = build(item, accent), c = Math.cos(item.r), s = Math.sin(item.r), place = (x, z) => [item.x + x * c + z * s, item.z - x * s + z * c];
    this.group.add(group);
    const [w, d] = [info.w / 2, info.d / 2], corners = [[-w, -d], [w, -d], [w, d], [-w, d]].map(p => place(...p));
    const box = [Math.min(...corners.map(p => p[0])), Math.min(...corners.map(p => p[1])), Math.max(...corners.map(p => p[0])), Math.max(...corners.map(p => p[1]))];
    const one = { item, group, info, box }; info.hung?.(this, item); if (info.move) this.moving.push((t, level, dt, people) => info.move(t, level, dt, people, one.isOn !== false)); if (item.y) group.position.y = item.y; if (PLAYABLE[item.k]) this.things.push({ thing: item.k, item, box, words: PLAYABLE[item.k].words, reach: item.reach, colour: '#d93848' });
    if (USES[item.k] && !item.still && !(item.k === 'poster' && STREET[item.t])) {   // a painting is only to look at, and often hangs over something to use
      const n = (this.counts ??= {})[item.k] = (this.counts[item.k] ?? -1) + 1; one.key = `${item.k}:${n}`; this.things.push({ thing: item.k, use: true, key: one.key, item, box, words: '', reach: item.reach ?? USES[item.k].reach, colour: '#d93848' }); }
    for (const [x, y, z, a] of info.seats ?? []) { const [sx, sz] = place(x, z); this.seats.push({ x: sx, y, z: sz, a: item.r + a, desk: item.k === 'stool', side: item.k === 'stool' }); }
    if (info.walls) for (const [x0, z0, x1, z1] of info.walls) { const q = [[x0, z0], [x1, z0], [x1, z1], [x0, z1]].map(p => place(...p)); this.walls.push([Math.min(...q.map(p => p[0])), Math.min(...q.map(p => p[1])), Math.max(...q.map(p => p[0])), Math.max(...q.map(p => p[1]))]); }
    else if (!info.flat && !info.wall && !info.hang && item.k !== 'stool') this.walls.push(box);
    if (info.zone) this.zones.push({ name: info.zone, box });
    if (info.screen) this.screens.push({ mesh: info.screen, item });
    if (info.light) { const [x, z] = place(0, info.light.z ?? 0); one.light = this.light(info.light.colour, info.light.power, x, info.light.y, z, info.light.reach); one.light.userData.near = true; if (item.k === 'neon') one.light.userData.soft = true, one.light.intensity *= 0.6; }
    if (!info.wall && !info.flat && !info.hang) {
      const m = shadowPatch(info.w * 1.45, info.d * 1.5); m.position.y = 0.0145; group.add(m);
    }
    this.items.push(one);
    return one;
  }
  /** Joins everything that stands still into as few pieces as there are surfaces. Tables somebody can sit at stay apart, so they can be cleared. */
  settle() { for (const one of this.items) if (['poker', 'blackjack', 'cardtable', 'casinotable', 'guitar', 'bass', 'lamp', 'neon', 'lava', 'halo', 'disco', 'pinball'].includes(one.item.k)) { this.join(one.group); one.group.traverse(o => { if (o.isMesh) o.userData.apart = true; }); } if (this.extra) { this.join(this.extra); this.extra.traverse(o => { if (o.isMesh) o.userData.apart = true; }); } this.whole = this.join(this.group); }
  join(root) {
    this.group.updateMatrixWorld(true);
    const inverse = root.matrixWorld.clone().invert(), sets = new Map(), gone = [], whole = new THREE.Group();
    root.traverse(o => {
      if (!o.isMesh || o.userData.screen || o.userData.apart || o.isInstancedMesh) return;
      const key = o.material.uuid + (o.castShadow ? 1 : 0) + o.renderOrder;
      if (!sets.has(key)) sets.set(key, { material: o.material, cast: o.castShadow, receive: o.receiveShadow, order: o.renderOrder, parts: [] });
      const g = (o.geometry.index ? o.geometry.toNonIndexed() : o.geometry.clone()).applyMatrix4(inverse.clone().multiply(o.matrixWorld));
      if (o.matrixWorld.determinant() < 0) return;
      sets.get(key).parts.push(g); gone.push(o);
    });
    for (const o of gone) { o.removeFromParent(); o.geometry.dispose(); }
    for (const { material, cast, receive, order, parts } of sets.values()) { const mesh = new THREE.Mesh(mergeAll(parts), material); mesh.castShadow = cast; mesh.receiveShadow = receive; mesh.renderOrder = order; whole.add(mesh); parts.forEach(p => p.dispose()); }
    root.add(whole);
    return whole;
  }
  dispose() { for (const end of this.ends ?? []) end(); this.group.removeFromParent(); this.group.traverse(o => { o.geometry?.dispose(); if (o.isLight) o.dispose?.(); if (o.isInstancedMesh) o.dispose(); }); }
  zoneAt(x, z) { return this.zones.find(({ box }) => x > box[0] && x < box[2] && z > box[1] && z < box[3])?.name ?? 'main'; }
}

let patch;
function shadowPatch(w, d) {
  patch ??= new THREE.MeshBasicMaterial({ map: contact(), transparent: true, depthWrite: false, color: '#000', polygonOffset: true, polygonOffsetFactor: -1 });
  patch.userData.clear = patch.userData.fake = true;
  const m = new THREE.Mesh(new THREE.PlaneGeometry(w, d), patch);
  m.rotation.x = -Math.PI / 2; m.renderOrder = 1;
  return m;
}
let corner;
/** Darkens where walls meet floors and ceilings, which is most of what makes a room look like one. */
function edges(room, w, d, h) {
  if (!corner) { corner = new THREE.MeshBasicMaterial({ map: picture('edge', 8, 128, (g, cw, ch) => { const l = g.createLinearGradient(0, 0, 0, ch); l.addColorStop(0, 'rgba(0,0,0,.62)'); l.addColorStop(0.35, 'rgba(0,0,0,.2)'); l.addColorStop(1, 'rgba(0,0,0,0)'); g.fillStyle = l; g.fillRect(0, 0, cw, ch); }), transparent: true, depthWrite: false, polygonOffset: true, polygonOffsetFactor: -1, opacity: 0.6 }); corner.userData.clear = corner.userData.fake = true; }
  const strip = (length, x, y, z, rx, ry, rz) => { const m = new THREE.Mesh(new THREE.PlaneGeometry(length, 0.55), corner); m.position.set(x, y, z); m.rotation.set(rx, ry, rz, 'YXZ'); m.renderOrder = 1; room.group.add(m); };
  for (const [length, ry, x, z] of [[w * 2, 0, 0, -d], [w * 2, Math.PI, 0, d], [d * 2, Math.PI / 2, -w, 0], [d * 2, -Math.PI / 2, w, 0]]) {
    const nx = Math.sin(ry), nz = Math.cos(ry);
    strip(length, x + nx * 0.275, 0.004, z + nz * 0.275, -Math.PI / 2, ry, 0);                    // on the floor
    strip(length, x + nx * 0.006, 0.275, z + nz * 0.006, 0, ry, Math.PI);                         // up the wall
    strip(length, x + nx * 0.006, h - 0.275, z + nz * 0.006, 0, ry, 0);                           // down from the ceiling
  }
}

/** Floor, walls and ceiling. `gaps` are windows: [side, from, to, low, high]. */
export function shell(room, w, d, h, wall, floor, { gaps = [], feature, open = false, over = 'ceiling', tint, overTint } = {}) {
  const k = room.fixed, t = 0.2;
  k.box(w * 2, 0.1, d * 2, surface(floor), 0, -0.1, 0, 0);
  if (!open) k.box(w * 2, 0.1, d * 2, surface(over, overTint), 0, h, 0, 0).castShadow = false;
  const side = (name, length, place) => {
    const material = name === 'front' && feature ? surface(feature) : surface(wall, tint), gap = gaps.find(g => g[0] === name);
    const piece = (from, to, low, high) => { if (to - from > 0.001 && high - low > 0.001) place(from, to, low, high, material); };
    if (!gap) return piece(-length, length, 0, h);
    const [, from, to, low, high] = gap;
    piece(-length, from, 0, h); piece(to, length, 0, h); piece(from, to, 0, low); piece(from, to, high, h);
  };
  side('front', w, (a, b, l, u, m) => k.box(b - a, u - l, t, m, (a + b) / 2, l, -d - t / 2, 0)); side('back', w, (a, b, l, u, m) => k.box(b - a, u - l, t, m, (a + b) / 2, l, d + t / 2, 0));
  side('left', d, (a, b, l, u, m) => k.box(t, u - l, b - a, m, -w - t / 2, l, (a + b) / 2, 0)); side('right', d, (a, b, l, u, m) => k.box(t, u - l, b - a, m, w + t / 2, l, (a + b) / 2, 0));
  for (const [length, x, z, turn] of [[w * 2, 0, -d + 0.012, 0], [w * 2, 0, d - 0.012, 0], [d * 2, -w + 0.012, 0, 1], [d * 2, w - 0.012, 0, 1]]) k.box(turn ? 0.024 : length, 0.1, turn ? length : 0.024, plain('#17181c', 0.5), x, 0, z, 0.004);
  edges(room, w, d, h);
  room.size = { w, d, h };
}
const skies = new Map();
/** A window onto the city. */
export function cityWindow(room, from, to, low, high, z, light, strength) {
  const k = room.fixed, w = to - from, h = high - low, x = (from + to) / 2, frame = plain('#15161a', 0.4, 0.5);
  for (const [bw, bh, bx, by] of [[w + 0.1, 0.06, x, low - 0.05], [w + 0.1, 0.06, x, high - 0.01], [0.06, h, from - 0.02, low], [0.06, h, to + 0.02, low]]) k.box(bw, bh, 0.26, frame, bx, by, z - 0.08, 0.006);
  for (let i = 1; i < Math.round(w / 1.5); ++i) k.box(0.04, h, 0.06, frame, from + i * w / Math.round(w / 1.5), low, z - 0.1, 0.005);
  k.box(w, h, 0.012, glass(), x, low, z - 0.1, 0);
  const key = light + strength;
  if (!skies.has(key)) { const m = new THREE.MeshBasicMaterial({ map: skyline(light) }); m.color.setScalar(strength); m.userData = { clear: true, metres: 1 }; skies.set(key, m); }
  // The picture's lowest row goes on downwards, for whoever looks down from high up.
  const pane = new THREE.PlaneGeometry(w * 4.2, w * 2.1).translate(0, -w * 0.525, 0), v = pane.attributes.uv; for (let i = 0; i < v.count; ++i) v.setY(i, v.getY(i) * 2 - 1);
  const view = new THREE.Mesh(pane, skies.get(key));
  view.position.set(x, low + h * 0.62, z - 5.2);
  view.userData.apart = true;
  room.group.add(view);
}
/** Wooden slats floating under the ceiling, with light round the edge. */
function cloud(room, x, z, w, d, h, accent, strength) {
  const k = room.fixed, wood = surface('oak');
  k.box(w, 0.05, d, surface('panelBlack'), x, h - 0.25, z, 0.01);
  for (let i = 0, n = Math.round(w / 0.115); i < n; ++i) k.box(0.05, 0.075, d - 0.06, wood, x - w / 2 + (i + 0.5) * w / n, h - 0.325, z, 0.006);
  const line = glow(accent, strength);
  k.box(w + 0.02, 0.014, 0.014, line, x, h - 0.235, z - d / 2 - 0.01, 0); k.box(w + 0.02, 0.014, 0.014, line, x, h - 0.235, z + d / 2 + 0.01, 0); k.box(0.014, 0.014, d, line, x - w / 2 - 0.01, h - 0.235, z, 0); k.box(0.014, 0.014, d, line, x + w / 2 + 0.01, h - 0.235, z, 0);
}
const downlight = (room, x, z, h, colour) => { room.fixed.tube(0.075, 0.012, plain('#0e0f12', 0.4), x, h - 0.012, z, 0.075, 28); room.fixed.tube(0.05, 0.006, glow(colour, 9), x, h - 0.017, z, 0.05, 24); };
/** Upright slats with light between, for a wall people look at. */
function slats(room, from, to, z, low, high, accent, strength) { const k = room.fixed; k.box(to - from, high - low, 0.01, plain('#0b0c0f', 0.9), (from + to) / 2, low, z + 0.006, 0); for (let x = from + 0.04; x < to; x += 0.085) k.box(0.042, high - low, 0.045, surface('walnut'), x, low, z + 0.034, 0.005); for (const x of [from - 0.012, to + 0.012]) k.box(0.014, high - low, 0.02, glow(accent, strength), x, low, z + 0.02, 0); }

export function buildStudio(layout, { editing = false } = {}) {
  const room = new Room('studio'), [w, d] = HALF[layout.size], h = layout.size === 'large' ? 3.4 : 3.0, mood = MOODS[layout.light], accent = layout.accent;
  const span = Math.min(2.7, w - 2.75), low = 1.05, high = h - 0.45;
  // Seen from above while it's being rearranged, so nothing hangs in the way.
  shell(room, w, d, h, layout.wall + 'Wall', layout.floor + 'Floor', { gaps: [['front', -span, span, low, high]], open: editing });
  cityWindow(room, -span, span, low, high, -d, layout.light, mood.window);
  slats(room, -w + 0.05, -span - 0.12, -d, 0.1, h - 0.02, accent, mood.strip * 1.4);
  if (!editing) {
    cloud(room, 0, -d + 2.1, 3.6, 2.2, h, accent, mood.strip * 1.6);
    // Its edge lights the ceiling from below, and small lamps between its slats the desk.
    for (const [x, z] of [[-1.95, -d + 2.1], [1.95, -d + 2.1], [0, -d + 3.35], [0, -d + 0.8]]) room.light(accent, mood.strip * 0.32, x, h - 0.2, z, 3.2).userData.soft = true;
    room.light(mood.key, mood.power * 0.3, 0, h - 0.75, -d + 2.1, 8).userData.soft = true;
  }
  // Lamps in the ceiling: a row close to each side wall, which they wash with light, and two down the middle.
  if (!editing) { for (const x of [-w + 0.62, w - 0.62]) for (const z of [d * 0.62, -d * 0.08]) { downlight(room, x, z, h, mood.key); room.spot(mood.key, mood.power * 1.25, x, h - 0.04, z, x + Math.sign(x) * 0.1, z, 0.98); } for (const z of [d * 0.62, d * 0.05]) { downlight(room, 0, z, h, mood.key); room.light(mood.key, mood.power * 0.35, 0, h * 0.5, z, 9).userData.soft = true; } }
  room.spot(mood.key, mood.power * 3.6, -w * 0.3, h - 0.32, 0.9, 0, -d + 1.6, 0.62, true);
  room.spot(mood.key, mood.power * 1.7, w * 0.25, h - 0.06, d * 0.3, -0.4, d - 1.1, 0.86, true);
  room.light(accent, mood.strip * 1.5, 0, h - 0.5, -d + 0.6, 7).userData.soft = true;
  room.light(mood.sky, layout.light === 'day' ? 11 : layout.light === 'overcast' ? 8 : 3.2, 0, 1.7, -d + 0.35, 7).userData.soft = true;
  room.mood = mood;
  for (const item of layout.items) room.put({ ...item, x: Math.max(-w, Math.min(w, item.x)), z: Math.max(-d, Math.min(d, item.z)) }, accent);
  room.spawn = { x: 0.9, z: Math.min(d - 1.9, 1.3), a: Math.PI };
  room.doors.push(door(room, w - 0.001, d - 2.6 > 1.9 ? 2.35 : 0.1, -Math.PI / 2, null, 'Way out', '#8d93a6'));
  if (!editing) room.settle();
  return room;
}

/** A door: a frame, a lit sign, and where it leads. */
export function door(room, x, z, a, to, words, colour) {
  const k = new Kit();
  k.box(1.25, 2.3, 0.05, surface('walnut'), 0, 0, 0.01, 0.01); k.box(1.02, 2.14, 0.04, plain('#101117', 0.35, 0.3), 0, 0, 0.035, 0.008); k.box(0.02, 0.5, 0.03, plain('#d9dbe0', 0.2, 1), 0.42, 0.85, 0.075, 0.006);
  for (const s of [-1, 1]) k.box(0.018, 2.3, 0.02, glow(colour, 3), s * 0.64, 0, 0.045, 0); k.box(1.3, 0.018, 0.02, glow(colour, 3), 0, 2.3, 0.045, 0);
  const sign = picture(`sign ${words} ${colour}`, 768, 128, (g, w, h) => { g.font = '600 62px Inter, "Segoe UI", system-ui, sans-serif'; g.textAlign = 'center'; g.textBaseline = 'middle'; g.shadowColor = colour; g.shadowBlur = 24; g.fillStyle = '#fff'; g.fillText(words, w / 2, h / 2); });
  const m = new THREE.MeshBasicMaterial({ map: sign, transparent: true, depthWrite: false, toneMapped: false }); m.userData = { clear: true, metres: 1 };
  k.face(2.4, 0.4, m, 0, 2.56, 0.05);
  k.group.position.set(x, 0, z); k.group.rotation.y = a;
  room.group.add(k.group);
  return { x: x + Math.sin(a) * 0.55, z: z + Math.cos(a) * 0.55, to, words, colour };
}

export const rows = (room, list, accent) => { for (const [k, x, z, r = 0, more = {}] of list) room.put({ k, x, z, r, ...more }, more.accent ?? accent); };

/** Soul Club: a bar, a stage with a wall of light, places to sit, and doors to everywhere else. */
export function buildClub() {
  const room = new Room('club'), w = 13, d = 9, h = 4.8, violet = '#e0303f', pink = '#7fb0dc', gold = '#ffb35c', k = room.fixed;
  shell(room, w, d, h, 'brickWall', 'concreteFloor', { gaps: [['back', -7, 7, 1.1, 3.7]], over: 'walnutFloor', overTint: '#6d625a', tint: '#c4b6b0' });
  const turned = new Room('window'); cityWindow(turned, -7, 7, 1.1, 3.7, 0, 'night', 1.2); turned.group.rotation.y = Math.PI; turned.group.position.z = d; room.group.add(turned.group);
  // The stage and its wall of light, which moves with whatever is playing.
  k.box(9, 0.36, 3.4, surface('walnutFloor'), 0, 0, -d + 1.7, 0.02); k.box(9, 0.02, 0.02, glow(violet, 5), 0, 0.31, -d + 3.41, 0); room.walls.push([-4.5, -d, 4.5, -d + 3.45]);
  const columns = 44, lines = 15, bricks = new THREE.InstancedMesh(new THREE.BoxGeometry(0.15, 0.15, 0.05), new THREE.MeshBasicMaterial({ toneMapped: false }), columns * lines), at = new THREE.Matrix4(), tint = new THREE.Color();
  for (let i = 0; i < columns * lines; ++i) { bricks.setMatrixAt(i, at.makeTranslation(((i % columns) - (columns - 1) / 2) * 0.196, 0.75 + Math.floor(i / columns) * 0.196, -d + 0.09)); bricks.setColorAt(i, tint.set('#000')); }
  k.box(8.9, 3.15, 0.08, plain('#060609', 0.5), 0, 0.6, -d + 0.04, 0.01); room.group.add(bricks);
  const wash = [room.spot(violet, 90, -3.4, h - 0.3, -d + 4.6, -1.4, -d + 1.6, 0.6), room.spot(pink, 90, 3.4, h - 0.3, -d + 4.6, 1.4, -d + 1.6, 0.6)];
  room.moving.push((t, level) => {
    for (let c = 0; c < columns; ++c) { const wave = 0.32 + 0.24 * Math.sin(c * 0.36 + t * 1.1) + 0.16 * Math.sin(c * 0.83 - t * 1.9), top = Math.min(1, wave * (0.5 + level * 3.2)) * lines; for (let l = 0; l < lines; ++l) { const on = l < top ? 1.5 : 0.03; bricks.setColorAt(l * columns + c, tint.setHSL(0.985 + 0.02 * Math.sin(t * 0.4 + c * 0.1), 0.85 - 0.75 * (l / lines) ** 2, 0.5 + 0.3 * (l / lines) ** 2).multiplyScalar(on)); } }
    bricks.instanceColor.needsUpdate = true;
    wash.forEach((l, i) => { l.target.position.x = (i ? 1.4 : -1.4) + Math.sin(t * 0.7 + i * 2) * 1.8; l.intensity = 60 + level * 300; });
  });
  // The bar.
  k.box(0.75, 1.08, 6, surface('walnut'), w - 2.5, 0, -1.2, 0.03); k.box(0.95, 0.05, 6.2, plain('#1a1b22', 0.12, 0.2), w - 2.55, 1.08, -1.2, 0.015); k.box(0.02, 0.02, 5.9, glow(gold, 5), w - 2.89, 0.12, -1.2, 0); room.walls.push([w - 3, -4.3, w - 2.1, 1.9], [w - 0.8, -4.3, w, 1.9]);
  k.box(0.5, 0.95, 6, surface('walnut'), w - 0.27, 0, -1.2, 0.02);
  const r = random(3), tones = ['#2f6b4d', '#7a3d1e', '#c8a24a', '#7d2331', '#cfd9dc', '#2a4a78'];
  for (let s = 0; s < 3; ++s) { k.box(0.32, 0.035, 5.8, surface('oak'), w - 0.18, 1.35 + s * 0.52, -1.2, 0.006); k.box(0.012, 0.012, 5.8, glow(gold, 7), w - 0.32, 1.34 + s * 0.52, -1.2, 0); for (let z = -3.95; z < 1.6; z += 0.125 + r() * 0.07) k.add(new THREE.LatheGeometry([[0, 0], [0.036, 0], [0.036, 0.17], [0.013, 0.225], [0.013, 0.3], [0, 0.3]].map(p => new THREE.Vector2(...p)), 14), plain(tones[Math.floor(r() * 6)], 0.12, 0.1), w - 0.2 + (r() - 0.5) * 0.08, 1.385 + s * 0.52, z); }
  for (const z of [-3.6, -2.4, -1.2, 0, 1.2]) { k.tube(0.19, 0.06, surface('leather', '#e0a078'), w - 3.55, 0.72, z, 0.18); k.tube(0.022, 0.72, plain('#c9ccd2', 0.2, 1), w - 3.55, 0, z); k.tube(0.2, 0.015, plain('#c9ccd2', 0.2, 1), w - 3.55, 0, z); room.seats.push({ x: w - 3.55, y: 0.78, z, a: Math.PI / 2, side: true }); }
  room.things.push({ thing: 'bar', use: true, key: 'bar:0', item: {}, box: [w - 3, -4.3, w - 2.1, 1.9], words: '', reach: 1.0, colour: gold }); tend(room, 'club', { at: [w - 1.875, -1.2], angle: -Math.PI / 2, high: 1.13, long: 2.6 });
  for (const z of [-3.6, -1.2, 1.2]) { k.tube(0.006, 1.6, plain('#111', 0.5), w - 2.55, h - 1.6, z); k.add(new THREE.SphereGeometry(0.13, 24, 18), glow('#ffcb8a', 5), w - 2.55, h - 1.72, z); }
  room.light(gold, 14, w - 2.0, 2.5, -2.6, 7); room.light(gold, 14, w - 2.0, 2.5, 0.4, 7);
  // From over the stage onto whoever faces it, so the DJ sees faces.
  room.spot('#ffdcc4', 85, 0, h - 0.3, -d + 4.2, 0, 1.2, 1.0); room.spot('#ffeedd', 120, -1.3, h - 0.3, -d + 6.2, -2.3, -d + 2.5, 0.3);
  // Rings of light over the middle.
  [[2.3, violet, 0], [1.65, pink, 0.22], [1.0, gold, 0.42]].forEach(([radius, c, up], i) => { const ring = new THREE.Mesh(new THREE.TorusGeometry(radius, 0.022, 8, 96), glow(c, 7)); ring.position.set(0, 3.5 + up, 1); ring.userData.apart = true; room.group.add(ring); room.moving.push(t => ring.rotation.set(Math.PI / 2 + Math.sin(t * 0.3 + i) * 0.16, Math.cos(t * 0.24 + i) * 0.16, 0)); });
  room.light(violet, 40, 0, 3.2, 1, 14); room.spot('#ffd8b0', 90, 0, h - 0.1, 2.2, 0, 1.6, 1.05, true); room.spot('#ffcaa0', 70, -8, h - 0.1, 3, -8.5, 2.5, 0.95, true);
  rows(room, [['couch', -8.6, 5.0, Math.PI], ['couch', -11.4, 2.6, Math.PI / 2, { c: '#5a6b80' }], ['armchair', -6.0, 2.0, -Math.PI / 2], ['armchair', -6.0, 3.3, -Math.PI / 2], ['table', -8.6, 2.6], ['plant', -12.3, 5.2], ['lamp', -11.2, 5.0],
    ['couch', 4.4, 6.4, Math.PI, { c: '#7a4048' }], ['armchair', 2.2, 4.2, Math.PI / 2], ['armchair', 6.6, 4.2, -Math.PI / 2], ['table', 4.4, 4.3], ['plant', 7.7, 6.8], ['pinball', -12.3, -5.0, Math.PI / 2, { accent: pink }], ['pinball', -12.3, -3.9, Math.PI / 2, { accent: '#4fd6c8' }],
    ['neon', -12.95, 0.2, Math.PI / 2, { t: 'make noise', c: pink }], ['plant', 12.2, 4.0], ['poster', 8.8, 8.96, Math.PI, { t: 'OPEN DECKS' }], ['poster', 9.9, 8.96, Math.PI, { accent: pink, t: 'ALL NIGHT' }]], violet);
  room.put({ k: 'turntable', x: 0, y: 0.36, z: -d + 2.0, r: 0, reach: 1.9 }, violet); room.walls.pop();
  room.put({ k: 'mic', x: -2.3, y: 0.36, z: -d + 2.95, r: 0, stage: true, reach: 1.5 }, violet); room.walls.pop();
  for (const x of [-3.7, 3.7]) for (let i = 0; i < 2; ++i) { room.put({ k: 'monitor', x, y: 0.36, z: -d + 1.2 + i * 0.9, r: 0, still: true }, violet); room.walls.pop(); }
  room.doors.push(door(room, -9.5, -d + 0.001, 0, 'beats', 'Beat Room', pink), door(room, -6.9, -d + 0.001, 0, 'lounge', 'Listening Lounge', gold), door(room, 7.2, -d + 0.001, 0, 'home', 'My studio', '#58e6a4'), door(room, 9.5, -d + 0.001, 0, 'arcade', 'Soul Arcade', '#d93848'),
    door(room, w - 0.001, 5.5, -Math.PI / 2, 'gym', 'Soul Gym', gold), door(room, w - 0.001, 7.6, -Math.PI / 2, 'court', 'Soul Court', violet), door(room, -w + 0.001, 7.3, Math.PI / 2, 'alley', 'Back Alley', violet), door(room, -8.6, d - 0.001, Math.PI, 'casino', 'Soul Casino', gold));
  dressClub(room); room.mood = { ambient: 0.24, sky: '#d8c3b4', exposure: 1.12 }; room.spawn = { x: 0.4, z: 4.6, a: Math.PI };
  room.settle();
  return room;
}

/** The Beat Room: stations round a table, for making and playing beats to each other. */
export function buildBeats() {
  const room = new Room('beats'), w = 8, d = 6.5, h = 3.4, pink = '#e0303f', teal = '#7fb0dc', k = room.fixed;
  shell(room, w, d, h, 'plasterWall', 'walnutFloor', { feature: 'brickWall', tint: '#b98f78', over: 'walnutWall', gaps: [['left', -5.5, -2.95, 1.0, 2.55]] });
  for (const [x, z, r] of [[-5.6, -4.2, 0.0], [-1.9, -4.9, 0], [1.9, -4.9, 0], [5.6, -4.2, 0]]) rows(room, [['desk', x, z, r], ['stool', x, z + 1.0, Math.PI + r]], x < 0 ? pink : teal);
  rows(room, [['couch', 0, 4.0, Math.PI, { c: '#6b444c' }], ['armchair', -2.6, 1.6, Math.PI / 2], ['armchair', 2.6, 1.6, -Math.PI / 2], ['table', 0, 1.6], ['turntable', -7.5, 1.2, Math.PI / 2], ['shelf', 7.75, 0.2, -Math.PI / 2], ['shelf', 7.75, 1.5, -Math.PI / 2], ['synth', 7.4, -1.6, -Math.PI / 2], ['drums', -5.9, 4.6, 2.4], ['panel', -7.95, -1.6, Math.PI / 2], ['diffuser', 3.2, 6.45, Math.PI], ['diffuser', -3.2, 6.45, Math.PI], ['tv', 0, 6.42, Math.PI], ['plant', 7.4, 5.9], ['neon', 0, -6.46, 0, { t: 'one more take', c: pink }], ['poster', -4.4, -6.45, 0, { t: 'CHOP IT' }], ['poster', 4.4, -6.45, 0, { t: 'FLIP IT', accent: teal }]], pink);
  room.spot('#ffd9c0', 60, -1, h - 0.1, 0.6, 0, 1.4, 1.1, true); room.spot('#ffd2a8', 60, 0, h - 0.3, -2.2, 0, -4.6, 1.15, true); room.light(pink, 5, 0, 2.3, -5.6, 5);
  room.doors.push(door(room, 5.8, d - 0.001, Math.PI, 'club', 'Soul Club', '#e0303f'));
  dressBeats(room); room.mood = { ambient: 0.26, sky: '#ffd9b4', exposure: 1.1 }; room.spawn = { x: 3.9, z: 3.6, a: Math.PI * 0.8 };
  room.settle();
  return room;
}

/** The Listening Lounge: big speakers, good chairs and not much else. */
export function buildLounge() {
  const room = new Room('lounge'), w = 7, d = 6, h = 3.4, gold = '#ffb35c';
  shell(room, w, d, h, 'walnutWall', 'herringboneFloor', { over: 'walnutFloor', overTint: '#8a7a6c' });
  slats(room, -3.4, 3.4, -d, 0.1, h - 0.02, gold, 4); cloud(room, 0, 0.4, 5.4, 3.2, h, gold, 3);
  rows(room, [['monitor', -2.4, -4.9, 0.32], ['monitor', 2.4, -4.9, -0.32], ['turntable', 0, -5.2], ['armchair', -1.5, 1.6, Math.PI], ['armchair', 0, 1.9, Math.PI], ['armchair', 1.5, 1.6, Math.PI], ['armchair', -3.3, 0.4, Math.PI * 0.72], ['armchair', 3.3, 0.4, -Math.PI * 0.72], ['couch', 0, 4.7, Math.PI, { c: '#7a5a48' }], ['table', 0, 0.2], ['shelf', -6.75, -2.6, Math.PI / 2], ['shelf', -6.75, -1.35, Math.PI / 2], ['shelf', -6.75, -0.1, Math.PI / 2], ['piano', 5.2, -3.4, -2.1], ['plant', -6.4, 5.3], ['plant', 6.4, 1.4], ['lamp', -2.2, 4.9], ['lamp', 2.2, 4.9], ['coffee', -6.6, 2.6, Math.PI / 2], ['diffuser', -3.6, 5.94, Math.PI], ['poster', 3.6, 5.95, Math.PI, { t: 'SIDE B' }], ['neon', 6.95, 3.4, -Math.PI / 2, { t: 'listen', c: gold }]], gold);
  room.spot('#ffd6a6', 62, 0, h - 0.4, 2.4, 0, 1.0, 1.05, true); room.spot('#ffc98f', 75, 0, h - 0.1, -2.6, 0, -5.4, 0.95, true); room.light(gold, 9, 0, 2.9, -d + 0.8, 7);
  room.doors.push(door(room, w - 0.001, 5.0, -Math.PI / 2, 'club', 'Soul Club', '#e0303f'));
  dressLounge(room); room.mood = { ambient: 0.26, sky: '#ffcf9f', exposure: 1.12 }; room.spawn = { x: 4.4, z: 3.2, a: Math.PI * 1.1 };
  room.settle();
  return room;
}

/** The Soul Arcade: a place at each table or cabinet opens its game. */
export function buildArcade() {
  const room = new Room('arcade'), w = 12.5, d = 6.5, h = 3.6, red = '#d93848', ice = '#7fb0dc', gold = '#ffb35c', k = room.fixed;
  shell(room, w, d, h, 'plasterWall', 'walnutFloor', { tint: '#b38c74', over: 'walnutWall' });
  slats(room, -3.2, 3.2, -d, 0.1, h - 0.02, gold, 3);
  rows(room, [['rug', -4.4, 0.6, 0, { c: '#8f2633' }], ['rug', 4.4, 0.6, 0, { c: '#8a5230' }], ['poker', -4.4, 0.6], ['blackjack', 4.4, 0.4], ['football', 0, -3.0], ['cabinet', -6.6, -5.9, 0, { t: 'pong', c: red }], ['cabinet', -4.8, -5.9, 0, { t: 'code', c: gold }], ['cabinet', 4.8, -5.9, 0, { t: 'mines', c: ice }],
    ['couch', -3.4, 5.6, Math.PI, { c: '#6b444c' }], ['couch', 0.2, 5.6, Math.PI, { c: '#6b444c' }], ['table', -1.6, 4.4], ['pinball', 7.4, -5.6, 0, { accent: ice }], ['pinball', 8.6, -5.6, 0, { accent: gold }], ['plant', -11.9, 5.8], ['plant', 11.9, 5.8],
    ['cardtable', -9.7, -2.7, 0, { t: 'spades', c: red }], ['cardtable', -9.7, 2.7, 0, { t: 'tonk', c: gold }], ['cardtable', 9.7, -2.7, 0, { t: 'dominoes', c: ice }], ['cardtable', 9.7, 2.7, 0, { t: 'mixdown', c: red }], ['lamp', -5.6, 5.8], ['neon', 0, -d + 0.1, 0, { t: 'your turn', c: red }], ['poster', -12.45, -0.6, Math.PI / 2, { t: 'ALL IN' }], ['poster', -12.45, 0.6, Math.PI / 2, { t: 'NEXT GOAL', accent: ice }]], red);
  room.spot('#ffdcb8', 95, -4.4, h - 0.1, 1.4, -4.4, 0.6, 0.85, true); room.spot('#ffdcb8', 95, 4.4, h - 0.1, 1.2, 4.4, 0.4, 0.85, true); room.spot('#ffdcb8', 70, 0, h - 0.3, -2.2, 0, -3.0, 0.8); room.light(red, 7, -5.6, 2.4, -4.8, 6); room.light(gold, 9, 6.6, 2.4, -4.6, 7);
  for (const x of [-9.7, 9.7]) { room.spot('#ffdcb8', 75, x, h - 0.1, -1.6, x, -2.7, 0.8); room.spot('#ffdcb8', 75, x, h - 0.1, 3.6, x, 2.7, 0.8); }
  const play = (game, x, z, words, colour) => room.doors.push({ x, z, to: null, game, words, colour });
  play('poker', -4.4, 2.5, 'Poker', red); play('blackjack', 4.4, 2.2, 'Blackjack', ice); play('football', 0, -1.6, 'Football', gold); play('pong', -6.6, -4.9, 'Pong', red); play('code', -4.8, -4.9, 'Codebreaker', gold); play('mines', 4.8, -4.9, 'Minefield', ice);
  play('spades', -9.7, -0.9, 'Spades', red); play('tonk', -9.7, 4.5, 'Tonk', gold); play('dominoes', 9.7, -0.9, 'Dominoes', ice); play('mixdown', 9.7, 4.5, 'Mixdown', red);
  room.doors.push(door(room, 5.2, d - 0.001, Math.PI, 'club', 'Soul Club', '#e0303f'), door(room, 8.0, d - 0.001, Math.PI, 'lanes', 'Soul Lanes', red), door(room, -7.7, d - 0.001, Math.PI, 'karts', 'Soul Speedway', ice), door(room, -10.3, d - 0.001, Math.PI, 'casino', 'Soul Casino', gold));
  dressArcade(room); room.mood = { ambient: 0.26, sky: '#ffd6ae', exposure: 1.1 }; room.spawn = { x: 1.6, z: 3.2, a: Math.PI };
  room.settle();
  return putMachine(room);
}
