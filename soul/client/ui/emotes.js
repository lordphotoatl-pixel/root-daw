// The emote menu: Q opens it, and 1 to 9 do the first nine on the page that was open last, menu or not.
import { h, icon } from './dom.js';
import { EMOTES, FIRST } from '../characters/emotes.js';
const HELLO = [{ name: 'Wave', pose: 3 }, { name: 'Dance', pose: 4 }], ALL = EMOTES.map((e, i) => ({ name: e.name, group: e.group, pose: FIRST + i })), GROUPS = [...new Set(EMOTES.map(e => e.group))];
export const emotePage = (app, group = app.ui.emotes ?? GROUPS[0]) => [...(group === 'Dances' ? [HELLO[1]] : group === 'Gestures' ? [HELLO[0]] : []), ...ALL.filter(e => e.group === group)];
export const emoteNow = (app, pose) => { app.world?.emote(pose); app.change(); };
export function emotesPanel(app) {
  const now = app.ui.emotes ?? GROUPS[0], pose = app.world?.pose;
  return h('div', { class: 'over emotes', key: 'emotes', role: 'dialog', 'aria-label': 'Emotes' }, h('div', { class: 'row' }, h('div', { class: 'tabs grow' }, GROUPS.map(g => h('button', { key: g, class: g === now ? 'on' : '', onClick: () => { app.ui.emotes = g; app.change(); } }, g))), h('button', { class: 'button small', title: 'Close', 'aria-label': 'Close emotes', onClick: () => { app.ui.emoting = false; app.change(); } }, icon('close', 13))),
    h('div', { class: 'emotegrid', key: now }, emotePage(app).map((e, i) => h('button', { key: e.pose, class: pose === e.pose ? 'on' : '', 'aria-pressed': pose === e.pose ? 'true' : 'false', onClick: () => emoteNow(app, e.pose) }, e.name, i < 9 && h('kbd', null, i + 1)))));
}
/** Whether a key was for emotes. */
export function emoteKey(app, e) {
  if (e.ctrlKey || e.metaKey || e.altKey || e.repeat || app.ui.games || app.ui.editing || app.ui.sheet || app.ui.page !== 'world' || app.sport.busy || app.tabletop || !app.world || app.ui.playing) return false;
  if (e.code === 'KeyQ') { app.ui.emoting = !app.ui.emoting; app.change(); return true; }
  const n = /^Digit([1-9])$/.exec(e.code)?.[1], one = n && emotePage(app)[n - 1]; if (!one) return false; emoteNow(app, one.pose); return true;
}
