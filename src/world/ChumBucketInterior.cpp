#include "ChumBucketInterior.h"
#include "House.h"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

void ChumBucketInterior::draw(const Shader& sh, const Shapes& s, glm::vec3 basePos) const {
    const glm::vec3 floorBlue(0.28f, 0.56f, 0.84f);
    const glm::vec3 gridLine(0.14f, 0.30f, 0.52f);
    const glm::vec3 wallCyan(0.56f, 0.78f, 0.84f);
    const glm::vec3 wallPanel(0.46f, 0.68f, 0.74f);
    const glm::vec3 ceilingBlue(0.22f, 0.48f, 0.76f);
    const glm::vec3 lampGlow(0.96f, 0.84f, 0.36f);
    const glm::vec3 armBlue(0.14f, 0.36f, 0.68f);
    const glm::vec3 hoseDark(0.11f, 0.14f, 0.18f);
    const glm::vec3 screenBezel(0.22f, 0.27f, 0.33f);
    const glm::vec3 screenBg(0.05f, 0.09f, 0.14f);
    const glm::vec3 karenGreen(0.18f, 0.85f + 0.15f * screenPulse, 0.45f);
    const glm::vec3 boardFrame(0.16f, 0.34f, 0.86f);
    const glm::vec3 barrelGreen(0.08f, 0.44f, 0.38f);
    const glm::vec3 tableDark(0.14f, 0.20f, 0.22f);
    const glm::vec3 padGrey(0.52f, 0.58f, 0.68f);

    auto pI = [&](const Mesh& mesh, glm::vec3 offset, glm::vec3 size,
                  glm::vec3 color, float tilt = 0.0f, glm::vec3 axis = {0.0f, 0.0f, 1.0f}) {
        glm::mat4 m = glm::translate(glm::mat4(1.0f), basePos + offset * scale);
        if (std::abs(tilt) > 0.0001f) {
            m = glm::rotate(m, glm::radians(tilt), glm::normalize(axis));
        }
        sh.setMat4("model", glm::scale(m, size * scale));
        sh.setVec3("objectColor", color);
        mesh.draw();
    };

    GLboolean prevCull = glIsEnabled(GL_CULL_FACE);
    glDisable(GL_CULL_FACE);
    sh.setInt("patternMode", 0);
    sh.setFloat("alpha", 1.0f);

    // 1. الأرضية الزرقاء مع خطوط البلاط (أعلى قليلاً من الرمل لتفادي z-fighting)
    pI(s.cylinder, {0.0f, 0.22f, 0.0f}, {10.6f, 0.22f, 10.6f}, floorBlue);
    for (int i = -2; i <= 2; ++i) {
        pI(s.cube, {i * 1.8f, 0.34f, 0.0f}, {0.09f, 0.03f, 9.2f}, gridLine);
        pI(s.cube, {0.0f, 0.34f, i * 1.8f}, {9.2f, 0.03f, 0.09f}, gridLine);
    }

    // 2. الجدران الداخلية مع فتحة واضحة للباب عند +Z (90°)
    const int wallSegs = 16;
    const float wallR = 5.15f;
    const float wallH = 5.8f;
    for (int i = 0; i < wallSegs; ++i) {
        float deg = (360.0f / wallSegs) * i;
        if (deg > 68.0f && deg < 112.0f) continue;
        float rad = glm::radians(deg);
        float segLen = (2.0f * 3.14159265f * wallR) / wallSegs * 1.08f;
        glm::vec3 col = (i % 2 == 0) ? wallCyan : wallPanel;
        pI(s.cube, {std::cos(rad) * wallR, wallH * 0.5f, std::sin(rad) * wallR},
           {0.22f, wallH, segLen}, col, -deg, {0.0f, 1.0f, 0.0f});
    }

    // السقف الشبكي مع الإنارات الدائرية
    pI(s.cylinder, {0.0f, wallH + 0.18f, 0.0f}, {10.8f, 0.30f, 10.8f}, ceilingBlue);
    for (int r = 0; r < 2; ++r) {
        float ringR = (r == 0) ? 1.8f : 3.4f;
        int count = (r == 0) ? 6 : 8;
        for (int i = 0; i < count; ++i) {
            float a = (6.2831853f * i) / count;
            pI(s.cylinder, {std::cos(a) * ringR, wallH - 0.02f, std::sin(a) * ringR},
               {0.68f, 0.12f, 0.68f}, lampGlow);
        }
    }

    // 3. شاشة كارين المعلقة (مقرّبة للوسط لتكون ظاهرة فوراً)
    pI(s.cylinder, {-1.6f, wallH - 0.7f, -1.2f}, {1.4f, 1.8f, 1.4f}, armBlue, 20.0f, {0.0f, 0.0f, 1.0f});
    pI(s.cylinder, {-2.3f, wallH - 1.4f, -0.7f}, {0.42f, 1.6f, 0.42f}, hoseDark, 36.0f, {0.4f, 0.0f, 1.0f});
    pI(s.cylinder, {-0.9f, wallH - 1.6f, -0.5f}, {0.40f, 1.7f, 0.40f}, hoseDark, -32.0f, {0.2f, 0.0f, 1.0f});

    pI(s.cube, {-2.1f, 3.6f, -0.4f}, {2.9f, 1.9f, 0.9f}, screenBezel, -15.0f, {0.0f, 1.0f, 0.0f});
    pI(s.cube, {-2.05f, 3.6f, 0.08f}, {2.5f, 1.55f, 0.14f}, screenBg, -15.0f, {0.0f, 1.0f, 0.0f});
    pI(s.cube, {-2.05f, 3.6f, 0.18f}, {1.8f, 0.14f + 0.22f * screenPulse, 0.08f}, karenGreen, -15.0f, {0.0f, 1.0f, 0.0f});

    // مكبر الصوت
    pI(s.cube, {-0.6f, 3.2f, -0.2f}, {0.85f, 0.85f, 0.55f}, screenBezel);
    pI(s.cylinder, {-0.6f, 3.2f, 0.12f}, {0.45f, 0.12f, 0.45f}, hoseDark, 90.0f, {1.0f, 0.0f, 0.0f});

    // 4. اللوحة الجدارية الزرقاء الكبيرة
    pI(s.cube, {2.2f, 3.2f, -2.9f},  {3.4f, 2.0f, 0.28f}, boardFrame, -24.0f, {0.0f, 1.0f, 0.0f});
    pI(s.cube, {2.15f, 3.2f, -2.74f}, {2.9f, 1.6f, 0.12f}, screenBg, -24.0f, {0.0f, 1.0f, 0.0f});

    // 5. البراميل الخضراء
    const glm::vec3 barrelOffsets[] = {{3.2f, 0.0f, -1.2f}, {3.6f, 0.0f, 0.5f}};
    for (const auto& bo : barrelOffsets) {
        pI(s.cylinder, bo + glm::vec3(0.0f, 1.0f, 0.0f), {1.35f, 1.85f, 1.35f}, barrelGreen);
        pI(s.cylinder, bo + glm::vec3(0.0f, 0.5f, 0.0f), {1.44f, 0.14f, 1.44f}, hoseDark);
        pI(s.cylinder, bo + glm::vec3(0.0f, 1.5f, 0.0f), {1.44f, 0.14f, 1.44f}, hoseDark);
    }

    // 6. الطاولة المنخفضة + القاعدة الوسطية
    pI(s.cube, {-3.1f, 0.88f, 0.6f},  {2.2f, 0.20f, 1.0f}, tableDark);
    pI(s.cube, {-3.9f, 0.44f, 0.6f},  {0.18f, 0.85f, 0.9f}, tableDark);
    pI(s.cube, {-2.3f, 0.44f, 0.6f},  {0.18f, 0.85f, 0.9f}, tableDark);
    pI(s.cube, {-3.1f, 1.25f, 0.6f},  {0.95f, 0.58f, 0.65f}, armBlue);

    pI(s.cylinder, {0.0f, 0.42f, 0.0f}, {0.36f, 0.50f, 0.36f}, hoseDark);
    pI(s.cylinder, {0.0f, 0.70f, 0.0f}, {0.98f, 0.18f, 0.98f}, padGrey);

    if (prevCull) {
        glEnable(GL_CULL_FACE);
    }
}
void ChumBucket::collideSmart(glm::vec3& p, bool doorOpen) const {
    const float sc = 0.55f;
    const float wallR = 5.95f * sc;   // نصف قطر الجدار الفعلي
    const float margin = 0.45f;       // مسافة أمان للكاميرا عن الحيط
    const float innerR = wallR - margin;
    const float outerR = wallR + margin;

    if (p.y > position.y + 10.5f * sc) return;

    glm::vec2 d(p.x - position.x, p.z - position.z);
    float dist = glm::length(d);
    if (dist < 0.001f) return;

    // هل الكاميرا أمام فتحة الباب (+Z) وبعرض الباب وارتفاعه؟
    bool atDoorAngle = (std::abs(d.x) < 1.35f * sc && d.y > 0.0f);
    bool atDoorHeight = (p.y < position.y + 3.7f * sc);
    if (doorOpen && atDoorAngle && atDoorHeight) {
        return; // مسموح الدخول أو الخروج من الباب فقط
    }

    // إذا كنتِ جوا الدلو: ابقي محصورة جوا innerR
    if (dist < wallR) {
        if (dist > innerR) {
            d *= innerR / dist;
            p.x = position.x + d.x;
            p.z = position.z + d.y;
        }
    }
    // إذا كنتِ برا الدلو: ابقي برا outerR
    else {
        if (dist < outerR) {
            d *= outerR / dist;
            p.x = position.x + d.x;
            p.z = position.z + d.y;
        }
    }
}