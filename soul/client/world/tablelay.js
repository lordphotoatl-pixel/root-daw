// Where everything on a 3D table lies: from what the server told this player to a list of pieces. Nothing is drawn here, and nothing is known here
// that the server didn't send, so a card nobody may see has no face to look at.
//   piece: { key, kind, face, p, q, grp, src, by, loud, tap, n }
//   kind   card, strip, bone, stack (a deck of n), chips (worth n), puck (the dealer's), lamp (Mixdown's colour)
//   big    drawn larger than it is, to be read from a chair
//   grp    what it belongs to (hand2, trick, pile …); src: the group or spot it came out of; by: whose hand moved it; loud: 0 to 1
import { Vector3, Quaternion, Matrix4 } from 'three';
import { lay } from './domino.js';

export const TOP = 0.76, STOOL = 0.52, EYE = 1.27, { sin, cos, PI, max, min } = Math, UP = new Vector3(0, 1, 0);
const frame = (x, y, z) => new Quaternion().setFromRotationMatrix(new Matrix4().makeBasis(x, y, z));
/** The same crooked angle for the same thing, on every screen. */
const crooked = key => { let n = 7; for (const c of String(key)) n = (n * 31 + c.charCodeAt(0)) % 997; return (n / 997 - 0.5) * 0.3; };

export class Ring {
  /** n places around the table, seen from place `me`. A dealer who isn't a player sits across, as place n. */
  /** house: the casino's own dealer, who stands there whatever is played. Everyone else sits so that they have room. */
  constructor(n, me, dealer = false, house = false) { this.n = n; this.me = me; this.dealer = dealer; this.house = house; this.turn = house ? PI + 2 * PI * (Math.floor((n - 1) / 2) + 0.5) / n : 0; this.wide = n > 4 ? 0.92 : 0.78; this.out = this.wide + 0.2; }
  angle(i) { return i === 'house' ? PI : this.dealer ? i === this.n ? PI : (i - (this.n - 1) / 2) * 0.62 : this.turn - 2 * PI * i / this.n; }
  /** Ways as whoever sits there has them: out (to their back), on (to the middle), right. */
  ways(i) { const a = this.angle(i), out = new Vector3(sin(a), 0, cos(a)); return { out, on: out.clone().negate(), right: new Vector3(cos(a), 0, -sin(a)) }; }
  at(i, out, side = 0, up = 0.001) { const w = this.ways(i); return new Vector3(0, TOP + up, 0).addScaledVector(w.out, out).addScaledVector(w.right, side); }
  /** Moved a little towards whoever's looking. */
  near(p, far) { return p.addScaledVector(this.ways(this.me).out, far); }
  /** Lying on the table, its top away from place i. */
  flat(i, spin = 0, down = false) { const w = this.ways(i), right = w.right.clone().applyAxisAngle(UP, spin), on = w.on.clone().applyAxisAngle(UP, spin); return down ? frame(right.negate(), on, UP.clone().negate()) : frame(right, on, UP); }
  eye(i) { return this.at(i, this.out, 0, EYE - TOP + 0.02); }
  /** Card j of m, held up in the left hand towards their own eyes. */
  fan(i, j, m, up = 0) {
    const w = this.ways(i), own = i === this.me, low = this.at(i, this.out - (own ? 0.38 : 0.4), own ? -0.02 : -0.03, own ? 0.075 : 0.05), look = this.eye(i).sub(low).normalize(); if (!own) look.setY(look.y * 0.4).normalize(); const top = UP.clone().addScaledVector(look, -UP.dot(look)).normalize(), right = top.clone().cross(look);
    const far = 0.17 + min(17, m) * 0.012, step = min(0.17, 1.12 / m), a = (j - (m - 1) / 2) * step, y = top.clone().multiplyScalar(cos(a)).addScaledVector(right, sin(a)), x = y.clone().cross(look);
    return { p: low.addScaledVector(top, 0.075 - far).addScaledVector(y, far + up).addScaledVector(look, j * 0.0009), q: frame(x, y, look) };
  }
  /** Tile j of m, standing at the edge of the table with its back to the others. */
  rack(i, j, m, up = 0) {
    const w = this.ways(i), inward = i === this.me ? 0.1 : 0, row = m > 10 ? Math.ceil(m / 2) : m, back = j >= row, k = back ? j - row : j, on = back ? m - row : row, lean = 0.62, z = w.out.clone().multiplyScalar(cos(lean)).addScaledVector(UP, sin(lean)), y = UP.clone().multiplyScalar(cos(lean)).addScaledVector(w.out, -sin(lean));
    return { p: this.at(i, this.wide - 0.17 - inward + (back ? 0.075 : 0), (k - (on - 1) / 2) * 0.046, 0.04 + up), q: frame(w.right, y, z) };
  }
}

const hand = (r, kind, i, cards, left, src, lifted = [], held = (j, m, up) => r.fan(i, j, m, up)) => {
  const list = cards ?? Array(left).fill(null), seen = {};
  return list.map((c, j) => { const n = c && (seen[c] = (seen[c] ?? 0) + 1); return { key: `h${i}:${c ? `${c}#${n}` : `?${j}`}`, kind, face: c, ...held(j, list.length, c && lifted.includes(c) ? 0.022 : 0), grp: `hand${i}`, src, by: i, tap: c ? `card:${c}` : null }; });
};
const puck = (r, i) => ({ key: 'puck', kind: 'puck', p: r.at(i, r.wide - 0.12, 0.3), q: r.flat(i), grp: 'puck' });
const pot = (r, v, n) => v.options?.stake ? [{ key: 'pot', kind: 'chips', n: v.options.stake * n, p: r.at(r.me, -0.24, -0.2), grp: 'pot' }] : [];

const GAMES = {
  spades(r, v, m, lifted) {
    if (v.winner !== null) m.won = v.winner; const led = v.trick[0]?.card, high = c => c[0] === 'X' || v.options.rules !== 'standard' && (c === '2s' || c === { hearts: '2h', diamonds: '2d' }[v.options.rules]), trump = c => high(c) || c[1] === 's';
    return { from: { deck: { p: r.at(v.dealer, 0.45, 0, 0.02), q: r.flat(v.dealer, 0, true) } }, dealer: v.dealer, gone: { trick: m.won ?? null }, pieces: [
      ...v.seats.flatMap((s, i) => hand(r, 'card', i, i === v.you ? v.cards : null, s.left, 'deck', lifted)), puck(r, v.dealer), ...pot(r, v, v.seats.length),
      ...v.trick.map((t, j) => ({ key: `k${v.hand}:${t.seat}:${t.card}`, kind: 'card', face: t.card, big: 1.35, p: r.near(r.at(t.seat, 0.13, 0, 0.001 + j * 0.001), 0.08), q: r.flat(r.me, crooked(t.card)), grp: 'trick', src: `hand${t.seat}`, by: t.seat, loud: high(t.card) ? 1 : trump(t.card) && !trump(led) ? 0.85 : 0.45 })),
      ...v.seats.flatMap((s, i) => Array.from({ length: s.tricks }, (_, j) => ({ key: `t${v.hand}:${i}:${j}`, kind: 'card', face: null, p: r.at(i, r.wide - 0.2, -0.27 - j * 0.014, 0.001 + j * 0.0008), q: r.flat(i, j % 2 ? 0.5 : 0, true), grp: `won${i}`, src: 'trick', by: i, loud: 0.1 }))),
      ...(v.seats.length === 2 ? [{ key: 'rest', kind: 'stack', n: 24, p: r.at(r.me, -0.1, -0.32), q: r.flat(r.me, 0.2), grp: 'rest' }] : [])] };
  },
  dominoes(r, v, m, lifted) {
    if (m.hand !== v.hand || m.count > v.line.length) Object.assign(m, { hand: v.hand, count: v.line.length, start: Math.floor(v.line.length / 2) }); else if (v.line.length > m.count) { if (v.line.length - m.count === 1) m.start += v.lately?.end === 'left' && m.count ? 1 : 0; else m.start = Math.floor(v.line.length / 2); m.count = v.line.length; }
    if (m.sized !== v.hand) m.size = 1.6; m.sized = v.hand; const { tiles, box } = lay(v.line, min(m.start, max(0, v.line.length - 1))), wide = (box[2] - box[0]) / 2 * 0.0425, deep = (box[3] - box[1]) / 2 * 0.0425, size = m.size = min(m.size, max(1, min(1.6, 0.42 / (wide || 1), 0.27 / (deep || 1)))), unit = 0.0425 * size, mid = [(box[0] + box[2]) / 2, (box[1] + box[3]) / 2], name = t => `${max(t.a, t.b)}${min(t.a, t.b)}`, w = r.ways(r.me);
    return { from: { deck: { p: r.at(r.me, -0.4, 0.4, 0.02), q: r.flat(r.me, 0, true) } }, dealer: null, gone: {}, pieces: [
      ...v.seats.flatMap((s, i) => hand(r, 'bone', i, i === v.you ? v.tiles : null, s.left, 'yard', lifted, (j, n, up) => r.rack(i, j, n, up))), ...pot(r, v, v.seats.length).map(p => ({ ...p, p: r.at(r.me, -0.5, -0.12) })),
      ...tiles.map(t => ({ key: `l${v.hand}:${name(t)}`, kind: 'bone', face: name(t), big: size, p: r.near(new Vector3(0, TOP + 0.008 * size, 0), 0.03).addScaledVector(w.right, (t.x - mid[0]) * unit).addScaledVector(w.out, (t.y - mid[1]) * unit), q: r.flat(r.me, (t.stands ? 0 : PI / 2) + (t.a < t.b ? PI : 0)), grp: 'line', src: v.lately?.tile === name(t) ? `hand${v.lately.seat}` : 'deck', by: v.lately?.seat, loud: v.lately?.points || v.seats[v.lately?.seat]?.left === 0 ? 1 : 0.7 })),
      ...Array.from({ length: v.pile }, (_, j) => { const a = 0.35 + j * 0.105; return { key: `y${j}`, kind: 'bone', face: null, p: new Vector3(sin(a) * (0.5 + j % 2 * 0.06), TOP + 0.008, cos(a) * (0.5 + j % 2 * 0.06)).applyAxisAngle(UP, r.angle(r.me) + PI / 2 - 0.1), q: r.flat(r.me, a * 5, true), grp: 'yard', tap: 'deck' }; })] };
  },
  mixdown(r, v, m, lifted) {
    const face = v.top[0] === 'w' ? v.top + v.colour : v.top, left = v.seats.map(s => s.left), new_ = m.round !== v.round;
    if (new_) Object.assign(m, { round: v.round, tops: [], serial: 0, left: null });
    if (!m.tops.length || (v.lately?.card && (m.tops.at(-1).face !== face || left[v.lately.seat] < (m.left?.[v.lately.seat] ?? 0)))) { m.tops = [...m.tops.slice(-4), { key: `p${v.round}:${++m.serial}`, face, by: m.tops.length ? v.lately.seat : null }]; } m.left = left;
    return { from: { deck: { p: r.at(r.me, 0, -0.085, 0.03), q: r.flat(r.me, 0, true) } }, dealer: null, gone: {}, pieces: [
      ...v.seats.flatMap((s, i) => hand(r, 'strip', i, i === v.you ? v.cards : null, s.left, 'deck', lifted)), ...pot(r, v, v.seats.length), { key: 'deck', kind: 'stack', of: 'strip', n: v.deck, p: r.at(r.me, 0, -0.085), q: r.flat(r.me), grp: 'deck', tap: 'deck' }, { key: 'lamp', kind: 'lamp', colour: v.colour, p: r.at(r.me, 0, 0.085), q: r.flat(r.me), grp: 'lamp' },
      ...m.tops.map((t, j) => ({ key: t.key, kind: 'strip', face: t.face, big: 1.45, p: r.at(r.me, 0.03, 0.1, 0.002 + j * 0.001), q: r.flat(r.me, crooked(t.key)), grp: 'pile', src: t.by === null ? 'deck' : `hand${t.by}`, by: t.by, loud: 'dlmb'.includes(t.face[1]) || left[t.by] < 2 ? 0.95 : 0.45 }))] };
  },
  tonk(r, v, m, lifted) {
    if (!v.down.length && !v.lately) m.pile = null; m.pile ??= []; const top = m.pile.at(-1);
    if (v.pile !== (top?.card ?? null)) { if (top && (v.pile === null || m.pile.at(-2)?.card === v.pile)) m.pile.pop(); else if (v.pile) { if (v.lately?.drew === 'pile') m.pile.pop(); m.pile.push({ card: v.pile, key: `p${m.serial = (m.serial ?? 0) + 1}`, by: v.lately?.threw === v.pile ? v.lately.seat : null }); } }
    const before = v.down.map((d, i) => v.down.slice(0, i).filter(o => o.by === d.by).length);
    return { from: { deck: { p: r.at(r.me, 0, -0.06, 0.03), q: r.flat(r.me, 0, true) } }, dealer: null, gone: {}, pieces: [
      ...v.seats.flatMap((s, i) => hand(r, 'card', i, i === v.you ? v.cards : null, s.left, v.lately?.seat === i && v.lately.drew === 'pile' ? 'pile' : 'deck', lifted)), ...pot(r, v, v.seats.length), { key: 'deck', kind: 'stack', n: v.deck, p: r.at(r.me, 0, -0.06), q: r.flat(r.me), grp: 'deck', tap: 'deck' },
      ...m.pile.slice(-6).map((c, j, all) => ({ key: c.key, kind: 'card', face: c.card, big: 1.45, p: r.at(r.me, 0.03, 0.09, 0.002 + j * 0.001), q: r.flat(r.me, crooked(c.key)), grp: 'pile', src: c.by === null ? 'deck' : `hand${c.by}`, by: c.by, loud: 0.5, tap: j === all.length - 1 ? 'pile' : null })),
      ...v.down.flatMap((d, i) => { const w = r.ways(r.me), mid = r.at(d.by, d.by === r.me ? 0.24 : 0.36, d.by === r.me ? -0.2 + before[i] * 0.4 : -0.13 + before[i] * 0.27); return d.cards.map((c, j) => ({ key: `d${i}:${c}`, kind: 'card', face: c, p: mid.clone().addScaledVector(w.right, (j - (d.cards.length - 1) / 2) * 0.034).setY(TOP + 0.001 + j * 0.0008), q: r.flat(r.me), grp: `down${i}`, src: `hand${v.lately?.hit === c ? v.lately.seat : d.by}`, by: v.lately?.hit === c ? v.lately.seat : d.by, loud: 0.8, tap: `down:${i}` })); })] };
  },
  poker(r, v) {
    // Hands are turned over at the end, and earlier when nobody can bet any more because somebody is all in. Then more than one person's cards have a face.
    const show = v.phase === 'show', open = show || v.seats.filter(s => s?.cards.length && s.cards[0] !== '??').length > 1, w = r.ways(r.me), dealer = v.button ?? 0;
    return { from: { deck: { p: r.at(r.me, -0.3, -0.3, 0.02), q: r.flat(r.me, 0, true) } }, dealer, gone: { bets: v.results?.[0] ? v.seats.findIndex(s => s?.id === v.results[0].winners[0]) : null }, pieces: [
      ...v.board.map((c, j) => ({ key: `b${j}${c}`, kind: 'card', face: c, big: 1.3, p: r.near(new Vector3(0, TOP + 0.001, 0), 0.04).addScaledVector(w.right, (j - 2) * 0.112), q: r.flat(r.me), grp: 'board', src: 'deck', by: dealer, loud: 0.3 })),
      ...v.seats.flatMap((s, i) => !s ? [] : [
        ...(open && s.cards.length && s.cards[0] !== '??' ? s.cards.map((c, j) => ({ key: `s${i}:${c}`, kind: 'card', face: c, p: r.at(i, i === r.me ? 0.3 : 0.5, (j - 0.5) * 0.1), big: 1.2, q: r.flat(r.me), grp: `show${i}`, src: `hand${i}`, by: i, loud: j ? 0.7 : 0.3 })) : hand(r, 'card', i, s.cards[0] && s.cards[0] !== '??' ? s.cards : null, s.cards.length, 'deck').map(p => ({ ...p, tap: null }))),
        s.stack > 0 && { key: `c${i}`, kind: 'chips', n: s.stack, p: r.at(i, r.wide - (i === r.me ? 0.24 : 0.13), i === r.me ? 0.33 : 0.27), grp: `chips${i}` }, !show && s.bet > 0 && { key: `m${i}`, kind: 'chips', n: s.bet, p: r.at(i, i === r.me ? 0.3 : 0.46, 0.17), grp: 'bets', src: `chips${i}`, by: i, loud: 0.4 }].filter(Boolean)),
      ...(v.pot > 0 && !show ? [{ key: 'pot', kind: 'chips', n: v.pot, p: r.at(r.me, -0.14), grp: 'bets' }] : []), ...(v.button === null || v.button === undefined ? [] : [puck(r, v.button)])] };
  },
  blackjack(r, v) {
    const d = r.n;
    return { from: { deck: { p: r.at(d, r.wide - 0.2, -0.32, 0.06), q: r.flat(d, 0, true) } }, dealer: d, gone: {}, pieces: [
      { key: 'shoe', kind: 'stack', n: 120, p: r.at(d, r.wide - 0.2, -0.32), q: r.flat(d), grp: 'shoe' },
      ...v.dealer.cards.map((c, j) => ({ key: `d${j}`, kind: 'card', face: c === '??' ? null : c, p: r.at(d, 0.33, -(j - (v.dealer.cards.length - 1) / 2) * 0.12), big: 1.35, q: r.flat(r.me, 0), grp: 'dealer', src: 'deck', by: d, loud: 0.3 })),
      ...v.seats.flatMap((s, i) => !s ? [] : s.hands.length ? s.hands.flatMap((h, k) => { const side = (k - (s.hands.length - 1) / 2) * 0.24, out = i === r.me ? 0.36 : 0.44; return [...h.cards.map((c, j) => ({ key: `s${i}:${k}:${j}${c}`, kind: 'card', face: c, big: i === r.me ? 1.4 : 1.2, p: r.at(i, out - j * 0.022, side + (j - (h.cards.length - 1) / 2) * 0.048, 0.001 + j * 0.001), q: r.flat(r.me), grp: `cards${i}`, src: 'deck', by: d, loud: 0.3 })), h.bet > 0 && { key: `m${i}:${k}`, kind: 'chips', n: h.bet, p: r.at(i, out + 0.13, side - 0.02), grp: 'bets', src: `chips${i}`, by: i, loud: 0.4 }].filter(Boolean); })
        : s.bet > 0 ? [{ key: `m${i}:0`, kind: 'chips', n: s.bet, p: r.at(i, (i === r.me ? 0.36 : 0.44) + 0.13, -0.02), grp: 'bets', src: `chips${i}`, by: i, loud: 0.4 }] : [])] };
  },
};
export const SEATED = Object.keys(GAMES);
/** Who sits where. Between games there's nothing on the table. */
export function setting(game, view, id, house = false) {
  const you = view.seats.findIndex(s => s?.id === id && !s.gone), r = new Ring(view.seats.length, max(0, you), game === 'blackjack', house);
  return { ring: r, you };
}
export function pieces(game, view, ring, memory, lifted = []) {
  if (view.phase === 'waiting' && !view.board || view.phase === 'over' || (view.trick === undefined && ['spades'].includes(game)) || (['dominoes', 'mixdown', 'tonk'].includes(game) && view.phase !== 'on')) return { from: {}, dealer: null, gone: {}, pieces: [] };
  const all = GAMES[game](ring, view, memory, lifted); if (!ring.house || ring.dealer) return all;
  // The house deals, from a deck of its own, and turns over what belongs to nobody.
  const deck = { p: ring.at('house', ring.wide - 0.2, 0.24, 0.03), q: ring.flat('house', 0, true) }; all.dealer = 'house'; all.from.deck = deck; for (const p of all.pieces) if (p.grp === 'board') p.by = 'house';
  if (game !== 'dominoes') all.pieces.push({ key: 'house', kind: 'stack', of: game === 'mixdown' ? 'strip' : 'card', n: 30, p: deck.p.clone().setY(TOP + 0.001), q: ring.flat('house', 0.12), grp: 'house' });
  return all;
}
