// The character creator on Soul's own page: everything in it is pressed, saved, still there after coming back, and seen by somebody else.
import { test } from 'node:test';
import { assert, PATIENCE, person, rest, skip } from './sports.page.mjs';

const PICTURES = process.env.SOUL_PICTURES, three = !!PICTURES, look = '(() => { const { me } = soul.app.state; return me.avatar; })()';
test('every choice in the creator works, is kept, and is what others see', { skip, timeout: (PICTURES ? 900000 : 240000) * PATIENCE }, async () => {
  const a = await person('Creator', 'gym', { three, view: three ? 'world' : 'plan', width: 1360, height: 860 }), b = await person('Watcher', 'gym');
  await a.run('soul.app.sheet("look")'); await a.until('!!document.querySelector(".creator canvas")'); await rest(1500);
  const tabs = await a.run('[...document.querySelectorAll(".creator [role=tab]")].map(t => t.textContent)'); assert.deepEqual(tabs, ['Body', 'Face', 'Hair', 'Outfits', 'Clothes', 'Jewelry', 'Extras']);
  let pressed = 0, slid = 0;
  for (const tab of tabs) {
    await a.click(tab, '.creator [role=tab]'); await a.until(`document.querySelector('.creator [aria-selected=true]').textContent === ${JSON.stringify(tab)}`);
    const got = await a.run(`(async () => { const wait = ms => new Promise(r => setTimeout(r, ms)), bad = []; let pressed = 0, slid = 0; const list = () => [...document.querySelectorAll('.creator .options button')];
      for (let i = 0; i < list().length; ++i) { if (list()[i].classList.contains('none') || !list()[i].hasAttribute('aria-pressed')) continue; const want = String(!list()[i].closest('.many') || list()[i].getAttribute('aria-pressed') !== 'true'), name = list()[i].textContent; list()[i].click(); ++pressed; for (let n = 0; n < 60 && list()[i]?.getAttribute('aria-pressed') !== want; ++n) await wait(25); if (list()[i]?.getAttribute('aria-pressed') !== want) bad.push(list()[i]?.getAttribute('aria-label') ?? name); }
      for (const r of document.querySelectorAll('.creator .options input[type=range]')) { r.dispatchEvent(new PointerEvent('pointerdown')); for (const v of [0, 100, 70]) { r.value = v; r.dispatchEvent(new Event('input', { bubbles: true })); await wait(10); } r.dispatchEvent(new Event('change', { bubbles: true })); ++slid; }
      return { bad, pressed, slid }; })()`);
    assert.deepEqual(got.bad, [], tab); pressed += got.pressed; slid += got.slid; if (PICTURES) { await rest(900); await a.picture(`${PICTURES}/creator-${tab}.png`); }
  }
  assert.ok(await a.run(`(async () => { document.querySelector('.creator [role=tab]').click(); await new Promise(r => setTimeout(r, 200)); return [...document.querySelectorAll('.creator .options > *')].every((e, i, all) => !i || e.getBoundingClientRect().top - Math.max(...[...all[i - 1].querySelectorAll('button, input, small')].map(x => x.getBoundingClientRect().bottom)) < 60); })()`), 'no empty gaps');
  // Any hair colour there is: a press on the wheel, the arrow keys, and Undo.
  await a.click('Hair', '.creator [role=tab]'); await a.until('!!document.querySelector(".wheel")');
  const wheel = await a.run(`(async () => { const wait = () => new Promise(r => setTimeout(r, 120)), w = document.querySelector('.wheel'), at = (x, y) => { const b = w.getBoundingClientRect(), o = { bubbles: true, clientX: b.left + b.width * x, clientY: b.top + b.height * y, buttons: 1 }; w.dispatchEvent(new PointerEvent('pointerdown', o)); w.dispatchEvent(new PointerEvent('pointerup', o)); }, is = () => w.getAttribute('aria-valuetext'), out = []; document.querySelector('.creator .swatches button').click(); await wait(); at(0.5, 0.01); await wait(); out.push(is()); at(0.5, 0.99); await wait(); out.push(is()); w.dispatchEvent(new KeyboardEvent('keydown', { key: 'ArrowRight', bubbles: true, cancelable: true })); await wait(); out.push(is()); return out; })()`);
  const [red, cyan, next] = wheel.map(c => [1, 3, 5].map(i => parseInt(c.slice(i, i + 2), 16))); assert.ok(red[0] > 180 && red[1] < 40 && red[2] < 40, wheel[0]); assert.ok(cyan[0] < 40 && cyan[1] > 180 && cyan[2] > 180, wheel[1]); assert.ok(next[1] < cyan[1], wheel[2]);
  assert.ok(pressed > 100 && slid >= 10, `pressed ${pressed}, slid ${slid}`);
  for (const start of ['Man', 'Woman', 'Surprise me', 'Surprise me']) { await a.click(start, '.creator button'); await rest(400); if (PICTURES) await a.picture(`${PICTURES}/creator-start-${start.split(' ')[0]}${start === 'Surprise me' ? pressed++ : ''}.png`); }
  // Curvy is one of the bodies under Woman, and changes nothing but the body.
  await a.click('Man', '.creator button'); await rest(200); assert.equal(await a.run('!!document.querySelector(".figure")'), false, 'only under Woman');
  await a.click('Woman', '.creator button'); await a.until('!!document.querySelector(".figure")'); assert.deepEqual(await a.run('[...document.querySelectorAll(".figure button")].map(b => b.textContent + b.getAttribute("aria-pressed"))'), ['Regulartrue', 'Curvyfalse']);
  await a.click('Curvy', '.figure button'); await rest(300); assert.deepEqual(await a.run('[...document.querySelectorAll(".figure button")].map(b => b.getAttribute("aria-pressed"))'), ['false', 'true']);
  await a.click('Undo', '.creator button'); await a.click('Save', '.creator button'); await a.until('!document.querySelector(".creator")', 8000); const mine = await a.run(look);
  await b.until(`(() => { const p = soul.app.state.room.people.find(p => p.id === ${JSON.stringify(a.id)}); return p && JSON.stringify(p.avatar) === ${JSON.stringify(JSON.stringify(mine))}; })()`, 8000);
  await a.run('location.reload()').catch(() => {}); await rest(1500); await a.until('!!window.soul && !!soul.app.state.me', 15000); assert.deepEqual(await a.run(look), mine, 'kept after coming back');
  console.log('pressed', pressed, 'slid', slid); assert.deepEqual([...a.errors, ...b.errors].filter(e => !/creat\w* (a )?WebGL context|WebGL context could not/.test(e)), [], 'only a computer that can’t draw in 3D may say so'); await a.close(); await b.close();
});
