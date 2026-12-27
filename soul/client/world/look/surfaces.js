// Photographed surfaces: wood, brick, cloth and the rest, scanned from real ones. Where they come from: LICENCE.md.
import * as THREE from 'three';

// By the names in textures.js: [the pictures' name, metres one tile covers, a middling colour until they arrive, settings].
const SCANS = {
  oakFloor: ['oakfloor', 2.2, '#86694c'], walnutFloor: ['walnutfloor', 2.2, '#4f392c'], herringboneFloor: ['herring', 1.4, '#7d583c'], concreteFloor: ['concrete', 2.6, '#66666a'], carpetFloor: ['carpet', 0.8, '#3d3f48'],
  oakWall: ['oakwall', 2.4, '#94714d'], walnutWall: ['walnutwall', 2.4, '#56402f'], charcoalWall: ['darkbrick', 1.1, '#3f4144', { normal: 1.3 }], brickWall: ['brick', 1.1, '#7d5244', { normal: 1.3 }], plasterWall: ['plaster', 2, '#8d8985'], fabricWall: ['fabric', 0.7, '#5d5f69', { normal: 1.4 }],
  ceiling: ['plaster', 2, '#8d8985', { flat: '#6b6a72', normal: 0.5 }], oak: ['oak', 1, '#9d7850'], walnut: ['walnut', 1, '#4c3629'], leather: ['leather', 0.6, '#3a2c25'], cloth: ['linen', 0.5, '#5c6070', { normal: 1.5 }], metal: ['metal', 0.6, '#8b8f96', { metalness: 0.95 }],
};
const files = new Map(), waiting = new Set();
/** Settles once every picture asked for so far is there. */
export const arrived = async () => { while (waiting.size) await Promise.all(waiting); };
/** A picture as a texture. It is one flat colour until the file is there, so nothing has to be built again when it comes. */
export function photo(name, first, { colour = false, upright = true, times } = {}) {
  const key = name + (times ?? ''); if (files.has(key)) return files.get(key);
  const dot = document.createElement('canvas'), g = (dot.width = dot.height = 1, dot.getContext('2d')), t = new THREE.Texture(dot);
  g.fillStyle = first; g.fillRect(0, 0, 1, 1);
  t.flipY = upright; t.wrapS = t.wrapT = THREE.RepeatWrapping;
  if (colour) t.colorSpace = THREE.SRGBColorSpace;
  t.anisotropy = 8; t.needsUpdate = true;
  const image = new Image(), done = new Promise(ready => { image.onload = async () => { await image.decode?.().catch(() => {}); t.dispose(); t.image = image; t.needsUpdate = true; ready(); }; image.onerror = () => ready(); }).finally(() => waiting.delete(done));
  waiting.add(done); image.src = new URL(`look-${name}.jpg`, document.baseURI).href;
  if (times) t.repeat.set(...times); files.set(key, t);
  return t;
}
export const scanned = name => SCANS[name] && { metres: SCANS[name][1] };
/** Gives a material its photographed maps. */
export function dress(material, name) {
  const [file, , middle, { normal = 1, flat, ...more } = {}] = SCANS[name];
  material.setValues({ map: flat ? null : photo(file + '-c', middle, { colour: true }), normalMap: photo(file + '-n', '#8080ff'), roughnessMap: photo(file + '-r', '#808080'), roughness: 1, ...more });
  material.normalScale.set(normal, normal); if (flat) material.color.set(flat);
  material.needsUpdate = true;
}
