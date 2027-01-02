#include "RocketPad.h"
#include "House.h"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <cstdlib>
#include <cmath>

static float rand01() {
    return static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
}

void RocketPad::toggleLaunch() {
    if (!launching) {
        launching = true;
        velocity = 0.5f;
    } else {
        launching = false;
        rocketY = 0.0f;
        velocity = 0.0f;
        bubbles.clear();
    }
}

void RocketPad::spawnBubble() {
    Bubble b;
    float rx = (rand01() - 0.5f) * 1.4f;
    float rz = (rand01() - 0.5f) * 1.4f;
    b.pos = position + glm::vec3(rx, 0.7f + rocketY, rz);
    b.vel = glm::vec3((rand01() - 0.5f) * 1.5f, -2.0f + rand01() * 2.2f, (rand01() - 0.5f) * 1.5f);
    b.size = 0.30f + rand01() * 0.65f;
    b.maxLife = 1.6f + rand01() * 1.3f;
    b.life = b.maxLife;
    bubbles.push_back(b);
}

void RocketPad::update(float dt) {
    if (launching) {
        velocity += 3.4f * dt;
        rocketY += velocity * dt;
        if (rocketY > 38.0f) {
            rocketY = 0.0f;
            velocity = 0.5f;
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
    // قاعدة الإطلاق
    const glm::vec3 padGrey(0.30f, 0.34f, 0.38f);
    const glm::vec3 padYellow(0.92f, 0.78f, 0.16f);
    const glm::vec3 towerRed(0.76f, 0.20f, 0.18f);

    // ألوان الصاروخ
    const glm::vec3 rocketWhite(0.96f, 0.96f, 0.97f);
    const glm::vec3 noseRed(0.84f, 0.16f, 0.10f);
    const glm::vec3 collarSilver(0.68f, 0.72f, 0.76f);
    const glm::vec3 windowRimDark(0.14f, 0.16f, 0.20f);
    const glm::vec3 windowGlassDark(0.24f, 0.28f, 0.34f);
    const glm::vec3 nozzleSteel(0.32f, 0.35f, 0.40f);
    const glm::vec3 nozzleLip(0.55f, 0.58f, 0.62f);

    // ألوان السمكة الذهبية للأجنحة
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

    // 1. قاعدة الإطلاق + برج التثبيت
    drawPart(s.cylinder, {0.0f, 0.25f, 0.0f}, {9.4f, 0.50f, 9.4f}, padGrey);
    drawPart(s.cylinder, {0.0f, 0.55f, 0.0f}, {6.6f, 0.25f, 6.6f}, padYellow);
    drawPart(s.cylinder, {0.0f, 0.68f, 0.0f}, {5.2f, 0.22f, 5.2f}, padGrey * 0.75f);

    drawPart(s.cube, {-3.5f, 4.1f, 0.0f}, {0.72f, 7.4f, 0.72f}, towerRed);
    drawPart(s.cube, {-2.2f, 6.0f, 0.0f}, {2.4f, 0.28f, 0.32f}, padYellow);
    drawPart(s.cube, {-2.4f, 3.6f, 0.0f}, {2.0f, 0.28f, 0.32f}, padYellow);

    // 2. جسم الصاروخ + مقدمة قمعية انسيابية كاملة (بدون شكل سهم)
    const float ry = rocketY;

    drawPart(s.cylinder, {0.0f, 3.85f + ry, 0.0f}, {2.48f, 4.30f, 2.48f}, rocketWhite);
    drawPart(s.cylinder, {0.0f, 5.98f + ry, 0.0f}, {2.58f, 0.24f, 2.58f}, collarSilver);

    // قمع كامل متدرج وموصول مباشرة بالبدن
    drawPart(s.cone,     {0.0f, 7.38f + ry, 0.0f}, {2.50f, 2.75f, 2.50f}, noseRed);

    // قاعدة سفلية + فوهة محرك معدنية متدرجة
    drawPart(s.cylinder, {0.0f, 1.72f + ry, 0.0f}, {2.52f, 0.26f, 2.52f}, collarSilver);
    drawPart(s.cylinder, {0.0f, 1.44f + ry, 0.0f}, {1.80f, 0.36f, 1.80f}, nozzleSteel);
    drawPart(s.cylinder, {0.0f, 1.08f + ry, 0.0f}, {1.35f, 0.55f, 1.35f}, nozzleSteel * 0.82f);
    drawPart(s.cylinder, {0.0f, 0.78f + ry, 0.0f}, {1.66f, 0.22f, 1.66f}, nozzleLip);

    // نافذة دائرية بارزة بإطار داكن
    drawPart(s.sphere, {0.0f, 4.65f + ry, 1.18f}, {1.12f, 1.12f, 0.34f}, windowRimDark);
    drawPart(s.sphere, {0.0f, 4.65f + ry, 1.26f}, {0.80f, 0.80f, 0.24f}, windowGlassDark);

    // 3. أجنحة الصاروخ (أصغر وانسيابية + مغلفة بنمط حراشف السمكة الذهبية)
    sh.setInt("patternMode", 4);
    for (int i = 0; i < 3; ++i) {
        float deg = i * 120.0f;
        float rad = glm::radians(deg);
        glm::vec3 dir(std::cos(rad), 0.0f, std::sin(rad));

        glm::mat4 wingBase = glm::translate(glm::mat4(1.0f), position + dir * 1.56f + glm::vec3(0.0f, 2.48f + ry, 0.0f));
        wingBase = glm::rotate(wingBase, glm::radians(-deg), {0.0f, 1.0f, 0.0f});
        wingBase = glm::rotate(wingBase, glm::radians(-12.0f), {0.0f, 0.0f, 1.0f});

        // لوح الجناح الانسيابي (أصغر وأنحف)
        {
            glm::mat4 m = glm::scale(wingBase, {1.05f, 1.85f, 0.18f});
            sh.setMat4("model", m);
            sh.setVec3("objectColor", goldBase);
            s.cube.draw();
        }

        // ذيل/نهاية مدببة ناعمة للأسفل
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

    // 4. الفقاعات المتصاعدة بدل النار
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