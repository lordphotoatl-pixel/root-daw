// The controller somebody holds, always as the same 17 buttons and 4 stick directions. Browsers already do that for the usual ones;
// for any other, its owner shows once which button is which, and that's kept here.
const KEPT = 'soul controllers', kept = () => { try { return JSON.parse(localStorage.getItem(KEPT)) ?? {}; } catch { return {}; } };
let maps = null;
/** What there is to show, in the order it's asked for. The last four are stick directions. */
export const PARTS = ['bottom face button', 'right face button', 'left face button', 'top face button', 'left bumper', 'right bumper', 'left trigger', 'right trigger', 'small button left of the middle', 'small button right of the middle', 'left stick, pressed in', 'right stick, pressed in', 'D-pad up', 'D-pad down', 'D-pad left', 'D-pad right', 'left stick to the right', 'left stick down', 'right stick to the right', 'right stick down'];
export const mapOf = id => (maps ??= kept())[id] ?? null;
export function keepMap(id, map) { maps ??= kept(); if (map) maps[id] = map; else delete maps[id]; try { localStorage.setItem(KEPT, JSON.stringify(maps)); } catch { /* it still works until the window closes */ } }
/** The first controller that's connected, as the browser gives it. */
export const rawPad = () => [...navigator.getGamepads?.() ?? []].find(p => p?.connected && p.buttons.length >= 4) ?? null;
/** Windows that aren't in front leave the controller to the one that is. */
export const listening = { on: () => true };
/** Some D-pads are one axis that rests outside its range and gives each of eight directions a place of its own. */
export const isHat = w => Math.abs(w.from) > 1.05;
const pull = (raw, w) => !w ? 0 : w.a !== undefined && isHat(w) ? Math.abs((raw.axes[w.a] ?? 9) - w.to) < 0.32 || (w.to < -0.95 && Math.abs((raw.axes[w.a] ?? 9) - 1) < 0.06) ? 1 : 0 : w.b !== undefined ? raw.buttons[w.b]?.value ?? 0 : Math.max(0, Math.min(1, ((raw.axes[w.a] ?? 0) - w.from) / ((w.to - w.from) || 1)));
/** The controller as everything here reads it, or null. */
export function padNow() {
  const raw = listening.on() ? rawPad() : null; if (!raw) return null; const map = mapOf(raw.id); if (!map) return raw;
  const buttons = Array.from({ length: 17 }, (_, i) => { const value = pull(raw, map[i]); return { value, pressed: value > 0.45 }; });
  const axes = [16, 17, 18, 19].map(i => { const w = map[i]; return !w ? 0 : w.b !== undefined ? pull(raw, w) : Math.max(-1, Math.min(1, (raw.axes[w.a] ?? 0) * Math.sign(w.to - w.from))); });
  return { id: raw.id, mapping: 'shown', connected: true, buttons, axes, vibrationActuator: raw.vibrationActuator };
}
/** Whether its buttons are known: the browser knows them, or somebody has shown them. */
export const known = raw => !raw || raw.mapping === 'standard' || !!mapOf(raw.id);
/** Waits for one button or stick, against how everything lay at rest. Gives { b } or { a, from, to }. */
export function pressed(raw, rest) {
  const b = raw.buttons.findIndex((x, i) => x.value > 0.6 && (rest.buttons[i] ?? 0) < 0.4); if (b >= 0) return { b };
  let a = -1, far = 0.55; raw.axes.forEach((v, i) => { const d = Math.abs(v - (rest.axes[i] ?? 0)); if (d > far) { far = d; a = i; } }); return a < 0 ? null : { a, from: rest.axes[a] ?? 0, to: raw.axes[a] };
}
export const atRest = raw => ({ buttons: raw.buttons.map(b => b.value), axes: [...raw.axes] });
export function rumble(strong, weak, ms) { try { return rawPad()?.vibrationActuator?.playEffect?.('dual-rumble', { duration: ms, strongMagnitude: strong, weakMagnitude: weak })?.then?.(() => true, () => false) ?? Promise.resolve(false); } catch { return Promise.resolve(false); } }
