// The voices of the alley, Tico Rico's and Dapper Dayo's: which line, how loud from where you stand, and what the mouth does. Each voice is a file of its own that's only fetched
// when it's needed: Dayo's when somebody comes into the alley, and Tico's and Dayo's rude lines only for somebody who told the server they are 18 or older. It all goes through an output of its own, like the sounds of a fight, so it
// can't get into anybody's recording.
import { LINES, DAYO, ROUGH } from './lines.js'; import { lips, pursed } from './telling.js';
const VOICES = { tico: { lines: LINES, get: () => import('./voice.js') }, dayo: { lines: DAYO, get: () => import('./dayo-voice.js') }, rough: { lines: ROUGH, get: () => import('./rough-voice.js') } };
let context = null; const ready = {}, data = {};
export const wake = () => { context ??= new AudioContext({ latencyHint: 'balanced' }); if (context.state === 'suspended') context.resume().catch(() => {}); return context; };
const whose = id => Object.hasOwn(DAYO, id) ? 'dayo' : Object.hasOwn(ROUGH, id) ? 'rough' : 'tico';
/** Whose mouth it comes from. */
export const saidBy = id => whose(id) === 'tico' ? 'tico' : 'dayo';
/** Gets one of the voices. Without a sound card they still talk: the words are written down. */
export function fetchVoice(who = 'tico') { return ready[who] ??= VOICES[who].get().then(async ({ VOICE, SPOTS, CUES = {} }) => { const bytes = Uint8Array.from(atob(VOICE), c => c.charCodeAt(0)), buffer = await wake().decodeAudioData(bytes.buffer); data[who] = { buffer, spots: SPOTS, cues: CUES }; }).catch(() => {}); }
export const secondsOf = id => { const who = whose(id); return data[who]?.spots[id]?.[1] ?? 1 + VOICES[who].lines[id].length * 0.058; };
/** Starts a line. Gives { id, who, secs, words, times: when each word starts, level(seconds in), mouth(seconds in), place(loud, side), stop() }. */
export function speak(id, loud = 1, side = 0) {
  const who = whose(id), voice = data[who], secs = secondsOf(id), spot = voice?.spots[id], cues = voice?.cues[id], rate = voice?.buffer.sampleRate, wave = voice?.buffer.getChannelData(0); let source = null, gain = null, pan = null;
  if (spot) try { wake(); source = context.createBufferSource(); gain = context.createGain(); pan = context.createStereoPanner(); source.buffer = voice.buffer; source.connect(gain).connect(pan).connect(context.destination); gain.gain.value = loud; pan.pan.value = side; source.start(0, spot[0], spot[1]); } catch { source = null; }
  const level = t => { if (!spot) return 0.35 + 0.35 * Math.sin(t * 19) * Math.sin(t * 5.3); const from = Math.floor((spot[0] + t) * rate); let sum = 0; for (let i = from; i < from + 900; i += 6) sum += (wave[i] ?? 0) ** 2; return Math.min(1, Math.sqrt(sum / 150) * 4.2); };
  return { id, who: saidBy(id), secs, words: VOICES[who].lines[id], times: cues?.[0] ?? null, level,
    mouth: spot ? lips(wave, rate, spot[0], secs, cues?.[1], pursed(VOICES[who].lines[id], cues?.[0], secs)) : t => t < secs ? [level(t), level(t) * (0.35 + 0.35 * Math.sin(t * 7.7)), level(t) * (0.4 + 0.4 * Math.sin(t * 6.1 + 2))] : [0, 0, 0],
    place(l, s) { if (gain) { gain.gain.setTargetAtTime(l, context.currentTime, 0.08); pan.pan.setTargetAtTime(s, context.currentTime, 0.08); } },
    stop() { try { source?.stop(); } catch { /* it was over already */ } } };
}
/** One of your CDs in Dayo's stereo: only you hear it, from where the stereo stands. */
export function spin(blob, ended) {
  const c = wake(), url = URL.createObjectURL(blob), song = new Audio(url), gain = c.createGain(), pan = c.createStereoPanner(), ear = c.createAnalyser(), wave = new Uint8Array(512); let over = false, slow = 0; ear.fftSize = 512; gain.gain.value = 0; c.createMediaElementSource(song).connect(ear).connect(gain).connect(pan).connect(c.destination);
  const stop = () => { if (over) return; over = true; song.pause(); song.removeAttribute('src'); gain.disconnect(); pan.disconnect(); URL.revokeObjectURL(url); ended?.(); }; song.onended = stop; song.onerror = () => { if (!over) { stop(); } };
  return { started: song.play(), stop, place(l, s) { gain.gain.setTargetAtTime(l, c.currentTime, 0.12); pan.pan.setTargetAtTime(s, c.currentTime, 0.12); },
    /** How hard the music hits just now, 0 to 1. */
    beat() { ear.getByteTimeDomainData(wave); let top = 0; for (const v of wave) top = Math.max(top, Math.abs(v - 128) / 128); slow += (top - slow) * 0.06; return Math.max(0, Math.min(1, (top - slow * 0.8) * 2.4)); } };
}
