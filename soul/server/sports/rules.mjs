// The numbers the gym and the court play by. Nothing in here can be bought: everything comes from training and playing.
export const ATTRIBUTES = ['strength', 'stamina', 'speed', 'agility', 'jumping'];
export const START = 25, MOST = 99;
export const fresh = () => Object.fromEntries(ATTRIBUTES.map(a => [a, START]));

// The court, in metres. x runs from hoop to hoop and z from side to side.
export const COURT = { half: 14, side: 7.5, hoopX: 12.425, hoopY: 3.05, arc: 6.75, corner: 6.6 };

// Levels -----------------------------------------------------------------------------------------------------------
export const MAX_LEVEL = 120;
/** What it takes to get from this level to the next. */
export const xpFor = level => 100 + 25 * (level - 1);
export function levelOf(xp) {
  let level = 1, left = Math.max(0, Math.floor(xp));
  while (level < MAX_LEVEL && left >= xpFor(level)) left -= xpFor(level++);
  return { level, into: level === MAX_LEVEL ? 0 : left, next: level === MAX_LEVEL ? 0 : xpFor(level) };
}

/** The most XP a day can bring from each kind of thing, so no one thing is worth grinding. */
export const DAILY = { workout: 500, recording: 400, project: 400, collaboration: 400, scoring: 450, assists: 250, defense: 300, winning: 600, challenge: 600, tournament: 1500, daily: 150 };

// Competitive ranks ------------------------------------------------------------------------------------------------
export const RANKS = [['Demo', 0], ['Single', 900], ['EP', 1050], ['Album', 1200], ['Gold', 1350], ['Platinum', 1500], ['Diamond', 1650], ['Icon', 1850]];
export const START_RATING = 1000, PLACEMENTS = 5;
export function rankOf(rating, played = PLACEMENTS) {
  if (played < PLACEMENTS) return { name: 'Unranked', division: 0, left: PLACEMENTS - played };
  let i = RANKS.length - 1;
  while (i > 0 && rating < RANKS[i][1]) --i;
  const low = i ? RANKS[i][1] : 700, high = RANKS[i + 1]?.[1];
  return { name: RANKS[i][0], division: high ? 3 - Math.min(2, Math.max(0, Math.floor((rating - low) / (high - low) * 3))) : 1 };
}
/** How far a rating moves. Newcomers move faster, so they get to where they belong sooner. */
export const ratingChange = (mine, theirs, won, played) => Math.round((played < 10 ? 48 : 24) * ((won ? 1 : 0) - 1 / (1 + 10 ** ((theirs - mine) / 400))));

// Badges -----------------------------------------------------------------------------------------------------------
export const TIERS = ['Bronze', 'Silver', 'Gold', 'Crimson'];
/** [id, category, name, what for, the count it goes by, how many for each tier, what it helps with on court]. */
const LIST = [
  ['pocket', 'shooting', 'In the Pocket', 'Green jump shots', 'greens', [25, 150, 600, 2000], 'jump'],
  ['longwave', 'shooting', 'Long Wave', 'Threes made', 'threes', [20, 120, 500, 1500], 'three'],
  ['offbeat', 'shooting', 'Off the Beat', 'Shots made right after a stepback', 'stepbacks', [10, 60, 250, 800], 'jump'],
  ['static', 'shooting', 'Through the Static', 'Contested jump shots made', 'contested', [10, 60, 250, 800], 'contest'],
  ['softclip', 'finishing', 'Soft Clip', 'Layups made', 'layups', [25, 150, 600, 2000], 'layup'],
  ['drop', 'finishing', 'The Drop', 'Dunks', 'dunks', [15, 90, 400, 1200], 'dunk'],
  ['topline', 'finishing', 'Topline', 'Alley-oops finished', 'oops', [5, 30, 120, 400], 'oop'],
  ['feature', 'playmaking', 'Featured Artist', 'Assists', 'assists', [20, 120, 500, 1500], 'pass'],
  ['chopper', 'playmaking', 'Sample Chopper', 'Defenders shaken with the dribble', 'shakes', [15, 90, 400, 1200], 'handle'],
  ['lobline', 'playmaking', 'Lob Line', 'Alley-oops thrown', 'lobs', [5, 30, 120, 400], 'pass'],
  ['gate', 'defense', 'Noise Gate', 'Shots blocked', 'blocks', [10, 60, 250, 800], 'block'],
  ['sidechain', 'defense', 'Sidechain', 'Steals', 'steals', [10, 60, 250, 800], 'steal'],
  ['limiter', 'defense', 'Limiter', 'Shots you contested that missed', 'stops', [20, 120, 500, 1500], 'contest'],
  ['bounce', 'athleticism', 'Bounce Down', 'Rebounds', 'rebounds', [30, 180, 700, 2200], 'rebound'],
  ['sustain', 'athleticism', 'Sustain', 'Workouts finished', 'workouts', [10, 60, 250, 700], 'energy'],
  ['tempo', 'athleticism', 'Tempo', 'Perfect reps and strides', 'perfects', [200, 1200, 5000, 16000], 'energy'],
  ['onetake', 'music production', 'One Take', 'Takes recorded', 'takes', [5, 40, 160, 500], null],
  ['master', 'music production', 'Mastered', 'Projects finished', 'finished', [1, 5, 20, 60], null],
  ['session', 'music production', 'Session Player', 'Different people worked with', 'collaborators', [1, 5, 15, 40], null],
  ['versions', 'engineering', 'Version Control', 'Project versions saved', 'versions', [5, 40, 160, 500], null],
  ['handoff', 'engineering', 'Clean Handoff', 'Versions built on someone else’s work', 'handoffs', [3, 20, 80, 250], null],
];
export const BADGES = LIST.map(([id, category, name, what, stat, needs, helps]) => ({ id, category, name, what, stat, needs, helps }));
export const tierOf = (badge, count) => badge.needs.filter(n => count >= n).length;
/** What badges do on court: at most a tenth, and only ever earned. */
export function perksOf(stats) {
  const perks = {};
  for (const b of BADGES) if (b.helps) perks[b.helps] = Math.min(0.1, (perks[b.helps] ?? 0) + tierOf(b, stats[b.stat] ?? 0) * 0.02);
  return perks;
}

// Shooting ---------------------------------------------------------------------------------------------------------
const clamp = (v, low, high) => Math.min(high, Math.max(low, v));
export const SHOTS = { jump: { ideal: 620, base: 30 }, layup: { ideal: 500, base: 44 }, dunk: { ideal: 720, base: 54 }, oop: { ideal: 0, base: 85 } };
/** How high feet are when a hand meets the rim, in metres, and how long getting up there takes. The same for everyone: training decides from how far out, and how. */
export const RISE = 1, LEAP = Math.sqrt(2 * RISE / 9.8);
/** From how far out someone can take off for a dunk. */
export const dunkReach = jumping => 2.35 + jumping * 0.02;
/** The dunks somebody knows. `room` is whether nobody's near enough to spoil a fancy one, `side` whether they come along the baseline. */
export function dunksOf(jumping, { room = true, side = false, standing = false } = {}) {
  if (standing) return ['two'];
  const list = side ? ['reverse', 'one'] : ['one', 'two'];
  if (jumping >= 45) list.push('tomahawk'); if (jumping >= 60 && room) list.push('windmill'); if (jumping >= 75 && room && !side) list.push('spin');
  return list;
}
const touch = { jump: a => a.agility * 0.5 + a.strength * 0.3 + a.stamina * 0.2, layup: a => a.agility * 0.6 + a.speed * 0.4, dunk: a => a.jumping * 0.7 + a.strength * 0.3, oop: a => a.jumping * 0.7 + a.agility * 0.3 };
/** How many milliseconds either side of perfect still count as green. */
export function greenWindow(kind, distance, { attrs, perks = {}, energy = 100 }, contest = 0) {
  const range = kind === 'jump' ? clamp(1.25 - distance * 0.055, 0.35, 1.15) : 1;
  const help = 1 + (perks[kind] ?? 0) + (kind === 'jump' && distance > COURT.arc - 0.2 ? perks.three ?? 0 : 0);
  return SHOTS[kind].base * (0.65 + touch[kind](attrs) * 0.006) * range * help * (0.6 + 0.4 * energy / 100) * (1 - contest * 0.65);
}
/** Decides a shot. `off` is how early (below nought) or late it was let go, in milliseconds. */
export function judge(kind, distance, player, contest, off, random) {
  const green = greenWindow(kind, distance, player, contest), miss = Math.abs(off), perfect = miss <= green;
  const grade = perfect ? 'green' : miss < green + 60 ? off < 0 ? 'early' : 'late' : off < 0 ? 'very early' : 'very late';
  const base = kind === 'jump' ? clamp(0.72 - distance * 0.035, 0.05, 0.62) : 0.8;
  // A green one goes in. Only a heave from the other half has to be lucky as well.
  const chance = perfect ? (kind === 'jump' && distance > 11 ? 0.35 : 1) : base * Math.exp(-(miss - green) / 110) * (1 - contest * 0.6);
  return { grade, green, chance, made: random() < chance };
}
export const isThree = (x, z, hoopX) => Math.abs(z) >= COURT.corner || Math.hypot(x - hoopX, z) >= COURT.arc;
