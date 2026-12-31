#pragma once
#include <glm/glm.hpp>
#include "core/Shader.h"
#include "core/Mesh.h"

namespace KrustyKrab {
    void draw(Shader &shader,
              const Mesh &cube,
              const Mesh &cyl,
              glm::vec3 origin = glm::vec3(0.0f, 0.0f, 0.0f));
}