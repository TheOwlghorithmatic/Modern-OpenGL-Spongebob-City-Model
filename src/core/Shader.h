#pragma once
#include <string>
#include <glm/glm.hpp>

class Shader {
public:
    unsigned int ID = 0;
    Shader(const char* vertPath, const char* fragPath);
    void use() const;
    void setMat4(const char* name, const glm::mat4& m) const;
    void setVec3(const char* name, const glm::vec3& v) const;
    void setFloat(const char* name, float v) const;
    void setInt(const char* name, int v) const;
};
