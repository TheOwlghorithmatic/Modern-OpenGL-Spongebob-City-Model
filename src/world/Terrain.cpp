#include "Terrain.h"
#include <glm/gtc/noise.hpp>
#include <cmath>

namespace Terrain
{

    // Centres of the four zones: neighbourhood, restaurant, recreation, harbour
    static const glm::vec2 ZONES[] = {{-40, -30}, {0, 0}, {40, -30}, {0, 40}};

    // rounded cartoon hill
    static float hill(glm::vec2 p, glm::vec2 c, float radius, float height)
    {
        return height * (1.0f - glm::smoothstep(0.0f, radius, glm::distance(p, c)));
    }

    // d = distance from the trench centre line
    static float trench(float d, float depth)
    {
        return -depth * (1.0f - glm::smoothstep(2.0f, 7.0f, d));
    }

    float heightAt(float x, float z)
    {
        glm::vec2 p(x, z);
        float h = glm::perlin(p * 0.05f) * 1.2f;

        h += hill(p, {-25, 22}, 16, 3) + hill(p, {28, 20}, 14, 2.5f) + hill(p, {-20, -58}, 18, 4) + hill(p, {22, -60}, 20, 5) + hill(p, {55, 25}, 22, 4.5f) + hill(p, {-65, -5}, 18, 4);

        // three winding trenches
        h += trench(std::fabs(z - (62.0f + std::sin(x * 0.07f) * 5.0f)), 16);
        h += trench(std::fabs(z - (-44.0f + std::sin(x * 0.12f) * 4.0f)), 9) * (1.0f - glm::smoothstep(20.0f, 30.0f, std::fabs(x)));
        h += trench(std::fabs(x - (-48.0f + std::sin(z * 0.1f) * 5.0f)), 10) * glm::smoothstep(-8.0f, 4.0f, z);

        // flatten the building areas
        for (const auto &c : ZONES)
            h *= glm::smoothstep(13.0f, 22.0f, glm::distance(p, c));

        // hills around the border
        float edge = glm::smoothstep(68.0f, 90.0f, glm::max(std::fabs(x), std::fabs(z)));
        h += edge * (5.0f + glm::perlin(p * 0.09f) * 3.0f);
        return h;
    }

    static Vertex groundVertex(float x, float z)
    {
        const float e = 0.7f;
        glm::vec3 n = glm::normalize(glm::vec3(
            heightAt(x - e, z) - heightAt(x + e, z), 2.0f * e,
            heightAt(x, z - e) - heightAt(x, z + e)));
        return {{x, heightAt(x, z), z}, n, {x / 8.0f, z / 8.0f}};
    }

    // two triangles per cell, no indices (our Mesh uses glDrawArrays)
    std::vector<Vertex> makeGround(int cells)
    {
        std::vector<Vertex> v;
        float s = 2.0f * HALF_SIZE / cells;
        for (int j = 0; j < cells; ++j)
            for (int i = 0; i < cells; ++i)
            {
                float x = -HALF_SIZE + i * s, z = -HALF_SIZE + j * s;
                Vertex a = groundVertex(x, z), b = groundVertex(x, z + s);
                Vertex c = groundVertex(x + s, z), d = groundVertex(x + s, z + s);
                v.insert(v.end(), {a, b, c, c, b, d});
            }
        return v;
    }

    std::vector<Vertex> makeWater(float level, int cells)
    {
        std::vector<Vertex> v;
        float s = 2.0f * HALF_SIZE / cells;
        auto at = [&](int i, int j)
        {
            return Vertex{{-HALF_SIZE + i * s, level, -HALF_SIZE + j * s}, {0, -1, 0}, {0, 0}};
        };
        for (int j = 0; j < cells; ++j)
            for (int i = 0; i < cells; ++i)
                v.insert(v.end(), {at(i, j), at(i, j + 1), at(i + 1, j),
                                   at(i + 1, j), at(i, j + 1), at(i + 1, j + 1)});
        return v;
    }

}