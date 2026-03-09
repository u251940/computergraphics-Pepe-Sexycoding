uniform sampler2D u_texture; 
uniform vec2 resolution; // Make sure this matches shader->SetVector2() in C++
varying vec2 v_uv; 


void main() {
    // The size of exactly one pixel in UV coordinates (0.0 to 1.0)
    float stepX = 1.0 / resolution.x;
    float stepY = 1.0 / resolution.y;

    const int radius = 10;

    vec4 total = vec4(0.0);

    for (int i = - radius; i <= radius; i ++){
        for (int j = - radius; j <= radius; j++ ){
            vec2 uv = vec2(v_uv.x + stepX * float(j), v_uv.y + stepY * float(i));
            uv = clamp(uv, 0.0, 1.0); // keep inside texture bounds
            total += texture2D(u_texture, uv);
        }
    }
    
    float averager = float((radius * 2 + 1) * (radius * 2 + 1));
    vec4 color = total / averager;

    gl_FragColor = color;
}
