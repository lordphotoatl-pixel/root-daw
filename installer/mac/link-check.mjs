// How long a new trycloudflare.com address takes until people can find it, asked in different ways: node link-check.mjs <cloudflared>
import http from 'node:http';
import { spawn } from 'node:child_process';
import { Resolver } from 'node:dns/promises';

const wait = ms => new Promise(done => setTimeout(done, ms)), ask = (at, host) => { const r = new Resolver({ timeout: 2500, tries: 1 }); r.setServers([at]); return r.resolve4(host).then(a => a[0], e => e.code); };
const web = http.createServer((_, r) => r.end('hello')).listen(0, '127.0.0.1'); await new Promise(done => web.on('listening', done));
const plain = new Resolver(); plain.setServers(['8.8.8.8']); const names = await plain.resolveNs('trycloudflare.com'), own = (await plain.resolve4(names[0]))[0];
console.log('its own name servers', names.join(' '), own, 'and how long a no is remembered', JSON.stringify(await plain.resolveSoa('trycloudflare.com')));
async function one(name, first) {
  const child = spawn(process.argv[2], ['tunnel', '--no-autoupdate', '--url', `http://127.0.0.1:${web.address().port}`]); let said = '', began = 0; const hear = d => { said += d; }; child.stdout.on('data', hear); child.stderr.on('data', hear);
  const host = await (async () => { for (let i = 0; i < 300; ++i) { const m = /https:\/\/((?!api\.)[a-z0-9-]+\.trycloudflare\.com)/.exec(said); if (m && /Registered tunnel connection/.test(said)) return m[1]; await wait(200); } })();
  if (!host) { console.log(name, 'no address', said.slice(-1500)); child.kill(); return; } began = Date.now(); let last = '';
  while (Date.now() - began < 90000) {
    const at = { own: await ask(own, host) }; if (first || /^\d/.test(at.own)) Object.assign(at, { one: await ask('1.1.1.1', host), google: await ask('8.8.8.8', host) });
    const now = JSON.stringify(at); if (now !== last) console.log(name, `${((Date.now() - began) / 1000).toFixed(1)} s`, last = now); await wait(1000);
  }
  if (name.startsWith('early')) console.log(said.slice(-1200)); child.kill();
}
await Promise.all([one('early', true), one('patient', false)]); process.exit();
