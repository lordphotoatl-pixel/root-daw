// Puts the pages together: one script, one stylesheet, nothing fetched from anywhere else.
import { build } from 'esbuild';
import { cpSync, existsSync, mkdirSync, rmSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const here = path.dirname(fileURLToPath(import.meta.url)), dist = path.join(here, 'dist'), minify = !process.argv.includes('--plain');
rmSync(dist, { recursive: true, force: true });
mkdirSync(dist, { recursive: true });
const shared = { bundle: true, minify, format: 'esm', target: 'es2022', legalComments: 'none', logLevel: 'warning', absWorkingDir: here };
// What the characters are made of is big, so it's a file of its own that's read when the first one appears.
await Promise.all([build({ ...shared, entryPoints: { soul: 'client/main.js' }, splitting: true, chunkNames: '[name]-[hash]', outdir: dist }), build({ ...shared, entryPoints: { 'audio-worklet': 'client/sound/worklet.js' }, outdir: dist })]);
for (const file of ['index.html', 'soul.css', 'logo.svg']) cpSync(path.join(here, 'client', file), path.join(dist, file));
cpSync(path.join(here, 'client', 'sports', 'sports.css'), path.join(dist, 'sports.css'));
cpSync(path.join(here, 'client', 'pictures'), dist, { recursive: true });
// Ready-made people, if this copy has them.
const people = path.join(here, 'client', 'characters', 'people'); if (existsSync(people)) cpSync(people, dist, { recursive: true });
for (const weight of ['Regular', 'Medium', 'SemiBold']) cpSync(path.join(here, 'client', 'fonts', `Inter-${weight}.ttf`), path.join(dist, `Inter-${weight}.ttf`));
// The server too, as one file that needs nothing but Node.
await build({ ...shared, platform: 'node', target: 'node24', entryPoints: { 'soul-server': 'server/main.mjs' }, outdir: path.join(here, 'dist-server'), outExtension: { '.js': '.mjs' },
  banner: { js: "import { createRequire } from 'node:module'; const require = createRequire(import.meta.url);" } });
