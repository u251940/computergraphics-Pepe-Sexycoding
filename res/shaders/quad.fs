uniform bool u_useTexture;
uniform sampler2D u_texture;
varying vec2 v_uv;

void main() {
    if(u_useTexture){
        gl_FragColor = texture2D(u_texture, v_uv);
    } else {
        gl_FragColor = vec4(v_uv, 0.0, 1.0); // example: procedural color
    }
}
