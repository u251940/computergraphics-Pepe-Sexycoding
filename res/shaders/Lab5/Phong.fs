#define MAX_LIGHTS 8

struct sLight {
    vec3 position;
    float intensity;
};

uniform sLight lights[MAX_LIGHTS];
uniform int numLights;
uniform vec3 u_camera_pos;
uniform float ambientLight;
uniform vec3 u_color;
uniform vec3 u_k_coefficients;
uniform float shininess;
uniform sampler2D u_texture;
uniform bool u_useTexture;

//From vertex shader
varying vec3 v_world_pos;  
varying vec3 v_normal;
varying vec2 v_uv;


void main(){
    if(u_useTexture){
        vec3 N = normalize(v_normal);
        vec3 V = normalize(u_camera_pos - v_world_pos);

        // Sample texture
        vec4 tex = texture2D(u_texture, v_uv);
        vec3 texColor = tex.rgb;
        float specA = tex.a;

        // Start with ambient
        vec3 finalColor = texColor * u_k_coefficients.x * ambientLight;
        
        // Loop over all lights
        for(int i = 0; i < numLights; i++){
            vec3 L = normalize(lights[i].position - v_world_pos);
            vec3 R = reflect(-L, N);
            float d = length(lights[i].position - v_world_pos);
            float attenuation = lights[i].intensity / (d*d);

            vec3 diffuse = texColor * u_k_coefficients.y * max(dot(L,N), 0.0);
            vec3 specular = vec3(specA) * pow(max(dot(R,V),0.0), shininess);

            finalColor += attenuation * (diffuse + specular);
        }

        gl_FragColor = vec4(finalColor, 1.0);
    }
    
    else{
        vec3 N = normalize(v_normal);
        vec3 V = normalize(u_camera_pos - v_world_pos);
        vec3 finalColor = vec3(0.0);

        for(int i = 0; i < numLights; i++) {
            vec3 L = normalize(lights[i].position - v_world_pos);
            vec3 R = reflect(-L, N);
            float d = length(lights[i].position - v_world_pos);
            float attenuation = lights[i].intensity / (d*d);

            vec3 diffuse = u_color * u_k_coefficients.y * max(dot(L,N),0.0);
            vec3 specular = vec3(1.0) * u_k_coefficients.z * pow(max(dot(R,V),0.0), shininess);

            finalColor += attenuation * (diffuse + specular);
        }

        finalColor += u_color * u_k_coefficients.x * ambientLight;
        gl_FragColor = vec4(finalColor,1.0);
    }
    
}
