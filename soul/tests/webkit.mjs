// The same as browser.mjs, but in WebKit, which is what draws Soul's own window on a Mac. With SOUL_WEBKIT set, browser.mjs hands over to this.
import { createRequire } from 'node:module';
import { writeFileSync } from 'node:fs';

export async function launch() {
  const { webkit } = createRequire(import.meta.url)('playwright'), browser = await webkit.launch();
  return {
    async page(url, { width = 1360, height = 860, scale = 1 } = {}) {
      const context = await browser.newContext({ viewport: { width, height }, deviceScaleFactor: scale }), inner = await context.newPage(), problems = [];
      
      // WebKit also notes every answer that says no, which Chrome keeps apart from what a page says itself.
      inner.on('pageerror', e => problems.push(e.stack ? `${e.message} ${e.stack}` : String(e))); inner.on('console', m => { if (m.type() === 'error' && !m.text().startsWith('Failed to load resource')) problems.push(m.text()); });
      const did = {
        'Page.navigate': p => inner.goto(p.url, { waitUntil: 'commit' }),
        'Emulation.setDeviceMetricsOverride': p => inner.setViewportSize({ width: p.width, height: p.height }),
        'Input.dispatchMouseEvent': async p => {
          await inner.mouse.move(p.x, p.y);
          if (p.type === 'mousePressed') await inner.mouse.down(); else if (p.type === 'mouseReleased') await inner.mouse.up(); else if (p.type === 'mouseWheel') await inner.mouse.wheel(p.deltaX ?? 0, p.deltaY ?? 0);
        },
        'Input.insertText': p => inner.keyboard.insertText(p.text),
        'Input.dispatchKeyEvent': p => p.type === 'keyUp' ? inner.keyboard.up(p.code) : inner.keyboard.down(p.code),
      };
      const say = (method, params) => { if (!did[method]) throw new Error(`webkit.mjs doesn’t know ${method}`); return did[method](params); };
      const page = { say, get problems() { return problems; }, set problems(list) { problems.splice(0, Infinity, ...list); },
        run: (work, ...args) => inner.evaluate(`(${work})(...${JSON.stringify(args)})`),
        async until(what, work, ...args) { const end = Date.now() + 90000; for (;;) { const v = await page.run(work, ...args).catch(error => { if (Date.now() > end) throw error; }); if (v) return v; if (Date.now() > end) throw new Error(`waited for ${what}; the page says: ${await page.run(() => document.body.innerText.slice(0, 900))}`); await new Promise(done => setTimeout(done, 60)); } },
        async click(words, inside = 'body') {
          const at = await page.until(`a button “${words}”`, async (w, i) => {
            const el = [...document.querySelectorAll(`${i} button`)].find(b => !b.disabled && (b.innerText.trim() === w || b.title === w || b.getAttribute('aria-label') === w)); if (!el) return null; el.scrollIntoView({ block: 'nearest' });
            const spot = () => { const r = el.getBoundingClientRect(); return [r.x, r.y, r.width, r.height].join(); }, was = spot(); await new Promise(done => setTimeout(done, 90)); await new Promise(done => requestAnimationFrame(() => requestAnimationFrame(done)));
            if (!el.isConnected || spot() !== was) return null; const b = el.getBoundingClientRect(), x = b.x + b.width / 2, y = b.y + b.height / 2, top = document.elementFromPoint(x, y); return el === top || el.contains(top) ? { x, y } : null;
          }, words, inside);
          await inner.mouse.click(at.x, at.y);
        },
        key: (type, code) => did['Input.dispatchKeyEvent']({ type, code }),
        async picture(to, type = 'png') { writeFileSync(to, await inner.screenshot({ type, ...(type === 'jpeg' ? { quality: 86 } : {}) })); } };
      await say('Page.navigate', { url });
      return page;
    },
    close: () => browser.close(),
  };
}
