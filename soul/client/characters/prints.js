// The ten clothing lines. Each is one of tone's apps: its icon and its name, printed, sewn or dyed into any garment by the graphics card. Nothing here adds a triangle.
import sheet, { SHEET, LONG } from './marks.js'; import { LINES } from './lines.js';
const TOP = 0, OPEN = 1, LEGS = 2, HAT = 3, SHOE = 4, HOOD = 5;
const FRONT = { cap: 1.728, snapback: 1.732, backwards: 1.732, trucker: 1.735, beanie: 1.704, pom: 1.706, fisher: 1.737, bucket: 1.735, durag: 1.735, headband: 1.7, bandana: 1.738, ski: 1.722, balaclava: 1.738 }, CHEST = { crop: 1.235, croptank: 1.235, halter: 1.215, bra: 1.26, jersey: 1.19, bigtee: 1.17, cutoff: 1.18, hockey: 1.18 }, ANKLE = { high: 0.112, retro: 0.112, strap: 0.112, boots: 0.13, work: 0.13, combat: 0.14, platform: 0.12, tall: 0.3, chelsea: 0.128, puffboot: 0.13, hoop: 0.075, court: 0.058, puffy: 0.056, slipon: 0.045 }, NOTHING = [0, 0, 0, 0];
/** What is printed on one spot of one part: [which line, how, what sort of garment, how high its middle is]. All zeros is nothing. */
export function printOf(name, tag, y, look) {
  const [group, kind] = name.split('.');
  if (group === 'top' && look.topBrand) return tag === 0 ? [look.topBrand, look.topPrint ?? 0, y > 1.42 && /hoodie|puffer|track/.test(kind) ? HOOD : kind === 'jacket' || kind === 'puffer' || kind === 'baseball' ? OPEN : TOP, CHEST[kind] ?? 1.2] : NOTHING;
  if (group === 'over' && look.coatBrand) return tag === 0 || tag === 4 ? [look.coatBrand, look.coatPrint ?? 0, kind === 'ziphoodie' && y > 1.42 ? HOOD : OPEN, 1.21] : NOTHING;
  if (group === 'bottom' && look.legBrand) return tag === 0 ? [look.legBrand, look.legPrint ?? 0, LEGS, /short|court|jorts|bikers|skirt|mini/.test(kind) ? 0.72 : 0.64] : NOTHING;
  if (group === 'hair' && look.hatBrand && FRONT[kind]) return tag === 4 ? [look.hatBrand, look.hatPrint ?? 0, HAT, FRONT[kind]] : NOTHING;
  if (group === 'shoes' && look.shoeBrand && kind !== 'slides' && kind !== 'clogs') return (tag === 0 || tag === 4 || tag === 1) && y > 0.012 ? [look.shoeBrand, look.shoePrint ?? 0, SHOE, ANKLE[kind] ?? 0.05] : NOTHING;
  return NOTHING;
}
let kept = null;
/** The sheet of distances, unpacked once: three bytes a spot, for the three layers. */
export const unpack = () => kept ??= (async () => {
  const text = atob(sheet), packed = new Uint8Array(text.length); for (let i = 0; i < text.length; ++i) packed[i] = text.charCodeAt(i);
  const flat = new Uint8Array(await new Response(new Blob([packed]).stream().pipeThrough(new DecompressionStream('deflate-raw'))).arrayBuffer()), { w, h } = SHEET, out = new Uint8Array(w * h * 4);
  for (let l = 0; l < 3; ++l) for (let y = 0; y < h; ++y) { let v = 0; for (let x = 0; x < w; ++x) { v = v + flat[(l * h + y) * w + x] & 255; out[(y * w + x) * 4 + l] = v; } } for (let i = 3; i < out.length; i += 4) out[i] = 255;
  return bytes = out;
})();
export let bytes = null; export { SHEET };

const linear = v => v <= 0.04045 ? v / 12.92 : ((v + 0.055) / 1.055) ** 2.4, tone = hex => [1, 3, 5].map(i => linear(parseInt(hex.slice(i, i + 2), 16) / 255));
const glsl = hex => `vec3( ${tone(hex).map(v => v.toFixed(4)).join(', ')} )`, list = f => LINES.map(f).join(', '), N = LINES.length;
/** mark(): lays a print over the colour `c` of one spot, and lifts `h` where thread is thick. */
export const MARK = `
uniform sampler2D marks;
const vec3 INK_A[${N}] = vec3[${N}]( ${list(l => glsl(l.ink[0]))} ), INK_B[${N}] = vec3[${N}]( ${list(l => glsl(l.ink[1]))} ), INK_C[${N}] = vec3[${N}]( ${list(l => glsl(l.ink[2]))} ), MAIN[${N}] = vec3[${N}]( ${list(l => glsl(l.main))} ), NEXT[${N}] = vec3[${N}]( ${list(l => glsl(l.second))} ), EDGE[${N}] = vec3[${N}]( ${list(l => glsl(l.edge ?? '#000000'))} );
const float EDGED[${N}] = float[${N}]( ${list(l => l.edge ? '0.034' : '0.0')} ), LONG[${N}] = float[${N}]( ${LONG.map(v => (v * SHEET.wide / SHEET.low).toFixed(3)).join(', ')} );
float roll( vec2 p ) { return fract( sin( dot( p, vec2( 127.1, 311.7 ) ) ) * 43758.5453 ); }
float blot( vec3 p ) { vec3 i = floor( p ), f = fract( p ); f = f * f * ( 3.0 - 2.0 * f ); vec4 n = dot( i, vec3( 1.0, 57.0, 113.0 ) ) + vec4( 0.0, 1.0, 57.0, 58.0 ), a = fract( sin( n ) * 43758.5453 ), b = fract( sin( n + 113.0 ) * 43758.5453 ), c = mix( a, b, f.z ); vec2 d = mix( c.xy, c.zw, f.y ); return mix( d.x, d.y, f.x ); }
// How far inside its edge a spot of an icon or a name is, as a part of its height.
vec3 icon( int i, vec2 q ) { if ( max( abs( q.x ), abs( q.y ) ) > 0.494 ) return vec3( -0.08 ); vec2 at = ( vec2( float( i % 5 ), float( i / 5 ) ) + vec2( q.x, - q.y ) + 0.5 ) * ${SHEET.cell}.0 / vec2( ${SHEET.w}.0, ${SHEET.h}.0 ); return ( textureLod( marks, at, 0.0 ).rgb - 0.5 ) * ${(2 * SHEET.deep / SHEET.cell).toFixed(4)}; }
float title( int i, vec2 q ) { if ( abs( q.x ) > 2.49 || abs( q.y ) > 0.49 ) return -0.15; vec2 at = ( vec2( ( float( i % 2 ) + q.x / 5.0 + 0.5 ) * ${SHEET.wide}.0, ${SHEET.cell * 2}.0 + ( float( i / 2 ) + 0.5 - q.y ) * ${SHEET.low}.0 ) ) / vec2( ${SHEET.w}.0, ${SHEET.h}.0 ); return ( textureLod( marks, at, 0.0 ).r - 0.5 ) * ${(2 * SHEET.deep / SHEET.low).toFixed(4)}; }
float fit( float cell, float round_ ) { return round_ / max( 1.0, floor( round_ / cell + 0.5 ) ); }
vec2 spun( vec2 q, float a ) { float s = sin( a ), k = cos( a ); return vec2( q.x * k - q.y * s, q.x * s + q.y * k ); }
vec3 against( vec3 ink, vec3 cloth ) { return distance( sqrt( ink ), sqrt( cloth ) ) > 0.34 ? ink : dot( cloth, vec3( 0.3, 0.6, 0.1 ) ) > 0.38 ? vec3( 0.012, 0.013, 0.016 ) : vec3( 0.86, 0.85, 0.8 ); }
void lay( int i, vec3 s, float w, float edge, vec3 cloth, inout vec3 c, inout float on ) {
  w = min( w, 0.034 ); float a = smoothstep( - w, w, s.r ), e = max( edge, EDGED[ i ] ); vec3 rim = EDGED[ i ] > 0.0 ? against( EDGE[ i ], cloth ) : against( MAIN[ i ], cloth );
  if ( e > 0.0 ) { float k = smoothstep( - w, w, s.r + e ); c = mix( c, rim, k ); on = max( on, k ); }
  vec3 one = EDGED[ i ] > 0.0 ? INK_A[ i ] : against( INK_A[ i ], e > 0.0 ? rim : cloth ), two = distance( sqrt( INK_B[ i ] ), sqrt( one ) ) > 0.25 ? INK_B[ i ] : e > 0.0 ? rim : cloth; c = mix( c, one, a ); c = mix( c, two, smoothstep( - w, w, s.g ) ); c = mix( c, INK_C[ i ], smoothstep( - w, w, s.b ) ); on = max( on, a );
}
void letter( int i, float s, float w, vec3 ink, inout vec3 c, inout float on ) { w = min( w, 0.12 ); float a = smoothstep( - w, w, s ); c = mix( c, ink, a ); on = max( on, a ); }
void mark( vec4 print, vec3 r, vec3 cloth, inout vec3 c, inout float h ) {
  if ( print.x < 0.5 ) return; int i = int( print.x + 0.5 ) - 1, how = int( print.y + 0.5 ), kind = int( print.z + 0.5 ); float mid = print.w;
  float size = max( 0.0002, ( fwidth( r.x ) + fwidth( r.y ) + fwidth( r.z ) ) * 0.42 ), X = abs( r.x ), side = r.x < 0.0 ? -1.0 : 1.0, along = ( X - 0.163 ) * 0.7193 - ( r.y - 1.372 ) * 0.6947, over = ( X - 0.163 ) * 0.6947 + ( r.y - 1.372 ) * 0.7193;
  bool top = kind < 2, arm = top && along > 0.0 && over > -0.09, front = r.z > 0.0; float on = 0.0, sewn = 0.0; vec3 main = against( MAIN[ i ], cloth ), ink = against( INK_A[ i ], cloth );
  // Flat places on the cloth, the way somebody looking at them sees them; and once round it, for prints that repeat.
  vec2 flat_ = vec2( front ? r.x : - r.x, r.y ), uv; float round_;
  if ( kind == 4 ) { float way = side * ( X > 0.108 ? 1.0 : -1.0 ); flat_ = vec2( - r.z * way, r.y ); uv = flat_ + vec2( way, 0.0 ); if ( r.z > 0.082 && r.y > 0.03 ) uv = vec2( r.x, - r.z ); round_ = 20.0; }
  else if ( kind == 3 ) { round_ = 0.66; uv = vec2( atan( r.x, r.z + 0.012 ) * 0.10504, r.y ); { float ring_ = length( r.xz + vec2( 0.0, 0.012 ) ); flat_ = vec2( atan( r.x, r.z + 0.012 ) * ring_, 1.64 + 0.118 * atan( r.y - 1.64, ring_ ) ); } front = true; }
  else if ( kind == 2 ) { round_ = 0.5; uv = r.y > 0.86 ? vec2( atan( r.x, r.z ) * 0.15915, r.y ) : vec2( atan( r.x - side * 0.1, r.z ) * 0.079577 + side, r.y ); }
  else if ( arm ) { round_ = 0.4; uv = vec2( atan( - side * ( r.z + 0.012 ), over ) * 0.063662 + side * 3.0, - along ); }
  else { round_ = kind == 5 ? 0.6 : 1.0; uv = vec2( atan( r.x, r.z ) * round_ * 0.159155, r.y ); }
  bool field = how == 4 || how == 5 || how == 7 || how == 8;
  if ( kind == 5 && ! field ) return;
  if ( how == 4 ) {
    float cell = fit( kind == 4 ? 0.034 : kind == 3 ? 0.055 : 0.0667, round_ ); vec2 q = uv / cell; q.y += 0.25; float row = floor( q.y ); q.x += 0.5 * mod( row, 2.0 ); vec2 g = fract( q ) - 0.5; float w = size / cell;
    vec3 s = icon( i, g / 0.66 ) * 0.66; lay( i, s, max( 0.012, w ), 0.0, cloth, c, on ); vec2 k = abs( vec2( fract( q.x + 0.5 ) - 0.5, g.y ) ); float star = 0.05 - ( k.x + k.y ) + 0.9 * min( k.x, k.y ); c = mix( c, main, smoothstep( - w, w, star ) );
  } else if ( how == 5 ) {
    // Camouflage whose blots are the icon, turned every way.
    vec3 p = r * vec3( 15.0, 21.0, 15.0 ); float n = blot( p ) * 0.68 + blot( p * 2.4 + 5.0 ) * 0.32, m = blot( p * 1.1 + 31.0 ) * 0.68 + blot( p * 2.6 + 9.0 ) * 0.32, w = 0.02 + size * 14.0; vec3 mid_ = mix( cloth, MAIN[ i ], 0.62 ), deep = mix( cloth, NEXT[ i ], 0.72 ) * 0.62;
    c = mix( c, mid_ * 0.72, smoothstep( 0.52 - w, 0.52 + w, n ) ); c = mix( c, deep, smoothstep( 0.6 - w, 0.6 + w, m ) );
    float cell = fit( kind == 4 ? 0.07 : kind == 3 ? 0.11 : 0.125, round_ ); vec2 q = uv / cell; float row = floor( q.y ); q.x += 0.5 * mod( row, 2.0 ); vec2 id = vec2( mod( floor( q.x ), max( 1.0, floor( round_ / cell + 0.5 ) ) ), row ), g = spun( fract( q ) - 0.5, ( roll( id ) - 0.5 ) * 2.6 ) / 0.92; vec3 s = icon( i, g ); float pick = roll( id + 7.0 ), e = max( 0.012, size / cell );
    float a = smoothstep( - e, e, s.r + 0.035 ), b = smoothstep( - e, e, s.r ), d = smoothstep( - e, e, max( s.g, s.b ) ); vec3 one = pick < 0.4 ? mix( cloth, MAIN[ i ], 0.9 ) : pick < 0.72 ? deep * 0.6 : mix( mid_, vec3( 0.8 ), 0.34 ); c = mix( c, one * 0.42, a * 0.75 ); c = mix( c, one, b ); c = mix( c, one * 0.35, d );
  } else if ( how == 7 ) {
    // Sewn on wherever there was room.
    float cell = fit( kind == 4 ? 0.05 : kind == 3 ? 0.094 : kind == 2 ? 0.166 : arm ? 0.133 : 0.142, round_ ); vec2 q = uv / cell; float row = floor( q.y ); q.x += 0.5 * mod( row, 2.0 ); vec2 id = vec2( mod( floor( q.x ), max( 1.0, floor( round_ / cell + 0.5 ) ) ), row ) + ( kind == 2 && side > 0.0 ? 40.0 : 0.0 ); float a = roll( id ), b = roll( id + 3.0 );
    if ( a > 0.14 && ( kind != 2 || r.y < 0.845 ) ) { vec2 g = spun( fract( q ) - 0.5 + ( vec2( b, roll( id + 5.0 ) ) - 0.5 ) * 0.16, ( roll( id + 9.0 ) - 0.5 ) * 1.1 ); sewn = 1.0;
      if ( b < 0.68 ) { float big = 0.56 + 0.22 * a; lay( i, icon( i, g / big ), max( 0.01, size / cell / big ), 0.045, cloth, c, on ); }
      else { float tall = min( 0.2, 0.8 / LONG[ i ] ), w = size / cell; vec2 k = abs( g ) - vec2( LONG[ i ] * tall * 0.5 + 0.045, tall * 0.5 + 0.03 ); float box = - max( k.x, k.y ); vec3 back = main; letter( i, box, w, back, c, on ); letter( i, min( 1.0, box - 0.022 ), w, back * 0.72, c, on ); letter( i, title( i, g / tall ), max( 0.02, w / tall ), against( INK_A[ i ], back * 0.72 ), c, on ); } }
  } else if ( how == 8 ) {
    vec2 p = kind == 2 ? vec2( r.x, r.y - 0.62 ) : kind == 3 ? vec2( uv.x, r.y - 1.76 ) : kind == 4 ? flat_ - vec2( 0.0, 0.03 ) : vec2( flat_.x, r.y - 1.2 ); float far = length( p ), n = blot( r * 26.0 ) + 0.5 * blot( r * 70.0 ), t = arm ? along * 62.0 + n * 2.2 : atan( p.x, p.y ) * 4.0 + far * ( kind > 2 ? 90.0 : 34.0 ) + n * 1.5, s = sin( t ), k = sin( t * 0.5 + 1.0 );
    c = mix( c, MAIN[ i ], smoothstep( -0.25, 0.35, s + n * 0.3 - 0.2 ) * 0.92 ); c = mix( c, NEXT[ i ], smoothstep( 0.35, 0.85, k + n * 0.25 - 0.2 ) * 0.9 ); c = mix( c, vec3( 0.82, 0.81, 0.77 ), smoothstep( 0.72, 0.98, - s + n * 0.12 ) * 0.85 );
  }
  if ( how == 6 && ( arm || kind == 2 || kind == 3 || kind == 4 ) ) {
    // A tape down the outside, with the name over and over.
    float tall = kind == 4 ? 0.014 : 0.024, d = arm ? along : kind == 2 ? 1.0 - r.y : uv.x, v = arm || kind == 2 ? - side * ( r.z + ( arm ? 0.012 : 0.0 ) ) : r.y - ( kind == 4 ? mid : mid ); bool here = arm ? over > 0.0 : kind == 2 ? X > ( r.y > 0.8 ? 0.1 : 0.115 ) : true;
    if ( here ) { float step_ = ( LONG[ i ] + 1.7 ) * tall, w = size, band = tall * 0.78 - abs( v ); letter( i, band, w, main, c, on ); letter( i, min( 1.0, tall * 0.1 - abs( abs( v ) - tall * 0.66 ) ), w, against( INK_A[ i ], main ), c, on ); float g = ( fract( d / step_ ) - 0.5 ) * step_; vec3 pen = against( INK_A[ i ], main ); letter( i, title( i, vec2( g + 0.6 * tall, v ) / tall ), max( 0.03, w / tall ), pen, c, on ); vec2 q = vec2( fract( d / step_ + 0.5 + 0.6 * tall / step_ ) - 0.5, 0.0 ) * step_; lay( i, icon( i, vec2( q.x, v ) / tall / 1.05 ), max( 0.03, w / tall ), 0.0, main, c, on ); }
  }
  if ( how == 9 ) {
    float d = arm ? along - 0.13 : kind == 2 ? r.y - ( mid > 0.7 ? 0.7 : 0.56 ) : kind == 3 ? r.y - mid : kind == 4 ? r.y - mid : r.y - 1.185, half_ = kind == 4 ? 0.011 : kind == 3 ? 0.019 : 0.036; letter( i, half_ - abs( d ), size, main, c, on ); letter( i, half_ * 0.12 - abs( abs( d ) - half_ * 1.3 ), size, against( NEXT[ i ], cloth ), c, on );
    if ( ! arm && front && kind < 2 || kind == 3 ) { float tall = half_ * 1.45; vec2 q = vec2( flat_.x, d ) / tall; letter( i, title( i, q ), max( 0.012, size / tall ), against( INK_A[ i ], main ), c, on ); }
  }
  // One icon in its place.
  bool small = how == 0 || how == 3 || how == 6 && top, large = how == 1 || how == 8 && kind == 0; vec2 at = vec2( 9.0 ); float big = 0.05;
  if ( ! arm && kind == 0 ) { if ( small && front ) { at = vec2( 0.066, mid + 0.075 ); sewn = 1.0; } if ( large && front ) { at = vec2( 0.0, mid ); big = 0.19 - max( 0.0, mid - 1.2 ) * 1.7; } if ( how == 3 && ! front ) { at = vec2( 0.0, 1.2 ); big = 0.0; } }
  if ( ! arm && kind == 1 ) { if ( ( small || how == 2 ) && front ) { at = vec2( 0.1, 1.265 ); big = 0.044; sewn = 1.0; } if ( ! front && ( large || how == 8 ) ) { at = vec2( 0.0, 1.21 ); big = 0.2; sewn = 1.0; } if ( ! front && ( how == 2 || how == 3 ) ) { at = vec2( 0.0, 1.2 ); big = 0.0; } }
  if ( kind == 2 ) { if ( small && front && r.x > 0.0 ) { at = vec2( 0.118, mid > 0.7 ? 0.66 : 0.79 ); sewn = 1.0; } if ( large && front && r.x < 0.0 ) { at = vec2( -0.112, mid ); big = 0.135; } if ( how == 3 && ! front ) { at = vec2( side < 0.0 ? 0.078 : -0.078, 0.885 ); big = 0.06; sewn = 1.0; }
    if ( how == 2 && front ) { if ( r.x > 0.0 ) { float tall = min( 0.075, ( mid > 0.7 ? 0.26 : 0.46 ) / LONG[ i ] ); letter( i, title( i, vec2( mid - r.y + 0.02, r.x - 0.11 ) / tall ), max( 0.01, size / tall ), ink, c, on ); } else { at = vec2( -0.112, 0.76 ); big = 0.085; } } }
  if ( kind == 3 && how < 4 ) { at = vec2( 0.0, mid ); big = how == 0 ? 0.04 : 0.058; sewn = 1.0; if ( mid < 1.71 ) big *= 0.72; if ( how == 2 ) { float tall = min( 0.03, 0.115 / LONG[ i ] ); letter( i, title( i, ( flat_ - vec2( 0.0, mid ) ) / tall ), max( 0.012, size / tall ), ink, c, on ); at = vec2( 9.0 ); } }
  if ( kind == 4 && ( how < 4 || how == 8 ) ) { at = vec2( flat_.x < 0.0 ? 0.0 : 0.0, mid ) + vec2( ( flat_.x * r.z < 0.0 ? 1.0 : -1.0 ) * 0.014, 0.0 ); big = how == 0 || how == 3 ? 0.034 : 0.046; sewn = 1.0; }
  if ( at.x < 8.0 && big > 0.0 ) lay( i, icon( i, ( flat_ - at ) / big ), max( 0.007, size / big ), 0.0, field ? c : cloth, c, on );
  // The icon with its name arched over it.
  if ( ! arm && ( kind == 0 && how == 2 && front || kind < 2 && ! front && ( how == 3 || kind == 1 && how == 2 ) ) ) { float m = front ? mid - 0.03 : 1.175, k = front ? 1.0 : 1.22; if ( kind == 0 && mid > 1.21 ) k = 0.72; vec2 q = ( flat_ - vec2( 0.0, m ) ) / k; lay( i, icon( i, q / 0.125 ), max( 0.007, size / k / 0.125 ), 0.0, cloth, c, on ); float tall = min( 0.06, ( front ? 0.23 : 0.17 ) / LONG[ i ] ), R = 0.168, turn = atan( q.x, q.y + 0.075 ), far = length( q + vec2( 0.0, 0.075 ) ) - R; letter( i, title( i, vec2( turn * R, far ) / tall ), max( 0.01, size / k / tall ), ink, c, on ); }
  // Thread stands up from the cloth, and runs one way.
  float near_ = 1.0 - smoothstep( 0.0005, 0.002, size ); h += on * ( sewn > 0.5 ? 0.0011 + 0.00025 * sin( ( r.x + r.y * 0.7 + r.z ) * 5200.0 ) * near_ : 0.00018 ); if ( sewn > 0.5 ) c *= 1.0 + on * 0.1 * near_ * sin( ( r.x + r.y * 0.7 + r.z ) * 5200.0 );
}
`;

// The same, plainer, for computers without a graphics card: one spot at a time, for client/characters/picture.js.
const INK = LINES.map(l => ({ main: tone(l.main), second: tone(l.second), ink: l.ink.map(tone), edge: l.edge && tone(l.edge) })), WHITE = tone('#e8e6e0'), DARK = tone('#1b1c20');
const read = (x, y, l) => bytes[(Math.min(SHEET.h - 1, Math.max(0, Math.round(y))) * SHEET.w + Math.min(SHEET.w - 1, Math.max(0, Math.round(x)))) * 4 + l] > 127, root = v => Math.sqrt(v);
const icon = (i, u, v) => { if (Math.max(Math.abs(u), Math.abs(v)) > 0.49) return -1; const x = (i % 5 + u + 0.5) * SHEET.cell, y = (Math.floor(i / 5) - v + 0.5) * SHEET.cell; return read(x, y, 2) ? 2 : read(x, y, 1) ? 1 : read(x, y, 0) ? 0 : -1; };
const title = (i, u, v) => Math.abs(u) < 2.49 && Math.abs(v) < 0.49 && read((i % 2 + u / 5 + 0.5) * SHEET.wide, SHEET.cell * 2 + (Math.floor(i / 2) + 0.5 - v) * SHEET.low, 0);
const unlike = (ink, cloth) => Math.hypot(...ink.map((v, k) => root(v) - root(cloth[k]))) > 0.34 ? ink : cloth[0] * 0.3 + cloth[1] * 0.6 + cloth[2] * 0.1 > 0.38 ? DARK : WHITE;
/** The colour of the ink on one spot of cloth, or null where there is none. */
export function inkAt(line, how, kind, mid, x, y, z, cloth) {
  if (!bytes || line < 0.5) return null; const i = Math.round(line) - 1, L = INK[i], X = Math.abs(x), front = kind === HAT || z > 0, along = (X - 0.163) * 0.7193 - (y - 1.372) * 0.6947, over = (X - 0.163) * 0.6947 + (y - 1.372) * 0.7193, arm = kind < 2 && along > 0 && over > -0.09, colour = l => l < 0 ? null : l === 0 ? L.edge ? L.ink[0] : unlike(L.ink[0], cloth) : L.ink[l];
  const u = arm ? Math.atan2(z + 0.012, over) * 0.0637 : kind === LEGS ? Math.atan2(X - 0.1, z) * 0.085 : kind === SHOE ? z : Math.atan2(x, z) * (kind === HAT ? 0.105 : 0.159), v = arm ? -along : y;
  let under = null;
  if (how === 4 || how === 7) { const cell = (how === 4 ? 0.0667 : 0.13) * (kind === SHOE ? 0.5 : kind === HAT ? 0.8 : 1), row = Math.floor(v / cell), q = u / cell + 0.5 * (row & 1); return colour(icon(i, (q - Math.floor(q) - 0.5) / 0.66, (v / cell - row - 0.5) / 0.66)); }
  if (how === 5 || how === 8) { const a = Math.sin(x * 47 + Math.sin(y * 39) * 2) + Math.sin(y * 61 + Math.sin(z * 43 + x * 29) * 2); under = a > 0.7 ? L.main : a < -0.8 ? L.second : null; if (how === 5) return under; }
  if (how === 9) { const d = arm ? along - 0.13 : kind === LEGS ? y - (mid > 0.7 ? 0.7 : 0.56) : kind === HAT || kind === SHOE ? y - mid : y - 1.185, half = kind === SHOE ? 0.011 : kind === HAT ? 0.019 : 0.036; if (Math.abs(d) > half) return null; return !arm && front && kind !== LEGS && kind !== SHOE && title(i, (kind === HAT ? u : x) / half / 1.45, d / half / 1.45) ? unlike(L.ink[0], L.main) : L.main; }
  if (how === 6 && (arm ? over > 0 && Math.abs(z + 0.012) < 0.019 : kind === LEGS && X > 0.1 && Math.abs(z) < 0.019)) return L.main;
  if (kind === HAT) { const q = Math.hypot(x, z + 0.012); y = 1.64 + 0.118 * Math.atan2(y - 1.64, q); }
  const fx = kind === HAT ? Math.atan2(x, z + 0.012) * Math.hypot(x, z + 0.012) : kind === SHOE ? z * (x < 0 ? -1 : 1) * (X > 0.108 ? -1 : 1) : front ? x : -x; let cx = 9, cy = mid, big = 0.05;
  if (!arm && kind === TOP) { if (front && (how === 0 || how === 3 || how === 6)) { cx = 0.066; cy = mid + 0.075; } if (front && (how === 1 || how === 8)) { cx = 0; big = 0.18; } if (front === (how === 2) && (how === 2 || how === 3)) { cx = 0; cy = front ? mid - 0.03 : 1.175; big = 0.13; } }
  else if (!arm && kind === OPEN) { if (front) { if (how < 4 || how === 6) { cx = 0.1; cy = 1.265; } } else if (how > 0) { cx = 0; cy = 1.19; big = how === 1 ? 0.2 : 0.15; } }
  else if (kind === LEGS && front) { if (x > 0 && (how === 0 || how === 3 || how === 6)) { cx = 0.118; cy = mid > 0.7 ? 0.66 : 0.79; } if (x < 0 && (how === 1 || how === 2 || how === 8)) { cx = -0.112; big = 0.13; } }
  else if (kind === HAT && how < 4) { cx = 0; big = how ? 0.058 : 0.04; } else if (kind === SHOE && (how < 4 || how === 8)) { cx = 0.014 * (fx * z < 0 ? 1 : -1); big = 0.042; }
  const got = cx > 8 ? null : colour(icon(i, (fx - cx) / big, (y - cy) / big)); if (got) return got;
  if (cx === 0 && kind < 2 && (how === 2 || how === 3)) { const tall = Math.min(0.055, 0.2 / LONG[i]); if (title(i, fx / tall, (y - cy - 0.1) / tall)) return unlike(L.ink[0], cloth); }
  return under;
}
/** Draws a line's icon on a small canvas, for buttons. */
export async function badge(canvas, line) {
  await unpack(); const g = canvas.getContext('2d'), n = canvas.width, d = g.createImageData(n, n), L = LINES[line - 1], hex = c => [1, 3, 5].map(i => parseInt(c.slice(i, i + 2), 16)), ink = L.ink.map(hex), edge = hex(L.edge ?? L.ink[0]);
  for (let y = 0; y < n; ++y) for (let x = 0; x < n; ++x) { const u = ((x + 0.5) / n - 0.5) * 1.1, v = (0.5 - (y + 0.5) / n) * 1.1; let c = icon(line - 1, u, v), shade = c < 0 ? null : ink[c]; if (!shade && L.edge) for (const [a, b] of [[0.03, 0], [-0.03, 0], [0, 0.03], [0, -0.03]]) if (icon(line - 1, u + a, v + b) === 0) shade = edge; if (shade) { d.data.set(shade, (y * n + x) * 4); d.data[(y * n + x) * 4 + 3] = 255; } }
  g.putImageData(d, 0, 0);
}
