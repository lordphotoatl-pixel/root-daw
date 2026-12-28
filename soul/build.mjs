// Puts the pages together: one script, one stylesheet, nothing fetched from anywhere else.
import { build, transform } from 'esbuild';
import { cpSync, existsSync, mkdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';
import { createHash } from 'node:crypto';

const here = path.dirname(fileURLToPath(import.meta.url)), dist = path.join(here, 'dist'), minify = !process.argv.includes('--plain');
rmSync(dist, { recursive: true, force: true });
mkdirSync(dist, { recursive: true });
// What the characters are made of goes beside the script as it is, packed, and not as text inside it: a quarter smaller, and the page can tell how far it is.
const parts = { name: 'parts', setup(b) {
  b.onLoad({ filter: /characters[\\/]shapes\.js$/ }, async args => {
    const { WEARS, PLACES, default: text } = await import(pathToFileURL(args.path).href), packed = Buffer.from(text, 'base64'), file = `parts-${createHash('sha256').update(packed).digest('hex').slice(0, 8).toUpperCase()}.bin`;
    writeFileSync(path.join(dist, file), packed); return { contents: `export const WEARS = ${JSON.stringify(WEARS)}, PLACES = ${JSON.stringify(PLACES)};\nexport default ${JSON.stringify({ file, size: packed.length })};` };
  });
  // The list of what's where is small, so it's part of the script itself: one thing less that can go missing on the way.
  b.onLoad({ filter: /characters[\\/]build\.js$/ }, args => { const was = readFileSync(args.path, 'utf8'), now = was.replace("import('./shapes.js')", 'Promise.resolve(PARTS_LIST)'); if (now === was) throw new Error('build.js no longer reads shapes.js'); return { contents: `import * as PARTS_LIST from './shapes.js';\n${now}`, resolveDir: path.dirname(args.path) }; });
} };
const shared = { bundle: true, minify, format: 'esm', target: 'es2022', legalComments: 'none', logLevel: 'warning', absWorkingDir: here };
// What the characters are made of is big, so it's a file of its own that's read when the first one appears.
await Promise.all([build({ ...shared, entryPoints: { soul: 'client/main.js' }, splitting: true, plugins: [parts], external: ['node:*'], chunkNames: '[name]-[hash]', outdir: dist }), build({ ...shared, entryPoints: { 'audio-worklet': 'client/sound/worklet.js' }, outdir: dist })]);
for (const file of ['index.html', 'logo.svg']) cpSync(path.join(here, 'client', file), path.join(dist, file));
// Safari 16 and 17, which draw Soul's window on macOS 13 and 14, know some of this only by its older names.
for (const file of ['soul.css', 'sports/sports.css']) writeFileSync(path.join(dist, path.basename(file)), (await transform(readFileSync(path.join(here, 'client', file), 'utf8'), { loader: 'css', target: ['chrome120', 'safari16.4'] })).code);
cpSync(path.join(here, 'client', 'pictures'), dist, { recursive: true });
// Ready-made people, if this copy has them.
const people = path.join(here, 'client', 'characters', 'people'); if (existsSync(people)) cpSync(people, dist, { recursive: true });
for (const weight of ['Regular', 'Medium', 'SemiBold']) cpSync(path.join(here, 'client', 'fonts', `Inter-${weight}.ttf`), path.join(dist, `Inter-${weight}.ttf`));
// The server too, as one file that needs nothing but Node.
await build({ ...shared, platform: 'node', target: 'node24', entryPoints: { 'soul-server': 'server/main.mjs' }, outdir: path.join(here, 'dist-server'), outExtension: { '.js': '.mjs' },
  banner: { js: "import { createRequire } from 'node:module'; const require = createRequire(import.meta.url);" } });
