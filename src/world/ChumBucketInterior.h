#pragma once

#include <glm/glm.hpp>
#include "core/Shader.h"

struct Shapes;

class ChumBucketInterior {
public:
    float scale = 0.55f;
    float screenPulse = 0.0f;

    void draw(const Shader& sh, const Shapes& s, glm::vec3 basePos) const;
};