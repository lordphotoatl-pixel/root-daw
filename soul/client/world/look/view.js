// The city outside, slightly out of focus, the way it looks from inside a lit room.
const random = seed => () => { seed = (seed * 16807) % 2147483647; return seed / 2147483647; };
const LIGHT = { // sky from top to horizon, the nearest and farthest buildings, how many windows are lit, how bright
  overcast: [['#1f2b38', '#46586a', '#8c98a0'], '#0f151c', '#4d5c6a', 0.34, 0.95], day: [['#6fa3d2', '#b6d2e6', '#e8eef0'], '#5c6c7a', '#a9bccb', 0, 1], golden: [['#2b3763', '#a9647f', '#ffb877'], '#231a26', '#a26a6a', 0.3, 1],
  night: [['#03050d', '#0a1228', '#25304f'], '#04060b', '#141c30', 0.46, 1], neon: [['#07030f', '#1d0a38', '#5a1f63'], '#07040d', '#2c1440', 0.44, 1], focus: [['#070a12', '#101726', '#28334a'], '#05070c', '#1a2233', 0.26, 0.8] };
export function drawCity(g, w, h, light) {
  const [sky, near, far, lit, bright] = LIGHT[light] ?? LIGHT.night, r = random(4242), small = document.createElement('canvas'), s = small.getContext('2d'), W = small.width = w / 4, H = small.height = h / 4, back = s.createLinearGradient(0, 0, 0, H * 0.9);
  const rgb = c => [1, 3, 5].map(i => parseInt(c.slice(i, i + 2), 16)), a = rgb(near), b = rgb(far), towers = [];
  sky.forEach((c, i) => back.addColorStop(i / 2, c)); s.fillStyle = back; s.fillRect(0, 0, W, H);
  for (let k = 0; k < 40; ++k) { const x = r() * W, y = H * (0.1 + r() * 0.45), size = 30 + r() * 80, c = s.createRadialGradient(x, y, 0, x, y, size), v = r() > 0.5 ? 255 : 0; c.addColorStop(0, `rgba(${v},${v},${v},.045)`); c.addColorStop(1, `rgba(${v},${v},${v},0)`); s.fillStyle = c; s.fillRect(0, 0, W, H); }
  for (let layer = 0; layer < 4; ++layer) { const t = layer / 3; for (let x = -10; x < W;) {
    const bw = (7 + r() * 13) * (0.7 + t * 0.9), tall = H * (0.16 + r() * r() * 0.5 + (1 - t) * 0.14), top = H - tall, m = b.map((v, i) => v + (a[i] - v) * t), g1 = s.createLinearGradient(0, top, 0, H); g1.addColorStop(0, `rgb(${m.map(v => v * 0.94)})`); g1.addColorStop(1, `rgb(${m.map((v, i) => v * 0.6 + b[i] * 0.4)})`);
    s.fillStyle = g1; s.fillRect(x, top, bw, tall); if (r() > 0.6) s.fillRect(x + bw * 0.25, top - 3, bw * 0.5, 3); towers.push([x * 4, top * 4, bw * 4, tall * 4, t]); x += bw + r() * 3; } }
  g.imageSmoothingEnabled = true; g.imageSmoothingQuality = 'high'; g.drawImage(small, 0, 0, w, h);
  g.globalCompositeOperation = 'lighter';
  for (const [x, y, bw, bh, t] of towers) { const style = r(), size = 1.7 + t * 2.4, gx = size * 2.7, gy = size * 3.3, warm = 28 + r() * 16; for (let wy = y + gy; wy < h; wy += gy) { const floor = r(); for (let wx = x + gx; wx < x + bw - gx / 2; wx += gx) { if (r() > lit * (floor > 0.72 ? 1.7 : style > 0.5 ? 0.65 : 0.38)) continue; const c = g.createRadialGradient(wx, wy, 0, wx, wy, size), k = bright * (0.25 + 0.6 * r()) * (0.35 + 0.65 * t), hue = style > 0.86 ? 205 : warm; c.addColorStop(0, `hsla(${hue},75%,${66 + r() * 16}%,${k})`); c.addColorStop(0.62, `hsla(${hue},75%,62%,${k * 0.8})`); c.addColorStop(1, `hsla(${hue},75%,55%,0)`); g.fillStyle = c; g.fillRect(wx - size, wy - size, size * 2, size * 2); } } }
  if (lit) for (let i = 0; i < 90; ++i) { const x = r() * w, y = h * (0.86 + r() * 0.13), size = 4 + r() * 8, hue = [8, 34, 40, 210][Math.floor(r() * 4)], c = g.createRadialGradient(x, y, 0, x, y, size); c.addColorStop(0, `hsla(${hue},90%,66%,.5)`); c.addColorStop(0.75, `hsla(${hue},90%,60%,.36)`); c.addColorStop(1, `hsla(${hue},90%,60%,0)`); g.fillStyle = c; g.fillRect(x - size, y - size, size * 2, size * 2); }
  g.globalCompositeOperation = 'source-over'; const haze = g.createLinearGradient(0, h * 0.35, 0, h); haze.addColorStop(0, 'rgba(0,0,0,0)'); haze.addColorStop(1, `rgba(${b},.28)`); g.fillStyle = haze; g.fillRect(0, 0, w, h);
}
