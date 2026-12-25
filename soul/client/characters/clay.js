// The fine work on clay people, drawn by the graphics card from where each spot was sculpted: stitches, seams, ribs, zip teeth, strands of hair, finger marks.
// Nothing here adds a triangle, and none of it is used from afar or on a weak computer.
import { EYE } from './rig.js';
import { PARTS } from './look.js';
export const STUFF = { plain: 0, skin: 1, denim: 2, cotton: 3, fleece: 4, rib: 5, puffer: 6, track: 7, zip: 8, lace: 9, sole: 10, shoe: 11, mesh: 12, canvas: 13, knit: 14, strands: 15, curls: 16, short: 17, metal: 18, leather: 19, plaid: 20, stripes: 21, camo: 22, fur: 23, pearl: 24, chunky: 25 };
const S = STUFF, HEMS = { jeans: 0.055, bigjeans: 0.004, baggy: 0.012, shorts: 0.575, court: 0.475, joggers: 0.115, trackpants: 0.04, leggings: 0.09, tee: 0.905, bigtee: 0.845, longsleeve: 0.905, crop: 1.115, shirt: 0.885, hoodie: 0.915, jacket: 0.94, track: 0.92, puffer: 0.925, jersey: 0.86, tank: 0.9, ribtank: 0.905, croptank: 1.105, halter: 1.09, rollneck: 0.905, cutoff: 0.865, flares: 0.004, bikers: 0.565, denim: 0.95, denimskirt: 0.665, flannel: 0.865 }, SLEEVES = { tee: 0.155, bigtee: 0.235, crop: 0.12, longsleeve: 0.485, shirt: 0.485, rollneck: 0.485 };
const CLOTH = { jeans: S.denim, bigjeans: S.denim, baggy: S.cotton, shorts: S.cotton, court: S.mesh, jersey: S.mesh, joggers: S.fleece, hoodie: S.fleece, trackpants: S.track, track: S.track, puffer: S.puffer, leggings: S.plain, skirt: S.plain, bra: S.plain, dress: S.plain, ribtank: S.rib, croptank: S.rib, sweater: S.chunky, cardigan: S.chunky, mini: S.plain, denimskirt: S.denim, slitskirt: S.denim, leather: S.leather, flares: S.denim, bikers: S.plain, denim: S.denim, varsity: S.fleece, coat: S.fleece, fur: S.fur, vest: S.puffer }, PATTERN = [0, S.plaid, S.stripes, S.camo];
const CURLY = ['afro', 'puffs', 'hightop', 'curls', 'frohawk'], CLOSE = ['buzz', 'fade'], HAT = ['cap', 'snapback', 'backwards', 'bucket'];
/** What one spot of one part is made of: [stuff, height of the hem, length of the sleeve]. */
export function stuffOf(name, tag, y, pattern = 0) {
  const [group, kind] = name.split('.'), hem = HEMS[kind] ?? -9, sleeve = SLEEVES[kind] ?? 9;
  if (!kind) return [name === 'lashes' || name === 'mouth' ? 0 : S.skin, 0, 9];
  if (group === 'chain' || group === 'pierced') return [tag === 2 ? S.pearl : S.metal, -9, 9];
  if (group === 'carried') return [tag === 5 ? S.metal : kind === 'scarf' ? S.chunky : kind === 'belt' ? S.leather : S.track, -9, 9];
  if (group === 'extra') return [tag === 5 || kind === 'diamonds' ? S.metal : 0, -9, 9];
  if (group === 'beard' || group === 'brows') return [S.short, -9, 9];
  if (group === 'hair' && tag === 5) return [S.metal, -9, 9];
  if (group === 'hair') return [tag === 0 ? CURLY.includes(kind) ? S.curls : CLOSE.includes(kind) || HAT.includes(kind) ? S.short : S.strands : HAT.includes(kind) ? S.canvas : kind === 'beanie' ? S.knit : 0, -9, 9];
  if (group === 'shoes') return [kind === 'slides' ? 0 : y < 0.02 && tag !== 0 && tag !== 1 ? S.sole : tag === 2 || tag === 3 ? S.lace : tag === 5 ? 0 : ['boots', 'tall', 'combat', 'platform'].includes(kind) ? S.leather : S.shoe, -9, 9];
  if (tag === 5) return [S.zip, -9, 9];
  if (tag === 2) return [kind === 'hoodie' ? S.lace : 0, -9, 9];
  if (tag === 1 && ['hoodie', 'jacket', 'track', 'tee', 'bigtee', 'longsleeve', 'crop', 'joggers', 'rollneck', 'sweater', 'varsity', 'cardigan'].includes(kind)) return [S.rib, -9, 9];
  if (tag === 4) return [kind === 'varsity' ? S.leather : S.cotton, -9, 9];
  if (pattern && tag === 0 && group !== 'shoes') return [PATTERN[pattern], hem, sleeve];
  return [CLOTH[kind] ?? S.cotton, hem, sleeve];
}
void PARTS;
const f = v => v.toFixed(5);
/** work(): changes the colour `c` and the height `h` (metres) of one spot. */
export const WORK = `
float lump( vec3 p ) { vec3 i = floor( p ), f = fract( p ); f = f * f * ( 3.0 - 2.0 * f ); vec4 n = dot( i, vec3( 1.0, 57.0, 113.0 ) ) + vec4( 0.0, 1.0, 57.0, 58.0 ), a = fract( sin( n ) * 43758.5453 ), b = fract( sin( n + 113.0 ) * 43758.5453 ), c = mix( a, b, f.z ); vec2 d = mix( c.xy, c.zw, f.y ); return mix( d.x, d.y, f.x ); }
// A seam: a groove where two pieces meet, and a row of thick thread on each side of it.
void seam( float d, float along, vec3 thread, float show, inout vec3 c, inout float h ) {
  h -= 0.0016 * exp( - d * d / 0.0000036 ) * show; float row = smoothstep( 0.0018, 0.0008, abs( abs( d ) - 0.0056 ) ) * smoothstep( 0.12, 0.24, abs( fract( along * 88.0 ) - 0.5 ) ) * show;
  h += row * 0.0013; c = mix( c, thread, row * 0.85 ); c *= 1.0 - 0.3 * exp( - d * d / 0.000003 ) * show;
}
void work( vec3 stuff, vec3 r, inout vec3 c, inout float h ) {
  int k = int( stuff.x + 0.5 ); if ( k == 0 ) return;
  float size = fwidth( r.x ) + fwidth( r.y ) + fwidth( r.z ), fine = 1.0 - smoothstep( 0.0007, 0.0026, size ), show = 1.0 - smoothstep( 0.0025, 0.0075, size ), X = abs( r.x ), along = ( X - 0.163 ) * 0.7193 - ( r.y - 1.372 ) * 0.6947, over = ( X - 0.163 ) * 0.6947 + ( r.y - 1.372 ) * 0.7193; bool top = r.y > 0.8 && k != 2, arm = top && along > 0.0 && over > -0.09;
  if ( k == 1 ) {
    // Skin is painted by hand over sculpted clay: small dabs of colour, and lines pressed in with a tool. stuff.y is how lined somebody is.
    float dab = lump( r * 95.0 ) * 0.6 + lump( r * 260.0 ) * 0.4; c *= 0.95 + 0.1 * dab; c.r *= 1.0 + 0.05 * lump( r * 40.0 + 3.0 );
    h += ( lump( r * 900.0 ) - 0.5 ) * 0.0003 * fine + ( lump( r * 210.0 ) - 0.5 ) * 0.00025 * show;
    if ( r.y > 1.47 && r.z > 0.03 ) {
      float deep = 0.06 + 0.95 * stuff.y, wob = ( lump( r * 60.0 ) - 0.5 ) * 0.005, dark = 0.0; vec2 p = vec2( X, r.y ), e = p - vec2( ${f(EYE[0])}, ${f(EYE[1])} ); float d;
      // Across the forehead.
      for ( int i = 0; i < 3; i ++ ) { float n = float( i ), at = 1.6665 + n * 0.0095 - X * X * ( 0.9 + n * 0.7 ) + wob; d = r.y - at; float g = exp( - d * d / 0.0000022 ) * smoothstep( 0.058 - n * 0.008, 0.03, X ) * ( 0.55 + 0.6 * lump( vec3( r.x * 45.0, n * 9.0, 1.0 ) ) ); h -= 0.0016 * g * deep; dark += g * 0.5; }
      // Between the brows, and fans beside the eyes.
      d = X - 0.0085 - ( r.y - 1.64 ) * 0.12; float g = exp( - d * d / 0.0000016 ) * smoothstep( 1.622, 1.632, r.y ) * smoothstep( 1.66, 1.648, r.y ); h -= 0.0014 * g * deep; dark += g * 0.6;
      if ( e.x > 0.018 ) { float turn = atan( e.y + 0.002, e.x ), ray = abs( fract( turn * 2.6 + 0.5 ) - 0.5 ) / 2.6 * e.x; g = exp( - ray * ray / 0.0000012 ) * smoothstep( 0.021, 0.025, e.x ) * smoothstep( 0.041, 0.031, e.x ) * step( abs( turn ), 0.62 ); h -= 0.0012 * g * deep; dark += g * 0.4; }
      // Under the eyes: two folds in the bags. And a second line outside the fold of the cheek.
      for ( int i = 0; i < 2; i ++ ) { d = length( e * vec2( 0.92, 1.0 ) ) - 0.0212 - float( i ) * 0.0045 + wob * 0.3; g = exp( - d * d / 0.0000024 ) * smoothstep( -0.007, -0.013, e.y ) * smoothstep( 0.021, 0.008, abs( e.x + 0.002 ) ); h -= 0.0013 * g * ( deep * 0.8 ); dark += g * 0.4; }
      vec2 a = vec2( 0.0285, 1.5665 ), b = vec2( 0.0425, 1.5245 ) - a; float t = clamp( dot( p - a, b ) / dot( b, b ), 0.0, 1.0 ); d = length( p - a - b * t - vec2( sin( t * 3.14 ) * 0.006, 0.0 ) ); g = exp( - d * d / 0.000003 ) * sin( min( 1.0, t + 0.12 ) * 2.8 ); h -= 0.0016 * g * deep; dark += g * 0.4;
      // Lips have creases.
      if ( X < 0.036 && abs( r.y - 1.5295 ) < 0.018 && r.z > 0.084 ) h += ( sin( r.x * 1150.0 + sin( r.y * 260.0 ) * 1.4 ) * 0.0002 ) * show;
      c *= 1.0 - 0.32 * min( 1.0, dark ) * min( 1.0, deep );
    }
    return;
  }
  if ( k <= 7 || k == 12 || k >= 20 && k <= 22 ) {
    // Big soft folds, deepest where an arm or a leg bends.
    float down = arm ? along : r.y, bend = arm ? exp( - pow( ( along - 0.26 ) / 0.07, 2.0 ) ) : exp( - pow( ( r.y - 0.47 ) / 0.09, 2.0 ) ) + exp( - pow( ( r.y - 0.84 ) / 0.05, 2.0 ) ) * 0.7 + exp( - pow( ( r.y - 1.0 ) / 0.06, 2.0 ) ) * 0.5;
    if ( k != 5 ) h += ( lump( vec3( r.x * 13.0, down * 38.0 + X * 22.0, r.z * 15.0 ) + 9.0 ) - 0.5 ) * 0.0075 * ( 0.45 + bend );
  }
  vec3 thread = k == 2 ? vec3( 0.62, 0.33, 0.1 ) : dot( c, vec3( 0.33 ) ) > 0.3 ? c * 0.62 : c * 1.7 + 0.03;
  if ( k == 2 || k == 3 || k == 4 || k == 7 || k == 12 ) {
    if ( ! top || r.y < 1.0 && stuff.y < 0.8 ) {
      if ( X > 0.12 ) seam( r.z + 0.004, r.y, thread, show, c, h );
      if ( r.z > 0.02 && r.y > 0.87 && k == 2 ) { seam( length( vec2( X - 0.155, r.y - 0.99 ) ) - 0.062, atan( X - 0.155, r.y - 0.99 ) * 0.062, thread, show, c, h ); if ( r.x > 0.0 && r.y > 0.88 ) seam( r.x - 0.018, r.y, thread, show, c, h ); }
    } else { if ( ! arm && r.y < 1.27 && X > 0.09 ) seam( r.z + 0.006, r.y, thread, show * 0.8, c, h ); if ( over > -0.085 && stuff.z < 8.5 || over > -0.085 && ( k == 4 || k == 7 ) ) seam( along - 0.014, atan( r.z + 0.012, over ) * 0.055, thread, show, c, h ); if ( arm && stuff.z < 8.5 ) seam( along - stuff.z + 0.022, atan( r.z + 0.012, over ) * 0.055, thread, show, c, h ); }
    if ( ! arm && stuff.y > -1.0 ) seam( r.y - stuff.y - 0.024, atan( top ? r.x : X - 0.104, r.z ) * ( top ? 0.13 : 0.09 ), thread, show, c, h );
  }
  if ( k == 2 ) { float t = sin( ( r.x + r.z ) * 1500.0 + r.y * 2100.0 ); c *= 1.0 + 0.14 * t * fine; h += t * 0.00012 * fine; c = mix( c, c * 1.75 + 0.02, 0.55 * exp( - pow( ( r.y - 0.56 ) / 0.15, 2.0 ) - pow( ( X - 0.108 ) / 0.045, 2.0 ) ) * smoothstep( 0.0, 0.05, r.z ) * ( 0.6 + 0.6 * lump( r * vec3( 60.0, 160.0, 60.0 ) ) ) ); }
  else if ( k == 3 ) h += sin( r.y * 2300.0 ) * sin( ( r.x + r.z ) * 2300.0 ) * 0.00014 * fine;
  else if ( k == 4 ) h += ( lump( r * 420.0 ) - 0.5 ) * 0.0008 * fine;
  else if ( k == 5 ) { float turn = along > 0.2 && over > -0.09 ? atan( r.z + 0.012, over ) * 22.0 : r.y > 1.3 ? atan( r.x, r.z + 0.02 ) * 46.0 : r.y < 0.3 ? atan( X - 0.104, r.z ) * 24.0 : atan( r.x, r.z ) * 62.0, s = sin( turn ) * show; h += s * 0.0011; c *= 1.0 + 0.14 * s; }
  else if ( k == 6 ) { float v = arm && along > 0.05 ? along : r.y + 0.012, d = ( fract( v / 0.066 + 0.5 ) - 0.5 ) * 0.066, u = arm ? atan( r.z + 0.012, over ) * 0.07 : atan( r.x, r.z ) * 0.16, near = exp( - d * d / 0.00022 ); h += sin( u * 620.0 + lump( r * 40.0 ) * 7.0 ) * 0.0011 * near * show; float row = smoothstep( 0.0024, 0.001, abs( d ) ) * smoothstep( 0.12, 0.24, abs( fract( u * 88.0 ) - 0.5 ) ) * show; c = mix( c * ( 1.0 - 0.22 * near ), thread, row * 0.7 ); }
  else if ( k == 8 ) { float s = smoothstep( -0.3, 0.3, sin( r.y * 1150.0 + ( r.x * sign( r.x ) > 0.0 && r.x > 0.0 ? 3.14 : 0.0 ) ) ); h += s * 0.0016 * show; c *= mix( 1.0, 0.45 + 0.75 * s, show ); }
  else if ( k == 9 ) { float s = sin( ( r.x + r.y ) * 1250.0 ) * sin( ( r.x - r.y ) * 1250.0 ); h += s * 0.0006 * fine; c *= 1.0 + 0.16 * s * fine; }
  else if ( k == 10 ) { float ridge = r.y < -0.012 ? sin( ( r.z * 0.8 + X ) * 640.0 ) : 0.0; h += ridge * 0.0009 * show; c *= 1.0 + 0.1 * ridge * show; float d = r.y + 0.0085; h -= 0.0016 * exp( - d * d / 0.000003 ); c *= 1.0 - 0.35 * exp( - d * d / 0.000003 ) * show; float row = smoothstep( 0.0016, 0.0007, abs( r.y - 0.0045 ) ) * smoothstep( 0.12, 0.24, abs( fract( ( r.z + X ) * 100.0 ) - 0.5 ) ) * show; h += row * 0.0008; c *= 1.0 - 0.45 * row; }
  else if ( k == 11 || k == 19 ) {
    float side = smoothstep( 0.018, 0.026, abs( X - 0.108 ) ); if ( r.z < 0.07 ) { seam( r.z - 0.012 - r.y * 0.55, r.y, thread, show * side, c, h ); seam( r.z + 0.046 + r.y * 0.22, r.y, thread, show, c, h ); }
    if ( k == 11 && r.z > 0.095 && r.y > 0.036 ) { vec2 g = vec2( X - 0.113, r.z ) / 0.0085; float o = length( fract( g + 0.5 ) - 0.5 ); float hole = smoothstep( 0.24, 0.16, o ) * step( length( vec2( X - 0.113, r.z - 0.115 ) ), 0.024 ) * show; h -= hole * 0.0012; c *= 1.0 - 0.6 * hole; }
    h += ( lump( r * 300.0 ) - 0.5 ) * ( k == 19 ? 0.001 : 0.0004 ) * fine;
  }
  else if ( k == 12 ) { vec2 g = vec2( ( X + r.z ) / 0.0062, r.y / 0.0062 ); g.x += 0.5 * mod( floor( g.y ), 2.0 ); float hole = smoothstep( 0.3, 0.18, length( fract( g ) - 0.5 ) ) * show * ( 1.0 - smoothstep( 0.0012, 0.003, size ) ); h -= hole * 0.0007; c *= 1.0 - 0.35 * hole; }
  else if ( k == 13 ) {
    float turn = atan( r.x, r.z + 0.012 ) / 1.0471976 + 0.5, d = ( fract( turn + 0.5 ) - 0.5 ) * 1.0472 * length( r.xz + vec2( 0.0, 0.012 ) ), out1 = length( vec2( r.x, r.z + 0.012 ) );
    if ( r.y > 1.692 && r.y < 1.762 ) { seam( d, r.y, thread, show, c, h ); vec2 q = vec2( ( fract( turn ) - 0.5 ) * 1.0472 * out1, r.y - 1.733 ); float o = length( q ); h += 0.0011 * smoothstep( 0.0022, 0.0008, abs( o - 0.0042 ) ) * show; c *= 1.0 - 0.6 * smoothstep( 0.0032, 0.002, o ) * show; }
    if ( out1 > 0.112 && r.y < 1.69 ) { float rows = ( fract( ( out1 - 0.112 ) / 0.0105 ) - 0.5 ) * 0.0105, row = smoothstep( 0.0016, 0.0007, abs( rows ) ) * smoothstep( 0.12, 0.24, abs( fract( atan( r.x, r.z ) * 13.0 ) - 0.5 ) ) * show; h += row * 0.0009; c = mix( c, thread, row * 0.7 ); }
    h += sin( r.y * 1900.0 ) * sin( ( r.x + r.z ) * 1900.0 ) * 0.00012 * fine;
  }
  else if ( k == 20 ) {
    // Woven bands: a wide dark one, a wide one of the colour, and fine light lines across both.
    float u = arm ? atan( r.z + 0.012, over ) * 0.06 : ( r.y > 0.8 || r.y > 0.5 && stuff.y < -1.0 ? atan( r.x, r.z ) * 0.15 : atan( X - 0.1, r.z ) * 0.08 ), v = arm ? along : r.y; vec2 q = vec2( u, v ) / 0.058, f = abs( fract( q ) - 0.5 ), w = smoothstep( vec2( 0.27 ), vec2( 0.25 ), f ), l = smoothstep( vec2( 0.03 ), vec2( 0.012 ), abs( f - 0.42 ) ); vec3 deep = c * 0.32; c = mix( c, deep, ( w.x + w.y ) * 0.5 ); c = mix( c, vec3( 0.78, 0.74, 0.68 ), max( l.x, l.y ) * 0.62 ); h += sin( ( q.x + q.y ) * 360.0 ) * 0.00014 * fine;
  }
  else if ( k == 21 ) { float v = ( arm ? along : r.y ) / 0.044, s = smoothstep( 0.24, 0.26, abs( fract( v ) - 0.5 ) ); c = mix( c, vec3( 0.8, 0.78, 0.74 ), s * 0.9 ); }
  else if ( k == 22 ) { vec3 q = r * vec3( 17.0, 24.0, 17.0 ); float a = lump( q ) * 0.7 + lump( q * 2.3 + 5.0 ) * 0.3, b = lump( q * 1.2 + 21.0 ) * 0.7 + lump( q * 2.7 + 9.0 ) * 0.3; vec3 base = c; c = mix( base, base * 0.36, smoothstep( 0.53, 0.55, a ) ); c = mix( c, base * 1.7 + 0.05, smoothstep( 0.6, 0.62, b ) ); c = mix( c, base * 0.1, smoothstep( 0.64, 0.66, lump( q * 1.5 + 40.0 ) * 0.7 + lump( q * 3.0 ) * 0.3 ) ); }
  else if ( k == 23 ) { float a = lump( r * vec3( 150.0, 46.0, 150.0 ) + lump( r * 40.0 ) * 3.0 ), b = lump( r * vec3( 420.0, 120.0, 420.0 ) ); h += ( a * 0.006 + b * 0.002 ) * show; c *= mix( 1.0, 0.55 + 0.7 * a + 0.2 * b, show ); }
  else if ( k == 25 ) { float u = arm ? atan( r.z + 0.012, over ) * 0.06 : atan( r.x, r.z ) * 0.15, v = arm ? along : r.y, s = abs( fract( u / 0.0085 ) - 0.5 ), z = sin( ( v / 0.0062 + s * 1.6 ) * 6.2832 ); h += ( ( 0.5 - s ) * 0.0022 + z * 0.0007 ) * show; c *= mix( 1.0, 0.78 + 0.3 * ( 1.0 - 2.0 * s ) + 0.12 * z, show ); }
  else if ( k == 14 ) h += sin( r.y * 820.0 ) * 0.0007 * show;
  else if ( k == 15 ) { float s = r.x * 820.0 + r.z * 640.0 + sin( r.y * 60.0 ) * 5.0 + lump( r * 70.0 ) * 5.0, w = 1.0 - smoothstep( 0.8, 2.6, fwidth( s ) ), v = sin( s ) * 0.6 + sin( s * 0.43 + 1.0 ) * 0.4; h += v * 0.0011 * w; c *= 1.0 + 0.24 * v * w; float g = sin( r.x * 210.0 + r.z * 170.0 + sin( r.y * 34.0 ) * 2.4 + lump( r * 30.0 ) * 3.0 ); h += g * 0.0022 * show; c *= 1.0 + 0.2 * g * show; }
  else if ( k == 16 ) { float a = lump( r * 105.0 ), b = lump( r * 330.0 ); a = a * a * 1.4; h += ( a * 0.0085 + b * 0.002 ) * show; c *= mix( 1.0, 0.62 + 0.75 * a, show ); }
  else if ( k == 17 ) { float s = lump( vec3( r.x * 420.0 + r.y * 160.0 * sign( r.x ), r.y * 130.0, r.z * 300.0 ) ); h += s * 0.0016 * show; c *= mix( 1.0, 0.72 + 0.56 * s, show ); }
}
`;
/** Pressed by hand: shallow dents, and the lines of a fingertip when seen close. Then all of it tilts the light. */
export const PRESS = `vec3 e = vRest; float near = 1.0 - smoothstep( 0.0004, 0.0016, fwidth( e.x ) + fwidth( e.y ) ), h = high + ( lump( e * 48.0 ) * 0.0034 + lump( e * 130.0 ) * 0.0011 + near * sin( length( e - ( floor( e * 26.0 ) + 0.5 ) / 26.0 ) * 4200.0 ) * 0.00009 * smoothstep( 0.5, 0.7, lump( floor( e * 26.0 ) + 7.0 ) ) ) * dents;
vec3 sx = dFdx( - vViewPosition ), sy = dFdy( - vViewPosition ), r1 = cross( sy, normal ), r2 = cross( normal, sx ); float det = dot( sx, r1 ) * faceDirection; float most = 0.9; normal = normalize( abs( det ) * normal - sign( det ) * ( clamp( dFdx( h ), - length( sx ) * most, length( sx ) * most ) * r1 + clamp( dFdy( h ), - length( sy ) * most, length( sy ) * most ) * r2 ) );`;

/** How each stuff takes the light: oily foreheads and wet lips, nylon that shines, denim and fleece that don't, hair with a band of light round it. */
export const FINISH = `{ int k = int( vStuff.x + 0.5 ); vec3 r = vRest;
  if ( k == 1 && r.y > 1.45 ) { float X = abs( r.x ); vec2 lip = vec2( X / 0.036, ( r.y - 1.5295 ) / 0.017 ); float wet = r.z > 0.07 ? 1.0 - smoothstep( 0.75, 1.05, length( lip ) ) : 0.0; roughnessFactor = mix( roughnessFactor, 0.45, wet ); }
  else if ( k == 2 ) roughnessFactor = 0.9; else if ( k == 4 || k == 14 || k == 23 || k == 25 ) roughnessFactor = 0.95; else if ( k == 24 ) roughnessFactor = 0.3; else if ( k == 6 ) roughnessFactor = 0.4; else if ( k == 7 ) roughnessFactor = 0.5; else if ( k == 12 ) roughnessFactor = 0.6; else if ( k == 10 ) roughnessFactor = 0.62; else if ( k == 11 ) roughnessFactor = 0.46; else if ( k == 19 ) roughnessFactor = 0.4; else if ( k == 8 ) { metalnessFactor = 0.5; roughnessFactor = 0.35; }
  else if ( k == 15 ) roughnessFactor = 0.42 + 0.3 * lump( r * vec3( 240.0, 30.0, 240.0 ) ); else if ( k == 16 ) roughnessFactor = 0.8;
  else if ( k == 18 ) { metalnessFactor = 0.86; roughnessFactor = 0.24; } }`;
