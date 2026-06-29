#version 330 core

out vec4 FragColor;

uniform float uJumpFlash;  
in float particleSize;     

void main()
{
    
    vec3 col = vec3(0.9, 0.9, 1.0);

    
    col = mix(col, vec3(1.0), clamp(uJumpFlash, 0.0, 1.0));

    FragColor = vec4(col, 0.7);
}
