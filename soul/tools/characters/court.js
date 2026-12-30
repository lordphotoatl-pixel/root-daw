// A strip of pictures of one play, with the real rules and the real view but no server: for looking at how basketball moves.
import * as THREE from 'three';
import { RoomEnvironment } from 'three/examples/jsm/environments/RoomEnvironment.js';
import { Match } from '../../server/sports/match.mjs'; import { Game } from '../../client/sports/view.js'; import { buildCourt } from '../../client/sports/rooms.js'; import { Character, load, lookFor } from '../../client/characters/character.js'; import { lightPeople } from '../../client/characters/light.js';
let clock = 1000; performance.now = () => clock;
/** play: { set, tell, ms: from-to-every, camera, own } — see the shots in court.html.mjs. */
window.shoot = async ({ w = 1800, h = 420, across = 6, down = 1, plays }) => {
  await load(); const canvas = document.querySelector('canvas'), r = new THREE.WebGLRenderer({ canvas, antialias: true, preserveDrawingBuffer: true }); r.setSize(w, h * down); r.toneMapping = THREE.ACESFilmicToneMapping; r.shadowMap.enabled = true; r.shadowMap.type = THREE.PCFSoftShadowMap; r.setScissorTest(true);
  const scene = new THREE.Scene(); scene.background = new THREE.Color('#39434b'); scene.environment = new THREE.PMREMGenerator(r).fromScene(new RoomEnvironment(), 0.04).texture; scene.environmentIntensity = 0.45; const room = buildCourt(); scene.add(room.group, new THREE.HemisphereLight('#c3d2de', '#554a44', 0.9)); lightPeople({ sky: '#c3d2de', accent: '#d93848', much: 1 }); Character.detail = 'high';
  const info = []; let n = 0;
  for (const play of plays) {
    let seed = play.seed ?? 1; const random = () => { seed = (seed * 16807) % 2147483647; return seed / 2147483647; }, at = play.attrs ?? 80, attrs = { strength: at, stamina: at, speed: at, agility: at, jumping: at }, people = play.people ?? ['Dex 4', 'Mira 3'];
    const m = new Match({ target: 21, random, players: people.map((id, i) => ({ id, name: id, team: i % 2, attrs })) }), cam = new THREE.PerspectiveCamera(play.fov ?? 34, w / across / h, 0.05, 80), world = { scene, camera: cam, flat: false, qualityName: 'high', room };
    const g = new Game({ me: play.own ? people[0] : 'nobody', people: people.map((id, i) => ({ id, avatar: { ...lookFor({}, id), ...play.looks?.[i] } })), world, watching: !play.own, attrs }); g.quiet = true; g.cast({ court: 'half', players: people.map((id, i) => ({ id, name: '', team: i % 2 })), looks: null }, 'match');
    while (m.phase !== 'live') m.step(); m.line_up(0, 0.01); m.step(); const [a, b] = people.map(id => m.players.get(id)); if (!a.ball) { m.hold(a, m.balls[0]); m.mustClear = false; } new Function('m', 'a', 'b', play.set ?? '')(m, a, b); const tell = new Function('m', 'a', 'b', 't', 's', play.tell ?? ''), s = {}; m.take();
    const [from, to, every] = play.ms, t0 = m.now; let next = from, tick = 0, start = clock, want = { x: 0, z: 0 };
    for (let t = 0; t <= to + 1; t += 1000 / 60) {
      clock = start + t; if (t - tick * 1000 / 30 >= 0) { tick++; want = tell(m, a, b, m.now - t0, s) ?? want; m.step(); if (tick % 2 === 0) { g.hear({ s: structuredClone(m.picture()), e: m.take() }); } }
      if (play.own && s.press && !s.pressed) { s.pressed = 1; g.windUp(true); } if (play.own && s.free && !s.freed) { s.freed = 1; g.letGo(); }
      g.step(1 / 60, { x: a.want.x, z: a.want.z, sprint: a.want.sprint, guard: false }); for (const run of room.moving) run(t / 1000, 0, 1 / 60, null); g.kick = 0; if (play.camera === 'game') g.camera(cam, 1 / 60, 'behind');
      if (t >= next) { const c = play.camera; if (c !== 'game') { cam.position.set(...(c?.at ?? [11.2, 1.9, 6.2])); cam.lookAt(...(c?.look ?? [11.6, 1.75, 0])); } const px = n % across * (w / across), py = (down - 1 - Math.floor(n / across)) * h; r.setViewport(px, py, w / across, h); r.setScissor(px, py, w / across, h); r.render(scene, cam); info.push([Math.round(t), a.act?.shot ?? a.act?.name ?? '', a.act?.style ?? '', +a.y.toFixed(2)].join(' ')); n++; next += every; }
    }
    for (const p of g.players.values()) p.avatar.group.visible = false; g.dispose();
  }
  return { png: canvas.toDataURL('image/png'), info };
};
