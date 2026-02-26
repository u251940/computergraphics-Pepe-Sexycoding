uniform sampler2D u_texture;
uniform vec2 resolution;
uniform float time;
varying vec2 v_uv;

void main()
{
    // center UVs around (0.5, 0.5)
    vec2 uv = v_uv - 0.5;

    // compute rotation angle (non-uniform example)
    float factor = length(uv);        // farther pixels rotate faster
    float angle = time * factor;
    float s = sin(angle);
    float c = cos(angle);

    // rotate UVs
    vec2 rotatedUV = vec2(
        uv.x * c - uv.y * s,
        uv.x * s + uv.y * c
    );

    rotatedUV += 0.5; // move back to 0..1 range

    // sample texture
    vec3 color = texture2D(u_texture, rotatedUV).rgb;

    gl_FragColor = vec4(color, 1.0);
}
