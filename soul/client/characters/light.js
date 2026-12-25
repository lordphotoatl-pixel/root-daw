// The light on people, and soft shadows. A room's own lamps do most of it; this adds what a photographer would: a big soft lamp by the camera, an edge of light from behind, and a shade under chins and arms.
import * as THREE from 'three';
/** Shared by everybody on screen. Rooms set it with lightPeople(). */
export const LAMP = { uFront: { value: new THREE.Color('#fff0e2').multiplyScalar(0.2) }, uEdgeA: { value: new THREE.Color('#ffd9c2').multiplyScalar(0.5) }, uEdgeB: { value: new THREE.Color('#bcd4f2').multiplyScalar(0.42) }, uUnder: { value: 0.54 } };
/** sky and accent: colours of the room. much: how strong; 1 is a room at night. */
export function lightPeople({ sky = '#c9d6e4', accent = '#ffd9c2', much = 1 } = {}) {
  LAMP.uFront.value.set('#ffeede').multiplyScalar(0.2 * much); LAMP.uEdgeA.value.set(accent).lerp(new THREE.Color('#ffe4d2'), 0.62).multiplyScalar(0.55 * much); LAMP.uEdgeB.value.set(sky).lerp(new THREE.Color('#d5e4f7'), 0.4).multiplyScalar(0.46 * much);
}
export const LAMPS = 'uniform vec3 uFront, uEdgeA, uEdgeB;\nuniform float uUnder;';
/** Goes in just before the colour of a spot is final. `skin` lets light through the thin edges of skin. */
export const lit = (skin, glints) => `{ vec3 toEye = normalize( vViewPosition ), up = normalize( ( viewMatrix * vec4( 0.0, 1.0, 0.0, 0.0 ) ).xyz ); float facing = saturate( dot( normal, toEye ) ), high = dot( normal, up ), edge = pow( 1.0 - facing, 3.0 );
  outgoingLight *= mix( uUnder, 1.0, smoothstep( -0.85, 0.25, high ) );
  outgoingLight += diffuseColor.rgb * uFront * saturate( ( dot( normal, normalize( vec3( -0.45, 0.62, 0.66 ) ) ) + 0.45 ) / 1.45 );
  outgoingLight += mix( vec3( 0.12 ), diffuseColor.rgb, 0.85 ) * mix( uEdgeA, uEdgeB, smoothstep( -0.35, 0.35, normal.x ) ) * edge * ( 0.35 + 0.65 * saturate( high * 0.6 + 0.55 ) ) * 2.2;${skin ? '\n  outgoingLight += diffuseColor.rgb * vec3( 0.5, 0.12, 0.06 ) * pow( 1.0 - facing, 2.0 ) * 0.35 * dot( uFront + uEdgeA, vec3( 0.5 ) );' : ''}${glints ? '' : `
  // Right under a lamp, clay goes bright and not white.
  float most = max( outgoingLight.r, max( outgoingLight.g, outgoingLight.b ) ); if ( most > 0.42 ) outgoingLight *= ( 0.42 + 0.46 * ( 1.0 - exp( ( 0.42 - most ) / 0.62 ) ) ) / most;`} }
#include <opaque_fragment>`;

// Shadows are sharp where something touches and softer the further they fall, as they are under a real lamp.
const from = '#elif defined( SHADOWMAP_TYPE_PCF_SOFT )', to = '#elif defined( SHADOWMAP_TYPE_VSM )', chunk = THREE.ShaderChunk.shadowmap_pars_fragment, a = chunk.indexOf(from), b = chunk.indexOf(to, a);
if (a > 0 && b > a) THREE.ShaderChunk.shadowmap_pars_fragment = chunk.slice(0, a) + `${from}
			vec2 texel = vec2( 1.0 ) / shadowMapSize; float spin = 6.2831853 * fract( 52.9829189 * fract( dot( gl_FragCoord.xy, vec2( 0.06711056, 0.00583715 ) ) ) ), wide = shadowMapSize.x / 1024.0 * shadowRadius, found = 0.0, depths = 0.0;
			for ( int i = 0; i < 7; i ++ ) { float r = sqrt( ( float( i ) + 0.5 ) / 7.0 ) * 11.0 * wide, t = float( i ) * 2.3999632 + spin; float d = unpackRGBAToDepth( texture2D( shadowMap, shadowCoord.xy + vec2( cos( t ), sin( t ) ) * r * texel ) ); if ( d < shadowCoord.z ) { found += 1.0; depths += d; } }
			if ( found > 0.5 ) {
				float gap = ( 1.0 - depths / found ) / max( 0.0001, 1.0 - shadowCoord.z ) - 1.0, size = clamp( gap * 26.0, 1.1, 10.0 ) * wide; shadow = 0.0;
				for ( int i = 0; i < 14; i ++ ) { float r = sqrt( ( float( i ) + 0.5 ) / 14.0 ) * size, t = float( i ) * 2.3999632 + spin; shadow += texture2DCompare( shadowMap, shadowCoord.xy + vec2( cos( t ), sin( t ) ) * r * texel, shadowCoord.z ); }
				shadow /= 14.0;
			}

		` + chunk.slice(b);

let blot = null;
/** The dark spot where somebody stands. It's there even on a computer that draws no shadows. */
export function footing() {
  if (!blot) { const n = 64, data = new Uint8Array(n * n * 4); for (let i = 0; i < n * n; ++i) { const d = Math.hypot(i % n - 31.5, Math.floor(i / n) - 31.5) / 31.5, k = Math.max(0, 1 - d); data[i * 4 + 3] = 255 * k * k * (3 - 2 * k); } const map = new THREE.DataTexture(data, n, n); map.magFilter = map.minFilter = THREE.LinearFilter; map.needsUpdate = true; blot = { map, shape: new THREE.PlaneGeometry(1, 1).rotateX(-Math.PI / 2) }; }
  const m = new THREE.Mesh(blot.shape, new THREE.MeshBasicMaterial({ color: '#000', map: blot.map, transparent: true, opacity: 0.5, depthWrite: false, polygonOffset: true, polygonOffsetFactor: -1, polygonOffsetUnits: -1 })); m.renderOrder = 1; m.raycast = () => {}; return m;
}
