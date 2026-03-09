
uniform vec2 resolution;

uniform sampler2D texture;

varying vec2 v_uv; 

void main(){
    //Retriving color
    vec4 color = texture2D(texture, v_uv);

    vec2 center = vec2(0.5, 0.5);  // center of the screen
    float dist = 1.0 - distance(v_uv, center) * 1.5;  // Distance from center

    color = vec4(color.x * dist, color.y * dist, color.z * dist, 1.0);

    gl_FragColor = color;  // Set grayscale color
}
