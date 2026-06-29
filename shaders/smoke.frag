#version 330 core

out vec4 FragColor;

void main()
{
    vec2 uv = gl_PointCoord - vec2(0.5);

    float dist = length(uv);

    float alpha =
    1.0 - smoothstep(0.0, 0.45, dist);

    alpha *= alpha;

    float noise =
    sin(gl_PointCoord.x * 18.0) *
    sin(gl_PointCoord.y * 22.0);

    noise = noise * 0.5 + 0.5;

    alpha *= noise;
   
    vec3 smoke =
        vec3(0.35, 0.35, 0.35);

    FragColor =
        vec4(smoke, alpha * 0.12);
}