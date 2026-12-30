// What a studio may look like. The world draws exactly this, so nothing else gets stored.
export const SIZES = ['small', 'medium', 'large'];
export const LIGHTS = ['overcast', 'day', 'golden', 'night', 'neon', 'focus'];
export const WALLS = ['oak', 'walnut', 'plaster', 'brick', 'fabric'];
export const FLOORS = ['oak', 'walnut', 'concrete', 'carpet', 'herringbone'];
export const ITEMS = ['console', 'desk', 'rack', 'monitor', 'piano', 'synth', 'drums', 'guitar', 'bass', 'amp', 'mic', 'couch', 'armchair', 'stool', 'table',
  'rug', 'plant', 'lamp', 'neon', 'shelf', 'panel', 'diffuser', 'tv', 'poster', 'turntable', 'coffee', 'booth', 'pinball', 'whiteboard', 'officedesk'];
export const MAX_ITEMS = 120;
/** What making music brings: a thing of its own, or a finish (`f`) for one everybody has. `key` is the count it goes by. */
export const REWARDS = [
  { id: 'lava', k: 'lava', name: 'Lava lamp', how: 'Keep a beat you made', key: 'beats', need: 1 },
  { id: 'goldmic', k: 'mic', f: 'gold', name: 'Gold microphone', how: 'Get applause at the open mic', key: 'openmic', need: 1 },
  { id: 'record', k: 'record', name: 'Gold record', how: 'Premiere a track to people in the lounge', key: 'premieres', need: 1 },
  { id: 'reel', k: 'reel', name: 'Reel-to-reel', how: 'Leave a beat that somebody else goes on with', key: 'handoffs', need: 1 },
  { id: 'trophy', k: 'trophy', name: 'Battle trophy', how: 'Win a beat battle', key: 'battlewins', need: 1 },
  { id: 'boombox', k: 'boombox', name: 'Boombox', how: 'Keep 3 beats you made together with others', key: 'jams', need: 3 },
  { id: 'halo', k: 'halo', name: 'Light ring', how: 'Go on with 3 beats that others left', key: 'handed', need: 3 },
  { id: 'ivory', k: 'piano', f: 'ivory', name: 'Ivory piano', how: 'Hear 5 premieres to the end', key: 'listened', need: 5 },
  { id: 'disco', k: 'disco', name: 'Mirror ball', how: 'Vote in 10 battle rounds', key: 'voted', need: 10 },
  { id: 'goldguitar', k: 'guitar', f: 'gold', name: 'Gold guitar', how: 'Record 10 takes', key: 'takes', need: 10 },
  { id: 'golddrums', k: 'drums', f: 'gold', name: 'Gold drum kit', how: 'Keep 10 beats you made', key: 'beats', need: 10 },
  { id: 'golddecks', k: 'turntable', f: 'gold', name: 'Gold decks', how: 'Win 3 beat battles', key: 'battlewins', need: 3 },
  { id: 'platinum', k: 'record', f: 'platinum', name: 'Platinum record', how: 'Premiere 5 tracks to people in the lounge', key: 'premieres', need: 5 } ];
const EARNED = REWARDS.filter(r => !ITEMS.includes(r.k)).map(r => r.k);
/** Which reward a thing in a room is, if it's one. */
export const rewardFor = item => REWARDS.find(r => r.k === item.k && (r.f ?? null) === (item.f ?? null)) ?? null;

const colour = (value, otherwise) => /^#[0-9a-f]{6}$/i.test(value) ? value.toLowerCase() : otherwise;
const pick = (value, list) => list.includes(value) ? value : list[0];
const number = (value, low, high) => Number.isFinite(value) ? Math.round(Math.min(high, Math.max(low, value)) * 1000) / 1000 : 0;

export function cleanLayout(layout) {
  const from = layout && typeof layout === 'object' ? layout : {};
  const items = Array.isArray(from.items) ? from.items : [];
  return {
    size: pick(from.size, SIZES), light: pick(from.light, LIGHTS), wall: pick(from.wall, WALLS), floor: pick(from.floor, FLOORS), accent: colour(from.accent, '#d93848'),
    items: items.filter(item => item && (ITEMS.includes(item.k) || EARNED.includes(item.k))).slice(0, MAX_ITEMS).map(item => ({
      k: item.k, ...(REWARDS.some(r => r.k === item.k && r.f && r.f === item.f) ? { f: item.f } : {}), x: number(item.x, -12, 12), z: number(item.z, -12, 12), r: number(item.r, -Math.PI * 2, Math.PI * 2),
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
    // Street art over the desk and over the amplifier. An older Soul shows a poster with the same words.
    { k: 'poster', x: w - 0.02, z: d - 1.1, r: -Math.PI / 2, t: style === 'producer' ? 'Stomp crowd art' : 'Root crowd art' }, { k: 'poster', x: -w + 0.02, z: d - 1.3, r: Math.PI / 2, t: { producer: 'All gold art', artist: 'The crowd art' }[style] ?? 'Name and head art' },
  ];
  return cleanLayout({ ...base, accent: { producer: '#ff5fa2', artist: '#ffb45e' }[style] ?? '#d93848', items });
}
