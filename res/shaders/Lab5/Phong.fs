uniform vec3 u_light_pos;
uniform vec3 u_camera_pos;
uniform float intensity;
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
        // Normal interpolation
        vec3 N = normalize(v_normal);

        // Direction vectors
        vec3 L = normalize(u_light_pos - v_world_pos);
        vec3 V = normalize(u_camera_pos - v_world_pos);
        vec3 R = reflect(-L, N);

        // Distance attenuation
        float d = length(u_light_pos - v_world_pos);
        float attenuation = intensity / (d*d);

        // Sample texture
        vec4 tex = texture2D(u_texture, v_uv);
        vec3 texColor = tex.rgb;
        float specA = tex.a;

        // Ambient and diffuse
        vec3 ambient = texColor * u_k_coefficients.x * ambientLight;
        vec3 diffuse = texColor * u_k_coefficients.y * max(dot(L, N), 0.0);

        // Specular
        vec3 specular = vec3(specA) * pow(max(dot(R,V), 0.0), shininess);

        // Final color
        vec3 finalColor = ambient + attenuation * (diffuse + specular);
        gl_FragColor = vec4(finalColor, 1.0);
    }
    
    else{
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
        
        
        //If texture
        vec3 baseColor = u_color;

        gl_FragColor = vec4(baseColor * Ip, 1.0);
    }
    
}
