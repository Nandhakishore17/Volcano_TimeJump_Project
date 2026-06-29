#pragma once
#include <string>
#include <glm/glm.hpp>
#include <glad/glad.h>

class Shader {
public:
    unsigned int ID;

    Shader();
    ~Shader();

    
    bool LoadFromFiles(const std::string& vertPath,
        const std::string& fragPath,
        std::string& outError);

   
    void Use() const;

   
    void SetBool(const std::string& name, bool value);
    void SetInt(const std::string& name, int value);
    void SetFloat(const std::string& name, float value);

    void SetVec2(const std::string& name, const glm::vec2& v);
    void SetVec3(const std::string& name, const glm::vec3& v);
    void SetVec4(const std::string& name, const glm::vec4& v);

    void SetMat3(const std::string& name, const glm::mat3& mat);
    void SetMat4(const std::string& name, const glm::mat4& mat);

    
    void SetMat4(const std::string& name, const float* ptr);

private:
    
    void checkCompileErrors(GLuint shader, const std::string& type);
};
