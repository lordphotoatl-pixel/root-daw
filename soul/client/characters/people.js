// Ready-made people: finished models that already have their face, hair and clothes, moved by the same skeleton as everyone else.
// Their files (person-*.js and .jpg, made by tools/characters/people.mjs) sit next to the program. Without them, people look the way the rest of their look says.
import * as THREE from 'three';
import { BONE, BONES } from './rig.js';
import { PEOPLE } from './look.js';
const had = new Map(), linear = Float32Array.from({ length: 256 }, (_, i) => { const v = i / 255; return v <= 0.04045 ? v / 12.92 : ((v + 0.055) / 1.055) ** 2.4; });
export const place = { base: import.meta.url.includes('/client/') ? new URL('people/', import.meta.url).href : new URL('.', import.meta.url).href };
const bytes = (text, Kind = Uint8Array) => new Kind(Uint8Array.from(atob(text), c => c.charCodeAt(0)).buffer);
const file = who => PEOPLE[who]?.file;

/** Reads one of them, once. True if they're there. */
export function meet(who) {
  if (!file(who)) return Promise.resolve(false); if (!had.has(who)) { const slot = { one: null }; had.set(who, slot);
    slot.wait = import(/* @vite-ignore */ `${place.base}person-${file(who)}.js`).then(({ default: d }) => {
      const { n, ends, uv: [low, high] } = d, position = Float32Array.from(bytes(d.position, Uint16Array), (v, i) => ends[i % 3][0] + v / 65535 * (ends[i % 3][1] - ends[i % 3][0]));
      slot.one = { ...d, n, position, normal: Float32Array.from(bytes(d.normal, Int8Array), v => v / 127), uv: Float32Array.from(bytes(d.tex, Uint16Array), v => low + v / 65535 * (high - low)), bone: bytes(d.bone), much: Float32Array.from(bytes(d.much), v => v / 255), color: Float32Array.from(bytes(d.color), v => linear[v]), levels: d.levels.map(t => bytes(t, Uint16Array)) }; return true;
    }, () => { slot.gone = true; return false; }); }
  return had.get(who).wait;
}
export const met = who => had.get(who)?.one ?? null;
export const missing = who => !file(who) || !!had.get(who)?.gone;

/** What they're drawn with. The pictures arrive a moment later; until then, and far away, each point has its own colour. */
export function clothesOf(who, level = 0) {
  const p = met(who); if (level === 2) return p.plain ??= new THREE.MeshStandardMaterial({ vertexColors: true, roughness: 0.75, side: THREE.DoubleSide }); if (p.material) return p.material;
  const m = p.material = new THREE.MeshStandardMaterial({ vertexColors: true, roughness: 0.75, metalness: 0, side: THREE.DoubleSide });
  const get = async (kind, colour) => { const b = await (await fetch(`${place.base}person-${file(who)}-${kind}.jpg`)).blob(), t = new THREE.Texture(await createImageBitmap(b, { colorSpaceConversion: 'none' })); t.flipY = false; t.wrapS = t.wrapT = THREE.RepeatWrapping; t.anisotropy = 4; if (colour) t.colorSpace = THREE.SRGBColorSpace; t.needsUpdate = true; return t; };
  p.dressed = Promise.all([get('colour', true), get('bumps'), get('gloss')]).then(([colour, bumps, gloss]) => { Object.assign(m, { vertexColors: false, map: colour, normalMap: bumps, roughnessMap: gloss, metalnessMap: gloss, roughness: 1, metalness: 1 }); m.needsUpdate = true; }, () => {});
  return m;
}

const LIMBS = { armL: 'forearmL', forearmL: 'handL', armR: 'forearmR', forearmR: 'handR', thighL: 'shinL', shinL: 'footL', thighR: 'shinR', shinR: 'footR' };
/** The same as build() in build.js gives, for one of them. Height, weight, shoulders and hips can still be chosen. */
export function buildPerson(look, level = 0) {
  const p = met(look.who), n = p.n, of = k => ((look[k] ?? 50) - 50) / 50, big = of('weight'), hips = of('hips'), wide = of('shoulders'), at = p.joints.map(v => v.slice()), position = new Float32Array(p.position), normal = p.normal;
  // How much fuller each part gets, sideways from the bone inside it.
  const more = new Float32Array(BONES.length), set = (names, v) => { for (const b of names) more[BONE[b]] = v; }, both = b => [b + 'L', b + 'R'];
  set(['hips'], big * 0.13 + hips * 0.1); set(['spine'], big * 0.17); set(['chest'], big * 0.1 + wide * 0.02); set(['neck'], big * 0.06); set(both('collar'), big * 0.06); set(both('arm'), big * 0.17 + wide * 0.03); set(both('forearm'), big * 0.1); set(both('thigh'), big * 0.15 + hips * 0.07); set(both('shin'), big * 0.08);
  const lines = BONES.map(([b]) => { if (!more[BONE[b]]) return null; const a = p.joints[BONE[b]], c = LIMBS[b] ? p.joints[BONE[LIMBS[b]]] : [a[0], a[1] + 1, a[2]], d = b.startsWith('collar') ? [1, 0, 0] : c.map((v, i) => v - a[i]), l = Math.hypot(...d); return [a, d.map(v => v / l)]; });
  const out = wide * 0.022 + big * 0.006, apart = hips * 0.006 + big * 0.004, side = BONES.map(([b]) => /^(arm|forearm|hand|index|grip|thumb)/.test(b) ? (b.endsWith('L') ? out : -out) : /^(thigh|shin|foot|toes)/.test(b) ? (b.endsWith('L') ? apart : -apart) : 0);
  if (big || hips || wide) for (let i = 0; i < n; ++i) { const a = i * 3, x = p.position[a], y = p.position[a + 1], z = p.position[a + 2]; for (let k = i * 4; k < i * 4 + 4; ++k) { const w = p.much[k]; if (!w) continue; const b = p.bone[k], l = lines[b]; position[a] += side[b] * w; if (!l) continue; const [o, d] = l, u = x - o[0], v = y - o[1], q = z - o[2], s = u * d[0] + v * d[1] + q * d[2], m = more[b] * w; position[a] += (u - d[0] * s) * m; position[a + 1] += (v - d[1] * s) * m; position[a + 2] += (q - d[2] * s) * m; } }
  at.forEach((q, b) => { q[0] += side[b]; }); let low = 9, top = 0; for (let i = 1; i < n * 3; i += 3) { low = Math.min(low, position[i]); top = Math.max(top, position[i]); }
  const scale = PEOPLE[look.who].tall / 1.7 * (1 + of('height') * 0.09), index = p.levels[level], bones = p.bone;
  return { position, normal, color: p.color, rest: p.position, uv: p.uv, skinIndex: bones, skinWeight: p.much, index, groups: [{ start: 0, count: index.length, material: 0 }], joints: at, scale, top: top * scale, hang: p.hang + big * 0.05 + hips * 0.05, drop: p.drop, triangles: index.length / 3 };
}
