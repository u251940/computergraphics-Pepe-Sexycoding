// This must match the name used in your C++ shader->SetTexture()
uniform sampler2D u_texture; 

// This comes from the vertex shader (quad.vs)
varying vec2 v_uv; 

void main() {
    // 1. Read the color using the correct uniform name
    vec4 color = texture2D(u_texture, v_uv);

    // 2. Apply negative (Invert RGB, keep Alpha)
    vec3 negativeColor = 1.0 - color.rgb;

    // 3. Output
    gl_FragColor = vec4(negativeColor, color.a);

}