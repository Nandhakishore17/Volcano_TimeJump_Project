#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTex;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProj;

uniform vec3 uCraterPos;
uniform float uConeRadius;
uniform float uConeHeight;
uniform float uCraterDepth;

out vec2 vTex;
out vec3 vWorldPos;
out vec3 vNormal;
out vec3 WorldPos;

void main()
{
    vec3 pos = aPos;

    vec3 baseWorld =
    vec3(uModel * vec4(pos, 1.0));

float dist =
    distance(
        baseWorld.xz,
        uCraterPos.xz
    );

    float cone =
        1.0 -
        smoothstep(
            40.0,
            uConeRadius,
            dist
        );

    cone = pow(cone, 2.4);

float coneLift =
    cone * uConeHeight *
    (0.25 + cone * 0.45);

pos.y += coneLift;

    
    float crater =
        1.0 -
        smoothstep(
            0.0,
            70.0,
            dist
        );

    pos.y -= crater * uCraterDepth;

    vec4 world =
        uModel * vec4(pos, 1.0);

    vWorldPos = world.xyz;
    vTex = aTex;

    vNormal =
        mat3(transpose(inverse(uModel))) * aNormal;

    WorldPos = world.xyz;

    gl_Position =
        uProj * uView * world;
}