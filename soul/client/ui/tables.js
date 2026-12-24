// How spades, dominoes, Mixdown and Tonk look. They share one screen for getting ready; the server has the rules, and says here what may be played.
import { h } from './dom.js';
import { card, chips, clock, button, act, count } from './games.js';

export const TABLES = {
  spades: { name: 'Spades', more: 'With bidding, for 2 to 4. Partners when there are four. Joker Joker Deuce Deuce or standard.' }, dominoes: { name: 'Dominoes', more: 'Draw, block or fives, for 2 to 4, or with partners.' },
  mixdown: { name: 'Mixdown', more: 'Match the colour, number or sign and get rid of your cards. For 2 to 6.' }, tonk: { name: 'Tonk', more: 'Knock rummy with five cards, for 2 to 4.' } };
const SETTING = {
  players: { name: 'Seats', say: n => n }, stake: { name: 'Playing for', say: n => n ? `${n} chips` : 'Fun' }, partners: { name: 'Partners', say: on => on ? 'Two against two' : 'Everyone for themselves' }, stack: { name: 'Pass cards on', say: on => on ? 'Yes' : 'No' },
  target: { name: 'Play to', say: (n, game) => n ? `${n}` : game === 'mixdown' ? 'One round' : n } };
const RULE = { spades: { hearts: 'Joker Joker Deuce Deuce, 2♥ high', diamonds: 'Joker Joker Deuce Deuce, 2♦ high', standard: 'Standard' }, dominoes: { draw: 'Draw', block: 'Block', fives: 'Fives' } };
const HOW = {
  spades: (o, n) => `${{ 2: 'Thirteen cards each, and the rest stay face down. ', 3: 'Seventeen cards each, everyone for themselves. ', 4: '' }[n]}${o.rules === 'standard' ? 'The ace of spades is the highest card.' : `Highest first: big joker, little joker, 2 of ${o.rules}, 2 of spades, then the ace of spades down. The other two deuces stay out.`} Making your bid scores 10 a trick, and 1 for each one over. Ten over cost 100. Bidding nothing wins or loses 100.`,
  dominoes: o => ({ draw: 'Can’t play? Take tiles until one fits.', block: 'Can’t play? You pass.', fives: 'Whenever the two ends add up to 5, 10, 15 or 20, you score that. Can’t play? Take tiles until one fits.' })[o.rules] + ' Going out scores what the others still hold.',
  mixdown: () => 'Mute skips somebody, Rewind turns the round about, Layer gives the next person two cards. A Remix picks the colour, and a Drop also gives four. Say “Solo” when you have one card left, or somebody can catch you for two.',
  tonk: () => 'Take a card, put down spreads, add to others’, and throw one. Or knock before taking a card if you think your count is lowest. If you’re wrong you pay double. Going out without throwing a card, or being dealt 49 or 50, wins double.' };
const who = (app, s) => !s ? '' : s.id === app.state.me.id ? 'You' : s.name, plays = (app, s, one, many) => `${who(app, s)} ${s?.id === app.state.me.id ? many : one}`;
const list = names => names.length < 2 ? names.join('') : `${names.slice(0, -1).join(', ')} and ${names.at(-1)}`;
const round = (v, from = v.you) => v.seats.map((_, i) => (Math.max(0, from) + i) % v.seats.length);

/** Before and between games: what happened, who sits where, how it's played, and who's ready. */
function ready(app, table) {
  const { view: v, game } = table, me = v.seats[v.you], { last, options: o } = v, pairs = v.seats.length === 4 && (game === 'spades' || o.partners), set = (name, value) => act(app, 'set', { name, value }), waiting = v.seats.filter(s => s && !s.bot && !s.ready), rules = RULE[game];
  return [last && result(app, table), h('div', { class: 'around', key: 'seats' }, v.seats.map((s, i) => h('div', { class: `place ${s && !s.bot ? '' : 'free'} ${pairs ? i % 2 ? 'twos' : 'ones' : ''}`, key: i }, h('p', { class: 'cut', key: 'n' }, s && !s.bot ? h('b', null, who(app, s)) : 'Computer player'), pairs && h('p', { class: 'faint', key: 't' }, i % 2 ? 'Blue pair' : 'Red pair'), s && !s.bot ? h('p', { class: s.ready ? 'good' : 'soft', key: 'r' }, s.ready ? 'Ready' : 'Not ready yet') : me && pairs && button('Sit here', () => act(app, 'swap', { seat: i }), { key: 'go' })))),
    h('div', { class: 'setup', key: 'setup' }, Object.entries(v.choices).map(([name, all]) => h('div', { class: 'row', key: name }, h('span', { class: 'soft' }, name === 'rules' ? 'Rules' : SETTING[name].name), h('div', { class: 'tabs calm' }, [...all].sort((a, b) => typeof a === 'number' ? a - b : 0).map(value => h('button', { key: String(value), class: o[name] === value ? 'on' : '', 'aria-pressed': o[name] === value, disabled: !me || name === 'partners' && v.seats.length !== 4, onClick: () => o[name] !== value && set(name, value) }, name === 'rules' ? rules[value] : SETTING[name].say(value, game))))))),
    h('p', { class: 'hint', key: 'how' }, HOW[game](o, v.seats.length)),
    h('div', { class: 'moves', key: 'moves', 'aria-live': 'polite' }, me && (me.ready ? h('span', { class: 'soft', key: 'w' }, `Waiting for ${list(waiting.map(s => s.name))}`) : button(`${last ? 'Play again' : 'Deal'}${o.stake ? `, for ${o.stake} chips` : ''}`, () => act(app, 'ready'), { main: true, key: 'ready' })), !me && h('span', { class: 'soft', key: 's' }, 'Waiting for them to start'))];
}
const HANDS = { knock: 'knocked and had the lowest count', caught: 'caught the knock', tonk: 'went out without throwing a card', out: 'went out', dealt: 'got it as it was dealt', empty: 'had the lowest count when the deck ran out' };
function result(app, table) {
  const { view: { last, you }, game } = table, me = app.state.me.id, name = i => last.names[i].id === me ? 'You' : last.names[i].name, won = last.winners.map(name), change = last.change?.[last.names.findIndex(n => n.id === me)];
  return h('div', { class: 'felt result', key: 'result' }, h('h3', null, `${list(won)} won`), last.how && h('p', { class: 'soft', key: 'how' }, last.how === 'caught' ? `${name(last.by)} knocked and got caught` : `${list(won)} ${HANDS[last.how]}`), last.scores && h('p', { key: 'sc' }, last.scores.map((n, i) => `${last.scores.length < last.names.length ? i ? 'Blue pair' : 'Red pair' : name(i)} ${n}`).join('  ·  ')), change !== undefined && h('p', { key: 'ch', class: change > 0 ? 'good' : 'soft' }, `${change > 0 ? '+' : ''}${count(change)} play chips`),
    last.cards && h('div', { class: 'shown', key: 'cards' }, last.cards.map((cards, i) => h('div', { key: i }, h('div', { class: 'hand' }, cards.map((c, n) => card(c, n, true))), h('p', { class: 'cut' }, h('b', null, name(i)), ` ${last.counts[i]}`)))));
}

/** Somebody else at the table: their name, whose turn it is, and what's known about them. */
const seat = (app, v, i, more, extra = '') => { const s = v.seats[i]; return h('div', { class: `place ${v.turn === i ? 'turn' : ''} ${extra}`, key: 'seat' + i }, h('p', { class: 'cut', key: 'n' }, h('b', null, who(app, s))), more); };
const backs = n => h('span', { class: 'backs', key: 'b', 'aria-label': `${n} cards` }, h('i'), n);
const timer = (app, table) => { const { view: v } = table; return v.turn !== null && v.turn === v.you ? clock(app, table, 45000) : null; };
/** Your own cards, to press. What can't be played now is dimmed. */
const own = (app, cards, may, press, picked = [], face = card) => { const seen = {}; return h('div', { class: `hand mine ${cards.length > 9 ? 'many' : ''}`, key: 'mine' }, cards.map(c => { const n = seen[c] = (seen[c] ?? 0) + 1; return h('button', { class: `pick ${may && !may.includes(c) ? 'dim' : ''} ${picked.includes(c) ? 'up' : ''}`, key: `${c}${n}`, 'data-card': c, disabled: !press || may && !may.includes(c), onClick: () => press(c) }, face(c, n)); })); };

function spades(app, table) {
  const { view: v } = table;
  if (v.phase !== 'on') return ready(app, table);
  const seats = round(v), high = { hearts: '2h', diamonds: '2d' }[v.options.rules], face = (c, i, small) => card(c, i, small, c === high || c === '2s' && high ? 'trump' : ''), pair = i => v.teams ? i ? 'Blue pair' : 'Red pair' : who(app, v.seats[i]), turn = v.seats[v.turn], mine = v.turn !== null && v.turn === v.you, partner = v.teams && v.you >= 0 && v.seats[(v.you + 2) % 4];
  const team = i => { const on = v.teams ? [v.seats[i], v.seats[i + 2]] : [v.seats[i]], sum = what => on.reduce((n, s) => n + s[what], 0), bid = on.some(s => s.bid === null) ? null : sum('bid'); return h('div', { class: `side ${v.teams ? i ? 'ice' : 'red' : ''}`, key: i }, h('b', null, `${pair(i)} ${v.scores[i]}`), h('small', { class: 'soft' }, bid === null ? 'Bidding' : `${sum('tricks')} of ${bid} tricks, ${v.bags[i]} over so far`)); };
  const said = s => s.bid === null ? 'No bid yet' : `${s.tricks} of ${s.bid === 0 ? 'nil' : s.bid}`, AT = { 2: ['south', 'north'], 3: ['south', 'west', 'east'], 4: ['south', 'west', 'north', 'east'] }[seats.length];
  return [h('div', { class: 'score', key: 'score' }, v.scores.map((_, i) => team(i)), h('span', { class: 'soft', key: 'to' }, `to ${v.options.target}`)),
    h('div', { class: 'felt cross', key: 'felt' }, seats.map((i, k) => h('div', { key: AT[k], class: `at ${AT[k]}` }, seat(app, v, i, [h('p', { class: 'soft', key: 'b' }, said(v.seats[i]), v.dealer === i && h('span', { class: 'dealerchip', title: 'Dealer' }, 'D'))], v.teams ? i % 2 ? 'twos' : 'ones' : ''))),
      h('div', { class: 'trick', key: 'trick', 'aria-label': 'Cards on the table' }, v.summary ? h('div', { class: 'summary', key: 'sum' }, v.summary.map((s, i) => h('p', { key: i }, h('b', null, pair(i)), ` ${s.got} of ${s.bid}: `, h('span', { class: s.points > 0 ? 'good' : 'bad' }, `${s.points > 0 ? '+' : ''}${s.points}`)))) : v.trick.map(t => h('div', { key: 't' + t.seat, class: `lay ${AT[seats.indexOf(t.seat)]} ${v.winner === t.seat ? 'took' : ''}` }, face(t.card, 0))))),
    timer(app, table), v.cards && own(app, v.cards, mine && v.stage === 'play' ? v.may : null, mine && v.stage === 'play' ? c => act(app, 'card', { card: c }) : null, [], face),
    h('div', { class: 'moves', key: 'moves', 'aria-live': 'polite' }, v.stage === 'bid' ? mine ? [h('span', { class: 'soft', key: 'q' }, !partner || partner.bid === null ? 'How many tricks will you take?' : `${partner.name} bid ${partner.bid || 'nil'}. How many will you take?`), h('div', { class: 'bids', key: 'bids' }, Array.from({ length: v.cards.length + 1 }, (_, n) => h('button', { class: 'button', key: n, 'aria-label': n ? `Bid ${n}` : 'Bid nil', onClick: () => act(app, 'bid', { bid: n }) }, n || 'Nil')))] : h('span', { class: 'soft' }, `${turn?.name ?? ''} is bidding`)
      : h('span', { class: 'soft' }, v.summary ? 'Next hand in a moment' : v.winner !== null ? plays(app, v.seats[v.winner], 'takes it', 'take it') : mine ? v.trick.length ? 'Your turn' : v.broken ? 'You lead' : 'You lead. Spades haven’t been played yet.' : `${turn?.name ?? ''} is playing`))];
}

const PIPS = { 0: [], 1: [[0, 0]], 2: [[-1, -1], [1, 1]], 3: [[-1, -1], [0, 0], [1, 1]], 4: [[-1, -1], [1, -1], [-1, 1], [1, 1]], 5: [[-1, -1], [1, -1], [0, 0], [-1, 1], [1, 1]], 6: [[-1, -1], [1, -1], [-1, 0], [1, 0], [-1, 1], [1, 1]] };
/** One tile around its middle, `a` on the left (or on top when it stands). Pips lie along the tile, as on a real one. */
const bone = (a, b, x, y, stands, key, cls = '') => { const dot = (n, cx, cy) => PIPS[n].map(([px, py], i) => h('circle', { key: `${cx}${cy}${i}`, cx: cx + (stands ? px : py) * 0.25, cy: cy + (stands ? py : px) * 0.25, r: 0.095 })); return h('g', { key, class: `bone ${cls}`, transform: `translate(${x} ${y})` }, h('rect', { x: stands ? -0.48 : -0.98, y: stands ? -0.98 : -0.48, width: stands ? 0.96 : 1.96, height: stands ? 1.96 : 0.96, rx: 0.14 }), h('path', { d: stands ? 'M-.34 0H.34' : 'M0 -.34V.34' }), dot(a, stands ? 0 : -0.5, stands ? -0.5 : 0), dot(b, stands ? 0 : 0.5, stands ? 0.5 : 0)); };
/** Where every tile of the line goes. It starts in the middle and turns back on itself at the sides, one arm downwards and the other upwards. */
export function lay(line, start, wide = 8) {
  const out = [], box = [0, 0, 0, 0], put = (t, x, y, stands, flip) => { const w = stands ? 0.5 : 1, hh = stands ? 1 : 0.5; out.push({ a: flip ? t.b : t.a, b: flip ? t.a : t.b, x, y, stands }); box[0] = Math.min(box[0], x - w); box[1] = Math.min(box[1], y - hh); box[2] = Math.max(box[2], x + w); box[3] = Math.max(box[3], y + hh); };
  if (!line.length) return { tiles: out, box };
  const s = line[start], double = t => t.a === t.b, half = double(s) ? 0.5 : 1;
  put(s, 0, 0, double(s), false);
  for (const way of [1, -1]) {
    let x = half * way, y = 0, dir = way, down = 0;      // the middle of the edge the next tile touches
    for (let i = start + way; i >= 0 && i < line.length; i += way) {
      const t = line[i], near = way > 0 ? t.a : t.b, far = way > 0 ? t.b : t.a, len = double(t) ? 1 : 2;
      if (!down && Math.abs(x + dir * len) > wide && x * dir > 0) { down = 2; x += dir * 0.5; y -= way * 0.5; }
      if (down) { y += way; out.push({ a: way > 0 ? near : far, b: way > 0 ? far : near, x, y, stands: true }); box[0] = Math.min(box[0], x - 0.5); box[2] = Math.max(box[2], x + 0.5); box[1] = Math.min(box[1], y - 1); box[3] = Math.max(box[3], y + 1); y += way; if (!--down) { dir = -dir; x += dir * 0.5; y -= way * 0.5; } continue; }
      put({ a: dir > 0 ? near : far, b: dir > 0 ? far : near }, x + dir * len / 2, y, double(t), false); x += dir * len;
    }
  }
  return { tiles: out, box };
}
function dominoes(app, table) {
  const { view: v } = table, { ui } = app;
  if (v.phase !== 'on') return ready(app, table);
  // The tile the line began with stays where it is, so the line only ever grows.
  const start = `${table.id} ${v.hand}`; if (ui.line?.of !== start || ui.line.last > v.line.length) ui.line = { of: start, last: v.line.length, at: Math.floor(v.line.length / 2), left: v.line[0]?.a }; else if (v.line.length > ui.line.last) { if (v.line.length - ui.line.last === 1 && v.lately?.end === 'left' && ui.line.last) ++ui.line.at; else if (v.line.length - ui.line.last > 1) ui.line.at = Math.floor(v.line.length / 2); ui.line.last = v.line.length; }
  const { tiles, box } = lay(v.line, Math.min(ui.line.at, Math.max(0, v.line.length - 1))), [x0, y0, x1, y1] = [Math.min(-6, box[0]) - 0.6, Math.min(-2.5, box[1]) - 0.6, Math.max(6, box[2]) + 0.6, Math.max(2.5, box[3]) + 0.6], mine = v.turn !== null && v.turn === v.you, turn = v.seats[v.turn], picked = mine && ui.tile && v.may[ui.tile] ? ui.tile : null;
  const press = t => { const ends = v.may[t]; if (!ends) return; if (ends.length > 1) { ui.tile = picked === t ? null : t; app.change(); } else { ui.tile = null; act(app, 'tile', { tile: t, end: ends[0] }); } }, side = i => v.teams ? i % 2 ? 'Blue pair' : 'Red pair' : who(app, v.seats[i]);
  const l = v.lately, note = l && v.seats[l.seat] && (l.points ? `${plays(app, v.seats[l.seat], 'scores', 'score')} ${l.points}` : l.drew ? `${plays(app, v.seats[l.seat], 'takes a tile', 'take a tile')}` : ''), passed = v.seats.find(s => s.passed), sum = v.summary;
  return [h('div', { class: 'around', key: 'seats' }, round(v).map(i => seat(app, v, i, [h('p', { key: 's' }, h('b', { class: 'points' }, v.scores[v.teams ? i % 2 : i]), h('span', { class: 'faint' }, ` of ${v.options.target}`)), h('p', { class: 'soft', key: 'l' }, v.seats[i].passed ? 'Passed' : `${v.seats[i].left} ${v.seats[i].left === 1 ? 'tile' : 'tiles'}`)], v.teams ? i % 2 ? 'twos' : 'ones' : ''))),
    h('div', { class: 'felt bones', key: 'felt' }, h('svg', { key: 'line', viewBox: `${x0} ${y0} ${x1 - x0} ${y1 - y0}`, role: 'img', 'aria-label': v.line.length ? `The line, from ${v.line[0].a} to ${v.line.at(-1).b}` : 'No tiles yet' }, tiles.map((t, i) => bone(t.a, t.b, t.x, t.y, t.stands, `${Math.max(t.a, t.b)}${Math.min(t.a, t.b)}`, v.lately?.tile === `${Math.max(t.a, t.b)}${Math.min(t.a, t.b)}` ? 'new' : ''))),
      h('div', { class: 'corner', key: 'pile' }, v.options.rules !== 'block' && h('span', { class: 'soft', key: 'p' }, `${v.pile} to take`), v.sum !== null && h('span', { class: 'soft', key: 'e' }, `Ends add up to ${v.sum}`)),
      sum && h('div', { class: 'summary over', key: 'sum' }, h('p', null, h('b', null, sum.blocked ? 'Nobody can play' : `${plays(app, v.seats[sum.out], 'is out', 'are out')}`)), h('p', { key: 'p' }, sum.side === null ? 'A tie, so nobody scores' : `${side(sum.side)} ${side(sum.side) === 'You' ? 'score' : 'scores'} ${sum.points}`), h('div', { class: 'leftover', key: 'l' }, sum.tiles.map((all, i) => all.length > 0 && h('div', { key: i }, h('span', { class: 'soft cut' }, who(app, v.seats[i])), all.map(t => h('svg', { class: 'tile tiny', key: t, viewBox: '-.55 -1.05 1.1 2.1' }, bone(+t[0], +t[1], 0, 0, true, 't')))))))),
    timer(app, table), v.tiles && h('div', { class: 'hand mine', key: 'mine' }, v.tiles.map(t => h('button', { class: `pick ${mine && !v.may[t] ? 'dim' : ''} ${picked === t ? 'up' : ''}`, key: t, 'data-card': t, 'aria-label': `${t[0]} and ${t[1]}`, disabled: !mine || !v.may[t], onClick: () => press(t) }, h('svg', { class: 'tile', viewBox: '-.55 -1.05 1.1 2.1' }, bone(+t[0], +t[1], 0, 0, true, 't'))))),
    h('div', { class: 'moves', key: 'moves', 'aria-live': 'polite' }, sum ? h('span', { class: 'soft' }, 'Next hand in a moment') : picked ? [h('span', { class: 'soft', key: 'q' }, 'Which end?'), ['left', 'right'].map(end => button(`${end === 'left' ? 'Left' : 'Right'}, on the ${end === 'left' ? v.line[0].a : v.line.at(-1).b}`, () => { ui.tile = null; act(app, 'tile', { tile: picked, end }); }, { main: true, key: end }))]
      : v.draw ? button('Take a tile', () => act(app, 'draw'), { main: true, key: 'draw' }) : h('span', { class: 'soft' }, note && `${note}. `, passed ? `${plays(app, passed, 'passes', 'pass')}.` : mine ? v.must ? 'The highest double starts, and you have it.' : 'Your turn' : turn ? `${turn.name} is playing` : ''))];
}

const INK = { r: ['#e5485a', 'Red'], a: ['#f0b34a', 'Amber'], g: ['#58d39a', 'Green'], b: ['#5fb0ee', 'Blue'] }, SIGN = { m: 'Mute', b: 'Rewind', l: 'Layer', x: 'Remix', d: 'Drop' };
const MARK = { m: 'M4 8h3l4-3.500v11L7 12H4zM13.500 8l3.500 4M17 8l-3.500 4', b: 'M10 5v10l-7-5zM17 5v10l-7-5z', l: 'M10 3l7 3.500-7 3.500-7-3.500zM3 10l7 3.500 7-3.500M3 13.500L10 17l7-3.500', d: 'M3 10h1.500M6 6v8M8.500 3v14M11 6.500v7M13.500 4.500v11M16 8v4' };
/** A Mixdown card: a dark strip off a mixing desk, with its colour as the light on it. */
const strip = (c, i, small, colour) => {
  const wild = c[0] === 'w', what = c[1], [ink, name] = INK[wild ? colour : c[0]] ?? ['#f2f5f7', ''], number = /\d/.test(what), level = number ? Number(what) : 9;
  return h('span', { class: `strip ${wild && !colour ? 'wild' : ''} ${small ? 'little' : ''}`, key: `s${i}`, style: `--ink:${ink}`, role: 'img', 'aria-label': `${wild ? '' : `${name} `}${number ? what : SIGN[what]}` },
    h('span', { class: 'lights', key: 'l' }, Array.from({ length: 9 }, (_, k) => h('i', { key: k, class: k < level ? 'on' : '' }))), number ? h('b', { key: 'n' }, what) : what === 'x' ? h('svg', { key: 'x', viewBox: '0 0 20 20' }, Object.values(INK).map(([c2], k) => h('path', { key: k, d: ['M10 10V2a8 8 0 018 8z', 'M10 10h8a8 8 0 01-8 8z', 'M10 10v8a8 8 0 01-8-8z', 'M10 10H2a8 8 0 018-8z'][k], style: `fill:${c2};stroke:none` }))) : h('svg', { key: 'g', viewBox: '0 0 20 20' }, h('path', { d: MARK[what] })), h('small', { key: 'w' }, number ? name : what === 'l' ? 'Layer +2' : what === 'd' ? 'Drop +4' : SIGN[what]));
};
function mixdown(app, table) {
  const { view: v } = table, { ui } = app;
  if (v.phase !== 'on') return ready(app, table);
  const mine = v.turn !== null && v.turn === v.you, turn = v.seats[v.turn], sum = v.summary, l = v.lately, wild = mine && ui.wild && v.may.includes(ui.wild) ? ui.wild : null, name = i => plays(app, v.seats[i], 'has to', 'have to');
  const press = c => { if (c[0] === 'w') { ui.wild = wild === c ? null : c; app.change(); } else { ui.wild = null; act(app, 'card', { card: c }); } };
  const note = !l || !v.seats[l.seat] ? '' : l.caught !== undefined ? `${plays(app, v.seats[l.seat], 'caught', 'caught')} ${who(app, v.seats[l.caught]).replace('You', 'you')}, who ${v.seats[l.caught]?.id === app.state.me.id ? 'take' : 'takes'} two` : l.took ? plays(app, v.seats[l.seat], `took ${l.took === 1 ? 'a card' : `${l.took} cards`}`, `took ${l.took === 1 ? 'a card' : `${l.took} cards`}`) : l.muted !== undefined ? `${plays(app, v.seats[l.muted], 'is muted', 'are muted')}` : '';
  return [h('div', { class: 'around', key: 'seats' }, round(v).map(i => seat(app, v, i, [h('p', { key: 'c' }, backs(v.seats[i].left), v.seats[i].solo && h('b', { class: 'solo', key: 's' }, 'Solo!')), v.options.target > 0 && h('p', { class: 'soft', key: 'p' }, `${v.scores[i]} of ${v.options.target}`)]))),
    h('div', { class: 'felt desk', key: 'felt', style: `--ink:${INK[v.colour][0]}` }, h('div', { class: 'decks', key: 'm' }, h('button', { class: 'stack', key: 'deck', disabled: !mine || !!v.drawn, 'aria-label': v.owed ? `Take ${v.owed} cards` : 'Take a card', onClick: () => act(app, 'draw') }, h('span', { class: 'strip shut' }, h('b', null, 'S')), h('small', { class: 'soft' }, `${v.deck} left`)), h('div', { class: 'stack', key: 'top' }, strip(v.top, v.top + v.deck, false, v.colour), h('small', { class: 'soft' }, h('i', { class: 'lamp' }), INK[v.colour][1]))),
      h('p', { class: 'soft', key: 'way' }, v.way > 0 ? 'Playing left to right' : 'Playing right to left'), v.owed > 0 && h('p', { class: 'owed', key: 'owed' }, `${v.turn === null ? '' : name(v.turn)} take ${v.owed}${v.options.stack ? ', or pass it on' : ''}`),
      sum && h('div', { class: 'summary over', key: 'sum' }, h('p', null, h('b', null, plays(app, v.seats[sum.out], 'is out', 'are out'))), v.options.target > 0 && h('p', { key: 'p' }, `+${sum.points}`))),
    timer(app, table), v.cards && own(app, v.cards, mine ? v.may : null, mine ? press : null, wild ? [wild] : [], strip),
    h('div', { class: 'moves', key: 'moves', 'aria-live': 'polite' }, v.quiet !== null && v.quiet !== v.you && table.seated && button(`Catch ${v.seats[v.quiet].name}`, () => act(app, 'catch'), { main: true, key: 'catch' }), v.solo && button('Solo!', () => act(app, 'solo'), { main: true, key: 'solo' }),
      wild ? [h('span', { class: 'soft', key: 'q' }, 'Which colour?'), Object.entries(INK).map(([c, [ink, words]]) => h('button', { class: 'button ink', key: 'ink' + c, onClick: () => { ui.wild = null; act(app, 'card', { card: wild, colour: c }); } }, h('i', { class: 'lamp', style: `background:${ink}` }), words))]
        : mine ? [h('span', { class: 'soft', key: 't' }, note && `${note}. `, v.drawn ? 'You can play the card you took.' : v.may.length ? 'Your turn' : v.owed ? '' : 'Nothing matches.'), v.drawn ? button('Keep it', () => act(app, 'keep'), { key: 'keep' }) : button(v.owed ? `Take ${v.owed} cards` : 'Take a card', () => act(app, 'draw'), { key: 'draw', main: !v.may.length })] : h('span', { class: 'soft', key: 't' }, sum ? v.options.target ? 'Next round in a moment' : '' : `${note ? `${note}. ` : ''}${turn ? `${turn.name} is playing` : ''}`))];
}

const isSpread = cards => { if (cards.length < 3) return false; if (cards.every(c => c[0] === cards[0][0])) return true; const at = cards.map(c => 'A23456789TJQK'.indexOf(c[0])).sort((a, b) => a - b); return cards.every(c => c[1] === cards[0][1]) && at.every((n, i) => !i || n === at[i - 1] + 1); };
function tonk(app, table) {
  const { view: v } = table, { ui } = app;
  if (v.phase !== 'on') return ready(app, table);
  const mine = v.turn !== null && v.turn === v.you, turn = v.seats[v.turn], picked = mine && v.drew ? (ui.picked ?? []).filter(c => v.cards.includes(c)) : [], one = picked.length === 1 ? picked[0] : null, places = one ? v.hits[one] ?? [] : [], l = v.lately, done = () => { ui.picked = []; };
  const press = c => { ui.picked = picked.includes(c) ? picked.filter(o => o !== c) : [...picked, c]; app.change(); }, take = from => { done(); act(app, 'draw', { from }); };
  const note = !l || !v.seats[l.seat] || l.seat === v.you ? '' : l.threw ? `${v.seats[l.seat].name} threw a card. ` : l.drew ? `${v.seats[l.seat].name} took a card from the ${l.drew}. ` : l.spread ? `${v.seats[l.seat].name} put down a spread. ` : `${v.seats[l.seat].name} added a card. `;
  return [h('div', { class: 'around', key: 'seats' }, round(v).map(i => seat(app, v, i, h('p', { key: 'c' }, backs(v.seats[i].left))))),
    h('div', { class: 'felt desk', key: 'felt' }, h('div', { class: 'decks', key: 'm' }, h('button', { class: 'stack', key: 'deck', disabled: !mine || v.drew, 'aria-label': 'Take from the deck', onClick: () => take('deck') }, card('??', 0), h('small', { class: 'soft' }, `Deck, ${v.deck}`)), h('button', { class: 'stack', key: 'pile', disabled: !mine || v.drew || !v.pile, 'aria-label': 'Take from the pile', onClick: () => take('pile') }, v.pile ? card(v.pile, 'p') : h('span', { class: 'playing gap', key: 'none' }), h('small', { class: 'soft' }, 'Pile'))),
      h('div', { class: 'downs', key: 'downs' }, v.down.map((d, i) => h('button', { class: `down ${places.includes(i) ? 'fits' : ''}`, key: i, disabled: !places.includes(i), 'aria-label': places.includes(i) ? 'Add your card here' : 'A spread', onClick: () => { done(); act(app, 'hit', { card: one, on: i }); } }, h('span', { class: 'hand' }, d.cards.map((c, n) => card(c, n, true))), h('small', { class: 'soft cut' }, who(app, v.seats[d.by])))))),
    timer(app, table), v.cards && own(app, v.cards, null, mine && v.drew ? press : null, picked),
    h('div', { class: 'moves', key: 'moves', 'aria-live': 'polite' }, v.cards && h('span', { class: 'soft', key: 'n' }, `Your count is ${v.count}.`), !mine ? h('span', { class: 'soft', key: 't' }, note, turn ? `${turn.name} is playing` : '') : !v.drew ? [h('span', { class: 'soft', key: 't' }, note), button('Take from the deck', () => take('deck'), { main: true, key: 'deck' }), v.pile && button('Take from the pile', () => take('pile'), { key: 'pile' }), button('Knock', () => { done(); act(app, 'knock'); }, { key: 'knock' })]
      : [!picked.length && h('span', { class: 'soft', key: 't' }, 'Pick a card to throw, or cards for a spread.'), isSpread(picked) && button('Put down the spread', () => { act(app, 'spread', { cards: picked }); done(); }, { main: true, key: 'spread' }), places.length > 0 && h('span', { class: 'soft', key: 'f' }, 'It fits a spread on the table. Press that spread to add it.'), one && button('Throw it', () => { act(app, 'discard', { card: one }); done(); }, { main: !places.length, key: 'throw' })])];
}
export const tableShows = { spades, dominoes, mixdown, tonk };
