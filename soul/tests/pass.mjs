// Hands a small file from one of GitHub's computers to another through a draft that nobody else sees: node pass.mjs <draft> put|get <file>
import path from 'node:path';
import { spawnSync } from 'node:child_process';
const [draft, how, file] = process.argv.slice(2), gh = (...x) => spawnSync('gh', x, { stdio: how === 'put' ? 'inherit' : 'ignore' }).status ?? 1;
process.exit(how === 'put' ? gh('release', 'create', draft, file, '--draft', '--title', 'A link for a test', '--notes', 'It works for a few minutes.') : gh('release', 'download', draft, '--pattern', path.basename(file), '--output', file, '--clobber'));
