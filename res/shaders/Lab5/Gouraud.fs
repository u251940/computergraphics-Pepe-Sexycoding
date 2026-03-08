varying vec2 v_uv;
varying float Ip;

uniform vec3 u_color;

void main(){
    vec3 final_color = u_color * Ip;

    gl_FragColor =vec4(final_color, 1.0);
}