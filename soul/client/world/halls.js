// Two rooms for the party games. Soul Lanes has the pool table, the lanes, the board, the wall for dice and the music games;
// Soul Speedway is the garage where kart races start. Built like the rooms in rooms.js.
import { Room, shell, door, rows, cityWindow } from './rooms.js'; import { plain, glow, surface } from './textures.js'; import { poolLamp } from './partymodels.js'; import { dressLanes, dressSpeedway } from './look/rooms.js'; import { PAINT } from '../play/ink.js';
const { PI } = Math, RED = '#d93848', ICE = '#7fb0dc', GOLD = '#ffb35c', GREEN = '#63d6a2', PLUM = '#b48ce0', places = room => (game, x, z, words, colour) => room.doors.push({ x, z, to: null, game, words, colour });

export function buildLanes() {
  const room = new Room('lanes'), w = 11.5, d = 8, h = 3.7, k = room.fixed, play = places(room);
  shell(room, w, d, h, 'plasterWall', 'walnutFloor', { feature: 'fabricWall', over: 'walnutFloor', tint: '#a08c80', overTint: '#80705f' });
  rows(room, [['bowlinglanes', -7.6, -4.1], ['ballreturn', -5.35, -0.1], ['pooltable', 0, -3.4], ['dartwall', 5.2, -d + 0.1], ['dicewall', w - 0.08, -3.4, -PI / 2],
    ['listening', w - 0.5, 0.7, -PI / 2, { t: 'sample', c: RED }], ['listening', w - 0.5, 3.1, -PI / 2, { t: 'pads', c: GREEN }], ['listening', w - 0.5, 5.5, -PI / 2, { t: 'flip', c: GOLD }], ['listening', -w + 0.5, 3.0, PI / 2, { t: 'bars', c: ICE }], ['listening', -w + 0.5, 5.4, PI / 2, { t: 'ghost', c: PLUM }],
    ['couch', -2.4, 3.4, PI / 2, { c: '#6b444c' }], ['couch', 2.4, 3.4, -PI / 2, { c: '#4a5a6b' }], ['table', 0, 3.4], ['plant', -w + 0.6, 7.4], ['plant', w - 0.6, 7.4], ['neon', 0, -d + 0.1, 0, { t: 'soul lanes', c: RED }]], RED);
  poolLamp(k, 2.2, 0, -3.4, h);
  room.spot('#ffdcb8', 95, 0, h - 0.1, -1.9, 0, -3.4, 0.85, true); room.spot('#ffe6cc', 80, 5.2, h - 0.1, -4.6, 5.2, -d, 0.6); room.spot('#fff0dc', 80, -7.6, h - 0.1, 0.6, -7.6, -3.5, 0.8); room.spot('#ffdcb8', 60, 0, h - 0.1, 5.2, 0, 3.2, 0.95); room.light(RED, 14, 9.6, 2.4, -3.4, 6); room.light(ICE, 12, 9.8, 2.5, 3.2, 8); room.light(PLUM, 12, -9.8, 2.5, 4.2, 7); room.light('#fff0dc', 20, -7.6, 2.6, -5.2, 7); room.light(GOLD, 14, 0, 2.8, 2.6, 9);
  play('bowling', -7.6, 1.2, 'Bowling', RED); play('pool', 0, -1.5, 'Pool', RED); play('darts', 5.2, -5.2, 'Darts', GREEN); play('ceelo', w - 1.9, -3.4, 'Cee-lo', GOLD); play('sample', w - 1.7, 0.7, 'Name That Sample', RED); play('pads', w - 1.7, 3.1, 'Beat Pads', GREEN); play('flip', w - 1.7, 5.5, 'Flip It', GOLD); play('bars', -w + 1.7, 3.0, 'Finish the Bar', ICE); play('ghost', -w + 1.7, 5.4, 'Who’s the Ghostwriter', PLUM);
  room.doors.push(door(room, -4.6, d - 0.001, PI, 'arcade', 'Soul Arcade', RED), door(room, 4.6, d - 0.001, PI, 'karts', 'Soul Speedway', ICE), door(room, 7.6, d - 0.001, PI, 'club', 'Soul Club', '#e0303f'));
  dressLanes(room); room.mood = { ambient: 0.32, sky: '#c3ccd8', exposure: 1.16 }; room.spawn = { x: 3.6, z: 6.3, a: PI }; room.settle(); return room;
}

export function buildSpeedway() {
  const room = new Room('karts'), w = 9.5, d = 6.5, h = 4.2, k = room.fixed, play = places(room);
  shell(room, w, d, h, 'brickWall', 'concreteFloor', { gaps: [['front', -6.5, 6.5, 0.9, 3.5]], over: 'walnutFloor', tint: '#b0a6a0', overTint: '#625952' }); cityWindow(room, -6.5, 6.5, 0.9, 3.5, -d, 'overcast', 1.1);
  rows(room, [['gokart', -5.7, -1.9, 0.5, { c: PAINT[0] }], ['gokart', -2.0, -2.5, 0.2, { c: PAINT[1] }], ['gokart', 2.0, -2.5, -0.2, { c: PAINT[2] }], ['gokart', 5.7, -1.9, -0.5, { c: PAINT[3] }], ['neon', w - 0.05, 0, -PI / 2, { t: 'start your engines', c: RED }], ['couch', -w + 0.7, 2.6, PI / 2, { c: '#4a5a6b' }], ['coffee', -w + 0.45, 5.2, PI / 2], ['plant', w - 0.7, -5.6], ['plant', -w + 0.7, -5.6]], RED);
  // Tyres in stacks, a chequered strip on the floor and a rail to lean on.
  for (const [x, z, n] of [[8.6, 3.2, 4], [8.6, 4.0, 3], [-8.7, -3.4, 4]]) for (let i = 0; i < n; ++i) { k.tube(0.33, 0.19, plain(i % 2 ? '#b32c3b' : '#15181b', 0.85), x, i * 0.2, z, 0.33, 22); } for (let i = 0; i < 30; ++i) for (let r = 0; r < 2; ++r) k.box(0.4, 0.006, 0.4, plain((i + r) % 2 ? '#e8ecee' : '#16191c', 0.7), -5.8 + i * 0.4, 0, 0.3 + r * 0.4, 0);
  k.rod([-6.6, 1.02, -5.9], [6.6, 1.02, -5.9], 0.03, surface('metal')); for (let x = -6.6; x < 6.7; x += 2.2) k.rod([x, 0, -5.9], [x, 1.02, -5.9], 0.025, surface('metal'));
  for (const x of [-4, 0, 4]) { k.box(2.8, 0.05, 0.14, plain('#101115', 0.4), x, h - 0.5, -1.5, 0.01); k.box(2.7, 0.012, 0.1, glow('#fff1e0', 7), x, h - 0.512, -1.5, 0); }
  room.spot('#ffe2c4', 95, -2.8, h - 0.2, 1.2, -3.2, -2.2, 1.0, true); room.spot('#ffe2c4', 95, 2.8, h - 0.2, 1.2, 3.2, -2.2, 1.0, true); room.light('#cfe0ec', 22, 0, 2.6, -5, 11); room.light(RED, 13, 7.6, 2.6, 0, 7); room.light(GOLD, 12, 0, 3, 4.4, 9);
  play('karts', 0, 1.5, 'Kart racing', RED); room.doors.push(door(room, -3.4, d - 0.001, PI, 'lanes', 'Soul Lanes', RED), door(room, 3.4, d - 0.001, PI, 'arcade', 'Soul Arcade', ICE)); dressSpeedway(room); room.mood = { ambient: 0.3, sky: '#dcd6cf', exposure: 1.08 }; room.spawn = { x: 1.2, z: 4.6, a: PI }; room.settle(); return room;
}
