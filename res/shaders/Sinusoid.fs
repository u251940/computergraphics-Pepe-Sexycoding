uniform vec2 resolution;

void main()
{
    vec2 uv = gl_FragCoord.xy / resolution.xy;

    // --- Wave: 1 period, phase-shift so peak/trough align like the target ---
    float phase = -1.57079632679; // -pi/2 -> peak at x=0.25, trough at x=0.75
    float wave  = sin(uv.x * 6.28318530718 + phase) * 0.25 + 0.5;

    // --- Perfect symmetric top/bottom vignette (center brightest) ---
    float v = 1.0 - abs(uv.y * 2.0 - 1.0);

    // Tune for 720p look (strong but smooth)
    float glowBG   = pow(v, 2.2);
    float glowWave = pow(v, 1.35);

    // --- Colors tuned to your target ---
    vec3 bgDark   = vec3(0.00, 0.01, 0.00);
    vec3 bgBright = vec3(0.06, 0.20, 0.06);

    vec3 waveDark   = vec3(0.02, 0.10, 0.02);
    vec3 waveBright = vec3(0.38, 0.92, 0.22);

    vec3 bgColor   = mix(bgDark,   bgBright,   glowBG);
    vec3 waveColor = mix(waveDark, waveBright, glowWave);

    // --- Hard edge (like the reference image) ---
    float mask = step(uv.y, wave);

    gl_FragColor = vec4(mix(bgColor, waveColor, mask), 1.0);
}
