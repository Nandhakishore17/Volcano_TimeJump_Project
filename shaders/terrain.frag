#version 330 core

in vec2 vTex;
in vec3 vWorldPos;
in vec3 vNormal;

out vec4 FragColor;


uniform sampler2D uTexA;
uniform sampler2D uTexB;


uniform vec3 uLightDir;
uniform vec3 uLightColour;
uniform vec3 uAmbientColour;


uniform vec3  uFogColour;
uniform float uFogNear;
uniform float uFogFar;
uniform vec3  uCameraPos;


uniform vec3  uTint;
uniform float uLightning;
uniform float uWorldBlend;
uniform float uJumpFlash;

uniform float uLavaPulse;
uniform vec3 uCraterPos;
uniform float uCraterGlowRadius;
uniform float uTime;

void main()
{
 

    vec2 craterCenter = uCraterPos.xz;
    float dist = distance(vWorldPos.xz, craterCenter);

    vec2 tiledTex = vTex * 18.0;
    vec2 macroTex = vTex * 2.0;

    vec3 colA_small = texture(uTexA, tiledTex).rgb;
    vec3 colA_large = texture(uTexA, vTex * 4.0).rgb;
    vec3 colA = mix(colA_small, colA_large, 0.35);

    vec3 colB_small = texture(uTexB, tiledTex).rgb;
    vec3 colB_large = texture(uTexB, vTex * 4.0).rgb;
    vec3 colB = mix(colB_small, colB_large, 0.35);

   
    float craterTexDist = distance(vWorldPos.xz, craterCenter);

   float craterRockMask =
    1.0 -
    smoothstep(
        18.0,
        55.0,
        craterTexDist
    );

    vec3 craterBase =
    mix(colA, colB, craterRockMask);

    
    float burnMask =
    smoothstep(70.0, 230.0, dist);

vec3 scorched =
    mix(colA, colB, burnMask);

vec3 texCol =
    mix(
        craterBase,
        scorched,
        clamp(uWorldBlend, 0.0, 1.0)
    );

float heightMask =
    smoothstep(
        20.0,
        55.0,
        vWorldPos.y
    );

vec3 rockyAlive =
    mix(
        texCol,
        colB,
        heightMask * 0.7
    );

texCol =
    mix(
        texCol,
        rockyAlive,
        1.0 - uWorldBlend
    );

   

    float slope =
        1.0 - abs(normalize(vNormal).y);

    slope = smoothstep(
        0.25,
        0.8,
        slope
    );

    vec3 darkRock = vec3(0.22, 0.20, 0.19);

    texCol =
        mix(
            texCol,
            texCol * darkRock * 2.2,
            slope * 0.75
        );

   

    float macroNoise =
        sin(macroTex.x * 3.0) *
        cos(macroTex.y * 3.0);

    macroNoise =
        macroNoise * 0.5 + 0.5;

    texCol *=
        mix(0.75, 1.15, macroNoise);

    

    float crackNoise =
        sin(vWorldPos.x * 0.045 +
            sin(vWorldPos.z * 0.03) * 4.0);

    crackNoise += cos(vWorldPos.z * 0.05);
    crackNoise += sin((vWorldPos.x + vWorldPos.z) * 0.02);

    crackNoise = abs(crackNoise);

    float lavaCracks =
        1.0 - smoothstep(
            0.015,
            0.045,
            crackNoise
        );

    float fracture =
        sin(vWorldPos.x * 0.12) *
        cos(vWorldPos.z * 0.15);

    fracture =
        fracture * 0.5 + 0.5;

    lavaCracks *= fracture;

    float craterInfluence =
        1.0 -
        smoothstep(
            80.0,
            220.0,
            dist
        );

    lavaCracks *= craterInfluence;

    lavaCracks *=
        (0.7 +
        sin(uTime * 3.0 +
            vWorldPos.x * 0.04) * 0.3);

   
    lavaCracks *= uWorldBlend;

    

    float lavaRadius =
    mix(
        100.0,
        250.0,
        uWorldBlend
    );

    float craterMask =
        1.0 - smoothstep(
            lavaRadius,
            lavaRadius + 18.0,
            dist
        );

    if (dist < lavaRadius)
    {
        vec2 lavaUV = vTex * 12.0;

        lavaUV.x += uTime * 0.12;
        lavaUV.y += uTime * 0.05;

        float wave1 = sin(lavaUV.x * 8.0);
        float wave2 = cos(lavaUV.y * 7.0);
        float wave3 = sin((lavaUV.x + lavaUV.y) * 5.0);

        float flow =
            (wave1 + wave2 + wave3) / 3.0;

        flow = flow * 0.5 + 0.5;

        flow = smoothstep(
            0.2,
            0.9,
            flow
        );

        vec3 lavaDark   = vec3(0.8, 0.08, 0.01);
        vec3 lavaMid    = vec3(1.0, 0.35, 0.05);
        vec3 lavaBright = vec3(1.0, 0.95, 0.5);

        vec3 lava =
            mix(lavaDark, lavaMid, flow);

        lava =
            mix(lava, lavaBright, flow * flow);

        float pulse =
            0.7 +
            sin(uTime * 5.0) * 0.25;

        float glow =
            1.0 +
            flow * 2.5 +
            pulse * 0.8;

    texCol =
    mix(
        texCol,
        lava * glow,
        0.9
    );
    }

    vec3 lavaGlow =
        vec3(1.0, 0.35, 0.08) *
        (0.5 + uLavaPulse * 0.5);

    texCol += lavaGlow * craterMask * mix(0.15, 0.55, uWorldBlend);

    

    vec3 N = normalize(vNormal);
    vec3 L = normalize(-uLightDir);

    float NdotL =
        max(dot(N, L), 0.0);

    vec3 lit =
        texCol *
        (uAmbientColour + uLightColour * NdotL);

    
    vec3 viewDir =
        normalize(uCameraPos - vWorldPos);

    vec3 reflectDir =
        reflect(-L, N);

    float spec =
        pow(
            max(dot(viewDir, reflectDir), 0.0),
            32.0
        );

    vec3 specular =
        uLightColour *
        spec *
        0.18;

    lit += specular;

    
    vec3 crackColor =
        vec3(1.0, 0.22, 0.02);

    lit +=
        crackColor *
        lavaCracks *
        0.65;

    
    float ao =
        1.0 - slope * 0.45;

    ao *=
        1.0 - craterMask * 0.25;

    ao =
        clamp(ao, 0.45, 1.0);

    lit *= ao;

    lit = pow(lit, vec3(0.92));

   

    float lavaLight =
        craterMask *
        (1.0 - dist / (lavaRadius + 8.0));

    lavaLight =
        clamp(lavaLight, 0.0, 1.0);

    vec3 lavaLightColor =
        vec3(1.0, 0.42, 0.12);

    float heatPulse =
        0.75 +
        sin(uTime * 4.0) * 0.25;

    float lavaFlicker =
        0.85 +
        sin(
            uTime * 11.0 +
            dist * 0.35
        ) * 0.15;

    lit +=
        lavaLightColor *
        lavaLight *
        2.8 *
        heatPulse *
        lavaFlicker;

    

    lit *= uTint;

    lit = mix(
        lit,
        vec3(1.0),
        clamp(uLightning, 0.0, 1.0)
    );

    lit = mix(
        lit,
        vec3(1.0),
        clamp(uJumpFlash, 0.0, 1.0)
    );

  

    float craterDist3D =
        distance(vWorldPos, uCraterPos);

    float craterGlow =
        1.0 -
        smoothstep(
            0.0,
            uCraterGlowRadius,
            craterDist3D
        );

    vec3 cinematicGlow =
        vec3(1.0, 0.35, 0.08) *
        craterGlow *
        (0.4 + uLavaPulse * 0.6);

    lit += cinematicGlow * 0.65;

   

    float camDist =
        length(uCameraPos - vWorldPos);

    float fogFactor =
        clamp(
            (uFogFar - camDist) /
            (uFogFar - uFogNear),
            0.0,
            1.0
        );

    vec3 finalCol =
        mix(
            uFogColour,
            lit,
            fogFactor
        );

    FragColor = vec4(finalCol, 1.0);
}