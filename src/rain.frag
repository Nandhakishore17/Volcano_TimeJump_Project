#version 330 core

out vec4 FragColor;

uniform float uJumpFlash;  // 0..1, from Main.cpp

void main()
{
    // soft bluish raindrop color
    vec3 col = vec3(0.7, 0.8, 0.95);

    // brighten rain during time-jump flash
    col = mix(col, vec3(1.0), clamp(uJumpFlash, 0.0, 1.0));

    FragColor = vec4(col, 0.7);
}
