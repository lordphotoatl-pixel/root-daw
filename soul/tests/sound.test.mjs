// The arithmetic behind music and takes, without a browser.
import test from 'node:test';
import assert from 'node:assert/strict';
import { PlayBuffer, RATE } from '../client/sound/playbuffer.js';
import { pack, unpack, toPlain, fromPlain, KIND } from '../client/sound/packets.js';
import { wavFile, SongClock, findDelay, sweep } from '../client/sound/take.js';

const tone = k => 0.5 * Math.sin(k * 0.05);
const piece = (at, n = 960) => Float32Array.from({ length: n * 2 }, (_, i) => tone(at + (i >> 1)));
/** Sends 20 ms pieces in the order and at the times `arrive` says, and collects what plays. */
function play({ seconds, delay = 0.12, arrive = at => at, lost = () => false, clock = 1 }) {
  const b = new PlayBuffer(delay), out = [], firsts = [], queue = [];
  for (let at = 0; at < seconds * RATE; at += 960) if (!lost(at / 960)) queue.push({ at, when: arrive(at) + 960 });
  queue.sort((x, y) => x.when - y.when);
  const l = new Float32Array(128), r = new Float32Array(128);
  for (let now = 0; now < seconds * RATE; now += 128) { while (queue.length && queue[0].when <= now * clock) { const { at } = queue.shift(); b.put(at, piece(at)); } firsts.push(b.take(l, r)); out.push(...l); }
  return { b, out, firsts };
}

test('steady music comes out sample for sample, just later', () => {
  const { out, firsts, b } = play({ seconds: 3 });
  const from = 60000, k = firsts[Math.floor(from / 128)] - Math.floor(from / 128) * 128;
  for (let i = from; i < 140000; ++i) assert.ok(Math.abs(out[i] - tone(i + k)) < 1e-6, `sample ${i}`);
  assert.equal(b.gaps, 0);
});
test('pieces that arrive late or out of order make no gap if they fit in the wait', () => {
  let n = 0; const { b } = play({ seconds: 4, arrive: at => at + (++n % 7 === 0 ? 4000 : n % 3 * 500) });
  assert.equal(b.gaps, 0);
});
test('lost pieces make a short fade, never a click, and the song stays in place', () => {
  const { out, b, firsts } = play({ seconds: 4, lost: n => n === 90 || n === 91 });
  assert.equal(b.gaps, 1);
  let step = 0; for (let i = 30000; i < out.length; ++i) step = Math.max(step, Math.abs(out[i] - out[i - 1]));
  assert.ok(step < 0.04, `the biggest step is ${step}`);
  const last = firsts.length - 200, k = firsts[last] - last * 128;
  assert.ok(Math.abs(out[last * 128 + 50] - tone(last * 128 + 50 + k)) < 1e-4);
});
test('two computers whose clocks differ stay together for minutes', () => {
  for (const clock of [1.0002, 0.9998]) { const { b } = play({ seconds: 90, clock }); assert.equal(b.gaps, 0); assert.ok(b.held > 0.08 && b.held < 0.19, `holds ${b.held}`); }
});
test('after running dry it waits longer before going on', () => {
  const { b } = play({ seconds: 4, arrive: at => at + (at > 60000 && at < 90000 ? 14000 : 0) });
  assert.ok(b.target > 0.12 * RATE && b.target < RATE / 2);
});
test('packets carry sound and place exactly, and nonsense is turned away', () => {
  const sound = piece(1000), p = unpack(pack({ kind: KIND.plain, at: 123456789012, seconds: 61.5, beats: 123, bpm: 120.5, playing: true, body: toPlain(sound) }).buffer);
  assert.deepEqual([p.at, p.seconds, p.beats, p.bpm, p.playing], [123456789012, 61.5, 123, 120.5, true]);
  const back = fromPlain(p.body); for (let i = 0; i < back.length; ++i) assert.ok(Math.abs(back[i] - sound[i]) < 1.3e-7);
  assert.equal(unpack(new ArrayBuffer(10)), null); assert.equal(unpack(new ArrayBuffer(200000)), null); assert.equal(unpack('hello'), null);
  const odd = pack({ kind: KIND.plain, at: NaN, seconds: 0, beats: 0, bpm: 0, playing: true, body: toPlain(sound) }); assert.equal(unpack(odd.buffer), null);
  assert.equal(unpack(pack({ kind: 7, at: 0, seconds: 0, beats: 0, bpm: 0, playing: true, body: new Uint8Array(6) }).buffer), null);
});
test('takes are WAV files stamped with their place in the song', () => {
  const file = wavFile([Float32Array.of(0, 0.5, -0.5), Float32Array.of(1)], 1, { startSeconds: 2.5, description: 'tone take 1' }), v = new DataView(file.buffer), word = at => String.fromCharCode(...file.slice(at, at + 4));
  assert.equal(word(0), 'RIFF'); assert.equal(v.getUint32(4, true), file.length - 8); assert.equal(word(12), 'bext'); assert.equal(v.getUint32(20 + 338, true), 120000);
  const fmt = 20 + 602; assert.equal(word(fmt), 'fmt '); assert.equal(v.getUint32(fmt + 12, true), 48000); assert.equal(v.getUint16(fmt + 22, true), 24);
  assert.equal(word(fmt + 24), 'data'); assert.equal(v.getUint32(fmt + 28, true), 12); assert.equal(file.length, fmt + 32 + 12);
});
test('the song clock ties a moment here to a moment of the song', () => {
  const c = new SongClock(); for (let at = 0; at < 96000; at += 960) c.packet(at, 10 + at / RATE, 20 + at / RATE * 2, 120, true);
  c.played(500000, 24000); const s = c.songAt(500480);
  assert.ok(Math.abs(s.seconds - 10.51) < 1e-9 && Math.abs(s.beats - 21.02) < 1e-9);
  assert.equal(c.songAt(900000), null);
  const stopped = new SongClock(); stopped.packet(0, 5, 0, 120, false); stopped.played(0, 0); assert.equal(stopped.songAt(10), null);
});
test('a sweep is found again in noise, and isn’t found where there’s none', () => {
  const s = sweep(), heard = Float32Array.from({ length: 30000 }, () => (Math.random() - 0.5) * 0.02); for (let i = 0; i < s.length; ++i) heard[7321 + i] += s[i] * 0.1;
  assert.ok(Math.abs(findDelay(s, heard, 24000) - 7321) <= 1); assert.equal(findDelay(s, heard.subarray(12000), 15000), null);
});

test('a recording stopped before the microphone has opened lets go of it again', async () => {
  const { Recorder } = await import('../client/sound/recorder.js'), recorder = new Recorder({ setSteady() {} }); let opened, closed = 0;
  recorder.open = () => new Promise(done => { opened = () => done({ close: () => ++closed, tap: { port: {} }, track: { getSettings: () => ({}) } }); }); recorder.ownDelay = 0;
  const starting = recorder.start({}); assert.equal(await recorder.stop({ name: 'a', by: 'b' }), null); opened(); await starting; assert.equal(closed, 1); assert.equal(recorder.now, null);
});

test('the first sound waits until pieces come in steadily, and a pause before that makes no gap', () => {
  const b = new PlayBuffer(0.18, 0.9), left = new Float32Array(128), right = new Float32Array(128); let first = null, sent = 0;
  // Pieces of 20 ms, except that nothing arrives for 400 ms right at the start, and again for 160 ms a little later, and then it all comes at once.
  for (let now = 0; now < RATE * 5; now += 128) {
    const ms = now / 48, held = ms < 400 || (ms > 550 && ms < 710); while (!held && sent * 960 <= now) { b.put(sent * 960, new Float32Array(1920).fill(0.5)); ++sent; }
    if (b.take(left, right) !== null) first ??= ms;
  }
  assert.equal(b.gaps, 0); assert.ok(first > 1200 && first < 1500, `${first} ms`); assert.ok(b.held > 0.15 && b.held < 0.23, `${b.held} s`);
});
