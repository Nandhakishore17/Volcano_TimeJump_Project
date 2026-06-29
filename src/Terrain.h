#pragma once

#include <vector>
#include <string>

#include <glad/glad.h>
#include <glm/glm.hpp>


class Terrain
{
public:
    Terrain();
    ~Terrain();

    
    void GenerateGrid(int width, int height, float spacing);

    
    void GenerateFromHeightmap(const std::string& heightmapPath, float maxHeight);

    void Draw() const;
    void Destroy();

    float GetHeightAt(float x, float z) const;

    
    static GLuint LoadTexture(const std::string& path);

    static float GetVolcanoHeight(
        float x,
        float z
    );


    GLuint texture = 0;

private:
    struct Vertex {
        glm::vec3 pos;      
        glm::vec3 normal;   
        glm::vec2 texCoord; 
    };

    GLuint mVAO = 0;
    GLuint mVBO = 0;
    GLuint mEBO = 0;
    GLsizei mIndexCount = 0;

    std::vector<Vertex> mVertices;
    int mWidth = 0;
    int mHeight = 0;

    void BuildGLResources(const std::vector<Vertex>& verts,
        const std::vector<unsigned int>& indices);
};


