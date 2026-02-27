varying vec2 v_uv;
varying vec3 v_world_position;
varying vec3 v_world_normal;

uniform sampler2D u_texture;    // diffuse color

uniform vec3 u_lightDir;        // light direction in world space
uniform bool u_useTexture;      // toggle texture

void main()
{
    // // Start with the mesh normal
    // vec3 normal = normalize(v_world_normal);

    // // Simple Lambertian diffuse
    // float diff = max(dot(normal, normalize(u_lightDir)), 0.0);

    // // Base color: texture if enabled, otherwise white
    // vec3 baseColor = u_useTexture ? texture2D(u_texture, v_uv).rgb : vec3(1.0);

    // vec3 color = baseColor * diff;

    gl_FragColor = vec4(vec3(1.0), 1.0);
}
