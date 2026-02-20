
uniform vec2 resolution;


void main(){
    vec2 uv = gl_FragCoord.xy / resolution.xy;

    vec3 color = vec3(cos(uv.x * 10 * 3.1415) * 3 - 2, 0, cos(uv.y  * 5 * 3.1415) * 3 - 2);

    gl_FragColor = vec4(color, 1.0);
}