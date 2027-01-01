#pragma once
#include <glm/glm.hpp>
#include "core/Shader.h"
#include "core/Mesh.h"

class Shader;
class Mesh;

namespace KrustyKrab {
    void draw(Shader &shader, const Mesh &cube, const Mesh &cyl, glm::vec3 origin = glm::vec3(0.0f, 0.0f, 0.0f),
              float doorOpen = 0.0f);
    void drawGlass(Shader &shader, const Mesh &cube,
               glm::vec3 origin = glm::vec3(0.0f, 0.0f, 0.0f),
               float doorOpen = 0.0f);
}