// Makes a model's pictures small enough to send: JPEGs, plus the plain colour of every spot for drawing without a graphics card.
window.shoot = async ({ folder, files, thumb }) => {
  const draw = async (name, size) => { const b = await createImageBitmap(await (await fetch(`/${folder}/${name}`)).blob(), { resizeWidth: size, resizeHeight: size, resizeQuality: 'high', colorSpaceConversion: 'none', premultiplyAlpha: 'none' }), c = new OffscreenCanvas(size, size), g = c.getContext('2d'); g.drawImage(b, 0, 0); return [c, g]; };
  const text = async blob => { const b = new Uint8Array(await blob.arrayBuffer()); let s = ''; for (let i = 0; i < b.length; i += 32768) s += String.fromCharCode(...b.subarray(i, i + 32768)); return btoa(s); };
  const out = {}; for (const [k, { name, size, quality }] of Object.entries(files)) { const [c, g] = await draw(name, size); out[k] = await text(await c.convertToBlob({ type: 'image/jpeg', quality })); if (k === 'colour') { const [, small] = await draw(name, 1024); out.plain = await text(new Blob([small.getImageData(0, 0, 1024, 1024).data])); } void g; }
  void thumb; return out;
};
