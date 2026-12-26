/** What is wrong with what's on the screen now, in words. Runs in the page. What's .unseen is there for the keyboard and for screen readers: the cards themselves lie on the 3D table. */
export const look = () => {
  const wrong = [], W = innerWidth, words = el => (el.getAttribute('aria-label') || el.innerText || el.title || el.placeholder || el.className?.baseVal || el.className || el.tagName).trim().replace(/\s+/g, ' ').slice(0, 50), top = document.querySelector('.sheet .panel') ?? document.body;
  if (document.documentElement.scrollWidth > W + 1) wrong.push(`the page is ${document.documentElement.scrollWidth} wide in a window of ${W}`);
  const text = top.innerText; for (const odd of ['undefined', 'NaN', '[object', 'Infinity', 'Invalid Date']) if (text.includes(odd)) wrong.push(`it says ${odd}: …${text.slice(Math.max(0, text.indexOf(odd) - 40), text.indexOf(odd) + 30).replace(/\s+/g, ' ')}…`);
  if (/(^|\n)\s*(null|false|true)\s*(\n|$)/.test(text)) wrong.push('it says null, true or false');
  const seen = el => { const b = el.getBoundingClientRect(); return b.width && b.height && getComputedStyle(el).visibility !== 'hidden' ? b : null; };
  /** How far something can be scrolled into view, so only what nobody can reach counts. */
  const reach = (el, side) => { for (let p = el.parentElement; p; p = p.parentElement) if (/auto|scroll/.test(getComputedStyle(p)[side === 'x' ? 'overflowX' : 'overflowY'])) return true; return false; };
  for (const el of top.querySelectorAll('button, input, select, textarea, a[href]')) {
    const b = seen(el); if (!b || el.closest('[inert], .own, .unseen')) continue; const name = `${el.tagName.toLowerCase()} “${words(el)}”`;
    if (!(el.innerText?.trim() || el.title || el.getAttribute('aria-label') || el.labels?.length || el.placeholder)) wrong.push(`${name} has no name`);
    if (el.type !== 'checkbox' && el.type !== 'radio' && (b.width < (el.closest('.piano') ? 11 : 16) || b.height < 11)) wrong.push(`${name} is only ${Math.round(b.width)} by ${Math.round(b.height)}`);
    if ((b.right > W + 1 || b.left < -1) && !reach(el, 'x')) wrong.push(`${name} sticks out of the window`);
    if ((b.bottom > innerHeight + 1 || b.top < -1) && !reach(el, 'y')) wrong.push(`${name} is above or below the window and can’t be scrolled to`);
    if (el.tagName === 'BUTTON' && el.scrollWidth > el.clientWidth + 2 && !el.querySelector('.cut') && getComputedStyle(el).textOverflow !== 'ellipsis') wrong.push(`${name} is wider than its button`);
    const x = b.x + b.width / 2, y = b.y + b.height / 2, box = (() => { let r = { l: 0, t: 0, r: W, b: innerHeight }; for (let p = el.parentElement; p; p = p.parentElement) if (getComputedStyle(p).overflow !== 'visible') { const q = p.getBoundingClientRect(); r = { l: Math.max(r.l, q.left), t: Math.max(r.t, q.top), r: Math.min(r.r, q.right), b: Math.min(r.b, q.bottom) }; } return r; })();
    if (x > box.l && x < box.r && y > box.t && y < box.b && !el.disabled) { const hit = document.elementFromPoint(x, y); if (hit && el !== hit && !el.contains(hit) && !hit.contains(el) && !hit.closest('#toasts, .found, .panel-open .right, .p-crate, .p-keep, .p-beats') && !el.labels?.[0]?.contains(hit)) wrong.push(`${name} lies under ${hit.tagName.toLowerCase()} “${words(hit)}”`); }
  }
  for (const el of top.querySelectorAll('button.tile')) { const b = seen(el); if (b && (b.width < 100 || b.width < b.height)) wrong.push(`the picture “${words(el)}” is ${Math.round(b.width)} by ${Math.round(b.height)}`); }
  for (const el of top.querySelectorAll('h1, h2, h3, p, small, b, label, td')) { const b = seen(el); if (b && b.right > W + 1 && !reach(el, 'x')) wrong.push(`“${words(el)}” runs out of the window`); }
  for (const r of performance.getEntriesByType('resource')) if (r.responseStatus >= 400 && /\.(jpg|png|svg|css|js|woff2?)(\?|$)/.test(r.name)) wrong.push(`missing file ${new URL(r.name).pathname}`);
  return [...new Set(wrong)];
};
