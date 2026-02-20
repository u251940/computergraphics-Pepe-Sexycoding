
uniform vec2 resolution;


void main(){
    vec2 uv = gl_FragCoord.xy / resolution.xy;  // Normalize coordinates to [0, 1]
vec2 center = vec2(0.5, 0.5);  // center of the screen
float dist = distance(uv, center);  // Distance from center

// Interpolate between black and white based on distance
float color_value = dist;  // This will give a gradient from 0 to 1 (black to white)

gl_FragColor = vec4(vec3(color_value), 1.0);  // Set grayscale color
}