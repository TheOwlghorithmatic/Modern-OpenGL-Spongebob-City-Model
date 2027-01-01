#pragma once

#include <glm/glm.hpp>

class Shader;
class Mesh;

namespace GloveWorld {
    void draw(Shader &shader, const Mesh &cube, const Mesh &cyl, const Mesh &sphere,
              glm::vec3 origin, float time = 0.0f);
}