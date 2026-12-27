// Two real pages, a real server, and real sound going between them.
import test, { before, after } from 'node:test';
import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { createSoul } from '../server/app.mjs';
import { Companion, song } from './companion.mjs';

const { chromium } = createRequire(import.meta.url)('playwright');
const dist = path.join(path.dirname(fileURLToPath(import.meta.url)), '..', 'dist'), folder = mkdtempSync(path.join(tmpdir(), 'soul-session-'));
let soul, server, browser, app, a, b;
const until = async (what, page, test_, arg, ms = 15000) => {
  for (const end = Date.now() + ms; ;) { const v = await page.evaluate(test_, arg); if (v) return v; if (Date.now() > end) throw new Error(`${what} didn’t happen.${(await Promise.all([a, b].filter(Boolean).map(async p => `${await tellLines(p)}\n  warned: ${p.warned.slice(-6).join(' / ')}`))).join('')}`); await wait(60); }
};
/** What the lines between people look like from this page, for when something doesn't happen. */
const tellLines = page => page.evaluate(async () => {
  const { state, mesh, mixer } = soul.core, lines = [];
  for (const l of mesh.lines.values()) {
    const says = []; (await l.pc.getStats()).forEach(s => { if (['outbound-rtp', 'inbound-rtp', 'media-source'].includes(s.type)) says.push(Object.fromEntries(['type', 'kind', 'frames', 'framesEncoded', 'framesDecoded', 'packetsSent', 'packetsReceived', 'packetsLost', 'audioLevel', 'active'].filter(k => k in s).map(k => [k, s[k]]))); });
    lines.push({ first: l.polite, state: l.pc.connectionState, ice: l.pc.iceConnectionState, gathering: l.pc.iceGatheringState, signals: l.pc.signalingState, music: l.music.readyState, knows: !!l.theirs, waiting: l.waiting.length, age: Math.round(performance.now() - l.opened), mic: l.mic && { on: l.mic.enabled, state: l.mic.readyState }, heard: !!mixer.people.get(l.id)?.voice, says });
  }
  return `\n${state.me?.name}: ${JSON.stringify({ stage: state.stage, online: state.online, sound: mixer.context?.state, mic: { on: state.mic.on, talking: state.mic.talking }, status: state.status, screen: state.screen, people: state.room?.people.map(p => [p.name, p.media, p.zone, p.x, p.z]), levels: soul.app.levels, lines })}`;
});
const wait = ms => new Promise(done => setTimeout(done, ms));
async function open(url, name) {
  const context = await browser.newContext({ permissions: ['microphone'], viewport: { width: 1200, height: 760 } }), page = await context.newPage();
  page.problems = []; page.warned = []; page.on('console', m => m.type() === 'warning' && page.warned.push(m.text())); page.on('pageerror', e => page.problems.push(e.stack)); page.on('console', m => { if (m.type() === 'error' && !/status of 4/.test(m.text())) page.problems.push(`${name}: ${m.text()}`); });
  // SOUL_OWN_OPUS: these people's pages use Soul's own Opus, as on Macs whose pages have none.
  if (process.env.SOUL_OWN_OPUS?.split(',').includes(name)) await page.addInitScript(() => { delete globalThis.AudioDecoder; delete globalThis.AudioEncoder; });
  await page.goto(url); await until('starting', page, () => window.soul?.core.state?.stage && soul.core.state.stage !== 'start'); await page.evaluate(() => { soul.app.ui.view = 'plan'; });
  return page;
}
const run = (page, name, args) => page.evaluate(([n, x]) => soul.core.do(n, x).then(v => v ?? null), [name, args]);
/** Where in the song this sound is: gives the offset, in samples, from where it's said to be. */
function placeOf(sound, claimed, reach = 4000) {
  const n = 6000, start = Math.floor(sound.length / 2), piece = sound.subarray(start, start + n), wide = song(claimed + start - reach, n + reach * 2); let best = 0, at = null, own = 0;
  // Every third sample, the same ones on both sides: otherwise even a perfect copy measures anywhere from 0.983 to 1.02.
  for (let i = 0; i < n; i += 3) own += piece[i] ** 2;
  for (let lag = 0; lag <= reach * 2; ++lag) { let sum = 0, e = 0; for (let i = 0; i < n; i += 3) { sum += piece[i] * wide[lag + i]; e += wide[lag + i] ** 2; } const m = sum / Math.sqrt(own * e + 1e-12); if (m > best) { best = m; at = lag; } }
  return { off: at - reach, match: best };
}
function readWav(bytes) { const v = new DataView(bytes.buffer, bytes.byteOffset, bytes.length); let at = 12, channels = 1, stamp = 0; for (;;) { const id = String.fromCharCode(...bytes.subarray(at, at + 4)), size = v.getUint32(at + 4, true); if (id === 'fmt ') channels = v.getUint16(at + 10, true); if (id === 'bext') stamp = v.getUint32(at + 8 + 338, true); if (id === 'data') { const n = size / 3 / channels, out = new Float32Array(n); for (let i = 0; i < n; ++i) { const p = at + 8 + i * 3 * channels; out[i] = ((bytes[p] | (bytes[p + 1] << 8) | (bytes[p + 2] << 16)) << 8 >> 8) / 8388608; } return { sound: out, stamp, channels }; } at += 8 + size + (size & 1); } }

before(async () => {
  soul = await createSoul({ folder, client: dist }); server = `http://127.0.0.1:${await soul.listen(0, '127.0.0.1')}`;
  browser = await chromium.launch({ ...(process.env.SOUL_BROWSER ? { channel: process.env.SOUL_BROWSER } : {}), args: ['--enable-unsafe-swiftshader', '--use-fake-device-for-media-stream', '--use-fake-ui-for-media-stream', '--autoplay-policy=no-user-gesture-required', '--disable-features=WebRtcHideLocalIpsWithMdns'] });
  app = new Companion(dist); a = await open(await app.start() + '?test', 'A');
});
after(async () => { app?.close(); await browser?.close(); await soul?.close(); rmSync(folder, { recursive: true, force: true }); });

test('someone signs up in the app and lands in their own studio', async () => {
  assert.equal(await run(a, 'server', { url: server }), server);
  const { home } = await run(a, 'signup', { name: 'tone', password: 'password1', role: 'Engineer' });
  await run(a, 'enter', { studio: home });
  await until('entering', a, () => soul.core.state.room?.people.length === 1 && soul.core.state.desk);
  assert.equal(app.settings.settings.server, server); assert.ok(app.settings.token); assert.equal(app.now.room, 'tone’s Studio');
});
test('a guest comes in from a plain browser with a link, and the two are connected directly', async () => {
  const { code } = await run(a, 'desk', { method: 'POST', where: '/invites', body: { role: 'artist' } });
  b = await open(`${server}/?test#join=${code}`, 'B');
  await b.fill('input[autocomplete=username]', 'Ana'); await b.click('button.main');
  for (const page of [a, b]) await until('a line', page, () => [...soul.core.mesh.lines.values()].some(l => l.pc.connectionState === 'connected' && l.music.readyState === 'open'));
});
test('nobody is heard until they turn the microphone on and talk', async () => {
  const heard = () => a.evaluate(() => Math.max(0, ...Object.entries(soul.app.levels).filter(([id]) => id !== soul.core.state.me.id).map(([, l]) => l.voice)));
  await wait(500); assert.ok(await heard() < 0.001, 'before the microphone is on');
  // Both pages are one browser, so what one plays would be taken out of the other's microphone as an echo, and the test microphone's beeps as noise.
  await b.evaluate(() => { const real = navigator.mediaDevices.getUserMedia.bind(navigator.mediaDevices); navigator.mediaDevices.getUserMedia = () => real({ audio: { echoCancellation: false, noiseSuppression: false, autoGainControl: false } }); });
  await run(b, 'mic', { on: true }); await wait(900); assert.ok(await heard() < 0.001, 'with the microphone on but not talking');
  await run(b, 'talk', { on: true }); await until('hearing them', a, () => Object.entries(soul.app.levels).some(([id, l]) => id !== soul.core.state.me.id && l.voice > 0.02));
  await until('their mouth moving', a, () => [...soul.app.world?.mouths ?? []].some(([id, m]) => id !== soul.core.state.me.id && m.some(v => v > 0.15)));
  // Letting go cuts the microphone off here at once. What was already on its way may still be heard for a moment on a busy computer, and then nothing for longer than the test microphone's beeps are apart.
  const cut = async why => { assert.deepEqual(await b.evaluate(() => [...soul.core.mesh.lines.values()].map(l => l.mic.enabled)), [false], why); let quiet = 0; for (const end = Date.now() + 5000; quiet < 1500; ) { assert.ok(Date.now() < end, why); await wait(50); quiet = await heard() < 0.001 ? quiet + 50 : 0; } };
  await run(b, 'talk', { on: false }); await cut('after letting go');
  await run(b, 'status', { status: 'Do not disturb' }); await run(b, 'talk', { on: true }); await cut('while not to be disturbed'); await run(b, 'status', { status: 'Available' });
  await run(b, 'mic', { on: false });
  assert.equal(await b.evaluate(() => soul.core.micStream), null);
});
/** The guest's microphone hears exactly what their headphones play, as a perfectly tight singer would. */
const singAlong = () => b.evaluate(async () => { const m = soul.core.mixer, c = m.context, to = window.singer = c.createMediaStreamDestination(); m.out.connect(to); navigator.mediaDevices.getUserMedia = async () => new MediaStream([to.stream.getAudioTracks()[0].clone()]);
  // This browser adds 12 to 21 ms to such a stream, different every time one is opened. The recorder can't know which, so here it keeps the one it measured with.
  const r = soul.core.recorder, first = r.open.bind(r); let kept; r.open = async device => { kept ??= await first(device); return { ...kept, close: () => { kept.tap.port.onmessage = null; } }; }; });
for (const [quality, least] of [['full', 0.99], ['high', 0.97]]) test(`DAW sound arrives (${quality}), and a take made to it lands on its place in the song`, async () => {
  await run(a, 'settings', { musicQuality: quality }); app.play(30); await run(a, 'sendDaw', { source: 1 });
  await until('hearing the song', b, () => Object.values(soul.app.levels).some(l => l.music > 0.02));
  if (quality === 'full') { await run(a, 'stopMusic'); await wait(300); await singAlong(); const late = await run(b, 'measure'); console.log(`  this browser hears itself ${(late * 1000).toFixed(1)} ms late`); await run(a, 'sendDaw', { source: 1 }); }
  // Gaps are counted while the take is made. Fetching it and finding its place keeps this computer busy enough to cause one of its own.
  const gaps = () => b.evaluate(() => Math.max(...Object.values(soul.app.levels).map(l => l.gaps ?? 0)));
  await wait(900); const before = await gaps(); await run(b, 'record', { on: true }); await wait(2500); await run(b, 'record', { on: false }); assert.equal(await gaps() - before, 0, 'no gaps in the take');
  const take = await until('the take', a, n => { const t = soul.core.state.desk?.files.filter(f => f.kind === 'take') ?? []; return t.length === n && t[0]; }, quality === 'full' ? 1 : 2);
  assert.ok(take.meta.startSeconds > 30 && take.meta.startSeconds < 45, `starts at ${take.meta.startSeconds}`); assert.equal(take.meta.bpm, 120); assert.ok(Math.abs(take.meta.startBeats - take.meta.startSeconds * 2) < 0.001);
  const bytes = await a.evaluate(async id => { const f = soul.core.state.desk.files.find(x => x.id === id), blob = await soul.app.fetchFile(f), all = new Uint8Array(await blob.arrayBuffer()); let s = ''; for (let i = 0; i < all.length; i += 30000) s += String.fromCharCode(...all.subarray(i, i + 30000)); return btoa(s); }, take.id);
  const wav = readWav(new Uint8Array(Buffer.from(bytes, 'base64'))), place = placeOf(wav.sound, wav.stamp);
  console.log(`  ${quality}: ${place.off} samples off its place, match ${place.match.toFixed(4)}`);
  assert.ok(place.match > least, `match ${place.match}`); assert.ok(Math.abs(place.off) <= 48, `it’s ${place.off} samples from where it says`);
});
test('stopping stops at once, for the DAW and for everyone listening', async () => {
  await run(a, 'stopMusic'); assert.equal(await a.evaluate(() => soul.core.state.music.kind), null);
  await until('silence', b, () => Object.values(soul.app.levels).every(l => !l.music), null, 1500); await wait(100); assert.equal(app.source, 0);
});
test('when the plugin goes away, sending ends by itself', async () => { await run(a, 'sendDaw', { source: 1 }); app.sources = []; app.tellSources(); await until('stopping', a, () => soul.core.state.music.kind === null); app.sources = [{ id: 1, name: 'Mix bus', host: 'Test DAW', mode: 'send', send: false }]; app.source = 0; app.tellSources(); });
test('the DAW gets everyone else’s sound back when a plugin asks for it', async () => {
  app.returning = true; app.tellSources(); await b.evaluate(() => { delete navigator.mediaDevices.getUserMedia; }); await run(b, 'mic', { on: true }); await run(b, 'talk', { on: true });
  const end = Date.now() + 6000; app.back = []; while (Date.now() < end && !app.back.some(s => s.some(v => Math.abs(v) > 0.05))) await wait(100);
  assert.ok(app.back.some(s => s.some(v => Math.abs(v) > 0.05))); assert.equal(app.back[0].length, 1920); app.returning = false; app.tellSources(); await wait(200); app.back = []; await wait(300); assert.equal(app.back.length, 0); await run(b, 'mic', { on: false });
});
test('following the leader’s transport', async () => {
  app.play(10); await run(a, 'sendDaw', { source: 1 }); await wait(400); await run(a, 'leadSong', { on: true });
  const at = await until('a transport', b, () => soul.core.state.room.transport && soul.app.songNow()); assert.ok(at.playing && at.seconds > 10 && at.seconds < 13 && Math.abs(at.beats - at.seconds * 2) < 0.01, JSON.stringify(at)); await run(a, 'stopMusic'); await until('the end of it', b, () => !soul.core.state.room.transport); app.stop();
});
test('a shared screen shows up at the other side', async () => {
  // Frames made by hand: a canvas that isn't on the page gives none on some computers.
  await a.evaluate(() => { const c = new OffscreenCanvas(640, 360), g = c.getContext('2d'); navigator.mediaDevices.getDisplayMedia = async () => { const track = new MediaStreamTrackGenerator({ kind: 'video' }), out = track.writable.getWriter(), draw = setInterval(() => { if (track.readyState !== 'live') return clearInterval(draw); g.fillStyle = '#d93848'; g.fillRect(0, 0, 640, 360); g.fillStyle = '#fff'; g.fillRect(Date.now() / 10 % 600, 100, 40, 40); return out.write(new VideoFrame(c, { timestamp: performance.now() * 1000 })).catch(() => {}); }, 60); return new MediaStream([track]); }; });
  await run(a, 'shareScreen'); await until('a picture', b, () => { const v = document.querySelector('.viewer video'); return v?.videoWidth > 100; });
  assert.ok(await b.evaluate(() => { const v = document.querySelector('.viewer video'), c = document.createElement('canvas'); c.width = c.height = 1; c.getContext('2d').drawImage(v, 5, 5, 1, 1, 0, 0, 1, 1); const [r, g] = c.getContext('2d').getImageData(0, 0, 1, 1).data; return r > 150 && g < 110; }));
  await run(a, 'stopScreen'); await until('it going away', b, () => !document.querySelector('.viewer'));
});
test('the plugin’s own view drives the same session', async () => {
  const v = await open(`${app.url}?view&test`, 'V'); await until('the session', v, () => soul.core.state.room?.people.length === 2);
  await run(v, 'chat', { text: 'from the plugin' }); await until('the message', b, () => soul.core.state.chat.some(m => m.text === 'from the plugin' && m.name === 'tone'));
  const wrong = await v.evaluate(() => soul.core.do('playFile', { id: 'nope', name: 'x' }).then(() => null, e => e.message)); assert.ok(wrong); assert.equal(await a.evaluate(() => soul.core.state.room.people.length), 2);
  assert.deepEqual(v.problems, []); await v.context().close();
});
test('after the server restarts, everyone finds each other again and a take made meanwhile arrives', async () => {
  const port = Number(server.split(':').at(-1)); await soul.close(); await until('noticing', b, () => !soul.core.state.online);
  await run(b, 'record', { on: true }); await wait(700); await run(b, 'record', { on: false }); await until('keeping it', b, () => soul.core.state.takes.some(t => t.state === 'waiting'));
  const had = 2; soul = await createSoul({ folder, client: dist }); await soul.listen(port, '127.0.0.1');
  for (const page of [a, b]) await until('coming back', page, () => soul.core.state.online && soul.core.state.room?.people.length === 2, null, 25000);
  await until('the kept take', a, n => soul.core.state.desk?.files.filter(f => f.kind === 'take').length === n, had + 1); await until('a line', a, () => [...soul.core.mesh.lines.values()].some(l => l.pc.connectionState === 'connected'));
});
test('a voice that arrives before the sound has started is heard once it has', async () => {
  const got = await a.evaluate(async () => {
    const was = soul.core.mixer, m = new was.constructor(was.worklet), c = new AudioContext(), tone = c.createOscillator(), to = c.createMediaStreamDestination(), real = AudioWorklet.prototype.addModule; tone.connect(to); tone.start();
    AudioWorklet.prototype.addModule = async function (...x) { await new Promise(done => setTimeout(done, 400)); return real.apply(this, x); };
    try { m.voice('early', to.stream.getAudioTracks()[0]); m.voice('gone', to.stream.getAudioTracks()[0]); m.forget('gone'); await m.wake(); m.out.gain.value = 0; await new Promise(done => setTimeout(done, 1500)); const l = m.levels(); return { early: l.early.voice, gone: l.gone ?? null }; } finally { AudioWorklet.prototype.addModule = real; m.forget('early'); await m.context.close(); await c.close(); }
  }); assert.ok(got.early > 0.05, JSON.stringify(got)); assert.equal(got.gone, null);
});
test('turning someone into a listener stops their music, and taking them out ends everything', async () => {
  await b.evaluate(() => { const c = soul.core.mixer.context, sound = c.createBuffer(1, 48000 * 20, 48000), d = sound.getChannelData(0); for (let i = 0; i < d.length; ++i) d[i] = Math.sin(i * 0.05) * 0.3; c.decodeAudioData = async () => sound; return soul.core.do('playFile', { name: 'beat.wav', blob: new Blob(['x']) }); });
  await until('their music', a, () => Object.values(soul.app.levels).some(l => l.music > 0.1)); const id = await b.evaluate(() => soul.core.state.me.id);
  await run(a, 'desk', { method: 'PUT', where: `/members/${id}`, body: { role: 'listener' } }); await until('stopping', b, () => soul.core.state.music.kind === null && soul.core.state.room.studio.role === 'listener'); await until('silence', a, () => Object.values(soul.app.levels).every(l => !l.music));
  await run(b, 'mic', { on: true }); await run(a, 'kick', { id }); await until('being out', b, () => !soul.core.state.room && !soul.core.state.mic.on && soul.core.mesh.lines.size === 0 && soul.core.micStream === null);
});
test('neither page had an error', () => assert.deepEqual([...a.problems, ...b.problems].filter(p => !/WebSocket connection|ERR_CONNECTION_REFUSED/.test(p)), []));
