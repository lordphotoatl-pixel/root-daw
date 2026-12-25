// node tools/characters/court.html.mjs out.png plays.json: a strip of pictures of basketball moves.
import { readFileSync, writeFileSync } from 'node:fs'; import path from 'node:path'; import { run, soul } from './page.mjs';
const [, , out, args] = process.argv, r = await run(path.join(soul, 'tools', 'characters', 'court.js'), JSON.parse(readFileSync(args, 'utf8')));
writeFileSync(out, Buffer.from(r.png.split(',')[1], 'base64')); console.log(r.info.join(' | '));
