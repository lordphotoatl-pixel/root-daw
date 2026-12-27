// What shows of signing in with Google or Discord: the two buttons, requests and friends, and its part of the settings.
import { h } from './dom.js';
import { face } from './app.js';
import { NAMES } from '../site.js';

const G = [['#EA4335', 'M24 9.5c3.5 0 6.700 1.200 9.200 3.600l6.900-6.900C35.900 2.400 30.500 0 24 0 14.600 0 6.500 5.400 2.600 13.200l8 6.200C12.400 13.700 17.700 9.500 24 9.500z'], ['#4285F4', 'M47 24.600c0-1.600-.2-3.100-.4-4.600H24v9h12.900c-.6 3-2.200 5.500-4.800 7.200l7.700 6C44.400 38 47 31.800 47 24.600z'], ['#FBBC05', 'M10.500 28.600a14.500 14.500 0 010-9.200l-8-6.200a24 24 0 000 21.600l8-6.200z'], ['#34A853', 'M24 48c6.500 0 11.900-2.100 15.900-5.800l-7.700-6c-2.200 1.500-4.900 2.300-8.200 2.300-6.300 0-11.600-4.200-13.500-9.900l-8 6.200C6.500 42.600 14.600 48 24 48z']];
const D = 'M20 4.600A18 18 0 0015.600 3.200l-.6 1.200a16 16 0 00-6 0l-.6-1.200A18 18 0 004 4.600C1.200 8.700.5 12.700.8 16.600a18 18 0 005.500 2.800l1.200-1.900-1.900-.9.5-.4a13 13 0 0011.800 0l.5.4-1.900.9 1.200 1.900a18 18 0 005.500-2.800c.4-4.500-.8-8.500-3.200-12zM8.400 14.200c-1.100 0-2-1-2-2.200s.9-2.200 2-2.200 2 1 2 2.200-.9 2.200-2 2.200zm7.200 0c-1.100 0-2-1-2-2.200s.9-2.200 2-2.200 2 1 2 2.200-.9 2.200-2 2.200z';
/** Their own marks, as they ask for them to be shown. */
export const mark = (way, size = 18) => way === 'google' ? h('svg', { width: size, height: size, viewBox: '0 0 48 48', 'aria-hidden': 'true' }, G.map(([fill, d]) => h('path', { fill, d }))) : h('svg', { width: size + 2, height: size + 2, viewBox: '0 0 24 24', fill: 'currentColor', 'aria-hidden': 'true' }, h('path', { d: D }));
export const wayButtons = (words, go, off) => ['google', 'discord'].map(way => h('button', { type: 'button', key: way, class: `button wide way ${way}`, disabled: !!off, onClick: () => go(way) }, mark(way), `${words} ${NAMES[way]}`));

const via = p => h('small', { class: 'via' }, mark(p.via, 12), NAMES[p.via]);
const row = (p, says, ...buttons) => h('div', { class: 'card row known', key: p.key ?? p.id }, face(p), h('span', { class: 'grow' }, h('b', null, p.name), via(p), h('small', null, says)), buttons);
/** Requests, friends and finding somebody. They hold for every Soul server; who's a friend on just this one comes after. */
export function siteFriends(app) {
  const { site } = app.state, act = (what, more) => () => app.run('siteDo', { do: what, ...more }), small = (words, onClick, main) => h('button', { class: `button small ${main ? 'main' : ''}`, onClick }, words);
  const quiet = (words, onClick, label) => h('button', { class: 'plainlink', onClick, 'aria-label': label }, words), waits = id => site.asked.some(a => a.id === id && a.at > Date.now() - 120000);
  const invite = async f => { const got = await app.run('siteInvite'); if (got) { await app.copy(got.link); app.toast(`Send it to ${f.name}. It works for a day.`); } };
  const send = async e => { e.preventDefault(); const el = e.target.elements.who, to = el.value.trim(); if (!to) return; try { await app.core.do('siteDo', { do: 'ask', to }); el.value = ''; app.toast('If that name is right, they have your request now.'); } catch (error) { app.toast(error.message, 'bad'); } };
  const mine = app.state.hosting && !app.state.me.guest, first = [...site.friends].sort((a, b) => (b.here - a.here) || a.name.localeCompare(b.name));
  return h('div', { class: 'known-all', key: 'site' },
    site.let.map(l => h('div', { class: 'card row known', key: 'let' + l.id }, h('span', { class: 'grow' }, h('b', null, `${l.name} let you in`), h('small', null, 'The studio is open for you now.')), small('Go in', () => letIn(app, l), true), small('Not now', act('forget', { id: l.id })))),
    (site.knocks.length > 0 || site.asks.length > 0) && [h('h2', { key: 'hr' }, 'Requests'),
      site.knocks.map(k => row({ ...k, key: `knock${k.id}` }, 'Wants to come into your studio', small('Let in', act('letin', { id: k.id, yes: true }), true), small('Not now', act('letin', { id: k.id, yes: false })))),
      site.asks.map(a => row(a, 'Wants to be friends', small('Accept', act('answer', { id: a.id, yes: true }), true), small('Not now', act('answer', { id: a.id, yes: false })), quiet('Block', act('block', { id: a.id }), `Block ${a.name}`)))],
    h('h2', { key: 'hf' }, 'Friends'),
    first.map(f => row(f, [f.here && h('i', { class: 'dot on' }), !f.here ? 'Not in Soul right now' : f.place ? `In ${f.place}${f.people > 1 ? `, ${f.people} people here` : ''}` : 'In Soul'],
      site.let.some(l => l.id === f.id) ? null : f.here && f.place ? waits(f.id) ? h('span', { class: 'soft' }, 'Asked') : small('Ask to join', act('knock', { to: f.id }), true) : mine && small('Copy an invite', () => invite(f)), quiet('Remove', act('drop', { id: f.id }), `Remove ${f.name}`))),
    !first.length && h('p', { class: 'hint', key: 'none' }, 'Nobody yet. Send somebody a request below.'),
    mine && h('label', { class: 'check', key: 'share', style: 'margin-top:12px' }, h('input', { type: 'checkbox', checked: site.shared, onChange: e => app.run('siteDo', { do: 'share', on: e.target.checked }) }), h('span', null, 'Friends can see that my studio is open, and ask to come in')),
    h('h2', { key: 'ha' }, 'Find somebody'), h('form', { class: 'row', key: 'ask', onSubmit: send }, h('input', { name: 'who', class: 'grow', placeholder: 'Their Discord name or Soul name', 'aria-label': 'Their Discord name or Soul name', maxlength: 40, autocomplete: 'off' }), h('button', { class: 'button main' }, 'Send request')),
    h('p', { class: 'hint', key: 'hint', style: 'margin-top:12px' }, 'Nobody can come in until you let them in. You can turn requests off in Settings.'),
    site.sent.length > 0 && h('p', { class: 'hint', key: 'sent' }, 'Asked: ', site.sent.map((s, i) => [i > 0 && ', ', s.to, ' ', quiet('take back', act('drop', { to: s.to }), `Take back the request to ${s.to}`)])),
    site.blocked.length > 0 && [h('h2', { key: 'hb' }, 'Blocked'), site.blocked.map(b => h('div', { class: 'person', key: b.id }, h('span', { class: 'grow' }, b.name), small('Unblock', act('unblock', { id: b.id }))))]);
}
/** Into the studio of a friend who opened the door. */
export async function letIn(app, l) { await app.run('siteDo', { do: 'forget', id: l.id }); const got = await app.run('useInvite', { invite: l.link }); if (got?.signIn) app.joinAs(got.signIn); }

export function siteSettings(app) {
  const { state } = app, { site, me } = state; if (!site.open && !site.in) return null;
  const add = way => app.run('siteAdd', { way }).then(done => done && app.toast('Added. That opens this account from now on.')), name = async e => { const to = e.target.value.trim(); if (!to || to === site.me?.name) return; try { await app.core.do('siteDo', { do: 'settings', name: to }); app.toast('Your friends see that name now.'); } catch (error) { e.target.value = site.me.name; app.toast(error.message, 'bad'); } };
  return [h('h2', { key: 'site' }, 'Google or Discord'),
    site.waiting ? h('div', { class: 'row', key: 'sitew' }, h('span', { class: 'grow soft' }, `Finish in your browser, then come back here.`), h('button', { class: 'button', onClick: () => app.run('siteBack') }, 'Go back'))
      : !site.in ? [h('p', { class: 'hint', key: 'siteh' }, me.guest ? 'Sign in to find friends in Soul.' : 'Sign in faster, and find friends wherever their studios are. You keep this account and its studio.'), h('div', { class: 'ways', key: 'siteb' }, wayButtons('Add', add))]
      : [h('div', { class: 'row', key: 'sitei' }, mark(site.way), h('span', { class: 'grow' }, `Signed in with ${NAMES[site.way] ?? 'your account'}`), !me.via && !me.guest && h('button', { class: 'button', onClick: () => add() }, 'Use it for this account'), h('button', { class: 'button', onClick: () => app.run('siteOut') }, `Sign out of ${NAMES[site.way] ?? 'it'}`)),
        site.me && [h('label', { class: 'field', key: 'siten', style: 'margin-top:12px' }, h('span', null, 'The name your friends see and look for'), h('input', { value: site.me.name, maxlength: 24, onChange: name })),
          h('label', { class: 'field', key: 'sitea' }, h('span', null, 'Who may send you requests'), h('select', { value: site.me.asks, onChange: e => app.run('siteDo', { do: 'settings', asks: e.target.value }) }, [['everybody', 'Everybody'], ['friends', 'Friends only, to come in'], ['off', 'Nobody']].map(([v, n]) => h('option', { value: v, key: v }, n))))]]];
}
