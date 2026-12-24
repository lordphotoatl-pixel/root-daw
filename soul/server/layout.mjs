// What a studio may look like. The world draws exactly this, so nothing else gets stored.
export const SIZES = ['small', 'medium', 'large'];
export const LIGHTS = ['overcast', 'day', 'golden', 'night', 'neon', 'focus'];
export const WALLS = ['oak', 'walnut', 'plaster', 'brick', 'fabric'];
export const FLOORS = ['oak', 'walnut', 'concrete', 'carpet', 'herringbone'];
export const ITEMS = ['console', 'desk', 'rack', 'monitor', 'piano', 'synth', 'drums', 'guitar', 'bass', 'amp', 'mic', 'couch', 'armchair', 'stool', 'table',
  'rug', 'plant', 'lamp', 'neon', 'shelf', 'panel', 'diffuser', 'tv', 'poster', 'turntable', 'coffee', 'booth', 'pinball', 'whiteboard', 'officedesk'];
export const MAX_ITEMS = 120;

const colour = (value, otherwise) => /^#[0-9a-f]{6}$/i.test(value) ? value.toLowerCase() : otherwise;
const pick = (value, list) => list.includes(value) ? value : list[0];
const number = (value, low, high) => Number.isFinite(value) ? Math.round(Math.min(high, Math.max(low, value)) * 1000) / 1000 : 0;

export function cleanLayout(layout) {
  const from = layout && typeof layout === 'object' ? layout : {};
  const items = Array.isArray(from.items) ? from.items : [];
  return {
    size: pick(from.size, SIZES), light: pick(from.light, LIGHTS), wall: pick(from.wall, WALLS), floor: pick(from.floor, FLOORS), accent: colour(from.accent, '#d93848'),
    items: items.filter(item => item && ITEMS.includes(item.k)).slice(0, MAX_ITEMS).map(item => ({
      k: item.k, x: number(item.x, -12, 12), z: number(item.z, -12, 12), r: number(item.r, -Math.PI * 2, Math.PI * 2),
      ...(item.c ? { c: colour(item.c, '#d93848') } : {}), ...(typeof item.t === 'string' ? { t: item.t.slice(0, 24) } : {}) })),
  };
}

const STARTS = {
  engineer: { size: 'medium', light: 'overcast', wall: 'walnut', floor: 'oak' },
  producer: { size: 'medium', light: 'neon', wall: 'fabric', floor: 'concrete' },
  artist: { size: 'small', light: 'golden', wall: 'brick', floor: 'herringbone' },
};
const HALF = { small: [4, 3.5], medium: [5.5, 4.5], large: [7.5, 6] };

/** A finished room to start from, so nobody begins in an empty box. */
export function startingLayout(style) {
  const base = STARTS[style] ?? STARTS.engineer, [w, d] = HALF[base.size];
  const items = [
    { k: 'rug', x: 0, z: -d + 2.9, r: 0 }, { k: style === 'producer' ? 'desk' : 'console', x: 0, z: -d + 1.75, r: 0 }, { k: 'stool', x: 0, z: -d + 2.85, r: Math.PI },
    { k: 'monitor', x: -1.75, z: -d + 1.0, r: 0.45 }, { k: 'monitor', x: 1.75, z: -d + 1.0, r: -0.45 }, { k: 'tv', x: -w + 0.08, z: -d + 2.1, r: Math.PI / 2 },
    { k: 'rack', x: -w + 0.45, z: -d + 1.7, r: Math.PI / 2 }, { k: 'rack', x: -w + 0.45, z: -d + 2.5, r: Math.PI / 2 },
    { k: 'booth', x: w - 1.35, z: -d + 1.35, r: 0 }, { k: 'mic', x: w - 1.35, z: -d + 1.2, r: 0 },
    { k: 'couch', x: -0.6, z: d - 0.75, r: Math.PI }, { k: 'table', x: -0.6, z: d - 1.9, r: 0 }, { k: 'plant', x: -w + 0.5, z: d - 0.5, r: 0 }, { k: 'lamp', x: 1.2, z: d - 0.5, r: 0 },
    { k: 'panel', x: -w + 0.06, z: 0.1, r: Math.PI / 2 }, { k: 'diffuser', x: 0.6, z: d - 0.08, r: Math.PI }, { k: 'diffuser', x: -1.8, z: d - 0.08, r: Math.PI }, { k: 'guitar', x: -w + 0.45, z: 1.1, r: Math.PI / 2 },
    { k: 'bass', x: -w + 0.45, z: 1.75, r: Math.PI / 2 }, { k: 'amp', x: -w + 0.5, z: 2.5, r: Math.PI / 2 },
    { k: 'neon', x: w - 0.05, z: 0.8, r: -Math.PI / 2, t: 'SOUL' },
    { k: style === 'producer' ? 'turntable' : 'synth', x: w - 0.6, z: 1.4, r: -Math.PI / 2 }, { k: 'officedesk', x: w - 0.7, z: d - 1.1, r: -Math.PI / 2 },
  ];
  return cleanLayout({ ...base, accent: { producer: '#ff5fa2', artist: '#ffb45e' }[style] ?? '#d93848', items });
}
