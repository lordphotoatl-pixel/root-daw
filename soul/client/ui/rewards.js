// What making music has brought: the page that shows all of it, and what those things do once they stand in a studio.
import { h, icon } from './dom.js';
import { thing } from './props.js';
import { REWARDS } from '../../server/layout.mjs';
const { min } = Math;

const SOUNDS = ['take', 'sound'], many = (n, one) => `${n} ${one}${n === 1 ? '' : 's'}`;
export const ownStudio = app => app.state.studios.find(s => s.role === 'owner');
const got = app => app.state.rewards?.have ?? [], count = (app, r) => min(r.need, app.state.rewards?.counts[r.key] ?? 0);

export function rewardsPage(app) {
  const have = got(app), own = ownStudio(app); if (!app.state.rewards) app.core.do('rewards').catch(() => {});
  const list = [...REWARDS].sort((a, b) => have.includes(b.id) - have.includes(a.id));
  return [h('div', { class: 'viewbar', key: 'top' }, h('h2', null, 'Rewards'), h('span', { class: 'grow' }), h('span', { class: 'soft' }, `${have.length} of ${REWARDS.length} unlocked`)),
    h('div', { class: 'page', key: 'page' }, h('p', { class: 'hint', style: 'margin:0 0 16px' }, 'Make music with people and your studio fills up. Everything here is earned, never bought, and plays the same as what everybody has.'),
      h('div', { class: 'earned' }, list.map(r => { const mine = have.includes(r.id), n = count(app, r); return h('div', { key: r.id, class: `earn ${mine ? 'got' : ''}`, 'data-reward': r.id }, h('div', { class: 'shot', style: `background-image:url(reward-${r.id}.jpg)` }, mine && h('i', { title: 'Unlocked' }, icon('check', 13))), h('b', { class: 'cut' }, r.name), h('small', null, mine ? 'Unlocked' : r.how), !mine && h('div', { class: 'way', role: 'progressbar', 'aria-label': r.name, 'aria-valuemin': 0, 'aria-valuemax': r.need, 'aria-valuenow': n }, h('u', { style: `width:${n / r.need * 100}%` }), r.need > 1 && h('span', null, `${n} of ${r.need}`)), mine && own && h('button', { class: 'from', onClick: () => place(app, r, own) }, 'Put it in my studio')); })))];
}
/** Goes to their own studio and starts arranging with it in the middle. */
async function place(app, r, own) {
  if (app.room?.studio.id !== own.id) await app.enter(own.id); app.go('world'); for (let i = 0; i < 100 && !(app.world?.room && app.room?.studio.id === own.id); ++i) await new Promise(d => setTimeout(d, 60));
  if (app.room?.studio.id !== own.id) return; if (!app.ui.editing) app.startEditing(); app.addItem(r.k, r.f);
}
/** The part of the list of things to add that has to be earned. */
export const earnedAdds = app => { const have = got(app); if (!app.state.rewards) app.core.do('rewards').catch(() => {}); return h('section', { key: 'earned' }, h('h3', null, 'Earned'), have.length ? h('div', { class: 'adds' }, REWARDS.filter(r => have.includes(r.id)).map(r => h('button', { class: 'button small', key: r.id, 'data-add': r.id, onClick: () => app.addItem(r.k, r.f) }, r.name))) : h('p', { class: 'hint' }, 'Keep a beat you made and the first one is yours.'), h('button', { class: 'plainlink', style: 'margin-top:8px', onClick: () => app.go('rewards') }, 'See all of them')); };

// In a room -------------------------------------------------------------------------------------------------------
const flip = (on, off) => ({ words: (app, q) => app.mayTouch && (app.state.props.off.includes(q.key) ? on : off), run: (app, q) => app.run('prop', { do: 'switch', key: q.key, on: app.state.props.off.includes(q.key) }) });
thing('lava', flip('Turn the lava lamp on', 'Turn the lava lamp off')); thing('halo', flip('Turn the ring on', 'Turn the ring off')); thing('disco', flip('Start the mirror ball', 'Stop the mirror ball'));
thing('reel', { words: app => app.rank >= 2 && (app.state.record.on ? 'Stop the tape' : 'Roll the tape'), run: app => app.run('record', { on: !app.state.record.on }) });
thing('boombox', { words: app => app.rank >= 2 && 'Play something on the boombox', card: app => {
  const { music, desk } = app.state, files = (desk?.files ?? []).filter(f => SOUNDS.includes(f.kind)).sort((a, b) => b.at - a.at).slice(0, 5), on = music.kind === 'file';
  return [h('b', null, on ? `Playing ${music.name}` : 'For everybody here'), h('div', { class: 'picks' }, files.map(f => h('button', { key: f.id, class: `cut ${on && music.name === f.name ? 'on' : ''}`, title: f.name, onClick: () => app.run('playFile', { id: f.id, name: f.name }) }, f.name)), on && h('button', { key: 'stop', onClick: () => app.run('stopMusic') }, 'Stop'), !files.length && h('button', { key: 'none', onClick: () => { app.props.close(); app.go('files'); } }, 'Add a sound to Files first'))]; } });
/** What a record or a cup stands for: how much its owner has done. */
const told = (words, says) => ({ words: () => words, card: app => { const who = app.room?.studio.id, p = app.props; if (p.of !== who) { p.of = who; p.done = null; app.core.api.get(`/music/rewards/${who}`).then(d => { p.done = d; app.change(); }).catch(() => { p.done = {}; app.change(); }); } return [h('b', null, p.done?.name ?? 'A moment…'), p.done?.name && h('span', { class: 'soft' }, says(p.done))]; } });
thing('record', told('Look at the record', d => `${many(d.premieres, 'track')} premiered to a room of people.`)); thing('trophy', told('Look at the trophy', d => `${many(d.battlewins, 'beat battle')} won.`));
