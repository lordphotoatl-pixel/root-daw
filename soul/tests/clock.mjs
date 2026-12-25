// How steadily the sound's clock runs, beside the wall's: node tests/clock.mjs, with SOUL_WEBKIT for WebKit.
import path from 'node:path';
import { mkdtempSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { fileURLToPath } from 'node:url';
import { createSoul } from '../server/app.mjs';
import { launch } from './browser.mjs';
import { beat, wav } from './beats.mjs';

const dist = path.join(path.dirname(fileURLToPath(import.meta.url)), '..', 'dist'), soul = await createSoul({ folder: mkdtempSync(path.join(tmpdir(), 'soul-clock-')), client: dist }), server = `http://127.0.0.1:${await soul.listen(0, '127.0.0.1')}`, browser = await launch();
const come = async (name, size) => {
  const page = await browser.page(`${server}?test`, size); await page.until('the page', () => window.soul?.core.state?.stage && soul.core.state.stage !== 'start');
  await page.run(async (url, who) => { const { core } = soul; await core.do('server', { url }); await core.do('signup', { name: who, password: 'password1', role: 'DJ' }); await core.do('settings', { quality: 'low' }); soul.app.ui.insists = true; soul.app.enter('club'); }, server, name);
  await page.until('the club', () => soul.app.world?.room?.kind === 'club'); await page.run(() => soul.core.mixer.wake()); return page;
};
const page = await come('tone', { scale: 2 });
await page.run(() => Object.assign(soul.app.world.at, { x: 0, z: -5.1 })); await page.until('the turntables', () => soul.app.ui.near?.thing === 'turntable'); await page.run(() => soul.app.through(soul.app.ui.near)); await page.until('mine', () => soul.core.booth.mine);
await page.run(async b64 => { await soul.app.dj.add([new File([Uint8Array.from(atob(b64), c => c.charCodeAt(0))], 'A.wav')]); }, wav(beat(92, 60, 0.3)).toString('base64')); await page.until('on the deck', () => soul.core.state.booth.shapes[0]);
for (const many of [1, 3]) for (const picture of [false, true]) {
  if (many === 3 && !picture) { await come('guest', { width: 760, height: 700 }); await come('Vi', { width: 1000, height: 700 }); }
  const view = `${many} here${picture ? ', and a picture taken after 1.5 s' : ''}`; await new Promise(done => setTimeout(done, 1500)); await page.run(() => soul.core.booth.move(0, { playing: true, pos: 0, jump: true }));
  const seen = picture && new Promise(done => setTimeout(done, 1500)).then(() => page.picture(path.join(tmpdir(), 'clock.png')));
  const got = await page.run(async () => {
    const c = soul.core.mixer.context, { booth } = soul.core, out = [], port = booth.parts.decks[0].node.port, old = port.onmessage; let came = 0, last = performance.now(), gap = 0, frames = 0, on = true; port.onmessage = e => { old(e); const n = performance.now(); gap = Math.max(gap, n - last); last = n; ++came; };
    const count = () => { ++frames; if (on) requestAnimationFrame(count); }; count(); const t0 = performance.now(), c0 = c.currentTime;
    for (let i = 0; i < 28; ++i) { await new Promise(done => setTimeout(done, 250)); const wall = (performance.now() - t0) / 1000; out.push([wall, c.currentTime - c0 - wall, booth.at[0].pos - booth.placed(0), Math.round(gap), came].map(v => Math.round(v * 1000) / 1000).join(' ')); gap = 0; }
    on = false; port.onmessage = old; return { state: c.state, rate: c.sampleRate, base: c.baseLatency, output: c.outputLatency, frames, out };
  });
  await seen; console.log(`== ${view}`, JSON.stringify({ ...got, out: undefined })); console.log('wall, clock minus wall, heard minus due, longest wait for news ms, news\n' + got.out.join('\n'));
}
await browser.close(); await soul.close(); process.exit(0);
