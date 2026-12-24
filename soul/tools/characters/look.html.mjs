// Photographs characters. node tools/characters/look.html.mjs out.png shots.json
import { readFileSync, writeFileSync } from 'node:fs'; import path from 'node:path'; import { run, soul } from './page.mjs';
const [out, file] = process.argv.slice(2), { png, info } = await run(path.join(soul, 'tools/characters/studio.js'), JSON.parse(readFileSync(file, 'utf8')), { people: path.join(soul, 'client/characters/people') });
writeFileSync(out, Buffer.from(png.split(',')[1], 'base64')); console.log(JSON.stringify(info)); process.exit();
