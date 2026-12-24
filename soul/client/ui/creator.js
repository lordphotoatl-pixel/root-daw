// The character creator: pick a start, then change anything about it.
import { h } from './dom.js';
import { COLOURS, CHOICES, SLIDERS, STARTS, PEOPLE, HATS, lookFor, anyone } from '../characters/look.js';
import { Portrait } from '../world/portrait.js';
import { headOf } from '../characters/picture.js';
import { meet, missing } from '../characters/people.js';

const TABS = [['people', 'People'], ['body', 'Body'], ['face', 'Face'], ['hair', 'Hair'], ['clothes', 'Clothes'], ['extras', 'Extras']], CLOSE = { people: 0, body: 0, face: 1, hair: 1, clothes: 0, extras: 1 };
const NAMES = { skin: 'Skin', hair: 'Hair colour', eyes: 'Eye colour', top: 'Top colour', legs: 'Bottoms colour', shoes: 'Shoe colour', extra: 'Hat, lining and frames colour', style: 'Hair or hat', wear: 'Top', bottom: 'Bottoms', shoe: 'Shoes', brow: 'Eyebrows', beard: 'Beard', lash: 'Lashes', paint: 'Make-up', spots: 'Freckles', glasses: 'Glasses', ear: 'Earrings', cans: 'Headphones', chain: 'Chain', grill: 'Grill', metal: 'Metal', wrist: 'Wrists', stance: 'How you stand' };
/** What can still be chosen about someone ready-made. */
const THEIRS = ['height', 'weight', 'shoulders', 'hips'];

export function creator(app, s, ends, save) {
  const { me } = app.state, now = s.now ??= lookFor(me.avatar, me.id), past = s.past ??= [], tab = s.tab ??= now.who ? 'people' : 'body', wear = () => s.portrait?.wear(now);
  const change = more => { if (Object.entries(more).every(([k, v]) => now[k] === v)) return; past.push({ ...now }); if (past.length > 60) past.shift(); Object.assign(now, more); wear(); app.change(); };
  const colours = k => h('div', { class: 'field', key: k, role: 'group', 'aria-label': NAMES[k] }, h('span', null, NAMES[k]), h('div', { class: 'swatches' }, COLOURS[k].map((c, i) => h('button', { type: 'button', key: c, class: now[k] === c ? 'on' : '', style: `background:${c}`, 'aria-pressed': String(now[k] === c), 'aria-label': `${NAMES[k]} ${i + 1}`, onClick: () => change({ [k]: c }) })),
    h('label', { class: `own${COLOURS[k].includes(now[k]) ? '' : ' on'}`, key: 'own', title: 'Any colour' }, h('input', { type: 'color', value: now[k], 'aria-label': `${NAMES[k]}, any colour`, onInput: e => { now[k] = e.target.value; wear(); }, onChange: () => app.change() }))));
  const kinds = k => h('div', { class: 'field', key: k, role: 'group', 'aria-label': NAMES[k] }, h('span', null, NAMES[k]), h('div', { class: 'chips' }, CHOICES[k].map((n, i) => h('button', { type: 'button', key: n, class: now[k] === i ? 'on' : '', 'aria-pressed': String(now[k] === i), onClick: () => change({ [k]: i }) }, n))));
  const slider = (k, [name, low, high]) => h('label', { class: 'slide', key: k }, h('span', null, name), h('input', { type: 'range', min: 0, max: 100, value: now[k], 'aria-valuetext': now[k] === 50 ? 'In the middle' : `${Math.abs(now[k] - 50) * 2}% ${(now[k] < 50 ? low : high).toLowerCase()}`, onPointerDown: () => past.push({ ...now }), onInput: e => { now[k] = Number(e.target.value); wear(); }, onChange: () => app.change(), onDblClick: () => change({ [k]: 50 }) }), h('small', null, h('i', null, low), h('i', null, high)));
  // Someone ready-made: their picture, or nothing if this copy of Soul hasn't got them.
  const person = who => h('button', { type: 'button', key: `who${who}`, class: `folk${now.who === who ? ' on' : ''}`, 'aria-pressed': String((now.who ?? 0) === who), hidden: !!who && missing(who), onClick: () => change({ who }) }, h('canvas', { key: `face${who}`, width: 168, height: 168, 'aria-hidden': 'true', ready: async c => { if (who && !await meet(who)) return app.change(); const look = { ...now, who, height: 50, weight: 50, shoulders: 50, hips: 50 }, wait = () => { const p = headOf(look, 168); if (p) c.getContext('2d').drawImage(p, 0, 0); else setTimeout(wait, 150); }; wait(); } }), h('span', null, who ? PEOPLE[who].name : 'Your own'));
  const slides = part => h('div', { class: 'slides', key: part }, Object.entries(SLIDERS[part]).filter(([k]) => !now.who || THEIRS.includes(k)).map(([k, words]) => slider(k, words)));
  const pages = { people: () => [h('div', { class: 'people', key: 'people' }, PEOPLE.map((_, i) => person(i))), h('p', { class: 'hint', key: 'about' }, 'Pick someone finished, or build your own. Height, weight, shoulders and hips work on everyone.')], body: () => [!now.who && colours('skin'), slides('body'), kinds('stance')], face: () => [slides('face'), colours('eyes'), kinds('brow'), kinds('beard'), kinds('lash'), kinds('paint'), kinds('spots')], hair: () => [kinds('style'), colours('hair'), HATS.includes(now.style) && colours('extra')],
    clothes: () => [kinds('wear'), colours('top'), kinds('bottom'), colours('legs'), kinds('shoe'), colours('shoes'), colours('extra')], extras: () => [kinds('glasses'), kinds('ear'), kinds('cans'), kinds('chain'), kinds('wrist'), kinds('grill'), kinds('metal'), colours('extra')] };
  const tabs = TABS.filter(([id]) => id !== 'people' || PEOPLE.length > 1).filter(([id]) => !now.who || id === 'people' || id === 'body'); if (!tabs.some(([id]) => id === tab)) { s.tab = 'people'; return creator(app, s, ends, save); }
  const go = id => { s.tab = id; s.portrait?.look(CLOSE[id]); app.change(); };
  return h('form', { class: 'creator', onSubmit: save(now) }, h('h2', null, 'Your character'),
    h('div', { class: 'made' },
      h('div', { class: 'stage' }, h('canvas', { tabindex: 0, role: 'img', 'aria-label': 'Your character. Drag, or use the left and right arrow keys, to turn.', ready: c => queueMicrotask(() => { s.portrait = new Portrait(c, { drawn: document.body.classList.contains('plain') && app.ui.view !== 'world' }); s.portrait.look(CLOSE[s.tab]); wear(); }) }),
        h('div', { class: 'starts' }, h('button', { type: 'button', class: 'button small', onClick: () => change({ ...STARTS.man, who: 0 }) }, 'Man'), h('button', { type: 'button', class: 'button small', onClick: () => change({ ...STARTS.woman, beard: 0, who: 0 }) }, 'Woman'), h('button', { type: 'button', class: 'button small', onClick: () => change(anyone()) }, 'Surprise me'), h('button', { type: 'button', class: 'button small', disabled: !past.length, onClick: () => { Object.assign(now, past.pop()); wear(); app.change(); } }, 'Undo')),
        h('p', { class: 'hint' }, 'Drag to turn. Man and Woman set the body only; everything fits everyone.')),
      h('div', { class: 'choose' }, h('div', { class: 'tabs', role: 'tablist' }, tabs.map(([id, name]) => h('button', { type: 'button', key: id, role: 'tab', 'aria-selected': String(tab === id), class: tab === id ? 'on' : '', onClick: () => go(id) }, name))), h('div', { class: 'options', key: tab, role: 'tabpanel' }, pages[tab]()))),
    ends);
}
