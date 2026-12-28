// What's written over a 3D table: names, the score, and what you can do. The flat screens say all of it already, so it's taken from them;
// the felt and the cards themselves are left out, because there they really lie on the table.
import { h, icon } from './dom.js';
import { SEATED } from '../world/tabletop.js';

const QUIET = 'soul quiet tables', chip = n => n.toLocaleString('en-US');
/** Whether this table is one to sit at in 3D just now. */
export const seatedAt = app => { const { ui, state } = app, t = state?.games?.table; return !!(ui.games && t && SEATED.includes(t.game) && ui.view !== 'plan' && !ui.flatTables && app.world && !app.world.flat && app.world.room); };
const inside = (list, test, out = []) => { for (const v of list.flat(Infinity)) if (v?.props) { if (test(v)) out.push(v); else inside(v.kids, test, out); } return out; }, has = name => v => ` ${v.props.class ?? ''} `.includes(` ${name} `);

function sitting(app, table) {
  const { view: v, game } = table, name = s => s.name ?? table.names?.[s.id] ?? 'Somebody', list = v.seats.map(s => s && !s.gone ? { id: s.id, name: name(s), bot: !!s.bot } : null);
  return game === 'blackjack' ? [...list, { id: 'dealer', name: 'Dealer', dealer: true }] : list;
}
/** The dealer of the house has a name too, where the table is one of the casino's. */
function plates(app, table, flat) {
  const name = app.world?.room?.dealers?.find(d => d.game === table.game)?.name, all = names(app, table, flat, name);
  return name && table.game !== 'blackjack' ? [...all, h('div', { class: 'plate', key: 'platehouse', 'data-seat': 'house', style: 'visibility:hidden' }, h('b', null, name), h('small', null, 'Dealer'))] : all;
}
function names(app, table, flat, dealer) {
  const { view: v, game } = table, me = app.state.me.id, plate = (i, on, ...more) => h('div', { class: `plate ${on ? 'turn' : ''}`, key: `plate${i}`, 'data-seat': i, style: 'visibility:hidden' }, more);
  if (game === 'poker') return v.seats.map((s, i) => s && s.id !== me && plate(i, v.turn === i, h('b', { class: 'cut' }, s.name), h('small', null, s.folded ? 'Folded' : s.hand ?? s.last ?? `${chip(s.stack)} chips`)));
  if (game === 'blackjack') return [...v.seats.map((s, i) => s && s.id !== me && plate(i, v.turn?.seat === i, h('b', { class: 'cut' }, s.name ?? table.names[s.id]), h('small', null, s.change !== undefined ? `${s.change > 0 ? '+' : ''}${chip(s.change)}` : s.hands.length ? s.hands.map(x => x.total).join(' and ') : s.bet ? `Bet ${chip(s.bet)}` : 'Betting'))), plate(v.seats.length, v.phase === 'playing' && !v.turn, h('b', null, dealer ?? 'Dealer'), v.dealer.total ? h('small', null, v.dealer.total) : dealer ? h('small', null, 'Dealer') : null)];
  if (v.phase !== 'on') return v.seats.map((s, i) => s && s.id !== me && plate(i, false, h('b', { class: 'cut' }, s.name), !s.bot && h('small', { class: s.ready ? 'good' : '' }, s.ready ? 'Ready' : 'Not ready yet')));
  return inside(flat, x => /^seat\d+$/.test(x.props.key ?? '')).map(x => ({ x, i: Number(x.props.key.slice(4)) })).filter(({ i }) => i !== v.you).map(({ x, i }) => plate(i, v.turn === i, ...x.kids));
}

export function seatedPanel(app, table, flat) {
  const { view: v, game } = table, { ui } = app, list = flat.flat(Infinity).filter(x => x?.props), at = key => list.filter(x => x.props.key === key), company = v.options !== undefined, getting = company && v.phase !== 'on', mine = v.seats.find(s => s?.id === app.state.me.id && !s.gone), keep = list.filter(x => has('runs')(x));
  const own = !mine || getting ? null : game === 'poker' ? [v.pot > 0 && `Pot ${chip(v.pot)}`, `You have ${chip(mine.stack)}`, mine.hand] : game === 'blackjack' ? mine.hands.map(x => `You have ${x.total}`) : [];
  return h('div', { class: 'seatedtable', key: `seated${table.id}` }, h('div', { class: 'plates', key: 'plates' }, plates(app, table, flat)),
    !getting && h('div', { class: 'topline', key: 'top' }, at('score'), own?.some(Boolean) && h('div', { class: 'told', key: 'own' }, own.filter(Boolean).map(t => h('span', { key: t }, t))), inside(flat, x => has('owed')(x) || has('corner')(x) || x.props.key === 'way'), game === 'poker' && inside(flat, x => has('good')(x) && /^r\d/.test(x.props.key ?? ''))),
    !table.seated && h('p', { class: 'told', key: 'look' }, 'You’re watching.', (v.open ?? v.seats.includes(null)) && h('button', { class: 'plainlink', onClick: () => app.play('sit', { game: table.game, table: table.id }) }, 'Take a seat')),
    h('div', { class: 'space', key: 'space' }, getting ? h('div', { class: 'getready', key: 'ready' }, h('div', { class: 'choices', key: 'choices' }, list.filter(x => x.props.key !== 'moves')), at('moves')) : inside(flat, has('summary')).map(x => ({ ...x, props: { ...x.props, class: 'summary board' } }))),
    !getting && h('div', { class: 'bottomline', key: 'bottom' }, keep, h('div', { class: 'unseen', key: 'mine', 'aria-label': 'Your cards' }, at('mine')), at('moves')));
}
/** Game sounds, on or off: one choice for every game. */
export const quietGames = app => !!app.state.record?.on || localStorage.getItem(QUIET) === 'yes';
export function soundButton(app) { const quiet = localStorage.getItem(QUIET) === 'yes'; return h('button', { class: `quiet ${quiet ? '' : 'on'}`, key: 'sound', title: quiet ? 'Table sounds are off' : 'Table sounds are on', 'aria-label': 'Table sounds', 'aria-pressed': !quiet, onClick: () => { localStorage.setItem(QUIET, localStorage.getItem(QUIET) === 'yes' ? 'no' : 'yes'); app.change(); } }, icon(quiet ? 'micoff' : 'sound')); }
seatedPanel.buttons = app => { const top = app.tabletop; return h('span', { class: 'row', key: 'views' }, h('button', { class: 'button small', key: 'over', title: 'C', onClick: () => { top?.key({ code: 'KeyC' }); } }, top?.over ? 'Your own eyes' : 'See the table'), h('button', { class: 'button small', key: 'straight', title: 'Drag to look around, scroll to look closer', onClick: () => top?.straight() }, 'Look ahead'), soundButton(app)); };

/** What the table asks the page. */
export const touchOf = app => { const of = tap => { const [what, ...rest] = (tap ?? '').split(':'); return [app.ui.touch?.[what], rest.join(':')]; };
  return { may(tap) { const [t, x] = of(tap); return !!t?.go && !!t.ok(x); }, tap(tap) { const [t, x] = of(tap); t.go(x); }, voice: id => app.levels?.[id]?.voice ?? 0, covers: () => (app.root.querySelector('.bottomline .moves')?.offsetHeight ?? 0) / (app.world?.canvas.clientHeight || 1), beside: () => { const el = app.root.querySelector('.getready'), { clientWidth: W, clientHeight: H } = app.world?.canvas ?? {}; if (!el || !W) return [0, 0]; const w = el.offsetWidth + 14, tall = el.offsetHeight + 10; return w < W * 0.66 ? [w / 2 / W, 0] : [0, Math.min(0.13, tall / 2 / H)]; }, plates: () => app.root.querySelectorAll('.plates [data-seat]'), changed: () => app.change(),
    // Nothing of the table ends up in a recording.
    quiet: () => quietGames(app) }; };
export function hearTable(app) {
  const top = app.tabletop, table = app.state.games?.table; if (!app.world) return;
  // While music passes through this page, the table is drawn less often, and always at the same size: on a computer without a graphics card, changing the size holds the page up for a third of a second.
  const busy = !!top && !!(app.state.music?.kind || app.state.record?.on); app.world.rate = busy ? 30 : undefined; app.world.adapt = busy ? false : undefined;
  if (!top || !table || top.of !== table.id) return;
  top.hear(table.view, sitting(app, table), app.room?.people ?? [], app.ui.touch?.lifted ?? []);
}
