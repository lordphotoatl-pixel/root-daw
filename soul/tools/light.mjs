// For pictures made on a computer with no graphics card: works a room's light out at once, and draws nothing meanwhile. Both are code for the page, where `w` is the World.
export const HURRY = `{ const b = w.bounced, { step, mirror } = b, draw = w.composer.render; b.hurry = true; b.step = function (ms, hide) { step.call(this, 700, hide, 1); };
  window.drawing = on => { w.composer.render = on ? draw : () => {}; b.mirror = on ? mirror : () => {}; }; }`;
export const LIT = '!w.bounced.on || (w.bounced.uniforms.roomMuch.value === 1 && !w.bounced.job && w.bounced.uniforms.roomTraced.value === 1)';
