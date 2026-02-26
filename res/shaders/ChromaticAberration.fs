uniform sampler2D u_texture;
uniform vec2 resolution;
varying vec2 v_uv;
uniform float time;

vec3 chromaticAberrationKernel[9];//kernell found in the web


void main()
{
    chromaticAberrationKernel[0] = vec3(0.0, 0.04416589, 0.09229031);
    chromaticAberrationKernel[1] = vec3(0.10497809);
    chromaticAberrationKernel[2] = vec3(0.09229031, 0.04416589, 0.0);
    
    chromaticAberrationKernel[3] = vec3(0.01124452, 0.10497809, 0.19871166);
    chromaticAberrationKernel[4] = vec3(0.40342408);
    chromaticAberrationKernel[5] = vec3(0.19871166, 0.10497809, 0.01124452);

    chromaticAberrationKernel[6] = vec3(0.0, 0.04416589, 0.09229031);
    chromaticAberrationKernel[7] = vec3(0.10497809);
    chromaticAberrationKernel[8] = vec3(0.09229031, 0.04416589, 0.0);
    
    vec2 texel = 1.0 / resolution;
    vec3 result = vec3(0.0);

    for(int y = -1; y <= 1; y++)
    {
        for(int x = -1; x <= 1; x++)
        {
            int index = (y + 1) * 3 + (x + 1);
            vec2 offset = vec2(x, y) * texel;

            vec3 sampleColor = texture2D(u_texture, v_uv + offset).rgb;
            float strength = 1.0 + sin(time) * 0.5;
            result += sampleColor * chromaticAberrationKernel[index] * strength;
        }
    }

    gl_FragColor = vec4(result, 1.0);
}
