#version 330 core
out vec4 FragColor;
in vec2 TexCoords;
uniform sampler2D sceneA;
uniform sampler2D sceneB;
uniform float t;
void main() {
    vec2 c = TexCoords - vec2(0.5);
    float d = length(c);
    float wipe = smoothstep(t - 0.15, t + 0.05, d);
    vec3 a = texture(sceneA, TexCoords).rgb;
    vec3 b = texture(sceneB, TexCoords).rgb;
    FragColor = vec4(mix(a,b,wipe), 1.0);
}
