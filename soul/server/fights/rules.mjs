// The numbers a fight goes by, shared by the server, which decides, and the page, which only shows.
/** The ring: half its length and depth in metres, and how far from the middle of the alley it lies. */
export const RING = { x: 4.1, z: 2.1, at: -0.9 };
export const TICK = 1 / 60, HEALTH = 100, WIND = 100, ROUND = 60, WINS = 2;

/** Every move. Milliseconds: `wind` before it can land, `live` while it can, `back` until the next thing. `reach` in metres between two middles.
 *  `hurt` is health, `cost` breath, `stun` how long it holds somebody it hits, `push` metres a second, `shake` how much nearer to being knocked over. */
export const MOVES = {
  jab: { name: 'Jab', button: 'punch', wind: 95, live: 60, back: 130, reach: 1.04, hurt: 4, cost: 5, stun: 230, push: 1.1, shake: 7, high: true, leads: ['cross', 'hook', 'jab', 'round', 'body', 'elbow', 'low', 'teep', 'side'] },
  cross: { name: 'Cross', button: 'punch', wind: 135, live: 65, back: 200, reach: 1.1, hurt: 7, cost: 8, stun: 290, push: 1.8, shake: 14, high: true, leads: ['hook', 'upper', 'front', 'round', 'body', 'liver', 'low', 'knee'] },
  hook: { name: 'Hook', button: 'punch', wind: 160, live: 70, back: 250, reach: 0.98, hurt: 9, cost: 10, stun: 330, push: 1.6, shake: 20, high: true, side: true, leads: ['upper', 'round', 'sweep', 'body', 'liver'] },
  upper: { name: 'Uppercut', button: 'heavy', wind: 260, live: 75, back: 400, reach: 0.96, hurt: 14, cost: 17, stun: 420, push: 2.2, shake: 62, high: true, leads: [] },
  front: { name: 'Front kick', button: 'kick', wind: 215, live: 75, back: 290, reach: 1.42, hurt: 9, cost: 11, stun: 300, push: 3.9, shake: 16, high: false, leads: [] },
  round: { name: 'Roundhouse', button: 'kick', wind: 270, live: 80, back: 380, reach: 1.38, hurt: 13, cost: 16, stun: 400, push: 2.6, shake: 40, high: true, side: true, leads: [] },
  sweep: { name: 'Sweep', button: 'heavy', wind: 280, live: 90, back: 420, reach: 1.24, hurt: 6, cost: 15, stun: 300, push: 0.8, shake: 100, high: false, low: true, side: true, leads: [] },
  // Boxing. `tire` is breath it takes out of whoever it lands on.
  body: { name: 'Body hook', wind: 150, live: 70, back: 230, reach: 0.98, hurt: 7, cost: 9, stun: 320, push: 0.9, shake: 14, high: false, tire: 12, leads: ['hook', 'upper', 'liver'] },
  overhand: { name: 'Overhand', wind: 250, live: 75, back: 360, reach: 1.12, hurt: 13, cost: 16, stun: 420, push: 2.2, shake: 46, high: true, leads: [] },
  liver: { name: 'Liver shot', wind: 230, live: 70, back: 380, reach: 0.96, hurt: 10, cost: 16, stun: 620, push: 0.6, shake: 40, high: false, tire: 30, leads: [] },
  // Kickboxing.
  low: { name: 'Leg kick', wind: 190, live: 75, back: 260, reach: 1.24, hurt: 9, cost: 9, stun: 270, push: 0.7, shake: 34, high: false, side: true, leads: ['cross', 'round'] },
  knee: { name: 'Knee', wind: 230, live: 75, back: 330, reach: 1.02, hurt: 13, cost: 15, stun: 400, push: 1.6, shake: 44, high: false, leads: ['elbow'] },
  elbow: { name: 'Elbow', wind: 140, live: 65, back: 260, reach: 0.9, hurt: 11, cost: 11, stun: 330, push: 1.2, shake: 24, high: true, side: true, leads: ['knee', 'low'] },
  spin: { name: 'Spinning kick', wind: 310, live: 85, back: 420, reach: 1.46, hurt: 16, cost: 20, stun: 420, push: 4.2, shake: 70, high: false, leads: [] },
  // Wrestling. `charge` is how fast it steps in, metres a second.
  forearm: { name: 'Forearm', wind: 140, live: 70, back: 240, reach: 1.05, hurt: 8, cost: 8, stun: 300, push: 1.6, shake: 18, high: true, leads: ['forearm', 'chop', 'slam', 'ram'] },
  ram: { name: 'Shoulder ram', wind: 230, live: 90, back: 380, reach: 1.26, hurt: 11, cost: 14, stun: 360, push: 4, shake: 55, high: false, charge: 3, leads: [] },
  chop: { name: 'Double axe', wind: 260, live: 75, back: 360, reach: 1.1, hurt: 12, cost: 15, stun: 420, push: 1, shake: 50, high: true, leads: [] },
  // Taking hold of somebody. A guard doesn't stop it; a dodge, a quicker hit, or any button in the first moment does.
  // `for` is how long the two are locked together, `at` when it hurts, `gap` how far apart they are, `across` whether they land sideways,
  // and `follow` how far whoever does it has gone after them by the end.
  slam: { name: 'Body slam', wind: 230, live: 90, back: 430, reach: 1.08, hurt: 19, cost: 20, high: false, leads: [], grab: { for: 1.35, at: 1.0, gap: 0.62, across: true } },
  press: { name: 'Overhead throw', wind: 300, live: 90, back: 480, reach: 1.06, hurt: 26, cost: 26, high: false, leads: [], grab: { for: 1.7, at: 1.3, gap: 0.62, across: true } },
  takedown: { name: 'Takedown', wind: 240, live: 110, back: 420, reach: 1.3, hurt: 13, cost: 17, high: false, charge: 2.8, leads: [], grab: { for: 1.15, at: 0.55, gap: 0.72, follow: 1.0, lays: 1.3 } },
  // Submissions. In a hold, `rate` is health a second from `from` on, until they get out or it's let go.
  palm: { name: 'Palm strike', wind: 105, live: 60, back: 150, reach: 1.04, hurt: 5, cost: 6, stun: 250, push: 1.3, shake: 10, high: true, leads: ['palm', 'cross', 'trip', 'front'] },
  trip: { name: 'Trip', wind: 190, live: 80, back: 360, reach: 0.98, hurt: 9, cost: 14, high: false, leads: [], grab: { for: 1.0, at: 0.5, gap: 0.6, follow: 0.2, lays: 0.9 } },
  choke: { name: 'Choke', wind: 240, live: 90, back: 440, reach: 0.96, hurt: 2, cost: 18, high: true, leads: [], grab: { for: 2.9, at: 0.3, gap: 0.6, from: 0.5, rate: 7, hold: true, stands: true } },
  ankle: { name: 'Ankle lock', wind: 260, live: 100, back: 440, reach: 1.12, hurt: 5, cost: 20, high: false, leads: [], grab: { for: 3.3, at: 0.5, gap: 0.62, from: 0.9, rate: 7, hold: true, follow: 1.36 } },
  // Muay Thai: a long push with the foot, and knees with both hands behind their neck.
  teep: { name: 'Push kick', wind: 180, live: 75, back: 250, reach: 1.4, hurt: 6, cost: 11, stun: 270, push: 3.6, shake: 14, high: false, leads: ['elbow', 'low'] },
  clinch: { name: 'Clinch knees', wind: 230, live: 90, back: 430, reach: 1.0, hurt: 3, cost: 20, high: false, leads: [], grab: { for: 2.3, at: 0.5, gap: 0.6, from: 0.62, rate: 4, hold: true, stands: true } },
  // Karate: straight from the hip, the edge of the hand, the back of the fist and the side of the foot.
  reverse: { name: 'Reverse punch', wind: 130, live: 65, back: 190, reach: 1.08, hurt: 6, cost: 9, stun: 280, push: 1.7, shake: 11, high: false, leads: ['backfist', 'knife', 'side'] },
  backfist: { name: 'Backfist', wind: 125, live: 65, back: 220, reach: 1.06, hurt: 7, cost: 10, stun: 300, push: 1.2, shake: 18, high: true, side: true, leads: ['reverse', 'front', 'side'] },
  knife: { name: 'Knife hand', wind: 220, live: 75, back: 340, reach: 1.04, hurt: 9, cost: 16, stun: 400, push: 1.4, shake: 40, high: true, side: true, leads: [] },
  side: { name: 'Side kick', wind: 235, live: 80, back: 320, reach: 1.48, hurt: 10, cost: 12, stun: 330, push: 4.4, shake: 26, high: false, leads: [] },
  // Taekwondo: the heel comes down from over their head.
  axe: { name: 'Axe kick', wind: 265, live: 80, back: 400, reach: 1.3, hurt: 17, cost: 18, stun: 440, push: 1.2, shake: 66, high: true, leads: [] },
  // Judo: in close, under them and over.
  hip: { name: 'Hip throw', wind: 210, live: 90, back: 410, reach: 1.12, hurt: 11, cost: 20, high: false, charge: 2.2, leads: [], grab: { for: 1.2, at: 0.82, gap: 0.62, across: true } },
  shoulder: { name: 'Shoulder throw', wind: 280, live: 90, back: 460, reach: 1.1, hurt: 16, cost: 25, high: false, charge: 2, leads: [], grab: { for: 1.45, at: 1.02, gap: 0.62, across: true } },
  // Capoeira: whole turns, one of them with both hands on the ground.
  crescent: { name: 'Crescent kick', wind: 245, live: 85, back: 320, reach: 1.38, hurt: 13, cost: 14, stun: 380, push: 2.0, shake: 38, high: true, side: true, leads: ['sweep'] },
  compass: { name: 'Compass kick', wind: 310, live: 90, back: 420, reach: 1.46, hurt: 16, cost: 20, stun: 440, push: 2.6, shake: 74, high: true, side: true, leads: [] } };
/** How somebody fights: what each button throws, by itself and with the guard held. Everybody has the same health and breath whatever they pick. */
export const STYLES = {
  street: { name: 'Street', about: 'A bit of everything', plain: { punch: 'jab', kick: 'front', heavy: 'upper' }, held: { punch: 'hook', kick: 'round', heavy: 'sweep' } },
  boxing: { name: 'Boxing', about: 'Fast hands and body shots', plain: { punch: 'jab', kick: 'body', heavy: 'upper' }, held: { punch: 'hook', kick: 'overhand', heavy: 'liver' } },
  kickboxing: { name: 'Kickboxing', about: 'Kicks, knees and elbows', plain: { punch: 'jab', kick: 'low', heavy: 'knee' }, held: { punch: 'elbow', kick: 'round', heavy: 'spin' } },
  wrestling: { name: 'Wrestling', about: 'Grab them and slam them', plain: { punch: 'forearm', kick: 'ram', heavy: 'slam' }, held: { punch: 'chop', kick: 'takedown', heavy: 'press' } },
  submissions: { name: 'Submissions', about: 'Trips, chokes and locks', plain: { punch: 'palm', kick: 'front', heavy: 'choke' }, held: { punch: 'trip', kick: 'sweep', heavy: 'ankle' } },
  muaythai: { name: 'Muay Thai', about: 'Elbows, knees and the clinch', plain: { punch: 'jab', kick: 'teep', heavy: 'knee' }, held: { punch: 'elbow', kick: 'low', heavy: 'clinch' } },
  karate: { name: 'Karate', about: 'One clean hit at a time', plain: { punch: 'reverse', kick: 'front', heavy: 'knife' }, held: { punch: 'backfist', kick: 'side', heavy: 'spin' } },
  taekwondo: { name: 'Taekwondo', about: 'Long, high kicks', plain: { punch: 'jab', kick: 'side', heavy: 'axe' }, held: { punch: 'backfist', kick: 'round', heavy: 'spin' } },
  judo: { name: 'Judo', about: 'Get close and throw them', plain: { punch: 'forearm', kick: 'trip', heavy: 'hip' }, held: { punch: 'palm', kick: 'front', heavy: 'shoulder' } },
  capoeira: { name: 'Capoeira', about: 'Always moving, kicks from anywhere', plain: { punch: 'palm', kick: 'crescent', heavy: 'sweep' }, held: { punch: 'elbow', kick: 'front', heavy: 'compass' } } };
export const styleOf = name => Object.hasOwn(STYLES, name) ? name : 'street';
const HAS = Object.fromEntries(Object.entries(STYLES).map(([k, { plain, held }]) => [k, new Map([...Object.entries(held), ...Object.entries(plain)].map(([b, m]) => [m, b]))]));
for (const k of ['street', 'boxing', 'kickboxing', 'submissions', 'muaythai', 'taekwondo']) HAS[k].set('cross', 'punch');      // only ever thrown after something else
/** Locked together: 'slam:on' does it and 'slam:in' has it done to them. */
export const LOCK = { on: ':on', in: ':in' }, BREAK = 0.3, SLIP = 0.13, LIES = 0.42;      // the moment a grab can be broken, how much of a hold one press undoes, how far behind their feet's spot somebody's hips lie
export const lockOf = doing => { const i = doing.indexOf(':'); return i < 0 ? null : { kind: doing.slice(0, i), on: doing.endsWith(LOCK.on) }; };
/** Which move a button throws. `open` is the buttons whose guarded move they've learned, or null for all of them; until then the plain one comes out. `after` is a move that has just landed or been blocked, which other moves may follow at once. */
export function choose(button, guard = false, after = null, style = 'street', open = null) {
  const { plain, held } = STYLES[styleOf(style)], has = HAS[styleOf(style)]; if (!Object.hasOwn(plain, button)) return null; const shut = open ? Object.keys(held).filter(b => !open.includes(b)).map(b => held[b]) : []; if (shut.includes(held[button])) guard = false;
  const leads = after ? MOVES[after].leads.filter(k => has.has(k) && !shut.includes(k)) : [];
  if (guard && (!after || leads.includes(held[button]))) return held[button];
  return after ? leads.find(k => has.get(k) === button) ?? null : plain[button];
}
export const long = kind => MOVES[kind].wind + MOVES[kind].live + MOVES[kind].back;
/** Metres a second: towards them, away or sideways, and behind a guard. */
export const PACE = { on: 2.0, off: 1.65, guard: 0.95 }, DODGE = { for: 0.36, safe: [0.03, 0.27], cost: 12 }, APART = 0.62;
/** From landing on their back to standing again, once they start getting up. */
export const GETUP = 1.55, STAY = 0.75;
