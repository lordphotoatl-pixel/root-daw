// Tico Rico in the window: his cards, the vending machine's, what's in your pocket, what he says and when, and the 18-or-older question in the settings.
// None of it is there until the server says this account may see it (state.street.me.on). The machine's five sodas are for everybody, and so is Dapper Dayo, who sells you bootleg CDs of
// your own mixes, plays them on his stereo for you, and is who you fight when you fight the computer. Nothing he says to everybody has to do with Tico.
import { h, icon } from './dom.js';
import { thing } from './props.js';
import { CD, GOODS as SHOP, MOVES, ROLLING, SODA_IDS, SPOTS } from '../../server/street/goods.mjs';
import { GOODS, SODAS } from '../street/brands.js'; import { speak, spin, fetchVoice, saidBy } from '../street/speech.js'; import { BANTER, DAYO, LINES, ROUGH } from '../street/lines.js'; import { CAN_AT, DAYO_AT } from '../street/rooms.js';

const { random, hypot, max, min, floor } = Math, title = s => s[0] + s.slice(1).toLowerCase(), soda = id => `${title(SODAS[id].name)} ${SODAS[id].kind.toLowerCase()}`, nameOf = id => GOODS[id]?.name ?? soda(id), any = (...ids) => ids[floor(random() * ids.length)], count = (id, n) => `${n} ${n === 1 ? GOODS[id].unit : GOODS[id].units}`;
/** Lines of one kind: 'idle' gives idle1, idle2 and so on, and with more kinds, any of them. A line comes back only after half of the others. */
const said = {}, some = (...kinds) => { const all = Object.keys({ ...LINES, ...DAYO, ...ROUGH }).filter(id => kinds.includes(id.replace(/\d+$/, ''))), was = said[kinds] ??= [], id = any(...all.filter(q => !was.includes(q))); was.push(id); if (was.length > (all.length >> 1)) was.shift(); return id; };
const LEVELS = [['easy', 'Easy'], ['normal', 'Normal'], ['hard', 'Hard']];
const DO = { percs: 'Take a pill', blow: 'Take a hit', lean: 'Pour a cup' }, WITH = { papers: 'Roll with a paper', wraps: 'Roll with a wrap' };

export class Street {
  constructor(app) { this.app = app; this.pick = null; this.soda = null; this.line = null; this.heardTo = undefined; this.last = { hello: 0, idle: 0, call: 0, fight: 0 }; this.was = 99; this.by = { hello: 0, idle: 0, call: 0, fight: 0, banter: performance.now(), was: 99 }; this.shelf = null; this.tape = null; this.song = null; this.timer = setInterval(() => this.listen(), 200); }
  get me() { return this.app.state?.street?.me ?? null; }
  get on() { return !!this.me?.on; }
  get kind() { return this.app.room?.studio.kind; }
  /** What you're in the middle of, or have in your hand. */
  get mine() { const { state } = this.app; return this.on ? state.street.people[state.me?.id] ?? null : null; }
  get busy() { const m = this.mine; return !!m && Date.now() < m.since + MOVES[m.what].secs * 1000; }
  has(id) { return this.me?.pocket[id] ?? 0; }
  say(what, more = {}) { this.app.run('street', { do: what, ...more }); }

  // What the server says ---------------------------------------------------------------------------------------------------
  heard(street) {
    const { app } = this, { said } = street; app.world?.setStreet(street); if (street.me?.on) { if (this.kind === 'alley') { fetchVoice(); fetchVoice('rough'); } } else { if (this.line && !DAYO[this.line.id]) this.quiet(); if (app.props.open?.thing === 'tico') app.props.close(); }
    if (!said || said.n === this.heardTo) return; const fresh = this.heardTo !== undefined; this.heardTo = said.n; if (!fresh && said.n > 1) return;
    if (said.say && (street.me?.on && LINES[said.say] || DAYO[said.say])) { this.talk(said.say, true); if (said.say.startsWith('sold')) this.hand(this.tico); }
    if (said.pull && street.me?.on) { this.tico?.pull(said.pull); clearTimeout(this.reaching); if (this.talk(some('reach'), true) && said.to === app.state.me?.id) this.reaching = setTimeout(() => { if (this.pick === said.pull) this.talk(some(said.pull)); }, this.line.sound.secs * 1000 + 450); }
    if (said.cd) { this.talk(some('dsold'), true); this.hand(this.dayo); this.look(); }
    if (said.got && SHOP[said.got].at === 'machine') { app.world?.room?.street?.machine?.drop(said.got); app.world?.room?.street?.machine?.say(GOODS[said.got] ? 'ENJOY' : title(SODAS[said.got].name).toUpperCase(), 'take it below'); }
  }
  /** Gives what he's holding, or is just taking out, to whoever bought it. */
  hand(who) { if (!who) return; clearTimeout(who.giving); const wait = who.does === 'pull' ? Math.max(0, who.until - who.since) * 1000 + 120 : 0; who.giving = setTimeout(() => who.give(), wait); }
  /** Into another room. */
  came() {
    const { app } = this; this.quiet(); this.silence(); clearTimeout(this.reaching); this.was = this.by.was = 99; this.pick = this.tape = this.words = null; this.face = null; if (['alley', 'dojo'].includes(this.kind)) fetchVoice('dayo'); if (this.kind === 'alley') this.look(); app.world?.setStreet(app.state.street); if (this.heardTo === undefined) this.heardTo = app.state.street?.said?.n ?? 0; if (['alley', 'dojo'].includes(this.kind) && this.on) fetchVoice('rough'); if (this.kind === 'alley' && this.on) fetchVoice();
    if (this.kind === 'alley' && this.me && !this.me.answer && !this.told) { this.told = true; app.toast('Part of this alley is only for people 18 or older. It’s off, and you’ll find it in Settings.', 'note', [['Settings', () => app.go('settings')], ['No thanks', () => {}]]); }
  }

  // Dapper Dayo ------------------------------------------------------------------------------------------------------------
  get dayo() { return this.app.world?.room?.street?.dayo ?? null; }
  /** Asks what mixes of yours there are, and lays them out on his table. */
  async look() { const { app } = this; try { this.shelf = await app.core.api.get('/street/cds'); } catch { this.shelf ??= { mixes: [], price: CD.price, chips: null }; } app.change(); }
  /** Puts one of your CDs in his stereo. Only you hear it. */
  async play(mix) {
    const { app } = this; if (this.song?.id === mix.id) { this.silence(); return; } this.silence(); const song = this.song = { id: mix.id, name: mix.name, sound: null }; app.change();
    try { const blob = await app.core.api.file(mix.where); if (this.song !== song) return; song.sound = spin(blob, () => { if (this.song === song) this.silence(); }); await song.sound.started; if (this.song !== song) return; song.sound.place(...this.placeOf(SPOTS.dayo, 0.8)); app.world?.room?.street?.playing?.(() => song.sound.beat()); this.talk(some('dplay')); } catch { if (this.song === song) { this.silence(); app.toast('That CD won’t play. Is the file still there?', 'bad'); } }
    app.change();
  }
  silence() { const { song } = this; if (!song) return; this.song = null; song.sound?.stop(); this.app.world?.room?.street?.playing?.(null); this.app.change(); }
  /** A fight began. While you're in one with him, he isn't at his table. */
  fighting(f) { this.face = !f.watching && f.players.some(p => p.id.startsWith('bot-dayo-')) ? 'fight' : null; this.app.world?.room?.street?.away?.(this.facing); if (this.facing) this.talk(this.some('dspar', 'drudespar'), true); }
  get facing() { return !!this.face; }
  /** What he has to say about how it went. */
  fought(o) { this.face = 'after'; this.app.world?.room?.street?.away?.(false); if (o && o.how !== 'left') this.talk(o.winner === this.app.state.me.id ? some('dlose') : this.some('dwin', 'drudewin'), true); this.by.hello = this.by.idle = performance.now(); }

  // Their voices --------------------------------------------------------------------------------------------------------------
  get tico() { return this.app.world?.room?.street?.tico ?? null; }
  farOf(spot) { const { world } = this.app; return world && this.kind === 'alley' ? hypot(world.at.x - spot.x, world.at.z - spot.z) : 99; }
  get far() { return this.farOf(SPOTS.tico); }
  /** How loud something is from here, and on which side. */
  placeOf(spot, much = 1) { const { app } = this, { world } = app, d = hypot(world.at.x - spot.x, world.at.z - spot.z), dx = spot.x - world.at.x, dz = spot.z - world.at.z, l = max(0.6, d); return [app.state.status === 'Do not disturb' ? 0 : much * min(1, 1.15 / (0.55 + d * 0.28)) * max(0, 1 - d / 17) * (app.state.settings.voiceVolume ?? 1), (dx * Math.cos(world.yaw) - dz * Math.sin(world.yaw)) / l * 0.65]; }
  /** Dayo is heard from his table, or from right in front of you while you fight him. */
  place(who = this.line?.sound.who) { return who === 'dayo' && this.facing ? [this.app.state.status === 'Do not disturb' ? 0 : 0.95 * (this.app.state.settings.voiceVolume ?? 1), 0] : this.placeOf(SPOTS[who]); }
  /** Dayo's lines of a kind, with his rude ones among them for people who said yes. */
  some(kind, ...rude) { return this.on ? some(kind, ...rude) : some(kind); }
  talk(id, now = false) {
    const who = saidBy(id), { app } = this; if (!app.world || !DAYO[id] && !this.on || !(who === 'dayo' && this.facing) && this.farOf(SPOTS[who]) > 16) return false; if (this.line && !now) return false; this.line?.sound.stop(); const [loud, side] = this.place(who), sound = speak(id, loud, side); this.words = sound; this.line = { id, sound, until: performance.now() + sound.secs * 1000 }; const body = who === 'dayo' ? this.dayo : this.tico; body?.talk(sound); if (this.facing && who === 'dayo') app.sport?.fight?.bout?.says?.('bot-dayo-', sound.secs, sound.mouth); app.change(); return true;
  }
  quiet() { if (!this.line) return; this.line.sound.stop(); this.line = null; this.app.change(); }
  /** Something happened in the ring. */
  saw(e) {
    if (e.what !== 'hit') return; const t = performance.now(), { by, last } = this; if (this.facing) { if (String(e.id).startsWith('bot-dayo-') && t - by.fight > 7000 && (e.down || random() < 0.3) && this.talk(some('douch'))) by.fight = t; return; }
    if (!e.down || this.app.sport?.fight?.mine) return; const rico = this.on && this.far < 15 && t - last.fight > 9000 && random() < 0.6; if (rico) { if (this.talk(some('fight', 'yell'))) last.fight = t; } else if (this.farOf(SPOTS.dayo) < 15 && t - by.fight > 9000 && random() < 0.5 && this.talk(this.some('dfight', 'dyell'))) by.fight = t;
  }
  /** A few times a second: who came near, whether it's time he said something, and whether your hands are still free for what's in them. */
  listen() {
    const { app } = this, t = performance.now(); if (app.world) app.world.talkTo = { tico: this.tico && CAN_AT, dayo: this.dayo && DAYO_AT }[app.props.open?.thing] || null; if (this.line) { if (t > this.line.until) { this.line = null; app.change(); } else if (app.world) this.line.sound.place(...this.place()); }
    if (this.face === 'fight' && !app.sport?.fight?.mine) this.fought(app.sport?.fight?.over); else if (this.face === 'after' && !this.line) this.face = null; { const { dayo, shelf } = this; if (dayo && shelf && dayo.stocked !== shelf) { dayo.stocked = shelf; dayo.stock(shelf.mixes.slice(0, 9).map(m => m.name)); } } if (!app.world || this.kind !== 'alley') return; const { world } = app, d = this.far, near = this.farOf(SPOTS.dayo), { last, by } = this; if (this.song?.sound) this.song.sound.place(...this.placeOf(SPOTS.dayo, this.line ? 0.35 : 0.8));
    if (this.on && this.mine && !this.putting && (app.sport?.busy || world.table || world.performing || world.pose > 1)) { this.putting = true; this.say('put'); setTimeout(() => { this.putting = false; }, 1500); }
    // Somebody to talk to isn't hidden behind the panel of the fights.
    { const close = Math.min(this.on ? d : 99, near) < (this.close ? 3.6 : 3.2); if (close !== !!this.close) { this.close = close; const f = app.sport?.fight; if (f) f.folded = undefined; app.change(); } }
    if (this.wasBusy !== this.busy) { this.wasBusy = this.busy; app.change(); }
    // What they took out goes back in the coat once nobody is asking for it.
    for (const [who, thing, clear] of [[this.tico, 'tico', () => { this.pick = null; }], [this.dayo, 'dayo', () => { this.tape = null; }]]) { if (!who || app.props.open?.thing === thing) { if (who) who.idleFrom = t; } else if (t - (who.idleFrom ?? 0) > 2500) { clear(); if (who.offer && who.does === 'rest') who.stash(); } }
    if (app.sport?.fight?.mine || document.hidden) { this.was = d; by.was = near; return; }
    // Whoever is closer talks first, and they never talk over each other.
    const open = !!app.props.open; if (this.on && d <= near) this.rico(t, d, last, open); this.salesman(t, near, by, open); if (this.on && d > near) this.rico(t, d, last, open);
    if (this.on && !this.line && !open && !this.song && max(d, near) < 7 && t - by.banter > 45000 && t - max(last.hello, last.idle, by.hello, by.idle) > 9000) this.banter(t);
    this.was = d; by.was = near;
  }
  rico(t, d, last, open) {
    if (d < 3.4 && this.was >= 3.4) { if (t - last.hello > 25000 && this.talk(some('hello'))) { last.hello = last.idle = t; this.tico?.act('beckon', 2.6); } }
    else if (d > 5 && this.was <= 5 && t - last.hello > 6000) { if (random() < 0.6) this.talk(some('bye', 'rudebye')); last.call = t; }
    else if (d < 3.4 && t - max(last.idle, last.hello) > 20000 && !open) { last.idle = t + random() * 12000; this.talk(some('idle', 'wild', 'rude')); }
    else if (d > 5 && d < 13 && t - last.call > 55000) { last.call = t + random() * 40000; if (this.talk(some('call'))) this.tico?.act('beckon', 3); }
  }
  salesman(t, d, by, open) {
    if (d < 3 && by.was >= 3) { if (t - by.hello > 25000 && this.talk(some('dhi'))) { by.hello = by.idle = t; this.dayo?.act('greet', 2.2); } }
    else if (d > 5 && by.was <= 5 && t - by.hello > 6000) { if (random() < 0.6) this.talk(this.some('dbye', 'drudebye')); by.call = t; }
    else if (d < 3 && t - max(by.idle, by.hello) > 20000 && !open && !this.song) { by.idle = t + random() * 12000; this.talk(this.some('dtalk', 'dwild', 'drude', ...(this.shelf?.mixes.length ? ['drudemix'] : []))); }
    else if (d > 5 && d < 12 && t - by.call > 70000) { by.call = t + random() * 50000; if (this.talk(some('dcall'))) this.dayo?.act('greet', 2); }
  }
  /** The two of them, one after the other. */
  banter(t) { const [a, b] = BANTER[this.turn = ((this.turn ?? floor(random() * BANTER.length)) + 1) % BANTER.length]; if (!this.talk(a)) return; this.by.banter = t + random() * 40000; this.by.idle = this.last.idle = t; setTimeout(() => { if (!this.line || this.line.id === a) this.talk(b, true); }, this.line.sound.secs * 1000 + 250); }

  // On the screen ----------------------------------------------------------------------------------------------------------
  /** The same words on the card of whoever is talking to you. */
  says(who) { return h('p', { class: 'says', key: 'says', 'aria-live': 'polite' }, this.words?.who === who ? this.words.words : ''); }
  /** What he says, written down. */
  caption() { const { line } = this; if (!line || this.app.ui.games || this.app.props.open?.thing === line.sound.who) return null; const dayo = line.sound.who === 'dayo'; return dayo && this.facing || this.farOf(SPOTS[line.sound.who]) < 12 ? h('div', { class: `over rico${dayo ? ' dayo' : ''}${this.face === 'fight' ? ' ring' : ''}`, key: 'rico', 'aria-live': 'polite' }, h('b', null, dayo ? 'Dapper Dayo' : 'Tico Rico'), h('span', null, line.sound.words)) : null; }
  button() { const { app } = this; if (!this.me || !['alley', 'arcade'].includes(this.kind) || app.sport.busy) return null; const n = Object.values(this.me.pocket).length; return this.on || n ? h('button', { key: 'pocket', class: app.props.open?.thing === 'pocket' ? 'ready' : '', 'aria-expanded': app.props.open?.thing === 'pocket' ? 'true' : 'false', title: 'What you bought', onClick: () => { app.props.open = app.props.open?.thing === 'pocket' ? null : { thing: 'pocket', key: 'pocket', stays: true }; app.change(); } }, icon('down2'), 'Pocket') : null; }
  tally() { const { chips } = this.me; return h('p', { class: 'hint tallyline', key: 'chips' }, `You have ${chips.balance.toLocaleString()} play chips. They aren’t money and can’t be bought. `, chips.refill && h('button', { class: 'plainlink', onClick: () => this.say('refill') }, 'Top up to 1,000')); }
  row(id, more, act, words, disabled = false) { return h('div', { class: 'line ware', key: id }, h('span', { class: 'cut' }, h('b', null, nameOf(id)), h('small', null, more)), h('button', { class: 'buy', disabled, 'aria-label': `${words}: ${nameOf(id)}`, onClick: act }, words)); }
  dealer() {
    const list = ['weed', 'blow', 'percs', 'lean'], one = this.pick;
    return [h('b', { key: 't' }, 'Tico Rico’s'), this.says('tico'), h('div', { class: 'picks', key: 'p' }, list.map(id => h('button', { key: id, class: one === id ? 'on' : '', 'aria-pressed': one === id ? 'true' : 'false', onClick: () => { if (this.pick === id) return; this.pick = id; this.say('pick', { what: id }); this.app.change(); } }, GOODS[id].what))),
      one ? this.row(one, this.has(one) ? `You still have ${count(one, this.has(one))}` : `${count(one, SHOP[one].count)} for ${SHOP[one].price} chips`, () => this.say('buy', { what: one }), 'Buy', this.has(one) > 0) : h('p', { class: 'hint', key: 'ask' }, 'Pick something and he’ll tell you about it.'), this.tally()];
  }
  /** Dapper Dayo's: a chat, your own mixes on CD, and a fight. */
  salescard() {
    const { app, shelf } = this, mixes = shelf?.mixes ?? [], one = mixes.find(m => m.id === this.tape), playing = this.song, chat = () => { this.talk(shelf && !mixes.length && random() < 0.4 ? some('dnone') : this.some('dtalk', 'dwild', 'drude', ...(mixes.length ? ['drudemix'] : [])), true); this.by.idle = performance.now(); };
    return [h('b', { key: 't' }, 'Dapper Dayo'), this.says('dayo'), h('div', { class: 'picks', key: 'chat' }, h('button', { onClick: chat }, 'Talk to him'), playing && h('button', { class: 'on', onClick: () => this.silence() }, 'Stop the music')),
      mixes.length ? [h('p', { class: 'hint', key: 'm' }, 'Your own mixes, on CD. Pick one.'), h('div', { class: 'picks tapes', key: 'p' }, mixes.map(m => h('button', { key: m.id, class: this.tape === m.id ? 'on' : '', 'aria-pressed': this.tape === m.id ? 'true' : 'false', onClick: () => { if (this.tape === m.id) return; this.tape = m.id; this.dayo?.pull(m.name); this.talk(some('dcd'), true); app.change(); } }, m.name)))]
        : h('p', { class: 'hint', key: 'none' }, shelf ? 'You have no mixes yet, so he’s just here to talk. Share a song in one of your studios, or put one in a DJ crate, and he’ll have it on CD.' : 'He’s looking for your mixes.'),
      one && h('div', { class: 'line ware', key: 'one' }, h('span', { class: 'cut' }, h('b', null, one.name), h('small', null, one.own ? 'Yours. Only you hear it when it plays.' : `One CD for ${shelf.price} chips`)), one.own ? h('button', { class: 'buy', onClick: () => this.play(one) }, playing?.id === one.id ? 'Stop' : 'Play it') : h('button', { class: 'buy', 'aria-label': `Buy: ${one.name}`, onClick: () => this.say('cd', { id: one.id }) }, 'Buy')),
      h('p', { class: 'hint', key: 'f' }, 'Fight him one-on-one'), h('div', { class: 'picks', key: 'fight' }, LEVELS.map(([id, words]) => h('button', { key: id, 'aria-label': `Fight Dapper Dayo: ${words}`, onClick: () => { app.props.close(); app.sport.fight.say('spar', { level: id }); } }, words))), one && !one.own && this.me && this.tally()];
  }
  machine() {
    const list = [...SODA_IDS, ...(this.on ? ['cup', ...ROLLING] : [])]; return [h('b', { key: 't' }, 'Loot'), h('div', { class: 'wares', key: 'w' }, list.map(id => { const { price, count: n, most } = SHOP[id]; return this.row(id, `${price} chips${this.has(id) ? `, you have ${this.has(id)}` : ''}`, () => this.say('buy', { what: id }), 'Buy', this.has(id) + n > most); })), this.tally()];
  }
  pocket() {
    const { app } = this, held = app.room?.people.find(p => p.id === app.state.me.id)?.hold, here = this.kind === 'alley', busy = this.busy, sodas = SODA_IDS.filter(id => this.has(id)), out = [];
    if (this.on) for (const id of ['weed', 'blow', 'percs', 'lean']) if (this.has(id)) {
      const left = `${count(id, this.has(id))} left`; if (!here) { out.push(h('div', { class: 'line ware', key: id }, h('span', { class: 'cut' }, h('b', null, nameOf(id)), h('small', null, `${left}. For the back alley`)))); continue; }
      if (id === 'weed') { const ways = ROLLING.filter(w => this.has(w)); if (ways.length) for (const w of ways) out.push(h('div', { class: 'line ware', key: id + w }, h('span', { class: 'cut' }, h('b', null, nameOf(id)), h('small', null, `${left}, ${count(w, this.has(w))}`)), h('button', { class: 'buy', disabled: busy, onClick: () => this.say('use', { what: id, wrap: w }) }, WITH[w]))); else out.push(h('div', { class: 'line ware', key: id }, h('span', { class: 'cut' }, h('b', null, nameOf(id)), h('small', null, `${left}. You need papers or wraps, from the machine in the arcade`)))); }
      else if (id === 'lean') { const use = sodas.includes(this.soda) ? this.soda : sodas[0], ready = use && this.has('cup'); out.push(h('div', { class: 'line ware', key: id }, h('span', { class: 'cut' }, h('b', null, nameOf(id)), h('small', null, ready ? `${left}, with ${soda(use)}` : `${left}. You need ${[!this.has('cup') && 'a double cup', !use && 'a soda'].filter(Boolean).join(' and ')}, from the machine in the arcade`)), ready && h('button', { class: 'buy', disabled: busy, onClick: () => this.say('use', { what: id, soda: use }) }, DO.lean))); if (ready && sodas.length > 1) out.push(h('div', { class: 'picks', key: 'mix' }, sodas.map(s => h('button', { key: s, class: s === use ? 'on' : '', onClick: () => { this.soda = s; app.change(); } }, title(SODAS[s].name))))); }
      else out.push(this.row(id, left, () => this.say('use', { what: id }), DO[id], busy));
    }
    if (this.on) for (const id of ['cup', ...ROLLING]) if (this.has(id)) out.push(h('div', { class: 'line ware', key: id }, h('span', { class: 'cut' }, h('b', null, nameOf(id)), h('small', null, id === 'cup' ? `${this.has(id)} ${this.has(id) === 1 ? 'cup' : 'cups'}` : `${count(id, this.has(id))} left`))));
    for (const id of sodas) out.push(this.row(id, `${this.has(id)} ${this.has(id) === 1 ? 'can' : 'cans'}`, () => this.say('use', { what: id }), 'Drink', busy));
    return [h('b', { key: 't' }, 'In your pocket'), out.length ? h('div', { class: 'wares', key: 'w' }, out) : h('p', { class: 'hint', key: 'none' }, this.on ? 'Nothing yet. Tico Rico is in the back alley, and the machine is in the arcade.' : 'Nothing yet. The machine in the arcade has five sodas.'), (this.mine && !busy || held) && h('div', { class: 'picks', key: 'put' }, h('button', { onClick: () => this.say('put') }, 'Put away what’s in your hand'))];
  }
  settings() {
    const { me, app } = this, answer = to => () => app.core.do('street', { do: 'answer', answer: to }).then(() => app.change(), error => app.toast(error.message, 'bad')), locked = me?.answer === 'under' && Date.now() < me.again; if (!me) return null;
    return [h('h2', { key: 'grown' }, '18 and older'), h('p', { class: 'hint', key: 'grownwhat', style: 'margin-bottom:8px' }, 'Tico Rico’s corner is cartoon street comedy about drugs: a dealer in the back alley who sells pretend weed, powder, pills and syrup, puppets using them, and papers and cups in the arcade’s machine. The bars in the casino and the club pour made-up beer, wine and cocktails. Drinks and his things make your own screen act drunk or high for a minute, and too much of them brings a cartoon craving that wears off by itself. He and his friend Dayo also swear, tell wild crime stories and insult you and each other. It’s all play chips and make-believe. It’s off unless you turn it on, and that’s kept with your account.'),
      me.answer === 'yes' ? h('label', { class: 'check', key: 'grownon' }, h('input', { type: 'checkbox', checked: me.on, onChange: e => answer(e.target.checked ? 'yes' : 'off')() }), h('span', null, 'Show Tico Rico’s corner and strong drinks'))
        : locked ? h('p', { class: 'hint', key: 'grownno' }, 'You said you’re under 18, so this stays off.')
          : h('div', { class: 'row', key: 'grownask' }, h('button', { type: 'button', class: 'button', onClick: answer('yes') }, 'I’m 18 or older. Show it'), h('button', { type: 'button', class: 'button', onClick: answer('under') }, 'I’m under 18'))];
  }
}
thing('tico', { aside: true, words: app => app.street.on && 'Talk to Tico Rico', card: app => app.street.dealer() });
thing('dayo', { aside: true, words: () => 'Talk to Dapper Dayo', open: app => app.street.look(), card: app => app.street.salescard() });
thing('vending', { words: app => !!app.street.me && 'Use the vending machine', card: app => app.street.machine() });
thing('pocket', { words: () => 'Your pocket', card: app => app.street.pocket() });
