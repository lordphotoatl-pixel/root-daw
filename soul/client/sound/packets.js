// How music travels between two people: 20 ms at a time, each piece saying where in the song it belongs.
const HEAD = 40, OPUS = 1, PLAIN = 2;
/** at: the sender's sample count at 48 kHz. seconds, beats, bpm, playing: where the song was as the piece began. */
export function pack({ kind, at, seconds, beats, bpm, playing, body }) {
  const out = new Uint8Array(HEAD + body.byteLength), v = new DataView(out.buffer);
  v.setUint8(0, kind); v.setUint8(1, playing ? 1 : 0); v.setFloat32(4, bpm); v.setFloat64(8, at); v.setFloat64(16, seconds); v.setFloat64(24, beats);
  out.set(new Uint8Array(body.buffer ?? body, body.byteOffset ?? 0, body.byteLength), HEAD);
  return out;
}
export function unpack(buffer) {
  if (!(buffer instanceof ArrayBuffer) || buffer.byteLength <= HEAD || buffer.byteLength > 12000) return null;
  const v = new DataView(buffer), kind = v.getUint8(0), p = { kind, playing: v.getUint8(1) === 1, bpm: v.getFloat32(4), at: v.getFloat64(8), seconds: v.getFloat64(16), beats: v.getFloat64(24), body: new Uint8Array(buffer, HEAD) };
  return (kind === OPUS || (kind === PLAIN && p.body.byteLength % 6 === 0)) && Number.isSafeInteger(p.at) && p.at >= 0 && Number.isFinite(p.seconds) && Number.isFinite(p.beats) && Number.isFinite(p.bpm) ? p : null;
}
/** 24 bits a sample, and back. */
export function toPlain(sound) { const out = new Uint8Array(sound.length * 3); for (let i = 0; i < sound.length; ++i) { const n = Math.round(Math.max(-1, Math.min(1, sound[i])) * 8388607); out[i * 3] = n & 255; out[i * 3 + 1] = (n >> 8) & 255; out[i * 3 + 2] = (n >> 16) & 255; } return out; }
export function fromPlain(bytes) { const out = new Float32Array(bytes.length / 3); for (let i = 0; i < out.length; ++i) out[i] = ((bytes[i * 3] | (bytes[i * 3 + 1] << 8) | (bytes[i * 3 + 2] << 16)) << 8 >> 8) / 8388607; return out; }
export const KIND = { opus: OPUS, plain: PLAIN };
