// raster.fs
precision mediump float; // for OpenGL ES or WebGL; optional for desktop

varying vec2 v_uv;
varying vec3 v_world_position;
varying vec3 v_world_normal;

uniform sampler2D u_texture; // optional: the entity's texture


void main()
{
    // Basic normal visualization
    vec3 color = normalize(v_world_normal) * 0.5 + 0.5; // map [-1,1] → [0,1]

    // Or sample the texture instead
    // vec3 color = texture2D(u_texture, v_uv).rgb;

    gl_FragColor = vec4(color, 1.0);
}
