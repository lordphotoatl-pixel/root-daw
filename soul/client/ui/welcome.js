// Before you're signed in.
import { h, icon } from './dom.js';
import { readInvite } from '../api.js';
export function welcome(app) {
  const { state, ui } = app, f = ui.form, way = f.way ?? 'up';
  const left = h('div', { class: 'view', style: 'background-image:url(welcome.jpg)' }, h('div', null, h('h1', null, 'A studio with the door open'), h('p', { class: 'soft', style: 'font-size:16px;margin-top:6px' }, 'Bring your DAW, your voice and your people into one room.')));
  if (state.stage === 'start') return h('div', { class: 'welcome' }, left, h('div', { class: 'empty', style: 'align-self:center' }, 'Opening…'));
  if (state.stage === 'offline') return h('div', { class: 'welcome' }, left, h('form', { onSubmit: e => { e.preventDefault(); app.core.start(); } }, h('img', { src: 'logo.svg', alt: '' }), h('h1', null, 'Can’t reach the server'), h('p', null, `Soul keeps trying ${state.settings.server || 'the server'}. Your takes are safe on this computer.`), h('button', { class: 'button main wide' }, 'Try now'), h('button', { type: 'button', class: 'button wide', style: 'margin-top:8px', onClick: () => app.sheet('server') }, 'Use another server')));
  const set = k => e => { f[k] = e.target.value; };
  const tab = (id, name) => h('button', { type: 'button', class: way === id ? 'on' : '', onClick: () => { f.way = id; f.wrong = ''; app.change(); } }, name);
  const send = async e => {
    e.preventDefault(); f.wrong = ''; if (app.kind !== 'browser' && !state.settings.server && !(way === 'join' && readInvite(f.join)?.server)) { app.sheet('server'); return; }       // that comes first
    f.wait = true; app.change();
    try {
      if (way === 'up') { const r = await app.core.do('signup', { name: f.name ?? '', password: f.password ?? '', role: f.role ?? 'Engineer', ...(f.join && { join: readInvite(f.join)?.code }) }); if (!f.join) app.enter(r.home); }
      else if (way === 'in') await app.core.do('login', { name: f.name ?? '', password: f.password ?? '' });
      else { const { join } = f; ui.form.join = null; try { await app.core.do('useInvite', { invite: join, name: f.name ?? '' }); } catch (error) { f.join = join; throw error; } }
      ui.form = {};
    } catch (error) { f.wrong = error.message; }
    f.wait = false; app.change();
  };
  const field = (name, more) => h('label', { class: 'field', key: name }, h('span', null, name), h('input', more));
  return h('div', { class: 'welcome' }, left, h('form', { onSubmit: send, key: 'form' }, h('img', { src: 'logo.svg', alt: 'Soul' }), h('h1', null, way === 'join' ? 'Come on in' : 'Welcome to Soul'), h('p', null, way === 'up' ? f.join ? 'You’ll go straight to the studio you were invited to.' : 'Your account comes with a studio of its own.' : way === 'in' ? 'Good to have you back.' : 'Use an invite as a guest, no account needed.'),
    h('div', { class: 'tabs calm', style: 'margin-bottom:16px;width:100%;display:grid;grid-template-columns:repeat(3,1fr)' }, tab('up', 'New'), tab('in', 'Sign in'), tab('join', 'Guest')),
    way === 'join' && field('Invite link or code', { value: f.join ?? '', onInput: set('join'), autocomplete: 'off' }), field(way === 'join' ? 'Your name' : 'Name', { value: f.name ?? '', onInput: set('name'), autocomplete: 'username', maxlength: 24 }),
    way !== 'join' && field('Password', { type: 'password', value: f.password ?? '', onInput: set('password'), autocomplete: way === 'up' ? 'new-password' : 'current-password' }),
    way === 'up' && h('label', { class: 'field', key: 'role' }, h('span', null, 'You are mostly'), h('select', { value: f.role ?? 'Engineer', onChange: set('role') }, ['Engineer', 'Producer', 'Artist'].map(r => h('option', { value: r }, r)))),
    f.wrong && h('p', { style: 'color:#ff9ba4;margin:0 0 10px', role: 'alert', key: 'wrong' }, f.wrong), h('button', { class: 'button main wide', disabled: f.wait }, f.wait ? 'One moment…' : way === 'up' ? 'Make my studio' : way === 'in' ? 'Sign in' : 'Go in'),
    app.kind !== 'browser' && h('p', { class: 'hint', style: 'margin-top:16px;margin-bottom:0', key: 'server' }, `Server: ${state.settings.server || 'none yet'}. `, h('button', { type: 'button', class: 'plainlink', onClick: () => app.sheet('server') }, state.settings.server ? 'Change' : 'Set one up'))));
}
