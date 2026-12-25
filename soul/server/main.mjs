// Starts the Soul server. Settings come from the environment, or as --port= and so on; SERVER.md lists them.
import path from 'node:path';
import { mkdirSync, readdirSync, rmSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { createSoul } from './app.mjs';

const said = Object.fromEntries(process.argv.slice(2).map(a => /^--(\w+)=(.*)$/s.exec(a)).filter(Boolean).map(([, name, value]) => ['SOUL_' + name.toUpperCase(), value]));
const env = { ...process.env, ...said }, here = path.dirname(fileURLToPath(import.meta.url));
const folder = path.resolve(env.SOUL_DATA ?? 'data');
const gigabytes = (value, otherwise) => Number(value) > 0 ? Number(value) * 1024 ** 3 : otherwise;
const soul = await createSoul({
  folder, client: env.SOUL_CLIENT ?? path.join(here, '..', 'dist'), open: env.SOUL_SIGNUPS !== 'closed', trustProxy: env.SOUL_TRUST_PROXY === '1',
  sports: { court: env.SOUL_COURT === 'premium' ? 'premium' : 'free', seasonDays: Number(env.SOUL_SEASON_DAYS) > 0 ? Number(env.SOUL_SEASON_DAYS) : 90 },
  maxFile: gigabytes(env.SOUL_MAX_FILE_GB, 1024 ** 3), maxStudio: gigabytes(env.SOUL_MAX_STUDIO_GB, 5 * 1024 ** 3) });
const port = await soul.listen(Number(env.SOUL_PORT ?? 8787), env.SOUL_HOST ?? '127.0.0.1');
console.log(`Soul is open on port ${port}`);

// A copy of everything but the sound files, every night, for a week.
const backups = path.join(folder, 'backups');
const backUp = () => {
  mkdirSync(backups, { recursive: true });
  const file = path.join(backups, `soul-${new Date().toISOString().slice(0, 10)}.db`);
  rmSync(file, { force: true });
  soul.store.backup(file);
  for (const old of readdirSync(backups).sort().slice(0, -7)) rmSync(path.join(backups, old), { force: true });
};
setInterval(backUp, 86400000).unref();

const stop = async () => { await soul.close(); process.exit(0); };
process.on('SIGINT', stop);
process.on('SIGTERM', stop);
// When the Soul app started this, it stops when the app does, even if the app crashed.
const leader = Number(env.SOUL_FOLLOW);
if (leader > 1) setInterval(() => { try { process.kill(leader, 0); } catch { stop(); } }, 2000);
