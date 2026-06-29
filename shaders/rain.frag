#version 330 core

out vec4 FragColor;

void main()
{
    vec2 c =
        gl_PointCoord - vec2(0.5);

    float d =
        length(c);

    float alpha =
        1.0 - smoothstep(
            0.2,
            0.5,
            d
        );

    vec3 colour =
        vec3(1.0, 0.45, 0.1);

    FragColor =
        vec4(colour, alpha);
}