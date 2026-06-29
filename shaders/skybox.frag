#version 330 core

out vec4 FragColor;
in vec3 TexCoords;

uniform samplerCube skybox;
uniform float uWorldBlend;
uniform float uJumpFlash;

void main()
{
    vec3 color = texture(skybox, TexCoords).rgb;

    
    color *= mix(
        vec3(1.0),
        vec3(0.85, 0.78, 0.70),
        uWorldBlend * 0.25
    );

   
    color = mix(
        color,
        vec3(1.0),
        uJumpFlash * 0.5
    );

    FragColor = vec4(color, 1.0);
}