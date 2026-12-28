// Joins the back alley to Soul's window: what's pressed, what the server says, and what's shown over the ring.
import { h, draw, icon } from '../ui/dom.js';
import { keyName, padName } from '../sports/input.js';
import { MOVES, RING, STYLES, styleOf } from '../../server/fights/rules.mjs';
import { GRADES, gradeOf, opened, SLOTS, BASICS } from '../../server/fights/learning.mjs';
import { Bout } from './view.js';

const LEVELS = [['easy', 'Easy'], ['normal', 'Normal'], ['hard', 'Hard']], BUTTONS = ['punch', 'kick', 'heavy', 'dodge', 'switch'], rings = kind => kind === 'alley' || kind === 'dojo';

/** Whether cuts with stuffing in them and bruises are shown on this computer. It's still kept as 'soul blood', so nobody is asked twice: null until somebody says how old they are, then 'yes', 'off' (old enough, but not wanted) or 'no'. */
const KEPT = 'soul blood', bloody = () => { try { return localStorage.getItem(KEPT); } catch { return null; } };

export class Fights {
  constructor(sport) { this.sport = sport; this.app = sport.app; this.bout = this.over = this.waiting = this.big = null; this.news = { ring: null, line: [], calls: [], called: null }; this.known = { picked: ['street'], points: {} }; this.sent = { at: 0 }; }
  /** Adds a style to the ones they train, or puts it away. The server has the last word on both. */
  toggle(id) { const { picked } = this.known, had = picked.includes(id); if (had ? picked.length < 2 : picked.length >= SLOTS) { this.app.toast(had ? 'Keep at least one style' : `That’s ${SLOTS}. Put one away first; what you learned stays.`); return; } this.bring(had ? picked.filter(s => s !== id) : [...picked, id]); }
  bring(picked) { this.known = { ...this.known, picked }; this.say('pick', { styles: picked }); this.app.change(); }
  get blood() { return this.age === undefined ? this.age = bloody() : this.age; }
  set blood(v) { this.age = v; try { localStorage.setItem(KEPT, v); } catch { /* it's asked again next time */ } this.bout?.stuff(v === 'yes'); this.app.change(); }
  get here() { return rings(this.app.room?.studio.kind); }
  get training() { return this.app.room?.studio.kind === 'dojo'; }
  /** Whether you're in it, and don't just stand beside it. */
  get mine() { return !!this.bout && !this.bout.watching; }
  get input() { return this.sport.input; }
  say(what, more = {}) { return this.app.core.do('game', { do: 'fight', what, ...more }).catch(() => {}); }
  hello() { this.end(); this.over = null; this.news = { ring: null, line: [], calls: [], called: null }; if (this.here) this.say('hello'); }

  heard(m) {
    const { app } = this;
    if (m.f === 'tick') { if (this.bout?.id === m.id) { this.bout.hear(m); for (const e of m.e ?? []) this.happened(e); } return; }
    if (m.f === 'news') { const known = this.news.calls.map(c => c.id); this.news = m; for (const c of m.calls) if (!known.includes(c.id) && !this.sport.remote) app.toast(`${c.name} wants to fight you`, 'note', [['Fight', () => this.say('answer', { from: c.id, yes: true })], ['Not now', () => this.say('answer', { from: c.id, yes: false })]]); }
    if (m.f === 'no') app.toast(`${m.name} doesn’t want to fight just now`);
    if (m.f === 'known') this.known = { picked: m.picked, points: m.points };
    if (m.f === 'won') { for (const w of this.lessons(m.learned)) app.toast(w, 'note'); app.toast(`${m.beaten} beaten. Here comes the next one.`); }
    if (m.f === 'start') this.begin(m.fight);
    if (m.f === 'over') { const mine = this.mine; if (this.bout?.id === m.id) this.end(); if (mine) this.over = m; else if (m.winner && m.lines[m.winner]) app.toast(`${m.lines[m.winner].name} won the fight`); }
    app.change();
  }
  begin(f) {
    const { app } = this, { world } = app; if (this.bout?.id === f.id && this.bout.watching === f.watching) return; if (this.mine && f.watching) return; this.end();
    if (!world || !rings(world.room?.kind)) { this.waiting = f; return; }
    this.waiting = null; this.bout = new Bout({ id: f.id, me: app.state.me.id, players: f.players, people: app.room.people, world, watching: f.watching, torn: this.blood === 'yes' }); this.spar = f.spar; this.practice = f.practice; this.running = f.run; this.shown = null; app.street?.fighting(f);
    if (!f.watching) { this.over = null; if (app.ui.page !== 'world') app.go('world'); app.ui.games = false; app.ui.emoting = false; world.stand(); world.keys.clear(); world.path = null; world.canvas.focus({ preventScroll: true }); } app.change();
  }
  attach(world) { if (this.bout) { this.bout.clear(); this.bout.stage(world); } }
  end() {
    const b = this.bout, { world } = this.app; this.waiting = null; if (!b) return; const own = !b.watching && b.of(b.me); b.dispose(); this.bout = null; this.big = null; this.input.letGo(); draw(this.sport.top); this.shown = null;
    if (own && rings(world?.room?.kind)) { Object.assign(world.at, { x: own.x, z: own.z, a: own.a, y: 0 }); world.free(world.at); world.report(true); }
  }
  quit() { this.say('quit'); }

  happened(e) {
    this.app.street?.saw(e);
    const b = this.bout, me = b.watching ? null : b.me, name = id => b.of(id)?.name ?? '', big = (text, kind = '', more = '', ms = 1000) => { this.big = { text, kind, more, until: performance.now() + ms }; }, shake = (...a) => this.input.shake(...a);
    if (e.what === 'go') big(this.practice ? 'Practice' : 'Fight', '', this.practice ? 'Try every move. Leave when you’ve had enough.' : '', this.practice ? 2200 : 800); if (e.what === 'style' && e.id === me) big(STYLES[styleOf(e.style)].name, '', '', 700);
    if (e.what === 'hit') { if (e.id === me) shake(e.down ? 1 : 0.6, 0.4, e.down ? 300 : 110); if (e.by === me) { shake(0.2, 0.5, 60); if (e.chain > 1) big(`${e.chain} in a row`, 'good', MOVES[e.move].name); else if (e.early) big('Beat them to it', 'good'); if (e.down) big(e.chain > 1 ? `${e.chain} in a row` : MOVES[e.move].name, 'good', 'Knocked down'); } if (e.id === me && e.down) big('Knocked down', 'bad', 'Press anything to get up sooner'); }
    if (e.what === 'block' && e.id === me) shake(0.15, 0.4, 60); if (e.what === 'broken') { if (e.id === me) { big('Guard broken', 'bad'); shake(0.9, 0.5, 260); } else if (e.by === me) big('Guard broken', 'good'); }
    if (e.what === 'slip' && e.id === me) big('Slipped it', 'good'); if (e.what === 'tired' && e.id === me) big('Out of breath', 'bad', 'Ease off for a second');
    if (e.what === 'grab' && e.id === me) { shake(0.5, 0.3, 160); big('Grabbed', 'bad', MOVES[e.move].grab.hold ? 'Keep pressing to get out' : 'Press now to break it', MOVES[e.move].grab.hold ? 2600 : 500); }
    if (e.what === 'break') { if (e.id === me) big('Broke it', 'good'); else if (e.by === me) big('They broke it', 'bad'); } if (e.what === 'free') { if (e.id === me) big('You got out', 'good'); else if (e.by === me) big('They got out', 'bad'); }
    if (e.what === 'round') { const won = e.id === me && me; big(!e.id ? 'Even' : e.how === 'time' ? 'Time' : e.how === 'tap' ? 'Tapped out' : 'Knockout', !e.id || !me ? '' : won ? 'good' : 'bad', e.id ? `${won ? 'You take' : `${name(e.id)} takes`} round ${e.round}` : 'Nobody takes the round', 3000); }
  }

  // What's pressed -----------------------------------------------------------------------------------------------
  press(actions, down) { if (!down || !this.mine) return; const what = BUTTONS.find(a => actions.includes(a)); if (!what) return; const want = this.want(); this.tell(want, true); this.say('act', { act: what }); this.bout.press(what, want); }
  want() { const { x, y } = this.input.way(), { up, right } = this.bout.ways(); return { x: up.x * y + right.x * x, z: up.z * y + right.z * x, guard: this.input.on('block') }; }
  /** Where they push goes out when it changes, and before every button, so the server knows what was held. */
  tell(want, now = false) { const s = this.sent, t = performance.now(), changed = s.guard !== want.guard || Math.abs((s.x ?? 9) - want.x) + Math.abs((s.z ?? 9) - want.z) > (now ? 0.01 : 0.05); if ((changed && (now || s.guard !== want.guard || t - s.at > 33)) || t - s.at > 1000) { this.sent = { ...want, at: t }; this.say('input', want); } }

  // The room's own frame -----------------------------------------------------------------------------------------
  step(dt) { const b = this.bout, want = this.want(); this.tell(want); b.quiet = !this.input.map.sounds; b.step(dt, want); this.show(performance.now()); }
  look(camera, dt) { this.bout.camera(camera, dt); }
  /** Everybody else walks about, sees the fight, and stays off the ring while it's on. */
  beside(dt) {
    const { world } = this.app; if (this.waiting && rings(world.room?.kind)) this.begin(this.waiting); const b = this.bout; if (!b?.watching) return; b.quiet = !this.input.map.sounds; b.step(dt); this.show(performance.now());
    const { at } = world, x = RING.x + 0.35, z = RING.z + 0.35, dz = at.z - RING.at; if (!world.seat && Math.abs(at.x) < x && Math.abs(dz) < z) { if (x - Math.abs(at.x) < z - Math.abs(dz)) at.x = x * (Math.sign(at.x) || 1); else at.z = RING.at + z * (Math.sign(dz) || 1); world.path = null; }
  }
  hides(id, p) { const b = this.bout; return !!b && (b.has(id) || (Math.abs(p.x) < RING.x + 0.2 && Math.abs(p.z - RING.at) < RING.z + 0.2)); }
  get part() { return this.mine && this.app.world?.flat ? [-RING.x - 0.6, RING.at - RING.z - 0.6, RING.x + 0.6, RING.at + RING.z + 0.6] : null; }

  // Over the ring ------------------------------------------------------------------------------------------------
  show(now) {
    const b = this.bout, s = b?.last; if (!s) return; if (this.big?.until < now) this.big = null;
    const f = b.fighters, key = [s.phase, Math.ceil(s.wait), Math.ceil(s.clock), s.round, s.wins, f.map(p => [Math.ceil(p.health), Math.round(p.wind / 2), p.doing === 'dazed', p.style]), this.big?.text, this.big?.more, this.input.with, this.input.padId].flat(3).join('|'); if (key === this.shown) return; this.shown = key;
    const side = (p, i) => h('div', { key: `s${i}`, class: `side ${i ? 'far' : ''}` }, h('div', { class: 'row' }, h('b', { class: 'cut grow' }, p.id === b.me && !b.watching ? 'You' : p.name, h('small', null, ` ${STYLES[styleOf(p.style)].name}`)), h('span', { class: 'pips' }, [0, 1].map(n => h('i', { key: n, class: s.wins[i] > n ? 'on' : '' })))), h('div', { class: 'health', role: 'img', 'aria-label': `Health ${Math.ceil(p.health)}` }, h('u', { style: `width:${p.health}%` }), h('i', { class: p.health <= 25 ? 'low' : '', style: `width:${p.health}%` })), h('div', { class: 'breath' }, h('i', { style: `width:${p.wind}%` })));
    draw(this.sport.top, h('div', { class: 'bout', key: 'bout' }, side(f[0], 0), h('div', { class: 'time', key: 'time' }, h('b', null, this.practice ? '∞' : Math.ceil(s.clock)), h('small', null, this.practice ? 'Practice' : this.running ? `Number ${this.running.beaten + 1}` : `Round ${s.round}`)), side(f[1], 1)),
      s.phase === 'ready' && h('div', { class: 'big', key: 'ready' }, this.practice ? 'Practice' : this.running ? `Number ${this.running.beaten + 1}` : `Round ${s.round}`, h('small', null, Math.max(1, Math.ceil(s.wait)))), this.big && s.phase !== 'ready' && h('div', { class: `big ${this.big.kind}`, key: 'big' }, this.big.text, this.big.more && h('small', null, this.big.more)),
      !b.watching && (this.practice || (s.round === 1 && s.clock > 45)) && h('div', { class: 'keys', key: 'keys' }, this.hints().map(([k, w]) => h('span', { key: w }, h('kbd', null, k), w))));
  }
  hints() { const { map, padId } = this.input, pad = this.input.with === 'pad', n = a => pad ? padName(map.pad[a], padId) : keyName(map.keys[a]), own = this.bout?.of(this.bout.me), style = styleOf(own?.style), { plain, held } = STYLES[style], open = this.bout?.opened(style), can = Object.keys(held).filter(k => !open || open.includes(k)), name = k => MOVES[k].name; return [[n('punch'), name(plain.punch)], [n('kick'), name(plain.kick)], [n('heavy'), name(plain.heavy)], [n('block'), 'Hold to block'], [n('dodge'), 'Dodge'], ...can.length ? [[`${n('block')} + ${can.map(n).join(' ')}`, can.map((k, i) => i ? name(held[k]).toLowerCase() : name(held[k])).join(', ')]] : [], ...own?.styles?.length > 1 ? [[n('switch'), 'Next style']] : []]; }

  // What's on offer ----------------------------------------------------------------------------------------------
  /** What a fight taught, in words. */
  lessons(learned) { return Object.entries(learned ?? {}).map(([s, g]) => { const next = GRADES[g.grade], move = g.up && next.opens && STYLES[s].held[next.opens]; return `${STYLES[s].name} +${g.more}${g.up ? `. You’re ${next.name === 'Learning' ? 'learning it' : next.name.toLowerCase()} now${move ? `: ${MOVES[move].name.toLowerCase()} opened` : ''}` : ''}`; }); }
  /** The styles to learn: pick up to three, and see how far each has come. */
  styles() {
    const { picked, points } = this.known, buttons = { punch: 'punch', kick: 'kick', heavy: 'heavy' };
    return h('div', { key: 'style', class: 'mystyles' }, h('p', { class: 'label' }, `Your styles, ${picked.length} of ${SLOTS}`),
      picked.map((id, i) => { const n = points[id] ?? 0, g = gradeOf(n), next = GRADES[g + 1], at = GRADES[g].needs, st = STYLES[id], can = opened(n); return h('div', { class: 'mystyle', key: id, 'data-style': id }, h('div', { class: 'row' }, h('b', { class: 'grow cut' }, st.name), h('small', null, GRADES[g].name), i > 0 && h('button', { class: 'plainlink', onClick: () => this.bring([id, ...picked.filter(s => s !== id)]) }, 'Start in it')),
        h('div', { class: 'learned', role: 'progressbar', 'aria-label': `${st.name} learned`, 'aria-valuenow': n, 'aria-valuemin': at, 'aria-valuemax': next?.needs ?? n }, h('i', { style: `width:${next ? (n - at) / (next.needs - at) * 100 : 100}%` })),
        h('p', { class: 'hint' }, [...Object.values(st.plain), ...can.map(k => st.held[k])].map((k, j) => j ? MOVES[k].name.toLowerCase() : MOVES[k].name).join(', '), next?.opens ? `. Next: ${MOVES[st.held[next.opens]].name.toLowerCase()}, with block and ${buttons[next.opens]}` : '', '.')); }),
      h('div', { class: 'adds styles', role: 'group', 'aria-label': 'Styles to learn' }, Object.entries(STYLES).map(([id, st]) => h('button', { class: `button small ${picked.includes(id) ? 'main' : ''}`, key: id, title: st.about, 'aria-pressed': String(picked.includes(id)), onClick: () => this.toggle(id) }, st.name))));
  }
  board() {
    if (this.mine) return null; const { app, news, sport } = this, me = app.state.me.id, go = (words, act, more = '') => h('button', { class: `button ${more}`, key: words, onClick: act }, words), wrap = (...a) => h('div', { class: 'over board', key: 'board' }, ...a);
    if (this.over) return this.overBoard(go, wrap);
    const spot = news.line.findIndex(e => e.some(p => p.id === me)), others = (app.room?.people ?? []).filter(p => p.id !== me), shut = this.folded ?? !!(!this.training && app.street?.close), fold = () => { this.folded = !shut; app.change(); };
    return wrap(h('div', { class: 'row' }, h('b', { class: 'grow' }, this.training ? 'Training Room' : 'Back Alley'), h('button', { class: 'quiet', title: shut ? 'Open' : 'Fold away', 'aria-label': shut ? 'Open' : 'Fold away', onClick: fold }, icon(shut ? 'next' : 'down', 15))),
      news.calls.map(c => h('div', { key: `c${c.id}`, class: 'row' }, h('span', { class: 'grow cut' }, `${c.name} wants to fight you`), h('button', { class: 'button small main', onClick: () => this.say('answer', { from: c.id, yes: true }) }, 'Fight'), h('button', { class: 'button small', onClick: () => this.say('answer', { from: c.id, yes: false }) }, 'No'))),
      !shut && !this.blood && h('div', { key: 'age', class: 'age' }, h('b', null, 'Are you 18 or older?'), h('p', { class: 'hint' }, 'Fights can show bruises, and cuts with stuffing coming out. You can still fight without them.'), h('div', { class: 'row' }, h('button', { class: 'button small main', onClick: () => { this.blood = 'yes'; } }, 'I’m 18 or older'), h('button', { class: 'button small', onClick: () => { this.blood = 'no'; } }, 'No'))),
      !shut && this.training && [h('p', { class: 'hint', key: 'now' }, 'Every hit you land teaches you the style you’re using. So does fighting in the alley.'),
        h('div', { key: 'train' }, h('p', { class: 'label' }, 'Train'), go('Practice on a dummy', () => this.say('spar', { level: 'dummy' }), 'wide'), go('Fight them one after another', () => this.say('run'), 'main wide'))],
      !shut && !this.training && [h('p', { class: 'hint', key: 'now' }, news.ring ? `${news.ring.map(p => p.name).join(' and ')} are fighting.` : 'The ring’s free. Best of three rounds.'),
        spot < 0 ? go('Got next', () => this.say('line'), 'main wide') : h('div', { key: 'inline' }, h('p', null, spot ? `You’re number ${spot + 1} in line.` : news.ring ? 'You’re up next.' : 'Waiting for somebody to fight.'), go('Leave the line', () => this.say('unline'), 'wide')),
        others.length > 0 && h('div', { key: 'who' }, h('p', { class: 'label' }, 'Call somebody out'), others.slice(0, 8).map(p => h('div', { class: 'row', key: p.id, 'data-call': p.id, style: 'margin-bottom:6px' }, h('span', { class: 'grow cut' }, p.name), news.called === p.id ? h('button', { class: 'button small', onClick: () => this.say('uncall') }, 'Take it back') : h('button', { class: 'button small', onClick: () => this.say('call', { to: p.id }) }, 'Fight')))),
      ],
      !shut && [h('div', { key: 'spar' }, h('p', { class: 'label' }, 'Fight Dapper Dayo, the computer'), h('div', { class: 'adds' }, LEVELS.map(([id, n]) => go(n, () => this.say('spar', { level: id }), 'small')))), this.styles(), ['yes', 'off'].includes(this.blood) && h('label', { class: 'check', key: 'blood' }, h('input', { type: 'checkbox', checked: this.blood === 'yes', onChange: e => { this.blood = e.target.checked ? 'yes' : 'off'; } }), h('span', null, 'Stuffing and bruises')), h('button', { class: 'plainlink', key: 'keys', onClick: () => { app.ui.sports = 'controls'; app.go('sports'); } }, 'See or change the buttons')]);
  }
  overBoard(go, wrap) {
    const o = this.over, me = this.app.state.me.id, list = Object.entries(o.lines), won = o.winner === me, done = () => { this.over = null; this.app.change(); };
    return wrap(h('b', { class: won ? 'good' : '' }, o.practice ? 'Good practice' : o.run ? `${o.run.beaten} beaten` : !o.winner ? 'Nobody won' : won ? 'You won' : 'You lost'), !o.practice && !o.run && h('p', { class: 'final', key: 'final' }, list.map(([, l]) => l.wins).join(' : ')), this.lessons(o.learned).map((w, i) => h('p', { class: 'line lesson', key: `l${i}` }, w)), o.practice && Object.values(o.learned ?? {}).some(g => g.points >= BASICS) && h('p', { class: 'hint', key: 'basics' }, 'The dummy has taught you what it can. Fight somebody to learn the rest.'), o.how === 'left' && !o.spar && h('p', { class: 'hint', key: 'left' }, won ? 'They left.' : 'You left.'),
      h('table', null, h('tr', null, ['', ...list.map(([id, l]) => id === me ? 'You' : l.name)].map((n, i) => h('th', { key: i, class: i ? 'num' : '' }, n))), [['Thrown', 'thrown'], ['Landed', 'landed'], ['Blocked', 'blocked'], ['Knockdowns', 'downs']].map(([n, k]) => h('tr', { key: k }, h('td', null, n), list.map(([id, l]) => h('td', { key: id, class: 'num' }, l[k]))))),
      go('Again', () => { this.over = null; if (o.run) this.say('run'); else if (o.spar) this.say('spar', { level: o.spar }); else { const other = list.find(([id]) => id !== me)?.[0]; if (this.app.room.people.some(p => p.id === other)) this.say('call', { to: other }); else this.say('line'); } this.app.change(); }, 'main wide'), go('Done', done, 'wide'));
  }
}
