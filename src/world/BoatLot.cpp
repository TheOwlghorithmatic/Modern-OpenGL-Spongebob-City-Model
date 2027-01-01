#include "world/BoatLot.h"
#include "core/Shader.h"
#include "core/Mesh.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <algorithm>

namespace {
    void drawBox(Shader &shader, const Mesh &cube,
                 glm::vec3 origin, glm::vec3 pos, glm::vec3 scale, glm::vec3 color) {
        glm::mat4 m = glm::translate(glm::mat4(1.0f), origin + pos);
        m = glm::scale(m, scale);
        shader.setMat4("model", m);
        shader.setVec3("objectColor", color);
        cube.draw();
    }

    void drawCyl(Shader &shader, const Mesh &cyl,
                 glm::vec3 origin, glm::vec3 pos, glm::vec3 scale, glm::vec3 color) {
        glm::mat4 m = glm::translate(glm::mat4(1.0f), origin + pos);
        m = glm::scale(m, scale);
        shader.setMat4("model", m);
        shader.setVec3("objectColor", color);
        cyl.draw();
    }

    enum class BoatStyle { Speedboat, Cruiser, Tug, Canopy };

    void drawBoatMobile(Shader &shader, const Mesh &cube, const Mesh &cyl,
                        glm::vec3 origin, glm::vec3 pos, float yawDeg,
                        BoatStyle style, glm::vec3 hullCol, glm::vec3 trimCol) {
        glm::mat4 base = glm::translate(glm::mat4(1.0f), origin + pos);
        base = glm::rotate(base, glm::radians(yawDeg), glm::vec3(0.0f, 1.0f, 0.0f));

        auto partBox = [&](glm::vec3 p, glm::vec3 s, glm::vec3 col, float ry = 0.0f) {
            glm::mat4 m = glm::translate(base, p);
            if (ry != 0.0f) m = glm::rotate(m, glm::radians(ry), glm::vec3(0.0f, 1.0f, 0.0f));
            m = glm::scale(m, s);
            shader.setMat4("model", m);
            shader.setVec3("objectColor", col);
            cube.draw();
        };

        auto partCyl = [&](glm::vec3 p, glm::vec3 s, glm::vec3 col, float rx = 0.0f) {
            glm::mat4 m = glm::translate(base, p);
            if (rx != 0.0f) m = glm::rotate(m, glm::radians(rx), glm::vec3(1.0f, 0.0f, 0.0f));
            m = glm::scale(m, s);
            shader.setMat4("model", m);
            shader.setVec3("objectColor", col);
            cyl.draw();
        };

        glm::vec3 keelCol  = {0.20f, 0.22f, 0.25f};
        glm::vec3 glassCol = {0.58f, 0.82f, 0.95f};
        glm::vec3 seatCol  = {0.42f, 0.18f, 0.16f};

        // Base hull + pinched bow
        partBox({0.0f, 0.22f, 0.0f},   {1.75f, 0.36f, 3.3f}, keelCol);
        partBox({0.0f, 0.56f, -0.15f}, {1.95f, 0.52f, 3.1f}, hullCol);
        partBox({-0.52f, 0.56f, 1.55f}, {0.42f, 0.52f, 1.1f}, hullCol,  34.0f);
        partBox({ 0.52f, 0.56f, 1.55f}, {0.42f, 0.52f, 1.1f}, hullCol, -34.0f);
        partBox({0.0f, 0.84f, -0.15f}, {2.02f, 0.10f, 3.18f}, trimCol);

        // Outboard motor at stern
        partCyl({0.0f, 0.55f, -1.95f}, {0.55f, 0.72f, 0.55f}, keelCol);

        if (style == BoatStyle::Speedboat) {
            partBox({0.0f, 0.98f, 0.45f},  {1.45f, 0.34f, 0.22f}, glassCol);
            partBox({0.0f, 0.96f, -0.65f}, {1.50f, 0.32f, 0.70f}, seatCol);
        } else if (style == BoatStyle::Cruiser) {
            partBox({0.0f, 1.12f, 0.15f},  {1.35f, 0.58f, 1.55f}, trimCol);
            partCyl({0.0f, 1.55f, 0.25f},  {0.42f, 0.45f, 0.42f}, keelCol);
        } else if (style == BoatStyle::Tug) {
            partBox({0.0f, 1.04f, 0.0f},   {1.40f, 0.36f, 1.40f}, keelCol);
            partCyl({-0.36f, 1.42f, 0.0f}, {0.42f, 0.75f, 0.42f}, trimCol);
            partCyl({ 0.36f, 1.42f, 0.0f}, {0.42f, 0.75f, 0.42f}, trimCol);
        } else { // Canopy
            partBox({0.0f, 1.18f, 0.25f},  {1.52f, 0.66f, 1.25f}, glassCol);
            partBox({0.0f, 1.54f, 0.25f},  {1.58f, 0.10f, 1.32f}, hullCol);
        }
    }

    void drawEntranceSign(Shader &shader, const Mesh &cube, const Mesh &cyl,
                          glm::vec3 origin, glm::vec3 basePos, float yawDeg) {
        glm::mat4 base = glm::translate(glm::mat4(1.0f), origin + basePos);
        base = glm::rotate(base, glm::radians(yawDeg), glm::vec3(0.0f, 1.0f, 0.0f));

        glm::vec3 poleCol   = {0.68f, 0.56f, 0.34f};
        glm::vec3 ringCol   = {0.48f, 0.38f, 0.22f};
        glm::vec3 frameCol  = {0.88f, 0.82f, 0.26f}; // yellow/gold border
        glm::vec3 boardCol  = {0.36f, 0.24f, 0.56f}; // purple board
        glm::vec3 accentCol = {0.82f, 0.22f, 0.24f}; // red block lettering stand-in

        auto box = [&](glm::vec3 p, glm::vec3 s, glm::vec3 c) {
            glm::mat4 m = glm::scale(glm::translate(base, p), s);
            shader.setMat4("model", m);
            shader.setVec3("objectColor", c);
            cube.draw();
        };

        // Bamboo post + joints
        glm::mat4 pm = glm::scale(glm::translate(base, {0.0f, 3.4f, 0.0f}), {0.55f, 6.8f, 0.55f});
        shader.setMat4("model", pm);
        shader.setVec3("objectColor", poleCol);
        cyl.draw();

        for (float ry : {1.4f, 3.1f, 4.8f, 6.3f}) {
            glm::mat4 rm = glm::scale(glm::translate(base, {0.0f, ry, 0.0f}), {0.72f, 0.25f, 0.72f});
            shader.setMat4("model", rm);
            shader.setVec3("objectColor", ringCol);
            cyl.draw();
        }

        // Framed board
        box({0.0f, 8.2f, 0.0f}, {6.4f, 4.4f, 0.75f}, frameCol);
        box({0.0f, 8.2f, 0.0f}, {5.7f, 3.7f, 0.86f}, boardCol);

        // 3 chunky bars standing in for "BIKINI / BOTTOM / BOATS"
        box({0.0f, 9.25f, 0.46f}, {4.4f, 0.55f, 0.14f}, accentCol);
        box({0.0f, 8.20f, 0.46f}, {4.9f, 0.55f, 0.14f}, frameCol);
        box({0.0f, 7.15f, 0.46f}, {4.1f, 0.65f, 0.14f}, accentCol);
    }

    float smooth01(float x) {
        x = std::clamp(x, 0.0f, 1.0f);
        return x * x * (3.0f - 2.0f * x);
    }

    void drawBackingBoat(Shader &shader, const Mesh &cube, const Mesh &cyl,
                         glm::vec3 origin, glm::vec3 stallPos, float baseYawDeg, float time) {
        const float period = 10.0f;
        float t = std::fmod(time, period);

        float pullOut = 0.0f;
        float steerYaw = 0.0f;

        if (t < 3.5f) {
            pullOut = smooth01(t / 3.5f);
            steerYaw = -8.0f * std::sin(pullOut * 3.14159265f);
        } else if (t < 5.0f) {
            pullOut = 1.0f;
        } else if (t < 8.5f) {
            pullOut = 1.0f - smooth01((t - 5.0f) / 3.5f);
            steerYaw = 6.0f * std::sin((1.0f - pullOut) * 3.14159265f);
        }

        glm::vec3 pos = stallPos + glm::vec3(0.0f, 0.0f, pullOut * 3.6f);
        drawBoatMobile(shader, cube, cyl, origin, pos, baseYawDeg + steerYaw,
                       BoatStyle::Speedboat, {0.86f, 0.30f, 0.28f}, {0.95f, 0.94f, 0.90f});
    }

    void drawStrugglingBoat(Shader &shader, const Mesh &cube, const Mesh &cyl,
                            glm::vec3 origin, glm::vec3 stallPos, float baseYawDeg, float time) {
        const float period = 2.4f;
        float t = std::fmod(time, period);

        // Two quick forward/back nudges, then a brief pause before repeating
        float nudgeZ = 0.0f;
        if (t < 0.55f) {
            nudgeZ = 0.65f * std::sin((t / 0.55f) * 3.14159265f);          // nudge forward
        } else if (t < 1.15f) {
            nudgeZ = -0.75f * std::sin(((t - 0.55f) / 0.60f) * 3.14159265f); // nudge back
        } else if (t < 1.65f) {
            nudgeZ = 0.40f * std::sin(((t - 1.15f) / 0.50f) * 3.14159265f); // smaller forward tap
        } else if (t < 2.10f) {
            nudgeZ = -0.35f * std::sin(((t - 1.65f) / 0.45f) * 3.14159265f); // smaller back tap
        }

        // Held at a crooked steering angle the whole time
        const float steerYaw = -16.0f;
        glm::vec3 pos = stallPos + glm::vec3(0.18f, 0.0f, nudgeZ);
        drawBoatMobile(shader, cube, cyl, origin, pos, baseYawDeg + steerYaw,
                       BoatStyle::Canopy, {0.26f, 0.62f, 0.84f}, {0.94f, 0.84f, 0.28f});
    }
}

namespace BoatLot {

    void draw(Shader &shader, const Mesh &cube, const Mesh &cyl, glm::vec3 origin, float time) {
        const float W = 34.0f;
        const float D = 26.0f;
        const float halfW = W * 0.5f;
        const float halfD = D * 0.5f;

        glm::vec3 asphaltCol = {0.22f, 0.25f, 0.28f};
        glm::vec3 stripeCol  = {0.86f, 0.82f, 0.52f};
        glm::vec3 postCol    = {0.38f, 0.30f, 0.20f};

        // Thick lot pad skirt so sloped terrain can't punch through or leave gaps
        drawBox(shader, cube, origin, {0.0f, -2.5f, 0.0f}, {W, 5.0f, D}, asphaltCol);

        // Parking stall divider stripes across 2 main rows
        for (float rowZ : {-6.0f, 5.5f}) {
            for (int i = -6; i <= 6; ++i) {
                float sx = i * 2.4f;
                drawBox(shader, cube, origin, {sx, 0.05f, rowZ}, {0.14f, 0.06f, 4.4f}, stripeCol);
            }
        }

        // Perimeter fence posts + rails
        for (int i = -6; i <= 6; ++i) {
            float x = i * (W / 12.0f);
            drawCyl(shader, cyl, origin, {x, 0.85f, -halfD + 0.3f}, {0.28f, 1.7f, 0.28f}, postCol);
            drawCyl(shader, cyl, origin, {x, 0.85f,  halfD - 0.3f}, {0.28f, 1.7f, 0.28f}, postCol);
        }
        drawBox(shader, cube, origin, {0.0f, 1.35f, -halfD + 0.3f}, {W - 0.6f, 0.14f, 0.14f}, postCol);

        // Entrance sign on front-left corner
        drawEntranceSign(shader, cube, cyl, origin, {-halfW + 3.2f, 0.0f, halfD - 2.6f}, 24.0f);

        // Parked boat-mobiles (compact grid, ~24 boats, varied styles & colors)
        glm::vec3 palette[4][2] = {
            {{0.88f, 0.90f, 0.93f}, {0.72f, 0.18f, 0.20f}},
            {{0.84f, 0.86f, 0.64f}, {0.24f, 0.46f, 0.72f}},
            {{0.58f, 0.76f, 0.86f}, {0.88f, 0.76f, 0.26f}},
            {{0.78f, 0.46f, 0.36f}, {0.92f, 0.92f, 0.94f}}
        };
        BoatStyle styles[4] = {BoatStyle::Speedboat, BoatStyle::Cruiser, BoatStyle::Tug, BoatStyle::Canopy};

        float rowZs[3] = {-9.5f, -2.5f, 8.8f};
        for (int r = 0; r < 3; ++r) {
            float yaw = (r == 2) ? 180.0f : 0.0f;
            for (int c = -4; c <= 4; ++c) {
                if (r == 2 && c == -4) continue; // keep entrance sign lane clear
                if (r == 0 && c == 0) continue;  // backing boat stall
                if (r == 1 && c == 2) continue;  // struggling boat stall
                int idx = (r * 5 + c + 20) % 4;
                float bx = c * 3.1f;
                drawBoatMobile(shader, cube, cyl, origin, {bx, 0.08f, rowZs[r]}, yaw,
                               styles[idx], palette[idx][0], palette[idx][1]);
            }
        }
        drawBackingBoat(shader, cube, cyl, origin, {0.0f, 0.08f, rowZs[0]}, 0.0f, time);
        drawStrugglingBoat(shader, cube, cyl, origin, {2 * 3.1f, 0.08f, rowZs[1]}, 0.0f, time);
    }

}