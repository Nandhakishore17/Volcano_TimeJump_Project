#include "Terrain.h"
#include <iostream>
#include <cmath>
#include <glm/gtc/type_ptr.hpp>
#include "stb_image.h"

Terrain::Terrain() = default;

Terrain::~Terrain()
{
    Destroy();
}

void Terrain::Destroy()
{
    if (mEBO) { glDeleteBuffers(1, &mEBO); mEBO = 0; }
    if (mVBO) { glDeleteBuffers(1, &mVBO); mVBO = 0; }
    if (mVAO) { glDeleteVertexArrays(1, &mVAO); mVAO = 0; }
}


void Terrain::GenerateFromHeightmap(const std::string& heightmapPath, float maxHeight)
{
    Destroy(); 

    int width = 0, height = 0, channels = 0;

   
    stbi_set_flip_vertically_on_load(true); 

    unsigned char* data = stbi_load(heightmapPath.c_str(), &width, &height, &channels, 1);
    if (!data)
    {
        std::cerr << "Failed to load heightmap: " << heightmapPath << "\n";
        return;
    }

    std::vector<Vertex> verts(width * height);

    mWidth = width;
    mHeight = height;

    std::vector<unsigned int> indices;

    auto sampleHeight = [&](int x, int y) -> float
        {
            x = std::max(0, std::min(width - 1, x));
            y = std::max(0, std::min(height - 1, y));
            unsigned char v = data[y * width + x];
            return static_cast<float>(v) / 255.0f * maxHeight; 
        };

    const float halfW = (width - 1) * 0.5f;
    const float halfH = (height - 1) * 0.5f;

    
    for (int z = 0; z < height; ++z)
    {
        for (int x = 0; x < width; ++x)
        {
            int idx = z * width + x;

            float heightVal = sampleHeight(x, z);
            verts[idx].pos = glm::vec3(x - halfW, heightVal, z - halfH);

            
            float u = static_cast<float>(x) / (width - 1);
            float v = static_cast<float>(z) / (height - 1);
            verts[idx].texCoord = glm::vec2(u, v);

            verts[idx].normal = glm::vec3(0.0f, 1.0f, 0.0f); 
        }
    }

    
    for (int z = 0; z < height - 1; ++z)
    {
        for (int x = 0; x < width - 1; ++x)
        {
            int i0 = z * width + x;
            int i1 = z * width + (x + 1);
            int i2 = (z + 1) * width + x;
            int i3 = (z + 1) * width + (x + 1);

            indices.push_back(i0);
            indices.push_back(i2);
            indices.push_back(i1);

            indices.push_back(i1);
            indices.push_back(i2);
            indices.push_back(i3);
        }
    }

    
    for (auto& v : verts)
        v.normal = glm::vec3(0.0f);

    for (size_t i = 0; i + 2 < indices.size(); i += 3)
    {
        unsigned int i0 = indices[i + 0];
        unsigned int i1 = indices[i + 1];
        unsigned int i2 = indices[i + 2];

        glm::vec3 p0 = verts[i0].pos;
        glm::vec3 p1 = verts[i1].pos;
        glm::vec3 p2 = verts[i2].pos;

        glm::vec3 e1 = p1 - p0;
        glm::vec3 e2 = p2 - p0;
        glm::vec3 n = glm::normalize(glm::cross(e1, e2));

        verts[i0].normal += n;
        verts[i1].normal += n;
        verts[i2].normal += n;
    }

    for (auto& v : verts)
    {
        if (glm::dot(v.normal, v.normal) > 0.00001f)
            v.normal = glm::normalize(v.normal);
        else
            v.normal = glm::vec3(0.0f, 1.0f, 0.0f); 
    }

    stbi_image_free(data);

    mVertices = verts;

    BuildGLResources(verts, indices);
}


void Terrain::BuildGLResources(const std::vector<Vertex>& verts, const std::vector<unsigned int>& indices)
{
    Destroy();

    mIndexCount = static_cast<GLsizei>(indices.size());

    glGenVertexArrays(1, &mVAO);
    glGenBuffers(1, &mVBO);
    glGenBuffers(1, &mEBO);

    glBindVertexArray(mVAO);

    glBindBuffer(GL_ARRAY_BUFFER, mVBO);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(verts.size() * sizeof(Vertex)), verts.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLsizeiptr>(indices.size() * sizeof(unsigned int)), indices.data(), GL_STATIC_DRAW);

    
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, pos));

    
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));

    
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));

    glBindVertexArray(0);
}

void Terrain::Draw() const
{
    if (!mVAO || mIndexCount == 0)
        return;

    glBindVertexArray(mVAO);
    glDrawElements(GL_TRIANGLES, mIndexCount, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

 
GLuint Terrain::LoadTexture(const std::string& path)
{
    int w = 0, h = 0, comp = 0;

    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(path.c_str(), &w, &h, &comp, STBI_rgb_alpha);
    if (!data)
    {
        std::cerr << "Failed to load texture: " << path << "\n";
        return 0;
    }

    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glBindTexture(GL_TEXTURE_2D, 0);
    stbi_image_free(data);

    return tex;
}

float Terrain::GetVolcanoHeight(float x, float z)
{
    glm::vec2 crater(20.0f, -10.0f);

    float dist =
        glm::distance(
            glm::vec2(x, z),
            crater
        );

    float cone =
        1.0f -
        glm::smoothstep(
            40.0f,
            220.0f,
            dist
        );

    cone = pow(cone, 2.4f);

    float coneLift =
        cone * 50.0f *
        (0.25f + cone * 0.45f);

    float craterCut =
        (1.0f -
            glm::smoothstep(
                0.0f,
                70.0f,
                dist
            )) * 14.0f;

    return coneLift - craterCut;
}

float Terrain::GetHeightAt(float x, float z) const
{
    if (mVertices.empty())
        return 0.0f;

    float halfW = (mWidth - 1) * 0.5f;
    float halfH = (mHeight - 1) * 0.5f;

    int ix = int(x + halfW);
    int iz = int(z + halfH);

    ix = glm::clamp(ix, 0, mWidth - 1);
    iz = glm::clamp(iz, 0, mHeight - 1);

    int idx = iz * mWidth + ix;

    float baseHeight =
        mVertices[idx].pos.y;

    glm::vec2 craterCenter(20.0f, -10.0f);

    float dist =
        glm::distance(
            glm::vec2(x, z),
            craterCenter
        );

    float cone =
        1.0f -
        glm::smoothstep(
            40.0f,
            220.0f,
            dist
        );

    cone = pow(cone, 2.4f);

    float coneLift =
        cone * 50.0f *
        (0.25f + cone * 0.45f);

    float craterMask =
        1.0f -
        glm::smoothstep(
            0.0f,
            70.0f,
            dist
        );

    float craterCut =
        craterMask * 14.0f;

    return baseHeight + coneLift - craterCut;
}


