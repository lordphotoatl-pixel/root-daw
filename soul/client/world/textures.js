// Surfaces, drawn by the program itself: colour, bumps and roughness for wood, brick, cloth and the rest.
import * as THREE from 'three';

export const random = seed => () => { seed = (seed + 0x6d2b79f5) | 0; let t = Math.imul(seed ^ (seed >>> 15), 1 | seed); t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t; return ((t ^ (t >>> 14)) >>> 0) / 4294967296; };
const SIZE = 512;

/** Noise that joins up at the edges. */
function noise(seed) {
  const r = random(seed), grid = new Float32Array(65536).map(r);
  const at = (x, y, w, h) => grid[(((y % h) + h) % h * 157 + ((x % w) + w) % w * 31 + seed * 7) & 65535];
  const one = (x, y, w, h) => {
    const xi = Math.floor(x), yi = Math.floor(y), fx = x - xi, fy = y - yi, u = fx * fx * (3 - 2 * fx), v = fy * fy * (3 - 2 * fy);
    const a = at(xi, yi, w, h), b = at(xi + 1, yi, w, h), c = at(xi, yi + 1, w, h), d = at(xi + 1, yi + 1, w, h);
    return a + (b - a) * u + (c - a) * v + (a - b - c + d) * u * v;
  };
  return (u, v, fx, fy, octaves = 4) => { let sum = 0, size = 0.5, x = fx, y = fy; for (let i = 0; i < octaves; ++i) { sum += one(u * x + i * 17, v * y + i * 9, x, y) * size; size /= 2; x *= 2; y *= 2; } return sum / (1 - size * 2 + 1e-6); };
}

const mix = (a, b, t) => a + (b - a) * t, clamp = x => Math.min(1, Math.max(0, x));
const step = (a, b, x) => { const t = clamp((x - a) / (b - a)); return t * t * (3 - 2 * t); };

// Each gives, for a spot on the tile: [lightness around 1, how much of the second colour, height 0..1, roughness].
const PATTERNS = {
  wood(n, planks, r) {
    const offsets = Array.from({ length: 64 }, r);
    return (u, v) => {
      const row = Math.floor(v * planks), o = offsets[row % 64], along = (u + o) % 1, inRow = v * planks - row;
      const end = Math.floor(along * 2), tone = offsets[(row * 7 + end * 3) % 64];
      const grain = n(u + tone, v, 4, 64, 4), fine = n(u + o, v, 10, 256, 2), ring = 0.5 + 0.5 * Math.sin((n(u + tone, v + o, 2, 10, 3) * 9 + v * planks * 1.5) * 6.283);
      const seam = Math.min(step(0, 0.03, inRow), step(1, 0.97, inRow), step(0, 0.0025, Math.abs(along * 2 - Math.round(along * 2)) / 2));
      return [mix(0.8, 1.12, tone) * mix(0.82, 1.1, grain) * mix(0.93, 1.05, fine) * mix(0.35, 1, seam), ring * 0.55 * grain, mix(0, 0.8 + fine * 0.2, seam), mix(0.5, 0.36, fine) + (1 - seam) * 0.3];
    };
  },
  herringbone(n, _, r) {
    const offsets = Array.from({ length: 64 }, r);
    return (u, v) => {
      const s = 8, x = u * s, y = v * s, L = 4;
      // Blocks one wide and four long, laid across each other.
      const cx = Math.floor(x), cy = Math.floor(y), k = ((cx - cy) % (2 * L) + 2 * L) % (2 * L), flat = k < L;
      const lx = flat ? (k + (x - cx)) / L : (x - cx), ly = flat ? (y - cy) : ((2 * L - 1 - k) + (y - cy)) / L;
      const id = flat ? (cy * 13 + Math.floor((cx - k) / 1) * 7) : (cx * 11 + (cy - (2 * L - 1 - k)) * 5 + 31), tone = offsets[((id % 64) + 64) % 64];
      const grain = flat ? n(u, v + tone, 8, 128, 3) : n(v, u + tone, 8, 128, 3);
      const a = flat ? 0.015 : 0.05, b = flat ? 0.05 : 0.015, seam = Math.min(step(0, a, lx), step(1, 1 - a, lx), step(0, b, ly), step(1, 1 - b, ly));
      return [mix(0.75, 1.15, tone) * mix(0.8, 1.12, grain) * mix(0.4, 1, seam), grain * 0.4, seam * (0.85 + grain * 0.15), mix(0.7, 0.4, seam)];
    };
  },
  brick(n, _, r) {
    const tones = Array.from({ length: 128 }, r);
    return (u, v) => {
      const rows = 12, across = 4, row = Math.floor(v * rows), x = u * across + (row % 2) * 0.5, col = Math.floor(x), fx = x - col, fy = v * rows - row;
      const wob = (n(u, v, 32, 32, 3) - 0.5) * 0.06, m = Math.min(step(0.0, 0.05, fx + wob * 0.4), step(1, 0.95, fx + wob * 0.4), step(0.02, 0.17, fy + wob), step(0.98, 0.83, fy + wob));
      const tone = tones[((row * 17 + (col % across) * 5) % 128)], rough = n(u, v, 48, 48, 3);
      return [mix(0.72, mix(0.7, 1.18, tone) * mix(0.8, 1.1, rough), m), 1 - m, m * (0.75 + rough * 0.25), 0.92];
    };
  },
  concrete: n => (u, v) => { const a = n(u, v, 3, 3, 5), b = n(u + 0.3, v, 64, 64, 2), pit = step(0.8, 0.9, n(u, v + 0.4, 90, 90, 2)) * 0.6; return [mix(0.82, 1.12, a) * mix(0.95, 1.04, b) - pit * 0.12, a * 0.3, 0.8 + b * 0.12 - pit * 0.5, mix(0.42, 0.68, a)]; },
  plaster: n => (u, v) => { const a = n(u, v, 6, 6, 4), b = n(u, v, 70, 70, 2); return [mix(0.95, 1.04, a), 0, a * 0.5 + b * 0.35, 0.93]; },
  carpet: n => (u, v) => { const a = n(u, v, 128, 128, 2), b = n(u, v, 5, 5, 3); return [mix(0.62, 1.22, a) * mix(0.92, 1.06, b), a * 0.3, a, 0.98]; },
  weave: n => (u, v) => { const s = 64, x = u * s, y = v * s, over = (Math.floor(x) + Math.floor(y)) % 2, h = over ? Math.sin((x % 1) * Math.PI) : Math.sin((y % 1) * Math.PI), a = n(u, v, 12, 12, 3); return [mix(0.72, 1.1, h) * mix(0.9, 1.08, a), over * 0.12, h, 0.95]; },
  leather: n => (u, v) => { const a = n(u, v, 40, 40, 3), b = n(u, v, 5, 5, 3), crease = 1 - Math.abs(a - 0.5) * 2; return [mix(0.86, 1.08, b) * mix(1, 0.86, crease * crease), 0, 1 - crease * crease * 0.8, mix(0.36, 0.52, b)]; },
  metal: n => (u, v) => { const a = n(u, v, 2, 256, 2); return [mix(0.94, 1.05, a), 0, a * 0.25, mix(0.3, 0.44, a)]; },
  foam: () => (u, v) => { const h = Math.abs(((u * 8) % 1) - 0.5) * 2, k = Math.floor(v * 2) % 2 ? Math.abs(((v * 8) % 1) - 0.5) * 2 : h; return [mix(0.45, 1.12, k), 0, k, 1]; },
};

/** The maps for one surface, in two colours. `size` is how many metres one tile covers. */
function maps(kind, colour, second, { seed = 1, planks = 6, bump = 1 } = {}) {
  const at = PATTERNS[kind](noise(seed), planks, random(seed + 5)), a = new THREE.Color(colour).convertLinearToSRGB(), b = new THREE.Color(second ?? colour).convertLinearToSRGB();
  const heights = new Float32Array(SIZE * SIZE), paint = new Uint8ClampedArray(SIZE * SIZE * 4), rough = new Uint8ClampedArray(SIZE * SIZE * 4), bumps = new Uint8ClampedArray(SIZE * SIZE * 4);
  for (let y = 0, i = 0; y < SIZE; ++y) for (let x = 0; x < SIZE; ++x, ++i) {
    const [light, other, height, r] = at(x / SIZE, y / SIZE);
    heights[i] = height;
    for (const [c, key] of ['r', 'g', 'b'].entries()) paint[i * 4 + c] = mix(a[key], b[key], other) * light * 255;
    rough[i * 4 + 1] = r * 255;
    paint[i * 4 + 3] = rough[i * 4 + 3] = bumps[i * 4 + 3] = 255;
  }
  for (let y = 0, i = 0; y < SIZE; ++y) for (let x = 0; x < SIZE; ++x, ++i) {
    const dx = (heights[y * SIZE + ((x + 1) % SIZE)] - heights[y * SIZE + ((x + SIZE - 1) % SIZE)]) * bump * 2.2, dy = (heights[((y + 1) % SIZE) * SIZE + x] - heights[((y + SIZE - 1) % SIZE) * SIZE + x]) * bump * 2.2;
    const l = 1 / Math.hypot(dx, dy, 1);
    bumps[i * 4] = (-dx * l * 0.5 + 0.5) * 255; bumps[i * 4 + 1] = (dy * l * 0.5 + 0.5) * 255; bumps[i * 4 + 2] = (l * 0.5 + 0.5) * 255;
  }
  const texture = (data, isColour) => {
    const canvas = document.createElement('canvas');
    canvas.width = canvas.height = SIZE;
    canvas.getContext('2d').putImageData(new ImageData(data, SIZE), 0, 0);
    const t = new THREE.CanvasTexture(canvas);
    t.wrapS = t.wrapT = THREE.RepeatWrapping;
    t.anisotropy = 8;
    if (isColour) t.colorSpace = THREE.SRGBColorSpace;
    return t;
  };
  return { map: texture(paint, true), normalMap: texture(bumps), roughnessMap: texture(rough) };
}

const SURFACES = {
  oakFloor: ['wood', '#a9804f', '#7b5430', { planks: 8, seed: 3 }, 2.2, { roughness: 1.05 }], walnutFloor: ['wood', '#6b432a', '#3d2416', { planks: 8, seed: 4 }, 2.2, { roughness: 0.95 }],
  herringboneFloor: ['herringbone', '#96693f', '#64401f', { seed: 5 }, 1.6, { roughness: 1 }], concreteFloor: ['concrete', '#74767a', '#5a5c62', { seed: 6, bump: 0.3 }, 3, { roughness: 0.75 }],
  carpetFloor: ['carpet', '#3b3f4c', '#2a2d37', { seed: 7, bump: 0.8 }, 1.4, {}],
  oakWall: ['wood', '#b58d5c', '#8a6238', { planks: 10, seed: 8, bump: 1.4 }, 1.7, {}], walnutWall: ['wood', '#7d4f32', '#4f3019', { planks: 10, seed: 9, bump: 1.4 }, 1.7, {}],
  charcoalWall: ['brick', '#474d54', '#30353a', { seed: 11, bump: 1.6 }, 1.0, {}],
  plasterWall: ['plaster', '#8f8b88', null, { seed: 10, bump: 0.25 }, 2, {}], brickWall: ['brick', '#a65b43', '#b5aca1', { seed: 11, bump: 1.6 }, 1.0, {}], fabricWall: ['weave', '#666a7c', '#535665', { seed: 12 }, 0.8, {}],
  ceiling: ['plaster', '#6b6a72', null, { seed: 13, bump: 0.2 }, 2, {}],
  oak: ['wood', '#a77b4c', '#7a5330', { planks: 1, seed: 14, bump: 0.4 }, 1.3, { roughness: 0.95 }], walnut: ['wood', '#5b3823', '#352013', { planks: 1, seed: 15, bump: 0.4 }, 1.3, { roughness: 0.85 }],
  leather: ['leather', '#3a2a22', null, { seed: 16, bump: 0.7 }, 0.6, {}], cloth: ['weave', '#5c6070', '#4a4d5a', { seed: 17 }, 0.35, {}], knit: ['weave', '#ffffff', null, { seed: 22, bump: 0.5 }, 0.16, {}], rug: ['carpet', '#ffffff', null, { seed: 18, bump: 0.8 }, 0.9, {}],
  metal: ['metal', '#8b8f96', null, { seed: 19, bump: 0.3 }, 0.6, { metalness: 0.95 }], panelBlack: ['plaster', '#1b1c20', null, { seed: 20, bump: 0.25 }, 0.8, { roughness: 0.62 }], foam: ['foam', '#33353d', null, { seed: 21, bump: 2.5 }, 0.6, {}],
};
const made = new Map(), owed = [];
let plainly = false;
/** For the plan view, which shows none of this: pictures are left out, and made after all once the full view is wanted. */
export function skipPictures(on) { plainly = on; if (!on) for (const make of owed.splice(0)) make(); }
const pay = make => { if (plainly) owed.push(make); else make(); };
/** A surface by name, optionally tinted. Each is made once and shared. */
export function surface(name, tint) {
  const key = name + (tint ?? '');
  if (made.has(key)) return made.get(key);
  let material;
  if (tint) {
    const base = surface(name);
    material = base.clone();
    material.color.set(tint);
    if (plainly) owed.push(() => { for (const map of ['map', 'normalMap', 'roughnessMap']) material[map] = base[map]; material.needsUpdate = true; });
  } else {
    const [kind, colour, second, options, size, more] = SURFACES[name];
    const madeOf = material = new THREE.MeshStandardMaterial(more);
    pay(() => { madeOf.setValues(maps(kind, colour, second, options)); madeOf.setValues(more); madeOf.needsUpdate = true; });
    material.userData.metres = size;
  }
  material.name = key;
  material.userData = { ...material.userData, metres: SURFACES[name][4], shared: true };
  made.set(key, material);
  return material;
}
/** A plain material by its settings. */
export function plain(colour, roughness = 0.5, metalness = 0, more = {}) {
  const key = JSON.stringify([colour, roughness, metalness, more]);
  if (!made.has(key)) { const m = new THREE.MeshStandardMaterial({ color: colour, roughness, metalness, ...more }); m.userData = { metres: 1, shared: true }; made.set(key, m); }
  return made.get(key);
}
/** Something that shines by itself. */
export const glow = (colour, strength = 2) => plain('#000000', 1, 0, { emissive: colour, emissiveIntensity: strength });
export const glass = () => {
  if (!made.has('glass')) { const m = new THREE.MeshPhysicalMaterial({ color: '#a9c4d6', roughness: 0.03, metalness: 0, transparent: true, opacity: 0.13, envMapIntensity: 2.2, depthWrite: false }); m.userData = { metres: 1, shared: true, clear: true }; made.set('glass', m); }
  return made.get('glass');
};

export function canvasTexture(width, height, draw) {
  const canvas = document.createElement('canvas'), t = new THREE.CanvasTexture(canvas);
  canvas.width = canvas.height = 1;
  pay(() => { canvas.width = width; canvas.height = height; draw(canvas.getContext('2d'), width, height); t.needsUpdate = true; });
  t.colorSpace = THREE.SRGBColorSpace;
  t.anisotropy = 8;
  return t;
}
const pictures = new Map();
export function picture(key, width, height, draw) { if (!pictures.has(key)) pictures.set(key, canvasTexture(width, height, draw)); return pictures.get(key); }

/** A dark, soft patch that sits under things, as light would leave it. */
export const contact = () => picture('contact', 128, 128, (g, w, h) => {
  const image = g.createImageData(w, h);
  for (let y = 0; y < h; ++y) for (let x = 0; x < w; ++x) { const dx = Math.max(0, Math.abs(x / w - 0.5) - 0.28) / 0.22, dy = Math.max(0, Math.abs(y / h - 0.5) - 0.28) / 0.22; image.data[(y * w + x) * 4 + 3] = 215 * Math.max(0, 1 - Math.hypot(dx, dy)) ** 1.8; }
  g.putImageData(image, 0, 0);
});

/** An overcast sky: layers of cloud lit softly from above. */
export function clouds(w, h, seed = 40) {
  const canvas = document.createElement('canvas'), g = canvas.getContext('2d'), n = noise(seed), image = g.createImageData(canvas.width = w, canvas.height = h);
  // Billows: folded noise is round on top and creased below, the way cumulus is.
  const billow = (u, v) => { const bend = (n(u, v, 3, 3, 3) - 0.5) * 0.14; let sum = 0, all = 0; for (let k = 0, f = 3, weight = 1; k < 5; ++k, f *= 2, weight *= 0.52) { sum += weight * (1 - Math.abs(n(u + bend, v + bend, f, f, 2) * 2 - 1) ** 1.2); all += weight; } return sum / all; };
  for (let y = 0, i = 0; y < h; ++y) for (let x = 0; x < w; ++x, i += 4) {
    const u = x / w, v = y / w * 1.25, a = billow(u, v), lit = clamp(0.5 + (a - billow(u + 0.012, v - 0.022)) * 2.1), cover = step(0.35, 0.85, n(u, v, 2, 2, 4));
    const l = mix(0.36, 0.62, cover) * mix(0.8, 1.22, lit) * mix(0.9, 1.08, a) + 0.08 * (1 - y / h);
    image.data[i] = l * 222; image.data[i + 1] = l * 238; image.data[i + 2] = l * 254; image.data[i + 3] = 255;
  }
  g.putImageData(image, 0, 0);
  return canvas;
}
/** The city outside the window, by the light of the room. */
export const skyline = light => picture('sky ' + light, 2048, 512, (g, w, h) => {
  if (light === 'overcast') { const c = clouds(1024, 256); g.drawImage(c, 0, 0, w, h); const haze = g.createLinearGradient(0, h * 0.4, 0, h); haze.addColorStop(0, 'rgba(150,166,180,0)'); haze.addColorStop(1, 'rgba(150,166,180,.85)'); g.fillStyle = haze; g.fillRect(0, 0, w, h); }
  const skies = { day: ['#7fb2dc', '#cfe3ee', '#e9f0f1'], golden: ['#33406e', '#c4708a', '#ffb673'], night: ['#050816', '#0e1738', '#27315c'], neon: ['#0a0418', '#2a0d4a', '#6b1e6d'], focus: ['#0a0e18', '#161d2e', '#2c3750'] }[light] ?? [];
  const sky = g.createLinearGradient(0, 0, 0, h * 0.85), r = random(77);
  skies.forEach((c, i) => sky.addColorStop(i / 2, c));
  if (skies.length) { g.fillStyle = sky; g.fillRect(0, 0, w, h); }
  const lit = light !== 'day';
  for (let layer = 0; layer < 3; ++layer) {
    const far = 2 - layer;
    for (let x = -40; x < w;) {
      const bw = 26 + r() * 62, bh = h * (0.18 + r() * 0.34 + layer * 0.07), y = h - bh;
      g.fillStyle = light === 'overcast' ? `rgb(${62 + far * 38},${74 + far * 38},${86 + far * 38})` : light === 'day' ? `rgb(${120 + far * 38},${140 + far * 34},${158 + far * 30})` : `rgb(${8 + far * 13},${10 + far * 12},${20 + far * 22})`;
      g.fillRect(x, y, bw, bh);
      if (r() > 0.75) g.fillRect(x + bw / 2 - 1, y - 24, 2, 24);
      for (let wy = y + 7; wy < h - 4; wy += 9) for (let wx = x + 4; wx < x + bw - 5; wx += 8) {
        const on = r();
        if (lit ? on > (light === 'overcast' ? 0.86 : 0.62) + far * 0.05 : on > 0.4) { g.fillStyle = lit ? `hsla(${on > 0.95 ? 200 : 34 + r() * 14},${80}%,${62 + r() * 22}%,${0.9 - far * 0.25})` : 'rgba(235,245,250,.35)'; g.fillRect(wx, wy, 4, 5); }
      }
      x += bw + r() * 9;
    }
  }
});
