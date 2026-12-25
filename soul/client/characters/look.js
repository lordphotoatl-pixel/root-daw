// What a character's look may be: one flat list of small numbers and colours. The server keeps exactly what clean() lets through.
export const COLOURS = {
  skin: ['#f2cdb8', '#efc6ab', '#eabb98', '#e0ac86', '#d39b70', '#c68a5f', '#b0764c', '#9c6540', '#84532f', '#6f452b', '#583521', '#472b1c', '#35201a'],
  hair: ['#17120f', '#2a1b14', '#3b2417', '#5c3820', '#7a4c27', '#a5713a', '#c79a56', '#e3c78d', '#a63d2b', '#d9d9de', '#8a8d95', '#5a49c9', '#2f9c8f', '#d93848', '#e27fb0'],
  eyes: ['#4a2c17', '#6b4423', '#8a6a35', '#5f7a45', '#4a86a8', '#3d62a8', '#7d8a94', '#6a4a8c'],
  top: ['#23252e', '#e8e5de', '#8d99a3', '#d93848', '#d9654a', '#d6a23e', '#7fa8a0', '#2f8f7e', '#3b5b9a', '#6a5ae0', '#8c3b5e', '#6b7a4a'],
  legs: ['#1e2027', '#38465e', '#5b6f8f', '#6e6253', '#9a9da6', '#40302a', '#d9d5cb', '#d93848'], shoes: ['#f1f1f3', '#17181c', '#c9402f', '#6a5ae0', '#8a7560', '#3b5b9a'],
  extra: ['#d93848', '#23252e', '#e8e5de', '#d6a23e', '#2f8f7e', '#3b5b9a', '#8c3b5e', '#7d6a58'],
};
/** The order is part of the format: add at the end only. */
export const CHOICES = {
  style: ['Short', 'Afro', 'Long', 'Bun', 'Locs', 'Shaved', 'Cap', 'Beanie', 'Swept', 'Curls', 'Braids', 'Bob', 'Ponytail', 'Puffs', 'Waves', 'Hijab', 'Buzz', 'Twists', 'Snapback', 'Backwards snapback', 'Durag', 'Bucket hat', 'Fade', 'High top', 'Thick locs', 'Cornrows'],
  wear: ['Hoodie', 'T-shirt', 'Jacket', 'Tank top', 'Long sleeves', 'Jersey', 'Crop top', 'Sports bra', 'Shirt', 'Dress', 'Oversized tee', 'Puffer', 'Track jacket'],
  bottom: ['Jeans', 'Joggers', 'Cargos', 'Shorts', 'Court shorts', 'Skirt', 'Leggings', 'Baggy jeans', 'Track pants'], shoe: ['Sneakers', 'High tops', 'Boots', 'Slides', 'Chunky sneakers'],
  brow: ['Natural', 'Thick', 'Thin', 'Sculpted'], beard: ['None', 'Stubble', 'Moustache', 'Goatee', 'Full', 'Boxed'], lash: ['Natural', 'Long', 'Long with liner'], paint: ['None', 'Soft', 'Bold'], spots: ['None', 'A few', 'Many'],
  glasses: ['None', 'Round', 'Square', 'Shades'], ear: ['None', 'Studs', 'Hoops', 'Diamonds'], cans: ['Off', 'On'], chain: ['None', 'Chain', 'Cuban link', 'Medallion', 'Stacked'], wrist: ['None', 'Watch', 'Bracelets', 'Both'],
  grill: ['None', 'Top row'], metal: ['Gold', 'Silver', 'Rose gold'], stance: ['Relaxed', 'Arms crossed', 'Head nod', 'Leaning back'],
  shape: ['Even', 'Tall', 'Egg', 'Pear', 'Block', 'Long jaw', 'Round', 'Heart'],
};
/** 0 to 100, 50 in the middle. */
export const SLIDERS = {
  body: { height: ['Height', 'Shorter', 'Taller'], weight: ['Weight', 'Thinner', 'Heavier'], muscle: ['Muscle', 'Softer', 'Stronger'], frame: ['Figure', 'Straighter', 'Curvier'], shoulders: ['Shoulders', 'Narrower', 'Wider'], chest_: ['Chest', 'Flatter', 'Fuller'], hips: ['Hips', 'Narrower', 'Wider'], legs_: ['Legs', 'Shorter', 'Longer'] },
  face: { head: ['Head', 'Smaller', 'Larger'], headLong: ['Head shape', 'Wider', 'Longer'], jaw: ['Jaw', 'Narrower', 'Wider'], chin: ['Chin', 'Shorter', 'Longer'], cheeks: ['Cheeks', 'Hollow', 'Round'], eyeSize: ['Eye size', 'Smaller', 'Larger'], eyeTilt: ['Eye tilt', 'Down', 'Up'], eyeGap: ['Eye spacing', 'Closer', 'Apart'], nose: ['Nose width', 'Narrower', 'Wider'], noseLong: ['Nose length', 'Flatter', 'Longer'], noseUp: ['Nose tip', 'Down', 'Up'], lips: ['Lips', 'Thinner', 'Fuller'], mouth: ['Mouth', 'Narrower', 'Wider'], ears: ['Ears', 'Smaller', 'Larger'], lids: ['Eyelids', 'Wide awake', 'Heavy'], lines: ['Lines', 'Smooth', 'Deep'] },
};
/** People who come ready-made. `who` in a look is a place in this list; 0 is the one you make yourself. The order is part of the format: add at the end only. */
export const PEOPLE = [null];
const NUMBERS = [...Object.keys(SLIDERS.body), ...Object.keys(SLIDERS.face)], KINDS = Object.keys(CHOICES), PAINTS = Object.keys(COLOURS);
export const PARTS = {
  style: ['short', 'afro', 'long', 'bun', 'locs', null, 'cap', 'beanie', 'swept', 'curls', 'braids', 'bob', 'ponytail', 'puffs', 'waves', 'hijab', 'buzz', 'twists', 'snapback', 'backwards', 'durag', 'bucket', 'fade', 'hightop', 'thicklocs', 'cornrows'],
  wear: ['hoodie', 'tee', 'jacket', 'tank', 'longsleeve', 'jersey', 'crop', 'bra', 'shirt', 'dress', 'bigtee', 'puffer', 'track'], bottom: ['jeans', 'joggers', 'baggy', 'shorts', 'court', 'skirt', 'leggings', 'bigjeans', 'trackpants'], shoe: ['low', 'high', 'boots', 'slides', 'chunky'], brow: ['natural', 'thick', 'thin', 'sculpted'], beard: [null, null, 'moustache', 'goatee', 'full', 'boxed'], glasses: [null, 'round', 'square', 'shades'], ear: [null, 'studs', 'hoops', 'diamonds'], chain: [null, 'chain', 'cuban', 'medallion', 'layers'], stance: ['idle', 'crossed', 'nod', 'lean'] };
/** Styles that are worn on the head and take the accessory colour. */
export const HATS = [6, 7, 15, 18, 19, 20, 21];

/** Keeps what's allowed and drops the rest. Used by the server on whatever a page sends. */
export function clean(from) {
  const a = from && typeof from === 'object' ? from : {}, out = {};
  for (const k of PAINTS) if (typeof a[k] === 'string' && /^#[0-9a-f]{6}$/i.test(a[k])) out[k] = a[k].toLowerCase();
  for (const k of KINDS) if (Number.isInteger(a[k]) && a[k] >= 0 && a[k] < CHOICES[k].length) out[k] = a[k];
  if (Number.isInteger(a.who) && a.who >= 0 && a.who < PEOPLE.length) out.who = a.who;
  for (const k of NUMBERS) if (Number.isFinite(a[k])) out[k] = Math.round(Math.min(100, Math.max(0, a[k])));
  if (Number.isInteger(a.build) && a.build >= 0 && a.build < 3 && !('weight' in out)) out.build = a.build;      // looks from before there were sliders
  return out;
}
const pick = (n, list, k) => list[(n >>> k) % list.length];
const MAN = { frame: 14, weight: 48, muscle: 58, height: 58, shoulders: 58, hips: 46, chest_: 50, legs_: 50, lash: 0, paint: 0 }, WOMAN = { frame: 88, weight: 47, muscle: 50, height: 42, shoulders: 46, hips: 58, chest_: 56, legs_: 54, lash: 1, paint: 1, lips: 58, brow: 0 };
/** Starting points in the creator. They only fill in numbers: every slider and every piece of clothing works on both. */
export const STARTS = { man: MAN, woman: WOMAN };
/** A complete look, for someone who has chosen some of it or none. The same person always gets the same one. */
export function lookFor(avatar = {}, seed = '') {
  let n = 7; for (const c of seed) n = (n * 31 + c.codePointAt(0)) >>> 0;
  n = Math.imul(n ^ (n >>> 15), 2654435761) >>> 0;
  const base = Object.fromEntries(NUMBERS.map(k => [k, 50])), woman = (n >>> 4) % 2, C = COLOURS, some = (k, s) => pick(n, C[k], s);
  Object.assign(base, woman ? WOMAN : MAN, { weight: 38 + (n >>> 9) % 34, height: base.height + (woman ? 34 : 48) - 50 + (n >>> 13) % 20 },
    { skin: some('skin', 2), hair: C.hair[(n >>> 5) % 6], eyes: C.eyes[(n >>> 7) % 4], top: some('top', 8), legs: C.legs[(n >>> 11) % 6], shoes: some('shoes', 14), extra: some('extra', 6),
      style: (woman ? [10, 4, 13, 1, 12, 21, 14, 18, 17, 3] : [22, 10, 4, 20, 18, 17, 23, 1, 19, 7])[(n >>> 17) % 10], wear: (woman ? [0, 6, 11, 12, 10, 2] : [0, 10, 11, 12, 5, 2])[(n >>> 20) % 6], bottom: [7, 2, 8, 7, 1][(n >>> 22) % 5], shoe: [4, 1, 0, 2][(n >>> 24) % 4], brow: woman ? 0 : (n >>> 26) % 2, beard: woman ? 0 : [0, 1, 0, 3, 4, 0][(n >>> 19) % 6], spots: 0, glasses: 0, ear: woman ? 1 + (n >>> 21) % 2 : 0, cans: 0, chain: [2, 3, 1, 2][(n >>> 15) % 4], wrist: (n >>> 12) % 4, grill: (n >>> 27) % 3 ? 0 : 1, metal: (n >>> 28) % 3 === 1 ? 1 : 0, stance: (n >>> 23) % 4, who: 0 });
  // An older look had one colour for hair or hat, and always wore headphones.
  if (avatar.build !== undefined && avatar.weight === undefined) Object.assign(base, { weight: [34, 50, 66][avatar.build] ?? 50, cans: 1 });
  const all = { ...base, ...avatar }; delete all.build;
  if (avatar.build !== undefined && (avatar.style === 6 || avatar.style === 7) && avatar.hair && !avatar.extra) { all.extra = avatar.hair; all.hair = '#17120f'; }
  return all;
}
/** Someone new, for the dice button. */
export function anyone(random = Math.random, keep = {}) { const n = Array.from({ length: 12 }, () => String.fromCharCode(97 + Math.floor(random() * 26))).join(''), look = lookFor({}, n); for (const k of Object.keys(SLIDERS.face)) look[k] = Math.round(50 + (random() + random() - 1) * 42); look.weight = Math.round(24 + random() * 66); look.muscle = Math.round(35 + random() * 50); const some = list => list[Math.floor(random() * list.length)]; look.wear = some(look.frame > 50 ? [0, 1, 2, 3, 4, 5, 6, 7, 10, 11, 12, 9] : [0, 1, 2, 3, 5, 10, 10, 11, 12]); look.bottom = some(look.frame > 50 ? [7, 2, 8, 1, 5, 6, 3, 7] : [7, 7, 2, 8, 1, 4]); look.glasses = some([0, 0, 0, 3, 2]); return { ...look, ...keep }; }
