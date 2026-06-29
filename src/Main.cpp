#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <random>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Shader.h"
#include "Camera.h"
#include "Terrain.h"
#include "Skybox.h"


Camera gCamera;
int WIN_W = 1280, WIN_H = 720;

double lastMouseX = 0.0, lastMouseY = 0.0;
bool firstMouse = true;


glm::vec3 gFogColour(0.55f, 0.60f, 0.70f);
float gFogNear = 400.0f;
float gFogFar = 1800.0f;


glm::vec3 gAmbient(0.18f, 0.16f, 0.15f);


float gTimeOfDay = 12.0f;      
float gDaySpeed = 0.05f; 

glm::vec3 gDayLight = glm::vec3(1.3f, 1.1f, 0.9f);
glm::vec3 gNightLight = glm::vec3(0.25f, 0.3f, 0.6f);

glm::vec3 gDayFog = glm::vec3(0.28f, 0.28f, 0.32f);
glm::vec3 gNightFog = glm::vec3(0.005f, 0.005f, 0.012f);

glm::vec3 gDayTint = glm::vec3(1.0f, 1.0f, 1.0f);
glm::vec3 gNightTint = glm::vec3(0.3f, 0.4f, 0.6f);

glm::vec3 gLightDir;         


bool  gRuinsActive = false;  
float gWorldBlend = 0.0f;   
float gWorldBlendTarget = 0.0f;  
float gWorldBlendSpeed = 1.0f;   


float gJumpFlash = 0.0f;   


float gLightning = 0.0f;
float gLightningTimer = 0.0f;
float gNextLightningIn = 5.0f;
float gLavaPulse = 0.0f;


struct Raindrop {
    glm::vec3 pos;
    float     speed;
};

struct SmokeParticle {
    glm::vec3 pos;
    float speed;
};

struct AshParticle {
    glm::vec3 pos;
    float speed;
};

struct EmberParticle {
    glm::vec3 pos;
    glm::vec3 vel;
    float life;
};

struct Tree {
    glm::vec3 pos;
    float scale;
    bool dead;
};

std::vector<Tree> gTrees;

GLuint gTreeVAO = 0;
GLuint gTreeVBO = 0;
GLuint gTreeInstanceVBO = 0;

GLuint gAliveTreeTex = 0;
GLuint gDeadTreeTex = 0;

std::vector<Raindrop> gRain;
std::vector<SmokeParticle> gSmoke;
std::vector<AshParticle> gAsh;
std::vector<EmberParticle> gEmbers;


GLuint gSmokeVAO = 0;
GLuint gSmokeVBO = 0;

GLuint gAshVAO = 0;
GLuint gAshVBO = 0;

GLuint gEmberVAO = 0;
GLuint gEmberVBO = 0;

const int SMOKE_COUNT = 620;
const int ASH_COUNT = 700;
const int EMBER_COUNT = 180;

GLuint gRainVAO = 0, gRainVBO = 0;
const int RAIN_COUNT = 300;


std::mt19937 rng((unsigned int)std::chrono::high_resolution_clock::now().time_since_epoch().count());
std::uniform_real_distribution<float> rand01(0.0f, 1.0f);


static void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    (void)window;

    if (firstMouse) {
        lastMouseX = xpos;
        lastMouseY = ypos;
        firstMouse = false;
    }

    float dx = float(xpos - lastMouseX);
    float dy = float(ypos - lastMouseY);

    lastMouseX = xpos;
    lastMouseY = ypos;

    gCamera.ProcessMouse(dx, dy);
}

static void framebuffer_size_callback(GLFWwindow* window, int w, int h) {
    (void)window;
    WIN_W = w;
    WIN_H = h;
    glViewport(0, 0, w, h);
}

static void key_callback(GLFWwindow* window, int key, int sc, int action, int mods) {
    (void)sc; (void)mods;

    if (key == GLFW_KEY_SPACE && action == GLFW_PRESS) {
        gCamera.ToggleMode();
    }
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
    
    if (key == GLFW_KEY_M && action == GLFW_PRESS) {
        static bool cursorVisible = false;
        cursorVisible = !cursorVisible;

        glfwSetInputMode(
            window,
            GLFW_CURSOR,
            cursorVisible ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED
        );
    }

    
    if (key == GLFW_KEY_T && action == GLFW_PRESS) {
        gRuinsActive = !gRuinsActive;
        gWorldBlendTarget = gRuinsActive ? 1.0f : 0.0f;
        gJumpFlash = 1.0f;   
    }
}


static void InitRain(const glm::vec3& camPos) {
    gRain.clear();
    gRain.resize(RAIN_COUNT);

    for (int i = 0; i < RAIN_COUNT; ++i) {
        float x = camPos.x + (rand01(rng) - 0.5f) * 400.0f;
        float z = camPos.z + (rand01(rng) - 0.5f) * 400.0f;
        float y = camPos.y + rand01(rng) * 120.0f + 40.0f;  

        gRain[i].pos = glm::vec3(x, y, z);
        gRain[i].speed = 25.0f + rand01(rng) * 15.0f;
    }

    if (gRainVAO == 0) {
        glGenVertexArrays(1, &gRainVAO);
        glGenBuffers(1, &gRainVBO);

        glBindVertexArray(gRainVAO);
        glBindBuffer(GL_ARRAY_BUFFER, gRainVBO);
        glBufferData(GL_ARRAY_BUFFER, RAIN_COUNT * sizeof(glm::vec3), nullptr, GL_DYNAMIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
        glBindVertexArray(0);
    }
}

static void UpdateRain(float dt, const glm::vec3& camPos) {
    for (int i = 0; i < RAIN_COUNT; ++i) {
        gRain[i].pos.y -= gRain[i].speed * dt;

        if (gRain[i].pos.y < camPos.y - 2.0f) {
            gRain[i].pos.y = camPos.y + 140.0f;
            gRain[i].pos.x = camPos.x + (rand01(rng) - 0.5f) * 400.0f;
            gRain[i].pos.z = camPos.z + (rand01(rng) - 0.5f) * 400.0f;
        }
    }

    glBindBuffer(GL_ARRAY_BUFFER, gRainVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, RAIN_COUNT * sizeof(glm::vec3), gRain.data());
}


int main() {
    
    if (!glfwInit()) {
        std::cerr << "Failed to init GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WIN_W, WIN_H, "OpenGLSample", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetKeyCallback(window, key_callback);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to load GLAD\n";
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    glEnable(GL_DEPTH_TEST);

    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    glEnable(GL_PROGRAM_POINT_SIZE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);

    
    std::string err;
    Shader terrainShader, skyShader, rainShader, smokeShader, treeShader;

    if (!terrainShader.LoadFromFiles("shaders/terrain.vert", "shaders/terrain.frag", err)) {
        std::cerr << err << "\n";
        return -1;
    }
    if (!skyShader.LoadFromFiles("shaders/skybox.vert", "shaders/skybox.frag", err)) {
        std::cerr << err << "\n";
        return -1;
    }
    if (!rainShader.LoadFromFiles("shaders/rain.vert", "shaders/rain.frag", err)) {
        std::cerr << err << "\n";
        return -1;
    }

    if (!smokeShader.LoadFromFiles(
        "shaders/smoke.vert",
        "shaders/smoke.frag",
        err))
    {
        std::cerr << err << "\n";
        return -1;
    }

    if (!treeShader.LoadFromFiles(
        "shaders/tree.vert",
        "shaders/tree.frag",
        err))
    {
        std::cerr << err << "\n";
        return -1;
    }

    
    Terrain terrain;
    terrain.GenerateFromHeightmap(
        "assets/heightmap/volcano_heightmap.png",
        140.0f
    );
    std::cout << "Volcano heightmap loaded!" << std::endl;
    terrain.texture =
        Terrain::LoadTexture("textures/grass.jpg");
    gAliveTreeTex = Terrain::LoadTexture("textures/tree_alive.png");
    gDeadTreeTex = Terrain::LoadTexture("textures/tree_dead.png");

    GLuint terrainTextureB =
        Terrain::LoadTexture("textures/ash_ground.jpg");

   

    
    Skybox skyPast;
    Skybox skyRuins;

    skyPast.LoadCubemap({
    "skybox/day/right.png",
    "skybox/day/left.png",
    "skybox/day/top.png",
    "skybox/day/bottom.png",
    "skybox/day/front.png",
    "skybox/day/back.png"
        });

    skyRuins.LoadCubemap({
        "skybox/ruins/right.jpg",
        "skybox/ruins/left.jpg",
        "skybox/ruins/top.jpg",
        "skybox/ruins/bottom.jpg",
        "skybox/ruins/front.jpg",
        "skybox/ruins/back.jpg"
        });

    std::cout << "Past cubemap ID: " << skyPast.cubemapTex << std::endl;
    std::cout << "Ruins cubemap ID: " << skyRuins.cubemapTex << std::endl;

    if (skyRuins.cubemapTex == 0)
    {
        std::cout << "ERROR: Ruins cubemap failed to load!\n";
    }
    else
    {
        std::cout << "Ruins cubemap loaded successfully.\n";
    }

    
    glm::mat4 proj = glm::perspective(
        glm::radians(45.0f),
        float(WIN_W) / float(WIN_H),
        0.1f,
        1000.0f
    );

   
    glm::vec3 initialCamPos = gCamera.GetPosition();
    InitRain(initialCamPos);

    float craterX = 20.0f;
    float craterZ = -10.0f;

    float treeVertices[] = {
    -0.5f, 0.0f, 0.0f, 0,0,1, 0,0,
     0.5f, 0.0f, 0.0f, 0,0,1, 1,0,
    -0.5f, 1.5f, 0.0f, 0,0,1, 0,1,

     0.5f, 0.0f, 0.0f, 0,0,1, 1,0,
     0.5f, 1.5f, 0.0f, 0,0,1, 1,1,
    -0.5f, 1.5f, 0.0f, 0,0,1, 0,1
    };

    const int TREE_COUNT = 2200;

    for (int i = 0; i < TREE_COUNT; ++i)
    {
        float x = (rand01(rng) - 0.5f) * 900.0f;
        float z = (rand01(rng) - 0.5f) * 900.0f;

        float clusterChance = rand01(rng);

        if (clusterChance < 0.45f)
        {
            
            x += (rand01(rng) - 0.5f) * 120.0f;
            z += (rand01(rng) - 0.5f) * 120.0f;
        }
        else if (clusterChance < 0.70f)
        {
            
            x += (rand01(rng) - 0.5f) * 60.0f;
            z += (rand01(rng) - 0.5f) * 60.0f;
        }
        

        float distFromCrater =
            glm::distance(
                glm::vec2(x, z),
                glm::vec2(craterX, craterZ)
            );

        float safeRadius = 280.0f;

        if (distFromCrater < safeRadius)
        {
            i--;
            continue;
        }

        Tree t;

        float terrainY =
            terrain.GetHeightAt(x, z);

        t.pos = glm::vec3(x, terrainY, z);

        float outerFactor =
            glm::smoothstep(
                320.0f,
                420.0f,
                distFromCrater
            );

        t.scale =
            6.0f +
            rand01(rng) * 24.0f;

        t.dead = false;

        gTrees.push_back(t);
    }

    gSmoke.resize(SMOKE_COUNT);

    gAsh.resize(ASH_COUNT);

    gEmbers.resize(EMBER_COUNT);

    for (int i = 0; i < EMBER_COUNT; ++i)
    {
        gEmbers[i].pos = glm::vec3(
            craterX + (rand01(rng) - 0.5f) * 10.0f,
            20.0f,
            craterZ + (rand01(rng) - 0.5f) * 10.0f
        );

        gEmbers[i].vel = glm::vec3(
            (rand01(rng) - 0.5f) * 2.0f,
            6.0f + rand01(rng) * 5.0f,
            (rand01(rng) - 0.5f) * 2.0f
        );

        gEmbers[i].life =
            rand01(rng) * 3.0f;
    }

    for (int i = 0; i < ASH_COUNT; ++i)
    {
        gAsh[i].pos = glm::vec3(
            craterX + (rand01(rng) - 0.5f) * 180.0f,
            20.0f + rand01(rng) * 120.0f,
            craterZ + (rand01(rng) - 0.5f) * 180.0f
        );

        gAsh[i].speed =
            2.0f + rand01(rng) * 3.0f;
    }

    for (int i = 0; i < SMOKE_COUNT; ++i)
    {
        gSmoke[i].pos = glm::vec3(
            craterX + (rand01(rng) - 0.5f) * 45.0f,
            18.0f + rand01(rng) * 6.0f,
            craterZ + (rand01(rng) - 0.5f) * 45.0f
        );

        gSmoke[i].speed =
            7.0f + rand01(rng) * 4.0f;
    }



    glGenVertexArrays(1, &gSmokeVAO);
    glGenBuffers(1, &gSmokeVBO);

    glBindVertexArray(gSmokeVAO);

    glBindBuffer(GL_ARRAY_BUFFER, gSmokeVBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        SMOKE_COUNT * sizeof(glm::vec3),
        nullptr,
        GL_DYNAMIC_DRAW
    );

    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(glm::vec3),
        (void*)0
    );

    glBindVertexArray(0);

    glGenVertexArrays(1, &gAshVAO);
    glGenBuffers(1, &gAshVBO);

    glBindVertexArray(gAshVAO);

    glBindBuffer(GL_ARRAY_BUFFER, gAshVBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        ASH_COUNT * sizeof(glm::vec3),
        nullptr,
        GL_DYNAMIC_DRAW
    );

    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(glm::vec3),
        (void*)0
    );

    glBindVertexArray(0);

    glGenVertexArrays(1, &gEmberVAO);
    glGenBuffers(1, &gEmberVBO);

    glBindVertexArray(gEmberVAO);

    glBindBuffer(GL_ARRAY_BUFFER, gEmberVBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        EMBER_COUNT * sizeof(glm::vec3),
        nullptr,
        GL_DYNAMIC_DRAW
    );

    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(glm::vec3),
        (void*)0
    );

    glBindVertexArray(0);

    glGenVertexArrays(1, &gTreeVAO);
    glGenBuffers(1, &gTreeVBO);

    glBindVertexArray(gTreeVAO);

    glBindBuffer(GL_ARRAY_BUFFER, gTreeVBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(treeVertices),
        treeVertices,
        GL_STATIC_DRAW
    );

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(
        2,
        2,
        GL_FLOAT,
        GL_FALSE,
        8 * sizeof(float),
        (void*)(6 * sizeof(float))
    );

    std::vector<glm::mat4> treeMatrices;

    for (auto& t : gTrees)
    {
        glm::mat4 m(1.0f);

        m = glm::translate(
            m,
            t.pos
        );

        m = glm::scale(m, glm::vec3(t.scale));

        treeMatrices.push_back(m);
    }

    glGenBuffers(1, &gTreeInstanceVBO);
    glBindVertexArray(gTreeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, gTreeInstanceVBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        treeMatrices.size() * sizeof(glm::mat4),
        treeMatrices.data(),
        GL_STATIC_DRAW
    );

    for (int i = 0; i < 4; i++)
    {
        glEnableVertexAttribArray(3 + i);
        glVertexAttribPointer(
            3 + i,
            4,
            GL_FLOAT,
            GL_FALSE,
            sizeof(glm::mat4),
            (void*)(sizeof(glm::vec4) * i)
        );
        glVertexAttribDivisor(3 + i, 1);
    }

    glBindVertexArray(0);

    glBindVertexArray(0);

    
    double last = glfwGetTime();

    
    while (!glfwWindowShouldClose(window)) {
        double now = glfwGetTime();
        float  dt = float(now - last);
        last = now;

       
        gTimeOfDay += dt * gDaySpeed;
        if (gTimeOfDay > 24.0f) gTimeOfDay -= 24.0f;

        float nightFactor = 0.0f;

        
        if (gTimeOfDay >= 18.0f || gTimeOfDay <= 6.0f) {
            if (gTimeOfDay >= 18.0f)
                nightFactor = (gTimeOfDay - 18.0f) / 6.0f;
            else
                nightFactor = 1.0f - (gTimeOfDay / 6.0f);
        }
        nightFactor = glm::clamp(nightFactor, 0.0f, 1.0f);

        
        float angle = gTimeOfDay / 24.0f * 6.283185f;

        gLavaPulse = (sinf((float)glfwGetTime() * 2.0f) + 1.0f) * 0.5f;

        gLightDir = glm::normalize(glm::vec3(cos(angle), sin(angle), 0.2f));

        
        glm::vec3 normalFog = glm::mix(gDayFog, gNightFog, nightFactor);
        glm::vec3 ruinsFog = glm::vec3(0.07f, 0.03f, 0.025f);

        glm::vec3 fogColour = glm::mix(
            normalFog,
            ruinsFog,
            gWorldBlend
        );

        glm::vec3 normalLight =
            glm::mix(gDayLight, gNightLight, nightFactor);

        glm::vec3 ruinsLight =
            glm::vec3(0.75f, 0.55f, 0.45f);

        glm::vec3 lightCol =
            glm::mix(normalLight, ruinsLight, gWorldBlend);

        glm::vec3 dayTint = glm::mix(gDayTint, gNightTint, nightFactor);

        
        if (gWorldBlend < gWorldBlendTarget) {
            gWorldBlend += gWorldBlendSpeed * dt;
            if (gWorldBlend > gWorldBlendTarget) gWorldBlend = gWorldBlendTarget;
        }
        else if (gWorldBlend > gWorldBlendTarget) {
            gWorldBlend -= gWorldBlendSpeed * dt;
            if (gWorldBlend < gWorldBlendTarget) gWorldBlend = gWorldBlendTarget;
        }

        
        if (gJumpFlash > 0.0f) {
            gJumpFlash -= dt * 2.5f;
            if (gJumpFlash < 0.0f) gJumpFlash = 0.0f;
        }

        
        glm::vec3 ruinsTint = glm::vec3(0.95f, 0.92f, 0.90f);
        glm::vec3 finalTint = glm::mix(dayTint, ruinsTint, gWorldBlend);

        
        bool w = glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS;
        bool s = glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS;
        bool a = glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS;
        bool d = glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS;

        gCamera.ProcessKeyboard(w, s, a, d, dt);
        gCamera.Update(dt);

        glm::vec3 camPos = gCamera.GetPosition();

        float groundY =
            terrain.GetHeightAt(
                camPos.x,
                camPos.z
            );

        if (camPos.y < groundY + 10.0f)
        {
            camPos.y = groundY + 10.0f;
            gCamera.SetPosition(camPos);
        }

        glm::mat4 view = gCamera.GetViewMatrix();


        UpdateRain(dt, camPos);

        for (int i = 0; i < SMOKE_COUNT; ++i)
        {
            gSmoke[i].pos.y +=
                gSmoke[i].speed * dt;

            gSmoke[i].pos.x +=
                sin(glfwGetTime() + i) * dt * 0.8f;

            gSmoke[i].pos.z +=
                cos(glfwGetTime() + i) * dt * 0.6f;

            if (gSmoke[i].pos.y > 220.0f)
            {
                gSmoke[i].pos.x =
                    craterX + (rand01(rng) - 0.5f) * 18.0f;

                gSmoke[i].pos.z =
                    craterZ + (rand01(rng) - 0.5f) * 18.0f;

                gSmoke[i].pos.y =
                    45.0f;
            }
        }

        

        for (int i = 0; i < ASH_COUNT; ++i)
        {
            gAsh[i].pos.y +=
                gAsh[i].speed * dt * 0.35f;

            gAsh[i].pos.x +=
                sin(glfwGetTime() * 0.3f + i) * dt * 1.2f;

            gAsh[i].pos.z +=
                cos(glfwGetTime() * 0.25f + i) * dt * 1.0f;

            if (gAsh[i].pos.y > 160.0f)
            {
                gAsh[i].pos.x =
                    craterX + (rand01(rng) - 0.5f) * 180.0f;

                gAsh[i].pos.z =
                    craterZ + (rand01(rng) - 0.5f) * 180.0f;

                gAsh[i].pos.y =
                    25.0f;
            }
        }

        

        for (int i = 0; i < EMBER_COUNT; ++i)
        {
            gEmbers[i].life -= dt;

            gEmbers[i].pos +=
                gEmbers[i].vel * dt;

            gEmbers[i].vel.y -=
                4.0f * dt;

            if (gEmbers[i].life <= 0.0f ||
                gEmbers[i].pos.y < 18.0f)
            {
                gEmbers[i].pos = glm::vec3(
                    craterX + (rand01(rng) - 0.5f) * 10.0f,
                    20.0f,
                    craterZ + (rand01(rng) - 0.5f) * 10.0f
                );

                gEmbers[i].vel = glm::vec3(
                    (rand01(rng) - 0.5f) * 2.0f,
                    6.0f + rand01(rng) * 5.0f,
                    (rand01(rng) - 0.5f) * 2.0f
                );

                gEmbers[i].life =
                    1.0f + rand01(rng) * 2.0f;
            }
        }

        std::vector<glm::vec3> smokePos;

        std::vector<glm::vec3> ashPos;

        std::vector<glm::vec3> emberPos;

        for (auto& a : gAsh)
        {
            ashPos.push_back(
                glm::vec3(
                    a.pos.x,
                    a.pos.y,
                    a.pos.z
                )
            );
        }

        for (auto& e : gEmbers)
        {
            emberPos.push_back(
                glm::vec3(
                    e.pos.x,
                    e.pos.y,
                    e.pos.z
                )
            );
        }

        glBindBuffer(GL_ARRAY_BUFFER, gEmberVBO);

        glBufferSubData(
            GL_ARRAY_BUFFER,
            0,
            EMBER_COUNT * sizeof(glm::vec3),
            emberPos.data()
        );

        glBindBuffer(GL_ARRAY_BUFFER, gAshVBO);

        glBufferSubData(
            GL_ARRAY_BUFFER,
            0,
            ASH_COUNT * sizeof(glm::vec3),
            ashPos.data()
        );

        for (auto& s : gSmoke)
        {
            smokePos.push_back(
                glm::vec3(
                    s.pos.x,
                    s.pos.y,
                    s.pos.z
                )
            );
        }

        glBindBuffer(GL_ARRAY_BUFFER, gSmokeVBO);

        glBufferSubData(
            GL_ARRAY_BUFFER,
            0,
            SMOKE_COUNT * sizeof(glm::vec3),
            smokePos.data()
        );

        
        gLightningTimer += dt;
        if (gLightning <= 0.0f && gLightningTimer > gNextLightningIn) {
            if (rand01(rng) < 0.15f) {
                gLightning = 1.0f;
                gLightningTimer = 0.0f;
                gNextLightningIn = 3.0f + rand01(rng) * 7.0f; 
            }
        }
        if (gLightning > 0.0f) {
            gLightning -= dt * 1.2f;
            if (gLightning < 0.0f) gLightning = 0.0f;
        }

        
        glClearColor(fogColour.r, fogColour.g, fogColour.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        
        glDepthMask(GL_FALSE);

        glDepthFunc(GL_LEQUAL);

        skyShader.Use();

        glm::mat4 skyView =
            glm::mat4(glm::mat3(view));

        skyShader.SetMat4(
            "uView",
            glm::value_ptr(skyView)
        );

        skyShader.SetMat4(
            "uProj",
            glm::value_ptr(proj)
        );

        skyShader.SetInt("skybox", 0);

        skyShader.SetFloat(
            "uWorldBlend",
            gWorldBlend
        );

        skyShader.SetFloat(
            "uJumpFlash",
            gJumpFlash
        );

        glActiveTexture(GL_TEXTURE0);

        glBindTexture(
            GL_TEXTURE_CUBE_MAP,
            gRuinsActive ? skyRuins.cubemapTex : skyPast.cubemapTex
        );

        glDisable(GL_CULL_FACE);

        if (gRuinsActive)
            skyRuins.Draw();
        else
            skyPast.Draw();

        glEnable(GL_CULL_FACE);

        glDepthMask(GL_TRUE);

        glDepthFunc(GL_LESS);

        
        terrainShader.Use();
        terrainShader.SetMat4("uView", glm::value_ptr(view));
        terrainShader.SetMat4("uProj", glm::value_ptr(proj));

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f));
        terrainShader.SetMat4("uModel", glm::value_ptr(model));

        
        terrainShader.SetInt("uTexA", 0);
        terrainShader.SetInt("uTexB", 1);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, terrain.texture);   

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, terrainTextureB);   

        terrainShader.SetVec3("uLightDir", gLightDir);
        terrainShader.SetVec3("uLightColour", lightCol);
        terrainShader.SetVec3("uAmbientColour", gAmbient);

        terrainShader.SetVec3("uFogColour", fogColour);
        terrainShader.SetVec3("uTint", finalTint);
        terrainShader.SetVec3("uCameraPos", camPos);

        terrainShader.SetFloat("uFogNear", gFogNear);
        terrainShader.SetFloat("uFogFar", gFogFar);
        terrainShader.SetFloat("uLightning", gLightning);
        terrainShader.SetFloat("uWorldBlend", gWorldBlend);
        terrainShader.SetFloat("uJumpFlash", gJumpFlash);
        
        float lavaStrength =
            glm::mix(
                0.015f,
                gLavaPulse * 1.4f,
                gWorldBlend
            );

        terrainShader.SetFloat(
            "uLavaPulse",
            lavaStrength
        );

        terrainShader.SetVec3(
            "uCraterPos",
            glm::vec3(20.0f, 0.0f, -10.0f)
        );

        terrainShader.SetFloat(
            "uConeRadius",
            220.0f
        );

        terrainShader.SetFloat(
            "uConeHeight",
            50.0f
        );

        terrainShader.SetFloat(
            "uCraterDepth",
            14.0f
        );

        float craterRadius =
            glm::mix(
                20.0f,
                75.0f,
                gWorldBlend
            );

        terrainShader.SetFloat(
            "uCraterGlowRadius",
            craterRadius
        );

        terrainShader.SetFloat(
            "uTime",
            (float)glfwGetTime()
        );

        terrain.Draw();
        treeShader.Use();

        treeShader.SetMat4("uView", glm::value_ptr(view));
        treeShader.SetMat4("uProj", glm::value_ptr(proj));

        treeShader.SetVec3("lightPos", glm::vec3(50, 80, 20));
        treeShader.SetVec3("lightColor", lightCol);
        treeShader.SetVec3("ambientColor", gAmbient);
        treeShader.SetVec3("viewPos", camPos);

        glActiveTexture(GL_TEXTURE0);

        if (gRuinsActive)
            glBindTexture(GL_TEXTURE_2D, gDeadTreeTex);
        else
            glBindTexture(GL_TEXTURE_2D, gAliveTreeTex);

        treeShader.SetInt("uTex", 0);

        glBindVertexArray(gTreeVAO);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glDrawArraysInstanced(
            GL_TRIANGLES,
            0,
            6,
            (GLsizei)gTrees.size()
        );

        glBindVertexArray(0);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);

                
        rainShader.Use();
        float rainParticleSize = 10.0f;  
        glUniform1f(glGetUniformLocation(rainShader.ID, "uParticleSize"), rainParticleSize);
        rainShader.SetMat4("uView", glm::value_ptr(view));
        rainShader.SetMat4("uProj", glm::value_ptr(proj));
        rainShader.SetFloat("uJumpFlash", gJumpFlash);   
        glBindVertexArray(gRainVAO);
        
        if (!gRuinsActive)
        {
            glDrawArrays(GL_POINTS, 0, RAIN_COUNT);
        }

        glBindVertexArray(0);

        
        glDepthMask(GL_FALSE);
        smokeShader.Use();

        smokeShader.SetMat4(
            "uView",
            glm::value_ptr(view)
        );

        smokeShader.SetMat4(
            "uProj",
            glm::value_ptr(proj)
        );

        glBindVertexArray(gSmokeVAO);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        int smokeCount =
            (int)glm::mix(
                20.0f,
                (float)SMOKE_COUNT,
                gWorldBlend
            );

        glDrawArrays(
            GL_POINTS,
            0,
            smokeCount
        );

        glBindVertexArray(0);
        glDepthMask(GL_TRUE);

        

        glDepthMask(GL_FALSE);

        smokeShader.Use();

        smokeShader.SetMat4(
            "uView",
            glm::value_ptr(view)
        );

        smokeShader.SetMat4(
            "uProj",
            glm::value_ptr(proj)
        );

        glBindVertexArray(gAshVAO);

        glEnable(GL_BLEND);

        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        if (gWorldBlend > 0.2f)
        {
            glDrawArrays(
                GL_POINTS,
                0,
                (int)(ASH_COUNT * gWorldBlend)
            );
        }

        glBindVertexArray(0);

        glDepthMask(GL_TRUE);

        

        glDepthMask(GL_FALSE);

        rainShader.Use();

        glUniform1f(
            glGetUniformLocation(
                rainShader.ID,
                "uParticleSize"
            ),
            9.0f
        );

        rainShader.SetMat4(
            "uView",
            glm::value_ptr(view)
        );

        rainShader.SetMat4(
            "uProj",
            glm::value_ptr(proj)
        );  

        glBindVertexArray(gEmberVAO);

        if (gWorldBlend > 0.3f)
        {
            glDrawArrays(
                GL_POINTS,
                0,
                (int)(EMBER_COUNT * gWorldBlend)
            );
        }

        glBindVertexArray(0);

        glDepthMask(GL_TRUE);

       

        
        glfwSwapBuffers(window);
        glfwPollEvents();

    }

    glfwTerminate();
    return 0;
}


