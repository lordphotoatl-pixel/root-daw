// A small way to describe a page and keep it up to date without losing what someone's typing.
export const h = (tag, props, ...kids) => ({ tag, props: props ?? {}, kids: kids.flat(Infinity).filter(k => k !== null && k !== undefined && k !== false && k !== true && k !== '').map(k => typeof k === 'object' ? k : { text: String(k) }) });
const SVG = 'http://www.w3.org/2000/svg';
function make(v, inSvg) {
  if ('text' in v) return document.createTextNode(v.text);
  if (v.props.node) return v.props.node;
  const svg = inSvg || v.tag === 'svg', el = svg ? document.createElementNS(SVG, v.tag) : document.createElement(v.tag);
  el.was = {}; el.key = v.props.key; props(el, v.props); kids(el, v.kids, svg);
  if (v.props.value !== undefined && v.tag === 'select') el.value = v.props.value;
  v.props.ready?.(el);
  return el;
}
function props(el, next) {
  const was = el.was ??= {};
  for (const k of Object.keys(was)) if (!(k in next)) { if (k.startsWith('on')) el[k.toLowerCase()] = null; else if (k === 'class') el.removeAttribute('class'); else if (k in el && typeof el[k] === 'boolean') el[k] = false; else el.removeAttribute(k); }
  for (const [k, v] of Object.entries(next)) {
    if (k === 'key' || k === 'ready' || k === 'node') continue;
    if (k.startsWith('on')) { el[k.toLowerCase()] = v; continue; }
    if (k === 'value' && el.tagName !== 'OPTION') { if (document.activeElement !== el && el.value !== String(v ?? '')) el.value = v ?? ''; continue; }
    if (was[k] === v) continue;
    if (k === 'style') el.style.cssText = v; else if (['checked', 'disabled', 'hidden', 'selected', 'open', 'muted', 'draggable'].includes(k)) el[k] = !!v; else if (v === null || v === undefined || v === false) el.removeAttribute(k); else el.setAttribute(k, v);
  }
  el.was = next;
}
function kids(el, list, svg) {
  const old = [...el.childNodes], keyed = new Map(old.filter(n => n.key !== undefined).map(n => [n.key, n]));
  // What's gone goes first, so that nothing after it has to move: a button that's moved while it's pressed loses the click.
  const stay = new Set(list.map(v => v.props?.node ?? keyed.get(v.props?.key))); for (const n of keyed.values()) if (!stay.has(n)) n.remove();
  let at = 0;
  for (const v of list) {
    const now = el.childNodes[at];
    let use = v.props?.key !== undefined ? keyed.get(v.props.key) : now && now.key === undefined ? now : undefined;
    if (v.props?.node) use = v.props.node;
    else if (use && ('text' in v ? use.nodeType !== 3 : use.nodeType !== 1 || use.tagName.toLowerCase() !== v.tag.toLowerCase())) use = undefined;
    if (!use) use = make(v, svg);
    else if ('text' in v) { if (use.data !== v.text) use.data = v.text; }
    else if (!v.props.node) { props(use, v.props); kids(use, v.kids, svg || v.tag === 'svg'); if (v.tag === 'select' && document.activeElement !== use) use.value = v.props.value ?? ''; }
    if (el.childNodes[at] !== use) el.insertBefore(use, el.childNodes[at] ?? null);
    ++at;
  }
  while (el.childNodes.length > at) el.lastChild.remove();
}
export const draw = (el, ...list) => kids(el, h('x', null, list).kids);

// Line icons, drawn on a 20 by 20 grid.
const PATHS = {
  undo: 'M4 7h8a4.500 4.500 0 010 9H7M4 7l3.500-3.500M4 7l3.500 3.500',
  pad: 'M6 5.5h8c2 0 3 1.5 3.600 4.500.700 3.300.600 5.500-1.100 5.500-1.600 0-2.300-2.700-3.700-2.700H7.200c-1.400 0-2.100 2.700-3.700 2.700-1.700 0-1.800-2.200-1.100-5.500C3 7 4 5.500 6 5.500zM7 7.500v3M5.500 9h3M13 8v.100M14.500 10v.100',
  home: 'M3 9l7-6 7 6v8H3zM8 17v-5h4v5', world: 'M10 2.5l6.5 3.7v7.6L10 17.5l-6.5-3.7V6.2zM3.5 6.2L10 10l6.5-3.8M10 10v7.5', people: 'M7.5 9.5a3 3 0 100-6 3 3 0 000 6zM2 16.5c0-3 2.5-4.5 5.5-4.5s5.5 1.500 5.500 4.500M13 4a2.700 2.700 0 010 5.200M15 12.300c2 .5 3 2 3 4.200',
  folder: 'M2.500 5.500V15a1.500 1.500 0 001.500 1.500h12a1.500 1.500 0 001.500-1.500V7.500A1.500 1.500 0 0016 6h-6L8.500 4H4a1.500 1.500 0 00-1.500 1.500z', board: 'M3 3.500h4v13H3zM8.500 3.500h4v8h-4zM14 3.500h3v10.500h-3z', project: 'M10 2.500l7 3.500-7 3.500L3 6zM3 10l7 3.500 7-3.500M3 13.500L10 17l7-3.500', notes: 'M5 2.500h7l3.500 3.500v11.500H5zM12 2.500V6h3.500M7.500 9.500h5M7.500 12.500h5',
  history: 'M10 5.500V10l3 2M3 10a7 7 0 102-4.900M3 3v3h3', settings: 'M10 12.700a2.700 2.700 0 100-5.400 2.700 2.700 0 000 5.400zM10 2v2.500M10 15.500V18M2 10h2.500M15.500 10H18M4.300 4.300l1.800 1.800M13.900 13.900l1.800 1.800M15.700 4.300l-1.800 1.800M6.100 13.900l-1.800 1.800',
  mic: 'M10 12.500a2.500 2.500 0 002.500-2.500V5a2.500 2.500 0 00-5 0v5a2.500 2.500 0 002.500 2.500zM5 9.500a5 5 0 0010 0M10 14.500V17.500M7.500 17.500h5', micoff: 'M10 12.500a2.500 2.500 0 002.500-2.500V5a2.500 2.500 0 00-5 0v5a2.500 2.500 0 002.500 2.500zM5 9.500a5 5 0 0010 0M10 14.500V17.500M3 3l14 14', wave: 'M2.500 10h1.500M6 6v8M9 3v14M12 7v6M15 5v10M17.500 9v2', screen: 'M2.500 4h15v9.500h-15zM7 17h6M10 13.500V17', record: 'M10 15a5 5 0 100-10 5 5 0 000 10z', share: 'M10 12V2.500M6.500 6L10 2.500 13.500 6M5 9H4v8.500h12V9h-1',
  plus: 'M10 4v12M4 10h12', full: 'M3.500 7.500v-4h4M12.500 3.500h4v4M16.500 12.500v4h-4M7.500 16.500h-4v-4', again: 'M15.500 7.500A6 6 0 104.500 12.500M16 3.500v4h-4', search: 'M9 14.500a5.500 5.500 0 100-11 5.500 5.500 0 000 11zM13 13l4 4', back: 'M12 4l-6 6 6 6', next: 'M8 4l6 6-6 6', down: 'M5 8l5 5 5-5', side: 'M2.500 4h15v12h-15zM7.500 4v12', out: 'M8 4H4v12h4M12 6.500L15.500 10 12 13.500M15.500 10H8', close: 'M5 5l10 10M15 5L5 15', chat: 'M3 4h14v9.500H9L5.500 17v-3.500H3z', door: 'M5 17.500V3h10v14.500M3 17.500h14M12 10.500v.500', couch: 'M4 9V6.500A2 2 0 016 4.500h8a2 2 0 012 2V9M2.500 10.500a1.500 1.500 0 013 0V12h9v-1.500a1.500 1.500 0 013 0V15h-15zM4.500 15v1.500M15.500 15v1.500',
  play: 'M6.500 4l9 6-9 6z', pause: 'M7 4.500v11M13 4.500v11', stop: 'M5.500 5.500h9v9h-9z', pin: 'M4 3h9l-2 3 2 3H4M4 3v14.500', star: 'M10 3l2.200 4.500 5 .700-3.600 3.500.900 5L10 14.300 5.500 16.700l.900-5L2.800 8.200l5-.700z', wand: 'M3 17L13 7M11 5l4 4M15 2v3M17.500 3.500h-5', file: 'M5 2.500h7l3.500 3.500v11.500H5zM12 2.500V6h3.500', sound: 'M7 15V5l9-2v10M7 15a2 2 0 11-4 0 2 2 0 014 0zM16 13a2 2 0 11-4 0 2 2 0 014 0z', cloud: 'M6 15.500a3.500 3.500 0 01-.3-7A4.500 4.500 0 0114.400 8a3.800 3.800 0 01-.200 7.500z', lock: 'M5 9h10v8H5zM7 9V6.500a3 3 0 016 0V9', wave2: 'M5 10V5.500a1 1 0 012 0V9 4a1 1 0 012 0v5-5.500a1 1 0 012 0V9 5a1 1 0 012 0v7a5 5 0 01-5 5c-2.500 0-3.500-1.500-5-4.500-.500-1 .800-1.800 1.500-1z',
  dance: 'M10 5a1.800 1.800 0 100-3.600A1.800 1.800 0 0010 5zM4 7l4 1.500V12l-2 5.500M16 5l-4 3.500V12l2.500 5.500M8 12h4', eye: 'M2 10s3-5.500 8-5.500 8 5.500 8 5.500-3 5.500-8 5.500S2 10 2 10zM10 12.300a2.300 2.300 0 100-4.600 2.300 2.300 0 000 4.600z', trash: 'M4 5.500h12M8 5.500V3.500h4v2M5.500 5.500l.700 11.500h7.600l.700-11.500', turn: 'M15.500 6.500A6.500 6.500 0 1016.500 11M16.500 3v4h-4', down2: 'M10 3v10M6 9.500l4 4 4-4M4 17h12', me: 'M10 10a3.500 3.500 0 100-7 3.500 3.500 0 000 7zM3.500 17.500c0-3.500 3-5 6.500-5s6.500 1.500 6.500 5', link: 'M8 12l4-4M9 6l1.500-1.500a3.500 3.500 0 015 5L14 11M11 14l-1.500 1.500a3.500 3.500 0 01-5-5L6 9', check: 'M4 10.500l4 4 8-9', bolt: 'M11 2L4 11.500h5L8.500 18 16 8.500h-5z' };
export const icon = (name, size = 18) => h('svg', { class: 'icon', width: size, height: size, viewBox: '0 0 20 20', 'aria-hidden': 'true' }, h('path', { d: PATHS[name] ?? PATHS.file }));
export const size = bytes => bytes > 1e9 ? (bytes / 1e9).toFixed(2) + ' GB' : bytes > 1e6 ? (bytes / 1e6).toFixed(1) + ' MB' : Math.max(0.1, bytes / 1e3).toFixed(1) + ' KB';
export const clock = s => { const m = Math.floor(s / 60); return `${m}:${String(Math.floor(s % 60)).padStart(2, '0')}`; };
export const ago = at => { const s = (Date.now() - at) / 1000; return s < 60 ? 'just now' : s < 3600 ? `${Math.floor(s / 60)} min ago` : s < 86400 ? `${Math.floor(s / 3600)} h ago` : new Date(at).toLocaleDateString(); };
