// The fine work on the puppets, drawn by the graphics card from where each spot was sculpted: stitches, seams, ribs, zip teeth, strands of hair, the nap of felt.
// Nothing here adds a triangle, and none of it is used from afar or on a weak computer.
export const STUFF = { plain: 0, skin: 1, denim: 2, cotton: 3, fleece: 4, rib: 5, puffer: 6, track: 7, zip: 8, lace: 9, sole: 10, shoe: 11, mesh: 12, canvas: 13, knit: 14, strands: 15, curls: 16, short: 17, metal: 18, leather: 19, plaid: 20, stripes: 21, camo: 22, fur: 23, pearl: 24, chunky: 25, ice: 26, eye: 27, plait: 28, loc: 29 };
const S = STUFF, HEMS = { jeans: 0.055, bigjeans: 0.004, baggy: 0.012, shorts: 0.575, court: 0.475, joggers: 0.115, trackpants: 0.04, leggings: 0.09, tee: 0.905, bigtee: 0.845, longsleeve: 0.905, crop: 1.115, shirt: 0.885, hoodie: 0.915, jacket: 0.94, track: 0.92, puffer: 0.925, jersey: 0.86, tank: 0.9, ribtank: 0.905, croptank: 1.105, halter: 1.09, rollneck: 0.905, cutoff: 0.865, flares: 0.004, bikers: 0.565, denim: 0.95, denimskirt: 0.665, flannel: 0.865, baseball: 0.858, hockey: 0.838, rugby: 0.885, jorts: 0.43, stacked: 0.018, work: 0.01, coach: 0.905 }, SLEEVES = { tee: 0.155, bigtee: 0.235, crop: 0.12, longsleeve: 0.485, shirt: 0.485, rollneck: 0.485, baseball: 0.225, hockey: 0.471, rugby: 0.485 };
const CLOTH = { jeans: S.denim, bigjeans: S.denim, baggy: S.cotton, shorts: S.cotton, court: S.mesh, jersey: S.mesh, joggers: S.fleece, hoodie: S.fleece, trackpants: S.track, track: S.track, puffer: S.puffer, leggings: S.plain, skirt: S.plain, bra: S.plain, dress: S.plain, ribtank: S.rib, croptank: S.rib, sweater: S.chunky, cardigan: S.chunky, mini: S.plain, denimskirt: S.denim, slitskirt: S.denim, leather: S.leather, flares: S.denim, bikers: S.plain, denim: S.denim, varsity: S.fleece, coat: S.fleece, fur: S.fur, vest: S.puffer, baseball: S.cotton, hockey: S.mesh, rugby: S.cotton, jorts: S.denim, stacked: S.denim, work: S.cotton, ziphoodie: S.fleece, bomber: S.track, coach: S.track, utility: S.track }, PATTERN = [0, S.plaid, S.stripes, S.camo];
const PLAITS = ['braids', 'cornrows', 'boxbraids', 'fulani', 'longbraids'], LOCS = ['locs', 'thicklocs', 'locbun', 'halflocs', 'beadlocs', 'wicks', 'twists', 'longlocs'], CURLY = ['afro', 'puffs', 'hightop', 'curls', 'frohawk'], CLOSE = ['buzz', 'fade'], HAT = ['cap', 'snapback', 'backwards', 'bucket', 'trucker'];
/** What one spot of one part is made of: [stuff, height of the hem, length of the sleeve]. */
export function stuffOf(name, tag, y, pattern = 0) {
  const [group, kind] = name.split('.'), hem = HEMS[kind] ?? -9, sleeve = SLEEVES[kind] ?? 9;
  if (!kind) return [name === 'lashes' || name === 'mouth' ? 0 : S.skin, 0, 9];
  if (group === 'chain' || group === 'pierced') return [tag === 2 ? kind === 'pearls' ? S.pearl : S.ice : S.metal, -9, 9];
  if (group === 'wrist') return [tag === 2 ? S.ice : tag === 5 ? S.metal : tag === 4 && kind === 'squarewatch' ? S.pearl : 0, -9, 9];
  if (group === 'pendant') return [tag === 5 ? S.metal : S.pearl, -9, 9];
  if (group === 'carried') return [tag === 5 ? S.metal : kind === 'scarf' ? S.chunky : kind === 'belt' ? S.leather : S.track, -9, 9];
  if (group === 'extra') return [tag === 5 || kind === 'diamonds' ? S.metal : 0, -9, 9];
  if (group === 'beard' || group === 'brows') return [S.short, -9, 9];
  if (group === 'hair' && tag === 5) return [S.metal, -9, 9];
  if (group === 'hair') return [tag === 0 ? CURLY.includes(kind) ? S.curls : CLOSE.includes(kind) || HAT.includes(kind) ? S.short : PLAITS.includes(kind) ? S.plait : LOCS.includes(kind) ? S.loc : S.strands : kind === 'trucker' && tag === 3 && y > 1.7 ? S.mesh : HAT.includes(kind) ? S.canvas : kind === 'fur' ? 0 : ['beanie', 'pom', 'fisher', 'ski', 'balaclava'].includes(kind) ? S.knit : 0, -9, 9];
  if (group === 'shoes') return [kind === 'slides' || kind === 'clogs' ? 0 : kind === 'puffboot' && tag === 0 ? S.track : y < 0.034 && tag !== 0 && tag !== 1 ? S.sole : tag === 2 || tag === 3 ? S.lace : tag === 5 ? 0 : ['boots', 'tall', 'combat', 'platform', 'work', 'chelsea'].includes(kind) ? S.leather : S.shoe, -9, 9];
  if (tag === 5) return [S.zip, -9, 9];
  if (tag === 2) return [kind === 'hoodie' ? S.lace : 0, -9, 9];
  if (tag === 1 && ['hoodie', 'jacket', 'track', 'tee', 'bigtee', 'longsleeve', 'crop', 'joggers', 'rollneck', 'sweater', 'varsity', 'cardigan', 'ziphoodie', 'bomber'].includes(kind)) return [S.rib, -9, 9];
  if (tag === 4) return [kind === 'varsity' ? S.leather : S.cotton, -9, 9];
  if (pattern && tag === 0 && group !== 'shoes') return [PATTERN[pattern], hem, sleeve];
  return [CLOTH[kind] ?? S.cotton, hem, sleeve];
}
/** Braids and locs grow out of a scalp that is only combed: 1 on it, 0 on them. */
export const scalp = (x, y, z) => y > 1.5 && Math.min((Math.hypot(x / 0.099, (y - 1.64) / 0.108, (z + 0.008) / 0.1) - 1) * 0.1, (Math.hypot(x / 0.104, (y - 1.553) / 0.066, (z - 0.013) / 0.094) - 1) * 0.08) < 0.0095 ? 1 : 0;
/** work(): changes the colour `c` and the height `h` (metres) of one spot. */
export const WORK = `
float lump( vec3 p ) { vec3 i = floor( p ), f = fract( p ); f = f * f * ( 3.0 - 2.0 * f ); vec4 n = dot( i, vec3( 1.0, 57.0, 113.0 ) ) + vec4( 0.0, 1.0, 57.0, 58.0 ), a = fract( sin( n ) * 43758.5453 ), b = fract( sin( n + 113.0 ) * 43758.5453 ), c = mix( a, b, f.z ); vec2 d = mix( c.xy, c.zw, f.y ); return mix( d.x, d.y, f.x ); }
// A seam: a groove where two pieces meet, and a row of thick thread on each side of it.
void seam( float d, float along, vec3 thread, float show, inout vec3 c, inout float h ) {
  h -= 0.0011 * exp( - d * d / 0.0000036 ) * show; float row = smoothstep( 0.0018, 0.0008, abs( abs( d ) - 0.0056 ) ) * smoothstep( 0.12, 0.24, abs( fract( along * 88.0 ) - 0.5 ) ) * show;
  h += row * 0.0006; c = mix( c, thread, row * 0.85 ); c *= 1.0 - 0.22 * exp( - d * d / 0.000003 ) * show;
}
float seen( float n, float size ) { return 1.0 - smoothstep( 0.45, 1.0, size * n / 0.754 ); }
// across: -1 to 1, from one side of a lock of hair to the other.
void work( vec3 stuff, vec3 r, float across, inout vec3 c, inout float h ) {
  int k = int( stuff.x + 0.5 ); if ( k == 0 ) return;
  float size = fwidth( r.x ) + fwidth( r.y ) + fwidth( r.z ), fine = 1.0 - smoothstep( 0.0007, 0.0026, size ), show = 1.0 - smoothstep( 0.0025, 0.0075, size ), X = abs( r.x ), along = ( X - 0.163 ) * 0.7193 - ( r.y - 1.372 ) * 0.6947, over = ( X - 0.163 ) * 0.6947 + ( r.y - 1.372 ) * 0.7193; bool top = r.y > 0.8 && k != 2, arm = top && along > 0.0 && over > -0.09;
  if ( k == 1 ) {
    // Skin is thick felt: a nap of short hairs, paler where it's worn, and sewn together over the head and along the arms.
    float a = lump( r * 800.0 ), b = lump( r * 330.0 ), q = lump( r * vec3( 1300.0, 420.0, 1300.0 ) + b * 4.0 ), fuzz = 0.5 + stuff.y * 1.7; h += ( ( a * 0.00026 + b * 0.0002 ) * show + q * 0.00022 * fine ) * fuzz; c *= mix( 1.0, 1.0 + ( 0.1 * a + 0.11 * b - 0.105 ) * min( 1.6, fuzz ), show );
    // Skin is never one flat colour: a little ruddier here, a little paler there.
    float tone = lump( r * 26.0 ) - 0.5; c *= 1.0 + vec3( 0.1, 0.02, -0.02 ) * tone;
    if ( r.y > 1.6 ) seam( r.z + 0.03, r.y, c * 0.75, 0.55 * show * smoothstep( 0.02, 0.05, X ), c, h ); if ( X > 0.2 && r.y > 0.9 ) seam( r.z + 0.012, r.y - r.x, c * 0.75, 0.55 * show, c, h );
    return;
  }
  if ( k <= 7 || k == 12 || k >= 20 && k <= 22 ) {
    // Big soft folds, deepest where an arm or a leg bends.
    float down = arm ? along : r.y, bend = arm ? exp( - pow( ( along - 0.26 ) / 0.07, 2.0 ) ) : exp( - pow( ( r.y - 0.47 ) / 0.09, 2.0 ) ) + exp( - pow( ( r.y - 0.84 ) / 0.05, 2.0 ) ) * 0.7 + exp( - pow( ( r.y - 1.0 ) / 0.06, 2.0 ) ) * 0.5;
    if ( k != 5 ) h += ( lump( vec3( r.x * 13.0, down * 38.0 + X * 22.0, r.z * 15.0 ) + 9.0 ) - 0.5 ) * 0.0075 * ( 0.45 + bend );
  }
  vec3 thread = k == 2 ? vec3( 0.62, 0.33, 0.1 ) : dot( c, vec3( 0.33 ) ) > 0.3 ? c * 0.8 : c * 1.35 + 0.012;
  if ( k == 2 || k == 3 || k == 4 || k == 7 || k == 12 ) {
    if ( ! top || r.y < 1.0 && stuff.y < 0.8 ) {
      if ( X > 0.12 ) seam( r.z + 0.004, r.y, thread, show, c, h );
      if ( r.z > 0.02 && r.y > 0.87 && k == 2 ) { seam( length( vec2( X - 0.155, r.y - 0.99 ) ) - 0.062, atan( X - 0.155, r.y - 0.99 ) * 0.062, thread, show, c, h ); if ( r.x > 0.0 && r.y > 0.88 ) seam( r.x - 0.018, r.y, thread, show, c, h ); }
    } else { if ( ! arm && r.y < 1.27 && X > 0.09 ) seam( r.z + 0.006, r.y, thread, show * 0.8, c, h ); if ( over > -0.085 && stuff.z < 8.5 || over > -0.085 && ( k == 4 || k == 7 ) ) seam( along - 0.014, atan( r.z + 0.012, over ) * 0.055, thread, show * smoothstep( -0.07, -0.045, over ), c, h ); if ( arm && stuff.z < 8.5 ) seam( along - stuff.z + 0.022, atan( r.z + 0.012, over ) * 0.055, thread, show, c, h ); }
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
    if ( out1 > 0.112 && r.y < 1.69 ) { float rows = ( fract( ( out1 - 0.112 ) / 0.0105 ) - 0.5 ) * 0.0105, row = smoothstep( 0.0016, 0.0007, abs( rows ) ) * smoothstep( 0.12, 0.24, abs( fract( atan( r.x, r.z ) * 13.0 ) - 0.5 ) ) * show; h += row * 0.0004; c = mix( c, thread, row * 0.7 ); }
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
  else if ( k == 26 ) { vec3 q = r * 620.0, i = floor( q ), g = fract( q ) - 0.5; float n = dot( i, vec3( 1.0, 57.0, 113.0 ) ); vec3 way = fract( sin( vec3( n, n + 17.0, n + 41.0 ) ) * 43758.5453 ) - 0.5; h += dot( g, way ) * 0.0022 * show; c *= mix( 1.0, 0.62 + 0.8 * fract( way.x * 7.0 + way.y * 3.0 ), show ); }
  else if ( k == 14 ) { float u = atan( r.x, r.z + 0.012 ) * 0.1, s = abs( fract( u / 0.0052 ) - 0.5 ), z = sin( ( r.y / 0.0042 + s * 1.5 ) * 6.2832 ), knit = 1.0 - smoothstep( 0.0012, 0.0032, size ); h += ( ( 0.5 - s ) * 0.0016 + z * 0.0004 ) * knit; c *= mix( 1.0, 0.8 + 0.34 * ( 1.0 - 2.0 * s ) + 0.09 * z, knit ); }
  else if ( k == 27 ) {
    // Eyes, by the direction from the middle of the ball: threads of colour in the iris, a dark ring round it, and a soft shade under the lid.
    float a = acos( clamp( r.z, -1.0, 1.0 ) ), t = atan( r.y, r.x ), in_ = smoothstep( 0.272, 0.3, a ) * smoothstep( 0.462, 0.43, a ), w = 1.0 - smoothstep( 0.03, 0.12, fwidth( t ) * 8.0 );
    float fibre = sin( t * 37.0 + sin( t * 11.0 ) * 2.0 ) * 0.5 + sin( t * 71.0 + a * 14.0 ) * 0.5; c *= 1.0 + in_ * ( 0.3 * fibre * w + 0.5 * smoothstep( 0.36, 0.29, a ) - 0.35 * smoothstep( 0.39, 0.455, a ) );
    c = mix( c, c * vec3( 1.0, 0.8, 0.76 ), smoothstep( 0.75, 1.25, a ) * 0.55 ); c *= 1.0 - 0.3 * smoothstep( 0.0, 0.6, r.y );
  }
  else if ( k == 15 || k == 28 || k == 29 ) {
    // Hair, down to the single strand. Whole turns only, so that nothing breaks at the back of the head.
    float turn = atan( r.x, r.z + 0.008 ), w = lump( r * vec3( 26.0, 6.0, 26.0 ) ) * 2.6 + sin( r.y * 30.0 ) * 0.3;
    if ( k == 15 || stuff.y > 0.5 ) { float one = sin( turn * 61.0 + w * 1.3 ) * seen( 61.0, size ), two = sin( turn * 149.0 + w * 2.6 + 1.0 ) * seen( 149.0, size ), three = sin( turn * 331.0 + w * 4.1 ) * seen( 331.0, size ); h += one * 0.0008 + two * 0.0005 * seen( 330.0, size ) + three * 0.00024 * seen( 800.0, size ); c *= 1.0 + 0.08 * one + 0.15 * two + 0.24 * three; }
    else {
      float v = r.y < 1.6 ? ( r.z < 0.0 ? r.y : 3.5456 - r.y ) : 1.6 + 0.11 * atan( r.y - 1.6, - r.z );   // down a braid; over the top of the head, from front to back
      if ( k == 28 ) { float s = fract( v / 0.0155 + abs( across ) * 0.62 + ( across > 0.0 ? 0.5 : 0.0 ) ), pad = sin( s * 3.1416 ), gap = 1.0 - smoothstep( 0.0, 0.3, pad ), hairs = sin( s * 25.0 + across * 3.0 ); h += ( pad * 0.0024 + hairs * 0.0003 ) * smoothstep( 0.0, 0.3, abs( across ) ) * ( 1.0 - smoothstep( 0.001, 0.0032, size ) ); c *= mix( 1.0, ( 0.7 + 0.5 * pad ) * ( 1.0 - 0.62 * gap ) * ( 1.0 + 0.16 * hairs ), show ); }
      else { float s = sin( v * 330.0 + across * 3.6 + lump( r * vec3( 60.0, 45.0, 60.0 ) ) * 7.0 ), fuzz = lump( r * vec3( 520.0, 260.0, 520.0 ) ); h += ( s * 0.001 + fuzz * 0.0012 ) * show; c *= mix( 1.0, 0.76 + 0.09 * s + 0.5 * fuzz, show ); }
    }
  }
  else if ( k == 16 ) { float a = lump( r * 105.0 ), b = lump( r * 330.0 ); a = a * a * 1.4; h += ( a * 0.0085 + b * 0.002 ) * show; c *= mix( 1.0, 0.62 + 0.75 * a, show ); }
  else if ( k == 17 ) { float s = lump( vec3( r.x * 420.0 + r.y * 160.0 * sign( r.x ), r.y * 130.0, r.z * 300.0 ) ); h += s * 0.0016 * show; c *= mix( 1.0, 0.72 + 0.56 * s, show ); }
  // Where a sleeve begins the pattern starts afresh, and the cloth lies flat there so that no edge shows.
  if ( top ) h *= smoothstep( 0.0, 0.007, abs( max( - along, - 0.09 - over ) ) );
}
`;
/** Stuffed and sewn by hand: shallow dents. Then all of it tilts the light. */
export const PRESS = `vec3 e = vRest; float h = high + ( lump( e * 48.0 ) * 0.0034 + lump( e * 130.0 ) * 0.0011 ) * dents;
vec3 sx = dFdx( - vViewPosition ), sy = dFdy( - vViewPosition ), r1 = cross( sy, normal ), r2 = cross( normal, sx ); float det = dot( sx, r1 ) * faceDirection; float most = 0.42; normal = normalize( abs( det ) * normal - sign( det ) * ( clamp( dFdx( h ), - length( sx ) * most, length( sx ) * most ) * r1 + clamp( dFdy( h ), - length( sy ) * most, length( sy ) * most ) * r2 ) );`;

/** How each stuff takes the light: nylon that shines, denim and fleece that don't, hair with a band of light round it. */
export const FINISH = `{ int k = int( vStuff.x + 0.5 ); vec3 r = vRest;
  if ( k == 2 ) roughnessFactor = 0.9; else if ( k == 4 || k == 14 || k == 23 || k == 25 ) roughnessFactor = 0.95; else if ( k == 24 ) roughnessFactor = 0.3; else if ( k == 6 ) roughnessFactor = 0.4; else if ( k == 7 ) roughnessFactor = 0.5; else if ( k == 12 ) roughnessFactor = 0.6; else if ( k == 10 ) roughnessFactor = 0.62; else if ( k == 11 ) roughnessFactor = 0.42; else if ( k == 19 ) roughnessFactor = 0.4; else if ( k == 8 ) { metalnessFactor = 0.5; roughnessFactor = 0.35; }
  else if ( k == 15 ) roughnessFactor = 0.46 + 0.16 * lump( r * vec3( 240.0, 30.0, 240.0 ) ); else if ( k == 16 || k == 29 ) roughnessFactor = 0.8; else if ( k == 28 ) roughnessFactor = 0.52;
  else if ( k == 26 ) { metalnessFactor = 0.55; roughnessFactor = 0.07; } else if ( k == 18 ) { metalnessFactor = 0.86; roughnessFactor = 0.24; } }`;
