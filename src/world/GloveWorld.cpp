#include "world/GloveWorld.h"
#include "core/Shader.h"
#include "core/Mesh.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

namespace {
    constexpr float PI = 3.14159265359f;

    void drawBox(Shader &shader, const Mesh &cube, glm::mat4 base,
                 glm::vec3 pos, glm::vec3 scale, glm::vec3 color,
                 float rx = 0.0f, float ry = 0.0f, float rz = 0.0f) {
        glm::mat4 m = glm::translate(base, pos);
        if (ry != 0.0f) m = glm::rotate(m, glm::radians(ry), glm::vec3(0.0f, 1.0f, 0.0f));
        if (rx != 0.0f) m = glm::rotate(m, glm::radians(rx), glm::vec3(1.0f, 0.0f, 0.0f));
        if (rz != 0.0f) m = glm::rotate(m, glm::radians(rz), glm::vec3(0.0f, 0.0f, 1.0f));
        m = glm::scale(m, scale);
        shader.setMat4("model", m);
        shader.setVec3("objectColor", color);
        cube.draw();
    }

    void drawCyl(Shader &shader, const Mesh &cyl, glm::mat4 base,
                 glm::vec3 pos, glm::vec3 scale, glm::vec3 color,
                 float rx = 0.0f, float ry = 0.0f, float rz = 0.0f) {
        glm::mat4 m = glm::translate(base, pos);
        if (ry != 0.0f) m = glm::rotate(m, glm::radians(ry), glm::vec3(0.0f, 1.0f, 0.0f));
        if (rx != 0.0f) m = glm::rotate(m, glm::radians(rx), glm::vec3(1.0f, 0.0f, 0.0f));
        if (rz != 0.0f) m = glm::rotate(m, glm::radians(rz), glm::vec3(0.0f, 0.0f, 1.0f));
        m = glm::scale(m, scale);
        shader.setMat4("model", m);
        shader.setVec3("objectColor", color);
        cyl.draw();
    }

    void drawSphere(Shader &shader, const Mesh &sphere, glm::mat4 base,
                    glm::vec3 pos, glm::vec3 scale, glm::vec3 color) {
        glm::mat4 m = glm::scale(glm::translate(base, pos), scale);
        shader.setMat4("model", m);
        shader.setVec3("objectColor", color);
        sphere.draw();
    }

    // Reusable stylized cartoon glove built from spheres/capsules
    void drawGlove(Shader &shader, const Mesh &sphere, const Mesh &cyl, glm::mat4 base,
                   glm::vec3 pos, float s, glm::vec3 color, float rotY = 0.0f) {
        glm::mat4 g = glm::translate(base, pos);
        if (rotY != 0.0f)
            g = glm::rotate(g, glm::radians(rotY), glm::vec3(0.0f, 1.0f, 0.0f));
        g = glm::scale(g, glm::vec3(s));

        // Palm core + wrist cuff overlapping into the bottom
        drawSphere(shader, sphere, g, {0.0f,  0.02f, 0.0f}, {1.48f, 1.18f, 0.72f}, color);
        drawCyl(shader,    cyl,    g, {0.0f, -0.78f, 0.0f}, {1.22f, 0.72f, 0.70f}, color);

        // 4 fingers seated deep into the palm so there are no floating gaps
        drawSphere(shader, sphere, g, {-0.76f, 0.72f, 0.0f}, {0.46f, 0.92f, 0.48f}, color);
        drawSphere(shader, sphere, g, {-0.26f, 0.92f, 0.0f}, {0.48f, 1.05f, 0.50f}, color);
        drawSphere(shader, sphere, g, { 0.28f, 0.88f, 0.0f}, {0.47f, 1.00f, 0.49f}, color);
        drawSphere(shader, sphere, g, { 0.78f, 0.68f, 0.0f}, {0.44f, 0.86f, 0.46f}, color);

        // Thumb tucked into the left edge
        drawSphere(shader, sphere, g, {-1.02f, 0.05f, 0.05f}, {0.82f, 0.48f, 0.48f}, color);
    }

    void drawStripedPole(Shader &shader, const Mesh &cyl, glm::mat4 base,
                         glm::vec3 pos, float radius, float height, int bands) {
        glm::vec3 redCol   = {0.82f, 0.16f, 0.16f};
        glm::vec3 whiteCol = {0.94f, 0.94f, 0.96f};
        float bandH = height / bands;
        for (int i = 0; i < bands; ++i) {
            float y = pos.y + (i + 0.5f) * bandH;
            drawCyl(shader, cyl, base, {pos.x, y, pos.z},
                    {radius * 2.0f, bandH * 1.02f, radius * 2.0f},
                    (i % 2 == 0) ? redCol : whiteCol);
        }
    }

    void drawEntranceArch(Shader &shader, const Mesh &cube, const Mesh &cyl, const Mesh &sphere,
                          glm::mat4 base, glm::vec3 pos) {
        glm::mat4 a = glm::translate(base, pos);
        drawStripedPole(shader, cyl, a, {-2.6f, 0.0f, 0.0f}, 0.28f, 5.2f, 8);
        drawStripedPole(shader, cyl, a, { 2.6f, 0.0f, 0.0f}, 0.28f, 5.2f, 8);

        glm::vec3 gloveWhite = {0.95f, 0.94f, 0.92f};
        glm::vec3 plaqueCol  = {0.96f, 0.86f, 0.28f};
        glm::vec3 textRed    = {0.78f, 0.14f, 0.16f};

        drawGlove(shader, sphere, cyl, a, {0.0f, 6.0f, 0.0f}, 2.45f, gloveWhite);

        // Front plaque + two red bars standing in for "GLOVE / LAND"
        drawBox(shader, cube, a, {0.0f, 6.15f, 1.18f}, {4.1f, 1.55f, 0.14f}, plaqueCol);
        drawBox(shader, cube, a, {0.0f, 6.52f, 1.27f}, {3.3f, 0.42f, 0.10f}, textRed);
        drawBox(shader, cube, a, {0.0f, 5.76f, 1.27f}, {2.9f, 0.42f, 0.10f}, textRed);
    }

    void drawSeahorse(Shader &shader, const Mesh &cube, const Mesh &cyl, const Mesh &sphere,
                      glm::mat4 base, glm::vec3 pos, float yawDeg, glm::vec3 color) {
        glm::mat4 h = glm::translate(base, pos);
        h = glm::rotate(h, glm::radians(yawDeg), glm::vec3(0.0f, 1.0f, 0.0f));

        // Curled tail + torso
        drawBox(shader, cube, h, {0.0f, -0.58f, -0.10f}, {0.26f, 0.42f, 0.34f}, color, -28.0f);
        drawCyl(shader, cyl,  h, {0.0f,  0.00f,  0.00f}, {0.42f, 0.92f, 0.42f}, color);

        // Neck, head, snout, and dorsal fin
        drawSphere(shader, sphere, h, {0.0f, 0.62f, 0.08f}, {0.28f, 0.30f, 0.28f}, color);
        drawBox(shader,    cube,   h, {0.0f, 0.62f, 0.34f}, {0.16f, 0.14f, 0.36f}, color);
        drawBox(shader,    cube,   h, {0.0f, 0.08f, -0.28f}, {0.08f, 0.56f, 0.18f}, color);
    }

    void drawCarousel(Shader &shader, const Mesh &cube, const Mesh &cyl, const Mesh &sphere,
                      glm::mat4 base, glm::vec3 pos, float time) {
        glm::mat4 c = glm::translate(base, pos);
        glm::vec3 redCol      = {0.82f, 0.20f, 0.18f};
        glm::vec3 yellowCol   = {0.94f, 0.80f, 0.20f};
        glm::vec3 purpleCol   = {0.48f, 0.26f, 0.62f};
        glm::vec3 gloveWhite  = {0.95f, 0.94f, 0.92f};
        glm::vec3 horseColors[3] = {
            {0.96f, 0.68f, 0.24f},
            {0.34f, 0.78f, 0.86f},
            {0.92f, 0.46f, 0.68f}
        };

        // Stationary base + center column
        drawCyl(shader, cyl, c, {0.0f, 0.25f, 0.0f}, {7.2f, 0.5f, 7.2f}, purpleCol);
        drawCyl(shader, cyl, c, {0.0f, 2.3f,  0.0f}, {1.2f, 4.2f, 1.2f}, yellowCol);

        // Rotating carousel deck, poles, seahorses, canopy, and glove topper
        glm::mat4 rot = glm::rotate(c, time * 0.65f, glm::vec3(0.0f, 1.0f, 0.0f));

        for (int i = 0; i < 6; ++i) {
            float ang = (2.0f * PI * i) / 6.0f;
            float px = cos(ang) * 2.95f;
            float pz = sin(ang) * 2.95f;
            drawCyl(shader, cyl, rot, {px, 2.1f, pz}, {0.18f, 3.8f, 0.18f}, gloveWhite);

            float bobY = 1.45f + 0.22f * std::sin(time * 3.0f + i * 1.1f);
            float horseX = cos(ang) * 2.45f;
            float horseZ = sin(ang) * 2.45f;
            float tangentYaw = -glm::degrees(ang);
            drawSeahorse(shader, cube, cyl, sphere, rot, {horseX, bobY, horseZ},
                         tangentYaw, horseColors[i % 3]);
        }

        // Striped canopy (layered tapering cylinders)
        drawCyl(shader, cyl, rot, {0.0f, 4.15f, 0.0f}, {7.8f, 0.55f, 7.8f}, redCol);
        drawCyl(shader, cyl, rot, {0.0f, 4.65f, 0.0f}, {5.8f, 0.55f, 5.8f}, yellowCol);
        drawCyl(shader, cyl, rot, {0.0f, 5.15f, 0.0f}, {3.6f, 0.55f, 3.6f}, redCol);

        // Giant glove topper
        drawGlove(shader, sphere, cyl, rot, {0.0f, 7.25f, 0.0f}, 1.45f, gloveWhite);
    }

    void drawFerrisWheel(Shader &shader, const Mesh &cube, const Mesh &cyl, const Mesh &sphere,
                         glm::mat4 base, glm::vec3 pos, float time) {
        glm::mat4 f = glm::translate(base, pos);
        glm::vec3 purpleCol   = {0.42f, 0.28f, 0.58f};
        glm::vec3 yellowGlove = {0.95f, 0.88f, 0.42f};
        glm::vec3 hubCol      = {0.82f, 0.72f, 0.22f};

        const float R = 4.6f;
        const float hubY = 5.4f;

        // A-frame support legs
        drawBox(shader, cube, f, {-1.6f, hubY * 0.5f, -1.2f}, {0.35f, hubY + 1.0f, 0.35f}, purpleCol, 0.0f, 0.0f, -16.0f);
        drawBox(shader, cube, f, { 1.6f, hubY * 0.5f, -1.2f}, {0.35f, hubY + 1.0f, 0.35f}, purpleCol, 0.0f, 0.0f,  16.0f);
        drawBox(shader, cube, f, {-1.6f, hubY * 0.5f,  1.2f}, {0.35f, hubY + 1.0f, 0.35f}, purpleCol, 0.0f, 0.0f, -16.0f);
        drawBox(shader, cube, f, { 1.6f, hubY * 0.5f,  1.2f}, {0.35f, hubY + 1.0f, 0.35f}, purpleCol, 0.0f, 0.0f,  16.0f);

        // Axle hub
        drawCyl(shader, cyl, f, {0.0f, hubY, 0.0f}, {1.2f, 2.8f, 1.2f}, hubCol, 90.0f, 0.0f, 0.0f);

        // Wheel rims + spokes + glove gondolas
        const float wheelSpin = time * 0.45f; // radians/sec
        const int spokes = 8;
        for (int i = 0; i < spokes; ++i) {
            float ang = (2.0f * PI * i) / spokes + wheelSpin;
            float gx = cos(ang) * R;
            float gy = hubY + sin(ang) * R;

            float deg = glm::degrees(ang);
            drawBox(shader, cube, f, {gx * 0.5f, hubY + sin(ang) * R * 0.5f, -0.95f}, {R, 0.16f, 0.16f}, purpleCol, 0.0f, 0.0f, deg);
            drawBox(shader, cube, f, {gx * 0.5f, hubY + sin(ang) * R * 0.5f,  0.95f}, {R, 0.16f, 0.16f}, purpleCol, 0.0f, 0.0f, deg);

            float nextAng = (2.0f * PI * (i + 1)) / spokes + wheelSpin;
            float mx = 0.5f * (gx + cos(nextAng) * R);
            float my = 0.5f * (gy + (hubY + sin(nextAng) * R));
            float chord = 2.0f * R * sin(PI / spokes);
            float chordDeg = glm::degrees(0.5f * (ang + nextAng)) + 90.0f;
            drawBox(shader, cube, f, {mx, my, -0.95f}, {chord * 1.05f, 0.22f, 0.22f}, purpleCol, 0.0f, 0.0f, chordDeg);
            drawBox(shader, cube, f, {mx, my,  0.95f}, {chord * 1.05f, 0.22f, 0.22f}, purpleCol, 0.0f, 0.0f, chordDeg);

            // Orbits with the wheel, stays upright & facing sideways
            drawGlove(shader, sphere, cyl, f, {gx, gy, 0.0f}, 0.85f, yellowGlove, 90.0f);
        }
    }

    void drawDropTower(Shader &shader, const Mesh &cube, const Mesh &cyl, const Mesh &sphere,
                       glm::mat4 base, glm::vec3 pos, float time) {
        glm::mat4 t = glm::translate(base, pos);
        glm::vec3 purpleCol   = {0.48f, 0.26f, 0.62f};
        glm::vec3 yellowGlove = {0.95f, 0.88f, 0.42f};

        drawStripedPole(shader, cyl, t, {0.0f, 0.0f, 0.0f}, 0.55f, 15.0f, 14);
        drawCyl(shader, cyl, t, {0.0f, 15.1f, 0.0f}, {3.8f, 0.85f, 3.8f}, purpleCol);
        drawCyl(shader, cyl, t, {0.0f, 17.5f, 0.0f}, {0.22f, 4.2f, 0.22f}, purpleCol);
        drawBox(shader, cube, t, {1.6f, 18.6f, 0.0f}, {3.2f, 1.3f, 0.16f}, purpleCol);

        // Ring of 3 glove seats mid-tower
        const float ringSpin = time * 0.9f;
        for (int i = 0; i < 3; ++i) {
            float ang = (2.0f * PI * i) / 3.0f + ringSpin;
            drawGlove(shader, sphere, cyl, t, {cos(ang) * 1.85f, 12.2f, sin(ang) * 1.85f}, 0.95f, yellowGlove);
        }
    }

    void drawCoaster(Shader &shader, const Mesh &cube, const Mesh &cyl, glm::mat4 base, glm::vec3 pos) {
        glm::mat4 r = glm::translate(base, pos);
        glm::vec3 steelCol = {0.62f, 0.76f, 0.86f};
        glm::vec3 railCol  = {0.24f, 0.30f, 0.38f};

        const int segs = 28;
        for (int i = 0; i < segs; ++i) {
            float t = (float)i / (segs - 1);
            float x = -18.0f + t * 36.0f;
            // Big iconic center hump with smaller side dips
            float h = 2.6f + 16.5f * std::exp(-((x * x) / 38.0f)) + 3.2f * std::sin(t * PI * 3.0f) * std::sin(t * PI);
            float nextT = (float)(i + 1) / (segs - 1);
            float nx = -18.0f + nextT * 36.0f;
            float nh = 2.6f + 16.5f * std::exp(-((nx * nx) / 38.0f)) + 3.2f * std::sin(nextT * PI * 3.0f) * std::sin(nextT * PI);

            float dx = nx - x;
            float dy = nh - h;
            float len = std::sqrt(dx * dx + dy * dy);
            float ang = glm::degrees(std::atan2(dy, dx));

            drawBox(shader, cube, r, {0.5f * (x + nx), 0.5f * (h + nh), -0.8f}, {len * 1.08f, 0.28f, 0.28f}, railCol, 0.0f, 0.0f, ang);
            drawBox(shader, cube, r, {0.5f * (x + nx), 0.5f * (h + nh),  0.8f}, {len * 1.08f, 0.28f, 0.28f}, railCol, 0.0f, 0.0f, ang);
            drawBox(shader, cube, r, {x, h, 0.0f}, {0.22f, 0.18f, 1.85f}, railCol);

            // Vertical truss support columns every 2 segments
            if (i % 2 == 0) {
                drawCyl(shader, cyl, r, {x, h * 0.5f, -0.75f}, {0.26f, h, 0.26f}, steelCol);
                drawCyl(shader, cyl, r, {x, h * 0.5f,  0.75f}, {0.26f, h, 0.26f}, steelCol);
            }
        }
    }
}

namespace GloveWorld {

    void draw(Shader &shader, const Mesh &cube, const Mesh &cyl, const Mesh &sphere,
              glm::vec3 origin, float time) {
        glm::mat4 base = glm::translate(glm::mat4(1.0f), origin);

        glm::vec3 padCol   = {0.74f, 0.66f, 0.42f};
        glm::vec3 fenceCol = {0.62f, 0.48f, 0.28f};

        // Thick circular park pad so terrain doesn't poke through
        drawCyl(shader, cyl, base, {0.0f, -2.5f, 0.0f}, {42.0f, 5.0f, 34.0f}, padCol);

        // Wooden perimeter fence posts
        const int posts = 24;
        for (int i = 0; i < posts; ++i) {
            float ang = (2.0f * PI * i) / posts;
            float fx = cos(ang) * 19.8f;
            float fz = sin(ang) * 15.8f;
            if (fz > 13.0f && std::abs(fx) < 3.5f) continue; // leave entrance open
            drawBox(shader, cube, base, {fx, 0.9f, fz}, {0.55f, 1.8f, 0.35f}, fenceCol, 0.0f, -glm::degrees(ang));
        }

        // Core landmarks matching the show layout
        drawEntranceArch(shader, cube, cyl, sphere, base, {0.0f, 0.0f, 14.5f});
        drawCarousel(shader, cube, cyl, sphere, base, {-7.8f, 0.0f, 5.2f}, time);
        drawDropTower(shader, cube, cyl, sphere, base, {-14.2f, 0.0f, 6.2f}, time);
        drawFerrisWheel(shader, cube, cyl, sphere, base, {11.8f, 0.0f, 4.8f}, time);
        drawCoaster(shader, cube, cyl, base, {0.0f, 0.0f, -6.5f});
    }

}