// What a drink, one of Tico Rico's things, too much of either, or a craving does to your own view and walk. Only the person who had it sees any of it, only for a short while, and
// only somebody who told the server they are 18 or older. All of it is a cartoon: nothing flashes faster than twice a second, and Settings turns it down to colours or off.
import * as THREE from 'three';
import { plain, picture } from '../world/textures.js'; import { addMove } from '../characters/character.js';
const { PI, sin, cos, min, max, exp, abs } = Math, clamp = (x, a = 0, b = 1) => max(a, min(b, x)), soft = x => { x = clamp(x); return x * x * (3 - 2 * x); }, V = (x = 0, y = 0, z = 0) => new THREE.Vector3(x, y, z);

/** Everything that can be turned up. The first row moves the picture, the second colours it, the third moves you. */
const NONE = { double: 0, wave: 0, ripple: 0, drip: 0, heat: 0, blur: 0, trail: 0, pulse: 0, split: 0, spin: 0,
  sat: 0, hue: 0, contrast: 0, light: 0, tint: 0, r: 1, g: 1, b: 1, edge: 0, er: 0, eg: 0, eb: 0,
  roll: 0, bob: 0, shake: 0, hiccup: 0, drift: 0, speed: 0, wide: 0 };
const MOVES = ['double', 'wave', 'ripple', 'drip', 'heat', 'trail', 'pulse', 'spin', 'roll', 'bob', 'shake', 'hiccup', 'drift', 'wide'];
/** Name, how it feels in a few words, what floats about, and how far everything is turned up. No two are alike. */
export const FEELS = {
  lager: { name: 'Low End Lager', how: 'Hiccups and bubbles', bits: 'bubble', set: { hiccup: 1, wave: 0.25, tint: 0.22, r: 1.12, g: 0.98, b: 0.72, light: 0.06, roll: 0.25 } },
  red: { name: 'Velvet Verse', how: 'Everything’s rosy', bits: 'heart', set: { tint: 0.42, r: 1.16, g: 0.78, b: 0.88, blur: 0.45, light: 0.1, edge: 0.55, er: 0.5, eg: 0.05, eb: 0.16, roll: 0.5, sat: 0.15 } },
  bubbly: { name: 'Gold Plaque', how: 'Light feet, gold sparkles', bits: 'spark', set: { light: 0.16, tint: 0.24, r: 1.14, g: 1.04, b: 0.74, bob: 1, speed: 0.12, sat: 0.2 } },
  rye: { name: 'Reverb Rye', how: 'Everything echoes', bits: 'note', set: { trail: 0.9, tint: 0.3, r: 1.1, g: 0.9, b: 0.66, contrast: 0.12, edge: 0.4, er: 0.16, eg: 0.07, eb: 0.01, roll: 0.35 } },
  shot: { name: 'Hot Take', how: 'A jolt of heat', bits: 'flame', set: { heat: 1, tint: 0.34, r: 1.24, g: 0.86, b: 0.62, contrast: 0.2, sat: 0.35, edge: 0.7, er: 0.85, eg: 0.2, eb: 0.02, pulse: 0.5, speed: 0.1 } },
  blue: { name: 'Blue Note', how: 'Under water', bits: 'fish', set: { ripple: 1, tint: 0.7, r: 0.4, g: 0.95, b: 1.5, edge: 0.7, er: 0.01, eg: 0.17, eb: 0.42, speed: -0.18, bob: 0.6 } },
  weed: { name: 'Hooligan Kush', how: 'Slow, green and hungry', bits: 'snack', set: { speed: -0.38, wave: 0.55, tint: 0.4, r: 0.86, g: 1.14, b: 0.76, blur: 0.25, edge: 0.75, er: 0.5, eg: 0.6, eb: 0.46, sat: 0.15, bob: 0.5 } },
  blow: { name: 'Flaunt Snow', how: 'Fast, cold and sharp', bits: 'bolt', set: { speed: 0.25, contrast: 0.42, tint: 0.3, r: 0.9, g: 1, b: 1.18, light: 0.08, shake: 0.8, pulse: 1, split: 0.8, edge: 0.45, er: 0.85, eg: 0.93, eb: 1, wide: 0.6, sat: -0.2 } },
  percs: { name: 'Pulse 30s', how: 'Every colour at once', bits: 'smile', set: { hue: 1, sat: 0.65, blur: 0.4, light: 0.1, spin: 1, split: 0.6, speed: -0.12, edge: 0.4, er: 0.9, eg: 0.5, eb: 0.95 } },
  lean: { name: 'Morph Syrup', how: 'Purple, and everything drips', bits: 'drop', set: { drip: 1, trail: 0.8, speed: -0.5, tint: 0.55, r: 0.98, g: 0.66, b: 1.28, edge: 0.6, er: 0.22, eg: 0.02, eb: 0.36, roll: 0.6, drift: 0.3 } } };
const CRAVING = { sat: -0.8, contrast: 0.12, shake: 0.5, edge: 0.85, er: 0.03, eg: 0.03, eb: 0.05, light: -0.1, speed: -0.1 };
/** How drunk somebody is, in words. */
export const drunkWords = n => n < 0.4 ? null : n < 1.4 ? 'Buzzed' : n < 2.8 ? 'Tipsy' : n < 4.2 ? 'Drunk' : 'Hammered';
/** How drunk that is by now: it sinks by one step in 70 seconds. */
export const drunkNow = feel => feel ? max(0, feel.drunk - (Date.now() - feel.since) / 70000) : 0;
/** What's going on right now, strongest first: { what, left (seconds) }, and whether a craving is. */
export function goingOn(feel) { if (!feel) return { on: [], craving: 0, drunk: 0 }; const t = Date.now() - feel.since, c = feel.craving; return { on: feel.on.filter(o => t >= o.in && t < o.left).map(o => ({ what: o.what, left: (o.left - t) / 1000 })).sort((a, b) => b.left - a.left), craving: c && t >= c.in && t < c.left ? (c.left - t) / 1000 : 0, drunk: drunkNow(feel) }; }
/** 'full', 'colours' or 'off'. Nobody who asked their computer for less movement gets any without choosing it here. */
export const modeOf = settings => settings?.feels || (matchMedia('(prefers-reduced-motion: reduce)').matches ? 'colours' : 'full');

addMove('unsteady', (p, t, s) => { const k = s.unsteady ?? 0, a = sin(t * 1.35), b = sin(t * 0.83 + 1); p.turn('hips', 0, 0, a * 0.05 * k); p.turn('spine', b * 0.07 * k, 0, a * 0.11 * k); p.turn('chest', 0.05 * k, b * 0.08 * k, a * 0.06 * k); p.turn('head', 0.12 * k + b * 0.08 * k, 0, -a * 0.2 * k); });

const SHADER = { vertexShader: 'varying vec2 at; void main() { at = uv; gl_Position = vec4( position.xy, 0., 1. ); }', fragmentShader: `
  varying vec2 at; uniform sampler2D now, before; uniform float t, tall, echo, wave, ripple, drip, heat, blur, pulse, split, spin, sat, hue, contrast, light, tint, edge; uniform vec2 twin; uniform vec3 tone, rim;
  vec3 look( vec2 p ) { return texture2D( now, clamp( p, .001, .999 ) ).rgb; }
  void main() {
    vec2 p = at, c = at - .5; float far = dot( c, c );
    p = .5 + c * ( 1. - pulse );
    { float a = spin * far * sin( t * .55 ) * 1.1; vec2 q = ( p - .5 ) * vec2( tall, 1. ); q = mat2( cos( a ), -sin( a ), sin( a ), cos( a ) ) * q; p = .5 + q / vec2( tall, 1. ); }
    p += wave * vec2( sin( p.y * 7. + t * 1.2 ), cos( p.x * 6. + t * .95 ) ) * .011;
    p += ripple * vec2( sin( p.y * 17. + t * 2.1 ) + .5 * sin( p.y * 31. - t * 1.6 ), cos( p.x * 15. + t * 1.8 ) + .5 * sin( ( p.x + p.y ) * 23. + t * 1.3 ) ) * .0052;
    p.x += heat * sin( p.y * 64. - t * 7. ) * .0034 * ( 1.15 - p.y ); p.y += heat * sin( p.x * 40. + t * 4. ) * .0016;
    { float run = .5 + .5 * sin( p.x * 19. + 2.4 * sin( p.x * 6.3 ) + t * .22 ); p.y += drip * run * run * ( .5 + .5 * sin( t * .35 + p.x * 9. ) ) * .085 * ( 1.12 - p.y ); }
    vec3 k = look( p ); vec2 off = c * split * .02;
    if ( split > .002 ) k = vec3( look( p + off ).r, k.g, look( p - off ).b );
    if ( blur > .002 ) { vec3 s = k; float w = blur * ( .0025 + far * .02 ); for ( int i = 0; i < 8; ++i ) { float a = float( i ) * .7854; s += look( p + vec2( cos( a ) / tall, sin( a ) ) * w * ( mod( float( i ), 2. ) > .5 ? 1. : .55 ) ); } s /= 9.; k = max( mix( k, s, .75 ), s * 1.02 ); }
    if ( abs( twin.x ) + abs( twin.y ) > .0003 ) k = mix( k, look( p + twin ), .46 );
    if ( abs( hue ) > .002 ) { float a = hue + far * hue * 2.; vec3 n = vec3( .57735 ); k = k * cos( a ) + cross( n, k ) * sin( a ) + n * dot( n, k ) * ( 1. - cos( a ) ); }
    k = mix( vec3( dot( k, vec3( .2126, .7152, .0722 ) ) ), k, 1. + sat ); k = ( k - .16 ) * ( 1. + contrast ) + .16; k = mix( k, k * tone / max( .5, dot( tone, vec3( .2126, .7152, .0722 ) ) ) + tone * tone * .07, tint ); k *= 1. + light;
    k = mix( k, rim * ( .55 + .45 * dot( k, vec3( .33 ) ) ), edge * smoothstep( .1, .52, far * ( 1. + .12 * sin( t * 1.1 + at.x * 5. ) ) ) );
    if ( echo > .002 ) k = mix( k, texture2D( before, .5 + c * .994 ).rgb, echo );
    gl_FragColor = vec4( clamp( k, 0., 1. ), 1. ); }` };

// What floats about -----------------------------------------------------------------------------------------------------------
const ink = (g, colour, wide = 5) => { g.strokeStyle = colour; g.lineWidth = wide; g.lineJoin = g.lineCap = 'round'; }, path = (g, d, fill, line) => { const p = new Path2D(d); g.fillStyle = fill; g.fill(p); if (line) { ink(g, line); g.stroke(p); } }, dot = (g, x, y, r, fill) => { g.beginPath(); g.arc(x, y, r, 0, 7); g.fillStyle = fill; g.fill(); };
const DRAW = {
  bubble(g) { const l = g.createRadialGradient(52, 48, 4, 64, 64, 52); l.addColorStop(0, 'rgba(255,255,255,.75)'); l.addColorStop(0.45, 'rgba(255,230,160,.18)'); l.addColorStop(1, 'rgba(255,240,200,.55)'); dot(g, 64, 64, 50, l); ink(g, 'rgba(255,250,230,.9)', 4); g.beginPath(); g.arc(64, 64, 50, 0, 7); g.stroke(); g.beginPath(); g.arc(64, 64, 38, 3.5, 4.5); g.stroke(); },
  heart(g) { path(g, 'M64 112C20 78 12 58 12 42 12 24 26 14 40 14c11 0 20 6 24 16 4-10 13-16 24-16 14 0 28 10 28 28 0 16-8 36-52 70z', '#ff4f74', '#fff0f3'); g.globalAlpha = 0.6; dot(g, 38, 38, 8, '#fff'); },
  spark(g) { const l = g.createRadialGradient(64, 64, 2, 64, 64, 60); l.addColorStop(0, 'rgba(255,224,140,.75)'); l.addColorStop(1, 'rgba(255,200,90,0)'); g.fillStyle = l; g.fillRect(0, 0, 128, 128); path(g, 'M64 6C68 48 80 60 122 64 80 68 68 80 64 122 60 80 48 68 6 64 48 60 60 48 64 6z', '#fff3c4'); },
  note(g) { path(g, 'M46 92V26l58-14v66', 'rgba(0,0,0,0)', '#ffd9a0'); ink(g, '#ffd9a0', 9); g.stroke(new Path2D('M46 92V26l58-14v66')); g.stroke(new Path2D('M46 40l58-14')); dot(g, 34, 94, 15, '#ffd9a0'); dot(g, 92, 80, 15, '#ffd9a0'); },
  flame(g) { path(g, 'M66 6c6 26 40 38 40 72 0 26-18 44-42 44S22 104 22 78c0-18 12-26 16-42 8 6 12 14 12 22C62 46 68 28 66 6z', '#ff7a1f'); path(g, 'M66 58c2 14 18 20 18 38 0 14-9 22-20 22s-20-8-20-22c0-14 14-20 22-38z', '#ffd65a'); },
  fish(g) { path(g, 'M14 64C30 34 70 30 92 56L118 36v56L92 72C70 98 30 94 14 64z', '#ff9d2e', '#fff3dc'); path(g, 'M52 40c8 14 8 34 0 48h14c8-14 8-34 0-48z', '#fff3dc'); dot(g, 34, 58, 7, '#fff'); dot(g, 32, 58, 3.6, '#17181c'); },
  snack(g) { dot(g, 64, 64, 54, '#c98544'); path(g, 'M64 14c28 0 50 22 50 48 0 10-8 6-12 14s-10 2-16 10-14 0-22 6-14-4-22-6-10-4-16-12-12-4-12-14C14 36 36 14 64 14z', '#ff86b8'); dot(g, 64, 62, 18, '#5b7a44'); for (const [x, y, a, c] of [[38, 40, 0.4, '#fff'], [64, 28, 1.4, '#ffe14d'], [92, 44, 2.2, '#7fd8ff'], [30, 66, 1, '#7fd8ff'], [98, 68, 0.2, '#fff'], [46, 88, 2, '#ffe14d'], [82, 86, 0.8, '#fff']]) { ink(g, c, 6); g.beginPath(); g.moveTo(x - cos(a) * 5, y - sin(a) * 5); g.lineTo(x + cos(a) * 5, y + sin(a) * 5); g.stroke(); } },
  bolt(g) { path(g, 'M76 4L22 72h34L44 124l62-74H70z', '#f4fbff', '#58b8ff'); },
  smile(g) { dot(g, 64, 64, 56, '#fff'); dot(g, 64, 64, 50, '#ffd23f'); dot(g, 46, 52, 7, '#3a2a10'); dot(g, 82, 52, 7, '#3a2a10'); ink(g, '#3a2a10', 7); g.beginPath(); g.arc(64, 62, 28, 0.35, PI - 0.35); g.stroke(); },
  drop(g) { path(g, 'M64 8c14 34 38 48 38 74 0 22-16 38-38 38S26 104 26 82C26 56 50 42 64 8z', '#a64dff', '#ecd6ff'); g.globalAlpha = 0.7; dot(g, 50, 84, 8, '#fff'); },
  star(g) { path(g, 'M64 10l16 36 38 4-28 26 8 38-34-20-34 20 8-38L10 50l38-4z', '#ffe14d', '#fff'); } };
const bitMap = kind => { const m = picture('feel ' + kind, 128, 128, DRAW[kind]); m.colorSpace = THREE.SRGBColorSpace; return m; };
/** How each kind gets about. u goes from 0 to 1 over its life; x runs from -wide to wide and y from -1 to 1. */
const WAYS = {
  bubble: (o, u, w) => [o.a * w + sin(u * 9 + o.b * 6) * 0.05, -1.15 + u * 2.4, 0.05 + 0.06 * o.c], heart: (o, u, w) => [o.a * w + sin(u * 7 + o.b * 6) * 0.1, -1.15 + u * 2.3, 0.06 + 0.07 * o.c], spark: (o, u, w) => [o.a * w, o.b * 2 - 1 - u * 0.12, (0.05 + 0.1 * o.c) * sin(u * PI)], note: (o, u, w) => [(o.a * 0.8 + u * 0.25) * w, -0.9 + u * 1.7 + sin(u * 11) * 0.05, 0.07 + 0.05 * o.c],
  flame: (o, u, w) => [o.a * w + sin(u * 12 + o.b * 6) * 0.02, -1.08 + u * 0.5 * (0.6 + o.c), (0.13 + 0.12 * o.c) * (1 - u * 0.8)], fish: (o, u, w) => [(1.25 - u * 2.5) * w, (o.b * 2 - 1) * 0.8 + sin(u * 16 + o.c * 6) * 0.05, 0.08 + 0.09 * o.c], snack: (o, u, w) => [(-1.2 + u * 2.4) * w, (o.b * 2 - 1) * 0.75 + sin(u * 6 + o.c * 6) * 0.12, 0.08 + 0.08 * o.c],
  bolt: (o, u, w) => { const r = 0.55 + u * u * 1.2, a = o.b * PI * 2; return [cos(a) * r * w, sin(a) * r, 0.05 + 0.1 * u]; }, smile: (o, u, w) => { const a = o.b * PI * 2 + u * 2.2, r = 0.7 + 0.25 * sin(u * PI); return [cos(a) * r * w, sin(a) * r, (0.07 + 0.06 * o.c) * sin(u * PI)]; }, drop: (o, u, w) => [o.a * w, 1.12 - (u * u * 2.3), 0.07 + 0.07 * o.c],
  star: (o, u, w, t) => { const a = t * 1.5 + o.i * PI * 2 / 5; return [cos(a) * 0.42, 0.72 + sin(a) * 0.09, 0.05 + 0.018 * sin(a)]; } };
const LONG = { bubble: 5, heart: 6, spark: 1.6, note: 5, flame: 1.3, fish: 9, snack: 11, bolt: 1.2, smile: 4, drop: 3.4, star: 1 }, MANY = 12;

/** The monkey on your back: a small clay one that hangs on for as long as a craving does. */
export function monkey() {
  const g = new THREE.Group(), fur = plain('#7a4a2a', 0.85), skin = plain('#e0ad7c', 0.7), dark = plain('#17120f', 0.3), white = plain('#f7f3ea', 0.35), ball = (r, m, x, y, z, sx = 1, sy = 1, sz = 1, to = g) => { const o = new THREE.Mesh(new THREE.SphereGeometry(r, 22, 16), m); o.position.set(x, y, z); o.scale.set(sx, sy, sz); o.castShadow = true; to.add(o); return o; }, limb = (points, r, m = fur) => { const o = new THREE.Mesh(new THREE.TubeGeometry(new THREE.CatmullRomCurve3(points.map(p => V(...p))), 18, r, 10), m); o.castShadow = true; g.add(o); };
  ball(0.085, fur, 0, 0, 0, 1, 1.15, 0.9); ball(0.06, skin, 0, -0.005, 0.03, 0.9, 1.1, 0.95); const head = g.head = new THREE.Group(); head.position.set(0, 0.145, 0.015); g.add(head);
  ball(0.078, fur, 0, 0, 0, 1.05, 1, 1, head); ball(0.056, skin, 0, -0.014, 0.036, 1.1, 0.95, 0.85, head); ball(0.034, skin, 0, -0.034, 0.066, 1.25, 0.85, 0.8, head); for (const s of [-1, 1]) { ball(0.031, fur, s * 0.084, 0.008, 0, 1, 1, 0.5, head); ball(0.02, skin, s * 0.087, 0.008, 0.008, 1, 1, 0.5, head); ball(0.0175, white, s * 0.025, 0.016, 0.074, 1, 1.15, 0.6, head); ball(0.0082, dark, s * 0.023, 0.013, 0.085, 1, 1.1, 0.6, head); }
  const grin = new THREE.Mesh(new THREE.TorusGeometry(0.022, 0.0042, 8, 20, PI), dark); grin.position.set(0, -0.028, 0.092); grin.rotation.z = PI; head.add(grin); for (const s of [-1, 1]) { limb([[s * 0.07, 0.05, 0], [s * 0.12, 0.07, 0.05], [s * 0.1, 0.09, 0.13], [s * 0.05, 0.08, 0.17]], 0.02); ball(0.024, skin, s * 0.05, 0.08, 0.17); limb([[s * 0.05, -0.07, 0], [s * 0.12, -0.08, 0.06], [s * 0.12, -0.1, 0.13]], 0.022); ball(0.026, skin, s * 0.12, -0.1, 0.14, 0.8, 0.8, 1.2); } limb([[0, -0.07, -0.05], [0.03, -0.13, -0.12], [0.09, -0.1, -0.16], [0.1, -0.03, -0.14], [0.06, -0.02, -0.13]], 0.011); return g;
}

export class Effects {
  constructor(world) { this.world = world; this.feel = null; this.mode = 'full'; this.v = { ...NONE }; this.want = { ...NONE }; this.t = 0; this.much = 0; this.kinds = new Map(); this.feet = null; this.sway = { x: 0, y: 0 }; }
  set(feel, mode = 'full') { this.feel = feel; this.mode = mode; if (!feel) for (const k of this.kinds.values()) k.to = 0; }
  /** Once for every picture, before anybody walks. */
  step(dt) {
    const { feel, v, want, world } = this, was = this.t; this.t += dt; const now = feel && this.mode !== 'off' ? Date.now() - feel.since : 0, still = this.mode === 'colours', busy = !!(world.table || world.performing || world.sport?.busy || world.editing); Object.assign(want, NONE); let weight = 0; const tone = [0, 0, 0, 0], rim = [0, 0, 0, 0], bits = new Map();
    const add = (set, k) => { if (k <= 0.001) return; for (const n in set) if (!['r', 'g', 'b', 'er', 'eg', 'eb'].includes(n)) want[n] += set[n] * k; const a = (set.tint ?? 0) * k, e = (set.edge ?? 0) * k; tone[0] += (set.r ?? 1) * a; tone[1] += (set.g ?? 1) * a; tone[2] += (set.b ?? 1) * a; tone[3] += a; rim[0] += (set.er ?? 0) * e; rim[1] += (set.eg ?? 0) * e; rim[2] += (set.eb ?? 0) * e; rim[3] += e; weight += k; };
    const level = o => soft((now - o.in) / 2600) * soft((o.left - now) / 5200); let craving = 0, drunk = 0;
    if (now || feel && this.mode !== 'off') { for (const o of feel.on) { const one = FEELS[o.what], k = one ? level(o) * (o.much > 1 ? 1.25 : 0.95) : 0; add(one?.set ?? {}, k); if (k > 0.05) bits.set(one.bits, max(bits.get(one.bits) ?? 0, min(1, k))); } drunk = drunkNow(feel); const d = clamp(drunk / 5); add({ double: 1.15, roll: 1.5, drift: 1.1, blur: 0.1, light: 0.06, wave: 0.35, speed: -0.12 }, d * d * 0.5 + d * 0.5); if (drunk > 2.6) bits.set('star', clamp((drunk - 2.6) * 2)); if (feel.craving) { craving = level(feel.craving); add(CRAVING, craving); } }
    if (tone[3]) { want.r = tone[0] / tone[3]; want.g = tone[1] / tone[3]; want.b = tone[2] / tone[3]; } else Object.assign(want, { r: v.r, g: v.g, b: v.b }); if (rim[3]) { want.er = rim[0] / rim[3]; want.eg = rim[1] / rim[3]; want.eb = rim[2] / rim[3]; } else Object.assign(want, { er: v.er, eg: v.eg, eb: v.eb });
    want.sat = clamp(want.sat, -0.85, 0.8); want.tint = min(0.75, want.tint); want.edge = min(0.9, want.edge); want.contrast = min(0.5, want.contrast); want.light = clamp(want.light, -0.15, 0.2); want.speed = clamp(want.speed, -0.6, 0.28); want.trail = min(1, want.trail); want.double = min(1.1, want.double);
    if (still) for (const n of MOVES) want[n] = 0; if (still) want.speed = 0;
    // At a table, at an instrument or in a game it's turned down, so that cards and notes can still be read.
    if (busy) for (const n of [...MOVES, 'blur', 'split', 'tint', 'edge', 'hue', 'sat', 'contrast']) want[n] *= n === 'sat' || n === 'tint' || n === 'edge' ? 0.5 : 0.25;
    const e = 1 - exp(-dt * 2.2); for (const n in v) v[n] += (want[n] - v[n]) * e; this.much += ((weight > 0.004 ? 1 : 0) - this.much) * (1 - exp(-dt * 4)); const quiet = weight <= 0.004 && Object.keys(NONE).every(n => n.length < 3 || abs(v[n]) < 0.004); this.on = !quiet || this.kinds.size > 0; if (quiet) Object.assign(v, NONE, { r: v.r, g: v.g, b: v.b, er: v.er, eg: v.eg, eb: v.eb });
    for (const k of this.kinds.values()) k.to = 0; for (const [kind, k] of bits) { const o = this.kinds.get(kind) ?? { kind, now: 0, all: Array.from({ length: kind === 'star' ? 5 : MANY }, (_, i) => ({ i, u: Math.random(), a: Math.random() * 2 - 1, b: Math.random(), c: Math.random() })) }; o.to = k * (busy ? 0.45 : 1); this.kinds.set(kind, o); }
    // Feet: a step to the side now and then, slower or faster.
    const T = this.t; this.feet = abs(v.speed) > 0.01 || v.drift > 0.01 ? { speed: 1 + v.speed, turn: v.drift * 0.75 * (sin(T * 1.1) * 0.7 + sin(T * 0.47 + 2) * 0.6) } : null; this.craving = craving; this.drunk = this.mode === 'off' ? 0 : drunk;
    // How far a hiccup has got: up quickly, down again, every four seconds or so.
    const beat = 4.1; if (Math.floor(T / beat) !== Math.floor(was / beat)) this.hic = 0; this.hic = min(1, (this.hic ?? 1) + dt / 0.42); this.ride(dt, craving > 0.25 && this.mode !== 'off');
  }
  /** Your own body, when you see it from behind: it sways, and a monkey hangs on its back. From your own eyes the monkey looks round the corner. */
  ride(dt, on) {
    const { world } = this, me = world.people?.get(world.me), c = me?.avatar.character; if (c) { const k = this.mode === 'full' ? clamp((this.drunk - 0.8) / 3.2) + 0.35 * this.v.roll * 0.5 : 0, s = c.state; s.unsteady = (s.unsteady ?? 0) + (k - (s.unsteady ?? 0)) * (1 - exp(-dt * 3)); const play = s.unsteady > 0.03 && (me.avatar.pose ?? 0) < 2; if (play !== c.isPlaying('unsteady')) play ? c.play('unsteady', { over: true, fade: 0.5 }) : c.stop('unsteady', 0.5); }
    this.back = clamp((this.back ?? 0) + (on ? dt : -dt) / 0.7); if (!on && !this.back) { if (this.ape) { this.ape.removeFromParent(); this.ape.traverse(o => o.geometry?.dispose()); this.ape = null; world.prepare?.(); } return; }
    if (!this.ape) { this.ape = monkey(); this.ape.userData.living = true; world.scene.add(this.ape); world.prepare?.(); }
  }
  /** The monkey's place, once everybody has moved and the camera is where it will be. */
  perch() {
    const { ape, world, t: T } = this; if (!ape) return; const me = world.people?.get(world.me), c = me?.avatar.character, up = soft(this.back), cam = world.camera; ape.head.rotation.set(0.1 * sin(T * 1.7), 0.5 * sin(T * 0.9), 0.14 * sin(T * 1.3)); ape.visible = !(world.table || world.performing || world.sport?.busy || world.editing);
    if (me?.avatar.group.visible && c && !world.first) { const at = c.bone('chest').getWorldPosition(V()), a = me.avatar.group.rotation.y, back = V(-sin(a), 0, -cos(a)); ape.position.copy(at).addScaledVector(back, 0.19 * c.scale + (1 - up) * 0.25).add(V(0, 0.03 * c.scale - (1 - up) * 0.35 + 0.006 * sin(T * 2.2), 0)); ape.rotation.set(0, a, 0.05 * sin(T * 1.1)); ape.scale.setScalar(1.05 * c.scale); }
    else { ape.position.set(0.44 + (1 - up) * 0.3, -0.13 + 0.012 * sin(T * 2), -0.86).applyQuaternion(cam.quaternion).add(cam.position); ape.quaternion.copy(cam.quaternion).multiply(new THREE.Quaternion().setFromEuler(new THREE.Euler(0.05, -0.45, 0.3 + 0.05 * sin(T * 1.4)))); ape.scale.setScalar(0.9); }
  }
  /** After the camera has been put in its place: it leans, bobs, trembles and hiccups. */
  tilt(camera) {
    const { v, t: T } = this; if (!this.on || this.mode !== 'full') return; const s = this.sway; s.roll = v.roll * 0.05 * (sin(T * 0.92) + 0.5 * sin(T * 0.57 + 1.3)); s.x = v.roll * 0.02 * sin(T * 0.71 + 0.6) + v.shake * 0.0028 * (sin(T * 43) + sin(T * 31 + 1)) + v.hiccup * 0.05 * this.jump; s.y = v.roll * 0.026 * sin(T * 0.63) + v.shake * 0.0024 * (sin(T * 37 + 2) + sin(T * 29)); camera.position.y += v.bob * 0.022 * sin(T * 2.1) + v.hiccup * 0.045 * this.jump; camera.rotateY(s.y); camera.rotateX(s.x); camera.rotateZ(s.roll);
  }
  get jump() { const h = this.hic ?? 1; return h < 1 ? sin(min(1, h * 1.6) * PI) * (h < 0.625 ? 1 : 0.3) : 0; }
  build() {
    this.mat = new THREE.ShaderMaterial({ ...SHADER, uniforms: Object.fromEntries(['now', 'before', 't', 'tall', 'echo', 'wave', 'ripple', 'drip', 'heat', 'blur', 'pulse', 'split', 'spin', 'sat', 'hue', 'contrast', 'light', 'tint', 'edge'].map(n => [n, { value: n === 'now' || n === 'before' ? null : 0 }])), depthTest: false, depthWrite: false, toneMapped: false }); Object.assign(this.mat.uniforms, { twin: { value: new THREE.Vector2() }, tone: { value: V(1, 1, 1) }, rim: { value: V() } });
    this.quad = new THREE.Mesh(new THREE.PlaneGeometry(2, 2), this.mat); this.quad.frustumCulled = false; this.over = new THREE.Scene(); this.over.add(this.quad); this.flatly = new THREE.OrthographicCamera(-1, 1, 1, -1, -1, 1); this.sprites = [];
  }
  /** On top of the finished picture: takes it, bends and colours it, and lets things float across. */
  draw(dt) {
    if (!this.on || this.mode === 'off') { this.fresh = false; return; } if (!this.mat) this.build(); const { world: { renderer }, v, mat: { uniforms: u }, t: T } = this, size = renderer.getDrawingBufferSize(new THREE.Vector2()), w = size.x, h = size.y; if (!w || !h) return;
    if (this.w !== w || this.h !== h) { this.now?.dispose(); this.before?.dispose(); for (const n of ['now', 'before']) { const m = this[n] = new THREE.FramebufferTexture(w, h); m.minFilter = m.magFilter = THREE.LinearFilter; m.generateMipmaps = false; } this.w = w; this.h = h; this.fresh = false; }
    renderer.setRenderTarget(null); renderer.copyFramebufferToTexture(this.now); const wide = w / h; for (const n of ['wave', 'ripple', 'drip', 'heat', 'blur', 'split', 'spin', 'sat', 'contrast', 'light', 'tint', 'edge']) u[n].value = v[n]; u.now.value = this.now; u.before.value = this.before; u.t.value = T; u.tall.value = wide; u.tone.value.set(v.r, v.g, v.b); u.rim.value.set(v.er, v.eg, v.eb);
    u.hue.value = v.hue * 0.75 * sin(T * 0.8); u.pulse.value = v.pulse * 0.016 * (0.5 + 0.5 * sin(T * PI * 2 * 1.4)) + v.wide * 0.02; u.echo.value = this.fresh ? clamp(v.trail) * 0.88 ** max(1, dt * 60) : 0; const d = v.double * 0.034; u.twin.value.set(d * cos(T * 0.7) / wide * 1.4, d * 0.4 * sin(T * 0.93));
    // The floating things.
    this.flatly.left = -wide; this.flatly.right = wide; this.flatly.updateProjectionMatrix(); let i = 0; const still = this.mode === 'colours';
    for (const [kind, k] of this.kinds) { k.now += (k.to - k.now) * (1 - exp(-dt * 1.6)); if (!k.to && k.now < 0.02) { this.kinds.delete(kind); continue; } for (const o of k.all) { o.u += dt / LONG[kind] / (0.75 + o.c * 0.5) * (still ? 0.4 : 1); if (o.u > 1) { o.u -= 1; o.a = Math.random() * 2 - 1; o.b = Math.random(); o.c = Math.random(); } const s = this.sprites[i] ??= (() => { const q = new THREE.Sprite(new THREE.SpriteMaterial({ transparent: true, depthTest: false, depthWrite: false, toneMapped: false })); this.over.add(q); return q; })(), [x, y, r] = WAYS[kind](o, o.u, wide, T); ++i; s.visible = true; if (s.material.map !== bitMap(kind)) { const had = !!s.material.map; s.material.map = bitMap(kind); if (!had) s.material.needsUpdate = true; } s.position.set(x, y, 0); s.scale.setScalar(max(0.001, r * 2)); s.renderOrder = 2; s.material.rotation = kind === 'star' ? T : ['snack', 'smile', 'heart', 'note'].includes(kind) ? sin(o.u * 8 + o.b * 6) * 0.35 : 0; s.material.opacity = k.now * soft(o.u * 8) * soft((1 - o.u) * 6) * 0.92 || (kind === 'star' ? k.now : 0); } }
    for (; i < this.sprites.length; ++i) this.sprites[i].visible = false; const clear = renderer.autoClear; renderer.autoClear = false; const shadows = renderer.shadowMap.autoUpdate; renderer.shadowMap.autoUpdate = false;
    // The echo is kept without the floating things, or every bubble would leave a tail.
    this.quad.visible = true; for (const s of this.sprites) s.userData.was = s.visible, s.visible = false; renderer.render(this.over, this.flatly); if (v.trail > 0.01) { renderer.copyFramebufferToTexture(this.before); this.fresh = true; } else this.fresh = false; this.quad.visible = false; for (const s of this.sprites) s.visible = s.userData.was; renderer.render(this.over, this.flatly); renderer.autoClear = clear; renderer.shadowMap.autoUpdate = shadows;
  }
  dispose() { this.ape?.traverse(o => o.geometry?.dispose()); this.now?.dispose(); this.before?.dispose(); this.mat?.dispose(); this.quad?.geometry.dispose(); for (const s of this.sprites ?? []) s.material.dispose(); }
}
