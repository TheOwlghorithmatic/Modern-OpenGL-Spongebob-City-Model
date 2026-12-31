#include "Shader.h"
#include <glad/glad.h>
#include <fstream>
#include <sstream>
#include <iostream>

static std::string readFile(const char* path) {
    std::ifstream file(path, std::ios::in | std::ios::binary);
    if (!file.is_open()) {
        std::cout << "Failed to open shader file: " << path << "\n";
        return "";
    }
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

static unsigned int compileOne(unsigned int type, const char* src, const char* path) {
    unsigned int s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    int ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(s, 1024, nullptr, log);
        std::cout << "Shader error (" << path << "): " << log << "\n";
    }
    return s;
}

Shader::Shader(const char* vertPath, const char* fragPath) {
    std::string vCode = readFile(vertPath);
    std::string fCode = readFile(fragPath);
    unsigned int v = compileOne(GL_VERTEX_SHADER, vCode.c_str(), vertPath);
    unsigned int f = compileOne(GL_FRAGMENT_SHADER, fCode.c_str(), fragPath);
    ID = glCreateProgram();
    glAttachShader(ID, v);
    glAttachShader(ID, f);
    glLinkProgram(ID);
    glDeleteShader(v);
    glDeleteShader(f);
}

void Shader::use() const { glUseProgram(ID); }

void Shader::setMat4(const char* name, const glm::mat4& m) const {
    glUniformMatrix4fv(glGetUniformLocation(ID, name), 1, GL_FALSE, &m[0][0]);
}

void Shader::setVec3(const char* name, const glm::vec3& v) const {
    glUniform3fv(glGetUniformLocation(ID, name), 1, &v[0]);
}

void Shader::setFloat(const char* name, float v) const {
    glUniform1f(glGetUniformLocation(ID, name), v);
}

void Shader::setInt(const char* name, int v) const {
    glUniform1i(glGetUniformLocation(ID, name), v);
}