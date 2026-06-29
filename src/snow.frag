#version 330 core

out vec4 FragColor;

uniform float uJumpFlash;  // 0..1, from Main.cpp
uniform float uParticleSize; // Add a new uniform for particle size passed from vertex shader

void main()
{
    // soft white snowflake color
    vec3 col = vec3(0.9, 0.9, 1.0);

    // brighten snow during time-jump flash
    col = mix(col, vec3(1.0), clamp(uJumpFlash, 0.0, 1.0));

    FragColor = vec4(col, 0.7);
}
