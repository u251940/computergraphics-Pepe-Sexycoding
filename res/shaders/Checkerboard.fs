uniform vec2 resolution;

void main() {
    // 1. Normalize coordinates (0.0 to 1.0)
    vec2 uv = gl_FragCoord.xy / resolution.xy;

    // 2. Scale the UVs to determine how many squares you want
    float size = 10.0; 
    vec2 grid = floor(uv * size);

    // 3. Check if the sum of x and y indices is even or odd
    // mod(x + y, 2.0) will return 0.0 or 1.0
    float check = mod(grid.x + grid.y, 2.0);

    // 4. Output the color
    gl_FragColor = vec4(vec3(check), 1.0);
}