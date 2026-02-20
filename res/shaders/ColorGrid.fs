

uniform vec2 resolution;


void main(){
    vec2 uv = gl_FragCoord.xy / resolution.xy;

    vec2 center = vec2(1.0f, 1.0f);
    float dist = distance(uv, center);

    float color_value = dist;


    float R = (floor(uv.x * 15)) / 15;

    float G = (floor(uv.y * 15)) / 15;

    vec3 color = vec3(R, G, 0.0f);
    
    gl_FragColor = vec4(color, 1.0);
}