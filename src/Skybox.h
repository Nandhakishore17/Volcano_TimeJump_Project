#pragma once
#include <glad/glad.h>
#include <vector>
#include <string>

class Skybox {
public:
    GLuint VAO = 0, VBO = 0;
    GLuint cubemapTex = 0;
    Skybox() = default;
    ~Skybox();
    bool LoadCubemap(const std::vector<std::string>& faces);
    void Draw() const;
};
