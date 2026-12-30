import { headOf } from '../characters/picture.js';
// The same room from above, drawn as a floor plan: for computers without a graphics card, and for saving power.
const frameOf = world => {
  const { w, d } = world.room.size, W = world.canvas.clientWidth, H = world.canvas.clientHeight, part = world.sport?.part;
  if (part) { const [x0, z0, x1, z1] = part, k = Math.min((W - 20) / (x1 - x0), (H - 170) / (z1 - z0)); return { s: k, x: W / 2 - (x0 + x1) / 2 * k, y: 68 + (H - 170) / 2 - (z0 + z1) / 2 * k }; }
  const s = Math.min((W - 60) / (w * 2), (H - 130) / (d * 2));
  return { s, x: W / 2, y: (H - 60) / 2 };
};
const widths = new Map(), wide = (g, words) => widths.get(words) ?? (widths.set(words, g.measureText(words).width), widths.get(words));
export function toFloor(world, e) { const box = world.canvas.getBoundingClientRect(), f = frameOf(world); return { x: (e.clientX - box.left - f.x) / f.s, z: (e.clientY - box.top - f.y) / f.s }; }
export function insideItem(i, p) { const dx = p.x - i.group.position.x, dz = p.z - i.group.position.z, c = Math.cos(i.group.rotation.y), s = Math.sin(i.group.rotation.y); return Math.abs(dx * c - dz * s) < Math.max(0.15, i.info.w / 2) && Math.abs(dx * s + dz * c) < Math.max(0.15, i.info.d / 2); }
export const nobody = () => ({ group: { userData: {}, visible: true }, dispose() {}, dress() {}, rename() {} });
const NAMES = { console: 'Console', piano: 'Piano', drums: 'Drums', booth: 'Booth', couch: 'Couch', desk: 'Desk', synth: 'Synth', turntable: 'Decks', rack: '', officedesk: 'Desk', coffee: 'Coffee', pinball: 'Pinball', whiteboard: 'Board', poker: 'Poker', blackjack: 'Blackjack', football: 'Football', lava: 'Lava', record: '', reel: 'Tape', trophy: 'Trophy', boombox: 'Boombox', halo: '', disco: 'Mirror ball', pooltable: 'Pool', bowlinglanes: 'Lanes', gokart: 'Kart' };

export function drawPlan(world) {
  const { canvas, room, people, me, at, levels, editing, layout } = world, g = canvas.getContext('2d'), scale = Math.min(devicePixelRatio, 2), f = frameOf(world), { w, d } = room.size, accent = layout?.accent ?? '#d93848', X = x => f.x + x * f.s, Y = z => f.y + z * f.s;
  g.setTransform(scale, 0, 0, scale, 0, 0);
  g.fillStyle = '#1b2329'; g.fillRect(0, 0, canvas.clientWidth, canvas.clientHeight);
  g.fillStyle = '#39454e'; g.strokeStyle = '#a9b7c2'; g.lineWidth = 5;
  g.beginPath(); g.roundRect(X(-w), Y(-d), w * 2 * f.s, d * 2 * f.s, 5); g.fill(); g.stroke();
  g.strokeStyle = 'rgba(214,228,240,.05)'; g.lineWidth = 1;
  for (let x = Math.ceil(-w); x < w; ++x) { g.beginPath(); g.moveTo(X(x), Y(-d)); g.lineTo(X(x), Y(d)); g.stroke(); }
  for (let z = Math.ceil(-d); z < d; ++z) { g.beginPath(); g.moveTo(X(-w), Y(z)); g.lineTo(X(w), Y(z)); g.stroke(); }
  g.textAlign = 'center'; g.textBaseline = 'middle';
  room.plan?.(g, X, Y, f.s);
  room.items.forEach((i, n) => {
    const iw = Math.max(0.08, i.info.w) * f.s, id = Math.max(0.08, i.info.d) * f.s, booth = i.info.zone;
    g.save(); g.translate(X(i.group.position.x), Y(i.group.position.z)); g.rotate(-i.group.rotation.y);
    g.fillStyle = i.info.flat ? 'rgba(217,56,72,.13)' : booth ? 'rgba(150,200,230,.12)' : i.item.k === 'plant' ? '#4f7a5c' : 'rgba(214,228,240,.2)';
    g.strokeStyle = editing?.chosen === n ? '#fff' : i.info.flat ? 'rgba(217,56,72,.3)' : 'rgba(224,236,246,.42)'; g.lineWidth = editing?.chosen === n ? 2.5 : 1.2;
    g.beginPath(); g.roundRect(-iw / 2, -id / 2, iw, id, Math.min(6, iw / 3, id / 3)); g.fill(); g.stroke();
    const name = i.item.name ?? NAMES[i.item.k]; if (name && iw > 34) { g.rotate(i.group.rotation.y); g.fillStyle = 'rgba(242,245,247,.75)'; g.font = '500 11px Inter, system-ui, sans-serif'; g.fillText(name, 0, booth ? id * 0.36 : 0); }
    g.restore();
  });
  if (!world.sport?.part) {
    for (const q of room.doors) { g.fillStyle = q.colour; g.beginPath(); g.arc(X(q.x), Y(q.z), 6, 0, 7); g.fill(); }
    // Every name goes where it covers no other name and no other mark: beside it at the sides, under it elsewhere, or wherever there is room.
    g.font = '600 12px Inter, system-ui, sans-serif'; g.fillStyle = '#fff'; g.textAlign = 'center';
    const taken = room.doors.map(q => [X(q.x) - 7, Y(q.z) - 7, 14, 14]), clear = b => !taken.some(o => b[0] < o[0] + o[2] && o[0] < b[0] + b[2] && b[1] < o[1] + o[3] && o[1] < b[1] + b[3]);
    room.doors.forEach((q, n) => {
      const x = X(q.x), y = Y(q.z), long = wide(g, q.words), beside = [[12 + long / 2, 0], [-12 - long / 2, 0]], under = [[0, 16], [0, -16]], ways = q.x > w * 0.6 ? [beside[1], ...under, beside[0]] : q.x < -w * 0.6 ? [beside[0], ...under, beside[1]] : q.z > d * 0.8 ? [under[1], [0, -31], ...beside, under[0]] : [under[0], [0, 31], ...beside, under[1]];
      const [dx, dy] = [...ways, [0, 31], [0, -31]].find(([dx, dy]) => { const own = taken[n]; taken[n] = [0, 0, 0, 0]; const ok = clear([x + dx - long / 2 - 3, y + dy - 7, long + 6, 14]); taken[n] = own; return ok; }) ?? ways[0];
      taken.push([x + dx - long / 2 - 3, y + dy - 7, long + 6, 14]); g.fillText(q.words, x + dx, y + dy);
    });
  }
  g.textAlign = 'center';
  const mark = world.mark; if (mark.material.opacity > 0.03) { g.globalAlpha = mark.material.opacity; g.strokeStyle = '#fff'; g.lineWidth = 2; g.beginPath(); g.arc(X(mark.position.x), Y(mark.position.z), 10, 0, 7); g.stroke(); g.globalAlpha = 1; }
  for (const [id, p] of people) {
    if (world.sport?.hides(id, p)) continue;
    const self = id === me, x = X(self ? at.x : p.x), y = Y(self ? at.z : p.z), a = self ? at.a : p.a, voice = levels.get(id) ?? 0;
    if (voice > 0.01) { g.strokeStyle = '#63d6a2'; g.lineWidth = 2.5; g.beginPath(); g.arc(x, y, 16 + Math.min(12, voice * 60), 0, 7); g.stroke(); }
    g.fillStyle = self ? accent : '#dfe7ec'; g.beginPath(); g.moveTo(x + Math.sin(a) * 21, y + Math.cos(a) * 21); g.lineTo(x + Math.sin(a + 0.55) * 11, y + Math.cos(a + 0.55) * 11); g.lineTo(x + Math.sin(a - 0.55) * 11, y + Math.cos(a - 0.55) * 11); g.fill();
    g.beginPath(); g.arc(x, y, 14, 0, 7); g.fill(); const head = p.look && headOf(p.look);
    if (head) { g.save(); g.beginPath(); g.arc(x, y, 12.5, 0, 7); g.clip(); g.fillStyle = '#6d7c88'; g.fill(); g.drawImage(head, x - 12.5, y - 12.5, 25, 25); g.restore(); } else { g.fillStyle = self ? '#fff' : '#26313a'; g.font = '600 12px Inter, system-ui, sans-serif'; g.fillText(p.name?.[0]?.toUpperCase() ?? '', x, y + 0.5); }
    g.fillStyle = '#fff'; g.font = '500 12px Inter, system-ui, sans-serif'; g.fillText(self ? 'You' : p.name ?? '', x, y - 26);
  }
  world.sport?.flat(g, X, Y, f.s);
}
