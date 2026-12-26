// Tournament brackets. A place in a game is undefined while nobody's known, null when it stays empty, or an entrant.
const seeds = size => { let order = [0]; while (order.length < size) order = order.flatMap(s => [s, order.length * 2 - 1 - s]); return order; };

/** entrants: ids, best first. The best ones meet last, and get the empty places when there aren't enough people. */
export function makeBracket(entrants, kind = 'single') {
  if (entrants.length < 2) throw new Error('A bracket needs at least two.');
  if (new Set(entrants).size !== entrants.length) throw new Error('Someone is in it twice.');
  const size = 2 ** Math.ceil(Math.log2(entrants.length)), rounds = Math.log2(size), games = {};
  const add = (id, side, round) => (games[id] = { id, side, round, a: undefined, b: undefined, winner: undefined, loser: undefined, win: null, lose: null });
  for (let r = 1; r <= rounds; ++r) for (let i = 0; i < size / 2 ** r; ++i) add(`W${r}.${i}`, 'winners', r);
  for (let r = 1; r < rounds; ++r) for (let i = 0; i < size / 2 ** r; ++i) games[`W${r}.${i}`].win = [`W${r + 1}.${i >> 1}`, i % 2 ? 'b' : 'a'];
  if (kind === 'double') {
    const last = 2 * (rounds - 1);
    for (let r = 1; r <= last; ++r) for (let i = 0; i < size / 2 ** (Math.ceil(r / 2) + 1); ++i) add(`L${r}.${i}`, 'losers', r);
    add('F1', 'final', 1); add('F2', 'final', 2);
    games[`W${rounds}.0`].win = ['F1', 'a'];
    for (let r = 1; r <= last; ++r) {
      const count = size / 2 ** (Math.ceil(r / 2) + 1);
      for (let i = 0; i < count; ++i) games[`L${r}.${i}`].win = r === last ? ['F1', 'b'] : r % 2 ? [`L${r + 1}.${i}`, 'a'] : [`L${r + 1}.${i >> 1}`, i % 2 ? 'b' : 'a'];
    }
    if (rounds === 1) games['W1.0'].lose = ['F1', 'b'];
    else for (let r = 1; r <= rounds; ++r) {
      const count = size / 2 ** r;
      // Every other round comes in from the far end, so the same two don't meet again at once.
      for (let i = 0; i < count; ++i) games[`W${r}.${i}`].lose = r === 1 ? [`L1.${i >> 1}`, i % 2 ? 'b' : 'a'] : [`L${2 * r - 2}.${r % 2 ? i : count - 1 - i}`, 'b'];
    }
  }
  const bracket = { kind, size, rounds, games, champion: null, second: null };
  seeds(size).forEach((s, i) => { games[`W1.${i >> 1}`][i % 2 ? 'b' : 'a'] = entrants[s] ?? null; });
  settle(bracket);
  return bracket;
}

/** Games that can be played now. */
export const ready = bracket => Object.values(bracket.games).filter(g => g.winner === undefined && g.a && g.b);

/** Says who won a game, and moves both on. */
export function report(bracket, id, winner) {
  const g = Object.hasOwn(bracket.games, id) ? bracket.games[id] : null;
  if (!g || !g.a || !g.b) throw new Error('That game isn’t ready.');
  if (g.winner !== undefined) throw new Error('That game has been played.');
  if (winner !== g.a && winner !== g.b) throw new Error('They weren’t in that game.');
  pass(bracket, g, winner, winner === g.a ? g.b : g.a);
  settle(bracket);
  return bracket;
}

function pass(bracket, g, winner, loser) {
  g.winner = winner; g.loser = loser;
  if (g.win) bracket.games[g.win[0]][g.win[1]] = winner;
  if (g.lose) bracket.games[g.lose[0]][g.lose[1]] = loser;
  if (g.id === 'F1') {
    // Whoever came through the losers' side has to win twice, because the other hasn't lost yet.
    if (winner === g.b && loser) Object.assign(bracket.games.F2, { a: g.a, b: g.b });
    else { delete bracket.games.F2; crown(bracket, winner, loser); }
  } else if (g.id === 'F2' || (bracket.kind === 'single' && !g.win)) crown(bracket, winner, loser);
}
const crown = (bracket, winner, loser) => { bracket.champion = winner; bracket.second = loser; };
/** Plays the games with an empty place in them, until none are left. */
function settle(bracket) {
  for (let again = true; again;) {
    again = false;
    for (const g of Object.values(bracket.games)) if (g.winner === undefined && g.a !== undefined && g.b !== undefined && (g.a === null || g.b === null)) { pass(bracket, g, g.a ?? g.b, null); again = true; }
  }
}
