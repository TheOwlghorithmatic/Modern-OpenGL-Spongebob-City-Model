#pragma once

#include <glm/glm.hpp>

class Shader;
class Mesh;

namespace BoatLot {
    void draw(Shader &shader, const Mesh &cube, const Mesh &cyl, glm::vec3 origin,
              float time = 0.0f);
}