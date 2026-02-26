attribute vec3 a_position;      // vertex position
attribute vec2 a_uv;            // vertex texture coordinates

uniform float time;
uniform mat4 view;
uniform mat4 projection;

varying vec2 v_uv;              // pass UV to fragment shader

void main() {
    float factor = length(a_position.xy);   // distance from center
    float angle = time * factor;            // non-uniform rotation
    float s = sin(angle);
    float c = cos(angle);

    mat3 rotZ = mat3(
        c, -s, 0,
        s,  c, 0,
        0,  0, 1
    );

    vec3 rotated = rotZ * a_position;
    v_uv = a_uv;                            // pass UV
    gl_Position = projection * view * vec4(rotated, 1.0);
}
