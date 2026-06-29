#include "Shader.h"
#include <glad/glad.h>
#include <fstream>
#include <sstream>
#include <iostream>
#include <glm/gtc/type_ptr.hpp>


static std::string ReadFile(const std::string& path, bool& ok) {
    ok = false;
    std::ifstream in(path);
    std::cout << "Reading shader file from: " << path << std::endl;

    if (!in.is_open()) {
        return {};
    }
    std::stringstream ss;
    ss << in.rdbuf();
    ok = true;
    return ss.str();

}


static GLuint CompileShader(GLenum type, const std::string& src, std::string& err) {
    GLuint shader = glCreateShader(type);
    const char* code = src.c_str();
    glShaderSource(shader, 1, &code, nullptr);
    glCompileShader(shader);

    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        GLint len = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
        std::string log(len > 0 ? len : 1, ' ');
        glGetShaderInfoLog(shader, len, nullptr, log.data());
        err = log;
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}


Shader::Shader() : ID(0) {}

Shader::~Shader() {
    if (ID != 0) {
        glDeleteProgram(ID);
        ID = 0;
    }
}



bool Shader::LoadFromFiles(const std::string& vertPath,
    const std::string& fragPath,
    std::string& outError)
{
    std::cout << "[DEBUG] LoadFromFiles() received vertPath = " << vertPath << std::endl;
    std::cout << "[DEBUG] LoadFromFiles() received fragPath = " << fragPath << std::endl;

    outError.clear();
    bool ok = false;

    std::string vsrc = ReadFile(vertPath, ok);
    if (!ok) {
        outError = "Failed to load vertex shader file: " + vertPath;
        return false;
    }

    std::string fsrc = ReadFile(fragPath, ok);
    if (!ok) {
        outError = "Failed to load fragment shader file: " + fragPath;
        return false;
    }

    std::string err;
    GLuint vs = CompileShader(GL_VERTEX_SHADER, vsrc, err);
    if (!vs) {
        outError = "Vertex shader compile error:\n" + err;
        return false;
    }

    GLuint fs = CompileShader(GL_FRAGMENT_SHADER, fsrc, err);
    if (!fs) {
        outError = "Fragment shader compile error:\n" + err;
        glDeleteShader(vs);
        return false;
    }

    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);

    GLint success = 0;
    glGetProgramiv(prog, GL_LINK_STATUS, &success);
    if (!success) {
        GLint len = 0;
        glGetProgramiv(prog, GL_INFO_LOG_LENGTH, &len);
        std::string log(len > 0 ? len : 1, ' ');
        glGetProgramInfoLog(prog, len, nullptr, log.data());
        outError = "Shader link error:\n" + log;

        glDeleteShader(vs);
        glDeleteShader(fs);
        glDeleteProgram(prog);
        return false;
    }

    glDetachShader(prog, vs);
    glDetachShader(prog, fs);
    glDeleteShader(vs);
    glDeleteShader(fs);

    ID = prog;
    return true;
}


void Shader::Use() const {
    glUseProgram(ID);
}


void Shader::SetBool(const std::string& name, bool value) {
    glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value);
}

void Shader::SetInt(const std::string& name, int value) {
    glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::SetFloat(const std::string& name, float value) {
    glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
}


void Shader::SetVec2(const std::string& name, const glm::vec2& v) {
    glUniform2fv(glGetUniformLocation(ID, name.c_str()), 1, &v[0]);
}

void Shader::SetVec3(const std::string& name, const glm::vec3& v) {
    glUniform3fv(glGetUniformLocation(ID, name.c_str()), 1, &v[0]);
}

void Shader::SetVec4(const std::string& name, const glm::vec4& v) {
    glUniform4fv(glGetUniformLocation(ID, name.c_str()), 1, &v[0]);
}


void Shader::SetMat3(const std::string& name, const glm::mat3& mat) {
    glUniformMatrix3fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, glm::value_ptr(mat));
}

void Shader::SetMat4(const std::string& name, const glm::mat4& mat) {
    glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, glm::value_ptr(mat));
}

void Shader::SetMat4(const std::string& name, const float* ptr) {
    glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, ptr);
}
