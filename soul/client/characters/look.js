// What a character's look may be: one flat list of small numbers and colours. The server keeps exactly what clean() lets through.
import { NAMES, PRINTS } from './lines.js';
export const COLOURS = {
  skin: ['#f2cdb8', '#efc6ab', '#eabb98', '#e0ac86', '#d39b70', '#c68a5f', '#b0764c', '#9c6540', '#84532f', '#6f452b', '#583521', '#472b1c', '#35201a'],
  hair: ['#17120f', '#2a1b14', '#3b2417', '#5c3820', '#7a4c27', '#a5713a', '#c79a56', '#e3c78d', '#6e2a1c', '#a63d2b', '#b8622f', '#8a8d95', '#d9d9de'],
  eyes: ['#4a2c17', '#6b4423', '#8a6a35', '#5f7a45', '#4a86a8', '#3d62a8', '#7d8a94', '#6a4a8c'],
  top: ['#23252e', '#e8e5de', '#8d99a3', '#d93848', '#d9654a', '#d6a23e', '#7fa8a0', '#2f8f7e', '#3b5b9a', '#6a5ae0', '#8c3b5e', '#6b7a4a'],
  coat: ['#38465e', '#23252e', '#e8e5de', '#7a4c27', '#d93848', '#6b7a4a', '#2f8f7e', '#c79a56', '#8c3b5e', '#8a8d95'], tips: ['#c79a56', '#e3c78d', '#a63d2b', '#d93848', '#e27fb0', '#5a49c9', '#2f9c8f', '#d9d9de', '#a5713a'],
  legs: ['#1e2027', '#38465e', '#5b6f8f', '#6e6253', '#9a9da6', '#40302a', '#d9d5cb', '#d93848'], shoes: ['#f1f1f3', '#17181c', '#c9402f', '#6a5ae0', '#8a7560', '#3b5b9a'],
  extra: ['#d93848', '#23252e', '#e8e5de', '#d6a23e', '#2f8f7e', '#3b5b9a', '#8c3b5e', '#7d6a58'],
};
/** The order is part of the format: add at the end only. */
export const CHOICES = {
  style: ['Short', 'Afro', 'Long', 'Bun', 'Locs', 'Shaved', 'Cap', 'Beanie', 'Swept', 'Curls', 'Braids', 'Bob', 'Ponytail', 'Puffs', 'Waves', 'Hijab', 'Buzz', 'Twists', 'Snapback', 'Backwards snapback', 'Durag', 'Bucket hat', 'Fade', 'High top', 'Thick locs', 'Cornrows', 'Loc bun', 'Half-up locs', 'Wicks', 'Locs with gold', 'Space buns', 'Frohawk', 'Box braids', 'Braids with beads', 'Half up, waves', 'Big curls', 'Long spiral curls', 'Curly puff', 'Curly bob', 'High ponytail', 'Curly ponytail', 'Braided ponytail', 'Low bun, middle part', 'Two braids', 'Side part, long waves', 'Bantu knots', 'Finger waves', 'Extra long, straight', 'Extra long waves', 'Extra long curls', 'Extra long box braids', 'Extra long locs', 'Extra long ponytail', 'Extra long braid'],
  edges: ['None', 'Soft', 'Swoops', 'Big swirls'],
  wear: ['Hoodie', 'T-shirt', 'Jacket', 'Tank top', 'Long sleeves', 'Jersey', 'Crop top', 'Sports bra', 'Shirt', 'Dress', 'Oversized tee', 'Puffer', 'Track jacket', 'Ribbed tank', 'Cropped tank', 'Halter top', 'Roll neck', 'Sweater', 'Cut-off tee', 'Baseball jersey', 'Hockey jersey', 'Rugby shirt'],
  bottom: ['Jeans', 'Joggers', 'Cargos', 'Shorts', 'Court shorts', 'Skirt', 'Leggings', 'Baggy jeans', 'Track pants', 'Pleated mini skirt', 'Denim skirt', 'Long slit skirt', 'Leather trousers', 'Flares', 'Bike shorts', 'Jorts', 'Stacked jeans', 'Work trousers'], shoe: ['Sneakers', 'High tops', 'Boots', 'Slides', 'Chunky sneakers', 'Runners', 'Skate shoes', 'Retro high tops', 'Tall boots', 'Combat boots', 'Platform boots', 'Court lows', 'Shell toes', 'Basketball highs', 'Slip-ons', 'Puffy skate shoes', 'Foam clogs', 'Work boots', 'Puffer boots', 'Chelsea boots'],
  brow: ['Natural', 'Thick', 'Thin', 'Sculpted'], beard: ['None', 'Stubble', 'Moustache', 'Goatee', 'Full', 'Boxed'], lash: ['Natural', 'Long', 'Long with liner'], paint: ['None', 'Soft', 'Bold', 'Gold eyes', 'Teal eyes', 'Violet eyes', 'Rose eyes'], spots: ['None', 'A few', 'Many'],
  glasses: ['None', 'Round', 'Square', 'Shades'], ear: ['None', 'Studs', 'Hoops', 'Diamonds'], cans: ['Off', 'On'], chain: ['None', 'Chain', 'Cuban link', 'Medallion', 'Stacked'], wrist: ['None', 'Watch', 'Bracelets', 'Both'],
  grill: ['None', 'Top row'], metal: ['Gold', 'Silver', 'Rose gold'], stance: ['Relaxed', 'Arms crossed', 'Head nod', 'Leaning back', 'Hand on hip'],
  over: ['None', 'Denim jacket', 'Varsity jacket', 'Puffer', 'Cardigan', 'Long coat', 'Fur jacket', 'Leather jacket', 'Flannel shirt', 'Puffer vest', 'Zip hoodie', 'Bomber jacket', 'Coach jacket', 'Utility vest'], hat: ['None', 'Cap', 'Beanie', 'Snapback', 'Backwards snapback', 'Durag', 'Bucket hat', 'Hijab', 'Headband', 'Bandana', 'Ski mask', 'Open-face ski mask', 'Pom beanie', 'Fisherman beanie', 'Trucker hat'],
  tuck: ['Out', 'Tucked in'], dye: ['One colour', 'Tips', 'Streaks'], pattern: ['Plain', 'Plaid', 'Stripes', 'Camo'], overPattern: ['Plain', 'Plaid', 'Stripes', 'Camo'], legPattern: ['Plain', 'Plaid', 'Stripes', 'Camo'],
  shape: ['Even', 'Tall', 'Egg', 'Pear', 'Block', 'Long jaw', 'Round', 'Heart'],
  // The clothing lines: which app's, and how its icon is worn, for each thing somebody has on.
  topBrand: ['None', ...NAMES], topPrint: PRINTS, coatBrand: ['None', ...NAMES], coatPrint: PRINTS, legBrand: ['None', ...NAMES], legPrint: PRINTS, hatBrand: ['None', ...NAMES], hatPrint: PRINTS, shoeBrand: ['None', ...NAMES], shoePrint: PRINTS, pendant: ['None', ...NAMES],
};
/** Things that go on together, as many at once as anybody likes. Each is one bit of a number. The order is part of the format: add at the end only. */
export const SETS = {
  chains: ['Choker', 'Fine chain', 'Pearls', 'Heart', 'Cuban link', 'Bolt', 'Rope chain', 'Medallion', 'Key', 'Microphone', 'Tennis chain', 'Iced Cuban', 'Figaro chain', 'Dog tags'],
  pierced: ['Studs', 'Hoops', 'Diamonds', 'Big hoops', 'Drops', 'Ear rims', 'Nose stud', 'Nose ring', 'Septum ring', 'Eyebrow', 'Lip ring'],
  hands: ['Watch', 'Bracelets', 'Rings', 'Iced watch', 'Square watch', 'Digital watch', 'Cuban bracelet', 'Tennis bracelet', 'Beaded bracelets', 'Signet ring', 'Iced rings'], carried: ['Belt', 'Hip chains', 'Crossbody bag', 'Scarf'],
};
/** 0 to 100, 50 in the middle. */
export const SLIDERS = {
  body: { height: ['Height', 'Shorter', 'Taller'], weight: ['Weight', 'Thinner', 'Heavier'], muscle: ['Muscle', 'Softer', 'Stronger'], frame: ['Figure', 'Straighter', 'Curvier'], shoulders: ['Shoulders', 'Narrower', 'Wider'], chest_: ['Chest', 'Flatter', 'Fuller'], waist: ['Waist', 'Smaller', 'Wider'], hips: ['Hips', 'Narrower', 'Wider'], seat: ['Seat', 'Flatter', 'Rounder'], thighs: ['Thighs', 'Slimmer', 'Thicker'], calves: ['Calves', 'Slimmer', 'Fuller'], arms: ['Arms', 'Slimmer', 'Thicker'], legs_: ['Legs', 'Shorter', 'Longer'], neckLong: ['Neck', 'Shorter', 'Longer'] },
  face: { head: ['Head', 'Smaller', 'Larger'], headLong: ['Head shape', 'Wider', 'Longer'], jaw: ['Jaw', 'Narrower', 'Wider'], chin: ['Chin', 'Shorter', 'Longer'], cheeks: ['Cheeks', 'Hollow', 'Round'], eyeSize: ['Eye size', 'Smaller', 'Larger'], eyeTilt: ['Eye tilt', 'Down', 'Up'], eyeGap: ['Eye spacing', 'Closer', 'Apart'], nose: ['Nose width', 'Narrower', 'Wider'], noseLong: ['Nose length', 'Flatter', 'Longer'], noseUp: ['Nose tip', 'Down', 'Up'], lips: ['Lips', 'Thinner', 'Fuller'], mouth: ['Mouth', 'Narrower', 'Wider'], ears: ['Ears', 'Smaller', 'Larger'], lids: ['Eyelids', 'Wide awake', 'Heavy'], lines: ['Felt', 'Smooth', 'Fuzzy'] },
};
/** People who come ready-made. `who` in a look is a place in this list; 0 is the one you make yourself. The order is part of the format: add at the end only. */
export const PEOPLE = [null];
const NUMBERS = [...Object.keys(SLIDERS.body), ...Object.keys(SLIDERS.face)], KINDS = Object.keys(CHOICES), PAINTS = Object.keys(COLOURS);
export const PARTS = {
  style: ['short', 'afro', 'long', 'bun', 'locs', null, 'cap', 'beanie', 'swept', 'curls', 'braids', 'bob', 'ponytail', 'puffs', 'waves', 'hijab', 'buzz', 'twists', 'snapback', 'backwards', 'durag', 'bucket', 'fade', 'hightop', 'thicklocs', 'cornrows', 'locbun', 'halflocs', 'wicks', 'beadlocs', 'spacebuns', 'frohawk', 'boxbraids', 'fulani', 'halfup', 'bigcurls', 'spirals', 'curlypuff', 'curlybob', 'highpony', 'curlypony', 'braidpony', 'lowbun', 'twobraids', 'sidewaves', 'bantu', 'fingerwaves', 'longstraight', 'longwaves', 'longcurls', 'longbraids', 'longlocs', 'longpony', 'longplait'], edges: [null, 'edgesoft', 'edgeswoop', 'edgeswirl'],
  wear: ['hoodie', 'tee', 'jacket', 'tank', 'longsleeve', 'jersey', 'crop', 'bra', 'shirt', 'dress', 'bigtee', 'puffer', 'track', 'ribtank', 'croptank', 'halter', 'rollneck', 'sweater', 'cutoff', 'baseball', 'hockey', 'rugby'], bottom: ['jeans', 'joggers', 'baggy', 'shorts', 'court', 'skirt', 'leggings', 'bigjeans', 'trackpants', 'mini', 'denimskirt', 'slitskirt', 'leather', 'flares', 'bikers', 'jorts', 'stacked', 'work'], shoe: ['low', 'high', 'boots', 'slides', 'chunky', 'runner', 'skate', 'retro', 'tall', 'combat', 'platform', 'court', 'shell', 'hoop', 'slipon', 'puffy', 'clogs', 'work', 'puffboot', 'chelsea'], brow: ['natural', 'thick', 'thin', 'sculpted'], beard: [null, null, 'moustache', 'goatee', 'full', 'boxed'], glasses: [null, 'round', 'square', 'shades'], over: [null, 'denim', 'varsity', 'puffer', 'cardigan', 'coat', 'fur', 'leather', 'flannel', 'vest', 'ziphoodie', 'bomber', 'coach', 'utility'], hat: [null, 'cap', 'beanie', 'snapback', 'backwards', 'durag', 'bucket', 'hijab', 'headband', 'bandana', 'ski', 'balaclava', 'pom', 'fisher', 'trucker'],
  chains: ['chain.choker', 'extra.chain', 'chain.pearls', 'chain.heart', 'extra.cuban', 'chain.bolt', 'chain.rope', 'extra.medallion', 'chain.key', 'chain.mic', 'chain.tennis', 'chain.icecuban', 'chain.figaro', 'chain.dogtags'], pierced: ['extra.studs', 'extra.hoops', 'extra.diamonds', 'pierced.bighoops', 'pierced.drops', 'pierced.helix', 'pierced.nosestud', 'pierced.nosering', 'pierced.septum', 'pierced.browbar', 'pierced.lipring'], hands: ['extra.watch', 'extra.bracelets', 'extra.rings', 'wrist.icewatch', 'wrist.squarewatch', 'wrist.digital', 'wrist.cubanwrist', 'wrist.tennis', 'wrist.beads', 'wrist.signet', 'wrist.icerings'], pendant: [null, ...NAMES.map(n => `pendant.${n.toLowerCase()}`)], carried: ['carried.belt', 'carried.walletchain', 'carried.crossbody', 'carried.scarf'],
  stance: ['idle', 'crossed', 'nod', 'lean', 'hip'] };
/** Styles that are worn on the head and take the accessory colour. */
export const HATS = [6, 7, 15, 18, 19, 20, 21];
/** How far the soles lift whoever wears them. */
export const LIFT = { low: 0.028, high: 0.028, boots: 0.03, slides: 0.024, chunky: 0.04, runner: 0.036, skate: 0.024, retro: 0.03, tall: 0.046, combat: 0.044, platform: 0.078, court: 0.036, shell: 0.027, hoop: 0.038, slipon: 0.025, puffy: 0.034, clogs: 0.034, work: 0.038, puffboot: 0.034, chelsea: 0.03 };
/** Hats that go over the whole head: hair, beard and ears are inside. */
export const MASKS = [10, 11];
/** Only one of each of these fits on one wrist: as bits of `hands`. The last one chosen stays. */
export const ONEWRIST = [1 | 8 | 16 | 32, 2 | 64 | 256];
/** Tops that leave the waist to be seen, bottoms that are skirts. */
export const SHORT = [6, 7, 14, 15], SKIRTS = [5, 9, 10, 11];

/** Keeps what's allowed and drops the rest. Used by the server on whatever a page sends. */
export function clean(from) {
  const a = from && typeof from === 'object' ? from : {}, out = {};
  for (const k of PAINTS) if (typeof a[k] === 'string' && /^#[0-9a-f]{6}$/i.test(a[k])) out[k] = a[k].toLowerCase();
  for (const k of KINDS) if (Number.isInteger(a[k]) && a[k] >= 0 && a[k] < CHOICES[k].length) out[k] = a[k];
  for (const k of Object.keys(SETS)) if (Number.isInteger(a[k]) && a[k] >= 0 && a[k] < 1 << SETS[k].length) out[k] = a[k];
  if (Number.isInteger(a.who) && a.who >= 0 && a.who < PEOPLE.length) out.who = a.who;
  for (const k of NUMBERS) if (Number.isFinite(a[k])) out[k] = Math.round(Math.min(100, Math.max(0, a[k])));
  if (Number.isInteger(a.build) && a.build >= 0 && a.build < 3 && !('weight' in out)) out.build = a.build;      // looks from before there were sliders
  return out;
}
const pick = (n, list, k) => list[(n >>> k) % list.length];
/** What was one choice before there were many at once. */
function older(look, from) {
  if (from.chains === undefined && from.chain !== undefined) look.chains = [0, 2, 16, 128, 8 | 16 | 128][from.chain] ?? 0;
  if (from.pierced === undefined && from.ear !== undefined) look.pierced = [0, 1, 2, 4][from.ear] ?? 0;
  if (from.hands === undefined && from.wrist !== undefined) look.hands = from.wrist & 3;
  if (from.edges === undefined && from.style !== undefined) look.edges = 0;
  if (from.hat === undefined && from.style !== undefined) look.hat = 0;
  if (from.wear !== undefined && from.over === undefined) look.over = look.carried = look.dye = 0;
  const hat = HATS.indexOf(look.style); if (hat >= 0) { look.hat = [1, 2, 7, 3, 4, 5, 6][hat]; look.style = 16; }
  return look;
}
const MAN = { frame: 14, weight: 48, muscle: 58, height: 58, shoulders: 58, hips: 46, chest_: 50, legs_: 50, waist: 50, seat: 46, thighs: 50, lines: 24, lids: 50, lash: 0, paint: 0, edges: 0 }, WOMAN = { frame: 88, weight: 47, muscle: 50, height: 42, shoulders: 46, hips: 78, chest_: 66, legs_: 56, waist: 24, seat: 84, thighs: 72, calves: 60, neckLong: 58, headLong: 58, jaw: 40, cheeks: 58, nose: 38, noseLong: 40, eyeSize: 60, eyeTilt: 68, lines: 4, lids: 60, lash: 2, paint: 1, lips: 72, brow: 3, edges: 2 },
  CURVY = { ...WOMAN, weight: 50, hips: 94, seat: 100, thighs: 88, waist: 0, chest_: 82, calves: 64, paint: 2, style: 36, pierced: 8, edges: 3 };
/** Starting points in the creator. They only fill in numbers: every slider and every piece of clothing works on both. */
export const STARTS = { man: MAN, woman: WOMAN, curvy: CURVY };
/** A complete look, for someone who has chosen some of it or none. The same person always gets the same one. */
export function lookFor(avatar = {}, seed = '') {
  let n = 7; for (const c of seed) n = (n * 31 + c.codePointAt(0)) >>> 0;
  n = Math.imul(n ^ (n >>> 15), 2654435761) >>> 0;
  const base = Object.fromEntries(NUMBERS.map(k => [k, 50])), woman = (n >>> 4) % 2, C = COLOURS, some = (k, s) => pick(n, C[k], s);
  Object.assign(base, woman ? WOMAN : MAN, { weight: 38 + (n >>> 9) % 34, height: base.height + (woman ? 34 : 48) - 50 + (n >>> 13) % 20 },
    { skin: some('skin', 2), hair: C.hair[(n >>> 5) % 6], eyes: C.eyes[(n >>> 7) % 4], top: some('top', 8), legs: C.legs[(n >>> 11) % 6], shoes: some('shoes', 14), extra: some('extra', 6), coat: some('coat', 12), tips: some('tips', 10),
      style: (woman ? [35, 36, 37, 38, 40, 32, 42, 39, 13, 44, 41, 43] : [22, 10, 4, 28, 25, 17, 23, 1, 26, 24, 16, 22])[(n >>> 17) % 12], hat: [0, 0, 0, 0, 0, 3, 5, 4][(n >>> 2) % 8], wear: (woman ? [6, 14, 13, 15, 7, 9, 16, 14] : [0, 10, 1, 13, 5, 17, 18, 3])[(n >>> 20) % 8], over: [0, 1, 2, 0, 7, 3, 8, 0, woman ? 6 : 9, 0][(n >>> 18) % 10], bottom: (woman ? [6, 9, 13, 10, 11, 12] : [7, 2, 8, 7, 1, 12])[(n >>> 22) % 6], shoe: (woman ? [4, 7, 9, 5, 8, 10] : [4, 7, 0, 2, 5, 9])[(n >>> 24) % 6], brow: woman ? 3 : (n >>> 26) % 2, beard: woman ? 0 : [0, 1, 0, 3, 5, 0][(n >>> 19) % 6], spots: 0, glasses: 0, ear: 0, cans: 0, chain: 0, wrist: 0,
      chains: [16, 2, 128 | 16, 2 | 32, 64, 1 | 8, 0, 4 | 256][(n >>> 15) % 8], pierced: woman ? [1, 2 | 64, 8, 16 | 128, 1 | 256, 2 | 32][(n >>> 21) % 6] : [0, 0, 4, 1, 0, 64][(n >>> 21) % 6], hands: (n >>> 12) % 8, carried: [0, 0, 0, 4, 2, 0][(n >>> 25) % 6], tuck: 0, dye: [0, 0, 0, 1][(n >>> 16) % 4], pattern: 0, overPattern: 0, legPattern: 0, topBrand: 0, topPrint: 0, coatBrand: 0, coatPrint: 0, legBrand: 0, legPrint: 0, hatBrand: 0, hatPrint: 0, shoeBrand: 0, shoePrint: 0, pendant: 0, grill: (n >>> 27) % 5 ? 0 : 1, metal: (n >>> 28) % 3 === 1 ? 1 : 0, stance: (n >>> 23) % 4, shape: [0, 0, 1, 2, 7, 0, 6, 4][(n >>> 10) % 8], who: 0 });
  // An older look had one colour for hair or hat, and always wore headphones.
  if (avatar.build !== undefined && avatar.weight === undefined) Object.assign(base, { weight: [34, 50, 66][avatar.build] ?? 50, cans: 1 });
  const all = { ...base, ...avatar }; delete all.build;
  if (avatar.build !== undefined && (avatar.style === 6 || avatar.style === 7) && avatar.hair && !avatar.extra) { all.extra = avatar.hair; all.hair = '#17120f'; }
  return older(all, avatar);
}
/** Someone new, for the dice button. */
export function anyone(random = Math.random, keep = {}) {
  const n = Array.from({ length: 12 }, () => String.fromCharCode(97 + Math.floor(random() * 26))).join(''), look = lookFor({}, n), some = list => list[Math.floor(random() * list.length)], woman = look.frame > 50;
  for (const k of Object.keys(SLIDERS.face)) if (k !== 'lines') look[k] = Math.round(50 + (random() + random() - 1) * 42);
  look.lines = Math.round((woman ? 4 : 14) + random() ** 3 * 60); look.weight = Math.round(26 + random() * 60); look.muscle = Math.round(35 + random() * 50); for (const k of ['waist', 'seat', 'thighs', 'arms', 'calves', 'hips', 'chest_']) look[k] = Math.round(Math.min(92, Math.max(12, (look[k] ?? 50) + (random() + random() - 1) * 34)));
  look.wear = some(woman ? [0, 1, 6, 13, 13, 14, 14, 15, 16, 17, 10, 9] : [0, 0, 1, 3, 5, 10, 10, 13, 16, 17, 18]); look.bottom = some(woman ? [7, 2, 9, 9, 10, 11, 12, 13, 6, 14] : [7, 7, 2, 8, 1, 4, 12, 0]); look.over = some([0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9]); look.shoe = some([0, 1, 4, 5, 6, 7, 2, 9, woman ? 8 : 7, woman ? 10 : 5]);
  look.glasses = some([0, 0, 0, 0, 3, 2]); look.dye = some([0, 0, 0, 1, 2]); if (look.over === 8) look.overPattern = 1; if (look.bottom === 9) look.legPattern = some([0, 1, 1]);
  return { ...look, ...keep };
}

/** What comes off for sport, whatever somebody has on: coats, bags, chains and hats with a brim. Hair, durags, headbands, glasses and piercings stay. */
export const forSport = look => ({ ...look, topBrand: 0, coatBrand: 0, legBrand: 0, hatBrand: 0, shoeBrand: 0, over: 0, carried: 0, chain: 0, chains: 0, cans: 0, tuck: 0, pattern: 0, overPattern: 0, legPattern: 0, pendant: 0, hands: 0, hat: [1, 2, 3, 4, 6, 10, 11, 12, 13, 14].includes(look.hat) ? 0 : look.hat });
