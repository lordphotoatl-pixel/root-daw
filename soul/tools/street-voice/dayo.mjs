import { KokoroTTS } from 'kokoro-js'; import { env } from '@huggingface/transformers'; import { mkdirSync } from 'node:fs'; import { LINES, DAYO, SPOKEN } from './lines.mjs';
env.allowRemoteModels = false; env.localModelPath = process.cwd() + '/models/'; const [voice, speed, dir, ...only] = process.argv.slice(2); mkdirSync(dir, { recursive: true });
const tts = await KokoroTTS.from_pretrained('kokoro', { dtype: 'q8', device: 'cpu' });
for (const [id, words] of Object.entries({ ...LINES, ...DAYO })) if (!only.length || only.includes(id)) { const a = await tts.generate((SPOKEN[id] ?? words).replaceAll('’', "'"), { voice, speed: +speed }); await a.save(`${dir}/${id}.wav`); }
