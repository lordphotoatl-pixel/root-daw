// Draws shapes big and gives back which spots they cover. Runs in the browser; marks.mjs uses it.
window.shoot = async ({ jobs }) => {
  const f = new FontFace('Sew', 'url(/fonts/Inter-SemiBold.ttf)'); document.fonts.add(await f.load()); const out = [];
  for (const { w, h, svg, word } of jobs) {
    const c = document.createElement('canvas'); c.width = w; c.height = h; const g = c.getContext('2d', { willReadFrequently: true }); let wide = 1;
    if (svg) { const i = new Image(); i.src = `data:image/svg+xml,${encodeURIComponent(`<svg xmlns="http://www.w3.org/2000/svg" width="${w}" height="${h}" viewBox="-6 -6 112 112" fill="#fff">${svg}</svg>`)}`; await i.decode(); g.drawImage(i, 0, 0); }
    else {
      const { text, fat = 0.1, lean = 0, gap = 0, tall = 1, line = 0 } = word, size = h * 0.86; g.font = `${size}px Sew`; g.letterSpacing = `${gap * size}px`; g.lineJoin = 'round'; g.fillStyle = g.strokeStyle = '#fff';
      const long = g.measureText(text).width - gap * size + fat * size + Math.abs(lean) * size * 0.72, x = Math.min(tall, w * 0.96 / long); wide = long * x / w;
      g.setTransform(x, 0, -lean * x, 1, w / 2 - (long / 2 - fat * size / 2) * x + lean * h * 0.18 * x, 0); const y = h / 2 + size * 0.364; g.lineWidth = fat * size; g.strokeText(text, 0, y); g.fillText(text, 0, y);
      if (line) { g.globalCompositeOperation = 'destination-out'; g.lineWidth = Math.max(0.5, (fat - line) * size); g.strokeText(text, 0, y); g.fillText(text, 0, y); }
    }
    const px = g.getImageData(0, 0, w, h).data; let bits = ''; for (let i = 0; i < w * h; i += 8) { let b = 0; for (let k = 0; k < 8; ++k) if (px[(i + k) * 4] * px[(i + k) * 4 + 3] > 32000) b |= 1 << k; bits += String.fromCharCode(b); } out.push({ bits: btoa(bits), wide });
  }
  return out;
};
