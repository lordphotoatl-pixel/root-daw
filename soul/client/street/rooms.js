// Where it all stands: Tico Rico's can and Dapper Dayo's table in the back alley, and the vending machine in the arcade.
// Both rooms are open to everybody, so both start out ordinary: a shut trash can beside an empty crate, and a machine with five drinks. Dayo and his CDs are for everybody. `room.street.grown(true)` is only
// called when the server has said that this person is 18 or older and wants to see it.
import * as THREE from 'three';
import { Dealer, trashCan, canLid, stand } from './dealer.js'; import { Vending, VENDING } from './vending.js'; import { Dayo } from './dayo.js'; import { melt } from './goods.js';
export const CAN_AT = { x: -5.9, z: 4.2, a: Math.PI }, MACHINE_AT = { x: 2.75, z: -6.05, a: 0 }, DAYO_AT = { x: -2.55, z: 4.2, a: Math.PI };
const apart = g => { g.traverse(o => { if (o.isMesh) o.userData.apart = true; }); return g; };
export function putTico(room) {
  const at = CAN_AT, group = new THREE.Group(); group.position.set(at.x, 0, at.z); group.rotation.y = at.a; room.group.add(group); room.walls.push([at.x - 1.06, at.z - 0.42, at.x + 0.42, at.z + 0.8]);
  const shut = new THREE.Group(), can = trashCan(), lid = canLid(), crate = stand(); for (const o of Object.values(crate.goods)) o.drop(); crate.children.at(-1).visible = false; can.peel.visible = false; lid.position.y = 0.925; crate.position.set(0.72, 0, 0.12); crate.rotation.y = -0.22; shut.add(can, lid, crate); melt(shut); group.add(apart(shut));
  for (const [c, much, x, y, z, far] of [['#ffd9b8', 5, 0.35, 1.95, 2.2, 5.5], ['#9ec3ff', 3, -1.6, 2.3, 1.5, 5]]) { const l = new THREE.PointLight(c, much, far, 1.8); l.position.set(x, y, z); group.add(l); }
  // Dapper Dayo and his table of CDs, for everybody. In the plan view there's nobody to draw, but he can be walked up to just the same.
  const by = DAYO_AT, side = new THREE.Group(); side.position.set(by.x, 0, by.z); side.rotation.y = by.a; room.group.add(side); room.walls.push([by.x - 1.6, by.z - 0.45, by.x + 0.36, by.z + 0.55]); room.things.push({ thing: 'dayo', key: 'dayo:0', use: true, words: 'Talk to Dapper Dayo', reach: 1.5, colour: '#5b8cff', box: [by.x - 1.55, by.z - 0.4, by.x + 0.32, by.z + 0.5] });
  { const l = new THREE.PointLight('#ffe2c0', 4.5, 5.5, 1.8); l.position.set(0.2, 2.15, 1.7); side.add(l); }
  let tico = null, dayo = null, away = false, beat = null, open = false; const thing = { thing: 'tico', key: 'tico:0', use: true, words: 'Talk to Tico Rico', reach: 1.5, colour: '#f0b73c', box: [at.x - 1.0, at.z - 0.4, at.x + 0.4, at.z + 0.5] };
  room.street = { get tico() { return tico; }, get dayo() { return dayo; }, thing,
    /** While you spar with him he isn't at his table. `to` is how the CD in his stereo is going: a function that gives 0 to 1, or null. */
    away(is) { away = is; if (dayo) dayo.who.visible = !is; }, playing(to) { beat = to; },
    /** Says whether anything changed. In the plan view he can be walked up to and talks, but there's nobody to draw. */
    grown(on, flat = false) { const first = !flat && !dayo; if (first) { dayo = new Dayo(); dayo.who.visible = !away; side.add(apart(dayo.group)); } if (open === !!on) return first; open = !!on; if (on) { if (!flat) { tico = new Dealer(); group.add(apart(tico.group)); } room.things.push(thing); } else { tico?.dispose(); tico = null; room.things.splice(room.things.indexOf(thing), 1); } shut.visible = !tico; return true; } };
  const eyes = new THREE.Vector3(); const step = (one, at, dt, people, more) => { let near = 99, who = null; for (const p of people?.values() ?? []) { const d = Math.hypot(p.x - at.x, p.z - at.z); if (d < near) { near = d; who = p; } } if (who) eyes.set(who.x, (who.y ?? 0) + (who.avatar?.character?.height ?? 1.75) * 0.9, who.z); one.update(dt, { near, eyes: near < 5 ? eyes : null, distance: Math.min(near, 9), ...more }); };
  room.moving.push((t, music, dt, people) => { if (tico) step(tico, at, dt, people); if (dayo) step(dayo, by, dt, people, { beat: beat?.() ?? null }); });
  const own = room.dispose.bind(room); room.dispose = () => { tico?.dispose(); dayo?.dispose(); own(); }; return room;
}
export function putMachine(room) {
  const at = MACHINE_AT, one = new Vending(), { w, d } = VENDING; one.group.position.set(at.x, 0, at.z); room.group.add(one.group); const box = [at.x - w / 2, at.z - d / 2, at.x + w / 2, at.z + d / 2]; room.walls.push(box); room.things.push({ thing: 'vending', key: 'vending:0', use: true, words: 'Get something out of the machine', reach: 0.9, colour: '#ff4964', box });
  let open = false; room.street = { machine: one, grown(on) { if (open === !!on) return false; open = !!on; one.stock(open ? 'grown' : 'open'); return true; } }; room.moving.push((t, music, dt) => one.update(dt)); const own = room.dispose.bind(room); room.dispose = () => { one.dispose(); own(); }; return room;
}
