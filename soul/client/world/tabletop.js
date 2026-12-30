// A table in 3D: you sit at it, see your own hands and what they hold, and everyone else across from you. It draws what the server told this player,
// and moves hands and pieces from how things were to how they are, so everyone at the table sees every move, each from their own chair.
import * as THREE from 'three';
import { Character, load, lookFor, addMove } from '../characters/character.js';
import { Kit } from './models.js';
import { surface, plain, glow } from './textures.js';
import { face, turnFace, chips, CARD } from './faces.js';
import { pieces, setting, TOP, STOOL, EYE } from './tablelay.js';
import { sound } from './tablesounds.js';
import { INK } from '../ui/faces.js'; import { lowered } from './seating.js'; import { casinoStool, casinoTable } from './casinotables.js';
export { SEATED } from './tablelay.js';

const { sin, cos, PI, min, max, abs, exp, hypot } = Math, V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z), UP = V(0, 1, 0), clamp = (v, a = 0, b = 1) => min(b, max(a, v)), HIPS = 0.5, FELT = { spades: '#2e0c13', tonk: '#2e0c13', dominoes: '#0e2b25', poker: '#0e2b25', blackjack: '#2e0c13', mixdown: '#171c21' };
/** The computer players: the same faces every time, and not all cut from the same cloth. */
const CAST = { Dex: ['Dex 4', { weight: 34 }], Mira: ['Mira 3', { weight: 74 }], Otis: ['Otis 2', { weight: 82, muscle: 66 }], June: ['June 8', { weight: 30, height: 58 }], Cass: ['Cass 2', { glasses: 2 }], Theo: ['Theo 8', { height: 40, weight: 60 }], House: ['House 9', {}], Dealer: ['table Dealer', {}] };
const EASE = { line: s => s, soft: s => s * s * (3 - 2 * s), hit: s => s * s * s, out: s => 1 - (1 - s) ** 2 };
const curl = (p, side, [index, grip, thumb]) => { const w = side === 'L' ? -1 : 1; p.turn('index' + side, 0, 0, w * index * 1.35); p.turn('indexTip' + side, 0, 0, w * index * 1.2); p.turn('grip' + side, 0, 0, w * grip * 1.45); p.turn('gripTip' + side, 0, 0, w * grip * 1.25); p.turn('thumb' + side, -0.25 * thumb, 0, w * thumb * 0.6); };
addMove('at a table', (p, t, c) => {
  const b = sin(t * 1.6 + c.seed), lean = c.lean ?? 0, turn = c.turnTo ?? 0; p.shift(0, -0.4, -0.02); p.both('thigh', -1.5, 0.1, 0.09); p.both('shin', 1.42); p.both('foot', 0.08);
  p.turn('spine', lean * 0.55, turn * 0.4); p.turn('chest', b * 0.012 + 0.05 + lean * 0.45, turn * 0.4); p.turn('head', 0.1 - lean * 0.55 + (c.nod ?? 0), (c.gaze ?? 0) + sin(t * 0.4 + c.seed) * 0.04, sin(t * 0.31 + c.seed) * 0.02); p.both('arm', -0.42, -0.1, 0.02); p.both('forearm', -0.72, 0.28);
  curl(p, 'L', c.curlL ?? [0.25, 0.25, 0.25]); curl(p, 'R', c.curlR ?? [0.25, 0.25, 0.25]);
});
/** On their feet at the table's edge, leaning in over it to reach. */
addMove('dealing', (p, t, c) => {
  const b = sin(t * 1.5 + c.seed), sway = sin(t * 0.5 + c.seed), lean = c.lean ?? 0, turn = c.turnTo ?? 0; p.shift(sway * 0.012, -0.012 - lean * 0.02, -0.03 - lean * 0.07); p.turn('hips', lean * 0.2, turn * 0.15, sway * 0.02); p.turn('spine', 0.1 + lean * 0.55, turn * 0.4, -sway * 0.02); p.turn('chest', 0.06 + b * 0.012 + lean * 0.4, turn * 0.4); p.turn('head', 0.12 - lean * 0.45 + (c.nod ?? 0), (c.gaze ?? 0), sin(t * 0.31 + c.seed) * 0.025);
  p.both('thigh', -0.04 - lean * 0.2, 0.08, 0.07); p.both('shin', 0.06); p.both('foot', -0.02 + lean * 0.05); p.both('arm', -0.4, -0.1, 0.06); p.both('forearm', -0.7, 0.28); curl(p, 'L', c.curlL ?? [0.25, 0.25, 0.25]); curl(p, 'R', c.curlR ?? [0.25, 0.25, 0.25]);
});
/** Which way a hand is held: along the fingers, and out of the palm. */
const held = (fingers, palm) => { const f = fingers.clone().normalize(), n = palm.clone().addScaledVector(f, -palm.dot(f)).normalize(); return new THREE.Quaternion().setFromRotationMatrix(new THREE.Matrix4().makeBasis(f, n, f.clone().cross(n))); };

/** Goes through places at their times. Each: { t, p, q, ease, lift, hit }. */
class Track {
  constructor(keys) { this.keys = keys; this.i = 0; }
  get end() { return this.keys.at(-1).t; }
  at(t, p, q) {
    const k = this.keys; while (this.i < k.length && t >= k[this.i].t) k[this.i++].hit?.();
    const b = k[this.i], a = k[this.i - 1]; if (!b || !a) { const o = a ?? b; p.copy(o.p); q.copy(o.q); return !b; }
    const s = EASE[b.ease ?? 'soft'](clamp((t - a.t) / (b.t - a.t))); p.lerpVectors(a.p, b.p, s); if (b.lift) p.y += b.lift * 4 * s * (1 - s); q.slerpQuaternions(a.q, b.q, s); return false;
  }
}

/** Somebody at a table: on a chair, or on their feet when they deal for the house. */
export class Sitter {
  constructor(table, i, look, chair) {
    this.i = i; this.table = table; this.chair = chair; const { ring, origin } = table, w = ring.ways(i), c = this.character = new Character(look, { alive: false }); this.stands = i === table.house; c.foot.visible = this.stands; c.feel('focus'); this.ways = w; this.look = JSON.stringify(look);
    c.group.position.copy(origin).addScaledVector(w.out, this.stands ? ring.wide + 0.2 : ring.out).setY(chair); c.group.rotation.y = ring.angle(i) + PI; c.change(this.stands ? 'dealing' : 'at a table'); table.group.parent.add(c.group);
    this.now = {}; this.track = {}; for (const side of ['L', 'R']) { const r = this.rest(side); this.now[side] = { p: r.p.clone(), q: r.q.clone() }; c.reach(side, V()); } this.busy = 0; this.lean = 0; this.down = 1;
  }
  /** They stand beside the chair, and sit down on it. */
  arrive() { if (this.stands) return; this.down = 0; this.character.state.down = 0; this.character.foot.visible = true; this.character.change('lowering'); }
  /** Where a hand is when it has nothing to do: holding the cards, or lying on the table. */
  rest(side) {
    const { ring, holding } = this.table, w = this.ways, g = side === 'L' ? -1 : 1;
    if (side === 'L' && holding.has(this.i)) { const f = ring.fan(this.i, 0, 1), look = V(0, 0, 1).applyQuaternion(f.q), top = V(0, 1, 0).applyQuaternion(f.q); return { p: f.p.clone().addScaledVector(top, -0.085).addScaledVector(look, -0.046 * max(1, this.character.scale ?? 1)), q: held(top.clone().addScaledVector(w.right, 0.45).addScaledVector(look, -0.12), look), curl: [-0.06, -0.06, 0.5] }; }
    return { p: ring.at(this.i, ring.wide - 0.12, g * 0.2, 0.014), q: held(w.on.clone().addScaledVector(w.right, -g * 0.45), V(0, -1, 0)), curl: [0.12, 0.16, 0.2] };
  }
  /** A hand held along these fingers, palm down unless it's said otherwise. */
  lay(fingers, palm = V(0, -1, 0)) { return held(fingers, palm); }
  /** As far out as an arm comes, leaning over: the rest of the way, a card slides. */
  within(p) { const from = this.table.ring.at(this.i, this.table.ring.out - 0.1).setY(p.y), way = p.clone().sub(from), d = way.length(); return d > 0.62 ? from.addScaledVector(way, 0.62 / d) : p.clone(); }
  move(side, keys) { this.track[side] = new Track([{ t: this.table.time, p: this.now[side].p.clone(), q: this.now[side].q.clone(), curl: this.curl?.[side] }, ...keys]); }
  step(dt, voice, mouth) {
    const { table } = this, { ring, origin, time } = table, c = this.character, s = c.state, w = this.ways, far = 1 - exp(-dt * 9); let lean = this.stands ? 0.2 : 0, turn = 0; this.curl ??= {};
    for (const side of ['L', 'R']) {
      const now = this.now[side], rest = this.rest(side), track = this.track[side]; let fingers = rest.curl;
      if (track) { const done = track.at(time, now.p, now.q); fingers = track.keys[min(track.i, track.keys.length - 1)].curl ?? rest.curl; const d = ring.at(this.i, ring.out).setY(0).distanceTo(V(now.p.x, 0, now.p.z)); lean = max(lean, clamp((d - 0.42) / 0.26) * (this.stands ? 0.85 : 0.62)); turn += clamp(now.p.clone().sub(ring.at(this.i, ring.out)).dot(w.right) * 0.6, -0.3, 0.3); if (done) this.track[side] = null; }
      else { now.p.lerp(rest.p, far); now.q.slerp(rest.q, far); }
      const was = this.curl[side] ??= [...fingers]; for (let i = 0; i < 3; ++i) was[i] += (fingers[i] - was[i]) * (1 - exp(-dt * 22)); s['curl' + side] = was;
      const size = c.scale ?? 1; c.reaching[side].point.copy(now.p).addScaledVector(V(1, 0, 0).applyQuaternion(now.q), -0.108 * size).addScaledVector(V(0, 1, 0).applyQuaternion(now.q), -0.024 * size).add(origin);
    }
    this.lean += (lean - this.lean) * (1 - exp(-dt * 10)); s.lean = this.lean; s.turnTo = (s.turnTo ?? 0) + (turn - (s.turnTo ?? 0)) * far;
    // People look at whoever's turn it is, and at their own cards when it's theirs.
    let gaze = 0, nod = 0.06; const { turn: on } = table; if (on === this.i) nod = 0.3; else if (on !== null && on !== undefined && on >= 0) { const to = ring.at(on, ring.out).sub(ring.at(this.i, ring.out)); gaze = clamp(-Math.atan2(to.dot(w.right), to.dot(w.on)), -0.9, 0.9); } s.gaze = (s.gaze ?? 0) + (gaze - (s.gaze ?? 0)) * (1 - exp(-dt * 4)); s.nod = (s.nod ?? 0) + (nod - (s.nod ?? 0)) * (1 - exp(-dt * 4));
    if (this.stands) { this.stood ??= c.group.position.clone(); c.speak(mouth, voice, dt); c.group.position.copy(this.stood); c.update(dt, table.distance(this)); if (!c.levels[c.shown ?? 1]) return; c.group.updateMatrixWorld(true); for (const side of ['L', 'R']) this.turnHand(side); return; }
    if (c.joints) { const hips = c.joints[0][1] * c.scale - 0.4 * c.scale * c.joints[0][1] / 0.93; c.body.position.y = (HIPS - hips) * lowered(EASE.soft(this.down)); }
    if (this.down < 1) { this.down = min(1, this.down + dt / 1.05); s.down = EASE.soft(this.down); if (this.down >= 1) { c.change('at a table'); c.foot.visible = false; } }
    c.speak(mouth, voice, dt);
    // Seen from their own eyes, somebody sits a little further back, so they look past themselves and not into their shirt.
    c.group.position.copy(origin).addScaledVector(w.out, ring.out + (table.mine(this) && !table.over ? 0.09 : 0)).addScaledVector(w.right, 0.44 * (1 - EASE.soft(clamp(this.down * 1.35)))).setY(this.chair * lowered(EASE.soft(this.down))); c.update(dt, table.distance(this)); if (!c.levels[c.shown ?? 1]) return;
    c.group.updateMatrixWorld(true); for (const side of ['L', 'R']) this.turnHand(side);
    this.head(!table.mine(this) || table.over || (table.world?.gliding?.t ?? 1) < 0.62);
  }
  /** Just over their hair or hat. */
  head_() { const c = this.character, p = c.bone('head').getWorldPosition(V()); this.tall ??= new THREE.Box3().setFromObject(c.group).max.y - p.y; p.y += clamp(this.tall, 0.25, 0.6) + 0.03; return p; }
  head(shown) { const h = this.character.bone('head'); h.scale.setScalar(shown ? 1 : 0.0001); }
  /** The arm brought the wrist there; this turns the hand the way it's wanted, whatever the arm did. */
  turnHand(side) {
    const c = this.character, hand = c.bone('hand' + side), a = c.joints, at = n => a[c.bones.indexOf(c.bone(n + side))], h = at('hand'), i = at('index'), f = V(i[0] - h[0], i[1] - h[1], 0).normalize(), n = V(f.y, -f.x, 0).multiplyScalar(side === 'L' ? 1 : -1);
    const want = this.now[side].q.clone().multiply(held(f, n).invert()); hand.quaternion.copy(hand.parent.getWorldQuaternion(new THREE.Quaternion()).invert().multiply(want)); hand.updateMatrixWorld(true);
  }
  dispose() { this.tie?.dispose(); this.character.dispose(); }
}

export class Tabletop {
  /** ui: { tap(what), may(what), mine() → { ring …}, voice(id), quiet(), plates() } */
  constructor(world, game, view, me, ui) {
    this.world = world; this.game = game; this.me = me; this.ui = ui; this.time = 0; this.memory = {}; this.list = new Map(); this.leaving = new Set(); this.sitters = new Map(); this.holding = new Set(); this.queue = []; this.shake = 0; this.bumps = []; this.yaw = 0; this.pitch = 0.36; this.zoom = 1; this.over = false; this.still = matchMedia('(prefers-reduced-motion: reduce)').matches;
    this.staff = world.room.dealers?.find(d => d.game === game) ?? null; this.staff?.hide(true); this.straight(); this.place(); this.group = new THREE.Group(); this.group.position.copy(this.origin); world.scene.add(this.group); load(); this.arrange(view); world.seatAt(this);
  }
  /** The real table in the room, cleared, or the best free spot if this room has none. */
  place() {
    const { room } = this.world; const own = room.items.find(o => o.item.k === this.game || (['cardtable', 'casinotable'].includes(o.item.k) && o.item.t === this.game)); this.cleared = own?.group ?? null;
    if (own) { this.origin = V(own.item.x, 0, own.item.z); own.group.visible = false; this.dim(); return; }
    let best = null; const { w, d } = room.size; for (let x = -w + 1.2; x <= w - 1.2; x += 0.3) for (let z = -d + 1.2; z <= d - 1.2; z += 0.3) { const near = room.walls.reduce((n, b) => min(n, hypot(max(b[0] - x, 0, x - b[2]), max(b[1] - z, 0, z - b[3]))), min(w - abs(x), d - abs(z), 1.5)) - hypot(x, z) * 0.02; if (!best || near > best.near) best = { x, z, near }; }
    this.origin = V(best.x, 0, best.z); this.dim();
  }
  /** Lamps made to light a whole table from afar are too much for cards held under your eyes, and some have a bar hanging in their way. */
  /** At low quality only the room's strongest lights are on, and this table's lamp may not be one of them. Then it takes the place of the lamp furthest away, so there are never more of them. */
  lit() {
    const { lights } = this.world.room, far = l => hypot(l.target.position.x - this.origin.x, l.target.position.z - this.origin.z);
    for (const on of this.lamps) if (!on.visible) { const off = lights.filter(l => l.isSpotLight && l.visible && !this.lamps.includes(l)).sort((a, b) => far(b) - far(a))[0]; on.visible = true; if (off) off.visible = false; this.swapped = [...(this.swapped ?? []).filter(s => s[0] !== on), [on, off]]; }
  }
  unlit() { for (const [on, off] of this.swapped ?? []) if (!off || !off.visible) { on.visible = false; if (off) off.visible = true; } this.swapped = []; }
  dim() { this.lamps = this.world.room.lights.filter(l => l.isSpotLight && hypot(l.target.position.x - this.origin.x, l.target.position.z - this.origin.z) < 1.4); this.lit(); this.dimmed = this.lamps.map(l => { const was = [l.intensity, l.position.clone(), l.angle, l.target.position.clone()]; const high = ['poker', 'blackjack'].includes(this.game) ? 2.28 : l.position.y; l.intensity *= 0.36 * ((high - TOP) / (l.position.y - TOP)) ** 1.7; l.position.set(this.origin.x, high, this.origin.z); l.target.position.copy(this.origin); l.angle = 1.08; return () => { [l.intensity, , l.angle] = was; l.position.copy(was[1]); l.target.position.copy(was[3]); }; }); }
  mine(s) { return s.i === this.you; }
  distance(s) { return this.mine(s) && !this.over ? 0.5 : max(this.world.qualityName === 'high' ? 0 : 3, this.world.camera.position.distanceTo(s.character.group.position)); }

  // The furniture ------------------------------------------------------------------------------------------------
  arrange(view) {
    const { ring, you } = setting(this.game, view, this.me, !!this.staff), key = `${ring.n} ${you}`; if (key === this.laid) return false;
    this.laid = key; this.ring = ring; this.house = !this.staff ? undefined : ring.dealer ? ring.n : 'house'; this.you = you; for (const s of this.sitters.values()) s.dispose(); this.sitters.clear(); this.queue = []; this.clear(); this.memory = {};
    if (this.furniture) { this.group.remove(this.furniture); this.furniture.traverse(o => o.geometry?.dispose()); }
    const kit = new Kit(), w = ring.wide; this.furniture = kit.group; this.group.add(kit.group);
    if (this.staff) { casinoTable(kit, this.game); for (let i = 0; i < ring.n; ++i) { const p = ring.ways(i).out.multiplyScalar(ring.out); casinoStool(kit, p.x, p.z, ring.angle(i) + PI); } }
    else { kit.tube(w * 0.45, 0.05, surface('walnut'), 0, 0, 0, w * 0.5, 40); kit.tube(0.08, TOP - 0.07, surface('walnut'), 0, 0.03, 0, 0.11); kit.tube(w - 0.02, 0.05, surface('walnut'), 0, TOP - 0.056, 0, w, 64); kit.tube(w - 0.075, 0.008, plain(FELT[this.game], 0.96), 0, TOP - 0.0075, 0, w - 0.075, 64);
    const rail = kit.add(new THREE.TorusGeometry(w - 0.045, 0.034, 14, 72), surface('leather'), 0, TOP - 0.004, 0, PI / 2); rail.scale.z = 0.62; kit.tube(w + 0.004, 0.01, glow('#d93848', 2.2), 0, TOP - 0.052, 0, w + 0.004, 64);
    for (let i = 0; i < ring.n + (ring.dealer ? 1 : 0); ++i) { const p = ring.ways(i).out.multiplyScalar(ring.out); kit.tube(0.17, 0.06, surface('leather'), p.x, STOOL - 0.06, p.z, 0.16); kit.tube(0.024, STOOL - 0.06, plain('#c9ccd2', 0.2, 1), p.x, 0, p.z); kit.tube(0.18, 0.014, plain('#c9ccd2', 0.2, 1), p.x, 0, p.z); } }
    const seat = ring.ways(max(0, you)), at = this.origin.clone().addScaledVector(seat.out, ring.out); if (you >= 0) this.world.sitDown({ x: at.x, z: at.z, a: ring.angle(you) + PI, y: STOOL }); this.world.prepare(); return true;
  }
  /** Who's there. People come in one at a time, so that making them never holds up the sound. */
  seat(list, people) {
    this.people = list; const want = new Map(); list.forEach((s, i) => { if (!s) return; const person = people.find(p => p.id === s.id); want.set(i, { id: s.id, look: s.bot || s.dealer ? { ...lookFor(undefined, CAST[s.name]?.[0] ?? s.name), ...CAST[s.name]?.[1] } : lookFor(person?.avatar, s.id) }); });
    if (this.staff) want.set(this.house, { id: 'house', look: this.staff.look });
    for (const [i, s] of this.sitters) { const w = want.get(i); if (!w || JSON.stringify(w.look) !== s.look) { s.dispose(); this.sitters.delete(i); } }
    this.queue = [...want].filter(([i]) => !this.sitters.has(i)).sort((a, b) => (b[0] === this.you) - (a[0] === this.you));
  }
  hides(id, p) { return this.people?.some(s => s?.id === id) || hypot(p.x - this.origin.x, p.z - this.origin.z) < this.ring.out + 0.35; }

  // What changed -------------------------------------------------------------------------------------------------
  clear() { for (const p of [...this.list.values(), ...this.leaving]) this.drop(p); this.list.clear(); this.leaving.clear(); this.last = null; }
  drop(p) { p.mesh.removeFromParent(); if (p.kind === 'puck' || p.kind === 'lamp' || p.kind === 'stack') p.mesh.traverse(o => { if (o.userData.own) { o.geometry.dispose(); o.material.dispose?.(); } }); }
  make(w) {
    let mesh; const own = (g, m) => { const o = new THREE.Mesh(g, m); o.userData.own = true; o.castShadow = o.receiveShadow = true; return o; };
    if (w.kind === 'chips') mesh = chips(w.n);
    else if (w.kind === 'stack') { mesh = new THREE.Group(); const body = own(new THREE.BoxGeometry(CARD[0], CARD[1], 1), new THREE.MeshStandardMaterial({ color: w.of === 'strip' ? '#1b2228' : '#f0ece2', roughness: 0.7 })), top = face(w.of ?? 'card', null); mesh.add(body, top); mesh.userData.set = n => { const t = max(0.0008, n * 0.0007); body.scale.z = t; body.position.z = t / 2; top.position.z = t + 0.0006; mesh.visible = n > 0; }; mesh.userData.set(w.n); }
    else if (w.kind === 'puck') mesh = own(new THREE.CylinderGeometry(0.026, 0.026, 0.008, 28).rotateX(PI / 2).translate(0, 0, 0.004), new THREE.MeshStandardMaterial({ color: '#a8a49a', roughness: 0.5 }));
    else if (w.kind === 'lamp') { mesh = own(new THREE.RingGeometry(0.082, 0.089, 48), new THREE.MeshBasicMaterial({ color: INK[w.colour][0], toneMapped: false })); mesh.castShadow = false; }
    else mesh = face(w.kind, w.face);
    this.group.add(mesh); return { mesh, kind: w.kind, face: w.face, p: V(), q: new THREE.Quaternion() };
  }
  /** Something new from the server. */
  hear(view, list, people, lifted) {
    if (!this.arrange(view) && this.heard === view && this.lifted === String(lifted)) return; const seats = JSON.stringify(list) + people.length; if (seats !== this.seats || !this.sitters.size) { this.seats = seats; this.seat(list, people); } if (this.heard?.phase === 'on' && view.phase !== 'on' && ['knock', 'caught'].includes(view.last?.how) && view.last.by !== null) this.knock(view.last.by); this.heard = view; this.lifted = String(lifted);
    this.turn = typeof view.turn === 'object' ? view.turn?.seat ?? null : view.turn; if (view.turn === null && view.phase === 'playing') this.turn = this.ring.n;
    const lay = pieces(this.game, view, this.ring, this.memory, lifted), first = !this.last, next = new Map(lay.pieces.map(p => [p.key, p])), out = new Map([...this.list].filter(([k]) => !next.has(k))), fresh = [], moved = []; this.last = lay;
    this.holding = new Set(this.game === 'dominoes' ? [] : lay.pieces.filter(p => /^hand/.test(p.grp)).map(p => Number(p.grp.slice(4))));
    for (const w of lay.pieces) {
      w.q ??= new THREE.Quaternion(); let one = this.list.get(w.key);
      if (!one) {
        const same = [...out].filter(([, o]) => o.grp === w.src && o.kind === w.kind), from = same.find(([, o]) => o.face === w.face) ?? same.find(([, o]) => !o.face) ?? same.at(-1);
        if (from) { out.delete(from[0]); this.list.delete(from[0]); one = from[1]; one.came = one.grp; }
        else { one = this.make(w); const s = /^hand(\d+)/.exec(w.src ?? ''), a = s ? this.ring.fan(Number(s[1]), 0, 1) : [...this.list.values()].find(o => o.grp === w.src) ?? lay.from[w.src === 'yard' ? 'deck' : w.src] ?? { p: w.p, q: w.q }; one.p.copy(a.p); one.q.copy(a.q); one.came = w.src ?? null; }
        this.list.set(w.key, one); fresh.push([one, w]);
      } else if (one.to && (one.to.p.distanceToSquared(w.p) > 1e-6 || abs(one.to.q.dot(w.q)) < 0.9999)) moved.push([one, w]);
      if (one.face !== w.face && ['card', 'strip', 'bone'].includes(w.kind)) { one.hides = w.face === null && w.grp.startsWith('won'); if (!one.hides) turnFace(one.mesh, w.kind, w.face); } if (one.n !== w.n && one.n !== undefined && w.kind === 'chips') { this.drop(one); const m = this.make(w); one.mesh = m.mesh; } if (w.kind === 'stack') one.mesh.userData.set(w.n); if (w.kind === 'lamp') one.mesh.material.color.set(INK[w.colour][0]);
      Object.assign(one, { key: w.key, face: w.face, n: w.n, grp: w.grp, tap: w.tap, big: w.big ?? 1, to: { p: w.p, q: w.q } });
    }
    const t = this.time; if (first) { for (const [one, w] of [...fresh, ...moved]) { if (!w.src || /^hand/.test(w.src)) { one.p.copy(w.p); one.q.copy(w.q); } else this.glide(one, w, t, 0.4); } }
    else {
      for (const [one, w] of moved) this.glide(one, w, t, 0.28);
      const dealt = fresh.filter(([one, w]) => /^hand/.test(w.grp) && !/^hand/.test(one.came ?? '')), many = dealt.length > 2; if (many) this.deal(dealt, lay); let wait = 0;
      for (const [one, w] of fresh) {
        const s = this.sitters.get(w.by); if (/^hand/.test(w.grp)) { if (!many || !dealt.some(d => d[0] === one)) s && one.came !== w.grp ? this.draw(s, one, w) : this.glide(one, w, t, 0.3); }
        else if (w.grp.startsWith('won') || !s || w.loud === undefined) this.glide(one, w, t, 0.4, w.grp.startsWith('won') ? 0.35 : 0); else { this.play(s, one, w, wait); if (one.came === 'deck' || one.came === s.last) wait += 0.3; s.last = one.came; }
      }
    }
    for (const [k, one] of out) { this.list.delete(k); const to = lay.gone[one.grp]; this.leaving.add(one); const end = to !== null && to !== undefined && to >= 0 ? { p: this.ring.at(to, this.ring.wide - 0.2, one.kind === 'chips' ? 0.27 : -0.27), q: one.kind === 'chips' ? one.q.clone() : this.ring.flat(to, 0, true) } : { p: one.p.clone().multiplyScalar(0.4).setY(TOP - 0.01), q: one.q.clone() }; this.glide(one, end, t, 0.45, to === undefined ? 0 : 0.2); one.gone = true; }
    const sweep = lay.gone.trick ?? lay.gone.bets; if ([...out.values()].some(o => o.grp === 'trick' || o.grp === 'bets') && sweep >= 0 && this.sitters.has(sweep)) this.sweep(this.sitters.get(sweep), lay.gone.trick === undefined ? 0.27 : -0.27);
  }

  // How hands do it ----------------------------------------------------------------------------------------------
  glide(one, w, t, dur, wait = 0) { one.mesh.visible = true; one.track = new Track([{ t, p: one.p.clone(), q: one.q.clone() }, { t: t + wait, p: one.p.clone(), q: one.q.clone() }, { t: t + wait + dur, p: w.p, q: w.q, lift: 0.015 }]); }
  pinch(s, q) { const w = s.ways, top = V(0, 1, 0).applyQuaternion(q); return held(w.on.clone().multiplyScalar(0.6).addScaledVector(w.right, -0.55).addScaledVector(top, -0.2), w.on.clone().multiplyScalar(0.35).addScaledVector(w.right, -0.7).addScaledVector(UP, -0.4)); }
  /** Takes it, lifts it, and brings it down on the table: gently, or hard enough to make the others' chips jump. */
  play(s, one, w, wait = 0) {
    one.mesh.visible = true; const t = max(this.time + wait, min(this.time + 0.5, s.busy)), loud = w.loud ?? 0.4, high = 0.07 + 0.24 * loud, hit = s.within(w.p), flat = held(w.p.clone().sub(this.ring.at(s.i, this.ring.out)).setY(0), V(0, -1, 0)), palm = hit.clone().setY(hit.y + 0.012), lifted = hit.clone().addScaledVector(s.ways.on, -0.07).setY(TOP + high), from = one.p.clone(), q = one.q.clone(), grab = this.pinch(s, q), tight = [0.42, 0.5, 0.7], open = [0.05, 0.08, 0.15];
    const [a, b, c, d] = [0.2, 0.2 + 0.16 + loud * 0.07, 0.2 + 0.16 + loud * 0.07 + 0.09, 0.62 + loud * 0.07].map(n => t + n), mid = q.clone().slerp(w.q, 0.6); s.busy = d;
    one.track = new Track([{ t: this.time, p: from, q }, { t: a, p: from, q }, { t: b, p: lifted, q: mid }, { t: c, p: hit, q: w.q, ease: 'hit', hit: () => this.bang(one, w, hit, loud) }, { t: d, p: w.p, q: w.q, ease: 'out' }]);
    const above = palm.clone().setY(palm.y + 0.09 + loud * 0.05), rest = s.rest('R');
    s.move('R', [{ t: a, p: from, q: grab, curl: open }, { t: b, p: lifted.clone().setY(lifted.y + 0.012), q: grab.clone().slerp(flat, 0.75), curl: tight }, { t: c, p: palm, q: flat, ease: 'hit', curl: open }, { t: c + 0.12 + loud * 0.1, p: palm, q: flat, curl: open }, { t: c + 0.32 + loud * 0.1, p: above.lerp(rest.p, 0.5), q: flat, curl: rest.curl }, { t: c + 0.6 + loud * 0.1, p: rest.p, q: rest.q, curl: rest.curl }]);
  }
  bang(one, w, at, loud) {
    const bone = one.kind === 'bone', chip = one.kind === 'chips'; this.noise(chip ? 'chips' : bone ? 'clack' : loud > 0.6 ? 'slap' : 'lay', chip ? 0.5 : 0.3 + loud * 0.7, at); if (bone && loud > 0.8) this.noise('slap', 0.8, at);
    if (loud > 0.6 && !chip) { this.shake = max(this.shake, loud); this.bumps.push({ t: this.time, at, loud, not: one }); }
  }
  noise(name, loud, at) { if (!this.ui.quiet()) sound(name, loud, at ? at.dot(this.ring.ways(this.ring.me).right) : 0); }
  /** Takes one from the middle and puts it among the others in the hand. */
  draw(s, one, w) {
    one.mesh.visible = true; const t = max(this.time, min(this.time + 0.4, s.busy)), from = one.p.clone(), q = one.q.clone(), take = s.within(from), flat = held(from.clone().sub(this.ring.at(s.i, this.ring.out)).setY(0), V(0, -1, 0)), rest = s.rest('R'), near = w.p.clone(); s.busy = t + 0.75;
    one.track = new Track([{ t: this.time, p: from, q }, { t: t + 0.3, p: from, q, hit: () => this.noise(one.kind === 'bone' ? 'clack' : 'slide', 0.4, from) }, { t: t + 0.42, p: take.clone().setY(take.y + 0.04), q }, { t: t + 0.8, p: w.p, q: w.q, lift: 0.06 }]);
    s.move('R', [{ t: t + 0.27, p: take.clone().setY(take.y + 0.012), q: flat, curl: [0.1, 0.12, 0.2] }, { t: t + 0.42, p: take.clone().setY(take.y + 0.052), q: flat, curl: [0.42, 0.5, 0.7] }, { t: t + 0.8, p: near, q: this.pinch(s, w.q), curl: [0.42, 0.5, 0.7], lift: 0.06 }, { t: t + 1.2, p: rest.p, q: rest.q, curl: rest.curl }]);
  }
  /** A whole deal: round and round from the dealer's hand, a card at a time. */
  deal(list, lay) {
    const s = this.sitters.get(lay.dealer), t = this.time + 0.25, by = new Map(); for (const d of list) { const k = d[1].grp; if (!by.has(k)) by.set(k, []); by.get(k).push(d); } const order = []; for (let i = 0; order.length < list.length; ++i) for (const all of by.values()) if (all[i]) order.push(all[i]);
    const gap = min(0.09, 2.2 / order.length), start = lay.from.deck; order.forEach(([one, w], i) => { const from = start?.p ?? one.p, q = start?.q ?? one.q, at = t + i * gap, seat = Number(w.grp.slice(4)), stop = this.ring.at(seat, this.ring.wide - 0.24, 0, 0.004 + i * 0.0002); one.p.copy(from); one.q.copy(q); one.mesh.visible = false; one.track = new Track([{ t: this.time, p: from.clone(), q: q.clone() }, { t: at, p: from.clone(), q: q.clone(), hit: () => { one.mesh.visible = true; if (i % 2 === 0 || gap > 0.06) this.noise('lay', 0.28, stop); } }, { t: at + 0.24, p: stop, q: this.ring.flat(seat, sin(i * 7) * 0.25, true), ease: 'out', lift: 0.02 }, { t: t + order.length * gap + 0.3, p: stop, q: this.ring.flat(seat, sin(i * 7) * 0.25, true) }, { t: t + order.length * gap + 0.75, p: w.p, q: w.q, lift: 0.04 }]); });
    if (!s || !start) return; const keys = [], flat = held(s.ways.on, V(0, -1, 0)), base = s.within(start.p).setY(start.p.y + 0.02), beat = max(0.16, gap); for (let at = t, i = 0; at < t + order.length * gap; at += beat, ++i) { const seat = Number(order[min(order.length - 1, Math.floor((at - t) / gap))][1].grp.slice(4)), way = this.ring.at(seat, 0.4).sub(base).setY(0).normalize(); keys.push({ t: at, p: base, q: flat, curl: [0.4, 0.5, 0.6] }, { t: at + beat * 0.45, p: base.clone().addScaledVector(way, 0.1).setY(base.y + 0.025), q: held(way, V(0, -1, 0)), curl: [0.05, 0.1, 0.1] }); }
    const rest = s.rest('R'); keys.push({ t: t + order.length * gap + 0.4, p: rest.p, q: rest.q, curl: rest.curl }); s.move('R', keys); s.busy = t + order.length * gap;
  }
  sweep(s, side) { const t = this.time, flat = held(s.ways.on, V(0, -1, 0)), rest = s.rest('R'), to = s.within(V(0, TOP + 0.015, 0)); s.move('R', [{ t: t + 0.2, p: to, q: flat, curl: [0.1, 0.1, 0.2] }, { t: t + 0.65, p: this.ring.at(s.i, this.ring.wide - 0.2, side, 0.02), q: flat, curl: [0.3, 0.3, 0.3] }, { t: t + 1, p: rest.p, q: rest.q, curl: rest.curl }]); this.noise('slide', 0.35, to); }
  /** Two knocks on the wood. */
  knock(i) { const s = this.sitters.get(i); if (!s) return; const t = this.time, rest = s.rest('R'), at = this.ring.at(i, this.ring.wide - 0.2, 0.12, 0.03), up = at.clone().setY(at.y + 0.09), q = held(s.ways.on, V(0, -1, 0)), fist = [1, 1, 0.8]; s.move('R', [{ t: t + 0.2, p: up, q, curl: fist }, { t: t + 0.27, p: at, q, curl: fist, ease: 'hit', hit: () => { this.noise('knock', 0.9, at); this.shake = 0.6; } }, { t: t + 0.36, p: up, q, curl: fist }, { t: t + 0.44, p: at, q, curl: fist, ease: 'hit' }, { t: t + 0.9, p: rest.p, q: rest.q, curl: rest.curl }]); }

  // Every frame --------------------------------------------------------------------------------------------------
  step(dt) {
    this.time += dt; this.lit(); const { time } = this, { camera } = this.world;
    if (this.queue.length && time - (this.came ?? -1) > 0.12) { this.came = time; const [i, { look }] = this.queue.shift(); const one = new Sitter(this, i, look, i === this.house ? 0 : 0.08); this.sitters.set(i, one); if (i !== this.you && time > 1.6 && !this.still) one.arrive(); if (one.stands) { one.tie = this.staff.tieFor(one.character); one.character.feel('happy'); } this.world.prepare(); }
    for (const set of [this.list.values(), this.leaving]) for (const one of [...set]) {
      if (one.track?.at(time, one.p, one.q)) { one.track = null; if (one.hides) { one.hides = false; turnFace(one.mesh, one.kind, null); } if (one.gone) { this.drop(one); this.leaving.delete(one); continue; } }
      one.mesh.position.copy(one.p); one.mesh.quaternion.copy(one.q); one.size = (one.size ?? 1) + ((one.big ?? 1) - (one.size ?? 1)) * (1 - exp(-dt * 9)); if (!['stack', 'lamp'].includes(one.kind)) one.mesh.scale.setScalar(one.size); const lift = one === this.at && this.ui.may(one.tap) ? 1 : 0; one.lift = (one.lift ?? 0) + (lift - (one.lift ?? 0)) * (1 - exp(-dt * 18)); if (one.lift > 0.01) one.mesh.position.addScaledVector(one.grp.startsWith('hand') ? V(0, 1, 0).applyQuaternion(one.q) : UP, one.lift * 0.016);
      if (!one.track && !/^hand/.test(one.grp)) for (const b of this.bumps) { const s = (time - b.t) / 0.13; if (s < 1 && b.not !== one) one.mesh.position.y += sin(PI * s) * 0.013 * b.loud * exp(-one.p.distanceTo(b.at) * 2.6); }
    }
    this.bumps = this.bumps.filter(b => time - b.t < 0.2); for (const s of this.sitters.values()) { s.tie?.fit(); s.step(dt, this.ui.voice(this.people?.[s.i]?.id), this.world?.mouths?.get(this.people?.[s.i]?.id)); }
    this.shake *= exp(-dt * 11); this.look(camera, dt); this.showPlates(camera);
  }
  /** Looking ahead means looking between the middle and whoever is there: a dealer isn't opposite everybody, and two at a table for six sit side by side. */
  get home() { const { ring } = this, others = ring.dealer ? [ring.n] : (this.people ?? []).flatMap((s, i) => s && i !== ring.me ? [i] : []); if (this.staff && !ring.dealer && others.length < 2) others.push('house'); if (!others.length) return 0; const to = others.reduce((p, i) => p.add(ring.at(i, 0.3).setY(0).divideScalar(others.length)), V()).sub(ring.at(ring.me, ring.out).setY(0)), a = Math.atan2(-to.x, -to.z) - ring.angle(ring.me); return Math.atan2(sin(a), cos(a)); }
  look(c, dt) {
    const w = this.ring.ways(this.ring.me), o = this.origin, me = this.sitters.get(this.you), over = this.over || this.you < 0, lean = over ? 0 : me?.lean ?? 0, eye = over ? this.ring.at(this.ring.me, this.you < 0 ? this.ring.out + 0.5 : 0.5, 0, this.you < 0 ? 1 : 1.16) : this.ring.at(this.ring.me, this.ring.out + 0.02 - lean * 0.1, 0, EYE - TOP + 0.03 - lean * 0.03); eye.add(o);
    this.eye ??= eye.clone(); this.eye.lerp(eye, 1 - exp(-dt * 8)); if (this.covers === undefined || this.time - this.covers.t > 0.3) this.covers = { t: this.time, n: over ? 0 : clamp(this.ui.covers() - 0.06, 0, 0.3), now: this.covers?.now ?? 0 }; this.covers.now += (this.covers.n - this.covers.now) * (1 - exp(-dt * 6));
    const yaw = this.ring.angle(this.ring.me) + this.yaw + (over ? 0 : this.turned = (this.turned ?? this.home) + (this.home - (this.turned ?? this.home)) * (1 - exp(-dt * 4))), pitch = clamp(this.pitch + this.covers.now * c.fov * PI / 180 + (this.you < 0 ? 0.2 : over ? 0.78 : 0), -0.7, 1.5), fov = clamp(clamp(2 * Math.atan(0.93 / c.aspect) * 180 / PI, 58, 80) * this.zoom, 26, 88); if (abs(c.fov - fov) > 0.05) { c.fov += (fov - c.fov) * (1 - exp(-dt * 10)); c.updateProjectionMatrix(); }
    this.beside(c, dt); c.position.copy(this.eye); if (!this.still) c.position.y -= sin(this.time * 70) * this.shake * 0.006; c.lookAt(V(-sin(yaw) * cos(pitch), -sin(pitch), -cos(yaw) * cos(pitch)).add(c.position));
  }
  /** While the game is being set up, whoever deals is in the middle of what its panel leaves free. */
  beside(c, dt) {
    const { clientWidth: W, clientHeight: H } = this.world.canvas, way = this.ui.beside?.() ?? [0, 0], now = this.moved ??= [...way]; for (const i of [0, 1]) { now[i] += (way[i] - now[i]) * (this.still ? 1 : 1 - exp(-dt * 7)); if (abs(now[i] - way[i]) < 0.0005) now[i] = way[i]; }
    if (now[0] || now[1]) { c.setViewOffset(W, H, W * now[0], H * now[1], W, H); this.offset = true; } else if (this.offset) { this.offset = false; c.clearViewOffset(); }
  }
  /** Names lie at the table's edge, in front of whoever they belong to. The house's own dealer has it overhead, because their hands are at work there. They're part of the page, so they stay sharp and can be read aloud. */
  showPlates(c) {
    const box = this.world.canvas, w = box.clientWidth, h = box.clientHeight; for (const el of this.ui.plates()) { const i = el.dataset.seat === 'house' ? 'house' : Number(el.dataset.seat), up = this.staff && (i === 'house' || i === this.house) ? this.sitters.get(this.house) : null, p = (up ? up.head_() : this.ring.at(i, this.ring.wide - 0.03, 0, 0).add(this.origin)).project(c); const shown = p.z < 1 && abs(p.x) < 1.25 && abs(p.y) < (up ? 1.6 : 1.1); el.style.visibility = shown ? 'visible' : 'hidden'; if (shown) el.style.transform = `translate(-50%, ${up ? -100 : -35}%) translate(${clamp((p.x + 1) / 2 * w, 62, w - 62).toFixed(1)}px, ${(up ? max(100, (1 - p.y) / 2 * h) : (1 - p.y) / 2 * h).toFixed(1)}px)`; }
  }

  // What you do --------------------------------------------------------------------------------------------------
  find(e) { const ray = this.world.aim(e), hits = ray.intersectObjects([...this.list.values()].filter(o => o.tap && o.mesh.visible).map(o => o.mesh), true); for (const h of hits) for (const one of this.list.values()) { let m = h.object; while (m && m !== one.mesh) m = m.parent; if (m) return one; } return null; }
  pointer(e, what) {
    if (what === 'down') { this.held = { x: e.clientX, y: e.clientY, moved: 0 }; return; }
    if (what === 'cancel') { this.held = null; return; }
    if (what === 'move') { if (this.held) { const dx = e.clientX - this.held.x, dy = e.clientY - this.held.y; this.held.x = e.clientX; this.held.y = e.clientY; this.held.moved += abs(dx) + abs(dy); if (this.held.moved > 6) { this.yaw = clamp(this.yaw + dx * 0.0042, -2.6, 2.6); this.pitch = clamp(this.pitch - dy * 0.0036, -0.7, 1.25); } return; } this.point(this.find(e)); return; }
    const was = this.held; this.held = null; if (!was || was.moved > 6) return; const one = this.find(e); if (one && this.ui.may(one.tap)) this.ui.tap(one.tap);
  }
  /** Raises what the mouse or the keyboard is on. */
  point(one) { this.at = one; this.world.canvas.style.cursor = one && this.ui.may(one.tap) ? 'pointer' : ''; }
  pointAt(tap) { this.point(tap ? [...this.list.values()].find(o => o.tap === tap) ?? null : null); }
  key(e) { if (e.code === 'KeyC') { this.over = !this.over; this.eye = null; this.ui.changed(); } }
  nearer(way) { this.zoom = clamp(this.zoom * (1 + way * 0.08), 0.42, 1.25); }
  turnBy(yaw, pitch) { this.yaw = clamp(this.yaw - yaw, -2.6, 2.6); this.pitch = clamp(this.pitch - pitch, -0.7, 1.25); }
  /** Somebody who deals on their feet is taller than anybody sitting, so from here one looks up a little more. */
  straight() { this.yaw = 0; this.pitch = this.staff ? 0.25 : 0.36; this.zoom = this.staff ? 1.06 : 1; }
  dispose() { if (this.gone) return; this.gone = true; for (const s of this.sitters.values()) s.dispose(); this.clear(); this.furniture.traverse(o => o.geometry?.dispose()); this.group.removeFromParent(); this.dimmed.forEach(back => back()); this.unlit(); if (this.cleared) this.cleared.visible = true; this.staff?.hide(false); this.world.canvas.style.cursor = ''; if (this.offset) this.world.camera.clearViewOffset(); this.world.seatAt(null); this.world.stand(); this.world.prepare(); }
}
