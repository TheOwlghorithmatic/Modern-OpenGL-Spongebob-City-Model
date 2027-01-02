#include "RocketPad.h"
#include "House.h"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cstdlib>
#include <cmath>

static float rand01() {
    return static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
}

static const float WAVE_AMP  = 3.2f;
static const float WAVE_FREQ = 0.32f;

void RocketPad::toggleLaunch() {
    if (!launching) {
        launching = true;
        velocity = 0.5f;
        flightTime = 0.0f;
    } else {
        launching = false;
        rocketY = 0.0f;
        velocity = 0.0f;
        flightTime = 0.0f;
        bubbles.clear();
    }
}

void RocketPad::spawnBubble() {
    Bubble b;
    float rx = (rand01() - 0.5f) * 1.4f;
    float rz = (rand01() - 0.5f) * 1.4f;
    float waveX = launching ? (std::sin(rocketY * WAVE_FREQ) * WAVE_AMP) : 0.0f;
    b.pos = position + glm::vec3(waveX + rx, 0.7f + rocketY, rz);
    b.vel = glm::vec3((rand01() - 0.5f) * 1.5f, -2.0f + rand01() * 2.2f, (rand01() - 0.5f) * 1.5f);
    b.size = 0.30f + rand01() * 0.65f;
    b.maxLife = 1.6f + rand01() * 1.3f;
    b.life = b.maxLife;
    bubbles.push_back(b);
}

void RocketPad::update(float dt) {
    if (launching) {
        flightTime += dt;
        velocity += 3.4f * dt;
        rocketY += velocity * dt;
        if (rocketY > 38.0f) {
            rocketY = 0.0f;
            velocity = 0.5f;
            flightTime = 0.0f;
        }

        spawnTimer += dt;
        while (spawnTimer >= 0.035f) {
            spawnTimer -= 0.035f;
            spawnBubble();
        }
    }

    for (size_t i = 0; i < bubbles.size();) {
        bubbles[i].pos += bubbles[i].vel * dt;
        bubbles[i].vel.y += 1.7f * dt;
        bubbles[i].size += 0.28f * dt;
        bubbles[i].life -= dt;
        if (bubbles[i].life <= 0.0f) {
            bubbles.erase(bubbles.begin() + i);
        } else {
            ++i;
        }
    }
}

void RocketPad::draw(const Shader& sh, const Shapes& s) const {
    // Launch pad colors
    const glm::vec3 padGrey(0.30f, 0.34f, 0.38f);
    const glm::vec3 padYellow(0.92f, 0.78f, 0.16f);
    const glm::vec3 towerRed(0.76f, 0.20f, 0.18f);

    // Rocket colors
    const glm::vec3 rocketWhite(0.96f, 0.96f, 0.97f);
    const glm::vec3 noseRed(0.84f, 0.16f, 0.10f);
    const glm::vec3 collarSilver(0.68f, 0.72f, 0.76f);
    const glm::vec3 windowRimDark(0.14f, 0.16f, 0.20f);
    const glm::vec3 windowGlassDark(0.24f, 0.28f, 0.34f);
    const glm::vec3 nozzleSteel(0.32f, 0.35f, 0.40f);
    const glm::vec3 nozzleLip(0.55f, 0.58f, 0.62f);

    // Goldfish fin colors
    const glm::vec3 goldBase(0.96f, 0.68f, 0.14f);
    const glm::vec3 goldRim(1.00f, 0.87f, 0.38f);

    const glm::vec3 bubbleCol(0.74f, 0.94f, 1.00f);

    auto drawPart = [&](const Mesh& m, glm::vec3 offset, glm::vec3 size,
                        glm::vec3 col, float angle = 0.0f, glm::vec3 axis = {0, 1, 0}) {
        glm::mat4 mat = glm::translate(glm::mat4(1.0f), position + offset);
        if (std::abs(angle) > 0.001f)
            mat = glm::rotate(mat, glm::radians(angle), glm::normalize(axis));
        sh.setMat4("model", glm::scale(mat, size));
        sh.setVec3("objectColor", col);
        m.draw();
    };

    sh.setInt("patternMode", 0);
    sh.setFloat("alpha", 1.0f);

    // 1. Launch pad + tower (stays fixed)
    drawPart(s.cylinder, {0.0f, 0.25f, 0.0f}, {9.4f, 0.50f, 9.4f}, padGrey);
    drawPart(s.cylinder, {0.0f, 0.55f, 0.0f}, {6.6f, 0.25f, 6.6f}, padYellow);
    drawPart(s.cylinder, {0.0f, 0.68f, 0.0f}, {5.2f, 0.22f, 5.2f}, padGrey * 0.75f);

    drawPart(s.cube, {-3.5f, 4.1f, 0.0f}, {0.72f, 7.4f, 0.72f}, towerRed);
    drawPart(s.cube, {-2.2f, 6.0f, 0.0f}, {2.4f, 0.28f, 0.32f}, padYellow);
    drawPart(s.cube, {-2.4f, 3.6f, 0.0f}, {2.0f, 0.28f, 0.32f}, padYellow);

    // 2. Rocket transform (sine wave X offset + banking tilt)
    const float ry        = rocketY;
    const float waveX     = launching ? (std::sin(ry * WAVE_FREQ) * WAVE_AMP) : 0.0f;
    const float waveSlope = launching ? (std::cos(ry * WAVE_FREQ) * WAVE_AMP * WAVE_FREQ) : 0.0f;
    const float bankDeg   = glm::clamp(std::atan(waveSlope) * (180.0f / 3.14159265f) * 0.65f, -28.0f, 28.0f);

    glm::mat4 rocketBase = glm::translate(glm::mat4(1.0f), position + glm::vec3(waveX, ry, 0.0f));
    rocketBase = glm::rotate(rocketBase, glm::radians(-bankDeg), {0.0f, 0.0f, 1.0f});

    auto drawRocketPart = [&](const Mesh& m, glm::vec3 offset, glm::vec3 size,
                              glm::vec3 col, float angle = 0.0f, glm::vec3 axis = {0, 1, 0}) {
        glm::mat4 mat = glm::translate(rocketBase, offset);
        if (std::abs(angle) > 0.001f)
            mat = glm::rotate(mat, glm::radians(angle), glm::normalize(axis));
        sh.setMat4("model", glm::scale(mat, size));
        sh.setVec3("objectColor", col);
        m.draw();
    };

    // Rocket body + nose cone
    drawRocketPart(s.cylinder, {0.0f, 3.85f, 0.0f}, {2.48f, 4.30f, 2.48f}, rocketWhite);
    drawRocketPart(s.cylinder, {0.0f, 5.98f, 0.0f}, {2.58f, 0.24f, 2.58f}, collarSilver);
    drawRocketPart(s.cone,     {0.0f, 7.38f, 0.0f}, {2.50f, 2.75f, 2.50f}, noseRed);

    // Lower collar + engine nozzle
    drawRocketPart(s.cylinder, {0.0f, 1.72f, 0.0f}, {2.52f, 0.26f, 2.52f}, collarSilver);
    drawRocketPart(s.cylinder, {0.0f, 1.44f, 0.0f}, {1.80f, 0.36f, 1.80f}, nozzleSteel);
    drawRocketPart(s.cylinder, {0.0f, 1.08f, 0.0f}, {1.35f, 0.55f, 1.35f}, nozzleSteel * 0.82f);
    drawRocketPart(s.cylinder, {0.0f, 0.78f, 0.0f}, {1.66f, 0.22f, 1.66f}, nozzleLip);

    // Window
    drawRocketPart(s.sphere, {0.0f, 4.65f, 1.18f}, {1.12f, 1.12f, 0.34f}, windowRimDark);
    drawRocketPart(s.sphere, {0.0f, 4.65f, 1.26f}, {0.80f, 0.80f, 0.24f}, windowGlassDark);

    // 3. Rocket fins (attached to rocketBase so they tilt with it)
    sh.setInt("patternMode", 4);
    for (int i = 0; i < 3; ++i) {
        float deg = i * 120.0f;
        float rad = glm::radians(deg);
        glm::vec3 dir(std::cos(rad), 0.0f, std::sin(rad));

        glm::mat4 wingBase = glm::translate(rocketBase, dir * 1.56f + glm::vec3(0.0f, 2.48f, 0.0f));
        wingBase = glm::rotate(wingBase, glm::radians(-deg), {0.0f, 1.0f, 0.0f});
        wingBase = glm::rotate(wingBase, glm::radians(-12.0f), {0.0f, 0.0f, 1.0f});

        {
            glm::mat4 m = glm::scale(wingBase, {1.05f, 1.85f, 0.18f});
            sh.setMat4("model", m);
            sh.setVec3("objectColor", goldBase);
            s.cube.draw();
        }
        {
            glm::mat4 m = glm::translate(wingBase, {0.08f, -1.22f, 0.0f});
            m = glm::rotate(m, glm::radians(180.0f), {1.0f, 0.0f, 0.0f});
            m = glm::scale(m, {0.82f, 0.92f, 0.16f});
            sh.setMat4("model", m);
            sh.setVec3("objectColor", goldRim);
            s.cone.draw();
        }
    }
    sh.setInt("patternMode", 0);

    // 4. Bubbles
    if (!bubbles.empty()) {
        GLboolean prevBlend = glIsEnabled(GL_BLEND);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);

        for (const auto& b : bubbles) {
            float alpha = (b.life / b.maxLife) * 0.68f;
            glm::mat4 mat = glm::translate(glm::mat4(1.0f), b.pos);
            sh.setMat4("model", glm::scale(mat, glm::vec3(b.size)));
            sh.setVec3("objectColor", bubbleCol);
            sh.setFloat("alpha", alpha);
            s.sphere.draw();
        }

        sh.setFloat("alpha", 1.0f);
        glDepthMask(GL_TRUE);
        if (!prevBlend) glDisable(GL_BLEND);
    }
}