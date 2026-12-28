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
  outgoingLight += mix( vec3( ${glints ? '0.12' : '0.075'} ), diffuseColor.rgb, 0.85 ) * mix( uEdgeA, uEdgeB, smoothstep( -0.35, 0.35, normal.x ) ) * edge * ( 0.35 + 0.65 * saturate( high * 0.6 + 0.55 ) ) * 2.2;${skin ? '\n  outgoingLight += diffuseColor.rgb * vec3( 0.5, 0.12, 0.06 ) * pow( 1.0 - facing, 2.0 ) * 0.35 * dot( uFront + uEdgeA, vec3( 0.5 ) );' : ''}${glints ? '' : `
  // Right under a lamp, felt goes bright and not white.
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

const ACROSS = 1.7; let blot = null;
/** The dark spot where somebody stands: a wide soft one, and a small dark one under each foot, which is what makes people stand on a floor and not over it. It's there even on a computer that draws no shadows. */
export function footing() {
  blot ??= new THREE.PlaneGeometry(1, 1).rotateX(-Math.PI / 2);
  const at = { much: { value: 0 }, wide: { value: 0.5 }, left: { value: new THREE.Vector3(0.1, 0, 0) }, right: { value: new THREE.Vector3(-0.1, 0, 0) } };
  const m = new THREE.Mesh(blot, new THREE.ShaderMaterial({ uniforms: at, transparent: true, depthWrite: false, polygonOffset: true, polygonOffsetFactor: -1, polygonOffsetUnits: -1,
    vertexShader: 'varying vec2 spot; void main() { spot = position.xz * ' + ACROSS + '; gl_Position = projectionMatrix * modelViewMatrix * vec4( position, 1. ); }',
    fragmentShader: `varying vec2 spot; uniform float much, wide; uniform vec3 left, right;
      float soft( float d, float r ) { float k = max( 0., 1. - d / r ); return k * k * ( 3. - 2. * k ); }
      void main() { float a = ( 1. - .62 * soft( length( spot * vec2( 1., 1.1 ) ), wide ) ) * ( 1. - left.z * soft( distance( spot, left.xy ), .38 ) ) * ( 1. - right.z * soft( distance( spot, right.xy ), .38 ) ); gl_FragColor = vec4( 0., 0., 0., ( 1. - a ) * much ); }` }));
  m.scale.set(ACROSS, 1, ACROSS); m.renderOrder = 1; m.raycast = () => {}; return m;
}
const spot = new THREE.Vector3(), other = new THREE.Vector3();
/** Puts it under somebody: h is how high up their body is. Close by it follows their feet as they walk. */
export function stand(foot, h, size, bones) {
  const u = foot.material.uniforms; u.much.value = Math.max(0, 1 - h / 1.7); u.wide.value = Math.min(ACROSS / 2, size * (0.8 + h * 0.3)); if (!bones) { u.left.value.z = u.right.value.z = 0; return; }
  foot.updateWorldMatrix(true, false); for (const [v, ankle, toes] of [[u.left.value, bones[0], bones[1]], [u.right.value, bones[2], bones[3]]]) { spot.setFromMatrixPosition(ankle.matrixWorld).add(other.setFromMatrixPosition(toes.matrixWorld)).multiplyScalar(0.5); foot.worldToLocal(spot); v.set(spot.x * ACROSS, spot.z * ACROSS, 0.85 * Math.max(0, 1 - Math.max(0, spot.y - 0.09 * size) / 0.35)); }
}
