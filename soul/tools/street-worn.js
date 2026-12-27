// Who wears which chains, how long each is in metres, and whether it goes under the coat (against the shirt and the neck) or over it.
import { TICO } from '../client/street/dealer.js';
import { DAYO } from '../client/street/people.js';
export const WORN = {
  tico: { look: TICO, chains: { ice: { long: 0.56, link: 0.0058, slim: true, under: true }, cuban: { long: 0.68, link: 0.0088, under: true }, medal: { long: 0.84, link: 0.0066, under: true, plate: { w: 0.068, h: 0.075 } }, rope: { long: 1.0, link: 0.0074, snug: 0.17 }, name: { long: 1.3, link: 0.0128, snug: 0.18, plate: { w: 0.15, h: 0.087, deep: 0.009 } } } },
  dayo: { look: DAYO, square: [-0.1, 1.262, 0.08], chains: { cuban: { long: 0.8, link: 0.0084, under: true }, disc: { long: 0.98, link: 0.0066, under: true, plate: { w: 0.08, h: 0.087 } } } },
};
