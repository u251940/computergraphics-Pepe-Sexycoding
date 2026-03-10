varying vec2 v_uv;
varying float Ip;
uniform sampler2D u_texture;
uniform bool u_useTexture;

uniform vec3 u_color;

void main(){
    vec3 final_color = u_color;
    
    vec3 baseColor = u_color;

    if(u_useTexture){
        baseColor = texture2D(u_texture, v_uv).rgb;
    }

    gl_FragColor = vec4(baseColor * Ip, 1.0);
}
