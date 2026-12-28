#pragma once
#include <vector>
#include "core/Mesh.h"

namespace Primitives {
    std::vector<Vertex> makeCube();
    std::vector<Vertex> makeCylinder(int segments = 24);
    std::vector<Vertex> makeSphere(int sectors = 24, int stacks = 16);
    std::vector<Vertex> makeCone(int segments = 24);
}