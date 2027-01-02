#pragma once
#include <glm/glm.hpp>
#include <vector>
#include "core/Shader.h"

struct Shapes;

struct Bubble {
    glm::vec3 pos;
    glm::vec3 vel;
    float size;
    float life;
    float maxLife;
};

class RocketPad {
public:
    glm::vec3 position;
    float rocketY = 0.0f;
    float velocity = 0.0f;
    float flightTime = 0.0f;
    bool launching = false;

    explicit RocketPad(glm::vec3 pos) : position(pos) {}

    void toggleLaunch();
    void update(float dt);
    void draw(const Shader& sh, const Shapes& s) const;

private:
    std::vector<Bubble> bubbles;
    float spawnTimer = 0.0f;
    void spawnBubble();
};