// The gym, access, teams, tournaments, music XP and saving on a real server.
import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import { execFileSync } from 'node:child_process';
import { tmpdir } from 'node:os';
import { fileURLToPath } from 'node:url';
import path from 'node:path';
import { openStore } from '../server/store.mjs';
import { migrate, migrateBack } from '../server/sports/migrations.mjs';
import { Client, denied, folder, join, ok, port, soul, start, wait } from './sports.help.mjs';

test('the gym: a workout is timed by the server, trains someone, and only pays so much', async () => {
  const c = await new Client(await join('Lifter')).open('gym'); c.say({ t: 'gym', do: 'start', station: 'dumbbells', level: 'hard' });
  const { beats } = await c.next(m => m.what === 'start'), began = Date.now(); c.say({ t: 'gym', do: 'finish' });
  await Promise.all(beats.map(b => wait(b.at + (Math.random() - 0.5) * 60).then(() => c.say({ t: 'gym', do: 'hit', key: b.key, at: Date.now() - began }))));
  await wait(100); c.say({ t: 'gym', do: 'finish' }); const done = await c.next(m => m.what === 'done'); assert.ok(done.quality > 0.8 && done.record, JSON.stringify(done)); assert.ok(done.gained.strength > 0 && done.xp > 0);
  const page = await ok('GET', '/sports', c.who); assert.ok(page.attrs.strength > 25); assert.equal(page.records[0].station, 'dumbbells'); assert.equal((await ok('GET', '/sports/top/dumbbells', c.who))[0].name, 'Lifter');
  assert.equal((await ok('POST', '/sports/daily', c.who, {})).streak, 1); await denied(409, 'POST', '/sports/daily', c.who, {});
  const { progress } = soul.sports; for (let i = 0; i < 60; ++i) progress.workout(c.who.id, 'bench', 'normal', { quality: 1, score: 1000, perfect: 1, counts: true }, `x${i}`);
  assert.equal(soul.store.get("SELECT SUM(amount) AS n FROM sports_xp WHERE user = ? AND source = 'workout'", c.who.id).n, 500); const { strength } = progress.player(c.who.id); assert.ok(strength < 40, `one day isn’t enough: ${strength}`);
  assert.equal(progress.award(c.who.id, 'recording', 40, 'same'), 40); assert.equal(progress.award(c.who.id, 'recording', 40, 'same'), 0); c.close();
});
test('a quiet line stays open longer than the invite tunnel keeps it', async () => { const r = await fetch(`http://127.0.0.1:${port}/`); await r.arrayBuffer(); assert.match(r.headers.get('keep-alive') ?? '', /timeout=100/); });
test('daily reward needs something done that day', async () => { const p = await join('Idle'); await denied(409, 'POST', '/sports/daily', p, {}); });
test('premium: the court closes and opens, the gym never does, and only an administrator decides', async () => {
  const [boss, p] = [await join('boss'), await join('Free')], run = line => ok('POST', '/sports/admin', boss, { line });
  await denied(404, 'POST', '/sports/admin', p, { line: 'access free' }); await denied(400, 'POST', '/sports/admin', boss, { line: 'dance' });
  await run('access premium'); let c = await new Client(p).open(); assert.equal(c.entered, false); c.close();
  c = await new Client(p).open('gym'); assert.equal(c.entered, true); await denied(403, 'POST', '/sports/tournaments', p, { name: 'X', starts: Date.now() + 1000 }); c.close();
  await run('grant Free 30'); c = await new Client(p).open(); assert.equal(c.entered, true); c.close(); await run('revoke Free'); c = await new Client(p).open(); assert.equal(c.entered, false); c.close();
  const said = execFileSync(process.execPath, [fileURLToPath(new URL('../tools/sports.mjs', import.meta.url)), `--data=${folder}`, 'access', 'free'], { encoding: 'utf8' }); assert.match(said, /free/); assert.equal((await ok('GET', '/sports', p)).court.open, true); assert.match((await run('who Free')).said, /level 1/);
});
test('a 1 on 1 tournament runs by itself from sign-up to trophy', async () => {
  const [boss] = [await ok('POST', '/login', null, { name: 'boss', password: 'correct horse' })], cs = []; for (let i = 0; i < 4; ++i) cs.push(await new Client(await join(`Cup${i}`)).open());
  const t = await ok('POST', '/sports/tournaments', boss, { name: 'First Cup', kind: 'double', size: 1, most: 8, starts: Date.now() + 1500, official: true }); assert.equal(t.official, true);
  for (const c of cs) await ok('POST', `/sports/tournaments/${t.id}/enter`, c.who, {}); await denied(409, 'POST', `/sports/tournaments/${t.id}/enter`, cs[0].who, {});
  await cs[0].next(m => m.what === 'bracket'); await denied(409, 'POST', `/sports/tournaments/${t.id}/enter`, boss, {});
  let games = 0;
  for (;;) {
    const now = await ok('GET', `/sports/tournaments/${t.id}`, cs[0].who); if (now.status === 'done') { assert.ok(now.bracket.champion); break; }
    const g = Object.values(now.bracket.games).find(o => o.winner === undefined && o.a && o.b), [a, b] = [g.a, g.b].map(id => cs.find(c => c.who.id === id)); assert.ok(++games < 9);
    a.game('tournament', { id: t.id }); await a.news('lobby'); b.game('tournament', { id: t.id }); await b.news('lobby'); await denied(409, 'POST', `/sports/tournaments/${t.id}/claim`, a.who, {});
    a.game('start'); b.game('start'); await a.news('start'); soul.sports.games.in.get(a.who.id).play.finish(games % 2, 'test'); const over = await a.news('over'); await b.news('over');
    const after = await ok('GET', `/sports/tournaments/${t.id}`, cs[0].who); assert.equal(after.bracket.games[g.id].winner, over.winner === 0 ? g.a : g.b); cs.forEach(c => { c.got = []; });
  }
  assert.ok(games >= 6, 'double elimination'); const pages = await Promise.all(cs.map(c => ok('GET', '/sports', c.who))); assert.equal(pages.flatMap(p => p.trophies).length, 2); assert.equal((await ok('GET', '/sports/top/season', cs[0].who))[0].firsts, 1); cs.forEach(c => c.close());
});
test('teams: names, jerseys, invitations, and a team tournament', async () => {
  const p = []; for (let i = 0; i < 4; ++i) p.push(await join(`Team${i}`));
  const make = async (a, b, name) => { const t = await ok('POST', '/sports/teams', a, { name, look: { main: '#112233', trim: 'javascript:', mark: 'crown', pattern: 'stripes' } }); await ok('POST', `/sports/teams/${t.id}/invite`, a, { name: b.name }); return t; };
  const one = await make(p[0], p[1], 'Low End'), two = await make(p[2], p[3], 'Top Line'); assert.deepEqual(one.look, { main: '#112233', trim: '#d93848', mark: 'crown', pattern: 'stripes' }); await denied(409, 'POST', '/sports/teams', p[3], { name: 'low end' });
  const t = await ok('POST', '/sports/tournaments', p[0], { name: 'Pairs', size: 2, most: 4, starts: Date.now() + 60000 }); await denied(400, 'POST', `/sports/tournaments/${t.id}/enter`, p[0], { team: one.id });
  await ok('POST', `/sports/teams/${one.id}/accept`, p[1], {}); await ok('POST', `/sports/teams/${two.id}/accept`, p[3], {}); await denied(403, 'POST', `/sports/tournaments/${t.id}/enter`, p[1], { team: one.id });
  await ok('POST', `/sports/tournaments/${t.id}/enter`, p[0], { team: one.id }); await ok('POST', `/sports/tournaments/${t.id}/enter`, p[2], { team: two.id }); await denied(409, 'DELETE', `/sports/teams/${one.id}/${p[1].id}`, p[0], {});
  soul.sports.tournaments.begin(soul.sports.tournaments.get(t.id)); const cs = await Promise.all(p.map(o => new Client(o).open())); for (const c of cs) { c.game('tournament', { id: t.id }); await c.news('lobby'); } for (const c of cs) c.game('start');
  const began = await cs[0].news('start'); assert.equal(began.looks.length, 2); assert.equal(began.players.find(o => o.id === p[0].id).team, began.players.find(o => o.id === p[1].id).team); soul.sports.games.in.get(p[0].id).play.finish(0, 'test'); await cs[3].news('over');
  assert.equal((await ok('GET', `/sports/tournaments/${t.id}`, p[0])).status, 'done'); assert.equal(soul.store.get('SELECT COUNT(*) AS n FROM sports_trophies WHERE what = ?', 'Pairs').n, 4); cs.forEach(c => c.close());
});
test('making music gives XP: takes, versions on each other’s work, and finishing', async () => {
  const [a, b] = [await join('Maker'), await join('Mixer')], { code } = await ok('POST', `/studios/${a.home}/invites`, a, { role: 'editor' }); await ok('POST', '/invites/accept', b, { code });
  const wav = seed => { const x = Buffer.alloc(700000, seed); x.write('RIFF', 0); return x; }, zip = seed => { const x = Buffer.alloc(3000, seed); x.write('PK\x03\x04', 0, 'latin1'); return x; }, take = (seed, seconds) => ok('POST', `/studios/${a.home}/files?name=t${seed}.wav&meta=${encodeURIComponent(JSON.stringify({ take: 'x', seconds }))}`, a, undefined, wav(seed));
  await take(1, 20); await take(1, 20); await take(2, 3); await take(3, 9999); assert.equal((await ok('GET', '/sports', a)).stats.takes, 1, 'the same one twice, a short one and an impossible one don’t count');
  const save = (who, seed, q) => ok('POST', `/studios/${a.home}/projects?name=Song${q}`, who, undefined, zip(seed)), one = await save(a, 1, ''), two = await save(b, 2, `&project=${one.project}&parent=${one.revision}`); assert.equal((await ok('GET', '/sports', b)).stats.handoffs, 1); assert.equal((await ok('GET', '/sports', a)).stats.collaborators, 1);
  await denied(409, 'POST', `/studios/${a.home}/projects/${one.project}/finish`, a, {}); await save(a, 3, `&project=${one.project}&parent=${two.revision}`); soul.store.run('UPDATE revisions SET at = at - 3600000 WHERE id = ?', one.revision);
  assert.equal((await ok('POST', `/studios/${a.home}/projects/${one.project}/finish`, a, {})).people, 2); await denied(409, 'POST', `/studios/${a.home}/projects/${one.project}/finish`, a, {}); assert.equal((await ok('GET', '/sports', b)).stats.finished, 1);
});
test('everything is still there after a restart, and the database step can be taken back', async () => {
  const before = soul.store.get('SELECT SUM(xp) AS n FROM sports_players').n; await soul.close(); await start(); assert.equal(soul.store.get('SELECT SUM(xp) AS n FROM sports_players').n, before); assert.ok(before > 500);
  const other = mkdtempSync(path.join(tmpdir(), 'soul-back-')), store = openStore(other); migrate(store); migrate(store); assert.equal(migrateBack(store), 'sports'); assert.equal(store.all("SELECT name FROM sqlite_master WHERE name LIKE 'sports_%' AND type = 'table'").length, 1); migrate(store); store.close(); rmSync(other, { recursive: true, force: true });
});
test('seasons end with trophies and ratings halfway back', () => { const { progress } = soul.sports, { id: user } = soul.store.get("SELECT id FROM users WHERE name = 'Maker'"), old = progress.season().id; progress.player(user); soul.store.run('UPDATE sports_players SET rating = 1600, rated = 9 WHERE user = ?', user); assert.equal(progress.season(true).id, old + 1); assert.equal(progress.player(user).rating, 1300); assert.equal(progress.page(user).trophies[0].place, 1); });
