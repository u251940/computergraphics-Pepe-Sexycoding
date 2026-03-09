attribute vec3 a_vertex;
attribute vec2 a_uv;     

uniform mat4 u_model;       
uniform mat4 u_viewprojection; 


varying vec3 v_world_pos;  
varying vec3 v_normal;
varying vec2 v_uv;

void main() {
    vec4 world_pos_4 = u_model * vec4(a_vertex, 1.0);

    v_world_pos = world_pos_4.xyz;
    
    mat3 normalMatrix = mat3(
        u_model[0].xyz,
        u_model[1].xyz,
        u_model[2].xyz
    );

    v_normal = normalize(normalMatrix * gl_Normal);

    v_uv = a_uv;

    gl_Position = u_viewprojection * world_pos_4;
}
