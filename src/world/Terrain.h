#pragma once
#include <vector>
#include "core/Mesh.h"

namespace Terrain {
    constexpr float HALF_SIZE = 90.0f;
    float heightAt(float x, float z);
    std::vector<Vertex> makeGround(int cells = 200);
    std::vector<Vertex> makeWater(float level, int cells = 80);
}