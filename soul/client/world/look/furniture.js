// Scanned furniture, in place of shapes put together from boxes. Where it comes from: LICENCE.md.
import * as THREE from 'three';
import { photo } from './surfaces.js';

let shapes = null, asked = null;
const made = new Map();
export const ready = () => !!shapes;
/** Fetches the shapes, once. Until they're there the plainer furniture stands in. */
export const fetchShapes = () => asked ??= import(/* its own file, only for the full view */ new URL('look-shapes.js', document.baseURI).href).then(({ head, data }) => {
  const bytes = Uint8Array.from(atob(data), c => c.charCodeAt(0)).buffer;
  for (const { parts } of Object.values(head)) for (const q of parts) {
    const p = new Uint16Array(bytes, q.p, q.count * 3), g = q.geometry = new THREE.BufferGeometry();
    g.setAttribute('position', new THREE.BufferAttribute(Float32Array.from(p, (v, i) => v / 65535 * q.size + q.lo[i % 3]), 3));
    g.setAttribute('normal', new THREE.BufferAttribute(Float32Array.from(new Int8Array(bytes, q.n, q.count * 3), v => v / 127), 3));
    g.setAttribute('uv', new THREE.BufferAttribute(new Float32Array(bytes, q.u, q.count * 2), 2));
    g.setIndex(new THREE.BufferAttribute(new Uint16Array(bytes, q.i, q.faces), 1));
  }
  shapes = head;
}).catch(() => {});
/** The materials of one piece. A tint colours the parts it names. */
function look(name, i, tint, much) {
  const key = `${name}${i}${tint ?? ''}`; if (made.has(key)) return made.get(key);
  const l = shapes[name].looks[i], m = new THREE.MeshStandardMaterial({ color: l.colour, roughness: l.r ? 1 : l.rough, metalness: l.r ? 1 : l.metal, side: l.two ? THREE.DoubleSide : THREE.FrontSide }), file = `${name}${i}-`, one = { upright: false }; m.normalScale.set(1, -1);
  if (l.c) m.map = photo(file + 'c', '#777', { ...one, colour: true }); if (l.n) m.normalMap = photo(file + 'n', '#8080ff', one); if (l.r) m.roughnessMap = m.metalnessMap = photo(file + 'r', '#008000', one); if (l.a) { m.alphaMap = photo(file + 'a', '#fff', one); m.alphaTest = 0.45; }
  if (tint) m.color.set(tint).multiplyScalar(much);
  m.userData = { metres: 1, shared: true, scan: true }; m.name = key; made.set(key, m);
  return m;
}
/** Puts a piece in a kit, stretched to `size`, turned by `turn`. False while the shapes aren't there. */
export function furnish(kit, name, { size, turn = 0, x = 0, y = 0, z = 0, tint, much = 1, tinted = [0] } = {}) {
  if (!shapes) return false;
  const { parts } = shapes[name], box = new THREE.Box3(), spin = new THREE.Matrix4().makeRotationY(turn), all = parts.map(q => { const g = q.geometry.clone().applyMatrix4(spin); g.computeBoundingBox(); box.union(g.boundingBox); return g; });
  const from = box.getSize(new THREE.Vector3()), mid = box.getCenter(new THREE.Vector3()), s = size ? size.map((v, i) => v / from.getComponent(i)) : [1, 1, 1];
  const fit = new THREE.Matrix4().makeTranslation(x, y, z).multiply(new THREE.Matrix4().makeScale(...s)).multiply(new THREE.Matrix4().makeTranslation(-mid.x, -box.min.y, -mid.z));
  all.forEach((g, i) => { g.applyMatrix4(fit); kit.add(g, look(name, parts[i].m, tint && tinted.includes(parts[i].m) ? tint : undefined, much), 0, 0, 0, 0, 0, 0, true); });
  return true;
}
