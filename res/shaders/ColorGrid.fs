

uniform vec2 resolution;


void main(){
    vec2 uv = gl_FragCoord.xy / resolution.xy;

    vec2 center = vec2(1.0, 1.0);
    float dist = distance(uv, center);

    float color_value = dist;


    float R = (floor(uv.x * 15.0)) / 15.0;

    float G = (floor(uv.y * 15.0)) / 15.0;

    vec3 color = vec3(R, G, 0.0);
    
    gl_FragColor = vec4(color, 1.0);
}
