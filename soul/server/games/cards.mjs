// Cards: shuffling them fairly and saying what a poker hand is worth. A card is two letters, its rank and its suit: 'As', 'Td', '7c'.
import { randomInt } from 'node:crypto';

export const RANKS = '23456789TJQKA', SUITS = 'shdc';
export const HIDDEN = '??';
const NAMES = ['Twos', 'Threes', 'Fours', 'Fives', 'Sixes', 'Sevens', 'Eights', 'Nines', 'Tens', 'Jacks', 'Queens', 'Kings', 'Aces'], ONE = ['Two', 'Three', 'Four', 'Five', 'Six', 'Seven', 'Eight', 'Nine', 'Ten', 'Jack', 'Queen', 'King', 'Ace'];

/** So many packs, and `more` cards such as jokers, in an order nobody can work out beforehand. */
export function shuffled(packs = 1, pick = randomInt, more = []) {
  const cards = [...more];
  for (let p = 0; p < packs; ++p) for (const s of SUITS) for (const r of RANKS) cards.push(r + s);
  return mixed(cards, pick);
}
export function mixed(cards, pick = randomInt) {
  for (let i = cards.length - 1; i > 0; --i) { const k = pick(i + 1); [cards[i], cards[k]] = [cards[k], cards[i]]; }
  return cards;
}

/** The best five of up to seven cards, as one number that's higher for a better hand. */
export function worth(cards) {
  const count = new Array(13).fill(0), suits = { s: 0, h: 0, d: 0, c: 0 };
  let all = 0;
  for (const card of cards) { const r = RANKS.indexOf(card[0]), bit = 1 << r; count[r]++; all |= bit; suits[card[1]] |= bit; }
  const straight = bits => { for (let top = 12; top >= 4; --top) if ((bits >> (top - 4) & 31) === 31) return top; return (bits & 0b1000000001111) === 0b1000000001111 ? 3 : -1; };
  const score = (kind, ...ranks) => { let n = kind; for (let i = 0; i < 5; ++i) n = n * 13 + (ranks[i] ?? 0); return n; };
  const highest = (n, not = []) => { const out = []; for (let r = 12; r >= 0 && out.length < n; --r) if (count[r] && !not.includes(r)) out.push(r); return out; };
  let flush = 0;
  for (const bits of Object.values(suits)) { let n = 0; for (let b = bits; b; b &= b - 1) ++n; if (n >= 5) flush = bits; }
  if (flush) { const top = straight(flush); if (top >= 0) return score(8, top); }
  const of = n => { const out = []; for (let r = 12; r >= 0; --r) if (count[r] === n) out.push(r); return out; };
  const [four] = of(4), threes = of(3), pairs = of(2);
  if (four !== undefined) return score(7, four, ...highest(1, [four]));
  if (threes.length && (threes.length > 1 || pairs.length)) return score(6, threes[0], Math.max(threes[1] ?? -1, pairs[0] ?? -1));
  if (flush) { const top = []; for (let r = 12; r >= 0 && top.length < 5; --r) if (flush >> r & 1) top.push(r); return score(5, ...top); }
  const run = straight(all);
  if (run >= 0) return score(4, run);
  if (threes.length) return score(3, threes[0], ...highest(2, threes));
  if (pairs.length > 1) return score(2, pairs[0], pairs[1], ...highest(1, pairs.slice(0, 2)));
  if (pairs.length) return score(1, pairs[0], ...highest(3, pairs));
  return score(0, ...highest(5));
}

/** What people call it. */
export function called(value) {
  const digits = [];
  for (let i = 0; i < 5; ++i) { digits.unshift(value % 13); value = Math.floor(value / 13); }
  const [a, b] = digits;
  return [`${ONE[a]} high`, `Pair of ${NAMES[a]}`, `Two pair, ${NAMES[a]} and ${NAMES[b]}`, `Three ${NAMES[a]}`, `Straight to the ${ONE[a]}`, `Flush, ${ONE[a]} high`, `Full house, ${NAMES[a]} over ${NAMES[b]}`, `Four ${NAMES[a]}`, a === 12 ? 'Royal flush' : `Straight flush to the ${ONE[a]}`][value];
}
