uniform vec2 resolution;

uniform sampler2D texture;

varying vec2 v_uv; 

void main() {
    // Read the color of the image at this specific UV coordinate

    vec4 color = texture2D(texture, v_uv);

    float luminance = dot(color.rgb, vec3(0.299, 0.587, 0.114));

    float blackOrWhite = floor(luminance * 2.0);

    color = vec4(vec3(blackOrWhite) , 1.0);

    // Output the color
    gl_FragColor = color;
}
