// Administrator commands from a terminal, straight on the server's own data. It's safe while the server runs.
// node tools/sports.mjs --data=<folder> grant "Ana" 30
import path from 'node:path';
import { existsSync } from 'node:fs';
import { openStore } from '../server/store.mjs';
import { migrate, migrateBack } from '../server/sports/migrations.mjs';
import { Progress } from '../server/sports/progress.mjs';
import { Tournaments } from '../server/sports/tournaments.mjs';
import { makeAccess } from '../server/sports/index.mjs';
import { command } from '../server/sports/admin.mjs';

const args = process.argv.slice(2), at = args.findIndex(a => a.startsWith('--data=')), folder = path.resolve(at >= 0 ? args.splice(at, 1)[0].slice(7) : process.env.SOUL_DATA ?? 'data');
if (!existsSync(path.join(folder, 'soul.db'))) { console.error(`There’s no Soul data in ${folder}. Say --data=<folder>.`); process.exit(1); }
const store = openStore(folder);
try {
  if (args[0] === 'migrate-back') {
    // This throws away everything the gym and the court remember, so it wants to be told twice.
    if (args[1] !== '--yes') throw new Error('This deletes all sports progress, teams and tournaments. Stop the server, copy the data folder, then add --yes.');
    console.log(`Took back: ${migrateBack(store) ?? 'nothing'}`);
  } else {
    migrate(store);
    const progress = new Progress(store), refuse = (_, message) => { throw new Error(message); }, nameOf = id => store.get('SELECT name FROM users WHERE id = ?', id)?.name ?? 'Someone who left';
    const access = makeAccess(store, process.env.SOUL_COURT === 'premium' ? 'premium' : 'free');
    const tournaments = new Tournaments({ store, progress, games: { all: new Map() }, refuse, nameOf, text: (v, most) => String(v ?? '').trim().slice(0, most), tell() {}, mayPlay: access.may });
    console.log(command(args.map(a => /\s/.test(a) ? `"${a}"` : a).join(' '), { store, progress, tournaments, access, audit: (what, detail) => store.run('INSERT INTO audit (studio, by, what, detail, at) VALUES (NULL, NULL, ?, ?, ?)', what, detail ?? '', Date.now()) }));
  }
} catch (error) { console.error(error.message); process.exitCode = 1; } finally { store.close(); }
