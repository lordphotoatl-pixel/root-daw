// Draws the room and the people in it, and moves you around. It knows nothing about networks or sound.
import { besideSeat, lowered } from './seating.js'; import { Trail } from './trail.js';
import * as THREE from 'three';
import { EffectComposer } from 'three/examples/jsm/postprocessing/EffectComposer.js';
import { RenderPass } from 'three/examples/jsm/postprocessing/RenderPass.js';
import { UnrealBloomPass } from 'three/examples/jsm/postprocessing/UnrealBloomPass.js';
import { GTAOPass } from 'three/examples/jsm/postprocessing/GTAOPass.js';
import { OutputPass } from 'three/examples/jsm/postprocessing/OutputPass.js';
import { SMAAPass } from 'three/examples/jsm/postprocessing/SMAAPass.js';
import { buildStudio, buildClub, buildBeats, buildLounge, buildArcade } from './rooms.js';
import { buildLanes, buildSpeedway } from './halls.js'; import { buildCasino } from './casino.js';
import { buildGym, buildCourt } from '../sports/rooms.js';
import { buildAlley } from '../fights/alley.js';
import { buildDojo } from '../fights/dojo.js';
import { Avatar, lookFor } from './avatar.js';
import { Character, DETAIL } from '../characters/character.js';
import { idleScreen } from './models.js';

import { skipPictures } from './textures.js';
import { Beat } from './beat.js';
import { emoteOf } from '../characters/emotes.js';
import { feelingOf } from '../characters/feelings.js';
import { lightPeople } from '../characters/light.js';
import { spotFor } from './playing.js'; import { SWITCHED } from './props.js';
import { lit, Show, cup } from './props.js'; import { Using } from '../street/using.js'; import { MOVES } from '../../server/street/goods.mjs'; import { Effects } from '../street/effects.js';
import { drawMachine, pinView } from './pinball.js';
import { RoomLight } from './look/light.js'; import { finish } from './look/finish.js'; import { arrived } from './look/surfaces.js'; import { fetchShapes, ready } from './look/furniture.js';
import { drawPlan, toFloor, insideItem, nobody } from './plan.js';
import { Pace, rateFor } from './pace.js';

/** `rate` is how many pictures a second at most, `beside` how many while a DAW's sound or a take is running. */
export const QUALITY = {
  low: { scale: 0.7, shadows: false, bloom: false, ao: false, rate: 60, beside: 24, lights: 4 }, medium: { scale: 1, shadows: true, bloom: true, ao: false, rate: 60, beside: 40, lights: 8 }, high: { scale: 1.5, shadows: true, bloom: true, ao: true, rate: 60, beside: 60, lights: 14 } };
/** How many lamps of each kind the graphics card is told about, in every room: point lamps, spots with a shadow, other spots. A room with fewer gets dark ones that cost nothing. With the same numbers everywhere, what was made ready for the first room is ready for all of them. */
const LAMPS = { low: [2, 0, 4], medium: [8, 2, 5], high: [8, 2, 5] };
THREE.ShaderChunk.lights_fragment_begin = THREE.ShaderChunk.lights_fragment_begin.replaceAll('RE_Direct( directLight,', 'if ( directLight.visible ) RE_Direct( directLight,');
const RADIUS = 0.24, EYE = 1.62, SEATED = new Set([2, 5, 12, 14]), onIt = (p, list) => list?.find(s => Math.abs(s.x - p.x) < 0.06 && Math.abs(s.z - p.z) < 0.06);

const PLACE_OF = { mic: 'booth', console: 'desk', desk: 'desk', guitar: 'band', bass: 'band', amp: 'band' };
/** The pass that darkens corners would draw glass, steam and name tags as solid boards, so it doesn't see them. */
const solid = ao => { ao._overrideVisibility = function () { this.scene.traverse(o => { if (o.visible && (o.isPoints || o.isLine || o.isSprite || (o.isMesh && [o.material].flat().some(m => m?.transparent)))) { o.visible = false; this._visibilityCache.push(o); } }); }; };

export class World {
  /** Calls back: onMove(position), onDoor(door), onPerson(id), onItem(index), onPick(point). */
  constructor(canvas, calls, { flat = false } = {}) {
    this.flat = flat;
    skipPictures(flat);
    this.canvas = canvas; this.calls = calls; this.people = new Map(); this.keys = new Set(); this.levels = new Map(); this.mouths = new Map(); this.at = { x: 0, y: 0, z: 0, a: Math.PI }; this.pose = 0; this.zone = 'main'; this.path = null; this.seat = null; this.paused = false; this.sent = 0; this.music = 0; this.pulse = new Beat();
    this.yaw = 0; this.pitch = 0.16; this.zoom = 2.6; this.first = false;
    if (flat) { this.scene = new THREE.Scene(); this.mark = { position: new THREE.Vector3(), material: { opacity: 0 } }; this.listen(); this.quality = { rate: 20 }; this.frame = this.frame.bind(this); this.running = requestAnimationFrame(this.frame); return; }
    this.renderer = new THREE.WebGLRenderer({ canvas, antialias: false, powerPreference: 'high-performance' });
    this.renderer.toneMapping = THREE.ACESFilmicToneMapping;
    this.renderer.shadowMap.type = THREE.PCFSoftShadowMap;
    this.scene = new THREE.Scene();
    this.scene.background = new THREE.Color('#07070b');
    this.camera = new THREE.PerspectiveCamera(58, 1, 0.05, 80);
    this.fill = new THREE.HemisphereLight('#fff', '#2a221c', 0.2);
    this.scene.add(this.fill);
    this.pmrem = new THREE.PMREMGenerator(this.renderer);
    this.ray = new THREE.Raycaster(); this.bounced = new RoomLight(this.renderer, this.scene); this.bounced.onReady = () => this.reflect(); this.bounced.calm = () => !this.calls.sounding?.(); this.bounced.sky = () => new THREE.Color(this.room.mood.sky).multiplyScalar((this.room.mood.window ?? 1) * 0.3).toArray();
    if (!ready()) fetchShapes().then(() => { if (ready() && this.kind === 'studio' && !this.editing && !this.table && !this.sport?.busy && !this.off.signal.aborted) this.enter(this.kind, this.layout, false); });
    this.mark = new THREE.Mesh(new THREE.RingGeometry(0.16, 0.2, 40), new THREE.MeshBasicMaterial({ color: '#fff', transparent: true, opacity: 0, depthWrite: false }));
    this.mark.rotation.x = -Math.PI / 2;
    this.scene.add(this.mark);
    this.listen();
    this.effects = new Effects(this);
    this.setQuality('medium');
    this.frame = this.frame.bind(this);
    this.running = requestAnimationFrame(this.frame);
  }

  // How much work it does ----------------------------------------------------------------------------------------
  /** The low setting leaves out what's only there to look good, wall lamps too, so it gets more light from all round instead. */
  trim() { if (!this.room) return; const { extra, mood } = this.room, bare = extra && this.qualityName === 'low'; if (extra) extra.visible = !bare; if (mood) this.fill.intensity = mood.ambient * (bare ? mood.bare ?? 7 : 3.2); }
  /** Another setting, without an empty room in between: the old picture stays on until the graphics card has everything for the new one. The first time that can take many seconds. Says whether it has to wait. */
  change(name) {
    const turn = this.turning = {}; if (this.flat || !this.room || this.warm !== this.room || name === this.qualityName || this.real > 0.095) { this.setQuality(name); return false; }
    const { room, renderer, scene, bounced } = this, from = performance.now(), as = (name, shadows, on, shiny, around) => { this.qualityName = name; renderer.shadowMap.enabled = shadows; bounced.on = on; bounced.shiny = shiny; scene.environment = around; this.trim(); this.lamps(QUALITY[name] ?? QUALITY.medium); this.even(); };
    const was = [this.qualityName, renderer.shadowMap.enabled, bounced.on, bounced.shiny, scene.environment], next = QUALITY[name] ?? QUALITY.medium, target = renderer.getRenderTarget(); this.aside ??= new THREE.WebGLRenderTarget(4, 4, { type: THREE.HalfFloatType });
    as(name, next.shadows, next.shadows, next.ao, this.darkness(next.shadows ? 256 : 128)); for (const t of next.bloom ? [this.aside] : [null, this.aside]) { renderer.setRenderTarget(t); renderer.compile(scene, this.camera); }
    // And back. What's drawn meanwhile has its own programs already, so this only looks them up.
    as(...was); renderer.setRenderTarget(this.composer?.renderTarget1 ?? null); renderer.compile(scene, this.camera); renderer.setRenderTarget(target);
    const check = () => { if (this.turning !== turn || this.off.signal.aborted) return; if (this.room !== room || this.warm !== room || performance.now() - from > 60000 || renderer.info.programs.every(p => p.isReady())) this.setQuality(name); else setTimeout(check, 50); }; setTimeout(check, 50); return true;
  }
  setQuality(name) {
    this.turning = null; if (this.flat) return;
    Character.detail = name in DETAIL ? name : 'medium'; this.quality = QUALITY[name] ?? QUALITY.medium; this.qualityName = name; this.worse = 1; Character.strain = 0;
    this.renderer.shadowMap.enabled = this.quality.shadows;
    this.composer?.dispose();
    this.composer = null; this.bounced.allow(this.quality.shadows, this.room?.group); this.bounced.mirrored(this.quality.ao);
    if (this.quality.bloom) {
      this.composer = new EffectComposer(this.renderer, new THREE.WebGLRenderTarget(4, 4, { type: THREE.HalfFloatType, samples: this.quality.ao ? 0 : 4 }));
      this.composer.addPass(new RenderPass(this.scene, this.camera));
      if (this.quality.ao) { const ao = new GTAOPass(this.scene, this.camera, 4, 4); ao.updateGtaoMaterial({ radius: 0.32, distanceExponent: 1.6, thickness: 1, scale: 1.1, samples: 12 }); ao.blendIntensity = 0.85; solid(ao); this.composer.addPass(ao); }
      this.composer.addPass(this.bloom = new UnrealBloomPass(new THREE.Vector2(4, 4), 0.2, 0.45, 0.95));
      this.composer.addPass(finish(new OutputPass()));
      if (this.quality.ao) this.composer.addPass(new SMAAPass());
    }
    this.trim(); this.size = null;
    if (this.room) { this.prepare(); this.lightRoom(); }
  }
  fit() {
    const w = this.canvas.clientWidth, h = this.canvas.clientHeight;
    if (this.flat) { const s = Math.min(devicePixelRatio, 2); if (this.canvas.width !== Math.round(w * s) || this.canvas.height !== Math.round(h * s)) { this.canvas.width = Math.round(w * s); this.canvas.height = Math.round(h * s); } return w && h; }
    const scale = Math.min(devicePixelRatio, 2) * Math.min(1, this.quality.scale) * this.worse;
    if (!w || !h) return false;
    const now = `${w} ${h} ${scale}`;
    if (now !== this.size) { this.size = now; this.renderer.setPixelRatio(scale); this.renderer.setSize(w, h, false); this.composer?.setPixelRatio(scale); this.composer?.setSize(w, h); this.camera.aspect = w / h; this.camera.updateProjectionMatrix(); }
    return true;
  }

  // The room -----------------------------------------------------------------------------------------------------
  enter(kind, layout, spawn = true) {
    if (spawn) this.performing = null;
    const videos = this.video;
    this.room?.dispose();
    this.room = kind === 'club' ? buildClub() : kind === 'beats' ? buildBeats() : kind === 'lounge' ? buildLounge() : kind === 'arcade' ? buildArcade() : kind === 'casino' ? buildCasino() : kind === 'lanes' ? buildLanes() : kind === 'karts' ? buildSpeedway() : kind === 'gym' ? buildGym() : kind === 'court' ? buildCourt() : kind === 'alley' ? buildAlley() : kind === 'dojo' ? buildDojo() : buildStudio(layout, { editing: !!this.editing });
    this.kind = kind; this.layout = layout;
    this.scene.add(this.room.group); this.bounced?.teach(this.room.group);
    this.lightRoom();
    if (spawn) { this.at = { x: this.room.spawn.x + (Math.random() - 0.5) * 0.8, y: 0, z: this.room.spawn.z + (Math.random() - 0.5) * 0.5, a: this.room.spawn.a }; this.yaw = this.flat ? 0 : this.at.a - Math.PI; this.pose = 0; this.seat = this.path = null; this.free(this.at); this.report(true); }
    this.props = null; this.setProps(this.wanted ?? { off: [], tv: {} }); if (videos) this.showVideo(videos); this.setStreet(this.street);
  }
  lightRoom() {
    if (this.flat) return;
    const { room, quality } = this, { mood } = room;
    this.fill.color.set(mood.sky); this.trim();
    this.renderer.toneMappingExposure = mood.exposure; lightPeople({ sky: mood.sky, accent: mood.key ?? '#ffd9c2', much: 0.85 });
    this.lamps(quality); this.even(); this.reflect(); this.bounce();
  }
  /** The strongest lights stay on; a weak computer gets fewer of them. */
  lamps(quality) {
    const { room } = this, soft = this.bounced.on && !this.editing, worth = l => (l.userData.wantsShadow ? 1000 : l.userData.near ? 500 : 0) + l.intensity * (l.distance || 10), strongest = room.lights.filter(l => !(soft && l.userData.soft)).sort((a, b) => worth(b) - worth(a)); for (const l of room.lights) l.visible = false;
    strongest.forEach((l, i) => { l.visible = i < quality.lights; if (l.isSpotLight) l.castShadow = quality.shadows && l.userData.wantsShadow; });
  }
  /** Makes up the number of lamps with dark ones. */
  even() {
    const on = [0, 0, 0], want = LAMPS[this.qualityName] ?? LAMPS.medium, group = this.spare ??= new THREE.Group(); group.visible = false; this.scene.traverseVisible(l => { if (l.isPointLight) ++on[0]; else if (l.isSpotLight) ++on[l.castShadow ? 1 : 2]; }); group.visible = true;
    const make = [() => new THREE.PointLight('#000', 0, 0.01), () => { const l = new THREE.SpotLight('#000', 0, 0.01, 0.01); l.castShadow = true; l.shadow.autoUpdate = false; l.shadow.mapSize.set(1, 1); return l; }, () => new THREE.SpotLight('#000', 0, 0.01, 0.01)];
    this.spares ??= make.map((make, i) => Array.from({ length: LAMPS.high[i] }, () => { const l = make(); l.position.y = -50; group.add(l); return l; })); this.spares.forEach((list, i) => list.forEach((l, n) => { l.visible = n < want[i] - on[i]; }));
    this.scene.add(group);      // last, because the room's own lamps are told apart by their number
  }
  /** Whether everything on somebody can be drawn at once. What can't yet is got ready beside the sound; drawing it sooner would hold up the page for as long as that takes. */
  dressed(p) {
    const { renderer } = this, seen = this.seen ??= new WeakMap(), all = new Set(); let fresh = false; p.avatar.group.traverse(o => { if (o.isMesh || o.isSprite || o.isPoints || o.isLine) for (const m of [o.material].flat()) if (m) { all.add(m); if (seen.get(m) !== m.version || !renderer.properties.get(m).currentProgram) fresh = true; } });
    if (fresh) { const was = renderer.getRenderTarget(); renderer.setRenderTarget(this.composer?.renderTarget1 ?? null); renderer.compile(p.avatar.group, this.camera, this.scene); renderer.setRenderTarget(was); for (const m of all) seen.set(m, m.version); }
    for (const m of all) if (renderer.properties.get(m).currentProgram?.isReady() === false) { p.since ??= performance.now(); return performance.now() - p.since > 30000; } p.since = undefined; return true;
  }
  /** Nothing to reflect yet. The graphics card needs other programs with a picture than without one, so there's always one, or it would get everything ready twice. */
  darkness(size) { if (this.dark?.size === size) return this.dark.lit.texture; this.dark?.lit.dispose(); const cube = new THREE.WebGLCubeRenderTarget(size, { type: THREE.HalfFloatType }); this.dark = { size, lit: this.pmrem.fromCubemap(cube.texture) }; cube.dispose(); return this.dark.lit.texture; }
  /** What shiny things reflect is the room itself. It's looked at once the graphics card has everything ready, so that this never holds the page and its sound up. */
  reflect() {
    const dark = this.darkness(this.quality.shadows ? 256 : 128); if (this.warm !== this.room) { this.mirrorless = true; this.scene.environment = dark; this.scene.environmentIntensity = 1.5; return; } this.mirrorless = false;
    const { quality } = this, much = this.bounced.uniforms.roomMuch, was = much.value; this.bounced.uniforms.roomMirrorMuch.value = 0; if (this.bounced.measured) much.value = 1;
    const target = new THREE.WebGLCubeRenderTarget(quality.shadows ? 256 : 128, { type: THREE.HalfFloatType, generateMipmaps: true, minFilter: THREE.LinearMipmapLinearFilter }), eye = new THREE.CubeCamera(0.1, 60, target), hidden = [...this.people.values()].map(p => p.avatar.group).filter(g => g.visible);
    for (const g of hidden) g.visible = false;
    this.mark.visible = false;
    eye.position.set(0, 1.7, 0.6);
    this.scene.environment = dark;
    this.renderer.shadowMap.needsUpdate = true;
    eye.update(this.renderer, this.scene);
    const lit = this.pmrem.fromCubemap(target.texture);
    this.environment?.dispose();
    this.environment = lit; this.scene.environment = lit.texture; this.scene.environmentIntensity = 1.5;
    target.dispose();
    for (const g of hidden) g.visible = true;
    this.mark.visible = true; much.value = was;
  }
  /** Measures how the light bounces in here, once every surface has its picture. */
  bounce() {
    const { room } = this, dark = room.items.filter(o => o.isOn === false).map(o => o.key); this.bounced.start(null, ''); if (this.editing) return;
    arrived().then(() => { if (this.room === room) { this.bounced.uniforms.roomEye.value.set(0, 1.7, 0.6); this.bounced.start(room, JSON.stringify([this.kind, this.kind === 'studio' ? this.layout : 0, dark, ready(), this.qualityName])); } });
  }
  /** Which lamps are off and what the televisions show. */
  setProps(props) {
    this.wanted = props; if (this.flat || !this.room) return; for (const one of this.room.items) if (SWITCHED.includes(one.item.k)) { const before = one.isOn; lit(one, !props.off.includes(one.key)); if ((before ?? true) !== one.isOn) this.relight = true; } if (this.relight) { this.relight = false; this.bounce(); }
    const tv = JSON.stringify(props.tv); if (tv !== this.props) { this.props = tv; this.showVideo(this.video); }
  }
  /** Shows a shared screen on the wall, or puts back what the television was on. */
  showVideo(video) {
    this.video = video;
    if (this.flat) return;
    for (const s of this.shows ?? []) s.dispose(); this.shows = [];
    for (const { mesh, item } of this.room?.screens ?? []) {
      mesh.material.userData.own && (mesh.material.emissiveMap.dispose(), mesh.material.dispose());
      const show = !video && this.wanted?.tv[this.room.items.find(i => i.item === item)?.key]; if (show) { const s = new Show(show); this.shows.push(s); mesh.material = s.material; continue; }
      const map = video ? new THREE.VideoTexture(video) : null;
      if (map) map.colorSpace = THREE.SRGBColorSpace;
      mesh.material = new THREE.MeshStandardMaterial({ color: '#000', emissive: '#fff', emissiveMap: map ?? idleScreen(), emissiveIntensity: map ? 0.95 : 0.8, roughness: 0.25 });
      mesh.material.userData = { own: !!map, metres: 1 };
    }
  }

  // People -------------------------------------------------------------------------------------------------------
  setPeople(list, me) {
    this.me = me;
    const here = new Set(list.map(p => p.id));
    for (const id of this.people.keys()) if (!here.has(id)) this.removePerson(id);
    for (const p of list) this.setPerson(p);
  }
  setPerson(p) {
    let one = this.people.get(p.id);
    const look = lookFor(p.avatar, p.id), dressed = JSON.stringify(look), badge = `${p.name}|${p.media?.mic}|${p.media?.daw}`;
    if (!one) {
      one = { id: p.id, avatar: this.flat ? nobody() : new Avatar(look, p.name), x: p.x, y: p.y, z: p.z, a: p.a, tx: p.x, ty: p.y, tz: p.z, ta: p.a, pose: p.pose, dressed, name: p.name };
      one.avatar.group.userData.person = p.id;
      this.people.set(p.id, one);
      if (!this.flat) this.scene.add(one.avatar.group);
    } else if (one.dressed !== dressed) { one.avatar.dress(look); one.dressed = dressed; }
    if (one.badge !== badge) { one.badge = badge; one.avatar.rename(p.name, { talking: p.media?.mic, music: p.media?.daw }); }
    this.use_(p.id, one); one.zone = p.zone; one.look = look; one.safe = p.hold ?? null; this.pours(p.id, one); one.band = p.band; if (one.avatar.character) one.avatar.band = p.band?.kind ?? null;
  }
  /** What the server says about Tico Rico: whether this person may see him, and who is doing what with his goods. Without a yes there is nothing in here. */
  setStreet(street) { this.street = street; if (!street?.me?.on) this.effects?.set(null); if (!this.room) return; if (this.room.street?.grown(!!street?.me?.on, this.flat) && !this.flat && this.warm === this.room) this.prepare(); for (const [id, one] of this.people) { this.use_(id, one); this.pours(id, one); } }
  /** What somebody has to drink. At a bar the bartender pours it first. The strong ones are only in here for people who may know of them. */
  pours(id, one) {
    const strong = this.street?.me?.on ? this.street.glasses?.[id] : null, what = strong ? `pour:${strong}` : one.safe ?? null; if (one.given === what) return; const first = one.given === undefined; one.given = what; if (one.wait) { one.wait.off = true; one.wait = null; } const give = () => { one.wait = null; one.hold = what; if (one.avatar.character) one.avatar.hold = what; };
    const keeper = this.room?.keeper, [x0, z0, x1, z1] = this.room?.things?.find(q => q.thing === 'bar')?.box ?? [], at = id === this.me ? this.at : one, near = keeper?.c && Math.hypot(Math.max(x0 - at.x, 0, at.x - x1), Math.max(z0 - at.z, 0, at.z - z1)) < 2.6; if (first || !what || !near || !one.avatar.character || what.startsWith('soda:') || keeper.orders.length > 2) return give();
    one.hold = null; one.avatar.hold = null; keeper.serve(one.wait = { what, where: () => id === this.me ? this.at : one, done() { if (!this.off) give(); } });
  }
  use_(id, one) {
    const now = this.street?.me?.on ? this.street.people[id] : null, { avatar } = one; if (!avatar.character || (avatar.using?.now.since ?? null) === (now?.since ?? null)) return; avatar.using?.dispose(); avatar.using = now ? new Using(avatar, now) : null;
    if (id === this.me && now && avatar.using.secs < 1.5) this.swing = { yaw: this.yaw, pitch: this.pitch, zoom: this.swing?.zoom ?? this.zoom, first: this.swing?.first ?? this.first, until: now.since + MOVES[now.what].secs * 1000 + 300 };
  }
  /** While both of your hands are busy with it the view comes round to the front, and goes back afterwards, or as soon as you walk or look somewhere yourself. */
  swinging(dt) {
    const w = this.swing; if (!w) return; const mine = w.set !== undefined && Math.abs(this.yaw - w.set) > 1e-4, back = w.back || mine || this.pose !== 0 || Date.now() > w.until, ease = 1 - Math.exp(-dt * 5.5); this.first = false;
    if (back) { w.back = (w.back ?? 0) + dt; this.zoom += (w.zoom - this.zoom) * ease; if (!mine && !w.free) this.yaw += turnTo(this.yaw, w.yaw) * ease; else w.free = true; if (w.back > (w.first ? 0.35 : 0.9)) { this.zoom = w.zoom; this.first = w.first; this.swing = null; } }
    else { this.zoom += (1.45 - this.zoom) * ease; this.yaw += turnTo(this.yaw, this.at.a + 0.3) * ease; this.pitch += (0.08 - this.pitch) * ease; } w.set = this.yaw;
  }
  removePerson(id) { const one = this.people.get(id); if (one) { one.avatar.dispose(); this.people.delete(id); } }
  movePerson(id, x, y, z, a, pose, zone) { const one = this.people.get(id); if (!one || id === this.me) return; one.zone = zone; (one.trail ??= new Trail(one)).add(performance.now(), { x, y, z, a, pose }); }
  positions() { return [...this.people].map(([id, p]) => ({ id, x: id === this.me ? this.at.x : p.x, z: id === this.me ? this.at.z : p.z, zone: id === this.me ? this.zone : p.zone })); }

  // Getting about ------------------------------------------------------------------------------------------------
  listen() {
    const c = this.canvas, down = new Map();
    let moved = 0;
    this.off = new AbortController();
    const on = (target, name, run, more) => target.addEventListener(name, run, { signal: this.off.signal, ...more });
    on(window, 'keydown', e => {
      if (this.paused || e.ctrlKey || e.metaKey || e.altKey || /INPUT|TEXTAREA|SELECT/.test(e.target.tagName) || e.target.isContentEditable) return;
      if (this.sport?.active || this.performing) return;      // the game or the instrument has the keys
      if (this.table) return this.table.key(e);
      const key = e.code;
      if (/^(Key[WASD]|Arrow|Shift)/.test(key)) { this.keys.add(key); this.path = null; if (key.startsWith('Arrow')) e.preventDefault(); }
      if (key === 'KeyC') this.first = !this.first;
      if (key === 'KeyE') this.use();
      if (key === 'KeyR' && this.editing) this.turn(e.shiftKey ? -1 : 1);
      if (key === 'Delete' && this.editing) this.calls.onRemove?.(this.editing.chosen);
    });
    on(window, 'keyup', e => this.keys.delete(e.code));
    on(window, 'blur', () => this.keys.clear());
    on(c, 'pointerdown', e => { if (this.table) { c.setPointerCapture(e.pointerId); return this.table.pointer(e, 'down'); } if (this.sport?.active) { e.preventDefault(); c.setPointerCapture(e.pointerId); c.focus({ preventScroll: true }); this.sport.pointer(e, true); return; } c.setPointerCapture(e.pointerId); c.focus({ preventScroll: true }); down.set(e.pointerId, [e.clientX, e.clientY]); moved = 0; if (this.editing && e.button === 0) this.grab(e); });
    on(c, 'pointermove', e => {
      if (this.table) return this.table.pointer(e, 'move');
      const from = down.get(e.pointerId);
      if (!from) return;
      const dx = e.clientX - from[0], dy = e.clientY - from[1];
      down.set(e.pointerId, [e.clientX, e.clientY]); moved += Math.abs(dx) + Math.abs(dy);
      if (this.held) return this.drag(e);
      if (down.size === 2) { const other = [...down].find(([id]) => id !== e.pointerId)[1]; this.zoom = Math.max(0.9, Math.min(this.editing ? 16 : 5.5, this.zoom * (Math.hypot(from[0] - other[0], from[1] - other[1]) || 1) / (Math.hypot(e.clientX - other[0], e.clientY - other[1]) || 1))); return undefined; }
      if (this.flat) return undefined;
      this.yaw -= dx * 0.0052; this.pitch = Math.max(this.editing ? 0.35 : -0.5, Math.min(this.editing ? 1.5 : 0.95, this.pitch + dy * 0.004));
      return undefined;
    });
    on(c, 'pointerup', e => { if (this.table) return this.table.pointer(e, 'up'); if (this.sport?.active && !down.has(e.pointerId)) { this.sport.pointer(e, false); return; } if (!down.has(e.pointerId)) return; down.delete(e.pointerId); if (this.held) { this.held = null; this.calls.onItem?.(this.editing.chosen, this.layout.items[this.editing.chosen]); return; } if (moved < 6 && e.button === 0) this.click(e); });
    on(c, 'pointercancel', e => { if (this.table) return this.table.pointer(e, 'cancel'); if (this.sport?.active) this.sport.pointer(e, false); down.delete(e.pointerId); this.held = null; });
    on(c, 'wheel', e => { e.preventDefault(); if (this.table) return this.table.nearer(Math.sign(e.deltaY)); this.zoom = Math.max(0.9, Math.min(this.editing ? 16 : 5.5, this.zoom * (1 + Math.sign(e.deltaY) * 0.09))); }, { passive: false });
    on(c, 'contextmenu', e => e.preventDefault());
    on(c, 'webglcontextlost', e => { e.preventDefault(); if (!this.off.signal.aborted) this.calls.onLost?.(); });
  }
  aim(e) { const box = this.canvas.getBoundingClientRect(); this.ray.setFromCamera(new THREE.Vector2((e.clientX - box.left) / box.width * 2 - 1, 1 - (e.clientY - box.top) / box.height * 2), this.camera); return this.ray; }
  floorAt(e) { if (this.flat) return toFloor(this, e); const p = new THREE.Vector3(); return this.aim(e).ray.intersectPlane(new THREE.Plane(new THREE.Vector3(0, 1, 0), 0), p) ? p : null; }
  click(e) {
    if (this.editing || this.performing) return;
    if (this.flat) { const p = toFloor(this, e), who = [...this.people].find(([id, one]) => id !== this.me && Math.hypot(one.x - p.x, one.z - p.z) < 0.35); if (who) return this.calls.onPerson?.(who[0], e); }
    const hits = this.flat ? [] : this.aim(e).intersectObjects([...this.people].filter(([id]) => id !== this.me).map(([, p]) => p.avatar.body), true);
    if (hits.length) { let o = hits[0].object; while (o && !o.userData.person) o = o.parent; if (o) return this.calls.onPerson?.(o.userData.person, e); }
    const p = this.floorAt(e);
    if (!p) return;
    const { w, d } = this.room.size;
    p.x = Math.max(-w + 0.3, Math.min(w - 0.3, p.x)); p.z = Math.max(-d + 0.3, Math.min(d - 0.3, p.z));
    const seat = this.room.seats.filter(s => Math.hypot(s.x - p.x, s.z - p.z) < 0.8).sort((a, b) => Math.hypot(a.x - p.x, a.z - p.z) - Math.hypot(b.x - p.x, b.z - p.z)).find(s => !this.taken(s));
    const goal = seat ?? p;
    this.stand();
    this.path = { points: this.route(this.at, goal), seat };
    this.mark.position.set(goal.x, 0.02, goal.z); this.mark.material.opacity = 0.9;
  }
  taken(seat) { return [...this.people].some(([id, p]) => id !== this.me && Math.hypot(p.x - seat.x, p.z - seat.z) < 0.3); }
  blocked(x, z, margin = RADIUS) {
    const { w, d } = this.room.size;
    return x < -w + margin || x > w - margin || z < -d + margin || z > d - margin || this.room.walls.some(b => x > b[0] - margin && x < b[2] + margin && z > b[1] - margin && z < b[3] + margin);
  }
  /** Finds a way round the furniture, on a grid of quarter metres. */
  route(from, to) {
    const { w, d } = this.room.size, S = 0.25, nx = Math.ceil(w * 2 / S), nz = Math.ceil(d * 2 / S), cell = p => Math.max(0, Math.min(nx - 1, Math.floor((p.x + w) / S))) + Math.max(0, Math.min(nz - 1, Math.floor((p.z + d) / S))) * nx, middle = c => ({ x: (c % nx + 0.5) * S - w, z: (Math.floor(c / nx) + 0.5) * S - d });
    const start = cell(from), goal = cell(to), before = new Int32Array(nx * nz).fill(-1), cost = new Float32Array(nx * nz).fill(1e9), open = [start], far = c => { const p = middle(c); return Math.hypot(p.x - to.x, p.z - to.z); };
    let best = start;
    cost[start] = 0;
    while (open.length) {
      let i = 0;
      for (let k = 1; k < open.length; ++k) if (cost[open[k]] + far(open[k]) < cost[open[i]] + far(open[i])) i = k;
      const c = open.splice(i, 1)[0];
      if (far(c) < far(best)) best = c;
      if (c === goal) break;
      for (const [dx, dz] of [[1, 0], [-1, 0], [0, 1], [0, -1], [1, 1], [1, -1], [-1, 1], [-1, -1]]) {
        const x = c % nx + dx, z = Math.floor(c / nx) + dz, n = x + z * nx;
        if (x < 0 || z < 0 || x >= nx || z >= nz) continue;
        const p = middle(n), next = cost[c] + Math.hypot(dx, dz) * S;
        if (next < cost[n] - 1e-6 && (!this.blocked(p.x, p.z) || (n === goal && !this.blocked(p.x, p.z, 0)))) { cost[n] = next; before[n] = c; if (!open.includes(n)) open.push(n); }
      }
    }
    const points = [];
    for (let c = best; c !== start && c >= 0; c = before[c]) points.unshift(middle(c));
    if (best === goal && points.length && !this.blocked(to.x, to.z, 0.05)) points[points.length - 1] = { x: to.x, z: to.z };
    // Straighten what can be walked straight.
    const clear = (a, b) => { const n = Math.ceil(Math.hypot(a.x - b.x, a.z - b.z) / 0.1); for (let i = 1; i < n; ++i) if (this.blocked(a.x + (b.x - a.x) * i / n, a.z + (b.z - a.z) * i / n)) return false; return true; };
    const out = [];
    for (let a = from, i = 0; i < points.length;) { let k = points.length - 1; while (k > i && !clear(a, points[k])) --k; out.push(a = points[k]); i = k + 1; }
    return out;
  }
  /** Moves a spot out of anything it's inside of. */
  free(p) { for (let r = 0; r < 4 && this.blocked(p.x, p.z); r += 0.1) for (let a = 0; a < 6.28; a += 0.4) { const x = p.x + Math.cos(a) * r, z = p.z + Math.sin(a) * r; if (!this.blocked(x, z)) { p.x = x; p.z = z; return; } } }
  /** Goes to an instrument and stays there with the camera where the hands can be seen, until told to stop. */
  perform(thing, again) {
    const kept = again && this.performing; this.stand(); this.path = null; this.keys.clear(); clearTimeout(this.emoting); const { x, z, a, y, pose } = spotFor(thing.item); this.performing = { thing, yaw: this.yaw, pitch: this.pitch, zoom: this.zoom }; Object.assign(this.at, { x, z, a, y }); this.pose = pose;
    if (!this.flat) { // From the side that shows the hands and has the most room for a camera.
      const { w, d } = this.room.size, room = way => { let r = 0; while (r < 2.6 && Math.abs(x + Math.sin(a + way) * r) < w - 0.2 && Math.abs(z + Math.cos(a + way) * r) < d - 0.2) r += 0.1; return r; };
      this.yaw = this.first ? a - Math.PI + (pose === 13 ? thing.thing === 'bass' ? 0.62 : 0.4 : 0) : a + ({ piano: [-2.1, 2.1, -1.6], synth: [-2.2, 2.2, -1.7], drums: [0.55, -0.55, 0.95, -0.95], turntable: [0.5, -0.5, 0.2], desk: [2.55, -2.55, 2.2, -2.2] }[thing.thing] ?? [0.45, -0.45, 0.1]).reduce((best, way) => room(way) > room(best) + 0.25 ? way : best); this.pitch = this.first ? { drums: 0.62, piano: 0.62, synth: 0.62, turntable: 0.36, desk: 0.52 }[thing.thing] ?? 0.72 : thing.thing === 'drums' ? 0.32 : 0.22; this.zoom = { drums: 2.6, turntable: 2.9, desk: 2.9 }[thing.thing] ?? 2.3; } if (kept) Object.assign(this.performing, { yaw: kept.yaw, pitch: kept.pitch, zoom: kept.zoom }); this.report(true);
  }
  occupied(thing) { const s = spotFor(thing.item); return [...this.people].some(([id, p]) => id !== this.me && p.pose === s.pose && Math.hypot(p.x - s.x, p.z - s.z) < 0.5); }
  finish() { const was = this.performing; if (!was) return; this.performing = null; this.yaw = was.yaw; this.pitch = was.pitch; this.zoom = was.zoom; this.pose = 0; this.at.y = 0; this.free(this.at); this.report(true); }
  /** The shapes of mouths that are talking. */
  speak(shapes) { for (const [id, m] of Object.entries(shapes)) this.mouths.set(id, m); }
  /** Somebody played these notes. */
  played(id, list) { const one = this.people.get(id); if (!one) return; one.lit = performance.now(); one.avatar.played?.(list); }
  stand() {
    const { seat } = this; if (!seat) return; const from = this.before ?? this.at; this.seat = this.before = null; this.at.y = 0; this.pose = 0; this.rising = 0.42;
    // Beside the seat, on the side they came from if that's free.
    const other = { x: seat.x * 2 - from.x, z: seat.z * 2 - from.z }; for (const one of [from, other]) { const p = besideSeat(seat, one); if (!this.blocked(p.x, p.z)) { this.at.x = p.x; this.at.z = p.z; return; } } this.free(this.at);
  }
  sitDown(seat) { this.before ??= { x: this.at.x, z: this.at.z }; this.seat = seat; Object.assign(this.at, { x: seat.x, z: seat.z, a: seat.a, y: seat.y - 0.44 }); this.pose = seat.desk ? 5 : 2; this.report(true); }
  /** Which seat somebody is on. */
  seatOf(p) { return onIt(p, this.table?.chairs) ?? onIt(p, this.room.seats); }
  /** The nearest thing to do: go through a door, sit, or get up. */
  use(seats = false) {
    if (this.performing) return this.calls.onDoor?.(null);
    if (this.near && !seats && !(this.near.use && this.calls.may && !this.calls.may(this.near))) return this.calls.onDoor?.(this.near);
    if (this.seat) { this.stand(); return this.report(true); }
    const seat = this.room.seats.filter(s => !this.taken(s)).map(s => [Math.hypot(s.x - this.at.x, s.z - this.at.z), s]).sort((a, b) => a[0] - b[0])[0];
    if (seat && seat[0] < 1.3) this.sitDown(seat[1]);
    return undefined;
  }
  /** Something done on purpose: a wave, a dance, or anything from the emote wheel. The same one again stops it. */
  emote(pose) {
    if (this.performing && this.performing.thing.thing !== 'mic' || this.editing || this.sport?.busy || this.table) return; if (this.seat) this.stand(); this.path = null; clearTimeout(this.emoting);
    this.pose = this.pose === pose ? 0 : pose; this.report(true); const secs = pose === 3 ? 2.5 : emoteOf(pose)?.secs; if (secs && this.pose) this.emoting = setTimeout(() => { if (this.pose === pose) { this.pose = 0; this.report(true); } }, secs * 1000);
  }
  /** Somebody said this in the chat, and it shows on their face and on the faces near them. */
  felt(id, text) {
    const feeling = feelingOf(text), one = this.people.get(id); if (!one?.avatar.character) return; if (feeling) one.avatar.show(feeling, 3.4);
    if (['laugh', 'hyped', 'love', 'wow', 'sad'].includes(feeling)) for (const [other, p] of this.people) if (other !== id && Math.hypot(p.x - one.x, p.z - one.z) < 4.5) setTimeout(() => { if (this.people.get(other) === p) p.avatar.show({ hyped: 'happy', love: 'happy' }[feeling] ?? feeling, 2.2); }, 350 + Math.random() * 700);
  }
  /** Who somebody is looking at: whoever is talking nearby, or else whoever stands closest. */
  watch(id, p) {
    let best = null, score = 0; for (const [other, q] of this.people) { if (other === id || q.zone !== p.zone) continue; const d = Math.hypot(q.x - p.x, q.z - p.z); if (d > 7) continue; const s = ((this.levels.get(other) ?? 0) > 0.03 ? 3 : 0) + (q.pose >= 3 && q.pose !== 5 ? 0.8 : 0) + Math.max(0, 1 - d / 3.2); if (s > score) { score = s; best = q; } }
    return score > 0.12 && best?.avatar.character ? best : null;
  }
  /** Looks round, by so much. */
  turnBy(yaw, pitch) { this.yaw -= yaw; this.pitch = Math.max(-0.5, Math.min(0.95, this.pitch - pitch)); }
  goTo(zone) { const z = this.room.zones.find(one => one.name === zone), to = z ? { x: (z.box[0] + z.box[2]) / 2, z: (z.box[1] + z.box[3]) / 2 + 0.55 } : this.room.spawn; this.stand(); this.path = { points: this.route(this.at, to) }; }
  report(now) {
    const t = performance.now(), key = [this.at.x, this.at.y, this.at.z, this.at.a, this.pose, this.zone].map(v => typeof v === 'number' ? v.toFixed(2) : v).join();
    if (key === this.told || (!now && t - this.sent < 90)) return;
    this.told = key; this.sent = t;
    this.calls.onMove?.({ ...this.at, pose: this.pose, zone: this.zone });
  }
  walk(dt) {
    if (this.performing) return this.report();
    const k = this.keys, has = (...names) => names.some(n => k.has(n));
    let fx = (has('KeyD', 'ArrowRight') ? 1 : 0) - (has('KeyA', 'ArrowLeft') ? 1 : 0), fz = (has('KeyS', 'ArrowDown') ? 1 : 0) - (has('KeyW', 'ArrowUp') ? 1 : 0), vx = 0, vz = 0, speed = has('ShiftLeft', 'ShiftRight') ? 3.6 : 2.1;
    const { stick } = this, tilt = !fx && !fz && stick ? Math.min(1, Math.hypot(stick.x, stick.y)) : 0; if (tilt) { fx = stick.x; fz = -stick.y; speed = stick.run ? 3.6 * Math.max(0.5, tilt) : 0.7 + 1.5 * tilt; }
    { const feet = this.effects?.feet; if (feet && (fx || fz)) { const c = Math.cos(feet.turn), s = Math.sin(feet.turn); [fx, fz] = [fx * c - fz * s, fx * s + fz * c]; speed *= feet.speed; } }
    if (this.rising > 0) { this.rising -= dt; fx = fz = 0; }      // legs first, then steps
    if (fx || fz) { this.stand(); const l = Math.hypot(fx, fz), c = Math.cos(this.yaw), s = Math.sin(this.yaw); fx /= l; fz /= l; vx = fx * c + fz * s; vz = -fx * s + fz * c; }
    else if (this.path) {
      const next = this.path.points[0];
      if (!next) { if (this.path.seat && !this.taken(this.path.seat) && Math.hypot(this.path.seat.x - this.at.x, this.path.seat.z - this.at.z) < 1.3) this.sitDown(this.path.seat); this.path = null; }
      else { const dx = next.x - this.at.x, dz = next.z - this.at.z, l = Math.hypot(dx, dz); if (l < 0.06) this.path.points.shift(); else { speed = Math.min(2.4, l / dt); vx = dx / l; vz = dz / l; } }
    }
    // A body takes a moment to get going and another to stop.
    const go = this.going ??= { x: 0, z: 0 }, wants = vx || vz; if (this.pose === 2 || this.pose === 5 || this.seat) go.x = go.z = 0;
    if (this.path && wants) { const now = Math.min(speed, Math.hypot(go.x, go.z) + dt * 9); speed = now; go.x = vx * now; go.z = vz * now; }
    else { const tx = vx * speed, tz = vz * speed, ex = tx - go.x, ez = tz - go.z, l = Math.hypot(ex, ez), most = dt * (wants ? 13 : 11); if (l <= most) { go.x = tx; go.z = tz; } else { go.x += ex / l * most; go.z += ez / l * most; } speed = Math.hypot(go.x, go.z); if (speed > 0.05) { vx = go.x / speed; vz = go.z / speed; } else vx = vz = 0; }
    const moving = vx || vz;
    if (moving) {
      const nx = this.at.x + vx * speed * dt, nz = this.at.z + vz * speed * dt, stuck = this.blocked(this.at.x, this.at.z, 0.02), onPath = !!this.path;
      let went = false;
      if (onPath || stuck || !this.blocked(nx, this.at.z)) { this.at.x = nx; went = true; } if (onPath || stuck || !this.blocked(this.at.x, nz)) { this.at.z = nz; went = true; }
      const { w, d } = this.room.size; this.at.x = Math.max(-w + RADIUS, Math.min(w - RADIUS, this.at.x)); this.at.z = Math.max(-d + RADIUS, Math.min(d - RADIUS, this.at.z));
      if (!went) go.x = go.z = 0;
      this.at.a += turnTo(this.at.a, Math.atan2(vx, vz)) * (1 - Math.exp(-dt * 11));
      this.pose = went ? 1 : 0;
    } else if (this.pose === 1) this.pose = 0;
    this.zone = this.room.zoneAt(this.at.x, this.at.z);
    // Whatever is closest, for its size: a door, a game, or an instrument within arm's reach.
    let near = null, best = 1; for (const q of this.room.doors) { const d = Math.hypot(q.x - this.at.x, q.z - this.at.z) / (q.reach ?? 0.95); if (d < best) { best = d; near = q; } }
    for (const q of this.room.things) { if (this.seat && q.thing !== 'bar' && !(q.thing === 'desk' && this.room.kind === 'beats')) continue; const [x0, z0, x1, z1] = q.box, d = Math.hypot(Math.max(x0 - this.at.x, 0, this.at.x - x1), Math.max(z0 - this.at.z, 0, this.at.z - z1)) / (q.reach ?? 0.8); if (d < best) { best = d; near = q; } }
    if (near !== this.near) { this.near = near; this.calls.onNear?.(near); }
    const place = this.placeNow(); if (place !== this.place) { this.place = place; this.calls.onPlace?.(place); }
    this.report(!moving);
  }
  /** Where in a studio somebody is, for the panels that belong there: the booth, the producer's table, or the instruments. */
  placeNow() {
    if (this.zone === 'booth') return 'booth';
    let best = null, near = 1.15; for (const { item, box } of this.room.items) { const place = PLACE_OF[item.k]; if (!place || item.stage) continue; const d = Math.hypot(Math.max(box[0] - this.at.x, 0, this.at.x - box[2]), Math.max(box[1] - this.at.z, 0, this.at.z - box[3])) - (place === this.place ? 0.35 : 0); if (d < near) { near = d; best = place; } }
    return best;
  }

  // Rearranging a studio -----------------------------------------------------------------------------------------
  startEditing(layout) { this.stand(); this.editing = { chosen: -1 }; this.zoomBefore = this.zoom; this.zoom = 11; this.pitch = 1.05; this.yaw = 0; this.enter('studio', layout, false); this.frameBox(); }
  stopEditing(layout) { this.editing = null; this.zoom = this.zoomBefore; this.pitch = 0.16; this.box?.removeFromParent(); this.box = null; this.enter('studio', layout, false); this.free(this.at); }
  redraw(layout) { this.enter('studio', layout, false); this.frameBox(); }
  choose(index) { this.editing.chosen = index; this.frameBox(); }
  frameBox() {
    if (this.flat) return;
    this.box?.removeFromParent(); this.box = null;
    const one = this.room.items[this.editing?.chosen];
    if (!one) return;
    this.box = new THREE.BoxHelper(one.group, '#ffffff'); this.box.material.toneMapped = false; this.scene.add(this.box);
  }
  grab(e) {
    const flat = this.flat && toFloor(this, e), hit = !flat && this.aim(e).intersectObjects(this.room.items.map(i => i.group), true)[0];
    const index = flat ? this.room.items.findLastIndex(i => insideItem(i, flat)) : hit ? this.room.items.findIndex(i => { let o = hit.object; while (o && o !== i.group) o = o.parent; return !!o; }) : -1;
    this.choose(index); this.calls.onChoose?.(index);
    if (index >= 0) { const p = this.floorAt(e), item = this.layout.items[index]; if (p) this.held = { dx: item.x - p.x, dz: item.z - p.z }; }
  }
  drag(e) {
    const p = this.floorAt(e), one = this.room.items[this.editing.chosen], item = this.layout.items[this.editing.chosen], { w, d } = this.room.size;
    if (!p || !one) return;
    let x = p.x + this.held.dx, z = p.z + this.held.dz;
    if (one.info.wall) {      // it hangs on whichever wall is nearest
      const sides = [[x + w, -w + 0.04, null, Math.PI / 2], [w - x, w - 0.04, null, -Math.PI / 2], [z + d, null, -d + 0.04, 0], [d - z, null, d - 0.04, Math.PI]].sort((a, b) => a[0] - b[0])[0];
      x = sides[1] ?? x; z = sides[2] ?? z; item.r = sides[3];
    } else { x = Math.round(x * 20) / 20; z = Math.round(z * 20) / 20; }
    const [hw, hd] = one.info.wall ? [0.03, 0.03] : Math.abs(Math.sin(item.r)) > 0.7 ? [one.info.d / 2, one.info.w / 2] : [one.info.w / 2, one.info.d / 2];
    item.x = Math.max(-w + hw, Math.min(w - hw, x)); item.z = Math.max(-d + hd, Math.min(d - hd, z));
    one.group.position.set(item.x, 0, item.z); one.group.rotation.y = item.r; this.box?.setFromObject(one.group);
  }
  turn(way) { const one = this.room.items[this.editing.chosen], item = this.layout.items[this.editing.chosen]; if (!one || one.info.wall) return; item.r = (item.r + way * Math.PI / 12) % (Math.PI * 2); one.group.rotation.y = item.r; this.box?.setFromObject(one.group); this.calls.onItem?.(this.editing.chosen, item); }

  // Every frame --------------------------------------------------------------------------------------------------
  look(dt) {
    const c = this.camera, { w, d, h } = this.room.size, s = Math.sin(this.yaw), k = Math.cos(this.yaw), ease = 1 - Math.exp(-dt * 14);
    if (this.editing) { c.position.set(s * Math.cos(this.pitch) * this.zoom, Math.sin(this.pitch) * this.zoom, k * Math.cos(this.pitch) * this.zoom); c.lookAt(0, 0.4, 0); return; }
    const mine = this.people.get(this.me)?.avatar.seating, way = mine?.busy ? mine.shown : this.at, low = mine ? lowered(mine.on ? mine.bent ?? 0 : mine.down) : this.seat ? 1 : 0,
      eye = new THREE.Vector3(way.x, way.y + EYE - low * (this.performing || this.first ? 0.4 : 0.2), way.z), forward = new THREE.Vector3(-s * Math.cos(this.pitch), -Math.sin(this.pitch), -k * Math.cos(this.pitch));
    // The panel covers the bottom of the view, so whoever's playing is drawn higher up.
    if (this.performing || this.raised) { this.raised = (this.raised ?? 0) + ((this.performing ? this.first ? this.pose === 16 ? 0.05 : this.pose === 15 || this.pose === 5 ? 0.33 : 0.2 : this.pose === 16 ? 0.07 : this.pose === 5 ? 0.36 : 0.27 : 0) - (this.raised ?? 0)) * ease; if (this.raised < 0.002) { this.raised = 0; c.clearViewOffset(); } else { const { clientWidth: W, clientHeight: H } = this.canvas; c.setViewOffset(W, H, 0, H * this.raised, W, H); } }
    if (this.performing?.thing.thing === 'pinball') { const view = pinView(this.performing.thing.item, this.first), q = 1 - Math.exp(-dt * 7); this.pinLook ??= forward.clone().add(c.position); c.position.lerp(view.from, q); this.pinLook.lerp(view.to, q); c.lookAt(this.pinLook); if (Math.abs(c.fov - view.fov) > 0.05) { c.fov += (view.fov - c.fov) * q; c.updateProjectionMatrix(); } this.far = 2; this.wasFirst = false; return; } this.pinLook = null;
    const own = this.first && this.performing && this.people.get(this.me)?.avatar.character; if (own) { own.bone('head').getWorldPosition(eye); const on = this.pose === 14 ? 0.03 : 0.07; eye.y += this.pose === 14 ? 0.24 : 0.1; eye.x += Math.sin(this.at.a) * on; eye.z += Math.cos(this.at.a) * on; }
    // A DJ with a hand on a record looks down at it, and back up at the floor afterwards.
    { const dj = own && this.pose === 15 && this.people.get(this.me).avatar.playing, busy = dj?.busy; this.glance = (this.glance ?? 0) + ((busy ? 0.42 : 0) - (this.glance ?? 0)) * (1 - Math.exp(-dt * 5)); if (this.glance > 0.002) { const p = this.pitch + this.glance; forward.set(-s * Math.cos(p), -Math.sin(p), -k * Math.cos(p)); } }
    const fov = own ? this.pose === 15 ? 86 : 76 : 58; if (Math.abs(c.fov - fov) > 0.05) { c.fov += (fov - c.fov) * ease; c.updateProjectionMatrix(); }
    if (this.first) { c.position.lerp(eye, this.wasFirst ? 1 : ease); c.lookAt(eye.clone().addScaledVector(forward, 2)); this.wasFirst = c.position.distanceTo(eye) < 0.05; return; }
    this.wasFirst = false;
    // Behind the shoulder, closer when a wall is in the way.
    const side = new THREE.Vector3(k, 0, -s).multiplyScalar(0.34), from = eye.clone().add(side).add(new THREE.Vector3(0, 0.05, 0));
    let far = this.zoom;
    const inside = p => p.x > -w + 0.14 && p.x < w - 0.14 && p.z > -d + 0.14 && p.z < d - 0.14 && p.y < h - 0.12 && p.y > 0.12 && !this.room.items.some(i => i.info.h > 1.35 && !i.info.thin && i.info.zone !== this.zone && p.y < i.info.h && p.x > i.box[0] && p.x < i.box[2] && p.z > i.box[1] && p.z < i.box[3]);
    for (let r = 0.2; r <= this.zoom; r += 0.1) if (!inside(from.clone().addScaledVector(forward, -r))) { far = Math.max(0.35, r - 0.12); break; }
    this.far = (this.far ?? far) + (far - (this.far ?? far)) * (far < (this.far ?? far) ? 1 : ease);
    c.position.copy(from).addScaledVector(forward, -this.far);
    c.lookAt(from.clone().addScaledVector(forward, 3));
  }
  /** While somebody in the room is being talked to, the view comes round in front of them, with room on the left for their card. `talkTo` is where they stand and which way they face. */
  comeRound(dt) {
    const on = this.talkTo && !this.performing && !this.editing && !this.sport?.busy && !this.swing ? 1 : 0; this.round = (this.round ?? 0) + (on - (this.round ?? 0)) * (1 - Math.exp(-dt * 6)); if (on) this.talked = this.talkTo; if (this.round < 0.004) { this.round = 0; return; }
    const c = this.camera, { x, z, a } = this.talked, s = Math.sin(a), k = Math.cos(a), { clientWidth: W, clientHeight: H } = this.canvas, wide = W > 420 && innerWidth > 760 ? Math.min(0.72, 306 / W * 2.02 * Math.tan(c.fov * Math.PI / 360) * W / H) : 0, was = c.position.clone(), turned = c.quaternion.clone(); c.position.set(x + s * 2.02 - k * wide * 0.4, 1.56, z + k * 2.02 + s * wide * 0.4); c.lookAt(x - k * wide, wide ? 1.12 : 0.8, z + s * wide); c.position.lerp(was, 1 - this.round); c.quaternion.slerp(turned, 1 - this.round);
  }
  frame(now) {
    this.running = requestAnimationFrame(this.frame);
    if (this.paused || !this.room) return;
    const picked = this.flat ? undefined : this.calls.frames?.(), own = this.calls.sounding?.() ? this.quality.beside : this.quality.rate, rate = rateFor(own, this.rate, picked);
    if (!(this.pace ??= new Pace()).now(now, rate, !!picked || rate >= 60)) return;
    const dt = Math.min(0.1, (now - (this.drawn ?? now - 16)) / 1000);
    const before = this.drawn;
    this.drawn = now;
    if (!this.fit()) return;
    if (!this.flat) this.effects.step(dt);
    if (this.sport?.busy) { this.sport.step(dt); if (!this.flat && this.sport?.busy) this.sport.look(this.camera, dt); this.far = 3; }
    else if (this.table) this.table.step(dt);
    else { this.sport?.input.poll(); if (!this.editing) this.walk(dt); this.sport?.beside(dt); if (!this.flat) { this.swinging(dt); this.look(dt); this.comeRound(dt); } }
    if (!this.flat) { this.glide(dt); if (!this.table && !this.sport?.busy && !this.performing && !this.editing) this.effects.tilt(this.camera); }
    this.mark.material.opacity *= 0.94;
    const pins = this.calls.pins?.(dt, key => { const one = this.room.items.find(i => i.key === key); return one ? Math.max(0, 0.55 - Math.hypot(one.item.x - this.at.x, one.item.z - this.at.z) * 0.09) : 0; });
    const t = now / 1000, decks = this.calls.decks?.(); this.pulse.hear(this.music, t); const beat = this.calls.beat?.() ?? (this.music > 0.004 ? this.pulse.now(t) : undefined);
    for (const [id, p] of this.people) {
      const self = id === this.me, g = p.avatar.group;
      if (self) Object.assign(p, this.at, { pose: this.pose });
      else if (p.trail) p.trail.follow(performance.now(), p, dt);
      if (this.flat) { p.voice = this.levels.get(id) ?? 0; continue; }
      g.position.set(p.x, p.y, p.z); g.rotation.y = p.a;
      g.visible = !(self && (this.editing || ((this.first && !this.sport?.busy && !this.performing) || !this.first && this.far < 0.55 || this.round > 0.3))) && !this.sport?.hides(id, p) && !this.table?.hides(id, p) && (this.warm !== this.room || this.dressed(p));
      p.avatar.tag.visible = !self && !!p.name; p.avatar.pose = p.pose; p.avatar.chair = SEATED.has(p.pose) ? this.seatOf(p) : null; p.avatar.voice = this.levels.get(id) ?? 0; p.avatar.mouth = this.mouths.get(id); p.avatar.music = this.music; p.avatar.beat = beat;
      if (p.avatar.character && (p.looked ?? 0) < t) { p.looked = t + 0.4 + Math.random() * 0.5; p.watching = this.watch(id, p); } if (p.avatar.character) p.avatar.lookAt(p.watching && this.people.has(p.watching.id) ? p.watching : null);
      const distance = this.camera.position.distanceTo(g.position);
      p.avatar.eyes = self && this.first && !!this.performing; if (p.avatar.playing?.kind === 'dj') p.avatar.playing.decks = decks; if (p.avatar.playing?.kind === 'pinball') p.avatar.playing.pressed = [...pins?.games.values() ?? []].find(q => q.by === id)?.game.held; p.avatar.update(dt, distance);
      p.avatar.tag.material.opacity = Math.max(0, Math.min(1, (18 - distance) / 6));
    }
    const drew = () => { this.frames = (this.frames ?? 0) + 1; this.calls.drew?.(now); }; this.canvas.parentElement?.classList.toggle('loading', !this.flat && this.warm !== this.room);
    if (this.flat) { drew(); return drawPlan(this); }
    // The graphics card gets everything ready beside the sound, not in its way, before the first picture.
    if (this.warm !== this.room) {
      if (this.warming !== this.room) { const room = this.warming = this.room, ready = () => { if (this.warming === room) { this.warm = room; if (this.mirrorless) this.reflect(); this.judged = this.drawn = undefined; this.cut = null; this.slow = this.real = 0; this.since = performance.now(); } }; const compile = () => {
          this.renderer.setRenderTarget(this.composer?.renderTarget1 ?? null); this.renderer.compile(this.scene, this.camera);
          // Without the finishing passes the screen itself needs other programs than the room's own look at itself.
          if (!this.composer) { this.renderer.setRenderTarget(this.aside ??= new THREE.WebGLRenderTarget(4, 4, { type: THREE.HalfFloatType })); this.renderer.compile(this.scene, this.camera); } this.renderer.setRenderTarget(null); }; compile();
        // three's own compileAsync stops for good if somebody leaves, and their materials with them, while it waits.
        const check = () => { if (this.warming !== room) return; if (this.renderer.info.programs.every(p => p.isReady())) ready(); else setTimeout(check, 10); };
        // A surface whose picture comes later needs another program than one without a picture.
        Promise.race([arrived(), new Promise(done => setTimeout(done, 5000))]).then(() => { if (this.warming !== room) return; compile(); setTimeout(check, 10); }); }
      return;
    }
    // An instrument in somebody's hands isn't on its stand.
    for (const q of this.room.items) if (q.item.k === 'guitar' || q.item.k === 'bass') { const spot = q.spot ??= spotFor(q.item), by = [...this.people.values()].find(p => p.pose === 13 && Math.hypot(p.x - spot.x, p.z - spot.z) < 0.5 && (p.band?.kind ?? q.item.k) === q.item.k); q.group.visible = !by; if (by) by.avatar.paint = q.item.f ?? q.item.c; }
    for (const q of this.room.items) if (q.item.stage) { const { x, z } = q.item, spot = q.spot ??= spotFor(q.item), pole = q.pole ??= { x, y: q.item.y ?? 0, z }; for (const p of this.people.values()) p.avatar.pole = Math.hypot(p.x - spot.x, p.z - spot.z) < 0.25 ? pole : null; }
    for (const q of this.room.items) if (q.info.platters) q.info.platters.forEach((m, i) => { const n = q.item.flip ? 1 - i : i; if (decks) m.rotation.y = -(decks[n]?.[0] ?? 0) * 3.4907; });
    this.drawPins(pins, t); for (const s of this.shows ?? []) s.draw(t, this.music, this.calls.playing?.()); this.holdUp(dt); this.effects.perch();
    this.room.eye = this.camera.position;
    for (const move of this.room.moving) move(t, this.music, dt, this.people);
    this.bounced.step(this.calls.sounding?.() ? 2 : 6, [...this.people.values()].map(p => p.avatar.group).concat(this.mark, ...(this.room.dealers ?? []).filter(d => d.who).map(d => [d.who.character.group, d.pack]), this.room.keeper?.groups ?? [], this.effects.ape ?? []), dt);
    this.bounced.mirror(this.camera);
    if (this.composer) this.composer.render(dt); else this.renderer.render(this.scene, this.camera);
    this.effects.draw(dt); drew();
    // If this computer can't keep up, draw fewer pixels rather than fewer frames.
    this.real = (this.real ?? 0) * 0.8 + Math.min(0.5, (now - (before ?? now)) / 1000) * 0.2;      // one long wait isn't a slow computer
    // With sound running, that has to be decided sooner: a page that's held up for longer than others wait makes gaps.
    if (this.real > (this.calls.sounding?.() ? 0.095 : 0.2) && now - this.since > 5000 && !document.hidden) { this.since = now; if (this.calls.onSlow?.()) return; }
    this.slow = (this.slow ?? 0) * 0.95 + dt * 0.05;
    if (this.adapt !== false && now - (this.judged ?? now) > 2500) {
      this.judged = now; const want = 1 / (picked ? Math.min(60, rate) : Math.min(30, own)), pixels = now > (this.spared ?? 0);
      // When fewer pixels don't make it quicker, it isn't the graphics card that's busy, and a blurred picture is for nothing.
      const cut = this.worse < 0.75 ? this.cut : null; if (cut) this.cut = null;
      if (cut && this.real > cut.real * 0.88) { this.worse = 1; this.spared = now + 120000; Character.strain = Math.min(2, Character.strain + 1); }
      else if (this.real > 0.12) { if (pixels && this.worse > 0.5) { this.cut ??= { real: this.real }; this.worse = 0.5; } Character.strain = 2; }
      else if (this.slow > want * 1.35) { if (pixels && this.worse > 0.5) { this.cut ??= { real: this.real }; this.worse = Math.max(0.5, this.worse - 0.15); } else Character.strain = Math.min(2, Character.strain + 1); }
      else if (this.slow < want * 1.02) { if (this.worse < 1) { this.worse = Math.min(1, this.worse + 0.05); this.cut = null; } else if (Character.strain && now - (this.eased ?? 0) > 20000) { --Character.strain; this.eased = now; } }
    }
    this.judged ??= now;
  }
  /** The pinball machines, played or not. */
  drawPins(pins, t) { for (const one of this.room.items) if (one.info.pin && this.camera.position.distanceTo(one.group.position) < 14) drawMachine(one.info.pin, pins?.games.get(one.key), pins?.top, t); }
  /** Your own cup, when you look out of your own eyes. */
  holdUp(dt) {
    const mine = this.people.get(this.me), what = this.first && !this.performing && !this.table && !this.sport?.busy && !this.editing && (this.pose < 3) && (mine?.avatar.using ? mine.avatar.using.inHand : mine?.hold) || null; if ((this.cup?.what ?? null) !== what) { this.cup?.mesh.removeFromParent(); this.cup = what && { what, mesh: cup(what), t: 0 }; if (what) this.scene.add(this.cup.mesh); } if (!this.cup) return;
    const c = this.camera, { mesh } = this.cup, up = mine.avatar.drink?.up ?? 0, step = this.pose === 1 ? Math.sin((this.cup.t += dt) * 9) * 0.006 : 0; mesh.position.set(0.25 - 0.2 * up, -0.19 + 0.09 * up + step, -0.46 + 0.16 * up).applyQuaternion(c.quaternion).add(c.position); mesh.quaternion.copy(c.quaternion).multiply(new THREE.Quaternion().setFromEuler(new THREE.Euler(0.95 * up, 0, 0.06)));
  }
  /** Sitting down at a table: it has the keys, the mouse and the camera until it's given null. */
  seatAt(table) { this.table = table; this.keys.clear(); this.path = null; if (this.camera && !this.flat && !matchMedia('(prefers-reduced-motion: reduce)').matches) this.gliding = { p: this.camera.position.clone(), q: this.camera.quaternion.clone(), t: 0 }; this.far = 3; this.wasFirst = false; }
  /** The view goes to a chair at a table, and back, in one movement and never in a jump. */
  glide(dt) { const g = this.gliding, c = this.camera; if (!g) return; g.t += dt / (g.long ??= Math.min(1.8, Math.max(0.9, 0.6 + 0.32 * g.p.distanceTo(c.position)))); if (g.t >= 1) { this.gliding = null; return; } const s = g.t * g.t * (3 - 2 * g.t); c.position.lerpVectors(g.p, c.position.clone(), s); c.quaternion.slerpQuaternions(g.q, c.quaternion.clone(), s); }
  /** Something new is in the room: the graphics card gets it ready before it's drawn. */
  prepare() { if (!this.flat) this.even(); this.warm = this.warming = null; }
  dispose() { this.effects?.dispose(); this.table?.dispose(); cancelAnimationFrame(this.running); this.off.abort(); this.room?.dispose(); for (const id of [...this.people.keys()]) this.removePerson(id); if (this.flat) return; this.environment?.dispose(); this.dark?.lit.dispose(); this.aside?.dispose(); this.bounced.dispose(); this.pmrem.dispose(); this.composer?.dispose(); this.renderer.dispose(); this.renderer.forceContextLoss(); }
}
const turnTo = (from, to) => { let d = (to - from) % (Math.PI * 2); if (d > Math.PI) d -= Math.PI * 2; if (d < -Math.PI) d += Math.PI * 2; return d; };
