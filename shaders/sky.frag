#version 330 core
in vec3 farPoint;
uniform vec3 cameraPos;
uniform float nightFactor; // 0.0 = morning, 1.0 = night
out vec4 color;

float flowerShape(vec2 p) {
    float d = length(p) - 0.22;
    for (int k = 0; k < 5; ++k) {
        float a = 1.5708 + float(k) * 1.2566;
        vec2 dir = vec2(cos(a), sin(a));
        float h = clamp((dot(p, dir) - 0.15) / 0.55, 0.0, 1.0);
        float petal = length(p - dir * (0.15 + 0.55 * h)) - mix(0.07, 0.27, h);
        float m = clamp(0.5 + 0.5 * (petal - d) / 0.08, 0.0, 1.0);
        d = mix(petal, d, m) - 0.08 * m * (1.0 - m);
    }
    return d;
}

void flower(inout vec3 c, vec2 p, vec2 centre, float size, vec3 tint, float alphaMul) {
    vec2 q = p - centre;
    q.x = mod(q.x + 3.14159, 6.28318) - 3.14159;
    q /= size;
    if (dot(q, q) > 2.0) return;
    float outline = 1.0 - smoothstep(0.035, 0.055, abs(flowerShape(q)));
    float eye = 1.0 - smoothstep(0.025, 0.045, abs(length(q) - 0.09));
    c = mix(c, tint, max(outline, eye) * 0.9 * alphaMul);
}

void main() {
    vec3 dir = normalize(farPoint - cameraPos);
    vec3 daySky   = mix(vec3(0.17, 0.62, 0.89), vec3(0.40, 0.84, 0.85), smoothstep(0.0, 0.5, dir.y));
    vec3 nightSky = mix(vec3(0.02, 0.05, 0.12), vec3(0.06, 0.14, 0.28), smoothstep(0.0, 0.65, dir.y));
    vec3 c = mix(daySky, nightSky, nightFactor);

    vec2 p = vec2(atan(dir.z, dir.x), dir.y);
    vec3 teal = vec3(0.02, 0.45, 0.55), purple = vec3(0.34, 0.45, 0.81);
    float flowerAlpha = mix(1.0, 0.28, nightFactor);
    for (int i = 0; i < 14; ++i) {
        float a = -3.0 + float(i) * 0.44;
        float y = 0.16 + 0.28 * fract(float(i) * 0.618);
        float s = 0.07 + 0.05 * fract(float(i) * 0.37);
        flower(c, p, vec2(a, y), s, i % 2 == 0 ? teal : purple, flowerAlpha);
    }

    // نجوم خفيفة في السماء الليلية
    if (nightFactor > 0.01 && dir.y > 0.05) {
        vec2 starGrid = floor(p * vec2(90.0, 65.0));
        float h = fract(sin(dot(starGrid, vec2(12.9898, 78.233))) * 43758.5453);
        if (h > 0.994) {
            float twinkle = 0.65 + 0.35 * sin(starGrid.x * 3.1 + starGrid.y * 1.7);
            c += vec3(0.85, 0.92, 1.0) * twinkle * nightFactor * smoothstep(0.05, 0.35, dir.y);
        }
    }

    color = vec4(c, 1.0);
}