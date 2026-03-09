// --- ATTRIBUTES (Data unique to each vertex) ---
attribute vec3 a_vertex;
attribute vec3 a_normal;
attribute vec2 a_uv;

// --- UNIFORMS (Global data from the CPU) ---
uniform mat4 u_model;
uniform mat4 u_viewprojection;
uniform vec3 u_camera_pos;

// Scene lighting
uniform vec3 u_light_pos;
uniform float intensity;
uniform float ambientLight;

// Material information
uniform vec3 u_k_coefficients; // x = ambient (ka), y = diffuse (kd), z = specular (ks)
uniform float shininess;       // S in the formula

//
varying vec2 v_uv;
varying float Ip; // Final lighting intensity


void main(){
    //World Position of vertex
    vec4 world_pos_4 = u_model * vec4(a_vertex, 1.0);
    vec3 world_pos = world_pos_4.xyz;

    //Transform the normal to world space
    mat3 normalMatrix = mat3(
        u_model[0].xyz,
        u_model[1].xyz,
        u_model[2].xyz
    );
    vec3 N = normalize(normalMatrix * gl_Normal);


    //Calculate vector for lighting
    vec3 L_m = normalize(u_light_pos - world_pos); //Light direction


    vec3 V = normalize(u_camera_pos - world_pos); //Viewing direction
    vec3 R_m = reflect(-L_m, N);    //Reflection direction

    //Attenuation calculation
    float d_m = length(u_light_pos - world_pos);
    float attenuation = intensity / (d_m * d_m);




    //Apply Gouraud formula
    float ambient = u_k_coefficients.x * ambientLight;
    float diffuse = u_k_coefficients.y * max(dot(L_m, N), 0.0);
    float specular = u_k_coefficients.z * pow(max(dot(R_m, V), 0.0), shininess);

    
    Ip = ambient + attenuation * (diffuse + specular);

    v_uv = a_uv;
    gl_Position = u_viewprojection * world_pos_4;

}
