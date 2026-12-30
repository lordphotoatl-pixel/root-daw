// A way in for friends who are somewhere else. It runs Cloudflare's own program, which gives this server a web address
// for as long as it runs. Nobody has to change anything in their network, and no port is opened to the internet.
import path from 'node:path';
import https from 'node:https';
import { spawn } from 'node:child_process';
import { Resolver } from 'node:dns/promises';
import { mkdirSync, writeFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';

const ADDRESS = /https:\/\/((?!api\.)[a-z0-9-]+\.trycloudflare\.com)\b/, READY = /Registered tunnel connection/, WAIT = 60000;
const ANSWERS = ['1.1.1.1', '8.8.8.8'];
const pause = ms => new Promise(done => { setTimeout(done, ms).unref(); });

const asking = servers => { const names = new Resolver({ timeout: 2500, tries: 1 }); names.setServers(servers); return names; };
/** Where a new address is, or null while it isn't there yet. Everybody's name servers remember a "not found", some for half an hour, and would then tell friends the same. So the ones that keep these addresses are asked first, and nobody else before they know it. Where they can't be asked, the others are. */
export class Names {
  constructor(answers = ANSWERS, port = 53) { this.answers = answers; this.port = port; this.keepers = []; this.next = 0; }
  async find(host) {
    if (!this.keepers.length && Date.now() >= this.next) {
      const names = asking(this.answers), them = await names.resolveNs(host.split('.').slice(-2).join('.')).catch(() => []);
      this.keepers = (await Promise.all(them.slice(0, 3).map(n => names.resolve4(n).catch(() => [])))).flat().map(ip => `${ip}:${this.port}`);
      if (!this.keepers.length) this.next = Date.now() + 300000;
    }
    if (this.keepers.length) {
      try { return (await asking(this.keepers).resolve4(host))[0]; } catch (e) { if (e.code === 'ENOTFOUND' || e.code === 'ENODATA') return null; this.keepers = []; this.next = Date.now() + 300000; }
    }
    return (await asking(this.answers).resolve4(host).catch(() => []))[0];
  }
}
const everybody = new Names();

/** Asks for the address the way a friend would. This computer's own memory for names stays out of it: it could remember that the address wasn't there yet. */
async function reach(host, mark) {
  const at = await everybody.find(host); if (at === null) return false;
  return new Promise(done => {
    const ask = https.get({ host, servername: host, path: '/api/hello', timeout: 6000, ...(at && { lookup: (_, o, back) => o.all ? back(null, [{ address: at, family: 4 }]) : back(null, at, 4) }) }, res => {
      let said = ''; res.on('data', d => { if (said.length < 4000) said += d; }).on('error', () => done(false)).on('end', () => { try { done(JSON.parse(said).mark === mark); } catch { done(false); } });
    });
    ask.on('error', () => done(false)).on('timeout', () => ask.destroy());
  });
}

export class Far {
  /** program: where cloudflared is. folder: a place of its own. check: only for tests. */
  constructor({ program, folder, mark, check = reach, wait = WAIT, fresh = 20000, pace = 1500, changed = () => {} }) { Object.assign(this, { program, folder, mark, check, wait, fresh, pace, changed }); this.state = 'off'; this.url = null; this.error = null; this.sure = false; this.looking = false; this.wanted = false; this.tries = 0; }
  get now() { return { state: this.state, url: this.url, error: this.error, sure: this.sure, looking: this.looking }; }
  say(state, more = {}) { Object.assign(this, { url: null, error: null, sure: false, looking: false }, more, { state }); this.changed(this.now); }
  /** Opens the way in, or gives back the one that's open. */
  on(port) { this.port = port; if (!this.wanted || this.state === 'off') { this.wanted = true; this.tries = 0; this.open(); } else if (this.state === 'on' && this.sure && Date.now() - this.proved > this.fresh) this.checkAgain(); return this.now; }
  /** The computer may have slept, and the address may be gone although the program doesn't know it. */
  async checkAgain() {
    const { child, url } = this, host = new URL(url).host; this.say('opening');
    for (let i = 0; i < 3 && this.child === child; ++i) { if (await this.check(host, this.mark)) { if (this.child === child) { this.proved = Date.now(); this.say('on', { url, sure: true }); } return; } await pause(800); }
    if (this.child === child && this.wanted) this.open();
  }
  off() { this.wanted = false; clearTimeout(this.again); this.end(); if (this.state !== 'off') this.say('off'); return this.now; }
  end() { const child = this.child; this.child = null; if (child) { child.stdin.destroy(); child.kill(); } }
  open() {
    this.end(); this.say('opening');
    // Settings somebody has for a tunnel of their own must not end up in this one, so it only sees a folder of ours.
    mkdirSync(this.folder, { recursive: true }); const own = path.join(this.folder, 'far.yml'); writeFileSync(own, 'no-autoupdate: true\n');
    const env = Object.fromEntries(Object.entries(process.env).filter(([k]) => !/^TUNNEL_/i.test(k))); Object.assign(env, { HOME: this.folder, USERPROFILE: this.folder });
    // The program between us sees to it that this one never stays behind alone.
    const child = this.child = spawn(process.execPath, [fileURLToPath(import.meta.url).replace(/far\.mjs$/, 'main.mjs'), `--mind=${this.program}`, 'tunnel', '--config', own, '--no-autoupdate', '--url', `http://127.0.0.1:${this.port}`], { env, cwd: this.folder, windowsHide: true, stdio: ['pipe', 'pipe', 'pipe'] });
    let said = '', url = null, ready = false;
    const late = setTimeout(() => this.child === child && this.lost(child, 'Soul couldn’t reach the service that makes the link. A firewall may be in the way, or this computer is offline.'), this.wait); late.unref();
    const hear = data => {
      if (this.child !== child) return;
      said = (said + data).slice(-6000); url ??= ADDRESS.exec(said)?.[1] ?? null; ready ||= READY.test(said);
      if (url && ready && !child.sure) { child.sure = true; clearTimeout(late); this.prove(child, url); }
    };
    child.stdout.on('data', hear); child.stderr.on('data', hear); child.stdin.on('error', () => {});
    child.on('error', () => this.lost(child, 'The program that makes the link couldn’t be started.'));
    child.on('exit', () => { clearTimeout(late); this.lost(child, /429|too many/i.test(said) ? 'Too many links were asked for from here. Wait a few minutes and try again.' : 'Soul couldn’t reach the service that makes the link. Check this computer’s internet connection.'); });
  }
  /** A new address takes a few seconds until everybody can find it. */
  async prove(child, host) {
    let sure = false;
    for (let i = 0; i < 12 && !sure && this.child === child; ++i) { await pause(i ? this.pace : this.pace * 0.6); sure = this.child === child && await this.check(host, this.mark); }
    if (this.child === child) { this.tries = 0; this.proved = Date.now(); this.say('on', { url: `https://${host}`, sure, looking: !sure }); }
    // Sometimes it takes longer, on bad days 20 minutes and more. The link is there, and whoever sends it is told to wait until it has been seen to work.
    const mine = () => this.child === child && this.looking;
    for (let i = 0; mine(); ++i) { await pause(this.pace * (i < 100 ? 2 : 10)); if (mine() && await this.check(host, this.mark) && mine()) { this.proved = Date.now(); this.sure = true; this.looking = false; } }
  }
  /** It ended by itself. Once it has worked, it's worth trying again; the address will be another one. */
  lost(child, error) {
    if (this.child !== child) return;
    const worked = this.state === 'on' || this.tries > 0 || !!this.proved; this.end();
    if (worked && this.wanted && this.tries < 8) { ++this.tries; this.say('opening'); this.again = setTimeout(() => this.wanted && this.open(), Math.min(60000, 1500 * 2 ** this.tries)); this.again.unref(); }
    else { this.wanted = false; this.say('off', { error }); }
  }
}

/** The program in between: runs another one, and ends it when whoever asked is gone. */
export function mind(program, args) {
  const script = program.endsWith('.mjs');      // a stand-in, in tests
  const child = spawn(script ? process.execPath : program, script ? [program, ...args] : args, { windowsHide: true, stdio: ['ignore', 'inherit', 'inherit'] });
  const end = () => { child.kill(); setTimeout(() => process.exit(0), 3000).unref(); };
  child.on('error', () => process.exit(3)); child.on('exit', code => process.exit(code ?? 0));
  process.stdin.on('end', end).on('error', end).on('close', end).resume(); process.on('SIGTERM', end); process.on('SIGINT', end);
}
