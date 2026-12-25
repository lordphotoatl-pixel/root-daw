// What's played with on the 3D tables: cards, Mixdown strips, domino tiles and chips. All faces of a kind share one picture and one material,
// and that picture is painted a few faces at a time, so sound on the same thread never waits for it.
import * as THREE from 'three';
import { RoundedBoxGeometry } from 'three/examples/jsm/geometries/RoundedBoxGeometry.js';
import { SUIT, STAR, INK, SIGN, MARK, PIPS } from '../ui/faces.js';

/** Metres. A little larger than real ones, to be read from across the table. */
export const CARD = [0.08, 0.112], BONE = [0.042, 0.084, 0.014];
const FONT = 'Inter, "Segoe UI", system-ui, sans-serif', W = 128, H = 180, colours = Object.keys(INK), sheets = {};
const range = (n, from = 0) => Array.from({ length: n }, (_, i) => i + from);

function round(g, x, y, w, h, r) { g.beginPath(); g.roundRect(x, y, w, h, r); }
function sign(g, path, x, y, size, how = 'fill') { g.save(); g.translate(x - size / 2, y - size / 2); g.scale(size / 20, size / 20); if (how === 'fill') g.fill(new Path2D(path)); else { g.lineWidth = 1.5; g.lineCap = g.lineJoin = 'round'; g.stroke(new Path2D(path)); } g.restore(); }
const KINDS = {
  card: { w: W, h: H, across: 11, faces: [...'shdc'].flatMap(s => [...'A23456789TJQK'].map(r => r + s)).concat('XB', 'XL', 'back'), paint(g, f) {
    if (f === 'back') { g.fillStyle = '#f4f1ea'; g.fillRect(0, 0, W, H); g.fillStyle = '#b3283a'; round(g, 8, 8, W - 16, H - 16, 8); g.fill(); g.save(); g.clip(); g.strokeStyle = 'rgba(255,255,255,.22)'; g.lineWidth = 3; for (let i = -H; i < W + H; i += 14) { g.beginPath(); g.moveTo(i, 0); g.lineTo(i + H, H); g.moveTo(i + H, 0); g.lineTo(i, H); g.stroke(); } g.restore(); g.fillStyle = '#b3283a'; g.beginPath(); g.arc(W / 2, H / 2, 25, 0, 7); g.fill(); g.fillStyle = '#f4f1ea'; g.font = `800 34px ${FONT}`; g.fillText('S', W / 2, H / 2 + 2); return; }
    g.fillStyle = '#fbf9f4'; g.fillRect(0, 0, W, H);
    if (f[0] === 'X') { g.fillStyle = f === 'XB' ? '#c81f33' : '#1c242a'; sign(g, STAR, W / 2, 84, 78); g.font = `800 19px ${FONT}`; g.fillText(f === 'XB' ? 'BIG' : 'LITTLE', W / 2, 138); g.fillText('JOKER', W / 2, 159); sign(g, STAR, 21, 25, 30); return; }
    const rank = f[0] === 'T' ? '10' : f[0]; g.fillStyle = 'hd'.includes(f[1]) ? '#c81f33' : '#1c242a'; g.font = `800 ${rank === '10' ? 36 : 42}px ${FONT}`; g.fillText(rank, rank === '10' ? 27 : 23, 28); sign(g, SUIT[f[1]], 23, 64, 28); sign(g, SUIT[f[1]], 78, 116, 84); } },
  strip: { w: W, h: H, across: 12, faces: colours.flatMap(c => [...'123456789mbl'].map(s => c + s)).concat('wx', 'wd', colours.flatMap(c => ['wx' + c, 'wd' + c]), 'back'), paint(g, f) {
    const wild = f[0] === 'w', what = f[1], ink = INK[wild ? f[2] : f[0]]?.[0] ?? '#f2f5f7'; g.fillStyle = f === 'back' ? '#1b2228' : '#232d34'; g.fillRect(0, 0, W, H); g.strokeStyle = f === 'back' ? '#d93848' : ink; g.lineWidth = 6; round(g, 6, 6, W - 12, H - 12, 9); g.stroke();
    if (f === 'back') { g.fillStyle = '#d93848'; g.font = `800 64px ${FONT}`; g.fillText('S', W / 2, H / 2 + 3); return; }
    const number = /\d/.test(what); for (let i = 0; i < 9; ++i) { g.fillStyle = i < (number ? Number(what) : 9) ? ink : '#3c4850'; g.fillRect(17, H - 28 - i * 12, 11, 8); } g.fillStyle = ink; g.strokeStyle = ink;
    // A fan hides all but the left edge, so what it is stands in that corner too, as on a card.
    if (number) { g.font = `800 34px ${FONT}`; g.fillText(what, 25, 32); } else if (what === 'x' || what === 'd') { g.font = `800 ${what === 'd' ? 23 : 30}px ${FONT}`; g.fillText(what === 'd' ? '+4' : 'W', 27, 31); } else if (what === 'l') { g.font = `800 23px ${FONT}`; g.fillText('+2', 27, 31); } else sign(g, MARK[what], 27, 32, 27, 'line');
    if (number) { g.font = `800 84px ${FONT}`; g.fillText(what, 80, 84); } else if (what === 'x') Object.values(INK).forEach(([c], k) => { g.fillStyle = c; g.beginPath(); g.moveTo(76, 76); g.arc(76, 76, 33, (k - 1) * Math.PI / 2, k * Math.PI / 2); g.fill(); }); else sign(g, MARK[what], 76, 76, 70, 'line');
    g.fillStyle = '#f2f5f7'; g.font = `700 17px ${FONT}`; g.fillText(number ? INK[f[0]][1] : what === 'l' ? 'Layer +2' : what === 'd' ? 'Drop +4' : SIGN[what], 76, 146); } },
  bone: { w: 96, h: 192, across: 8, faces: range(7).flatMap(a => range(a + 1).map(b => `${a}${b}`)).concat('back'), paint(g, f) {
    g.fillStyle = '#f3eee1'; g.fillRect(0, 0, 96, 192); if (f === 'back') return; g.fillStyle = '#b9b09b'; g.fillRect(12, 94, 72, 4); g.fillStyle = '#191c20';
    [f[0], f[1]].forEach((n, half) => PIPS[n].forEach(([x, y]) => { g.beginPath(); g.arc(48 + x * 25, 48 + half * 96 + y * 25, 10.5, 0, 7); g.fill(); })); } } };

/** The picture with every face of a kind, painted in short turns. */
function sheet(kind) {
  if (sheets[kind]) return sheets[kind];
  const k = KINDS[kind], down = Math.ceil(k.faces.length / k.across), canvas = Object.assign(document.createElement('canvas'), { width: k.across * k.w, height: down * k.h }), g = canvas.getContext('2d'), map = new THREE.CanvasTexture(canvas); map.colorSpace = THREE.SRGBColorSpace; map.anisotropy = 8;
  g.fillStyle = '#e8e3d8'; g.fillRect(0, 0, canvas.width, canvas.height); let at = 0;
  const turn = () => { for (const end = performance.now() + 3; at < k.faces.length && performance.now() < end; ++at) { g.save(); g.translate(at % k.across * k.w, Math.floor(at / k.across) * k.h); g.beginPath(); g.rect(0, 0, k.w, k.h); g.clip(); g.textAlign = 'center'; g.textBaseline = 'middle'; k.paint(g, k.faces[at]); g.restore(); } if (at < k.faces.length) setTimeout(turn, 4); else map.needsUpdate = true; };
  turn();
  const material = new THREE.MeshStandardMaterial({ map, color: '#a9a9a9', roughness: kind === 'bone' ? 0.32 : 0.6 }); material.shadowSide = THREE.DoubleSide;
  return sheets[kind] = { material, shapes: new Map(), spot(face, x, y) { const i = Math.max(0, k.faces.indexOf(face)), pad = 1; return [(i % k.across * k.w + pad + x * (k.w - pad * 2)) / canvas.width, 1 - ((Math.floor(i / k.across) + 1) * k.h - pad - y * (k.h - pad * 2)) / canvas.height]; } };
}
/** One face, standing up: its front looks along +Z and its top is +Y. No face at all shows the back on both sides, so there's nothing to peek at. */
function shape(kind, face) {
  const s = sheet(kind), name = face ?? 'back'; if (s.shapes.has(name)) return s.shapes.get(name);
  let g;
  if (kind === 'bone') {
    g = new RoundedBoxGeometry(...BONE, 2, 0.003); const p = g.attributes.position, n = g.attributes.normal, uv = g.attributes.uv;
    for (let i = 0; i < p.count; ++i) uv.setXY(i, ...(n.getZ(i) > 0.7 ? s.spot(name, p.getX(i) / BONE[0] + 0.5, p.getY(i) / BONE[1] + 0.5) : s.spot('back', 0.5, 0.5)));
  } else {
    const [w, h] = CARD, r = 0.006, edge = []; for (const [cx, cy, a] of [[1, 1, 0], [-1, 1, 1], [-1, -1, 2], [1, -1, 3]]) for (const t of [0, 0.5, 1]) { const q = (a + t) * Math.PI / 2; edge.push([cx * (w / 2 - r) + Math.cos(q) * r, cy * (h / 2 - r) + Math.sin(q) * r]); }
    const position = [], normal = [], uv = [], index = [];
    for (const side of [1, -1]) { const from = position.length / 3; for (const [x, y] of [[0, 0], ...edge]) { position.push(x, y, side * 0.0002); normal.push(0, 0, side); uv.push(...s.spot(side > 0 ? name : 'back', side * x / w + 0.5, y / h + 0.5)); } for (let i = 0; i < edge.length; ++i) { const a = from + 1 + i, b = from + 1 + (i + 1) % edge.length; index.push(from, ...(side > 0 ? [a, b] : [b, a])); } }
    g = new THREE.BufferGeometry(); for (const [n, a, k] of [['position', position, 3], ['normal', normal, 3], ['uv', uv, 2]]) g.setAttribute(n, new THREE.Float32BufferAttribute(a, k)); g.setIndex(index);
  }
  s.shapes.set(name, g); return g;
}
export function face(kind, name) { const m = new THREE.Mesh(shape(kind, name), sheet(kind).material); m.castShadow = m.receiveShadow = true; return m; }
export const turnFace = (mesh, kind, name) => { mesh.geometry = shape(kind, name); };

const WORTH = [[500, '#d9a441'], [100, '#23272d'], [50, '#c5283a'], [10, '#2f5f96'], [5, '#c4c0b6']], stacks = new Map(), sides = new Map();
const side = colour => { if (!sides.has(colour)) { const c = Object.assign(document.createElement('canvas'), { width: 128, height: 8 }), g = c.getContext('2d'); g.fillStyle = colour; g.fillRect(0, 0, 128, 8); g.fillStyle = colour === '#c4c0b6' ? '#2f5f96' : '#f4f1ea'; for (let i = 0; i < 6; ++i) g.fillRect(i * 21.33, 0, 9, 8); g.fillStyle = 'rgba(0,0,0,.35)'; g.fillRect(0, 7, 128, 1); const map = new THREE.CanvasTexture(c); map.wrapT = map.wrapS = THREE.RepeatWrapping; map.colorSpace = THREE.SRGBColorSpace; sides.set(colour, [new THREE.MeshStandardMaterial({ map, roughness: 0.45 }), new THREE.MeshStandardMaterial({ color: colour, roughness: 0.45 })]); } return sides.get(colour); };
/** A few stacks of chips that add up to about so much. */
export function chips(amount) {
  const group = new THREE.Group(); let left = amount, column = 0;
  for (const [worth, colour] of WORTH) {
    let n = Math.min(12, Math.floor(left / worth)); left -= n * worth; if (!n && column === 0 && worth === 5 && amount > 0) n = 1; if (!n || column > 4) continue;
    if (!stacks.has(n)) { const g = new THREE.CylinderGeometry(0.021, 0.021, n * 0.005, 24); const uv = g.attributes.uv, normal = g.attributes.normal; for (let i = 0; i < uv.count; ++i) if (Math.abs(normal.getY(i)) < 0.5) uv.setY(i, uv.getY(i) * n); stacks.set(n, g); }
    const [wall, top] = side(colour), m = new THREE.Mesh(stacks.get(n), [wall, top, top]); m.position.set([0, 0.046, -0.046, 0.023, -0.023][column], n * 0.0025, column > 2 ? 0.042 : 0); m.castShadow = m.receiveShadow = true; group.add(m); ++column;
  }
  return group;
}
