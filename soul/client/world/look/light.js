// Light that bounces. From a grid of points the room is looked at in every direction, small, and what arrives there lights everything standing near.
import * as THREE from 'three';
import { trace } from './trace.js';

const TILE = 8, ACROSS = 48, half = THREE.DataUtils.fromHalfFloat, toHalf = THREE.DataUtils.toHalfFloat;
const FACES = [[[1, 0, 0], [0, 1, 0]], [[-1, 0, 0], [0, 1, 0]], [[0, 1, 0], [0, 0, 1]], [[0, -1, 0], [0, 0, -1]], [[0, 0, 1], [0, 1, 0]], [[0, 0, -1], [0, 1, 0]]].map(([f, u]) => { const at = new THREE.Vector3(...f), up = new THREE.Vector3(...u), m = new THREE.Matrix4().lookAt(new THREE.Vector3(), at, up); return { turn: new THREE.Quaternion().setFromRotationMatrix(m), at, up, right: new THREE.Vector3().crossVectors(at, up) }; });

const HEAD = /* glsl */`
uniform highp sampler3D roomR, roomG, roomB; uniform vec3 roomFrom, roomTo, roomCells, roomEye; uniform float roomMuch, roomMiddle, roomLift;
#ifdef ROOM_MIRROR
uniform sampler2D roomMirror; uniform mat4 roomMirrorAt; uniform float roomMirrorMuch;
#endif
uniform sampler2D roomSheet, roomSpots, roomPoints; uniform vec3 roomSize, roomSquares; uniform vec2 roomWhole; uniform float roomTraced;
vec4 roomSeenSpots = vec4( 1. ), roomSeenPoints = vec4( 1. ); vec3 roomFound = vec3( 0. ); float roomFlat = 0.;
// Which piece of the sheet belongs to this spot of floor, ceiling or wall.
void roomLook( vec3 p, vec3 n ) {
  vec2 at, cells; float row = 0.; vec3 q = vec3( ( p.x + roomSize.x ) / ( 2. * roomSize.x ), p.y / roomSize.y, ( p.z + roomSize.z ) / ( 2. * roomSize.z ) );
  if ( n.y > .9 && p.y < .03 && p.y > -.02 ) { at = q.xz; cells = roomSquares.xz; }
  else if ( n.y < -.9 && p.y > roomSize.y - .02 ) { at = q.xz; cells = roomSquares.xz; row = roomSquares.z; }
  else if ( n.z > .9 && p.z < -roomSize.z + .02 ) { at = q.xy; cells = roomSquares.xy; row = 2. * roomSquares.z; }
  else if ( n.z < -.9 && p.z > roomSize.z - .02 ) { at = q.xy; cells = roomSquares.xy; row = 2. * roomSquares.z + roomSquares.y; }
  else if ( n.x > .9 && p.x < -roomSize.x + .02 ) { at = q.zy; cells = roomSquares.zy; row = 2. * roomSquares.z + 2. * roomSquares.y; }
  else if ( n.x < -.9 && p.x > roomSize.x - .02 ) { at = q.zy; cells = roomSquares.zy; row = 2. * roomSquares.z + 3. * roomSquares.y; }
  else return;
  vec2 uv = ( clamp( at * cells, vec2( .5 ), cells - .5 ) + vec2( 0., row ) ) / roomWhole;
  roomFlat = roomTraced; roomFound = texture2D( roomSheet, uv ).rgb; roomSeenSpots = mix( vec4( 1. ), texture2D( roomSpots, uv ), roomTraced ); roomSeenPoints = mix( vec4( 1. ), texture2D( roomPoints, uv ), roomTraced );
}
float roomClear( vec4 seen, int i ) { return i == 0 ? seen.x : i == 1 ? seen.y : i == 2 ? seen.z : i == 3 ? seen.w : 1.; }
vec3 roomAt( vec3 p ) { return ( clamp( ( p - roomFrom ) / ( roomTo - roomFrom ), 0., 1. ) * ( roomCells - 1. ) + .5 ) / roomCells; }
vec3 roomWorld( vec3 v ) { return cameraPosition + ( vec4( v, 0. ) * viewMatrix ).xyz; }
`;
const DIFFUSE = /* glsl */`
#if defined( RE_IndirectDiffuse )
  vec3 roomSpot = roomWorld( geometryPosition ), roomN = inverseTransformDirection( geometryNormal, viewMatrix ), roomUv = roomAt( roomSpot + inverseTransformDirection( nonPerturbedNormal, viewMatrix ) * .22 );
  vec4 roomShR = texture( roomR, roomUv ), roomShG = texture( roomG, roomUv ), roomShB = texture( roomB, roomUv );
  vec3 roomAll = vec3( roomShR.x, roomShG.x, roomShB.x ), roomIn = max( roomAll + vec3( dot( roomShR.yzw, roomN ), dot( roomShG.yzw, roomN ), dot( roomShB.yzw, roomN ) ), roomAll * .12 );
  roomIn = mix( roomIn, roomFound, roomFlat );
  irradiance = mix( irradiance, roomIn * roomLift, roomMuch ); iblIrradiance *= 1. - roomMuch;
  float roomNear = mix( 1., clamp( dot( mix( roomAll, roomFound, roomFlat ), vec3( .2126, .7152, .0722 ) ) / max( roomMiddle, 1e-4 ), 0., 1.6 ), roomMuch );
#endif
`;
// Reflections as if the picture of the room were painted on its walls, rather than infinitely far away.
const SHINE = /* glsl */`{
  vec3 r = reflect( - geometryViewDir, geometryNormal ); r = normalize( mix( r, geometryNormal, material.roughness * material.roughness ) ); r = inverseTransformDirection( r, viewMatrix );
  vec3 far = max( ( roomTo + .2 - roomSpot ) / r, ( roomFrom - .2 - roomSpot ) / r ); float reach = max( min( min( far.x, far.y ), far.z ), 0. );
  r = normalize( mix( r, normalize( roomSpot + r * reach - roomEye ), roomMuch ) );
  vec3 roomShine = textureCubeUV( envMap, envMapRotation * r, material.roughness ).rgb * envMapIntensity * roomNear;
  #ifdef ROOM_MIRROR
  if ( roomSpot.y < .03 && roomMirrorMuch > 0. ) { // What really stands in the room, blurred the more the duller the floor is.
    vec4 m = roomMirrorAt * vec4( roomSpot, 1. ); vec2 at = m.xy / m.w + ( roomN.xz ) * .05, d = vec2( .0028, .005 ) * ( .4 + material.roughness * 3. ); float lod = material.roughness * 9.;
    vec3 seen = textureLod( roomMirror, at, lod ).rgb * .28 + ( textureLod( roomMirror, at + d, lod ).rgb + textureLod( roomMirror, at - d, lod ).rgb + textureLod( roomMirror, at + vec2( d.x, - d.y ), lod ).rgb + textureLod( roomMirror, at + vec2( - d.x, d.y ), lod ).rgb ) * .18;
    roomShine = mix( roomShine, min( seen, vec3( 6. ) ), roomMirrorMuch );
  }
  #endif
  radiance += roomShine;
}`;

export class RoomLight {
  constructor(renderer, scene) {
    this.renderer = renderer; this.scene = scene; this.on = false; this.pace = 4; this.known = new WeakSet(); this.kept = new Map();
    const none = this.volume(1, 1, 1); this.nothing = new THREE.DataTexture(new Uint8Array(4).fill(255), 1, 1); this.nothing.needsUpdate = true;
    this.uniforms = { roomR: { value: none[0] }, roomG: { value: none[1] }, roomB: { value: none[2] }, roomFrom: { value: new THREE.Vector3(-1, -1, -1) }, roomTo: { value: new THREE.Vector3(1, 1, 1) }, roomCells: { value: new THREE.Vector3(1, 1, 1) }, roomEye: { value: new THREE.Vector3(0, 1.7, 0.6) }, roomMuch: { value: 0 }, roomMiddle: { value: 1 }, roomLift: { value: 2.2 }, roomSheet: { value: this.nothing }, roomSpots: { value: this.nothing }, roomPoints: { value: this.nothing }, roomSize: { value: new THREE.Vector3(1, 1, 1) }, roomSquares: { value: new THREE.Vector3(1, 1, 1) }, roomWhole: { value: new THREE.Vector2(1, 1) }, roomTraced: { value: 0 }, roomMirror: { value: this.nothing }, roomMirrorAt: { value: new THREE.Matrix4() }, roomMirrorMuch: { value: 0 } };
    this.camera = new THREE.PerspectiveCamera(90, 1, 0.03, 60); this.camera.matrixAutoUpdate = true;
  }
  volume(x, y, z) { return [0, 1, 2].map(() => { const t = new THREE.Data3DTexture(new Uint16Array(x * y * z * 4), x, y, z); t.format = THREE.RGBAFormat; t.type = THREE.HalfFloatType; t.minFilter = t.magFilter = THREE.LinearFilter; t.unpackAlignment = 1; t.needsUpdate = true; return t; }); }
  /** Teaches the room's own surfaces to take this light. Other windows that share them aren't changed. */
  teach(root) {
    const me = this;
    root.traverse(o => { for (const m of [o.material].flat()) if (m?.isMeshStandardMaterial && !this.known.has(m)) {
      this.known.add(m); if (/(Floor)$/.test(m.name)) { this.floors ??= []; this.floors.push(m); } const before = m.onBeforeCompile;
      m.onBeforeCompile = function (s, renderer) {
        before.call(this, s, renderer); if (renderer !== me.renderer) return;
        // Without this light too: three keeps both programs but only the newest values, so coming back to this light would find none and draw black.
        Object.assign(s.uniforms, me.uniforms); if (!me.on) return;
        s.fragmentShader = s.fragmentShader.replace('#include <common>', '#include <common>\n' + (me.shiny && me.floors?.includes(this) ? '#define ROOM_MIRROR\n' : '') + HEAD)
          .replace('#include <lights_fragment_begin>', THREE.ShaderChunk.lights_fragment_begin.replace('vec3 geometryClearcoatNormal', 'roomLook( roomWorld( geometryPosition ), inverseTransformDirection( nonPerturbedNormal, viewMatrix ) );\nvec3 geometryClearcoatNormal')
            .replace('getSpotLightInfo( spotLight, geometryPosition, directLight );', '$&\n#if UNROLLED_LOOP_INDEX >= NUM_SPOT_LIGHT_SHADOWS\ndirectLight.color *= roomClear( roomSeenSpots, UNROLLED_LOOP_INDEX - NUM_SPOT_LIGHT_SHADOWS );\n#endif').replace('getPointLightInfo( pointLight, geometryPosition, directLight );', '$&\ndirectLight.color *= roomClear( roomSeenPoints, UNROLLED_LOOP_INDEX );'))
          .replace('#include <lights_fragment_maps>', THREE.ShaderChunk.lights_fragment_maps.replace('radiance += getIBLRadiance( geometryViewDir, geometryNormal, material.roughness );', SHINE).replace('#if defined( USE_ENVMAP ) && defined( RE_IndirectSpecular )', () => DIFFUSE + '#if defined( USE_ENVMAP ) && defined( RE_IndirectSpecular )'));
      };
      m.customProgramCacheKey = () => `room ${me.on} ${me.shiny && !!me.floors?.includes(m)}`; m.needsUpdate = true;
    } });
  }
  get measured() { return this.on && this.kept.has(this.key); }
  /** Real reflections in the floor, for computers that can draw the room twice. */
  mirrored(on) { if (!!this.shiny === on) return; this.shiny = on; for (const m of this.floors ?? []) m.needsUpdate = true; if (!on) { this.glass?.dispose(); this.glass = null; this.uniforms.roomMirror.value = this.nothing; this.uniforms.roomMirrorMuch.value = 0; } }
  /** Draws the room as the floor sees it. */
  mirror(camera) {
    const { renderer, scene, room } = this; if (!this.shiny || !this.on || !room?.whole) return; const size = renderer.getDrawingBufferSize(this.pixels ??= new THREE.Vector2()), W = Math.max(8, size.x >> 1), H = Math.max(8, size.y >> 1);
    if (!this.glass) { this.glass = new THREE.WebGLRenderTarget(W, H, { type: THREE.HalfFloatType, generateMipmaps: true, minFilter: THREE.LinearMipmapLinearFilter }); this.under = new THREE.PerspectiveCamera(); } if (this.glass.width !== W || this.glass.height !== H) this.glass.setSize(W, H);
    camera.updateMatrixWorld(); const c = this.under, e = camera.matrixWorld.elements; c.position.set(e[12], -e[13], e[14]); c.up.set(e[4], -e[5], e[6]); c.lookAt(e[12] - e[8], -e[13] + e[9], e[14] - e[10]); c.projectionMatrix.copy(camera.projectionMatrix); c.projectionMatrixInverse.copy(camera.projectionMatrixInverse); c.updateMatrixWorld();
    const u = this.uniforms, floor = room.whole.children.filter(m => this.floors.includes(m.material)), was = { target: renderer.getRenderTarget(), shadows: renderer.shadowMap.autoUpdate }; for (const m of floor) m.visible = false;
    u.roomMirrorAt.value.set(0.5, 0, 0, 0.5, 0, 0.5, 0, 0.5, 0, 0, 0.5, 0.5, 0, 0, 0, 1).multiply(c.projectionMatrix).multiply(c.matrixWorldInverse); u.roomMirror.value = this.nothing; renderer.shadowMap.autoUpdate = false; renderer.setRenderTarget(this.glass); renderer.render(scene, c);
    renderer.setRenderTarget(was.target); renderer.shadowMap.autoUpdate = was.shadows; for (const m of floor) m.visible = true; u.roomMirror.value = this.glass.texture; u.roomMirrorMuch.value = u.roomMuch.value;
  }
  /** On a weak computer the room keeps its simple light. */
  allow(on, root) { if (this.on === on) return; this.on = on; root?.traverse(o => { for (const m of [o.material].flat()) if (m && this.known.has(m)) m.needsUpdate = true; }); }
  /** Begins measuring a room. `key` says which, so one that was measured before is right at once. */
  start(room, key, bounces = 2) {
    this.job = null; this.uniforms.roomMuch.value = this.uniforms.roomTraced.value = 0; this.tracing?.stop(); this.tracing = this.traced = null; this.room = room; this.fakes(true);
    if (!this.on || !room?.size) return;
    const { w, d, h } = room.size, n = [Math.min(12, Math.round(w * 2 / 1.35) + 1), 3, Math.min(10, Math.round(d * 2 / 1.35) + 1)], from = new THREE.Vector3(-w + 0.22, 0.2, -d + 0.22), to = new THREE.Vector3(w - 0.22, h - 0.25, d - 0.22);
    this.key = key; this.size = { n, from, to };
    const kept = this.kept.get(key); if (kept) { this.show(kept); this.uniforms.roomMuch.value = 1; this.onReady?.(); this.rays(kept); return; }
    const spots = []; for (let z = 0; z < n[2]; ++z) for (let y = 0; y < n[1]; ++y) for (let x = 0; x < n[0]; ++x) { const p = new THREE.Vector3(x / (n[0] - 1), y / (n[1] - 1), z / (n[2] - 1)).multiply(to.clone().sub(from)).add(from); spots.push({ p, buried: room.items.some(({ box, info }) => !info.zone && !info.wall && !info.flat && !info.hang && !info.thin && p.y < info.h && p.x > box[0] && p.x < box[2] && p.z > box[1] && p.z < box[3]) }); }
    const many = spots.length * 6; this.target?.dispose();
    this.target = new THREE.WebGLRenderTarget(ACROSS * TILE, Math.ceil(many / ACROSS) * TILE, { type: THREE.HalfFloatType, minFilter: THREE.NearestFilter, magFilter: THREE.NearestFilter });
    this.job = { room, key, spots, many, at: 0, bounce: 0, bounces, next: null };
  }
  /** The shadows painted under things and into corners, which the traced ones replace. */
  fakes(on) { this.room?.group.traverse(o => { if (o.material?.userData?.fake) o.visible = on; }); }
  /** Then the fine part: soft shadows on floor, walls and ceiling. */
  async rays(kept) {
    const { room } = this; if (!kept.traced) { const job = this.tracing = trace(room, { n: kept.n, from: kept.from.toArray(), to: kept.to.toArray(), data: kept.data }, { calm: () => this.hurry || (this.calm?.() ?? true), sky: this.sky?.() }); kept.traced = await job.result; if (this.tracing !== job) { return; } this.tracing = null; if (!kept.traced) return; }
    const u = this.uniforms, t = this.traced = kept.traced; u.roomSheet.value = t.sheet; u.roomSpots.value = t.spots; u.roomPoints.value = t.points; u.roomSquares.value.set(...t.cells); u.roomSize.value.set(...t.size); u.roomWhole.value.set(...t.whole); this.fakes(false);
  }
  show({ maps, n, from, to, middle }) { const u = this.uniforms; [u.roomR.value, u.roomG.value, u.roomB.value] = maps; u.roomCells.value.set(...n); u.roomFrom.value.copy(from); u.roomTo.value.copy(to); u.roomMiddle.value = middle; }
  /** A few looks round, for as long as `ms` allows. `hide` are the people, who aren't part of the room. */
  step(ms, hide = [], dt = 0.016) {
    const u = this.uniforms, { job, renderer, scene } = this;
    if (!job) { if (this.on && u.roomMuch.value < 1 && this.kept.has(this.key)) u.roomMuch.value = Math.min(1, u.roomMuch.value + dt / 0.9); if (this.traced && u.roomTraced.value < 1) u.roomTraced.value = Math.min(1, u.roomTraced.value + dt / 1.2); return; }
    if (job.reading) return;
    // As many looks as fit: more while pictures come quickly, fewer as soon as they don't.
    this.pace = Math.max(1, Math.min(40, dt < 0.021 ? this.pace + 1 : dt < 0.034 ? this.pace : this.pace * 0.6)); let left = this.hurry ? Infinity : Math.floor(this.pace);
    const end = performance.now() + ms, was = { much: u.roomMuch.value, target: renderer.getRenderTarget(), shadows: renderer.shadowMap.autoUpdate, world: scene.matrixWorldAutoUpdate, auto: renderer.autoClear }, shown = hide.filter(g => g.visible), now = { maps: [u.roomR.value, u.roomG.value, u.roomB.value], n: u.roomCells.value.toArray(), from: u.roomFrom.value.clone(), to: u.roomTo.value.clone(), middle: u.roomMiddle.value };
    for (const g of shown) g.visible = false;
    if (job.next) this.show(job.next); else this.show({ maps: this.blank ??= this.volume(1, 1, 1), n: [1, 1, 1], from: this.size.from, to: this.size.to, middle: 1e4 });
    u.roomMirrorMuch.value = 0; u.roomMuch.value = 1; renderer.shadowMap.autoUpdate = false; renderer.autoClear = true; scene.updateMatrixWorld(); scene.matrixWorldAutoUpdate = false; const { target, camera } = this; target.scissorTest = true;
    do {
      const spot = job.spots[Math.floor(job.at / 6)], face = FACES[job.at % 6], x = job.at % ACROSS * TILE, y = Math.floor(job.at / ACROSS) * TILE;
      if (!spot.buried) { camera.position.copy(spot.p); camera.quaternion.copy(face.turn); camera.updateMatrixWorld(); target.viewport.set(x, y, TILE, TILE); target.scissor.set(x, y, TILE, TILE); renderer.setRenderTarget(target); renderer.render(scene, camera); }
    } while (++job.at < job.many && --left > 0 && performance.now() < end);
    renderer.setRenderTarget(was.target); renderer.shadowMap.autoUpdate = was.shadows; renderer.autoClear = was.auto; scene.matrixWorldAutoUpdate = was.world; for (const g of shown) g.visible = true;
    this.show(now); u.roomMuch.value = was.much;
    if (job.at < job.many) return;
    const { width, height } = target, data = new Uint16Array(width * height * 4); job.reading = true;
    renderer.readRenderTargetPixelsAsync(target, 0, 0, width, height, data).then(() => { if (this.job === job) this.gather(job, data, width); }).catch(() => { if (this.job === job) this.job = null; });
  }
  gather(job, data, width) {
    const { n, from, to } = this.size, maps = this.volume(...n), sums = job.spots.map(() => null);
    job.spots.forEach((spot, s) => { if (spot.buried) return; const sum = sums[s] = new Float64Array(12);
      for (let f = 0; f < 6; ++f) { const tile = s * 6 + f, X = tile % ACROSS * TILE, Y = Math.floor(tile / ACROSS) * TILE, { at, up, right } = FACES[f];
        for (let j = 0; j < TILE; ++j) for (let i = 0; i < TILE; ++i) { const a = (i + 0.5) / TILE * 2 - 1, b = (j + 0.5) / TILE * 2 - 1, l = 1 / Math.sqrt(1 + a * a + b * b), solid = 4 / (TILE * TILE) * l * l * l, q = ((Y + j) * width + X + i) * 4, dir = [at.x + right.x * a + up.x * b, at.y + right.y * a + up.y * b, at.z + right.z * a + up.z * b];
          for (let c = 0; c < 3; ++c) { const v = Math.min(6, half(data[q + c]) || 0) * solid; sum[c * 4] += v * 0.25; for (let k = 0; k < 3; ++k) sum[c * 4 + 1 + k] += v * 0.5 * dir[k] * l; } } } });
    // Lamps too soft or too far to be worth a real light are added here: everything gets them, nothing casts a shadow.
    const push = new THREE.Vector3(), place = new THREE.Vector3(); for (const l of job.room.lights) if (l.userData.soft && l.intensity > 0) { l.getWorldPosition(place); job.spots.forEach(({ p }, s) => { if (!sums[s]) return; push.copy(place).sub(p); const far = Math.max(0.35, push.length()), cut = l.distance ? Math.max(0, 1 - (far / l.distance) ** 4) ** 2 : 1, power = l.intensity * cut * far ** -l.decay; push.normalize(); [l.color.r, l.color.g, l.color.b].forEach((c, i) => { sums[s][i * 4] += c * power / 4; for (let k = 0; k < 3; ++k) sums[s][i * 4 + 1 + k] += c * power / 2 * push.getComponent(k); }); }); }
    // A point inside a cupboard sees nothing, so it takes what its neighbours have.
    const at = (x, y, z) => x < 0 || y < 0 || z < 0 || x >= n[0] || y >= n[1] || z >= n[2] ? null : sums[x + n[0] * (y + n[1] * z)];
    for (let round = 0; round < 4; ++round) { const found = []; sums.forEach((s, i) => { if (s) return; const x = i % n[0], y = Math.floor(i / n[0]) % n[1], z = Math.floor(i / n[0] / n[1]), near = [at(x - 1, y, z), at(x + 1, y, z), at(x, y, z - 1), at(x, y, z + 1), at(x, y + 1, z), at(x, y - 1, z)].filter(Boolean); if (near.length) found.push([i, near[0].map((_, k) => near.reduce((t, q) => t + q[k], 0) / near.length)]); }); for (const [i, s] of found) sums[i] = s; }
    let all = 0; sums.forEach((s, i) => { if (!s) return; all += s[0] * 0.2126 + s[4] * 0.7152 + s[8] * 0.0722; maps.forEach((m, c) => { for (let k = 0; k < 4; ++k) m.image.data[i * 4 + k] = toHalf(s[c * 4 + k]); }); });
    const old = job.next; job.next = { maps, n, from, to, middle: all / sums.length, data: Float32Array.from({ length: sums.length * 12 }, (_, i) => sums[Math.floor(i / 12)]?.[i % 12] ?? 0) }; old?.maps.forEach(m => m.dispose());
    if (++job.bounce < job.bounces) { job.at = 0; job.reading = false; return; }
    this.kept.set(job.key, job.next); if (this.kept.size > 6) { const [first, gone] = this.kept.entries().next().value; this.kept.delete(first); gone.maps.forEach(m => m.dispose()); }
    this.show(job.next); this.job = null; this.target.dispose(); this.target = null; this.onReady?.(); this.rays(job.next);
  }
  dispose() { this.job = null; this.tracing?.stop(); this.target?.dispose(); for (const { maps } of this.kept.values()) maps.forEach(m => m.dispose()); this.kept.clear(); }
}
