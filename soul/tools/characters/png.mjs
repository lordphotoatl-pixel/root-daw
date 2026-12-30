import { deflateSync } from 'node:zlib'; import { writeFileSync } from 'node:fs';
const T = Uint32Array.from({ length: 256 }, (_, n) => { for (let k = 0; k < 8; ++k) n = n & 1 ? 0xedb88320 ^ (n >>> 1) : n >>> 1; return n >>> 0; });
export function png(file, w, h, rgba) { const chunk = (t, d) => { const b = Buffer.alloc(d.length + 12); b.writeUInt32BE(d.length); b.write(t, 4); d.copy(b, 8); let c = ~0; for (let i = 4; i < d.length + 8; ++i) c = T[(c ^ b[i]) & 255] ^ (c >>> 8); b.writeUInt32BE(~c >>> 0, d.length + 8); return b; };
  const I = Buffer.alloc(13); I.writeUInt32BE(w); I.writeUInt32BE(h, 4); I[8] = 8; I[9] = 6; const raw = Buffer.alloc((w * 4 + 1) * h); for (let y = 0; y < h; ++y) Buffer.from(rgba.buffer, rgba.byteOffset + y * w * 4, w * 4).copy(raw, y * (w * 4 + 1) + 1);
  writeFileSync(file, Buffer.concat([Buffer.from([137, 80, 78, 71, 13, 10, 26, 10]), chunk('IHDR', I), chunk('IDAT', deflateSync(raw)), chunk('IEND', Buffer.alloc(0))])); }
