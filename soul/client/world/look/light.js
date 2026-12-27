// Light that bounces. From a grid of points the room is looked at in every direction, small, and what arrives there lights everything standing near.
import * as THREE from 'three';

const TILE = 8, ACROSS = 48, half = THREE.DataUtils.fromHalfFloat, toHalf = THREE.DataUtils.toHalfFloat;
const FACES = [[[1, 0, 0], [0, 1, 0]], [[-1, 0, 0], [0, 1, 0]], [[0, 1, 0], [0, 0, 1]], [[0, -1, 0], [0, 0, -1]], [[0, 0, 1], [0, 1, 0]], [[0, 0, -1], [0, 1, 0]]].map(([f, u]) => { const at = new THREE.Vector3(...f), up = new THREE.Vector3(...u), m = new THREE.Matrix4().lookAt(new THREE.Vector3(), at, up); return { turn: new THREE.Quaternion().setFromRotationMatrix(m), at, up, right: new THREE.Vector3().crossVectors(at, up) }; });

const HEAD = /* glsl */`
uniform highp sampler3D roomR, roomG, roomB; uniform vec3 roomFrom, roomTo, roomCells, roomEye; uniform float roomMuch, roomMiddle, roomLift;
vec3 roomAt( vec3 p ) { return ( clamp( ( p - roomFrom ) / ( roomTo - roomFrom ), 0., 1. ) * ( roomCells - 1. ) + .5 ) / roomCells; }
vec3 roomWorld( vec3 v ) { return cameraPosition + ( vec4( v, 0. ) * viewMatrix ).xyz; }
`;
const DIFFUSE = /* glsl */`
#if defined( RE_IndirectDiffuse )
  vec3 roomSpot = roomWorld( geometryPosition ), roomN = inverseTransformDirection( geometryNormal, viewMatrix ), roomUv = roomAt( roomSpot + inverseTransformDirection( nonPerturbedNormal, viewMatrix ) * .22 );
  vec4 roomShR = texture( roomR, roomUv ), roomShG = texture( roomG, roomUv ), roomShB = texture( roomB, roomUv );
  vec3 roomAll = vec3( roomShR.x, roomShG.x, roomShB.x ), roomIn = max( roomAll + vec3( dot( roomShR.yzw, roomN ), dot( roomShG.yzw, roomN ), dot( roomShB.yzw, roomN ) ), roomAll * .12 );
  irradiance = mix( irradiance, roomIn * roomLift, roomMuch ); iblIrradiance *= 1. - roomMuch;
  float roomNear = mix( 1., clamp( dot( roomAll, vec3( .2126, .7152, .0722 ) ) / max( roomMiddle, 1e-4 ), 0., 1.6 ), roomMuch );
#endif
`;
// Reflections as if the picture of the room were painted on its walls, rather than infinitely far away.
const SHINE = /* glsl */`{
  vec3 r = reflect( - geometryViewDir, geometryNormal ); r = normalize( mix( r, geometryNormal, material.roughness * material.roughness ) ); r = inverseTransformDirection( r, viewMatrix );
  vec3 far = max( ( roomTo + .2 - roomSpot ) / r, ( roomFrom - .2 - roomSpot ) / r ); float reach = max( min( min( far.x, far.y ), far.z ), 0. );
  r = normalize( mix( r, normalize( roomSpot + r * reach - roomEye ), roomMuch ) );
  radiance += textureCubeUV( envMap, envMapRotation * r, material.roughness ).rgb * envMapIntensity * roomNear;
}`;

export class RoomLight {
  constructor(renderer, scene) {
    this.renderer = renderer; this.scene = scene; this.on = false; this.pace = 4; this.known = new WeakSet(); this.kept = new Map();
    const none = this.volume(1, 1, 1);
    this.uniforms = { roomR: { value: none[0] }, roomG: { value: none[1] }, roomB: { value: none[2] }, roomFrom: { value: new THREE.Vector3(-1, -1, -1) }, roomTo: { value: new THREE.Vector3(1, 1, 1) }, roomCells: { value: new THREE.Vector3(1, 1, 1) }, roomEye: { value: new THREE.Vector3(0, 1.7, 0.6) }, roomMuch: { value: 0 }, roomMiddle: { value: 1 }, roomLift: { value: 2.2 } };
    this.camera = new THREE.PerspectiveCamera(90, 1, 0.03, 60); this.camera.matrixAutoUpdate = true;
  }
  volume(x, y, z) { return [0, 1, 2].map(() => { const t = new THREE.Data3DTexture(new Uint16Array(x * y * z * 4), x, y, z); t.format = THREE.RGBAFormat; t.type = THREE.HalfFloatType; t.minFilter = t.magFilter = THREE.LinearFilter; t.unpackAlignment = 1; t.needsUpdate = true; return t; }); }
  /** Teaches the room's own surfaces to take this light. Other windows that share them aren't changed. */
  teach(root) {
    const me = this;
    root.traverse(o => { for (const m of [o.material].flat()) if (m?.isMeshStandardMaterial && !this.known.has(m)) {
      this.known.add(m); const before = m.onBeforeCompile;
      m.onBeforeCompile = function (s, renderer) {
        before.call(this, s, renderer); if (!me.on || renderer !== me.renderer) return;
        Object.assign(s.uniforms, me.uniforms);
        s.fragmentShader = s.fragmentShader.replace('#include <common>', '#include <common>\n' + HEAD)
          .replace('#include <lights_fragment_maps>', THREE.ShaderChunk.lights_fragment_maps.replace('radiance += getIBLRadiance( geometryViewDir, geometryNormal, material.roughness );', SHINE).replace('#if defined( USE_ENVMAP ) && defined( RE_IndirectSpecular )', () => DIFFUSE + '#if defined( USE_ENVMAP ) && defined( RE_IndirectSpecular )'));
      };
      m.customProgramCacheKey = () => `room ${me.on}`; m.needsUpdate = true;
    } });
  }
  get measured() { return this.on && this.kept.has(this.key); }
  /** On a weak computer the room keeps its simple light. */
  allow(on, root) { if (this.on === on) return; this.on = on; root?.traverse(o => { for (const m of [o.material].flat()) if (m && this.known.has(m)) m.needsUpdate = true; }); }
  /** Begins measuring a room. `key` says which, so one that was measured before is right at once. */
  start(room, key, bounces = 2) {
    this.job = null; this.uniforms.roomMuch.value = 0;
    if (!this.on || !room?.size) return;
    const { w, d, h } = room.size, n = [Math.min(12, Math.round(w * 2 / 1.35) + 1), 3, Math.min(10, Math.round(d * 2 / 1.35) + 1)], from = new THREE.Vector3(-w + 0.22, 0.2, -d + 0.22), to = new THREE.Vector3(w - 0.22, h - 0.25, d - 0.22);
    this.key = key; this.size = { n, from, to };
    const kept = this.kept.get(key); if (kept) { this.show(kept); this.uniforms.roomMuch.value = 1; this.onReady?.(); return; }
    const spots = []; for (let z = 0; z < n[2]; ++z) for (let y = 0; y < n[1]; ++y) for (let x = 0; x < n[0]; ++x) { const p = new THREE.Vector3(x / (n[0] - 1), y / (n[1] - 1), z / (n[2] - 1)).multiply(to.clone().sub(from)).add(from); spots.push({ p, buried: room.items.some(({ box, info }) => !info.zone && !info.wall && !info.flat && !info.hang && !info.thin && p.y < info.h && p.x > box[0] && p.x < box[2] && p.z > box[1] && p.z < box[3]) }); }
    const many = spots.length * 6; this.target?.dispose();
    this.target = new THREE.WebGLRenderTarget(ACROSS * TILE, Math.ceil(many / ACROSS) * TILE, { type: THREE.HalfFloatType, minFilter: THREE.NearestFilter, magFilter: THREE.NearestFilter });
    this.job = { room, key, spots, many, at: 0, bounce: 0, bounces, next: null };
  }
  show({ maps, n, from, to, middle }) { const u = this.uniforms; [u.roomR.value, u.roomG.value, u.roomB.value] = maps; u.roomCells.value.set(...n); u.roomFrom.value.copy(from); u.roomTo.value.copy(to); u.roomMiddle.value = middle; }
  /** A few looks round, for as long as `ms` allows. `hide` are the people, who aren't part of the room. */
  step(ms, hide = [], dt = 0.016) {
    const u = this.uniforms, { job, renderer, scene } = this;
    if (!job) { if (this.on && u.roomMuch.value < 1 && this.kept.has(this.key)) u.roomMuch.value = Math.min(1, u.roomMuch.value + dt / 0.9); return; }
    if (job.reading) return;
    // As many looks as fit: more while pictures come quickly, fewer as soon as they don't.
    this.pace = Math.max(1, Math.min(40, dt < 0.021 ? this.pace + 1 : dt < 0.034 ? this.pace : this.pace * 0.6)); let left = this.hurry ? Infinity : Math.floor(this.pace);
    const end = performance.now() + ms, was = { much: u.roomMuch.value, target: renderer.getRenderTarget(), shadows: renderer.shadowMap.autoUpdate, world: scene.matrixWorldAutoUpdate, auto: renderer.autoClear }, shown = hide.filter(g => g.visible), now = { maps: [u.roomR.value, u.roomG.value, u.roomB.value], n: u.roomCells.value.toArray(), from: u.roomFrom.value.clone(), to: u.roomTo.value.clone(), middle: u.roomMiddle.value };
    for (const g of shown) g.visible = false;
    if (job.next) this.show(job.next); else this.show({ maps: this.blank ??= this.volume(1, 1, 1), n: [1, 1, 1], from: this.size.from, to: this.size.to, middle: 1e4 });
    u.roomMuch.value = 1; renderer.shadowMap.autoUpdate = false; renderer.autoClear = true; scene.updateMatrixWorld(); scene.matrixWorldAutoUpdate = false; const { target, camera } = this; target.scissorTest = true;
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
    const old = job.next; job.next = { maps, n, from, to, middle: all / sums.length }; old?.maps.forEach(m => m.dispose());
    if (++job.bounce < job.bounces) { job.at = 0; job.reading = false; return; }
    this.kept.set(job.key, job.next); if (this.kept.size > 6) { const [first, gone] = this.kept.entries().next().value; this.kept.delete(first); gone.maps.forEach(m => m.dispose()); }
    this.show(job.next); this.job = null; this.target.dispose(); this.target = null; this.onReady?.();
  }
  dispose() { this.job = null; this.target?.dispose(); for (const { maps } of this.kept.values()) maps.forEach(m => m.dispose()); this.kept.clear(); }
}
