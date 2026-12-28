#pragma once
#include <vector>
#include <glm/glm.hpp>

struct Vertex {
    glm::vec3 pos;
    glm::vec3 normal;
    glm::vec2 uv;
};

class Mesh {
public:
    unsigned int VAO = 0;
    unsigned int VBO = 0;
    int vertexCount = 0;

    explicit Mesh(const std::vector<Vertex>& vertices);
    void draw() const;
};
