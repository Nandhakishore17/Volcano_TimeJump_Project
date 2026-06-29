#version 330 core
layout(location=0) in vec3 aPos;
layout(location=1) in vec3 aNormal;
layout(location=2) in vec2 aUV;

layout(location=3) in vec4 iMat0;
layout(location=4) in vec4 iMat1;
layout(location=5) in vec4 iMat2;
layout(location=6) in vec4 iMat3;

uniform mat4 uView;
uniform mat4 uProj;

out vec2 vUV;
out vec3 vNormal;
out vec3 vWorldPos;

void main()
{
    mat4 inst = mat4(iMat0, iMat1, iMat2, iMat3);

    vec3 treePos = vec3(inst[3]);

    
    float sx = length(inst[0].xyz);
    float sy = length(inst[1].xyz);

    
    vec3 right = vec3(uView[0][0], uView[1][0], uView[2][0]);
    vec3 up    = vec3(0.0, 1.0, 0.0);

    vec3 world =
        treePos +
        right * (aPos.x * sx) +
        up    * (aPos.y * sy);

    vWorldPos = world;
    vNormal = normalize(cross(right, up));
    vUV = aUV;

    gl_Position =
        uProj *
        uView *
        vec4(world, 1.0);
}
