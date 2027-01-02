#include "House.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glad/glad.h>
#include <algorithm>
#include <cmath>

void House::part(const Shader &shader, const Mesh &mesh, glm::vec3 offset, glm::vec3 size,
                 glm::vec3 color, float tilt, glm::vec3 axis) const
{
    glm::mat4 m = glm::translate(glm::mat4(1.0f), position + offset);
    m = glm::rotate(m, glm::radians(tilt), glm::normalize(axis));
    shader.setMat4("model", glm::scale(m, size));
    shader.setVec3("objectColor", color);
    mesh.draw();
}

void House::collide(glm::vec3 &p) const
{
    glm::vec2 d(p.x - position.x, p.z - position.z);
    float dist = glm::length(d);
    if (p.y < position.y + 10.0f && dist < radius && dist > 0.001f)
    {
        d *= radius / dist;
        p.x = position.x + d.x;
        p.z = position.z + d.y;
    }
}

// 1. بيت سبونج بوب (الأناناسة)
void PineappleHouse::draw(const Shader &sh, const Shapes &s) const
{
    const glm::vec3 orange(0.98f, 0.52f, 0.10f);
    const glm::vec3 leafGreen(0.18f, 0.62f, 0.22f);
    const glm::vec3 lightGreen(0.36f, 0.80f, 0.26f);
    const glm::vec3 frameBlue(0.54f, 0.66f, 0.88f);
    const glm::vec3 doorBlue(0.42f, 0.56f, 0.84f);
    const glm::vec3 glass(0.78f, 0.88f, 0.98f);
    const glm::vec3 metal(0.44f, 0.58f, 0.84f);
    const glm::vec3 pathColor(0.36f, 0.47f, 0.42f);
    const glm::vec3 pathBorder(0.24f, 0.34f, 0.30f);

    // 1. الجسم الرئيسي للأناناسة مع نقش أورانج غامق عبر الـ Shader
    sh.setInt("patternMode", 1);
    part(sh, s.sphere, {0.0f, 2.6f, 0.0f}, {8.2f, 10.2f, 8.2f}, orange);
    sh.setInt("patternMode", 0);

    // 2. تاج الأوراق الخضراء
    for (int i = 0; i < 11; ++i)
    {
        float angle = (360.0f / 11.0f) * i;
        float rad = glm::radians(angle);
        glm::vec3 offset(std::cos(rad) * 1.15f, 8.6f, std::sin(rad) * 1.15f);
        glm::vec3 axis(-std::sin(rad), 0.0f, std::cos(rad));
        glm::vec3 col = (i % 2 == 0) ? leafGreen : lightGreen;
        part(sh, s.cone, offset, {0.72f, 4.9f, 0.32f}, col, -26.0f, axis);
    }
    part(sh, s.cone, {0.0f, 9.8f, 0.0f}, {0.82f, 5.6f, 0.38f}, lightGreen);
    part(sh, s.cone, {0.45f, 9.3f, 0.2f}, {0.68f, 4.5f, 0.32f}, leafGreen, -14.0f, {0, 0, 1});
    part(sh, s.cone, {-0.45f, 9.3f, -0.2f}, {0.68f, 4.5f, 0.32f}, leafGreen, 14.0f, {0, 0, 1});

    // 3. الباب المقوس + عجلة القيادة البحرية بالوسط
    part(sh, s.cube, {0.0f, 1.25f, 3.90f}, {2.05f, 2.9f, 0.55f}, frameBlue);
    part(sh, s.cylinder, {0.0f, 2.70f, 3.90f}, {2.05f, 0.55f, 2.05f}, frameBlue, 90.0f, {1, 0, 0});
    part(sh, s.cube, {0.0f, 1.20f, 4.08f}, {1.50f, 2.65f, 0.30f}, doorBlue);
    part(sh, s.cylinder, {0.0f, 2.52f, 4.08f}, {1.50f, 0.30f, 1.50f}, doorBlue, 90.0f, {1, 0, 0});

    part(sh, s.cylinder, {0.0f, 1.55f, 4.26f}, {0.72f, 0.12f, 0.72f}, frameBlue, 90.0f, {1, 0, 0});
    for (int k = 0; k < 6; ++k)
    {
        float a = (360.0f / 6.0f) * k;
        float r = glm::radians(a);
        part(sh, s.cylinder, {std::cos(r) * 0.42f, 1.55f + std::sin(r) * 0.42f, 4.30f},
             {0.16f, 0.24f, 0.16f}, frameBlue, a, {0, 0, 1});
    }
    part(sh, s.sphere, {0.0f, 1.55f, 4.34f}, {0.26f, 0.26f, 0.26f}, doorBlue);

    // 4. نافذة دائرية علوية مائلة لليسار
    part(sh, s.cylinder, {-2.05f, 4.75f, 3.05f}, {1.45f, 0.42f, 1.45f}, frameBlue, 90.0f, {0.78f, 0.0f, 0.62f});
    part(sh, s.cylinder, {-2.12f, 4.75f, 3.12f}, {0.98f, 0.44f, 0.98f}, glass, 90.0f, {0.78f, 0.0f, 0.62f});

    // 5. نافذة دائرية سفلية على اليمين
    part(sh, s.cylinder, {2.78f, 1.85f, 2.82f}, {1.35f, 0.38f, 1.35f}, frameBlue, 90.0f, {0.77f, 0.0f, -0.64f});
    part(sh, s.cylinder, {2.83f, 1.85f, 2.87f}, {0.92f, 0.40f, 0.92f}, glass, 90.0f, {0.77f, 0.0f, -0.64f});

    // 6. المدخنة الجانبية الزرقاء على اليمين
    part(sh, s.cylinder, {3.65f, 4.45f, 0.0f}, {0.55f, 2.1f, 0.55f}, metal, 90.0f, {0, 0, 1});
    part(sh, s.cylinder, {4.65f, 5.25f, 0.0f}, {0.62f, 1.7f, 0.62f}, metal);
    part(sh, s.cone, {4.65f, 6.20f, 0.0f}, {1.05f, 0.55f, 1.05f}, metal, 180.0f, {1, 0, 0});

    // 7. الطريق الإسمنتي المنخفض والمتعرج أمام الباب
    const glm::vec2 pathPts[] = {
        {0.0f, 5.1f}, {0.15f, 6.5f}, {-0.10f, 7.9f}, {0.25f, 9.3f}, {0.55f, 10.7f}};
    for (int i = 0; i < 5; ++i)
    {
        glm::vec3 p(pathPts[i].x, 0.03f, pathPts[i].y);
        part(sh, s.cube, p, {2.1f, 0.08f, 1.55f}, pathBorder);
        part(sh, s.cube, p + glm::vec3(0.0f, 0.02f, 0.0f), {1.75f, 0.08f, 1.25f}, pathColor);
    }

    // 8. شعب مرجانية على شكل أزهار خماسية مفرّغة ملتفة حول القاعدة بدون تداخل
    auto flowerOutline = [&](glm::vec3 center, glm::vec3 col, float scale, float rotYDeg, float tiltXDeg)
    {
        const int petals = 5;
        const int steps = 50;
        float radY = glm::radians(rotYDeg);
        float radX = glm::radians(tiltXDeg);

        glm::mat4 rot = glm::rotate(glm::mat4(1.0f), radY, {0.0f, 1.0f, 0.0f});
        rot = glm::rotate(rot, radX, {1.0f, 0.0f, 0.0f});

        auto samplePoint = [&](int i)
        {
            float t = (6.2831853f * i) / steps;
            float r = (0.58f + 0.34f * std::cos(petals * t)) * scale;
            glm::vec4 local(r * std::cos(t), r * std::sin(t), 0.0f, 1.0f);
            return center + glm::vec3(rot * local);
        };

        for (int i = 0; i < steps; ++i)
        {
            glm::vec3 p1 = samplePoint(i);
            glm::vec3 p2 = samplePoint(i + 1);
            glm::vec3 mid = (p1 + p2) * 0.5f;
            glm::vec3 diff = p2 - p1;
            float len = glm::length(diff);
            if (len < 0.0001f)
                continue;

            glm::vec3 dir = diff / len;
            glm::vec3 up(0.0f, 1.0f, 0.0f);
            float dotVal = glm::clamp(glm::dot(up, dir), -1.0f, 1.0f);
            glm::vec3 axis = glm::cross(up, dir);
            float angleDeg = glm::degrees(std::acos(dotVal));
            if (glm::length(axis) < 0.0001f)
            {
                axis = {1.0f, 0.0f, 0.0f};
            }

            part(sh, s.cylinder, mid, {0.09f * scale, len * 1.15f, 0.09f * scale}, col, angleDeg, axis);
        }
    };

    const glm::vec3 fYellow(0.95f, 0.88f, 0.18f);
    const glm::vec3 fGreen(0.18f, 0.78f, 0.28f);
    const glm::vec3 fPurple(0.62f, 0.20f, 0.78f);
    const glm::vec3 fBlue(0.24f, 0.36f, 0.88f);
    const glm::vec3 fOrange(0.95f, 0.52f, 0.12f);
    const glm::vec3 fColors[] = {fYellow, fGreen, fPurple, fBlue, fOrange};

    const int totalFlowers = 22;
    for (int i = 0; i < totalFlowers; ++i)
    {
        // فتحة للباب والطريق عند +Z (حوالي 90 درجة)
        float t = static_cast<float>(i) / (totalFlowers - 1);
        float deg = 116.0f + t * 308.0f;
        float rad = glm::radians(deg);

        // ارتفاع متدرج خفيف (عشان الوردات تتراكب بشكل طبيعي مثل الصورة)
        float y = 0.62f + (i % 3) * 0.14f;
        float scale = 0.56f + (i % 3) * 0.08f;

        // تقدير نصف قطر الكرة عند الارتفاع y (المركز 2.6، أنصاف الأقطار 4.1 و 5.1)
        float dy = glm::clamp((y - 2.6f) / 5.1f, -0.95f, 0.95f);
        float bodyR = 4.1f * std::sqrt(std::max(0.05f, 1.0f - dy * dy));

        // أقصى مدى للبتلة في flowerOutline هو (0.58 + 0.34) * scale = 0.92 * scale
        // نبعد المركز بمقدار يضمن عدم غرز البتلات مع إبقاء الورد قريب جداً
        float petalReach = 0.92f * scale;
        float ringRadius = bodyR + 0.25f;

        float x = std::cos(rad) * ringRadius;
        float z = std::sin(rad) * ringRadius;

        // توجيه كل زهرة للخارج مع ميل خفيف لليمين/اليسار ليعطي نفس اللفة المتراكبة
        float rotY = -deg + 90.0f;
        float tiltZ = (i % 2 == 0) ? -12.0f : 10.0f;

        flowerOutline({x, y, z}, fColors[i % 5], scale, rotY, -8.0f);
    }
}
// 2. بيت بسيط (الصخرة)
void RockHouse::draw(const Shader &sh, const Shapes &s) const
{
    const glm::vec3 rockBrown(0.40f, 0.19f, 0.16f);
    const glm::vec3 arrowYellow(0.92f, 0.80f, 0.24f);
    const glm::vec3 rimSand(0.84f, 0.79f, 0.68f);
    const glm::vec3 pathGrey(0.27f, 0.30f, 0.33f);
    const glm::vec3 pathColor(0.36f, 0.47f, 0.42f);
    const glm::vec3 pathBorder(0.24f, 0.34f, 0.30f);

    // 1. القبة الصخرية مع ملمس إجرائي
    sh.setInt("patternMode", 2);
    part(sh, s.sphere, {0.0f, 0.0f, 0.0f}, {13.6f, 11.2f, 13.2f}, rockBrown);
    sh.setInt("patternMode", 0);

    // 2. مؤشر الاتجاه الأصفر (سهم لليسار + ريش خلفي)
    part(sh, s.cylinder, {0.0f, 6.2f, 0.0f}, {0.34f, 2.4f, 0.34f}, arrowYellow);
    part(sh, s.cube, {0.0f, 7.45f, 0.0f}, {3.9f, 0.28f, 0.28f}, arrowYellow);
    // رأس السهم المتجه لليسار
    part(sh, s.cone, {-2.25f, 7.45f, 0.0f}, {0.95f, 1.15f, 0.55f}, arrowYellow, 90.0f, {0, 0, 1});
    // الريش الخلفي المائل على اليمين
    part(sh, s.cube, {1.15f, 7.45f, 0.0f}, {0.22f, 1.05f, 0.24f}, arrowYellow, -28.0f, {0, 0, 1});
    part(sh, s.cube, {1.75f, 7.45f, 0.0f}, {0.22f, 1.05f, 0.24f}, arrowYellow, -28.0f, {0, 0, 1});

    const glm::vec3 rimLight(0.86f, 0.81f, 0.70f);
    const glm::vec3 rimMid(0.75f, 0.69f, 0.58f);
    const glm::vec3 rimShadow(0.60f, 0.54f, 0.46f);

    // طبقة داخلية ملتصقة بالصخرة (أكثف وأصغر)
    const int innerCount = 42;
    for (int i = 0; i < innerCount; ++i)
    {
        float deg = (360.0f / innerCount) * i;
        float rad = glm::radians(deg);
        if (std::abs(deg - 90.0f) < 11.0f)
            continue;

        float hash = std::sin(i * 12.9898f) * 43758.5453f;
        float rnd = hash - std::floor(hash);

        float r = 6.35f + (i % 3) * 0.24f + rnd * 0.18f;
        glm::vec3 pos(std::cos(rad) * r, 0.14f + (i % 2) * 0.08f, std::sin(rad) * r);
        glm::vec3 sc(1.05f + rnd * 0.45f, 0.28f + (i % 3) * 0.10f, 0.82f + rnd * 0.35f);
        glm::vec3 col = (i % 3 == 0) ? rimShadow : ((i % 2 == 0) ? rimLight : rimMid);
        part(sh, s.sphere, pos, sc, col, -deg + (rnd - 0.5f) * 35.0f, {0, 1, 0});
    }

    // طبقة خارجية مبعثرة قليلاً على الرمل (تقل تدريجياً بالبعد عن الممر)
    const int outerCount = 30;
    for (int i = 0; i < outerCount; ++i)
    {
        float deg = (360.0f / outerCount) * i + 6.0f;
        float rad = glm::radians(deg);
        if (std::abs(deg - 90.0f) < 16.0f)
            continue;

        float hash = std::cos(i * 78.233f) * 19471.13f;
        float rnd = hash - std::floor(hash);

        float r = 7.25f + rnd * 1.15f;
        glm::vec3 pos(std::cos(rad) * r, 0.06f + rnd * 0.08f, std::sin(rad) * r);
        glm::vec3 sc(0.65f + rnd * 0.70f, 0.16f + rnd * 0.14f, 0.55f + rnd * 0.55f);
        glm::vec3 col = (rnd > 0.55f) ? rimMid : rimLight;
        part(sh, s.sphere, pos, sc, col, deg * 0.7f, {0, 1, 0});
    }
    const glm::vec2 pathPts[] = {
        {0.0f, 5.1f}, {0.15f, 6.5f}, {-0.10f, 7.9f}, {0.25f, 9.3f}, {0.55f, 10.7f}};
    for (int i = 0; i < 5; ++i)
    {
        glm::vec3 p(pathPts[i].x, 0.03f, pathPts[i].y);
        part(sh, s.cube, p, {2.1f, 0.08f, 1.55f}, pathBorder);
        part(sh, s.cube, p + glm::vec3(0.0f, 0.02f, 0.0f), {1.75f, 0.08f, 1.25f}, pathColor);
    }
}
void DomeHouse::draw(const Shader &sh, const Shapes &s) const
{
    const glm::vec3 grassGreen(0.32f, 0.70f, 0.22f);
    const glm::vec3 grassEdge(0.25f, 0.58f, 0.18f);
    const glm::vec3 trunkBrown(0.40f, 0.25f, 0.15f);
    const glm::vec3 darkTrunk(0.27f, 0.16f, 0.10f);
    const glm::vec3 leafDeep(0.09f, 0.36f, 0.12f);
    const glm::vec3 leafDark(0.14f, 0.48f, 0.16f);
    const glm::vec3 leafMid(0.22f, 0.64f, 0.20f);
    const glm::vec3 leafLight(0.38f, 0.78f, 0.25f);
    const glm::vec3 doorWood(0.33f, 0.20f, 0.12f);
    const glm::vec3 frameBlue(0.18f, 0.34f, 0.78f);
    const glm::vec3 wheelGrey(0.42f, 0.48f, 0.56f);
    const glm::vec3 pathColor(0.36f, 0.47f, 0.42f);
    const glm::vec3 pathBorder(0.24f, 0.34f, 0.30f);

    const float domeRadius = 9.2f;

    // 1. الأرضية العشبية الداخلية (مرتفعة قليلاً وأسمك لتغطية ميلان الرمل بالكامل)
    sh.setInt("patternMode", 0);
    sh.setFloat("alpha", 1.0f);
    part(sh, s.cylinder, {0.0f, 0.18f, 0.0f}, {domeRadius * 2.04f, 0.75f, domeRadius * 2.04f}, grassEdge);
    part(sh, s.cylinder, {0.0f, 0.24f, 0.0f}, {domeRadius * 1.98f, 0.68f, domeRadius * 1.98f}, grassGreen);

    // 2. الشجرة (جذع أعرض + جذور + أفرع + باب صغير)
    part(sh, s.cylinder, {0.0f, 2.2f, 0.0f}, {2.3f, 4.0f, 2.3f}, trunkBrown);
    part(sh, s.sphere, {0.0f, 0.65f, 0.0f}, {3.4f, 1.3f, 3.2f}, darkTrunk);
    // جذور متفرعة على العشب
    part(sh, s.cylinder, {-1.1f, 0.55f, 0.6f}, {0.75f, 1.4f, 0.75f}, darkTrunk, 58.0f, {0.3f, 0, 1});
    part(sh, s.cylinder, {1.1f, 0.55f, 0.5f}, {0.75f, 1.4f, 0.75f}, darkTrunk, -58.0f, {-0.3f, 0, 1});
    // أفرع علوية
    part(sh, s.cylinder, {-1.45f, 3.9f, 0.25f}, {0.92f, 2.6f, 0.92f}, trunkBrown, 38.0f, {0, 0, 1});
    part(sh, s.cylinder, {1.45f, 4.0f, -0.2f}, {0.92f, 2.6f, 0.92f}, trunkBrown, -38.0f, {0, 0, 1});
    part(sh, s.cylinder, {0.15f, 4.3f, 0.9f}, {0.82f, 2.4f, 0.82f}, trunkBrown, 28.0f, {1, 0, 0});
    part(sh, s.cylinder, {-0.35f, 4.2f, -0.9f}, {0.80f, 2.3f, 0.80f}, trunkBrown, -26.0f, {1, 0, 0});

    // باب صغير عند قاعدة الجذع
    part(sh, s.cube, {0.0f, 1.10f, 1.15f}, {0.95f, 1.45f, 0.25f}, doorWood);
    part(sh, s.cylinder, {0.0f, 1.80f, 1.15f}, {0.95f, 0.25f, 0.95f}, doorWood, 90.0f, {1, 0, 0});

    // تاج الشجرة الكثيف (طبقات: ظل سفلي -> وسط -> قمم مضاءة)
    struct LeafPuff
    {
        glm::vec3 pos;
        glm::vec3 sc;
        glm::vec3 col;
    };
    const LeafPuff puffs[] = {
        // طبقة الظل السفلية
        {{-2.9f, 4.8f, 0.4f}, {3.2f, 2.2f, 3.0f}, leafDeep},
        {{2.8f, 4.9f, 0.3f}, {3.3f, 2.2f, 3.1f}, leafDeep},
        {{0.0f, 4.7f, 2.6f}, {3.1f, 2.1f, 2.6f}, leafDeep},
        {{-1.8f, 4.8f, -2.2f}, {3.1f, 2.1f, 3.0f}, leafDeep},
        {{1.9f, 4.9f, -2.1f}, {3.2f, 2.2f, 3.0f}, leafDeep},
        // الطبقة الوسطى الرئيسية
        {{0.0f, 6.2f, 0.0f}, {5.2f, 3.4f, 5.0f}, leafDark},
        {{-3.3f, 5.8f, 0.9f}, {3.4f, 2.5f, 3.2f}, leafDark},
        {{3.3f, 5.9f, -0.5f}, {3.5f, 2.6f, 3.3f}, leafMid},
        {{-2.2f, 6.4f, -1.7f}, {3.4f, 2.5f, 3.2f}, leafDark},
        {{2.3f, 6.2f, 1.8f}, {3.2f, 2.4f, 3.1f}, leafMid},
        {{-1.1f, 5.9f, 2.4f}, {3.0f, 2.2f, 2.8f}, leafMid},
        {{1.2f, 6.1f, -2.4f}, {3.1f, 2.3f, 2.9f}, leafDark},
        // الطبقة العلوية المضاءة
        {{-1.4f, 7.3f, 0.6f}, {3.1f, 2.3f, 2.9f}, leafMid},
        {{1.5f, 7.4f, -0.3f}, {3.2f, 2.4f, 3.0f}, leafLight},
        {{0.1f, 7.9f, 0.4f}, {3.6f, 2.4f, 3.4f}, leafLight},
        {{-0.7f, 7.7f, -1.1f}, {2.8f, 2.1f, 2.6f}, leafMid},
        {{0.8f, 7.5f, 1.4f}, {2.6f, 1.9f, 2.5f}, leafLight},
        {{0.0f, 8.8f, 0.0f}, {2.4f, 1.8f, 2.3f}, leafLight}};
    for (const auto &p : puffs)
    {
        part(sh, s.sphere, p.pos, p.sc, p.col);
    }

    // 3. دولاب / عجلة جانبية داخل القبة (يسار الشجرة، مرفوع فوق العشب)
    const glm::vec3 wheelCenter(-4.6f, 2.15f, 0.8f);
    part(sh, s.cylinder, {wheelCenter.x, 1.25f, wheelCenter.z}, {0.24f, 1.7f, 0.24f}, wheelGrey);
    const int wSegs = 16;
    for (int i = 0; i < wSegs; ++i)
    {
        float a = (360.0f / wSegs) * i;
        float r = glm::radians(a);
        glm::vec3 pFront = wheelCenter + glm::vec3(0.0f, std::cos(r) * 1.15f, std::sin(r) * 1.15f + 0.45f);
        glm::vec3 pBack = wheelCenter + glm::vec3(0.0f, std::cos(r) * 1.15f, std::sin(r) * 1.15f - 0.45f);
        part(sh, s.cube, pFront, {0.18f, 0.16f, 0.48f}, wheelGrey, a, {1, 0, 0});
        part(sh, s.cube, pBack, {0.18f, 0.16f, 0.48f}, wheelGrey, a, {1, 0, 0});
        if (i % 4 == 0)
        {
            part(sh, s.cube, wheelCenter + glm::vec3(0.0f, std::cos(r) * 0.55f, std::sin(r) * 0.55f),
                 {0.12f, 1.1f, 0.12f}, wheelGrey, a, {1, 0, 0});
        }
    }

    // 4. البوابة النصف أسطوانية (ملزوقة بحافة القبة + واجهة باب واضحة)
    // 4. البوابة النصف أسطوانية (في الواجهة الأمامية على خط البيوت والممرات)
    const float gateYaw = 0.0f;
    const float gateR = 2.15f;
    const float gateLen = 3.6f;
    const glm::vec3 gateBase(0.25f, 0.02f, 11.5f);

    glm::mat4 gateMat = glm::translate(glm::mat4(1.0f), position + gateBase);
    gateMat = glm::rotate(gateMat, glm::radians(gateYaw), {0.0f, 1.0f, 0.0f});

    auto drawGateCyl = [&](glm::vec3 localOffset, glm::vec3 size, glm::vec3 col, float tilt = 0.0f, glm::vec3 axis = {0, 0, 1}) {
        glm::mat4 m = glm::translate(gateMat, localOffset);
        m = glm::rotate(m, glm::radians(tilt), glm::normalize(axis));
        sh.setMat4("model", glm::scale(m, size));
        sh.setVec3("objectColor", col);
        s.cylinder.draw();
    };

    auto drawGateCube = [&](glm::vec3 localOffset, glm::vec3 size, glm::vec3 col, float tilt = 0.0f, glm::vec3 axis = {0, 0, 1}) {
        glm::mat4 m = glm::translate(gateMat, localOffset);
        m = glm::rotate(m, glm::radians(tilt), glm::normalize(axis));
        sh.setMat4("model", glm::scale(m, size));
        sh.setVec3("objectColor", col);
        s.cube.draw();
    };

    const int arcSegs = 20;
    const float zFront = gateLen * 0.5f;
    const float zBack  = -gateLen * 0.5f;

    // قوس الإطار الأمامي والخلفي (أقواس متصلة بدون تقطّع واضح)
    for (int i = 0; i <= arcSegs; ++i) {
        float deg = (180.0f * i) / arcSegs;
        float rad = glm::radians(deg);
        float x = std::cos(rad) * gateR;
        float y = std::sin(rad) * gateR;

        drawGateCyl({x, y, zFront}, {0.46f, 0.55f, 0.46f}, frameBlue, deg - 90.0f, {0, 0, 1});
        drawGateCyl({x, y, zBack},  {0.46f, 0.55f, 0.46f}, frameBlue, deg - 90.0f, {0, 0, 1});

        // أضلاع طولية خفيفة على طول النفق
        if (i % 4 == 0) {
            drawGateCube({x, y, 0.0f}, {0.16f, 0.16f, gateLen}, frameBlue * 0.86f, deg - 90.0f, {0, 0, 1});
        }
    }

    // أعمدة/قواعد جانبية للبوابة حتى تنزل للأرض بثبات
    drawGateCube({-gateR, 0.45f, zFront}, {0.44f, 0.95f, 0.44f}, frameBlue * 0.88f);
    drawGateCube({ gateR, 0.45f, zFront}, {0.44f, 0.95f, 0.44f}, frameBlue * 0.88f);
    drawGateCube({-gateR, 0.45f, zBack},  {0.44f, 0.95f, 0.44f}, frameBlue * 0.88f);
    drawGateCube({ gateR, 0.45f, zBack},  {0.44f, 0.95f, 0.44f}, frameBlue * 0.88f);

    // تفاصيل الباب داخل الواجهة الأمامية (إطار + ضلفتين + عارضة علوية)
    const glm::vec3 doorCol = frameBlue * 0.76f;
    drawGateCube({-0.55f, 1.05f, zFront - 0.05f}, {0.14f, 2.05f, 0.16f}, doorCol);
    drawGateCube({ 0.55f, 1.05f, zFront - 0.05f}, {0.14f, 2.05f, 0.16f}, doorCol);
    drawGateCube({ 0.00f, 1.05f, zFront - 0.05f}, {0.12f, 2.05f, 0.16f}, doorCol); // فاصل الضلفتين
    drawGateCube({ 0.00f, 1.65f, zFront - 0.05f}, {gateR * 1.65f, 0.14f, 0.16f}, doorCol);
    drawGateCube({ 0.00f, 0.95f, zFront - 0.05f}, {gateR * 1.65f, 0.12f, 0.16f}, doorCol);
    // ممر الحجارة أمام البوابة الزجاجية مباشرة (يُرسَم قبل الأجزاء الشفافة)
    const float pathStartZ = gateBase.z + gateLen * 0.5f + 0.9f;
    const glm::vec2 pathOffsets[] = {
        {0.00f, 0.0f},
        {0.12f, 1.4f},
        {-0.08f, 2.8f},
        {0.18f, 4.2f},
        {0.35f, 5.6f}
    };
    for (int i = 0; i < 5; ++i)
    {
        glm::vec3 localP(gateBase.x + pathOffsets[i].x, 0.04f, pathStartZ + pathOffsets[i].y);
        glm::mat4 pm = glm::translate(glm::mat4(1.0f), position + localP);
        pm = glm::rotate(pm, glm::radians(gateYaw), {0.0f, 1.0f, 0.0f});

        sh.setMat4("model", glm::scale(pm, {2.1f, 0.08f, 1.55f}));
        sh.setVec3("objectColor", pathBorder);
        s.cube.draw();

        sh.setMat4("model", glm::translate(glm::mat4(1.0f), {0.0f, 0.02f, 0.0f}) * glm::scale(pm, {1.75f, 0.08f, 1.25f}));
        sh.setVec3("objectColor", pathColor);
        s.cube.draw();
    }
    // 5. الأجزاء الشفافة
    GLboolean prevBlend = glIsEnabled(GL_BLEND);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    // غلاف زجاجي أزرق للنفق النصف أسطواني (متصل مع القبة)
    sh.setInt("patternMode", 3);
    sh.setFloat("alpha", 0.28f);
    for (int i = 0; i < arcSegs; ++i) {
        float deg0 = (180.0f * i) / arcSegs;
        float deg1 = (180.0f * (i + 1)) / arcSegs;
        float midDeg = (deg0 + deg1) * 0.5f;
        float rad = glm::radians(midDeg);
        float x = std::cos(rad) * (gateR - 0.14f);
        float y = std::sin(rad) * (gateR - 0.14f);
        float segArcLen = (3.14159265f * gateR) / arcSegs;
        drawGateCube({x, y, 0.0f}, {segArcLen * 1.12f, 0.10f, gateLen - 0.10f}, frameBlue, midDeg - 90.0f, {0, 0, 1});
    }

    // القبة الزجاجية الرئيسية
    sh.setFloat("alpha", 0.22f);
    part(sh, s.sphere, {0.0f, domeRadius * 0.24f, 0.0f},
         {domeRadius * 2.08f, domeRadius * 1.98f, domeRadius * 2.08f}, frameBlue);

    sh.setFloat("alpha", 1.0f);
    sh.setInt("patternMode", 0);
    glDepthMask(GL_TRUE);
    if (!prevBlend) {
        glDisable(GL_BLEND);
    }
}

void ChumBucket::draw(const Shader& sh, const Shapes& s) const {
    const glm::vec3 bucketDark(0.14f, 0.22f, 0.26f);
    const glm::vec3 bucketRim(0.20f, 0.30f, 0.35f);
    const glm::vec3 innerGlow(0.95f, 0.85f, 0.62f);
    const glm::vec3 handleRed(0.84f, 0.22f, 0.14f);
    const glm::vec3 gloveRed(0.76f, 0.18f, 0.12f);
    const glm::vec3 gloveDark(0.45f, 0.10f, 0.08f);
    const glm::vec3 doorGreen(0.56f, 0.62f, 0.44f);
    const glm::vec3 doorFrame(0.24f, 0.28f, 0.26f);
    const glm::vec3 windowGlow(0.72f, 0.90f, 0.86f);
    const glm::vec3 signPurple(0.58f, 0.44f, 0.72f);

    const float sc = 0.55f;
    const float frontZ = 6.12f;

    auto pS = [&](const Mesh& mesh, glm::vec3 offset, glm::vec3 size,
                  glm::vec3 color, float tilt = 0.0f, glm::vec3 axis = {0, 0, 1}) {
        part(sh, mesh, offset * sc, size * sc, color, tilt, axis);
    };

    sh.setInt("patternMode", 0);
    sh.setFloat("alpha", 1.0f);

    // 1. قاعدة الدلو، الحافة العلوية، والجدار الخارجي المقسّم (فجوة أضيق للباب عند +Z)
    pS(s.cylinder, {0.0f, 0.22f, 0.0f},  {11.6f, 0.45f, 11.6f}, bucketDark * 0.85f);
    pS(s.cylinder, {0.0f, 10.1f, 0.0f},  {13.0f, 0.85f, 13.0f}, bucketRim);
    pS(s.cylinder, {0.0f, 10.35f, 0.0f}, {11.0f, 0.30f, 11.0f}, innerGlow);

    const int bodySegs = 36;
    const float bodyR = 5.95f;
    const float bodyH = 9.6f;
    for (int i = 0; i < bodySegs; ++i) {
        float deg = (360.0f / bodySegs) * i;
        if (deg > 76.0f && deg < 104.0f) continue; // فتحة الباب للرؤية الخارجية
        float rad = glm::radians(deg);
        float segLen = (2.0f * 3.14159265f * bodyR) / bodySegs * 1.15f;
        pS(s.cube, {std::cos(rad) * bodyR, 5.2f, std::sin(rad) * bodyR},
           {0.42f, bodyH, segLen}, bucketDark, -deg, {0.0f, 1.0f, 0.0f});
    }

    // إغلاق الفتحة العلوية فوق الباب (من أعلى الباب حتى الحافة العلوية)
    const float headerBottom = 4.00f;
    const float headerTop    = 9.85f;
    const float headerH      = headerTop - headerBottom;
    const float headerMidY   = (headerBottom + headerTop) * 0.5f;
    pS(s.cube, {0.0f, headerMidY, frontZ - 0.18f}, {4.95f, headerH, 0.90f}, bucketDark);
    pS(s.cube, {0.0f, 9.98f, frontZ - 0.08f},     {5.55f, 0.62f, 1.12f}, bucketRim);

    // 2. المقبض القوسي الأحمر
    const int handleSegs = 32;
    const float hRadius = 6.9f;
    const float hBaseY = 9.4f;
    for (int i = 0; i <= handleSegs; ++i) {
        float deg = (180.0f * i) / handleSegs;
        float rad = glm::radians(deg);
        float x = std::cos(rad) * hRadius;
        float y = hBaseY + std::sin(rad) * 5.6f;
        pS(s.cylinder, {x, y, 0.0f}, {0.65f, 1.35f, 0.65f}, handleRed, deg - 90.0f, {0, 0, 1});
    }
    pS(s.sphere, {-6.45f, 9.5f, 0.0f}, {1.5f, 1.5f, 1.5f}, bucketRim);
    pS(s.sphere, { 6.45f, 9.5f, 0.0f}, {1.5f, 1.5f, 1.5f}, bucketRim);

    // 3. القبضة الحمراء
    const float fistY = 14.8f;
    pS(s.cylinder, {0.0f, fistY + 2.6f, 0.0f}, {4.4f, 2.8f, 3.8f}, gloveDark);
    pS(s.cylinder, {0.0f, fistY + 3.9f, 0.0f}, {5.2f, 0.9f, 4.4f}, gloveRed);
    pS(s.sphere,   {0.0f, fistY + 0.3f, 0.0f}, {5.8f, 3.8f, 4.2f}, gloveRed);
    for (int f = 0; f < 4; ++f) {
        float fx = -1.65f + f * 1.10f;
        pS(s.cylinder, {fx, fistY - 0.1f, 1.25f},  {1.05f, 2.6f, 1.35f}, gloveRed, 28.0f, {1, 0, 0});
        pS(s.sphere,   {fx, fistY - 1.15f, 0.65f}, {1.05f, 1.0f, 1.15f}, gloveDark);
    }
    pS(s.cylinder, {2.35f, fistY + 0.25f, 1.65f}, {1.1f, 2.6f, 1.1f}, gloveRed, 68.0f, {0, 0, 1});

    // 4. إطار الباب المفرّغ من النص + الضلفتين
    pS(s.cube, {-2.05f, 1.95f, frontZ}, {0.35f, 3.9f, 0.45f}, doorFrame);
    pS(s.cube, { 2.05f, 1.95f, frontZ}, {0.35f, 3.9f, 0.45f}, doorFrame);
    pS(s.cube, { 0.00f, 3.80f, frontZ}, {4.45f, 0.35f, 0.45f}, doorFrame);

    auto drawDoorLeaf = [&](float sideSign) {
        float leafW = 1.85f * sc;
        float leafH = 3.55f * sc;
        float hingeX = sideSign * 1.88f * sc;
        glm::mat4 m = glm::translate(glm::mat4(1.0f), position + glm::vec3(hingeX, 0.15f * sc, (frontZ + 0.12f) * sc));
        m = glm::rotate(m, glm::radians(-sideSign * doorAngle), {0.0f, 1.0f, 0.0f});
        m = glm::translate(m, {-sideSign * leafW * 0.5f, leafH * 0.5f, 0.0f});

        sh.setMat4("model", glm::scale(m, {leafW, leafH, 0.18f * sc}));
        sh.setVec3("objectColor", doorGreen);
        s.cube.draw();

        glm::mat4 wm = glm::translate(m, {0.0f, 0.72f * sc, 0.14f * sc});
        wm = glm::rotate(wm, glm::radians(90.0f), {1.0f, 0.0f, 0.0f});
        sh.setMat4("model", glm::scale(wm, {0.82f * sc, 0.08f * sc, 0.82f * sc}));
        sh.setVec3("objectColor", windowGlow);
        s.cylinder.draw();

        glm::mat4 hm = glm::translate(m, {-sideSign * 0.62f * sc, -0.15f * sc, 0.16f * sc});
        sh.setMat4("model", glm::scale(hm, {0.16f * sc, 0.45f * sc, 0.16f * sc}));
        sh.setVec3("objectColor", doorFrame);
        s.cube.draw();
    };
    drawDoorLeaf(-1.0f);
    drawDoorLeaf( 1.0f);

    if (doorAngle < 15.0f) {
        pS(s.cube, {0.0f, 1.15f, frontZ + 0.34f}, {2.0f, 0.60f, 0.08f}, signPurple);
    }

    // 5. الديكور الداخلي
    if (showInterior) {
        interior.draw(sh, s, position);
    }
}