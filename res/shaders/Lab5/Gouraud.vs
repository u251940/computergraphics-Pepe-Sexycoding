uniform mat4 u_model;
uniform mat4 u_viewprojection;
uniform vec3 u_camera_pos;
uniform float ambientLight;

struct sLight {
    vec3 position;
    float intensity;
};
uniform sLight lights[8];
uniform int numLights;

uniform vec3 u_k_coefficients;
uniform float shininess;

varying vec2 v_uv;
varying float Ip; // Final lighting intensity passed to fragment shader

void main() {
    vec4 world_pos_4 = u_model * vec4(gl_Vertex.xyz, 1.0);
    vec3 world_pos = world_pos_4.xyz;


    mat3 normalMatrix = mat3(
        u_model[0].xyz,
        u_model[1].xyz,
        u_model[2].xyz
    );
    vec3 N = normalize(normalMatrix * gl_Normal);

    vec3 V = normalize(u_camera_pos - world_pos);

    float ambient = u_k_coefficients.x * ambientLight;

    float totalDiffuse  = 0.0;
    float totalSpecular = 0.0;

    for (int i = 0; i < numLights; i++) {
        vec3 L_m  = normalize(lights[i].position - world_pos);
        vec3 R_m  = reflect(-L_m, N);
        float d_m = length(lights[i].position - world_pos);
        float attenuation = lights[i].intensity / (d_m * d_m);

        totalDiffuse  += attenuation * u_k_coefficients.y * max(dot(L_m, N), 0.0);
        totalSpecular += attenuation * u_k_coefficients.z * pow(max(dot(R_m, V), 0.0), shininess);
    }

    Ip = ambient + totalDiffuse + totalSpecular;

    v_uv = gl_MultiTexCoord0.xy;

    gl_Position = u_viewprojection * world_pos_4;
}