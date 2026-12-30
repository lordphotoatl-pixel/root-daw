// Before you're signed in.
import { h, icon } from './dom.js';
import { readInvite, withPin } from '../api.js';
import { pinField } from './sheets.js';
import { wayButtons, mark } from './site.js';
import { NAMES } from '../site.js';
export function welcome(app) {
  const { state, ui } = app, f = ui.form, way = f.way ?? 'up';
  const left = h('div', { class: 'view', style: 'background-image:url(welcome.jpg)' }, h('div', null, h('h1', null, 'A studio with the door open'), h('p', { class: 'soft', style: 'font-size:16px;margin-top:6px' }, 'Bring your DAW, your voice and your people into one room.')));
  if (state.stage === 'start') return h('div', { class: 'welcome' }, left, h('div', { class: 'empty', style: 'align-self:center' }, 'Opening…'));
  if (state.stage === 'offline') return h('div', { class: 'welcome' }, left, h('form', { onSubmit: e => { e.preventDefault(); app.core.start(); } }, h('img', { src: 'logo.svg', alt: '' }), h('h1', null, 'Can’t reach the server'), h('p', null, `Soul keeps trying ${state.settings.server || 'the server'}. Your takes are safe on this computer.`), h('button', { class: 'button main wide' }, 'Try now'), h('button', { type: 'button', class: 'button wide', style: 'margin-top:8px', onClick: () => app.sheet('server') }, 'Use another server')));
  const set = k => e => { f[k] = e.target.value; };
  const tab = (id, name) => h('button', { type: 'button', class: way === id ? 'on' : '', onClick: () => { f.way = id; f.wrong = ''; app.change(); } }, name);
  // The same question as in Settings, kept by the server with the account. Nothing is picked for anybody, leaving it is fine, and an answer the account already has is never changed from here.
  const grown = h('div', { class: 'grown', key: 'grown', role: 'group', 'aria-label': 'Are you 18 or older?' }, h('div', { class: 'row' }, h('span', { class: 'grow' }, 'Are you 18 or older?'), h('div', { class: 'tabs calm' }, [['yes', 'Yes'], ['under', 'No']].map(([id, name]) => h('button', { type: 'button', key: id, class: f.grown === id ? 'on' : '', 'aria-pressed': String(f.grown === id), onClick: () => { f.grown = f.grown === id ? null : id; app.change(); } }, name)))),
    h('p', { class: 'hint' }, 'Yes turns on the 18+ corner: cartoon drugs, strong drinks, swearing and rude jokes. Skip it and it stays off. It’s in Settings too.'));
  const keepAge = async () => {
    const { grown: said } = f; if (!said) return;
    try { await app.core.do('street', { do: 'look' }); const me = app.state.street?.me; if (me && !me.answer) await app.core.do('street', { do: 'answer', answer: said }); else if (me && said === 'yes' && !me.on) app.toast('The 18+ corner stays off, because of your answer from before. It’s in Settings.', 'note', [['Settings', () => app.go('settings')]]); } catch { app.toast('Your 18+ answer didn’t get through. You can give it in Settings.', 'bad', [['Settings', () => app.go('settings')]]); }
    app.change();
  };
  const send = async e => {
    e.preventDefault(); f.wrong = ''; if (app.kind !== 'browser' && !state.settings.server && !(way === 'join' && readInvite(f.join)?.server)) { app.sheet('server'); return; }       // that comes first
    const bare = f.join; f.wait = true; app.change();
    try {
      if (f.join) f.join = withPin(f.join, f.pin ?? /\.(\d{4})$/.exec(f.join)?.[1]);
      if (way === 'up') { const r = await app.core.do('signup', { name: f.name ?? '', password: f.password ?? '', role: f.role ?? 'Engineer', ...(f.join && { join: readInvite(f.join)?.code }) }); if (!f.join) app.enter(r.home); }
      else if (way === 'in') { await app.core.do('login', { name: f.name ?? '', password: f.password ?? '' }); if (f.link) await app.run('siteAdd'); }
      else { const { join } = f; ui.form.join = null; try { await app.core.do('useInvite', { invite: join, name: site.in ? undefined : f.name ?? '' }); } catch (error) { f.join = join; throw error; } }
      ui.form = {}; await keepAge();
    } catch (error) { f.wrong = error.message; if (bare) f.join = bare; if (/PIN/.test(error.message)) { f.pinned = true; f.known = false; if (bare) f.join = withPin(bare, ''); } }
    f.wait = false; app.change();
  };
  // Google and Discord, in the Soul app, once the website offers it. A page in a browser has nobody to keep that login, so there it's a name, or a guest's invite.
  const { site } = state, logo = h('img', { src: 'logo.svg', alt: 'Soul', key: 'logo' }), wrong = f.wrong && h('p', { style: 'color:#ff9ba4;margin:12px 0 0', role: 'alert', key: 'wrong' }, f.wrong);
  const enter = async (what, args) => {
    f.wrong = ''; f.wait = true; app.change();
    try { const r = await app.core.do(what, args); if (r?.unknown) { f.fresh = true; f.name = /^Player \d+$/.test(r.name) ? '' : r.name; } else if (r) { ui.form = {}; if (r.home) app.enter(r.home); await keepAge(); } } catch (error) { f.wrong = error.message; }
    f.wait = false; app.change();
  };
  const plain = (words, act) => h('button', { type: 'button', class: 'button grow', onClick: act }, words), look = to => () => { f.way = to; f.other = true; f.fresh = false; f.wrong = ''; app.change(); };
  if (site.waiting) return h('div', { class: 'welcome' }, left, h('form', { key: 'wait', onSubmit: e => e.preventDefault() }, logo, h('h1', null, 'Finish in your browser'), h('p', null, `Sign in with ${NAMES[site.waiting]} there, then come back here. If the page shows the agreement, sign that first: Soul is for members.`), h('button', { type: 'button', class: 'button wide', onClick: () => app.run('siteBack') }, 'Go back')));
  if (site.in && f.fresh) return h('div', { class: 'welcome' }, left, h('form', { key: 'fresh', onSubmit: e => { e.preventDefault(); enter('siteEnter', { make: true, name: (f.name ?? '').trim(), role: f.role ?? 'Engineer' }); } }, logo, h('h1', null, 'What do people call you?'), h('p', null, 'You’re new on this server. Your account comes with a studio of its own.'),
    h('label', { class: 'field' }, h('span', null, 'Name'), h('input', { value: f.name ?? '', onInput: set('name'), maxlength: 24, required: '', autocomplete: 'nickname' })), grown, wrong, h('button', { class: 'button main wide', disabled: f.wait }, f.wait ? 'One moment…' : 'Make my studio'),
    h('p', { class: 'hint', style: 'margin-top:16px;margin-bottom:0' }, 'Do you already have a studio here? ', h('button', { type: 'button', class: 'plainlink', onClick: () => { look('in')(); f.link = true; } }, 'Sign in with its password'), ' and it’s joined to your account.')));
  if ((site.open || site.in) && way !== 'join' && !f.other) return h('div', { class: 'welcome' }, left, h('form', { key: 'ways', onSubmit: e => e.preventDefault() }, logo, h('h1', null, 'Welcome to Soul'), h('p', null, 'One tap, and you’re in. Your account comes with a studio of its own.'),
    site.in ? [h('button', { type: 'button', key: 'go', class: `button wide way ${site.way}`, disabled: f.wait, onClick: () => enter('siteEnter', {}) }, mark(site.way), f.wait ? 'One moment…' : `Continue${site.me ? ` as ${site.me.name}` : ` with ${NAMES[site.way]}`}`), h('button', { type: 'button', class: 'plainlink', key: 'else', style: 'margin-top:12px', onClick: () => app.run('siteOut') }, 'Use another account')] : wayButtons('Continue with', to => enter('siteIn', { way: to }), f.wait), grown, wrong,
    h('p', { class: 'hint', key: 'hint', style: 'margin:14px 0 0' }, 'Your browser opens once, and Soul stays signed in on this computer. Soul never sees your Google or Discord password, and it doesn’t show anyone your email.'), h('hr', { key: 'line' }), h('div', { class: 'row', key: 'more' }, plain('Name and password', look('up')), plain('Guest with an invite', look('join')))));
  const field = (name, more) => h('label', { class: 'field', key: name }, h('span', null, name), h('input', more));
  const asks = !!f.join && !f.known && (f.pinned || readInvite(f.join)?.pin), invited = way === 'join' && f.came;
  // Somebody who clicked an invite in their browser: their own Soul first, then this page, then where to get it.
  const ownApp = invited && f.desk && h('div', { class: 'ownapp', key: 'ownapp' }, f.app && h('a', { class: 'button main wide', href: f.app }, 'Open in the Soul app'), h('a', { class: 'button wide', href: 'https://shenaiganz.com/soul', target: '_blank', rel: 'noopener' }, 'Get Soul'), h('p', { class: 'hint' }, f.app && 'Your browser asks before it opens the app. ', 'You can also go in right here, with nothing to install:'));
  return h('div', { class: 'welcome' }, left, h('form', { onSubmit: send, key: 'form' }, h('img', { src: 'logo.svg', alt: 'Soul' }), h('h1', null, way === 'join' ? 'Come on in' : 'Welcome to Soul'), h('p', null, invited ? f.from ? `${f.from.owner} invited you to ${f.from.studio}.` : 'You’re invited to a studio.' : way === 'up' ? f.join ? 'You’ll go straight to the studio you were invited to.' : 'Your account comes with a studio of its own.' : way === 'in' ? 'Good to have you back.' : 'Use an invite as a guest, no account needed.'),
    ownApp, h('div', { class: 'tabs calm', style: 'margin-bottom:16px;width:100%;display:grid;grid-template-columns:repeat(3,1fr)' }, tab('up', 'New'), tab('in', 'Sign in'), tab('join', 'Guest')),
    way === 'join' && !f.came && field('Invite link or code', { value: f.join ?? '', onInput: e => { f.join = e.target.value; app.change(); }, autocomplete: 'off' }), !(way === 'join' && site.in) && field(way === 'join' ? 'Your name' : 'Name', { value: f.name ?? '', onInput: set('name'), autocomplete: 'username', maxlength: 24 }),
    asks && pinField(f), way !== 'join' && field('Password', { type: 'password', value: f.password ?? '', onInput: set('password'), autocomplete: way === 'up' ? 'new-password' : 'current-password' }),
    way === 'up' && h('label', { class: 'field', key: 'role' }, h('span', null, 'You are mostly'), h('select', { value: f.role ?? 'Engineer', onChange: set('role') }, ['Engineer', 'Producer', 'Artist'].map(r => h('option', { value: r }, r)))),
    grown, f.wrong && h('p', { style: 'color:#ff9ba4;margin:0 0 10px', role: 'alert', key: 'wrong' }, f.wrong), h('button', { class: 'button main wide', disabled: f.wait }, f.wait ? 'One moment…' : way === 'up' ? 'Make my studio' : way === 'in' ? 'Sign in' : 'Go in'),
    (site.open || site.in) && f.other && h('button', { type: 'button', class: 'plainlink', key: 'back', style: 'margin-top:14px', onClick: () => { f.other = false; f.way = undefined; f.wrong = ''; app.change(); } }, 'Use Google or Discord'), app.kind !== 'browser' && h('p', { class: 'hint', style: 'margin-top:16px;margin-bottom:0', key: 'server' }, `Server: ${state.settings.server || 'none yet'}. `, h('button', { type: 'button', class: 'plainlink', onClick: () => app.sheet('server') }, state.settings.server ? 'Change' : 'Set one up'))));
}
