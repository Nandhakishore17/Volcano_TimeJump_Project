#version 330 core

out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D sceneA;
uniform sampler2D sceneB;
uniform float t;                  


uniform float uTime;              
uniform float uRainIntensity;     
uniform float uLightningStrength; 


float hash12(vec2 p) {
    vec3 p3 = fract(vec3(p.xyx) * 0.1031);
    p3 += dot(p3, p3.yzx + 33.33);
    return fract((p3.x + p3.y) * p3.z);
}


float RainMask(vec2 uv, float time) {

    uv *= vec2(1.0, 2.5);
   
    uv.y += time * 3.0;

    
    float colId = floor(uv.x * 80.0);
    float rnd   = hash12(vec2(colId, 0.0));

    
    float y = fract(uv.y + rnd);

    
    float streak = smoothstep(0.0, 0.15, y) * smoothstep(1.0, 0.85, y);

    
    float active = step(0.7, rnd);

    return streak * active;
}

void main() {
    
    vec3 colA = texture(sceneA, TexCoords).rgb;
    vec3 colB = texture(sceneB, TexCoords).rgb;

    
    vec2 c = TexCoords - vec2(0.5);
    float d = length(c);
    float wipe = smoothstep(t - 0.15, t + 0.05, d);
    vec3 col = mix(colA, colB, wipe);

    
   
    vec3 reserveTint = vec3(0.90, 1.00, 1.05);
    
    vec3 ruinsTint   = vec3(1.05, 0.95, 0.90);

    vec3 tint = mix(reserveTint, ruinsTint, t);
    col *= tint;

    
    float rainMask = RainMask(TexCoords, uTime) * uRainIntensity;

    
    vec3 rainDark = vec3(0.1, 0.12, 0.15);
    col = mix(col, col * 0.7 + rainDark, rainMask * 0.5);
    col = mix(col, vec3(1.0), uLightningStrength);

    FragColor = vec4(col, 1.0);
}
