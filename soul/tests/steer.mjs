// The page in Soul's own window on a Mac, with as much of Playwright's manners as native.test.mjs uses. Soul listens for this only when it was started for a test.
import net from 'node:net';

const wait = ms => new Promise(done => setTimeout(done, ms));
export async function steer(port) {
  let line, rest = '', next = 1;
  for (const end = Date.now() + 40000; !line;) line = await new Promise(done => { const s = net.connect(port, '127.0.0.1', () => done(s)); s.on('error', () => done(null)); }) ?? (Date.now() > end ? (() => { throw new Error('Soul’s window can’t be steered'); })() : (await wait(300), null));
  const asking = []; line.setEncoding('utf8'); line.on('error', () => {}); line.on('close', () => { for (const done of asking.splice(0)) done(''); });
  line.on('data', d => { rest += d; for (let i; (i = rest.indexOf('\n')) >= 0; rest = rest.slice(i + 1)) asking.shift()?.(rest.slice(0, i)); });
  const say = script => new Promise(done => { if (line.destroyed) return done(''); asking.push(done); return line.write(script.replace(/[\r\n]+/g, ' ') + '\n'); });
  /** What a page is asked may take a while, so its answer is put aside there and fetched. */
  const evaluate = async (work, arg) => {
    const id = `${process.pid}.${next++}`;
    const ask = () => say(`(() => { const all = window.steered ??= {}; all[${JSON.stringify(id)}] = ''; const done = v => { all[${JSON.stringify(id)}] = JSON.stringify(v); }; try { Promise.resolve((${asOneLine(work)})(${written(arg)})).then(v => done({ v }), e => done({ e: String(e?.stack ? e.message + ' ' + e.stack : e) })); } catch (e) { done({ e: String(e?.message ?? e) }); } return 'asked'; })()`); await ask();
    for (;;) {
      const said = await say(`(() => { const all = window.steered ?? {}, said = all[${JSON.stringify(id)}] ?? (document.body ? 'lost' : ''); if (said) delete all[${JSON.stringify(id)}]; return said; })()`);
      // A window that is just opening may have been asked while it was still empty, and its page knows nothing of that.
      if (said === 'lost') { await ask(); continue; }
      if (said) { const { v, e } = JSON.parse(said); if (e !== undefined) throw new Error(e); return v; }
      if (line.destroyed) throw new Error('Soul’s window is gone');
      await wait(15);
    }
  };
  const button = (find, arg, what) => ({ first() { return this; }, async click() { for (const end = Date.now() + 15000; ;) { if (await evaluate(find, arg)) return; if (Date.now() > end) throw new Error(`There’s no ${what}: ${await evaluate(() => document.body.innerText.slice(0, 600))}`); await wait(80); } } });
  let tellErrors = () => {};
  const page = {
    evaluate, problems: [], on(what, tell) { if (what === 'pageerror') tellErrors = tell; }, async close() { line.destroy(); },
    /** The button has to be what a mouse would hit there. */
    getByRole: (role, { name }) => button(({ role, name }) => { for (const el of document.querySelectorAll(role === 'button' ? 'button' : `[role=${role}]`)) { if (el.disabled || (el.getAttribute('aria-label') ?? el.innerText).trim() !== name) continue; el.scrollIntoView({ block: 'nearest' }); const b = el.getBoundingClientRect(), top = document.elementFromPoint(b.x + b.width / 2, b.y + b.height / 2); if (top !== el && !el.contains(top)) continue; el.click(); return true; } return false; }, { role, name }, `${role} “${name}”`),
    locator: css => button(css => { const el = document.querySelector(css); if (!el || el.disabled) return false; el.click(); return true; }, css, css),
    keyboard: { down: key => evaluate(k => { document.body.dispatchEvent(new KeyboardEvent('keydown', { key: k, code: `Key${k.toUpperCase()}`, bubbles: true })); }, key), up: key => evaluate(k => { document.body.dispatchEvent(new KeyboardEvent('keyup', { key: k, code: `Key${k.toUpperCase()}`, bubbles: true })); }, key) },
  };
  await evaluate(() => { if (window.wrongs) return; window.wrongs = []; window.addEventListener('error', e => window.wrongs.push(String(e.error?.stack ?? e.message))); window.addEventListener('unhandledrejection', e => window.wrongs.push(String(e.reason?.stack ?? e.reason))); });
  const watching = setInterval(() => { if (line.destroyed) return clearInterval(watching); return evaluate(() => window.wrongs.splice(0)).then(all => { for (const stack of all) tellErrors({ stack }); }, () => {}); }, 1000); watching.unref();
  return page;
}
/** Comments that end with the line would swallow what follows once it's all on one. */
function asOneLine(work) { return String(work).split('\n').map(l => l.replace(/(^|\s)\/\/ .*$/, '')).join(' '); }
/** JSON would turn what isn't there into null, which Playwright doesn't. */
function written(v) { return v === undefined ? 'undefined' : Array.isArray(v) ? `[${v.map(written).join(',')}]` : JSON.stringify(v); }
