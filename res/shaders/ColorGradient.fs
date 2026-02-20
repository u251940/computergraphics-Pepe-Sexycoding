
uniform vec2 resolution;

void main(){
    // The pixel's (x, y) coordinates range from 0 to 1 (after viewport transform)
    vec2 uv = gl_FragCoord.xy / resolution.xy;

    // Mix red and blue based on x-coordinate
    vec3 color = mix(vec3(1.0, 0.0, 0.0), vec3(0.0, 0.0, 1.0), uv.x); 

    gl_FragColor = vec4(color, 1.0);  // Set the color

}