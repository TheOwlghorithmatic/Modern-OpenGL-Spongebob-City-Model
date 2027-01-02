#include "KrustyKrab.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>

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

    void drawArchRib(Shader &shader, const Mesh &cube,
                     glm::vec3 origin, float x, float depth, float radius, float baseY,
                     float thickness, glm::vec3 color) {
        const int segments = 20;
        constexpr float PI = 3.14159265359f;
        for (int i = 0; i < segments; ++i) {
            float t0 = (float)i / segments;
            float t1 = (float)(i + 1) / segments;
            float aMid = PI * (0.5f * (t0 + t1));

            float z = -cos(aMid) * (depth * 0.5f);
            float y = baseY + sin(aMid) * radius;
            float segLen = (PI * (depth * 0.5f)) / segments * 1.28f;

            glm::mat4 m = glm::translate(glm::mat4(1.0f), origin + glm::vec3(x, y, z));
            float angleX = (aMid - PI * 0.5f);
            m = glm::rotate(m, angleX, glm::vec3(1.0f, 0.0f, 0.0f));
            m = glm::scale(m, glm::vec3(thickness, 0.65f, segLen));
            shader.setMat4("model", m);
            shader.setVec3("objectColor", color);
            cube.draw();
        }
    }

    void drawArchEndWall(Shader &shader, const Mesh &cube,
                         glm::vec3 origin, float x, float depth, float radius, float baseY,
                         float thickness, glm::vec3 color) {
        const int slices = 16;
        constexpr float PI = 3.14159265359f;
        for (int i = 0; i < slices; ++i) {
            float t = ((float)i + 0.5f) / slices;
            float angle = PI * t;
            float z = -cos(angle) * (depth * 0.5f);
            float h = sin(angle) * radius;
            if (h <= 0.05f) continue;

            float segDepth = (depth / slices) * 1.15f;
            drawBox(shader, cube, origin,
                    {x, baseY + h * 0.5f, z},
                    {thickness, h, segDepth},
                    color);
        }
    }

    void drawSideGlassNet(Shader &shader, const Mesh &cube,
                      glm::vec3 origin, float x, float depth, float radius, float baseY,
                      glm::vec3 glassCol, glm::vec3 netCol) {
        const int strands = 3;
        float sideSign = (x < 0.0f) ? -1.0f : 1.0f;
        float netX = x + sideSign * 0.12f;

        for (int dir = 0; dir < 2; ++dir) {
            float angleDeg = (dir == 0) ? 42.0f : -42.0f;
            for (int i = -strands; i <= strands; ++i) {
                float zOffset = i * 1.25f;
                float normZ = std::min(1.0f, std::abs(zOffset) / (depth * 0.5f));
                float archTop = baseY + std::sqrt(std::max(0.0f, 1.0f - normZ * normZ)) * (radius - 0.35f);
                float midY = 0.5f * (baseY + archTop);
                float spanH = std::max(0.6f, archTop - baseY);

                glm::mat4 m = glm::translate(glm::mat4(1.0f), origin + glm::vec3(netX, midY, zOffset));
                m = glm::rotate(m, glm::radians(angleDeg), glm::vec3(1.0f, 0.0f, 0.0f));
                m = glm::scale(m, glm::vec3(0.10f, spanH * 0.95f, 0.12f));
                shader.setMat4("model", m);
                shader.setVec3("objectColor", netCol);
                cube.draw();
            }
        }
    }

    void drawBuntingFlags(Shader &shader, const Mesh &cube,
                          glm::vec3 origin, float halfD, float beamY) {
        glm::vec3 ropeCol = {0.22f, 0.16f, 0.10f};
        float frontZ = halfD + 0.36f;

        const int ropeSegs = 12;
        for (int i = 0; i < ropeSegs; ++i) {
            float t0 = (float)i / ropeSegs;
            float t1 = (float)(i + 1) / ropeSegs;
            float x0 = -6.8f + t0 * 13.6f;
            float x1 = -6.8f + t1 * 13.6f;
            float y0 = beamY + 0.55f - sin(t0 * 3.14159265f) * 0.65f;
            float y1 = beamY + 0.55f - sin(t1 * 3.14159265f) * 0.65f;

            float mx = 0.5f * (x0 + x1);
            float my = 0.5f * (y0 + y1);
            float dx = x1 - x0;
            float dy = y1 - y0;
            float len = sqrt(dx * dx + dy * dy);
            float ang = atan2(dy, dx);

            glm::mat4 m = glm::translate(glm::mat4(1.0f), origin + glm::vec3(mx, my, frontZ));
            m = glm::rotate(m, ang, glm::vec3(0.0f, 0.0f, 1.0f));
            m = glm::scale(m, glm::vec3(len * 1.08f, 0.08f, 0.08f));
            shader.setMat4("model", m);
            shader.setVec3("objectColor", ropeCol);
            cube.draw();
        }

        float xs[5] = {-4.8f, -2.4f, 0.0f, 2.4f, 4.8f};
        glm::vec3 mainCols[5] = {
            {0.78f, 0.25f, 0.18f},
            {0.92f, 0.88f, 0.35f},
            {0.92f, 0.94f, 0.96f},
            {0.76f, 0.20f, 0.20f},
            {0.22f, 0.44f, 0.78f}
        };
        glm::vec3 accentCols[5] = {
            {0.90f, 0.72f, 0.28f},
            {0.18f, 0.18f, 0.20f},
            {0.22f, 0.48f, 0.78f},
            {0.94f, 0.94f, 0.96f},
            {0.95f, 0.80f, 0.22f}
        };

        for (int i = 0; i < 5; ++i) {
            float t = (xs[i] + 6.8f) / 13.6f;
            float ropeY = beamY + 0.55f - sin(t * 3.14159265f) * 0.65f;
            float fy = ropeY - 0.55f;

            drawBox(shader, cube, origin, {xs[i], fy, frontZ + 0.02f}, {1.35f, 1.05f, 0.08f}, mainCols[i]);

            if (i == 1) {
                drawBox(shader, cube, origin, {xs[i], fy, frontZ + 0.06f}, {0.38f, 0.38f, 0.04f}, accentCols[i]);
            } else if (i == 2 || i == 4) {
                drawBox(shader, cube, origin, {xs[i] + 0.34f, fy, frontZ + 0.06f}, {0.67f, 1.05f, 0.04f}, accentCols[i]);
            } else {
                drawBox(shader, cube, origin, {xs[i], fy, frontZ + 0.06f}, {1.35f, 0.24f, 0.04f}, accentCols[i]);
                drawBox(shader, cube, origin, {xs[i], fy, frontZ + 0.06f}, {0.24f, 1.05f, 0.04f}, accentCols[i]);
            }
        }
    }

    void drawClamSign(Shader &shader, const Mesh &cube, const Mesh &cyl,
                      glm::vec3 origin, glm::vec3 basePos) {
        glm::vec3 poleCol = {0.72f, 0.62f, 0.42f};
        glm::vec3 ringCol = {0.54f, 0.44f, 0.28f};
        glm::vec3 shellBack = {0.76f, 0.72f, 0.84f};
        glm::vec3 shellFace = {0.95f, 0.92f, 0.96f};
        glm::vec3 textRed = {0.78f, 0.14f, 0.16f};

        glm::vec3 p = origin + basePos;
        glm::mat4 poleBase = glm::translate(glm::mat4(1.0f), p);
        poleBase = glm::rotate(poleBase, glm::radians(-7.0f), glm::vec3(0.0f, 0.0f, 1.0f));

        glm::mat4 m = glm::scale(glm::translate(poleBase, {0.0f, 4.8f, 0.0f}), {0.42f, 9.6f, 0.42f});
        shader.setMat4("model", m);
        shader.setVec3("objectColor", poleCol);
        cyl.draw();

        for (float ry : {2.2f, 4.5f, 6.8f, 8.9f}) {
            glm::mat4 rm = glm::scale(glm::translate(poleBase, {0.0f, ry, 0.0f}), {0.56f, 0.22f, 0.56f});
            shader.setMat4("model", rm);
            shader.setVec3("objectColor", ringCol);
            cyl.draw();
        }

        glm::mat4 head = glm::translate(poleBase, {0.0f, 9.6f, 0.0f});

        glm::mat4 botShell = glm::rotate(head, glm::radians(22.0f), glm::vec3(1.0f, 0.0f, 0.0f));
        botShell = glm::translate(botShell, {-0.55f, 0.15f, 1.15f});
        botShell = glm::scale(botShell, {3.8f, 0.45f, 2.3f});
        shader.setMat4("model", botShell);
        shader.setVec3("objectColor", shellBack);
        cyl.draw();

        float petalAngles[5] = {-36.0f, -18.0f, 0.0f, 18.0f, 36.0f};
        float petalHeights[5] = {1.55f, 1.95f, 2.15f, 1.95f, 1.55f};
        for (int i = 0; i < 5; ++i) {
            glm::mat4 pm = glm::rotate(head, glm::radians(petalAngles[i]), glm::vec3(0.0f, 0.0f, 1.0f));
            pm = glm::translate(pm, {0.0f, petalHeights[i], 0.0f});
            pm = glm::rotate(pm, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
            pm = glm::scale(pm, {1.55f, 0.42f, 2.8f});
            shader.setMat4("model", pm);
            shader.setVec3("objectColor", (i % 2 == 0) ? shellFace : shellBack);
            cyl.draw();
        }

        for (int row = 0; row < 2; ++row) {
            float ry = (row == 0) ? 2.1f : 1.35f;
            float rw = (row == 0) ? 2.3f : 1.6f;
            glm::mat4 tm = glm::scale(glm::translate(head, {0.0f, ry, 0.25f}), {rw, 0.34f, 0.12f});
            shader.setMat4("model", tm);
            shader.setVec3("objectColor", textRed);
            cube.draw();
        }
    }
    void drawBoatCounter(Shader &shader, const Mesh &cube,
                         glm::vec3 origin, glm::vec3 pos, float yawDeg = 0.0f) {
        glm::vec3 hullWhite = {0.90f, 0.92f, 0.94f};
        glm::vec3 hullTrim  = {0.72f, 0.76f, 0.80f};
        glm::vec3 keelRed   = {0.62f, 0.14f, 0.14f};
        glm::vec3 interior  = {0.20f, 0.22f, 0.25f};
        glm::vec3 regDark   = {0.14f, 0.16f, 0.19f};

        glm::mat4 base = glm::translate(glm::mat4(1.0f), origin + pos);
        base = glm::rotate(base, glm::radians(yawDeg), glm::vec3(0.0f, 1.0f, 0.0f));

        auto part = [&](glm::vec3 p, glm::vec3 s, glm::vec3 col, float rx = 0.0f, float ry = 0.0f) {
            glm::mat4 m = glm::translate(base, p);
            if (ry != 0.0f) m = glm::rotate(m, glm::radians(ry), glm::vec3(0.0f, 1.0f, 0.0f));
            if (rx != 0.0f) m = glm::rotate(m, glm::radians(rx), glm::vec3(1.0f, 0.0f, 0.0f));
            m = glm::scale(m, s);
            shader.setMat4("model", m);
            shader.setVec3("objectColor", col);
            cube.draw();
        };

        // Red keel + boat floor
        part({0.0f, 0.18f, 0.0f}, {1.45f, 0.28f, 2.8f}, keelRed);
        part({0.0f, 0.36f, 0.0f}, {1.62f, 0.16f, 2.9f}, interior);

        // Left & right main hull sides
        part({-0.86f, 0.78f, -0.15f}, {0.22f, 0.86f, 2.95f}, hullWhite);
        part({ 0.86f, 0.78f, -0.15f}, {0.22f, 0.86f, 2.95f}, hullWhite);

        // Gunwale top rails
        part({-0.90f, 1.24f, -0.15f}, {0.28f, 0.12f, 3.05f}, hullTrim);
        part({ 0.90f, 1.24f, -0.15f}, {0.28f, 0.12f, 3.05f}, hullTrim);

        // Stern (back wall)
        part({0.0f, 0.78f, -1.58f}, {1.94f, 0.92f, 0.24f}, hullWhite);
        part({0.0f, 1.24f, -1.60f}, {2.04f, 0.12f, 0.28f}, hullTrim);

        // Bow planks angled outward from the side walls to meet the front stem post
        part({-0.46f, 0.78f, 1.52f}, {0.22f, 0.88f, 1.12f}, hullWhite, 0.0f,  42.0f);
        part({ 0.46f, 0.78f, 1.52f}, {0.22f, 0.88f, 1.12f}, hullWhite, 0.0f, -42.0f);

        // Front stem post
        part({0.0f, 0.78f, 1.96f}, {0.28f, 1.18f, 0.34f}, hullTrim);

        // Rear bench seat inside the boat
        part({0.0f, 0.78f, -1.12f}, {1.52f, 0.14f, 0.52f}, hullTrim);

        // L-shaped cash register on the front-left side
        part({-0.48f, 1.38f, 1.05f}, {0.42f, 0.22f, 0.55f}, regDark);
        part({-0.48f, 1.62f, 1.20f}, {0.42f, 0.42f, 0.22f}, regDark);
    }

    void drawDoorLeaf(Shader &shader, const Mesh &cube, glm::vec3 origin,
                      glm::vec3 hingePos, float width, float height, float thickness,
                      float angleDeg, glm::vec3 color) {
        glm::mat4 hinge = glm::translate(glm::mat4(1.0f), origin + hingePos);
        hinge = glm::rotate(hinge, glm::radians(angleDeg), glm::vec3(0.0f, 1.0f, 0.0f));

        glm::mat4 model = glm::translate(hinge, {width * 0.5f, 0.0f, 0.0f});
        model = glm::scale(model, {width, height, thickness});

        shader.setMat4("model", model);
        shader.setVec3("objectColor", color);
        cube.draw();
    }
}

namespace KrustyKrab {

    void draw(Shader &shader, const Mesh &cube, const Mesh &cyl, glm::vec3 origin, float doorOpen) {
        origin.y += 0.35f;

        const float W = 16.0f;
        const float D = 11.0f;
        const float wallH = 3.8f;
        const float halfW = W * 0.5f;
        const float halfD = D * 0.5f;
        const float archR = 3.15f;
        const float archBaseY = wallH - 0.1f;

        glm::vec3 woodDark = {0.34f, 0.21f, 0.12f};
        glm::vec3 woodMid = {0.48f, 0.32f, 0.19f};
        glm::vec3 floorGreen = {0.26f, 0.44f, 0.25f};
        glm::vec3 glassBlue = {0.52f, 0.78f, 0.92f};
        glm::vec3 doorBlue = {0.42f, 0.52f, 0.74f};
        glm::vec3 galleyWall = {0.72f, 0.75f, 0.77f};
        glm::vec3 redTrim = {0.78f, 0.16f, 0.15f};
        glm::vec3 yellowTop = {0.92f, 0.80f, 0.18f};
        glm::vec3 barrelCol = {0.46f, 0.29f, 0.16f};

        // Floor base slab + striped green ship-plank tiles
        drawBox(shader, cube, origin, {0.0f, -0.40f, 0.0f}, {W + 0.6f, 0.7f, D + 0.6f}, {0.14f, 0.25f, 0.14f});

        const int plankCount = 16;
        float floorW = W - 0.3f;
        float floorD = D - 0.3f;
        float plankW = floorW / plankCount;
        float startX = -floorW * 0.5f + plankW * 0.5f;

        glm::vec3 plankA    = {0.25f, 0.45f, 0.26f};
        glm::vec3 plankB    = {0.19f, 0.36f, 0.20f};
        glm::vec3 plankDark = {0.15f, 0.29f, 0.16f};
        glm::vec3 seamCol   = {0.09f, 0.17f, 0.10f};

        for (int i = 0; i < plankCount; ++i) {
            float px = startX + i * plankW;
            glm::vec3 col = (i % 3 == 0) ? plankDark : ((i % 2 == 0) ? plankA : plankB);

            // Split each stripe into 2 lengthwise boards with a subtle cross-joint gap
            float halfSegD = floorD * 0.5f;
            drawBox(shader, cube, origin, {px, -0.03f, -halfSegD * 0.5f - 0.04f},
                    {plankW * 0.92f, 0.06f, halfSegD - 0.08f}, col);
            drawBox(shader, cube, origin, {px, -0.03f,  halfSegD * 0.5f + 0.04f},
                    {plankW * 0.92f, 0.06f, halfSegD - 0.08f}, col);

            // Dark seam strip between planks
            drawBox(shader, cube, origin, {px + plankW * 0.5f, -0.025f, 0.0f},
                    {0.06f, 0.05f, floorD}, seamCol);
        }
        drawBox(shader, cube, origin, {0.0f, wallH * 0.5f, -halfD}, {W, wallH, 0.45f}, woodMid);
        drawBox(shader, cube, origin, {-halfW, wallH * 0.5f, 0.0f}, {0.45f, wallH, D}, woodMid);
        drawBox(shader, cube, origin, {halfW, wallH * 0.5f, 0.0f}, {0.45f, wallH, D}, woodMid);

        // Inset glass arch with fishnet lattice (offset inward from the ribs to avoid z-fighting)
        glm::vec3 netCol = {0.82f, 0.86f, 0.90f};
        drawSideGlassNet(shader, cube, origin, -halfW + 0.45f, D, archR, archBaseY, glassBlue, netCol);
        drawSideGlassNet(shader, cube, origin,  halfW - 0.45f, D, archR, archBaseY, glassBlue, netCol);

        // Front & back corner cheek-posts and arch ribs
        drawBox(shader, cube, origin, {-halfW + 0.15f, wallH * 0.5f,  halfD}, {1.15f, wallH + 0.65f, 0.85f}, woodDark);
        drawBox(shader, cube, origin, { halfW - 0.15f, wallH * 0.5f,  halfD}, {1.15f, wallH + 0.65f, 0.85f}, woodDark);
        drawBox(shader, cube, origin, {-halfW + 0.15f, wallH * 0.5f, -halfD}, {1.15f, wallH + 0.65f, 0.85f}, woodDark);
        drawBox(shader, cube, origin, { halfW - 0.15f, wallH * 0.5f, -halfD}, {1.15f, wallH + 0.65f, 0.85f}, woodDark);
        drawArchRib(shader, cube, origin, -halfW + 0.15f, D + 0.25f, archR, archBaseY, 1.05f, woodDark);
        drawArchRib(shader, cube, origin,  halfW - 0.15f, D + 0.25f, archR, archBaseY, 1.05f, woodDark);

        // Front planters and windows
        drawBox(shader, cube, origin, {-5.2f, 0.55f, halfD}, {4.6f, 1.1f, 0.72f}, woodDark);
        drawBox(shader, cube, origin, { 5.2f, 0.55f, halfD}, {4.6f, 1.1f, 0.72f}, woodDark);

        // Framed double doors and top fascia
        drawBox(shader, cube, origin, {-2.85f, wallH * 0.5f, halfD}, {0.45f, wallH, 0.55f}, woodDark);
        drawBox(shader, cube, origin, { 2.85f, wallH * 0.5f, halfD}, {0.45f, wallH, 0.55f}, woodDark);
        drawBox(shader, cube, origin, { 0.0f, wallH - 0.22f, halfD}, {5.7f, 0.44f, 0.55f}, woodDark);
        drawBox(shader, cube, origin, { 0.0f, wallH + 0.28f, halfD}, {W + 0.75f, 0.56f, 0.68f}, woodDark);

        // Roof slats matched to the arch curve
        const int roofSlats = 26;
        constexpr float PI = 3.14159265359f;
        for (int i = 0; i < roofSlats; ++i) {
            float t = ((float)i + 0.5f) / roofSlats;
            float angle = PI * t;
            float z = -cos(angle) * (halfD + 0.05f);
            float y = archBaseY + sin(angle) * archR;
            float pitch = -(angle - PI * 0.5f);

            glm::mat4 m = glm::translate(glm::mat4(1.0f), origin + glm::vec3(0.0f, y, z));
            m = glm::rotate(m, pitch, glm::vec3(1.0f, 0.0f, 0.0f));
            m = glm::scale(m, glm::vec3(W - 0.3f, 0.28f, 1.02f));
            shader.setMat4("model", m);
            shader.setVec3("objectColor", (i % 2 == 0) ? woodMid : woodDark);
            cube.draw();
        }

        // Roof vent and antenna
        drawCyl(shader, cyl, origin, {-2.2f, wallH + 3.0f, -1.5f}, {1.2f, 1.4f, 1.2f}, glassBlue);
        drawCyl(shader, cyl, origin, { 1.4f, wallH + 3.2f, -1.0f}, {0.16f, 1.8f, 0.16f}, woodDark);
        drawBox(shader, cube, origin, { 1.4f, wallH + 3.7f, -1.0f}, {1.2f, 0.14f, 0.14f}, woodDark);
        drawBox(shader, cube, origin, { 1.4f, wallH + 3.7f, -1.0f}, {0.14f, 1.0f, 0.14f}, woodDark);

        // Flags and clam sign
        drawBuntingFlags(shader, cube, origin, halfD, wallH + 0.1f);
        drawClamSign(shader, cube, cyl, origin, {-halfW - 3.5f, 0.0f, halfD + 1.0f});

        // Galley wall: closed right kitchen entry + framed order window behind the boat
        const float galZ = -2.5f;
        // Left wall & recessed door
        drawBox(shader, cube, origin, {-6.75f, 1.9f, galZ}, {2.1f, 3.8f, 0.42f}, galleyWall);
        drawBox(shader, cube, origin, {-4.85f, 3.35f, galZ}, {1.7f, 0.9f, 0.42f}, galleyWall);
        drawBox(shader, cube, origin, {-4.85f, 1.45f, galZ}, {1.55f, 2.9f, 0.24f}, doorBlue);

        // Center pass-through window behind the boat counter
        drawBox(shader, cube, origin, {-1.1f, 0.82f, galZ}, {5.8f, 1.64f, 0.42f}, galleyWall);
        drawBox(shader, cube, origin, {-1.1f, 3.35f, galZ}, {5.8f, 0.9f, 0.42f}, galleyWall);
        drawBox(shader, cube, origin, {-2.6f, 2.27f, galZ}, {0.45f, 1.26f, 0.46f}, galleyWall);
        drawBox(shader, cube, origin, { 0.4f, 2.27f, galZ}, {0.45f, 1.26f, 0.46f}, galleyWall);
        // Blue metal window trim frame
        drawBox(shader, cube, origin, {-1.1f, 2.92f, galZ + 0.22f}, {3.45f, 0.18f, 0.14f}, doorBlue);
        drawBox(shader, cube, origin, {-1.1f, 1.63f, galZ + 0.22f}, {3.45f, 0.18f, 0.14f}, doorBlue);
        drawBox(shader, cube, origin, {-2.74f, 2.27f, galZ + 0.22f}, {0.18f, 1.46f, 0.14f}, doorBlue);
        drawBox(shader, cube, origin, { 0.54f, 2.27f, galZ + 0.22f}, {0.18f, 1.46f, 0.14f}, doorBlue);

        // Closed right wall (no giant open doorway into the kitchen)
        drawBox(shader, cube, origin, { 4.8f, 1.9f, galZ}, {6.4f, 3.8f, 0.42f}, galleyWall);

        // Boat-shaped cashier counter pointed straight toward the entrance
        drawBoatCounter(shader, cube, origin, {0.0f, 0.0f, -1.15f}, 0.0f);

        // Dining tables and barrel stools
        glm::vec2 tableCoords[4] = {
            {-4.5f, 1.2f},
            { 4.5f, 1.2f},
            {-4.5f, 3.8f},
            { 4.5f, 3.8f}
        };
        for (int i = 0; i < 4; ++i) {
            float x = tableCoords[i].x;
            float z = tableCoords[i].y;

            drawCyl(shader, cyl, origin, {x, 0.55f, z}, {0.26f, 1.1f, 0.26f}, {0.25f, 0.25f, 0.28f});
            drawCyl(shader, cyl, origin, {x, 1.12f, z}, {2.15f, 0.16f, 2.15f}, redTrim);
            drawCyl(shader, cyl, origin, {x, 1.22f, z}, {1.65f, 0.10f, 1.65f}, yellowTop);

            drawCyl(shader, cyl, origin, {x - 1.55f, 0.42f, z}, {0.72f, 0.84f, 0.72f}, barrelCol);
            drawCyl(shader, cyl, origin, {x + 1.55f, 0.42f, z}, {0.72f, 0.84f, 0.72f}, barrelCol);
        }

        // Kitchen interior (stove, hood, back counter, blue cabinet, shelves, barrels, chest)
        glm::vec3 hoodDark    = {0.18f, 0.22f, 0.26f};
        glm::vec3 cabinetBlue = {0.24f, 0.48f, 0.76f};
        glm::vec3 crateYellow = {0.86f, 0.72f, 0.22f};

        // Stove + burners
        drawBox(shader, cube, origin, {-4.4f, 0.55f, -3.95f}, {3.2f, 1.1f, 1.25f}, {0.24f, 0.26f, 0.29f});
        drawCyl(shader, cyl, origin, {-5.1f, 1.14f, -3.95f}, {0.52f, 0.12f, 0.52f}, {0.08f, 0.08f, 0.09f});
        drawCyl(shader, cyl, origin, {-3.7f, 1.14f, -3.95f}, {0.52f, 0.12f, 0.52f}, {0.08f, 0.08f, 0.09f});

        // Range hood above the stove
        drawCyl(shader, cyl, origin, {-4.4f, 2.55f, -3.95f}, {2.5f, 0.85f, 1.9f}, hoodDark);
        drawCyl(shader, cyl, origin, {-4.4f, 3.35f, -3.95f}, {0.85f, 1.1f, 0.85f}, hoodDark);

        // Back kitchen counter + jars
        drawBox(shader, cube, origin, {0.0f, 0.55f, -4.95f}, {4.2f, 1.1f, 0.9f}, {0.36f, 0.48f, 0.54f});
        for (int j = 0; j < 4; ++j) {
            float jx = -1.35f + j * 0.9f;
            drawCyl(shader, cyl, origin, {jx, 1.26f, -4.95f}, {0.28f, 0.34f, 0.28f}, (j % 2 == 0) ? redTrim : yellowTop);
        }

        // Tall blue pantry cabinet + yellow crates on top
        drawBox(shader, cube, origin, {4.6f, 1.45f, -4.65f}, {2.1f, 2.9f, 1.15f}, cabinetBlue);
        drawBox(shader, cube, origin, {4.2f, 3.12f, -4.65f}, {0.85f, 0.46f, 0.85f}, crateYellow);
        drawBox(shader, cube, origin, {5.2f, 3.12f, -4.65f}, {0.85f, 0.46f, 0.85f}, crateYellow);

        // Right-wall shelves + barrels + chest
        drawBox(shader, cube, origin, {7.35f, 1.85f, -3.8f}, {0.55f, 0.14f, 2.2f}, woodDark);
        drawBox(shader, cube, origin, {7.35f, 2.55f, -3.8f}, {0.55f, 0.14f, 2.2f}, woodDark);
        drawBox(shader, cube, origin, {7.35f, 1.98f, -3.8f}, {0.32f, 0.18f, 0.9f}, glassBlue);
        drawBox(shader, cube, origin, {7.35f, 2.68f, -3.8f}, {0.32f, 0.18f, 0.9f}, glassBlue);

        drawCyl(shader, cyl, origin, {6.5f, 0.55f, -3.55f}, {0.95f, 1.1f, 0.95f}, barrelCol);
        drawCyl(shader, cyl, origin, {6.5f, 0.55f, -4.65f}, {0.95f, 1.1f, 0.95f}, barrelCol);
        drawBox(shader, cube, origin, {3.4f, 0.52f, -3.45f}, {1.6f, 1.04f, 0.95f}, cabinetBlue);
    }

    void drawGlass(Shader &shader, const Mesh &cube, glm::vec3 origin, float doorOpen) {
        origin.y += 0.35f;

        const float W = 16.0f;
        const float D = 11.0f;
        const float wallH = 3.8f;
        const float halfW = W * 0.5f;
        const float halfD = D * 0.5f;
        const float archR = 3.15f;
        const float archBaseY = wallH - 0.1f;

        glm::vec3 glassBlue = {0.52f, 0.78f, 0.92f};

        shader.setInt("patternMode", 3);
        shader.setFloat("alpha", 0.35f);

        // Side arch glass panels
        const int slices = 16;
        constexpr float PI = 3.14159265359f;
        float sideX[2] = {-halfW + 0.45f, halfW - 0.45f};
        for (int s = 0; s < 2; ++s) {
            for (int i = 0; i < slices; ++i) {
                float t = ((float)i + 0.5f) / slices;
                float angle = PI * t;
                float z = -cos(angle) * (halfD - 0.35f);
                float h = sin(angle) * (archR - 0.25f);
                if (h <= 0.05f) continue;

                float segDepth = (D / slices) * 1.15f;
                drawBox(shader, cube, origin,
                        {sideX[s], archBaseY + h * 0.5f, z},
                        {0.14f, h, segDepth},
                        glassBlue);
            }
        }

        // Front windows
        drawBox(shader, cube, origin, {-5.2f, 2.35f, halfD - 0.08f}, {4.2f, 2.45f, 0.14f}, glassBlue);
        drawBox(shader, cube, origin, { 5.2f, 2.35f, halfD - 0.08f}, {4.2f, 2.45f, 0.14f}, glassBlue);

        // Transparent hinged double doors
        const float doorW = 2.45f;
        const float doorH = 3.04f;
        const float doorT = 0.26f;
        const float doorY = 1.52f;
        const float doorZ = halfD - 0.04f;
        float swingDeg = doorOpen * 85.0f;

        drawDoorLeaf(shader, cube, origin, {-2.545f, doorY, doorZ},
                     doorW, doorH, doorT, -swingDeg, glassBlue);
        drawDoorLeaf(shader, cube, origin, { 2.545f, doorY, doorZ},
                     -doorW, doorH, doorT, swingDeg, glassBlue);

        shader.setInt("patternMode", 0);
        shader.setFloat("alpha", 1.0f);
    }

}