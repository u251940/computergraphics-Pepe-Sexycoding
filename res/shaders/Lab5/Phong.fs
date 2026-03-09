uniform vec3 u_light_pos;
uniform vec3 u_camera_pos;
uniform float intensity;
uniform float ambientLight;
uniform vec3 u_color;
uniform vec3 u_k_coefficients;
uniform float shininess;

//From vertex shader
varying vec3 v_world_pos;  
varying vec3 v_normal;
varying vec2 v_uv;


void main(){
    //Normal interpolation
    vec3 N = normalize(v_normal);

    //Direction from pixel toward light source
    vec3 L = normalize(u_light_pos - v_world_pos);

    //Direction from pixel toward camera
    vec3 V = normalize(u_camera_pos - v_world_pos);

    //Reflection of the light around normal
    vec3 R = reflect(-L,N);

    //Distance and attenuation of intensity
    float d = length(u_light_pos - v_world_pos);
    float attenuation = intensity / (d*d);

    float ambient = u_k_coefficients.x * ambientLight;

    float diffuse = u_k_coefficients.y * max(dot(L,N), 0.0);
    float specular = u_k_coefficients.z * pow(max(dot(R,V), 0.0), shininess);

    float Ip = ambient + attenuation * (diffuse + specular);

    gl_FragColor = vec4(u_color * Ip, 1.0);
}