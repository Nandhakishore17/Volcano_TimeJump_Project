#version 330 core

layout (location = 0) in vec3 aPos;

uniform mat4 uView;
uniform mat4 uProj;
uniform float uParticleSize;  

out float particleSize;  

void main()
{
    gl_Position = uProj * uView * vec4(aPos, 1.0);
    particleSize = uParticleSize;  // Pass the particle size to fragment shader
}
