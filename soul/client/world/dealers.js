// The dealers of the Soul Casino. Every table has one of its own. With nobody playing they shuffle, spread and wash the cards, and look up at whoever comes near;
// in a game they stand across the table and do the dealing. How cards and hands get about is the table's own work (tabletop.js).
import * as THREE from 'three';
import { Sitter } from './tabletop.js';
import { Ring, TOP } from './tablelay.js';
import { face } from './faces.js';
import { FELTS } from './casinotables.js';
import { lookFor, STARTS } from '../characters/look.js';

const { sin, cos, PI, min, max, hypot } = Math, V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z), clamp = v => min(1, max(0, v)), soft = v => { const t = clamp(v); return t * t * (3 - 2 * t); };
const { man: M, woman: W } = STARTS, plainly = { hat: 0, over: 0, pattern: 0, overPattern: 0, legPattern: 0, cans: 0, grill: 0, dye: 0, carried: 1, tuck: 1, glasses: 0, stance: 0, wear: 8, legs_: 20, metal: 0, spots: 0 };
/** Who deals what. Made up for the casino: everybody in a shirt and a bow tie, nobody alike. */
export const DEALERS = {
  blackjack: { name: 'Simone', tie: '#d93848', look: { ...W, ...plainly, skin: '#6f452b', hair: '#17120f', eyes: '#4a2c17', style: 34, top: '#e8e5de', bottom: 11, legs: '#1e2027', shoe: 10, shoes: '#17181c', extra: '#23252e', paint: 3, chains: 0, pierced: 16, hands: 5, weight: 46, height: 14, shape: 7, lips: 60 } },
  poker: { name: 'Augustus', tie: '#c79a56', look: { ...M, ...plainly, skin: '#472b1c', hair: '#8a8d95', eyes: '#4a2c17', style: 22, beard: 5, top: '#8ea3bd', bottom: 12, legs: '#1e2027', shoe: 2, shoes: '#17181c', extra: '#23252e', glasses: 1, chains: 0, pierced: 0, hands: 5, weight: 62, height: 26, shape: 4 } },
  spades: { name: 'Delphine', tie: '#17181c', look: { ...W, ...plainly, skin: '#b0764c', hair: '#a63d2b', eyes: '#5f7a45', style: 9, top: '#d93848', bottom: 12, legs: '#1e2027', shoe: 8, shoes: '#17181c', extra: '#23252e', paint: 2, chains: 0, pierced: 8, hands: 6, weight: 58, height: 6, shape: 6 } },
  tonk: { name: 'Terrell', tie: '#d93848', look: { ...M, ...plainly, skin: '#84532f', hair: '#17120f', eyes: '#4a2c17', style: 26, beard: 3, top: '#e8e5de', bottom: 12, legs: '#1e2027', shoe: 2, shoes: '#17181c', extra: '#23252e', chains: 0, pierced: 4, hands: 1, weight: 40, height: 20, shape: 5 } },
  mixdown: { name: 'Noelle', tie: '#c79a56', look: { ...W, ...plainly, skin: '#472b1c', hair: '#c79a56', eyes: '#4a2c17', style: 27, top: '#23252e', bottom: 11, legs: '#d93848', shoe: 10, shoes: '#17181c', extra: '#23252e', paint: 3, chains: 0, pierced: 10, hands: 7, weight: 40, height: 18, shape: 2 } },
  dominoes: { name: 'Cyrus', tie: '#17181c', look: { ...M, ...plainly, skin: '#d39b70', hair: '#17120f', eyes: '#6b4423', style: 14, beard: 2, top: '#d93848', bottom: 12, legs: '#1e2027', shoe: 2, shoes: '#17181c', extra: '#23252e', chains: 0, pierced: 0, hands: 1, weight: 74, height: 12, shape: 6 } },
};
export const dealerLook = game => lookFor(DEALERS[game].look, DEALERS[game].name);
const satin = colour => new THREE.MeshStandardMaterial({ color: colour, roughness: 0.38 }), KINDS = { mixdown: 'strip', dominoes: 'bone' }, MANY = 14, HOLD = [0.35, 0.4, 0.5], FLAT = [0.06, 0.1, 0.18];
/** A bow tie at the collar. It goes wherever the neck goes. */
export function bowTie(character, colour) {
  const g = new THREE.Group(), m = satin(colour), wings = new THREE.LatheGeometry([[0.007, 0], [0.012, 0.012], [0.024, 0.036], [0.027, 0.05], [0.022, 0.056], [0, 0.053]].map(p => new THREE.Vector2(...p)), 20); for (const s of [-1, 1]) { const wing = new THREE.Mesh(wings, m); wing.scale.set(1, 1, 0.36); wing.rotation.z = -s * PI / 2; g.add(wing); } g.add(new THREE.Mesh(new THREE.SphereGeometry(0.011, 12, 8), m)); g.children.forEach(o => { o.castShadow = true; }); g.visible = false; character.bone('chest').add(g);
  return { fit() { const { joints: j, bones } = character; if (g.visible || !character.levels[character.shown ?? 1]) return; const at = n => j[bones.indexOf(character.bone(n))], a = at('neck'), b = at('chest'); g.position.set(0, a[1] - b[1] - 0.012, a[2] - b[2] + 0.088); g.rotation.x = -0.25; g.visible = true; }, dispose() { g.traverse(o => o.geometry?.dispose()); m.dispose(); } };
}

/** What they do with their hands, one after the other. Each: how long it takes, its hands' ways, and where card k is after t seconds. */
const TRICKS = {
  spread: { secs: 6.4, start(d, t) { const p = u => d.on(0.46, -0.13 + 0.44 * u, 0.02), q = d.palm(); d.hands('R', [[0.5, p(0), q, HOLD], [1.5, p(1), q, FLAT], [3.7, p(1), q, FLAT], [4.7, p(0), q, HOLD], [5.3]], t); },
    card(d, k, t) { const u = t < 2.5 ? soft(t - 0.5) : 1 - soft(t - 3.7), at = min(u, k / (MANY - 1)); return [-0.13 + 0.44 * at, 0.46 + 0.05 * sin(at * PI), k * 0.0006, 0.35 - at * 0.7]; } },
  wash: { secs: 6.2, start(d, t) { const list = s => { const out = [[0.4, d.on(0.44, s * 0.13, 0.022), d.palm(), FLAT]]; for (let i = 0; i < 12; ++i) { const a = i * PI / 3 * s; out.push([0.7 + i * 0.28, d.on(0.44 + sin(a) * 0.07, s * 0.14 + cos(a) * 0.08, 0.022), d.palm(sin(a) * 0.4), FLAT]); } out.push([4.6, d.on(0.45, s * 0.09, 0.03), d.palm(-s * 0.5), HOLD], [5.1]); return out; }; d.hands('L', list(-1), t); d.hands('R', list(1), t); },
    card(d, k, t) { const out = soft((t - 0.4) / 1) * (1 - soft((t - 3.8) / 0.9)), a = k * 2.4 + t * 1.5 * (k % 2 ? 1 : -1) * out, r = (0.05 + (k % 5) * 0.036) * out; return [cos(a) * r * 1.5, 0.45 + sin(a) * r, k * 0.0006, a * 0.5 * out]; } },
  deal: { secs: 7.2, start(d, t) { const list = []; for (let i = 0; i < 8; ++i) { const s = d.seat(i), way = V(s.x, 0, s.z).sub(d.on(0.5, 0)).setY(0).normalize(), a = 0.4 + i * 0.26; list.push([a, d.on(0.5, 0.02, 0.025), d.palm(), HOLD], [a + 0.12, d.on(0.5, 0.02, 0.045).addScaledVector(way, 0.1), d.palm(), FLAT]); } list.push([3.2]); d.hands('R', list, t); },
    card(d, k, t) { if (k > 7) return [0, 0.5, k * 0.0006, 0]; const u = soft((t - 0.46 - k * 0.26) / 0.3) * (1 - soft((t - 5.2) / 0.8)), s = d.seat(k), side = -s.x, out = -s.z; return [side * u, 0.5 + (out - 0.5) * u, (1 - u) * k * 0.0006 + u * 0.001, u * (k * 1.7 + 0.4)]; } },
  riffle: { secs: 5.6, start(d, t) { const list = s => { const h = u => d.on(0.5, s * (0.045 + u), 0.04), q = d.palm(-s * 0.75), out = [[0.4, h(0), q, HOLD]]; for (const a of [0.8, 2.7]) out.push([a, h(0.05), q, HOLD], [a + 1.0, h(0.03), q, [0.25, 0.3, 0.4]], [a + 1.4, h(0.0), q, HOLD]); out.push([4.9]); return out; }; d.hands('L', list(-1), t); d.hands('R', list(1), t); },
    card(d, k, t) { let side = 0, up = k * 0.0006; for (const a of [0.8, 2.7]) if (t > a - 0.4 && t < a + 1.5) { const open = soft((t - a + 0.4) / 0.4), fall = soft((t - a - 0.1 - k * 0.06) / 0.12), shut = soft((t - a - 1.05) / 0.3), s = k % 2 ? 1 : -1; side = s * (0.05 * open * (1 - fall * 0.35)) * (1 - shut); up += 0.02 * open * (1 - fall); } return [side, 0.5, up, side * 2.2]; } },
  welcome: { secs: 3.4, start(d, t) { d.hands('R', [[0.6, d.on(0.42, 0.36, 0.13), d.open(), [0.05, 0.12, 0.05]], [2.2, d.on(0.4, 0.38, 0.12), d.open(), [0.05, 0.12, 0.05]], [2.9]], t); d.who.character.feel('happy', 3); }, card: (d, k) => [0, 0.5, k * 0.0006, 0] },
};
const ORDER = { cards: ['riffle', 'spread', 'deal', 'wash', 'riffle', 'spread'], bones: ['wash', 'spread', 'wash'] };

export class Dealer {
  constructor(room, game, x, z, n = 0) {
    this.room = room; this.game = game; this.name = DEALERS[game].name; this.away = false; this.time = 0; this.n = n; this.next = 1 + n * 1.7; this.kind = KINDS[game] ?? 'card'; const ring = new Ring(game === 'poker' ? 6 : 4, 0, false, true); ring.wide = FELTS[game][2]; ring.out = ring.wide + 0.2;
    // Enough of a table for somebody to stand at.
    this.table = { ring, origin: V(x, 0, z), group: { parent: room.group }, time: 0, holding: new Set(), turn: null, over: false, house: 'house', mine: () => false, distance: () => this.far }; this.far = 9; this.q = new THREE.Quaternion(); this.m = new THREE.Matrix4(); this.one = V(1, 1, 1);
  }
  get look() { return dealerLook(this.game); }
  tieFor(character) { return bowTie(character, DEALERS[this.game].tie); }
  /** On a wide table they work a little nearer to themselves: an arm is only so long. */
  on(out, side, up = 0) { const { ring } = this.table; return ring.at('house', out + (ring.wide - 0.78) * 0.5, side, up); }
  palm(turn = 0) { const w = this.table.ring.ways('house'); return this.who.lay(w.on.clone().addScaledVector(w.right, -turn)); }
  open() { const w = this.table.ring.ways('house'); return this.who.lay(w.on.clone().multiplyScalar(0.7).addScaledVector(w.right, 0.8), V(0, 1, 0)); }
  seat(i) { const { ring } = this.table, all = ring.n; return ring.at(i % all, ring.wide - 0.3, (i >= all ? 0.05 : -0.03), 0); }
  hands(side, list, t) { this.who.move(side, list.map(([at, p, q, curl]) => { const r = p ? { p, q, curl } : this.who.rest(side); return { t: t + at, p: r.p, q: r.q, curl: r.curl }; })); }
  make() {
    this.who = new Sitter(this.table, 'house', dealerLook(this.game), 0); this.tie = this.tieFor(this.who.character); this.who.character.feel('happy'); this.who.character.group.userData.living = true;
    const back = face(this.kind, null); this.pack = new THREE.InstancedMesh(back.geometry, back.material, MANY); this.pack.castShadow = this.pack.receiveShadow = true; this.pack.position.copy(this.table.origin); this.pack.frustumCulled = false; this.room.group.add(this.pack);
  }
  hide(on) { this.away = on; if (this.who) this.who.character.group.visible = this.pack.visible = !on; }
  step(dt, eye, people) {
    if (this.away || !this.who) return; const { origin } = this.table; this.far = hypot(eye.x - origin.x, eye.z - origin.z); this.time += dt; this.table.time = this.time; this.tie.fit();
    let near = null, best = 3.4; for (const p of people?.values() ?? []) { const d = hypot(p.x - origin.x, p.z - origin.z); if (d < best) { best = d; near = p; } }
    const c = this.who.character; if (near && !this.met) { c.feel('happy', 4); this.next = min(this.next, this.time + 0.3); this.greet = true; } this.met = !!near; c.lookAt(near && !(this.trick && this.trick !== TRICKS.welcome && sin(this.time * 0.9) < -0.2) ? (this.seen ??= V()).set(near.x, 1.5, near.z) : (this.down ??= this.on(0.35, 0, 0).add(origin)));
    if (!this.trick && this.time > this.next) { const list = ORDER[this.kind === 'bone' ? 'bones' : 'cards']; this.trick = TRICKS[this.greet ? 'welcome' : list[this.n++ % list.length]]; this.greet = false; this.since = this.time; this.trick.start(this, this.time); }
    const t = this.time - (this.since ?? 0); if (this.trick && t > this.trick.secs) { this.trick = null; this.next = this.time + 1.2 + (this.n * 7 % 5) * 0.5; }
    if (this.far < 14) for (let k = 0; k < MANY; ++k) { const [side, out, up, spin] = (this.trick ?? TRICKS.riffle).card(this, k, this.trick ? t : 0); this.pack.setMatrixAt(k, this.m.compose(this.on(out, side, 0.002 + up * (this.kind === 'bone' ? 0 : 1) + (this.kind === 'bone' ? 0.006 + (hypot(side) < 0.02 && !this.trick ? k * 0.0105 : 0) : 0)), this.table.ring.flat('house', spin, true), this.one)); } this.pack.instanceMatrix.needsUpdate = true;
    this.who.step(dt, 0, undefined);
  }
  dispose() { this.gone = true; this.tie?.dispose(); this.who?.dispose(); this.pack?.dispose(); }
}
/** Puts them to work. They come one at a time, whoever is nearest first, so making them never holds up the sound. */
export function staff(room, tables) {
  room.dealers = tables.map(([game, x, z], i) => new Dealer(room, game, x, z, i)); let wait = 0; (room.ends ??= []).push(() => room.dealers.forEach(d => d.dispose()));
  room.moving.push((t, level, dt = 0.03, people) => { const eye = room.eye ?? V(0, 1.6, 4); if ((wait -= dt) < 0) { const left = room.dealers.filter(d => !d.who && !d.away).sort((a, b) => hypot(a.table.origin.x - eye.x, a.table.origin.z - eye.z) - hypot(b.table.origin.x - eye.x, b.table.origin.z - eye.z)); if (left.length) { left[0].make(); wait = 0.25; } } for (const d of room.dealers) d.step(dt, eye, people); });
}
