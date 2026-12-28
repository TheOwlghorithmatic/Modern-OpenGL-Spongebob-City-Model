#include "Primitives.h"
#include <cmath>

namespace {
    constexpr float PI = 3.14159265359f;

    void pushTri(std::vector<Vertex>& out,
                 glm::vec3 a, glm::vec3 b, glm::vec3 c,
                 glm::vec3 na, glm::vec3 nb, glm::vec3 nc,
                 glm::vec2 uva, glm::vec2 uvb, glm::vec2 uvc) {
        out.push_back({a, na, uva});
        out.push_back({b, nb, uvb});
        out.push_back({c, nc, uvc});
    }
}

namespace Primitives {

std::vector<Vertex> makeCylinder(int segments) {
    std::vector<Vertex> v;
    float halfH = 0.5f;

    for (int i = 0; i < segments; ++i) {
        float a0 = (2.0f * PI * i) / segments;
        float a1 = (2.0f * PI * (i + 1)) / segments;

        glm::vec3 p0{cos(a0) * 0.5f, -halfH, sin(a0) * 0.5f};
        glm::vec3 p1{cos(a1) * 0.5f, -halfH, sin(a1) * 0.5f};
        glm::vec3 t0{cos(a0) * 0.5f,  halfH, sin(a0) * 0.5f};
        glm::vec3 t1{cos(a1) * 0.5f,  halfH, sin(a1) * 0.5f};

        glm::vec3 n0 = glm::normalize(glm::vec3(cos(a0), 0.0f, sin(a0)));
        glm::vec3 n1 = glm::normalize(glm::vec3(cos(a1), 0.0f, sin(a1)));

        float u0 = (float)i / segments;
        float u1 = (float)(i + 1) / segments;

        // Side quad (2 tris)
        pushTri(v, p0, t1, t0, n0, n1, n0, {u0, 0.0f}, {u1, 1.0f}, {u0, 1.0f});
        pushTri(v, p0, p1, t1, n0, n1, n1, {u0, 0.0f}, {u1, 0.0f}, {u1, 1.0f});

        // Top cap
        pushTri(v, {0.0f, halfH, 0.0f}, t0, t1,
                {0, 1, 0}, {0, 1, 0}, {0, 1, 0},
                {0.5f, 0.5f}, {0.5f + 0.5f * cos(a0), 0.5f + 0.5f * sin(a0)}, {0.5f + 0.5f * cos(a1), 0.5f + 0.5f * sin(a1)});

        // Bottom cap
        pushTri(v, {0.0f, -halfH, 0.0f}, p1, p0,
                {0, -1, 0}, {0, -1, 0}, {0, -1, 0},
                {0.5f, 0.5f}, {0.5f + 0.5f * cos(a1), 0.5f + 0.5f * sin(a1)}, {0.5f + 0.5f * cos(a0), 0.5f + 0.5f * sin(a0)});
    }
    return v;
}

std::vector<Vertex> makeSphere(int sectors, int stacks) {
    std::vector<Vertex> v;
    float r = 0.5f;

    for (int i = 0; i < stacks; ++i) {
        float phi0 = PI * (float)i / stacks;
        float phi1 = PI * (float)(i + 1) / stacks;

        for (int j = 0; j < sectors; ++j) {
            float th0 = 2.0f * PI * j / sectors;
            float th1 = 2.0f * PI * (j + 1) / sectors;

            auto pt = [&](float phi, float th) {
                return glm::vec3(
                    sin(phi) * cos(th),
                    cos(phi),
                    sin(phi) * sin(th)
                );
            };

            glm::vec3 n00 = pt(phi0, th0), n01 = pt(phi0, th1);
            glm::vec3 n10 = pt(phi1, th0), n11 = pt(phi1, th1);

            float u0 = (float)j / sectors, u1 = (float)(j + 1) / sectors;
            float v0 = 1.0f - (float)i / stacks, v1 = 1.0f - (float)(i + 1) / stacks;

            pushTri(v, n00 * r, n10 * r, n11 * r, n00, n10, n11, {u0, v0}, {u0, v1}, {u1, v1});
            pushTri(v, n00 * r, n11 * r, n01 * r, n00, n11, n01, {u0, v0}, {u1, v1}, {u1, v0});
        }
    }
    return v;
}

std::vector<Vertex> makeCone(int segments) {
    std::vector<Vertex> v;
    float halfH = 0.5f;
    glm::vec3 tip{0.0f, halfH, 0.0f};

    for (int i = 0; i < segments; ++i) {
        float a0 = (2.0f * PI * i) / segments;
        float a1 = (2.0f * PI * (i + 1)) / segments;

        glm::vec3 p0{cos(a0) * 0.5f, -halfH, sin(a0) * 0.5f};
        glm::vec3 p1{cos(a1) * 0.5f, -halfH, sin(a1) * 0.5f};

        glm::vec3 sideN = glm::normalize(glm::cross(p1 - p0, tip - p0));

        pushTri(v, p0, p1, tip, sideN, sideN, sideN,
                {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f});

        // Base cap
        pushTri(v, {0.0f, -halfH, 0.0f}, p1, p0,
                {0, -1, 0}, {0, -1, 0}, {0, -1, 0},
                {0.5f, 0.5f}, {0.5f + 0.5f * cos(a1), 0.5f + 0.5f * sin(a1)}, {0.5f + 0.5f * cos(a0), 0.5f + 0.5f * sin(a0)});
    }
    return v;
}

}

std::vector<Vertex> Primitives::makeCube() {
    return {
        // Front (+Z)
        {{-0.5f, -0.5f, 0.5f}, {0, 0, 1}, {0, 0}},
        {{0.5f, -0.5f, 0.5f}, {0, 0, 1}, {1, 0}},
        {{0.5f, 0.5f, 0.5f}, {0, 0, 1}, {1, 1}},
        {{0.5f, 0.5f, 0.5f}, {0, 0, 1}, {1, 1}},
        {{-0.5f, 0.5f, 0.5f}, {0, 0, 1}, {0, 1}},
        {{-0.5f, -0.5f, 0.5f}, {0, 0, 1}, {0, 0}},
        // Back (-Z)
        {{-0.5f, -0.5f, -0.5f}, {0, 0, -1}, {0, 0}},
        {{-0.5f, 0.5f, -0.5f}, {0, 0, -1}, {0, 1}},
        {{0.5f, 0.5f, -0.5f}, {0, 0, -1}, {1, 1}},
        {{0.5f, 0.5f, -0.5f}, {0, 0, -1}, {1, 1}},
        {{0.5f, -0.5f, -0.5f}, {0, 0, -1}, {1, 0}},
        {{-0.5f, -0.5f, -0.5f}, {0, 0, -1}, {0, 0}},
        // Left (-X)
        {{-0.5f, 0.5f, -0.5f}, {-1, 0, 0}, {0, 1}},
        {{-0.5f, 0.5f, 0.5f}, {-1, 0, 0}, {1, 1}},
        {{-0.5f, -0.5f, 0.5f}, {-1, 0, 0}, {1, 0}},
        {{-0.5f, -0.5f, 0.5f}, {-1, 0, 0}, {1, 0}},
        {{-0.5f, -0.5f, -0.5f}, {-1, 0, 0}, {0, 0}},
        {{-0.5f, 0.5f, -0.5f}, {-1, 0, 0}, {0, 1}},
        // Right (+X)
        {{0.5f, 0.5f, -0.5f}, {1, 0, 0}, {1, 1}},
        {{0.5f, -0.5f, -0.5f}, {1, 0, 0}, {1, 0}},
        {{0.5f, -0.5f, 0.5f}, {1, 0, 0}, {0, 0}},
        {{0.5f, -0.5f, 0.5f}, {1, 0, 0}, {0, 0}},
        {{0.5f, 0.5f, 0.5f}, {1, 0, 0}, {0, 1}},
        {{0.5f, 0.5f, -0.5f}, {1, 0, 0}, {1, 1}},
        // Top (+Y)
        {{-0.5f, 0.5f, -0.5f}, {0, 1, 0}, {0, 1}},
        {{0.5f, 0.5f, -0.5f}, {0, 1, 0}, {1, 1}},
        {{0.5f, 0.5f, 0.5f}, {0, 1, 0}, {1, 0}},
        {{0.5f, 0.5f, 0.5f}, {0, 1, 0}, {1, 0}},
        {{-0.5f, 0.5f, 0.5f}, {0, 1, 0}, {0, 0}},
        {{-0.5f, 0.5f, -0.5f}, {0, 1, 0}, {0, 1}},
        // Bottom (-Y)
        {{-0.5f, -0.5f, -0.5f}, {0, -1, 0}, {0, 0}},
        {{-0.5f, -0.5f, 0.5f}, {0, -1, 0}, {0, 1}},
        {{0.5f, -0.5f, 0.5f}, {0, -1, 0}, {1, 1}},
        {{0.5f, -0.5f, 0.5f}, {0, -1, 0}, {1, 1}},
        {{0.5f, -0.5f, -0.5f}, {0, -1, 0}, {1, 0}},
        {{-0.5f, -0.5f, -0.5f}, {0, -1, 0}, {0, 0}},
    };
}