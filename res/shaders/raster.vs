uniform mat4 u_model;           // model matrix (local → world)
uniform mat4 u_viewprojection;  // view-projection matrix (world → clip)

attribute vec3 a_position;      // vertex position
attribute vec3 a_normal;        // vertex normal
attribute vec2 a_uv;            // vertex texture coordinates

varying vec2 v_uv;
varying vec3 v_world_position;
varying vec3 v_world_normal;

void main()
{
    // Pass UVs directly to fragment shader
    v_uv = a_uv;

    // Compute world space position
    vec4 world_pos4 = u_model * vec4(a_position, 1.0);
    v_world_position = world_pos4.xyz;

    // Compute world space normal
    v_world_normal = normalize((u_model * vec4(a_normal, 0.0)).xyz);

    // Compute final clip space position
    gl_Position = u_viewprojection * vec4(v_world_position, 1.0);
}
