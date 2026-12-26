// Starts the right kind of page: the Soul window, the view inside a plugin, or a plain browser.
import { Core, RemoteCore, serveRemotes } from './core.js';
import { Bridge } from './bridge.js';
import { App } from './ui/app.js';

const where = Bridge.where(), inPlugin = new URLSearchParams(location.search).has('view'), worklet = new URL('audio-worklet.js', location.href).href;
const browserStore = { async load() { try { return JSON.parse(localStorage.getItem('soul') ?? '{}'); } catch { return {}; } }, async save(all) { localStorage.setItem('soul', JSON.stringify(all)); } };
let core;
// Older Macs' pages can't do Opus by themselves.
if (!globalThis.AudioDecoder || !globalThis.AudioEncoder) await import('./sound/opus.js');
if (where) {
  const bridge = new Bridge();
  await bridge.connect(where.url, inPlugin ? 'view' : 'main');
  if (inPlugin) core = new RemoteCore(bridge);
  else { core = new Core({ bridge, worklet, store: { load: () => bridge.ask('load'), save: all => bridge.ask('save', { all }) } }); serveRemotes(core, bridge); }
} else core = new Core({ bridge: null, worklet, store: browserStore, server: location.origin });
const app = new App(core, document.getElementById('app'), { kind: where ? inPlugin ? 'view' : 'main' : 'browser' });
app.start();
if (new URLSearchParams(location.search).has('test')) window.soul = { core, app };
