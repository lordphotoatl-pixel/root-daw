// What a real lens and film add: corners a little darker, and a trace of grain that keeps soft light from showing steps.
export function finish(pass) {
  pass.material.fragmentShader = pass.material.fragmentShader.replace('gl_FragColor = texture2D( tDiffuse, vUv );', `gl_FragColor = texture2D( tDiffuse, vUv );
    { vec2 lens = vUv - .5; gl_FragColor.rgb *= 1. - .62 * smoothstep( .1, .72, dot( lens, lens ) * 1.35 ); }`)
    .replace(/}\s*$/, `  { float grain = fract( 52.9829189 * fract( dot( gl_FragCoord.xy, vec2( .06711056, .00583715 ) ) ) ) - .5; gl_FragColor.rgb += grain * .012; }\n}`);
  return pass;
}
